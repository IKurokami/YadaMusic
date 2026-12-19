// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_bg
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_bg(V root){
    V v_E = root[L"E"_k];
    V v_P = L"x2bg"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_isDark = formula([=](Arguments args1) mutable -> V {
        V v_c = args1[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_Umin = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        return minimum({v_env[L"W"_k], v_env[L"H"_k]});
    });
    V v_bs = formula([=](Arguments args3) mutable -> V {
        V v_rng = args3[0];
        return v_rng.invoke(L"int"_k, {V(1), V(1000000000)});
    });
    V v_wrap = formula([=](Arguments args4) mutable -> V {
        V v_v = args4[0];
        V v_m = args4[1];
        return (((v_v % v_m) + v_m) % v_m);
    });
    V v_A = formula([=](Arguments args5) mutable -> V {
        V v_c = args5[0];
        V v_a = args5[1];
        return root[L"rgba"_k]({v_c, (round((v_clamp({v_a}) * V(1000))) / V(1000))});
    });
    V v_LW = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        V v_k = args6[1];
        return maximum({V(1.5), (v_Umin({v_env}) * v_k)});
    });
    V v_lightOf = formula([=](Arguments args7) mutable -> V {
        V v_sc = args7[0];
        V v_L = root[L"lum"_k]({v_sc[L"bg"_k]});
        return (V(v_L < V(0.45)) ? v_sc[L"fg"_k] : (V(v_L < V(0.78)) ? L"#FFFFFF"_v : root[L"mix"_k]({v_sc[L"accent"_k], L"#FFFFFF"_v, V(0.25)})));
    });
    V v_bgRun = cache();
    V v_bgT = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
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
    V v_fadeIn = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        V v_d = fallback(args9[1], V(0.6));
        return v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / v_d)})});
    });
    V v_bg = formula([=](Arguments args10) mutable -> V {
        V v_k = args10[0];
        V v_d = args10[1];
        return root[L"register"_k]({L"bg"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args11) mutable -> V {
                V v_env = args11[0];
                V v_Q = args11[1];
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup12{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_env, ([&](V t)->V{return bool(t) ? t : record();})(v_Q), v_ctx});
                }}
                return {};
            })}
        })}), v_P});
    });
    V v_polyPath = formula([=](Arguments args13) mutable -> V {
        V v_ctx = args13[0];
        V v_cx = args13[1];
        V v_cy = args13[2];
        V v_R = args13[3];
        V v_n = args13[4];
        V v_rot = args13[5];
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_a = (v_rot + ((v_i / v_n) * v_TAU));
            V v_x = (v_cx + (V(std::cos((v_a).number())) * v_R));
            V v_y = (v_cy + (V(std::sin((v_a).number())) * v_R));
            if(v_i){
                v_ctx.invoke(L"lineTo"_k, {v_x, v_y});
            }else{
                v_ctx.invoke(L"moveTo"_k, {v_x, v_y});
            }
        }
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    V v_dot = formula([=](Arguments args14) mutable -> V {
        V v_ctx = args14[0];
        V v_x = args14[1];
        V v_y = args14[2];
        V v_r = args14[3];
        v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
        v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
        return {};
    });
    V v_stadium = formula([=](Arguments args15) mutable -> V {
        V v_ctx = args15[0];
        V v_x = args15[1];
        V v_y = args15[2];
        V v_w = args15[3];
        V v_h = args15[4];
        V v_r = (v_h / V(2));
        v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
        v_ctx.invoke(L"lineTo"_k, {((v_x + v_w) - v_r), v_y});
        v_ctx.invoke(L"arc"_k, {((v_x + v_w) - v_r), (v_y + v_r), v_r, ((-V(3.141592653589793)) / V(2)), (V(3.141592653589793) / V(2))});
        v_ctx.invoke(L"lineTo"_k, {(v_x + v_r), (v_y + v_h)});
        v_ctx.invoke(L"arc"_k, {(v_x + v_r), (v_y + v_r), v_r, (V(3.141592653589793) / V(2)), (V(3.141592653589793) * V(1.5))});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    v_bg({L"xpDriftBars"_v, record({
        {L"name"_k, L"漂う帯"_v},
        {L"en"_k, L"Drifting Bars"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args16) mutable -> V {
            V v_rng = args16[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(5), V(7)})}, {L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.06)})}});
        })},
        {L"draw"_k, formula([=](Arguments args17) mutable -> V {
            V v_env = args17[0];
            V v_Q = args17[1];
            V v_ctx = args17[2];
            V item18 = v_env;
            V v_W = item18[L"W"_k];
            V v_H = item18[L"H"_k];
            V v_sc = item18[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_t = v_env[L"t"_k];
            V v_vert = V(v_Q[L"vert"_k] != V(false));
            V v_L = (v_vert ? v_W : v_H);
            V v_n = ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"n"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_Q[L"k"_k]);
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_w = (v_L * (V(0.07) + (V(0.2) * root[L"r"_k]({v_s, v_i, V(1)}))));
                V v_v = ((V(0.012) + (V(0.028) * root[L"r"_k]({v_s, v_i, V(2)}))) * (V(root[L"r"_k]({v_s, v_i, V(3)}) < V(0.5)) ? (-V(1)) : V(1)));
                V v_x = (v_wrap({((root[L"r"_k]({v_s, v_i, V(4)}) * (v_L + v_w)) + ((v_t * v_v) * v_L)), (v_L + v_w)}) - v_w);
                (v_ctx.at(L"fillStyle"_k) = (V(v_i == V(1)) ? v_A({v_sc[L"accent"_k], (v_k * V(1.1))}) : v_A({v_sc[L"fg"_k], (v_k * (V(0.6) + (V(0.8) * root[L"r"_k]({v_s, v_i, V(5)}))))})));
                if(v_vert){
                    v_ctx.invoke(L"fillRect"_k, {v_x, V(0), v_w, v_H});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {V(0), v_x, v_W, v_w});
                }
            }
            return {};
        })}
    })});
    v_bg({L"xpBigPolygon"_v, record({
        {L"name"_k, L"回る多角形"_v},
        {L"en"_k, L"Turning Polygon"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args19) mutable -> V {
            V v_rng = args19[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"sides"_k, v_rng.invoke(L"pick"_k, {list({V(3), V(5), V(6), V(8)})})}, {L"cx"_k, v_rng.invoke(L"pick"_k, {list({V(0.26), V(0.74), V(0.5)})})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.42), V(0.58)})})}, {L"spd"_k, ([&]()->V{V before3385=v_rng.invoke(L"range"_k, {V(1.5), V(3.2)});return before3385 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.055)})}});
        })},
        {L"draw"_k, formula([=](Arguments args20) mutable -> V {
            V v_env = args20[0];
            V v_Q = args20[1];
            V v_ctx = args20[2];
            V item21 = v_env;
            V v_W = item21[L"W"_k];
            V v_H = item21[L"H"_k];
            V v_sc = item21[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(5);})(v_Q[L"sides"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.045);})(v_Q[L"k"_k]);
            V v_cx = (v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cx"_k]));
            V v_cy = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cy"_k]));
            V v_R = ((v_U * V(0.8)) * (V(0.86) + (V(0.14) * v_e)));
            V v_rot = (((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(2);})(v_Q[L"spd"_k])) * v_DEG) + ((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(60)) * v_DEG));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], v_k}));
            v_ctx.invoke(L"beginPath"_k);
            v_polyPath({v_ctx, v_cx, v_cy, v_R, v_n, v_rot});
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(0.8))}));
            v_ctx.invoke(L"beginPath"_k);
            v_polyPath({v_ctx, v_cx, v_cy, (v_R * V(0.58)), v_n, ((-v_rot) * V(1.4))});
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(2.2))}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.003)}));
            v_ctx.invoke(L"beginPath"_k);
            v_polyPath({v_ctx, v_cx, v_cy, (v_R * V(1.24)), v_n, (v_rot * V(0.6))});
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bg({L"xpShiftRows"_v, record({
        {L"name"_k, L"ずれる段"_v},
        {L"en"_k, L"Shifting Rows"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args22) mutable -> V {
            V v_rng = args22[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"ar"_k, v_rng.invoke(L"range"_k, {V(2.2), V(3.4)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.1)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.05)})}});
        })},
        {L"draw"_k, formula([=](Arguments args23) mutable -> V {
            V v_env = args23[0];
            V v_Q = args23[1];
            V v_ctx = args23[2];
            V item24 = v_env;
            V v_W = item24[L"W"_k];
            V v_H = item24[L"H"_k];
            V v_sc = item24[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_rh = (v_U * V(0.105));
            V v_bw = (v_rh * ([&](V t)->V{return bool(t) ? t : V(2.6);})(v_Q[L"ar"_k]));
            V v_rows = minimum({V(24), V(std::ceil(((v_H / v_rh)).number()))});
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_Q[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                V v_off = v_wrap({(((((v_env[L"t"_k] * v_bw) * ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_Q[L"spd"_k])) * ((v_j % V(2)) ? (-V(1)) : V(1))) * (V(0.5) + root[L"r"_k]({v_s, v_j}))) + ((root[L"r"_k]({v_s, v_j, V(2)}) * v_bw) * V(2))), (v_bw * V(2))});
                for(V v_x = (v_off - (v_bw * V(2))), v_c = V(0); ([&](V t)->V{return bool(t) ? V(v_c < V(14)) : t;})(V(v_x < v_W)); ((v_x += (v_bw * V(2))), (v_c++))){
                    verifyBudget();
                    v_ctx.invoke(L"rect"_k, {v_x, (v_j * v_rh), v_bw, v_rh});
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpNestTri"_v, record({
        {L"name"_k, L"ねじれ三角"_v},
        {L"en"_k, L"Twisted Triangles"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args25) mutable -> V {
            V v_rng = args25[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"sides"_k, v_rng.invoke(L"pick"_k, {list({V(3), V(3), V(5)})})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.56)})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.085), V(0.11)})}});
        })},
        {L"draw"_k, formula([=](Arguments args26) mutable -> V {
            V v_env = args26[0];
            V v_Q = args26[1];
            V v_ctx = args26[2];
            V item27 = v_env;
            V v_W = item27[L"W"_k];
            V v_H = item27[L"H"_k];
            V v_sc = item27[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(3);})(v_Q[L"sides"_k]);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cy"_k]));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_Q[L"k"_k])}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.005)}));
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < V(8)); (v_i++)){
                verifyBudget();
                V v_R = (((v_U * (V(0.14) + (v_i * V(0.17)))) * (V(1) + (V(0.05) * V(std::sin((((v_t * V(0.5)) - (v_i * V(0.6)))).number()))))) * (V(0.7) + (V(0.3) * v_e)));
                v_polyPath({v_ctx, v_cx, v_cy, v_R, v_n, (((-V(3.141592653589793)) / V(2)) + ((V(std::sin((((v_t * V(0.22)) - (v_i * V(0.38)))).number())) * V(28)) * v_DEG))});
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bg({L"xpCornerArcs"_v, record({
        {L"name"_k, L"角の扇"_v},
        {L"en"_k, L"Corner Fans"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args28) mutable -> V {
            V v_rng = args28[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"diag"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.06)})}});
        })},
        {L"draw"_k, formula([=](Arguments args29) mutable -> V {
            V v_env = args29[0];
            V v_Q = args29[1];
            V v_ctx = args29[2];
            V item30 = v_env;
            V v_W = item30[L"W"_k];
            V v_H = item30[L"H"_k];
            V v_sc = item30[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.05);})(v_Q[L"k"_k]);
            V v_cs = (v_Q[L"diag"_k] ? list({list({V(0), V(0)}), list({v_W, v_H})}) : list({list({v_W, V(0)}), list({V(0), v_H})}));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            for(V v_c = V(0); V(v_c < V(2)); (v_c++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < V(5)); (v_i++)){
                    verifyBudget();
                    V v_r = (((v_U * (V(0.2) + (V(0.19) * v_i))) * (V(1) + (V(0.07) * V(std::sin(((((v_t * V(0.5)) - (v_i * V(0.7))) + (v_c * V(2.2)))).number()))))) * (V(0.6) + (V(0.4) * v_e)));
                    (v_ctx.at(L"strokeStyle"_k) = v_A({(([&](V t)->V{return bool(t) ? V(v_i == V(1)) : t;})(v_c) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (v_k * (V(1) - (v_i * V(0.14))))}));
                    (v_ctx.at(L"lineWidth"_k) = ((v_U * V(0.085)) * (V(1) - (v_i * V(0.1)))));
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"arc"_k, {v_cs[v_c][V(0)], v_cs[v_c][V(1)], v_r, V(0), v_TAU});
                    v_ctx.invoke(L"stroke"_k);
                }
            }
            return {};
        })}
    })});
    v_bg({L"xpPanels"_v, record({
        {L"name"_k, L"動く仕切り"_v},
        {L"en"_k, L"Sliding Panels"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args31) mutable -> V {
            V v_rng = args31[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"flipY"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.03), V(0.042)})}});
        })},
        {L"draw"_k, formula([=](Arguments args32) mutable -> V {
            V v_env = args32[0];
            V v_Q = args32[1];
            V v_ctx = args32[2];
            V item33 = v_env;
            V v_W = item33[L"W"_k];
            V v_H = item33[L"H"_k];
            V v_sc = item33[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_s = (([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(9));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.035);})(v_Q[L"k"_k]);
            if(v_Q[L"flip"_k]){
                v_ctx.invoke(L"translate"_k, {v_W, V(0)});
                v_ctx.invoke(L"scale"_k, {(-V(1)), V(1)});
            }
            if(v_Q[L"flipY"_k]){
                v_ctx.invoke(L"translate"_k, {V(0), v_H});
                v_ctx.invoke(L"scale"_k, {V(1), (-V(1))});
            }
            V v_x1 = (v_W * (V(0.36) + (V(0.07) * V(std::sin((((v_t * V(0.21)) + v_s)).number())))));
            V v_y1 = (v_H * (V(0.42) + (V(0.09) * V(std::sin((((v_t * V(0.17)) + (v_s * V(2)))).number())))));
            V v_x2 = (v_x1 + ((v_W - v_x1) * (V(0.5) + (V(0.18) * V(std::sin((((v_t * V(0.13)) + (v_s * V(3)))).number()))))));
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], v_k}));
            v_ctx.invoke(L"fillRect"_k, {v_x1, V(0), (v_W - v_x1), v_y1});
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"accent"_k], (v_k * V(1.3))}));
            v_ctx.invoke(L"fillRect"_k, {v_x1, v_y1, (v_x2 - v_x1), (v_H - v_y1)});
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(2))}));
            v_ctx.invoke(L"fillRect"_k, {v_x2, v_y1, (v_W - v_x2), (v_H - v_y1)});
            V v_lw = v_LW({v_env, V(0.003)});
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], V(0.13)}));
            v_ctx.invoke(L"fillRect"_k, {(v_x1 - (v_lw / V(2))), V(0), v_lw, v_H});
            v_ctx.invoke(L"fillRect"_k, {v_x1, (v_y1 - (v_lw / V(2))), (v_W - v_x1), v_lw});
            v_ctx.invoke(L"fillRect"_k, {(v_x2 - (v_lw / V(2))), v_y1, v_lw, (v_H - v_y1)});
            return {};
        })}
    })});
    v_bg({L"xpPlusField"_v, record({
        {L"name"_k, L"回る十字"_v},
        {L"en"_k, L"Turning Crosses"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args34) mutable -> V {
            V v_rng = args34[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"sp"_k, v_rng.invoke(L"range"_k, {V(0.11), V(0.14)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.13)})}});
        })},
        {L"draw"_k, formula([=](Arguments args35) mutable -> V {
            V v_env = args35[0];
            V v_Q = args35[1];
            V v_ctx = args35[2];
            V item36 = v_env;
            V v_W = item36[L"W"_k];
            V v_H = item36[L"H"_k];
            V v_sc = item36[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_sp = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.12);})(v_Q[L"sp"_k]));
            V v_arm = (v_sp * V(0.17));
            V v_nx = minimum({V(30), (V(std::ceil(((v_W / v_sp)).number())) + V(1))});
            V v_ny = minimum({V(30), (V(std::ceil(((v_H / v_sp)).number())) + V(1))});
            V v_ox = ((v_W - ((v_nx - V(1)) * v_sp)) / V(2));
            V v_oy = ((v_H - ((v_ny - V(1)) * v_sp)) / V(2));
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.11);})(v_Q[L"k"_k])}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.0035)}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_j = V(0); V(v_j < v_ny); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_nx); (v_i++)){
                    verifyBudget();
                    V v_x = (v_ox + (v_i * v_sp));
                    V v_y = (v_oy + (v_j * v_sp));
                    V v_a = ((v_E[L"inOutCubic"_k]({(V(0.5) + (V(0.5) * V(std::sin(((((v_t * V(0.7)) - (v_i * V(0.42))) - (v_j * V(0.3)))).number()))))}) * V(3.141592653589793)) / V(2));
                    V v_c = (V(std::cos((v_a).number())) * v_arm);
                    V v_d = (V(std::sin((v_a).number())) * v_arm);
                    v_ctx.invoke(L"moveTo"_k, {(v_x - v_c), (v_y - v_d)});
                    v_ctx.invoke(L"lineTo"_k, {(v_x + v_c), (v_y + v_d)});
                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_d), (v_y - v_c)});
                    v_ctx.invoke(L"lineTo"_k, {(v_x - v_d), (v_y + v_c)});
                }
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bg({L"xpFoldPlanes"_v, record({
        {L"name"_k, L"折り重なる面"_v},
        {L"en"_k, L"Folded Planes"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args37) mutable -> V {
            V v_rng = args37[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.05)})}});
        })},
        {L"draw"_k, formula([=](Arguments args38) mutable -> V {
            V v_env = args38[0];
            V v_Q = args38[1];
            V v_ctx = args38[2];
            V item39 = v_env;
            V v_W = item39[L"W"_k];
            V v_H = item39[L"H"_k];
            V v_sc = item39[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_t = v_env[L"t"_k];
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_Q[L"k"_k]);
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env, V(0.8)}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.002)}));
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"beginPath"_k);
                for(V v_j = V(0); V(v_j < V(3)); (v_j++)){
                    verifyBudget();
                    V v_a = (v_TAU * (((root[L"r"_k]({v_s, v_i, v_j}) * V(0.25)) + (v_j / V(3))) + (v_i * V(0.13))));
                    V v_rd = (V(0.5) + (V(0.4) * root[L"r"_k]({v_s, v_i, v_j, V(2)})));
                    V v_x = (v_W * ((V(0.5) + (V(std::cos((v_a).number())) * v_rd)) + (V(0.14) * root[L"noise1"_k]({((v_t * V(0.07)) + (v_j * V(3.1))), ((v_s + (v_i * V(7))) + v_j)}))));
                    V v_y = (v_H * ((V(0.5) + (V(std::sin((v_a).number())) * v_rd)) + (V(0.14) * root[L"noise1"_k]({((v_t * V(0.06)) + (v_j * V(5.3))), (((v_s + (v_i * V(11))) + v_j) + V(40))}))));
                    if(v_j){
                        v_ctx.invoke(L"lineTo"_k, {v_x, v_y});
                    }else{
                        v_ctx.invoke(L"moveTo"_k, {v_x, v_y});
                    }
                }
                v_ctx.invoke(L"closePath"_k);
                (v_ctx.at(L"fillStyle"_k) = v_A({(V(v_i == V(2)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), v_k}));
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(1.6))}));
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_bg({L"xpFlowLines"_v, record({
        {L"name"_k, L"流れる線"_v},
        {L"en"_k, L"Flow Lines"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1.2)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args40) mutable -> V {
            V v_rng = args40[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(16), V(24)})}, {L"horiz"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.13), V(0.16)})}});
        })},
        {L"draw"_k, formula([=](Arguments args41) mutable -> V {
            V v_env = args41[0];
            V v_Q = args41[1];
            V v_ctx = args41[2];
            V item42 = v_env;
            V v_W = item42[L"W"_k];
            V v_H = item42[L"H"_k];
            V v_sc = item42[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_t = v_env[L"t"_k];
            V v_hz = V(!V(!v_Q[L"horiz"_k]));
            V v_L = (v_hz ? v_W : v_H);
            V v_X = (v_hz ? v_H : v_W);
            V v_n = ([&](V t)->V{return bool(t) ? t : V(20);})(v_Q[L"n"_k]);
            V v_amp = (v_X * V(0.075));
            V v_ST = V(26);
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.11);})(v_Q[L"k"_k])}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.0022)}));
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = (-V(1)); V(v_i <= v_n); (v_i++)){
                verifyBudget();
                V v_base = (((v_i + V(0.5)) / v_n) * v_X);
                for(V v_q = V(0); V(v_q <= v_ST); (v_q++)){
                    verifyBudget();
                    V v_u = (v_q / v_ST);
                    V v_v = (v_base + (v_amp * (root[L"noise1"_k]({(((v_u * V(2.2)) + (v_t * V(0.12))) + (v_i * V(0.09))), v_s}) + (V(0.5) * root[L"noise1"_k]({(((v_u * V(5)) - (v_t * V(0.2))) + (v_i * V(0.05))), (v_s + V(9))})))));
                    V v_a = (v_u * v_L);
                    if(v_q){
                        v_ctx.invoke(L"lineTo"_k, {(v_hz ? v_a : v_v), (v_hz ? v_v : v_a)});
                    }else{
                        v_ctx.invoke(L"moveTo"_k, {(v_hz ? v_a : v_v), (v_hz ? v_v : v_a)});
                    }
                }
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bg({L"xpHorizonLines"_v, record({
        {L"name"_k, L"遠近の横線"_v},
        {L"en"_k, L"Depth Rules"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args43) mutable -> V {
            V v_rng = args43[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.42), V(0.6)})})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.06)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.085), V(0.11)})}});
        })},
        {L"draw"_k, formula([=](Arguments args44) mutable -> V {
            V v_env = args44[0];
            V v_Q = args44[1];
            V v_ctx = args44[2];
            V item45 = v_env;
            V v_W = item45[L"W"_k];
            V v_H = item45[L"H"_k];
            V v_sc = item45[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_e = v_fadeIn({v_env});
            V v_n = V(9);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.09);})(v_Q[L"k"_k]);
            V v_y0 = (v_H * (([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cy"_k]) + (V(0.04) * V(std::sin(((v_t * V(0.19))).number())))));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_p = v_wrap({((v_i / v_n) + (v_t * ([&](V t)->V{return bool(t) ? t : V(0.045);})(v_Q[L"spd"_k]))), V(1)});
                V v_d = ((v_H * V(0.66)) * V(std::pow((v_p).number(), (V(2.3)).number())));
                V v_lw = maximum({V(1.5), ((v_U * V(0.011)) * v_p)});
                (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], ((v_k * minimum({V(1), (v_p * V(4))})) * (V(1) - root[L"smooth"_k]({V(0.8), V(1), v_p})))}));
                v_ctx.invoke(L"fillRect"_k, {V(0), ((v_y0 + v_d) - (v_lw / V(2))), v_W, v_lw});
                v_ctx.invoke(L"fillRect"_k, {V(0), ((v_y0 - v_d) - (v_lw / V(2))), v_W, v_lw});
            }
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"accent"_k], V(0.22)}));
            v_ctx.invoke(L"fillRect"_k, {((v_W * V(0.5)) * (V(1) - v_e)), (v_y0 - V(1)), (v_W * v_e), V(2)});
            return {};
        })}
    })});
    v_bg({L"xpDialTicks"_v, record({
        {L"name"_k, L"目盛りの輪"_v},
        {L"en"_k, L"Dial Ticks"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args46) mutable -> V {
            V v_rng = args46[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"cx"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.18), V(0.82)})})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.62)})})}, {L"spd"_k, ([&]()->V{V before11721=v_rng.invoke(L"range"_k, {V(1.5), V(3)});return before11721 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.17), V(0.21)})}});
        })},
        {L"draw"_k, formula([=](Arguments args47) mutable -> V {
            V v_env = args47[0];
            V v_Q = args47[1];
            V v_ctx = args47[2];
            V item48 = v_env;
            V v_W = item48[L"W"_k];
            V v_H = item48[L"H"_k];
            V v_sc = item48[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_cx = (v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cx"_k]));
            V v_cy = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cy"_k]));
            V v_NS = list({V(48), V(72), V(120), V(180)});
            V v_RS = list({V(0.3), V(0.47), V(0.7), V(1.02)});
            V v_SP = list({V(1), (-V(0.6)), V(0.35), (-V(0.2))});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.12);})(v_Q[L"k"_k])}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.0034)}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_r = V(0); V(v_r < V(4)); (v_r++)){
                verifyBudget();
                V v_N = v_NS[v_r];
                V v_R = ((v_U * v_RS[v_r]) * (V(0.85) + (V(0.15) * v_e)));
                V v_rot = (((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(2);})(v_Q[L"spd"_k])) * v_SP[v_r]) * v_DEG);
                for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                    verifyBudget();
                    V v_a = (v_rot + ((v_i / v_N) * v_TAU));
                    V v_c = V(std::cos((v_a).number()));
                    V v_d = V(std::sin((v_a).number()));
                    V v_len = (v_U * ((v_i % V(6)) ? V(0.016) : V(0.04)));
                    v_ctx.invoke(L"moveTo"_k, {(v_cx + (v_c * v_R)), (v_cy + (v_d * v_R))});
                    v_ctx.invoke(L"lineTo"_k, {(v_cx + (v_c * (v_R + v_len))), (v_cy + (v_d * (v_R + v_len)))});
                }
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bg({L"xpSineWeave"_v, record({
        {L"name"_k, L"編む波線"_v},
        {L"en"_k, L"Woven Waves"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args49) mutable -> V {
            V v_rng = args49[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.12), V(0.15)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.45)})}});
        })},
        {L"draw"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_Q = args50[1];
            V v_ctx = args50[2];
            V item51 = v_env;
            V v_W = item51[L"W"_k];
            V v_H = item51[L"H"_k];
            V v_sc = item51[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_t = v_env[L"t"_k];
            V v_nb = (V(v_H > v_W) ? V(5) : V(3));
            V v_amp = ((v_H / v_nb) * V(0.3));
            V v_ST = V(44);
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_Q[L"k"_k])}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.0035)}));
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_b = V(0); V(v_b < v_nb); (v_b++)){
                verifyBudget();
                V v_cy = ((v_H * (v_b + V(0.5))) / v_nb);
                V v_kx = (v_TAU * (V(1.3) + (V(1.2) * root[L"r"_k]({v_s, v_b}))));
                V v_ph = ((root[L"r"_k]({v_s, v_b, V(2)}) * v_TAU) + ((v_t * ([&](V t)->V{return bool(t) ? t : V(0.3);})(v_Q[L"spd"_k])) * ((v_b % V(2)) ? (-V(1)) : V(1))));
                for(V v_sg = (-V(1)); V(v_sg <= V(1)); (v_sg += V(2))){
                    verifyBudget();
                    for(V v_q = V(0); V(v_q <= v_ST); (v_q++)){
                        verifyBudget();
                        V v_u = (v_q / v_ST);
                        V v_y = (v_cy + (((v_sg * v_amp) * V(std::sin((((v_u * v_kx) + v_ph)).number()))) * (V(0.75) + (V(0.25) * V(std::sin(((((v_u * V(3.1)) + (v_t * V(0.2))) + v_b)).number()))))));
                        if(v_q){
                            v_ctx.invoke(L"lineTo"_k, {(v_u * v_W), v_y});
                        }else{
                            v_ctx.invoke(L"moveTo"_k, {V(0), v_y});
                        }
                    }
                }
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bg({L"xpLissajous"_v, record({
        {L"name"_k, L"リサージュ"_v},
        {L"en"_k, L"Lissajous Curve"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args52) mutable -> V {
            V v_rng = args52[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"ab"_k, v_rng.invoke(L"pick"_k, {list({list({V(3), V(2)}), list({V(5), V(4)}), list({V(3), V(4)}), list({V(5), V(3)}), list({V(2), V(1)})})})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.14)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.14), V(0.17)})}});
        })},
        {L"draw"_k, formula([=](Arguments args53) mutable -> V {
            V v_env = args53[0];
            V v_Q = args53[1];
            V v_ctx = args53[2];
            V item54 = v_env;
            V v_W = item54[L"W"_k];
            V v_H = item54[L"H"_k];
            V v_sc = item54[L"sc"_k];
            V v_e = v_fadeIn({v_env, V(1)});
            V v_ab = ([&](V t)->V{return bool(t) ? t : list({V(3), V(2)});})(v_Q[L"ab"_k]);
            V v_N = V(260);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.12);})(v_Q[L"k"_k]);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_rx = (v_W * V(0.46));
            V v_ry = (v_H * V(0.44));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.0026)}));
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            for(V v_c = V(0); V(v_c < V(2)); (v_c++)){
                verifyBudget();
                V v_dl = (((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_Q[L"spd"_k])) - (v_c * V(0.35))) + (([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(6)));
                (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * (v_c ? V(0.45) : V(1)))}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(0); V(v_i <= (v_N * v_e)); (v_i++)){
                    verifyBudget();
                    V v_th = ((v_i / v_N) * v_TAU);
                    V v_x = (v_cx + (v_rx * V(std::sin((((v_ab[V(0)] * v_th) + v_dl)).number()))));
                    V v_y = (v_cy + (v_ry * V(std::sin(((v_ab[V(1)] * v_th)).number()))));
                    if(v_i){
                        v_ctx.invoke(L"lineTo"_k, {v_x, v_y});
                    }else{
                        v_ctx.invoke(L"moveTo"_k, {v_x, v_y});
                    }
                }
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_bg({L"xpPendulums"_v, record({
        {L"name"_k, L"振り子の糸"_v},
        {L"en"_k, L"Pendulum Strings"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args55) mutable -> V {
            V v_rng = args55[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.15), V(0.19)})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(5), V(9)})}});
        })},
        {L"draw"_k, formula([=](Arguments args56) mutable -> V {
            V v_env = args56[0];
            V v_Q = args56[1];
            V v_ctx = args56[2];
            V item57 = v_env;
            V v_W = item57[L"W"_k];
            V v_H = item57[L"H"_k];
            V v_sc = item57[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_n = minimum({V(18), round((v_W / (v_U * V(0.14))))});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.11);})(v_Q[L"k"_k]);
            V v_pts = list({});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], v_k}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.002)}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_x = ((v_W * ((v_i + V(0.5)) + (V(0.3) * root[L"rs"_k]({v_s, v_i, V(1)})))) / v_n);
                V v_L = ((v_H * (V(0.28) + (V(0.55) * root[L"r"_k]({v_s, v_i, V(2)})))) * v_e);
                V v_a = ((([&](V t)->V{return bool(t) ? t : V(7);})(v_Q[L"amp"_k]) * v_DEG) * V(std::sin(((((v_t * V(0.9)) / V(std::sqrt(((V(0.3) + (v_L / v_H))).number()))) + (root[L"r"_k]({v_s, v_i, V(3)}) * v_TAU))).number())));
                V v_ex = (v_x + (V(std::sin((v_a).number())) * v_L));
                V v_ey = (V(std::cos((v_a).number())) * v_L);
                v_ctx.invoke(L"moveTo"_k, {v_x, V(0)});
                v_ctx.invoke(L"lineTo"_k, {v_ex, v_ey});
                v_pts.invoke(L"push"_k, {v_ex, v_ey, (v_U * (V(0.008) + (V(0.01) * root[L"r"_k]({v_s, v_i, V(4)}))))});
            }
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(1.3))}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_pts[L"length"_k]); (v_i += V(3))){
                verifyBudget();
                v_dot({v_ctx, v_pts[v_i], v_pts[(v_i + V(1))], v_pts[(v_i + V(2))]});
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpOrbits"_v, record({
        {L"name"_k, L"軌道"_v},
        {L"en"_k, L"Orbits"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args58) mutable -> V {
            V v_rng = args58[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(28)), V(28)})}, {L"cx"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.36), V(0.64)})})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.4)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.15), V(0.19)})}});
        })},
        {L"draw"_k, formula([=](Arguments args59) mutable -> V {
            V v_env = args59[0];
            V v_Q = args59[1];
            V v_ctx = args59[2];
            V item60 = v_env;
            V v_W = item60[L"W"_k];
            V v_H = item60[L"H"_k];
            V v_sc = item60[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.11);})(v_Q[L"k"_k]);
            V v_big = maximum({v_W, v_H});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            v_ctx.invoke(L"translate"_k, {(v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cx"_k])), (v_H * V(0.5))});
            v_ctx.invoke(L"rotate"_k, {((([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"tilt"_k]) * v_DEG) + (V(v_H > v_W) ? (V(90) * v_DEG) : V(0)))});
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], v_k}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.002)}));
            v_ctx.invoke(L"beginPath"_k);
            V v_pl = list({});
            for(V v_i = V(0); V(v_i < V(5)); (v_i++)){
                verifyBudget();
                V v_rx = ((v_big * (V(0.16) + (V(0.13) * v_i))) * (V(0.8) + (V(0.2) * v_e)));
                V v_ry = (v_rx * V(0.36));
                V v_a = ((((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.3);})(v_Q[L"spd"_k])) / (V(0.6) + (v_i * V(0.5)))) * ((v_i % V(2)) ? (-V(1)) : V(1))) + (root[L"r"_k]({v_s, v_i}) * v_TAU));
                v_ctx.invoke(L"moveTo"_k, {v_rx, V(0)});
                v_ctx.invoke(L"ellipse"_k, {V(0), V(0), v_rx, v_ry, V(0), V(0), v_TAU});
                v_pl.invoke(L"push"_k, {(V(std::cos((v_a).number())) * v_rx), (V(std::sin((v_a).number())) * v_ry), (v_U * (V(0.009) + (V(0.008) * root[L"r"_k]({v_s, v_i, V(2)}))))});
            }
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(0.6))}));
            v_ctx.invoke(L"beginPath"_k);
            v_dot({v_ctx, V(0), V(0), (v_U * V(0.035))});
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"accent"_k], V(0.45)}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_pl[L"length"_k]); (v_i += V(3))){
                verifyBudget();
                v_dot({v_ctx, v_pl[v_i], v_pl[(v_i + V(1))], v_pl[(v_i + V(2))]});
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpMarchDash"_v, record({
        {L"name"_k, L"流れる破線"_v},
        {L"en"_k, L"Marching Dashes"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args61) mutable -> V {
            V v_rng = args61[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(9), V(13)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.03), V(0.06)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.13)})}});
        })},
        {L"draw"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_Q = args62[1];
            V v_ctx = args62[2];
            V item63 = v_env;
            V v_W = item63[L"W"_k];
            V v_H = item63[L"H"_k];
            V v_sc = item63[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(11);})(v_Q[L"n"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_Q[L"k"_k]);
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.005)}));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_y = ((v_H * (v_i + V(0.5))) / v_n);
                V v_d = (v_U * (V(0.04) + (V(0.24) * root[L"r"_k]({v_s, v_i}))));
                V v_g = (v_d * (V(0.5) + root[L"r"_k]({v_s, v_i, V(2)})));
                v_ctx.invoke(L"setLineDash"_k, {list({v_d, v_g})});
                (v_ctx.at(L"lineDashOffset"_k) = ((((((-v_env[L"t"_k]) * v_U) * ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_Q[L"spd"_k])) * ((v_i % V(2)) ? (-V(1)) : V(1))) * (V(0.5) + (V(1.5) * root[L"r"_k]({v_s, v_i, V(3)})))) + (root[L"r"_k]({v_s, v_i, V(4)}) * (v_d + v_g))));
                (v_ctx.at(L"strokeStyle"_k) = v_A({(V(v_i == (v_s % v_n)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (v_k * (V(0.7) + (V(0.7) * root[L"r"_k]({v_s, v_i, V(5)}))))}));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {V(0), v_y});
                v_ctx.invoke(L"lineTo"_k, {v_W, v_y});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_bg({L"xpDepthGrid"_v, record({
        {L"name"_k, L"迫る方眼"_v},
        {L"en"_k, L"Zooming Grid"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args64) mutable -> V {
            V v_rng = args64[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.06)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.13)})}});
        })},
        {L"draw"_k, formula([=](Arguments args65) mutable -> V {
            V v_env = args65[0];
            V v_Q = args65[1];
            V v_ctx = args65[2];
            V item66 = v_env;
            V v_W = item66[L"W"_k];
            V v_H = item66[L"H"_k];
            V v_sc = item66[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_base = (v_U * V(0.1));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_e = v_fadeIn({v_env});
            for(V v_l = V(0); V(v_l < V(3)); (v_l++)){
                verifyBudget();
                V v_p = v_wrap({((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.045);})(v_Q[L"spd"_k])) + (v_l / V(3))), V(1)});
                V v_cell = (v_base * V(std::pow((V(2)).number(), (v_p).number())));
                V v_lw = maximum({V(1.2), ((v_U * V(0.0016)) * (V(1) + v_p))});
                V v_nx = minimum({V(16), V(std::ceil(((v_cx / v_cell)).number()))});
                V v_ny = minimum({V(16), V(std::ceil(((v_cy / v_cell)).number()))});
                (v_ctx.at(L"globalAlpha"_k) = v_e);
                (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (([&](V t)->V{return bool(t) ? t : V(0.11);})(v_Q[L"k"_k]) * V(std::sin(((V(3.141592653589793) * v_p)).number())))}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = (-v_nx); V(v_i <= v_nx); (v_i++)){
                    verifyBudget();
                    v_ctx.invoke(L"rect"_k, {((v_cx + ((v_i + V(0.5)) * v_cell)) - (v_lw / V(2))), V(0), v_lw, v_H});
                }
                for(V v_j = (-v_ny); V(v_j <= v_ny); (v_j++)){
                    verifyBudget();
                    v_ctx.invoke(L"rect"_k, {V(0), ((v_cy + ((v_j + V(0.5)) * v_cell)) - (v_lw / V(2))), v_W, v_lw});
                }
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_bg({L"xpStringArt"_v, record({
        {L"name"_k, L"糸の曲線"_v},
        {L"en"_k, L"String Curves"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args67) mutable -> V {
            V v_rng = args67[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"diag"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.07)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.13)})}});
        })},
        {L"draw"_k, formula([=](Arguments args68) mutable -> V {
            V v_env = args68[0];
            V v_Q = args68[1];
            V v_ctx = args68[2];
            V item69 = v_env;
            V v_W = item69[L"W"_k];
            V v_H = item69[L"H"_k];
            V v_sc = item69[L"sc"_k];
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_N = V(22);
            V v_fr = v_wrap({(v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.05);})(v_Q[L"spd"_k])), V(1)});
            V v_cs = (v_Q[L"diag"_k] ? list({list({V(0), V(0), V(1), V(1)}), list({v_W, v_H, (-V(1)), (-V(1))})}) : list({list({v_W, V(0), (-V(1)), V(1)}), list({V(0), v_H, V(1), (-V(1))})}));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.11);})(v_Q[L"k"_k])}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.0018)}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_c = V(0); V(v_c < V(2)); (v_c++)){
                verifyBudget();
                V item70 = v_cs[v_c];
                V v_x0 = item70[0u];
                V v_y0 = item70[1u];
                V v_dx = item70[2u];
                V v_dy = item70[3u];
                V v_Lx = ((v_W * V(0.85)) * v_e);
                V v_Ly = ((v_H * V(0.85)) * v_e);
                for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                    verifyBudget();
                    V v_u = ((v_i + (v_c ? (V(1) - v_fr) : v_fr)) / v_N);
                    v_ctx.invoke(L"moveTo"_k, {v_x0, (v_y0 + ((v_dy * v_Ly) * (V(1) - v_u)))});
                    v_ctx.invoke(L"lineTo"_k, {(v_x0 + ((v_dx * v_Lx) * v_u)), v_y0});
                }
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bg({L"xpDotSheet"_v, record({
        {L"name"_k, L"波打つ点の面"_v},
        {L"en"_k, L"Waving Dot Sheet"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"plan"_k, formula([=](Arguments args71) mutable -> V {
            V v_rng = args71[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"top"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.2)})}});
        })},
        {L"draw"_k, formula([=](Arguments args72) mutable -> V {
            V v_env = args72[0];
            V v_Q = args72[1];
            V v_ctx = args72[2];
            V item73 = v_env;
            V v_W = item73[L"W"_k];
            V v_H = item73[L"H"_k];
            V v_sc = item73[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_cols = V(26);
            V v_rows = V(12);
            if(v_Q[L"top"_k]){
                v_ctx.invoke(L"translate"_k, {V(0), v_H});
                v_ctx.invoke(L"scale"_k, {V(1), (-V(1))});
            }
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.18);})(v_Q[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                V v_f = (v_j / (v_rows - V(1)));
                V v_near = (V(1) - v_f);
                V v_yb = (v_H * (V(0.4) + (V(0.58) * V(std::pow((v_near).number(), (V(1.7)).number())))));
                V v_sz = (V(0.4) + (V(0.6) * v_near));
                for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_h = (V(std::sin(((((v_i * V(0.45)) + (v_t * V(0.9))) + (v_j * V(0.2)))).number())) * V(std::cos((((v_j * V(0.6)) - (v_t * V(0.5)))).number())));
                    v_dot({v_ctx, ((v_W * ((-V(0.06)) + ((V(1.12) * v_i) / (v_cols - V(1))))) + ((v_U * V(0.02)) * v_j)), (v_yb - (((v_h * v_U) * V(0.04)) * v_sz)), (((v_U * V(0.0065)) * v_sz) * (V(1) + (V(0.45) * v_h)))});
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpWindStreaks"_v, record({
        {L"name"_k, L"風の筋"_v},
        {L"en"_k, L"Wind Streaks"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args74) mutable -> V {
            V v_rng = args74[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"ang"_k, v_rng.invoke(L"range"_k, {(-V(10)), V(10)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.09)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.17), V(0.21)})}});
        })},
        {L"draw"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V v_Q = args75[1];
            V v_ctx = args75[2];
            V item76 = v_env;
            V v_W = item76[L"W"_k];
            V v_H = item76[L"H"_k];
            V v_sc = item76[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_D = V(std::hypot((v_W).number(), (v_H).number()));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.11);})(v_Q[L"k"_k]);
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {(([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"ang"_k]) * v_DEG)});
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            for(V v_b = V(0); V(v_b < V(3)); (v_b++)){
                verifyBudget();
                V v_d = ((v_b + V(1)) / V(3));
                (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * (V(0.45) + (V(0.55) * v_d)))}));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1.2), ((v_U * V(0.0018)) * (V(1) + (v_d * V(1.4))))}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(0); V(v_i < V(14)); (v_i++)){
                    verifyBudget();
                    V v_len = ((v_U * (V(0.05) + (V(0.16) * v_d))) * (V(0.6) + (V(0.8) * root[L"r"_k]({v_s, v_b, v_i, V(1)}))));
                    V v_x = ((v_wrap({((root[L"r"_k]({v_s, v_b, v_i, V(2)}) * (v_D + v_len)) + ((((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]) * v_t) * v_D) * ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_Q[L"spd"_k])) * (V(0.4) + v_d))), (v_D + v_len)}) - (v_D / V(2))) - v_len);
                    V v_y = (((root[L"r"_k]({v_s, v_b, v_i, V(3)}) - V(0.5)) * v_D) + ((v_U * V(0.012)) * V(std::sin((((v_t * V(0.8)) + v_i)).number()))));
                    v_ctx.invoke(L"moveTo"_k, {v_x, v_y});
                    v_ctx.invoke(L"lineTo"_k, {(v_x + v_len), v_y});
                }
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_bg({L"xpPlexus"_v, record({
        {L"name"_k, L"点と線の網"_v},
        {L"en"_k, L"Node Network"_v},
        {L"tags"_k, list({L"glitch"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args77) mutable -> V {
            V v_rng = args77[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(20), V(26)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.25)})}});
        })},
        {L"draw"_k, formula([=](Arguments args78) mutable -> V {
            V v_env = args78[0];
            V v_Q = args78[1];
            V v_ctx = args78[2];
            V item79 = v_env;
            V v_W = item79[L"W"_k];
            V v_H = item79[L"H"_k];
            V v_sc = item79[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_n = minimum({V(28), ([&](V t)->V{return bool(t) ? t : V(24);})(v_Q[L"n"_k])});
            V v_D = (maximum({v_W, v_H}) * V(0.24));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.13);})(v_Q[L"k"_k]);
            V v_xs = list({});
            V v_ys = list({});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_xs.invoke(L"push"_k, {((v_W * ((root[L"r"_k]({v_s, v_i, V(1)}) * V(1.1)) - V(0.05))) + ((v_U * V(0.07)) * V(std::sin((((v_t * (V(0.15) + (V(0.2) * root[L"r"_k]({v_s, v_i, V(3)})))) + (root[L"r"_k]({v_s, v_i, V(4)}) * v_TAU))).number()))))});
                v_ys.invoke(L"push"_k, {((v_H * ((root[L"r"_k]({v_s, v_i, V(2)}) * V(1.1)) - V(0.05))) + ((v_U * V(0.07)) * V(std::cos((((v_t * (V(0.13) + (V(0.2) * root[L"r"_k]({v_s, v_i, V(5)})))) + (root[L"r"_k]({v_s, v_i, V(6)}) * v_TAU))).number()))))});
            }
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.0018)}));
            for(V v_b = V(0); V(v_b < V(3)); (v_b++)){
                verifyBudget();
                (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], ((v_k * (v_b + V(1))) / V(3))}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    for(V v_j = (v_i + V(1)); V(v_j < v_n); (v_j++)){
                        verifyBudget();
                        V v_d = V(std::hypot(((v_xs[v_i] - v_xs[v_j])).number(), ((v_ys[v_i] - v_ys[v_j])).number()));
                        if(V(v_d >= v_D)){
                            continue;
                        }
                        if(V(minimum({V(2), V(std::floor((((V(1) - (v_d / v_D)) * V(3))).number()))}) == v_b)){
                            v_ctx.invoke(L"moveTo"_k, {v_xs[v_i], v_ys[v_i]});
                            v_ctx.invoke(L"lineTo"_k, {v_xs[v_j], v_ys[v_j]});
                        }
                    }
                }
                v_ctx.invoke(L"stroke"_k);
            }
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(1.5))}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_dot({v_ctx, v_xs[v_i], v_ys[v_i], (v_U * V(0.005))});
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpPhyllo"_v, record({
        {L"name"_k, L"螺旋の点"_v},
        {L"en"_k, L"Seed Spiral"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args80) mutable -> V {
            V v_rng = args80[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"cx"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.2), V(0.8)})})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.7)})})}, {L"spd"_k, ([&]()->V{V before22967=v_rng.invoke(L"range"_k, {V(1.2), V(2.4)});return before22967 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.13), V(0.16)})}});
        })},
        {L"draw"_k, formula([=](Arguments args81) mutable -> V {
            V v_env = args81[0];
            V v_Q = args81[1];
            V v_ctx = args81[2];
            V item82 = v_env;
            V v_W = item82[L"W"_k];
            V v_H = item82[L"H"_k];
            V v_sc = item82[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_N = V(380);
            V v_cx = (v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cx"_k]));
            V v_cy = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cy"_k]));
            V v_c = ((V(std::hypot((v_W).number(), (v_H).number())) * V(0.72)) / V(std::sqrt((v_N).number())));
            V v_rot = ((v_t * ([&](V t)->V{return bool(t) ? t : V(1.6);})(v_Q[L"spd"_k])) * v_DEG);
            V v_GA = (V(137.508) * v_DEG);
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.14);})(v_Q[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(1); V(v_i < (v_N * v_e)); (v_i++)){
                verifyBudget();
                V v_q = V(std::sqrt((v_i).number()));
                V v_r = (v_c * v_q);
                V v_a = ((v_i * v_GA) + v_rot);
                V v_x = (v_cx + (V(std::cos((v_a).number())) * v_r));
                V v_y = (v_cy + (V(std::sin((v_a).number())) * v_r));
                if(([&](V t)->V{return bool(t) ? t : V(v_y > (v_H + V(20)));})(([&](V t)->V{return bool(t) ? t : V(v_x > (v_W + V(20)));})(([&](V t)->V{return bool(t) ? t : V(v_y < (-V(20)));})(V(v_x < (-V(20))))))){
                    continue;
                }
                v_dot({v_ctx, v_x, v_y, ((v_U * V(0.0095)) * (V(0.75) + (V(0.45) * V(std::sin((((v_t * V(0.8)) - (v_q * V(0.6)))).number())))))});
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpBlinkCells"_v, record({
        {L"name"_k, L"明滅タイル"_v},
        {L"en"_k, L"Blinking Cells"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args83) mutable -> V {
            V v_rng = args83[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"cell"_k, v_rng.invoke(L"range"_k, {V(0.085), V(0.11)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.1)})}});
        })},
        {L"draw"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V v_Q = args84[1];
            V v_ctx = args84[2];
            V item85 = v_env;
            V v_W = item85[L"W"_k];
            V v_H = item85[L"H"_k];
            V v_sc = item85[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_cell = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.095);})(v_Q[L"cell"_k]));
            V v_gap = (v_cell * V(0.06));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.09);})(v_Q[L"k"_k]);
            V v_nx = minimum({V(28), V(std::ceil(((v_W / v_cell)).number()))});
            V v_ny = minimum({V(28), V(std::ceil(((v_H / v_cell)).number()))});
            V v_ox = ((v_W - (v_nx * v_cell)) / V(2));
            V v_oy = ((v_H - (v_ny * v_cell)) / V(2));
            V v_B = list({list({}), list({}), list({})});
            for(V v_j = V(0); V(v_j < v_ny); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_nx); (v_i++)){
                    verifyBudget();
                    V v_v = (root[L"noise1"_k]({((v_t * V(0.45)) + (root[L"r"_k]({v_s, v_i, v_j}) * V(60))), (((v_s + (v_i * V(31))) + (v_j * V(17))) % V(9973))}) - V(0.3));
                    if(V(v_v > V(0))){
                        v_B[minimum({V(2), V(std::floor(((v_v * V(6))).number()))})].invoke(L"push"_k, {((v_ox + (v_i * v_cell)) + v_gap), ((v_oy + (v_j * v_cell)) + v_gap)});
                    }
                }
            }
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            for(V v_b = V(0); V(v_b < V(3)); (v_b++)){
                verifyBudget();
                V v_L = v_B[v_b];
                if(V(!v_L[L"length"_k])){
                    continue;
                }
                (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], ((v_k * (v_b + V(1))) / V(3))}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(0); V(v_i < v_L[L"length"_k]); (v_i += V(2))){
                    verifyBudget();
                    v_ctx.invoke(L"rect"_k, {v_L[v_i], v_L[(v_i + V(1))], (v_cell - (v_gap * V(2))), (v_cell - (v_gap * V(2)))});
                }
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_bg({L"xpDriftMarks"_v, record({
        {L"name"_k, L"漂う記号"_v},
        {L"en"_k, L"Drifting Marks"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args86) mutable -> V {
            V v_rng = args86[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(14), V(20)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.2)})}});
        })},
        {L"draw"_k, formula([=](Arguments args87) mutable -> V {
            V v_env = args87[0];
            V v_Q = args87[1];
            V v_ctx = args87[2];
            V item88 = v_env;
            V v_W = item88[L"W"_k];
            V v_H = item88[L"H"_k];
            V v_sc = item88[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_n = minimum({V(24), ([&](V t)->V{return bool(t) ? t : V(16);})(v_Q[L"n"_k])});
            V v_M = (v_U * V(0.1));
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.13);})(v_Q[L"k"_k])}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.003)}));
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_r = (v_U * (V(0.018) + (V(0.03) * root[L"r"_k]({v_s, v_i, V(1)}))));
                V v_x = (v_wrap({((root[L"r"_k]({v_s, v_i, V(2)}) * (v_W + (v_M * V(2)))) + (((v_t * v_U) * V(0.02)) * root[L"rs"_k]({v_s, v_i, V(3)}))), (v_W + (v_M * V(2)))}) - v_M);
                V v_y = (v_wrap({((root[L"r"_k]({v_s, v_i, V(4)}) * (v_H + (v_M * V(2)))) + (((v_t * v_U) * V(0.014)) * root[L"rs"_k]({v_s, v_i, V(5)}))), (v_H + (v_M * V(2)))}) - v_M);
                V v_a = (((v_t * V(0.3)) * root[L"rs"_k]({v_s, v_i, V(6)})) + (root[L"r"_k]({v_s, v_i, V(7)}) * v_TAU));
                V v_ty = (root[L"h"_k]({v_s, v_i, V(8)}) % V(4));
                if(V(v_ty == V(0))){
                    v_dot({v_ctx, v_x, v_y, v_r});
                }else{
                    if(V(v_ty == V(1))){
                        V v_c = (V(std::cos((v_a).number())) * v_r);
                        V v_d = (V(std::sin((v_a).number())) * v_r);
                        v_ctx.invoke(L"moveTo"_k, {(v_x - v_c), (v_y - v_d)});
                        v_ctx.invoke(L"lineTo"_k, {(v_x + v_c), (v_y + v_d)});
                        v_ctx.invoke(L"moveTo"_k, {(v_x + v_d), (v_y - v_c)});
                        v_ctx.invoke(L"lineTo"_k, {(v_x - v_d), (v_y + v_c)});
                    }else{
                        v_polyPath({v_ctx, v_x, v_y, (v_r * V(1.15)), (V(v_ty == V(2)) ? V(3) : V(4)), v_a});
                    }
                }
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bg({L"xpRingDots"_v, record({
        {L"name"_k, L"巡る点の輪"_v},
        {L"en"_k, L"Circling Dots"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args89) mutable -> V {
            V v_rng = args89[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"spd"_k, ([&]()->V{V before26135=v_rng.invoke(L"range"_k, {V(5), V(9)});return before26135 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.6)})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.14), V(0.17)})}});
        })},
        {L"draw"_k, formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V v_Q = args90[1];
            V v_ctx = args90[2];
            V item91 = v_env;
            V v_W = item91[L"W"_k];
            V v_H = item91[L"H"_k];
            V v_sc = item91[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cy"_k]));
            V v_rings = minimum({V(9), V(std::ceil((((V(std::hypot((v_W).number(), (v_H).number())) / V(2)) / (v_U * V(0.135)))).number()))});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.15);})(v_Q[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_r = V(0); V(v_r < v_rings); (v_r++)){
                verifyBudget();
                V v_R = ((v_U * (V(0.16) + (V(0.135) * v_r))) * (V(0.8) + (V(0.2) * v_e)));
                V v_N = (V(8) + (v_r * V(8)));
                V v_rot = ((((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"spd"_k])) * v_DEG) / (V(1) + (v_r * V(0.6)))) * ((v_r % V(2)) ? (-V(1)) : V(1)));
                for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                    verifyBudget();
                    V v_a = (v_rot + ((v_i / v_N) * v_TAU));
                    v_dot({v_ctx, (v_cx + (V(std::cos((v_a).number())) * v_R)), (v_cy + (V(std::sin((v_a).number())) * v_R)), (v_U * ((v_i % V(4)) ? V(0.0055) : V(0.01)))});
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpTwinDiscs"_v, record({
        {L"name"_k, L"重なる円"_v},
        {L"en"_k, L"Overlapping Discs"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1.2)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args92) mutable -> V {
            V v_rng = args92[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.055)})}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}});
        })},
        {L"draw"_k, formula([=](Arguments args93) mutable -> V {
            V v_env = args93[0];
            V v_Q = args93[1];
            V v_ctx = args93[2];
            V item94 = v_env;
            V v_W = item94[L"W"_k];
            V v_H = item94[L"H"_k];
            V v_sc = item94[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.045);})(v_Q[L"k"_k]);
            V v_ph = ([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"ph"_k]);
            V v_R = ((v_U * V(0.56)) * (V(0.8) + (V(0.2) * v_e)));
            V v_v = V(v_H > v_W);
            V v_a = (V(0.2) + (V(0.07) * V(std::sin((((v_t * V(0.21)) + v_ph)).number()))));
            V v_b = (V(0.09) * V(std::cos((((v_t * V(0.17)) + v_ph)).number())));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], v_k}));
            v_ctx.invoke(L"beginPath"_k);
            v_dot({v_ctx, (v_W * (V(0.5) - (v_v ? v_b : v_a))), (v_H * (V(0.5) - (v_v ? v_a : v_b))), v_R});
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"accent"_k], (v_k * V(1.3))}));
            v_ctx.invoke(L"beginPath"_k);
            v_dot({v_ctx, (v_W * (V(0.5) + (v_v ? v_b : v_a))), (v_H * (V(0.5) + (v_v ? v_a : v_b))), (v_R * V(0.9))});
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpLeanVignette"_v, record({
        {L"name"_k, L"傾く周辺の影"_v},
        {L"en"_k, L"Leaning Vignette"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args95) mutable -> V {
            V v_rng = args95[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"spd"_k, ([&]()->V{V before27879=v_rng.invoke(L"range"_k, {V(0.18), V(0.3)});return before27879 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.8), V(1.1)})}});
        })},
        {L"draw"_k, formula([=](Arguments args96) mutable -> V {
            V v_env = args96[0];
            V v_Q = args96[1];
            V v_ctx = args96[2];
            V item97 = v_env;
            V v_W = item97[L"W"_k];
            V v_H = item97[L"H"_k];
            V v_sc = item97[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_a = ((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.22);})(v_Q[L"spd"_k])) + (([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(6)));
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_cx = (v_W * (V(0.5) + (V(0.24) * V(std::cos((v_a).number())))));
            V v_cy = (v_H * (V(0.5) + (V(0.24) * V(std::sin((v_a).number())))));
            V v_R = (V(std::hypot((v_W).number(), (v_H).number())) * V(0.86));
            V v_k = ((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"k"_k]) * v_e) * (v_dk ? V(0.5) : V(0.16)));
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, (v_U * V(0.3)), v_cx, v_cy, v_R});
            v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0)"_v});
            v_g.invoke(L"addColorStop"_k, {V(0.55), (L"rgba(0,0,0,"_v + string((v_k * V(0.4)).invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
            v_g.invoke(L"addColorStop"_k, {V(1), (L"rgba(0,0,0,"_v + string(v_k.invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
            V v_g2 = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, (v_U * V(0.6))});
            v_g2.invoke(L"addColorStop"_k, {V(0), v_A({v_lightOf({v_sc}), (V(0.07) * v_e)})});
            v_g2.invoke(L"addColorStop"_k, {V(1), v_A({v_lightOf({v_sc}), V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g2);
            v_ctx.invoke(L"fillRect"_k, {(v_cx - (v_U * V(0.6))), (v_cy - (v_U * V(0.6))), (v_U * V(1.2)), (v_U * V(1.2))});
            return {};
        })}
    })});
    v_bg({L"xpCapsules"_v, record({
        {L"name"_k, L"滑るカプセル"_v},
        {L"en"_k, L"Sliding Capsules"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args98) mutable -> V {
            V v_rng = args98[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({(-V(32)), (-V(20)), V(20), V(32)})})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.02), V(0.035)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.055)})}});
        })},
        {L"draw"_k, formula([=](Arguments args99) mutable -> V {
            V v_env = args99[0];
            V v_Q = args99[1];
            V v_ctx = args99[2];
            V item100 = v_env;
            V v_W = item100[L"W"_k];
            V v_H = item100[L"H"_k];
            V v_sc = item100[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.045);})(v_Q[L"k"_k]);
            V v_D = V(std::hypot((v_W).number(), (v_H).number()));
            V v_hh = (v_U * V(0.17));
            V v_gapY = (v_U * V(0.27));
            V v_Lp = (v_U * V(1.7));
            V v_nl = minimum({V(6), V(std::ceil((((v_D / V(2)) / v_gapY)).number()))});
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {(([&](V t)->V{return bool(t) ? t : V(20);})(v_Q[L"ang"_k]) * v_DEG)});
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.003)}));
            for(V v_j = (-v_nl); V(v_j <= v_nl); (v_j++)){
                verifyBudget();
                V v_len = (v_U * (V(0.55) + (V(0.75) * root[L"r"_k]({v_s, (v_j + V(9))}))));
                V v_off = v_wrap({(((((v_env[L"t"_k] * v_U) * ([&](V t)->V{return bool(t) ? t : V(0.025);})(v_Q[L"spd"_k])) * ((v_j % V(2)) ? V(1) : (-V(1)))) * (V(0.5) + (V(1.5) * root[L"r"_k]({v_s, (v_j + V(9)), V(2)})))) + (root[L"r"_k]({v_s, (v_j + V(9)), V(3)}) * v_Lp)), v_Lp});
                v_ctx.invoke(L"beginPath"_k);
                for(V v_x = ((((-v_D) / V(2)) - v_Lp) + v_off), v_c = V(0); ([&](V t)->V{return bool(t) ? V(v_c < V(5)) : t;})(V(v_x < (v_D / V(2)))); ((v_x += v_Lp), (v_c++))){
                    verifyBudget();
                    v_stadium({v_ctx, v_x, ((v_j * v_gapY) - (v_hh / V(2))), v_len, v_hh});
                }
                if((v_j % V(2))){
                    (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(2))}));
                    v_ctx.invoke(L"stroke"_k);
                }else{
                    (v_ctx.at(L"fillStyle"_k) = v_A({(V(v_j == V(0)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (v_k * (V(v_j == V(0)) ? V(1.3) : V(1)))}));
                    v_ctx.invoke(L"fill"_k);
                }
            }
            return {};
        })}
    })});
    v_bg({L"xpSlitLight"_v, record({
        {L"name"_k, L"ブラインドの光"_v},
        {L"en"_k, L"Blind Light"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args101) mutable -> V {
            V v_rng = args101[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"sk"_k, v_rng.invoke(L"pick"_k, {list({(-V(0.5)), (-V(0.35)), V(0.35), V(0.5)})})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(5), V(7)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.095)})}});
        })},
        {L"draw"_k, formula([=](Arguments args102) mutable -> V {
            V v_env = args102[0];
            V v_Q = args102[1];
            V v_ctx = args102[2];
            V item103 = v_env;
            V v_W = item103[L"W"_k];
            V v_H = item103[L"H"_k];
            V v_sc = item103[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_ph = (([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(7));
            V v_e = v_fadeIn({v_env, V(1)});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"n"_k]);
            V v_lc = v_lightOf({v_sc});
            V v_k = (([&](V t)->V{return bool(t) ? t : V(0.08);})(v_Q[L"k"_k]) * v_e);
            V v_sh = (v_U * V(0.062));
            V v_gp = (v_U * V(0.04));
            V v_wd = (v_U * V(0.95));
            V v_tot = ((v_n * v_sh) + ((v_n - V(1)) * v_gp));
            v_ctx.invoke(L"translate"_k, {(v_W * (V(0.5) + (V(0.2) * V(std::sin((((v_t * V(0.14)) + v_ph)).number()))))), (v_H * (V(0.5) + (V(0.1) * V(std::sin((((v_t * V(0.11)) + (v_ph * V(2)))).number())))))});
            v_ctx.invoke(L"transform"_k, {V(1), V(0), ([&](V t)->V{return bool(t) ? t : (-V(0.4));})(v_Q[L"sk"_k]), V(1), V(0), V(0)});
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {((-v_wd) / V(2)), V(0), (v_wd / V(2)), V(0)});
            v_g.invoke(L"addColorStop"_k, {V(0), v_A({v_lc, V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(0.22), v_A({v_lc, v_k})});
            v_g.invoke(L"addColorStop"_k, {V(0.7), v_A({v_lc, (v_k * V(0.8))})});
            v_g.invoke(L"addColorStop"_k, {V(1), v_A({v_lc, V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_o = (v_sh * (V(0.75) + (V(0.25) * V(std::sin((((v_t * V(0.3)) + (v_i * V(0.5)))).number())))));
                v_ctx.invoke(L"rect"_k, {((-v_wd) / V(2)), ((((-v_tot) / V(2)) + (v_i * (v_sh + v_gp))) + ((v_sh - v_o) / V(2))), v_wd, v_o});
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpPosterGrad"_v, record({
        {L"name"_k, L"階段グラデ"_v},
        {L"en"_k, L"Stepped Gradient"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(1.1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args104) mutable -> V {
            V v_rng = args104[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(30), V(60), V(90), V(120), V(150), V(180), V(210), V(270), V(330)})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(5), V(7)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.018), V(0.025)})}});
        })},
        {L"draw"_k, formula([=](Arguments args105) mutable -> V {
            V v_env = args105[0];
            V v_Q = args105[1];
            V v_ctx = args105[2];
            V item106 = v_env;
            V v_W = item106[L"W"_k];
            V v_H = item106[L"H"_k];
            V v_sc = item106[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_L = V(std::hypot((v_W).number(), (v_H).number()));
            V v_n = ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"n"_k]);
            V v_ph = (([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(5));
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {((([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"ang"_k]) + (V(9) * V(std::sin((((v_t * V(0.13)) + v_ph)).number())))) * v_DEG)});
            (v_ctx.at(L"fillStyle"_k) = v_A({(v_Q[L"acc"_k] ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), ([&](V t)->V{return bool(t) ? t : V(0.02);})(v_Q[L"k"_k])}));
            for(V v_i = V(1); V(v_i <= v_n); (v_i++)){
                verifyBudget();
                V v_x = (((-v_L) / V(2)) + (v_L * ((v_i / (v_n + V(1))) + (V(0.035) * V(std::sin(((((v_t * V(0.3)) + (v_i * V(1.1))) + v_ph)).number()))))));
                v_ctx.invoke(L"fillRect"_k, {v_x, ((-v_L) / V(2)), (((v_L / V(2)) - v_x) + V(2)), v_L});
            }
            return {};
        })}
    })});
    v_bg({L"xpBigRing"_v, record({
        {L"name"_k, L"大きな輪"_v},
        {L"en"_k, L"Great Ring"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"plan"_k, formula([=](Arguments args107) mutable -> V {
            V v_rng = args107[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"cx"_k, v_rng.invoke(L"pick"_k, {list({V(0.3), V(0.7), V(0.5)})})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.4), V(0.6), V(0.5)})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.065)})}});
        })},
        {L"draw"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V v_Q = args108[1];
            V v_ctx = args108[2];
            V item109 = v_env;
            V v_W = item109[L"W"_k];
            V v_H = item109[L"H"_k];
            V v_sc = item109[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_ph = (([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(7));
            V v_e = v_fadeIn({v_env, V(1)});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.055);})(v_Q[L"k"_k]);
            V v_cx = (v_W * (([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cx"_k]) + (V(0.05) * V(std::sin((((v_t * V(0.16)) + v_ph)).number())))));
            V v_cy = (v_H * (([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cy"_k]) + (V(0.05) * V(std::cos((((v_t * V(0.13)) + v_ph)).number())))));
            V v_R = ((v_U * V(0.6)) * (V(0.8) + (V(0.2) * v_e)));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], v_k}));
            (v_ctx.at(L"lineWidth"_k) = (v_U * (V(0.11) + (V(0.035) * V(std::sin(((v_t * V(0.4))).number()))))));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R, V(0), v_TAU});
            v_ctx.invoke(L"stroke"_k);
            V v_R2 = (v_R * V(1.32));
            V v_a = ((v_t * V(0.22)) + v_ph);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(2))}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.002)}));
            v_ctx.invoke(L"setLineDash"_k, {list({(v_U * V(0.012)), (v_U * V(0.018))})});
            (v_ctx.at(L"lineDashOffset"_k) = (((-v_t) * v_U) * V(0.01)));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R2, V(0), v_TAU});
            v_ctx.invoke(L"stroke"_k);
            v_ctx.invoke(L"setLineDash"_k, {list({})});
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"accent"_k], V(0.4)}));
            v_ctx.invoke(L"beginPath"_k);
            v_dot({v_ctx, (v_cx + (V(std::cos((v_a).number())) * v_R2)), (v_cy + (V(std::sin((v_a).number())) * v_R2)), (v_U * V(0.012))});
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpCurtain"_v, record({
        {L"name"_k, L"カーテンのひだ"_v},
        {L"en"_k, L"Curtain Folds"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args110) mutable -> V {
            V v_rng = args110[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(7), V(11)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.09)})}});
        })},
        {L"draw"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V v_Q = args111[1];
            V v_ctx = args111[2];
            V item112 = v_env;
            V v_W = item112[L"W"_k];
            V v_H = item112[L"H"_k];
            V v_sc = item112[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(9);})(v_Q[L"n"_k]);
            V v_ph = (([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(9));
            V v_k = (([&](V t)->V{return bool(t) ? t : V(0.08);})(v_Q[L"k"_k]) * v_fadeIn({v_env}));
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), V(0), v_W, V(0)});
            V v_prev = V(0);
            for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
                verifyBudget();
                V v_p = v_clamp({((v_i + (V(0.3) * V(std::sin(((((v_t * V(0.45)) + (v_i * V(1.3))) + v_ph)).number())))) / v_n)});
                if(v_i){
                    v_g.invoke(L"addColorStop"_k, {v_clamp({((v_prev + v_p) / V(2))}), v_A({v_sc[L"fg"_k], V(0)})});
                }
                v_g.invoke(L"addColorStop"_k, {maximum({v_prev, v_p}), v_A({v_sc[L"fg"_k], (v_k * (V(0.6) + (V(0.4) * V(std::sin((((v_i * V(2.1)) + v_ph)).number())))))})});
                (v_prev = maximum({v_prev, v_p}));
            }
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
            V v_g2 = v_ctx.invoke(L"createLinearGradient"_k, {V(0), V(0), V(0), v_H});
            v_g2.invoke(L"addColorStop"_k, {V(0), v_A({v_sc[L"bg"_k], V(0.6)})});
            v_g2.invoke(L"addColorStop"_k, {V(0.35), v_A({v_sc[L"bg"_k], V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g2);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, (v_H * V(0.36))});
            return {};
        })}
    })});
    v_bg({L"xpRuler"_v, record({
        {L"name"_k, L"定規の目盛り"_v},
        {L"en"_k, L"Ruler Scales"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args113) mutable -> V {
            V v_rng = args113[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"top"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"right"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.24), V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args114) mutable -> V {
            V v_env = args114[0];
            V v_Q = args114[1];
            V v_ctx = args114[2];
            V item115 = v_env;
            V v_W = item115[L"W"_k];
            V v_H = item115[L"H"_k];
            V v_sc = item115[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_e = v_fadeIn({v_env});
            V v_sp = (v_U * V(0.016));
            V v_per = (v_sp * V(10));
            V v_off = v_wrap({((v_t * v_U) * V(0.02)), v_per});
            V v_y0 = (v_H * (v_Q[L"top"_k] ? V(0.085) : V(0.915)));
            V v_dy = (v_Q[L"top"_k] ? V(1) : (-V(1)));
            V v_x0 = (v_W * (v_Q[L"right"_k] ? V(0.945) : V(0.055)));
            V v_dx = (v_Q[L"right"_k] ? (-V(1)) : V(1));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.16);})(v_Q[L"k"_k])}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.0018)}));
            v_ctx.invoke(L"beginPath"_k);
            V v_tick = formula([=](Arguments args116) mutable -> V {
                V v_i = args116[0];
                return (v_U * (V((v_i % V(10)) == V(0)) ? V(0.042) : (V((v_i % V(5)) == V(0)) ? V(0.028) : V(0.015))));
            });
            for(V v_i = V(0), v_x = (v_off - v_per); ([&](V t)->V{return bool(t) ? V(v_i < V(260)) : t;})(V(v_x < v_W)); ((v_i++), (v_x += v_sp))){
                verifyBudget();
                v_ctx.invoke(L"moveTo"_k, {v_x, v_y0});
                v_ctx.invoke(L"lineTo"_k, {v_x, (v_y0 + ((v_dy * v_tick({v_i})) * v_e))});
            }
            for(V v_i = V(0), v_y = (-v_off); ([&](V t)->V{return bool(t) ? V(v_i < V(260)) : t;})(V(v_y < v_H)); ((v_i++), (v_y += v_sp))){
                verifyBudget();
                v_ctx.invoke(L"moveTo"_k, {v_x0, v_y});
                v_ctx.invoke(L"lineTo"_k, {(v_x0 + ((v_dx * v_tick({v_i})) * v_e)), v_y});
            }
            v_ctx.invoke(L"moveTo"_k, {V(0), v_y0});
            v_ctx.invoke(L"lineTo"_k, {v_W, v_y0});
            v_ctx.invoke(L"moveTo"_k, {v_x0, V(0)});
            v_ctx.invoke(L"lineTo"_k, {v_x0, v_H});
            v_ctx.invoke(L"stroke"_k);
            V v_px = (v_W * (V(0.5) + (V(0.3) * V(std::sin(((v_t * V(0.3))).number())))));
            V v_ps = (v_U * V(0.014));
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"accent"_k], V(0.5)}));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_px, (v_y0 - ((v_dy * v_ps) * V(0.3)))});
            v_ctx.invoke(L"lineTo"_k, {(v_px - v_ps), (v_y0 - ((v_dy * v_ps) * V(1.9)))});
            v_ctx.invoke(L"lineTo"_k, {(v_px + v_ps), (v_y0 - ((v_dy * v_ps) * V(1.9)))});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpGreekText"_v, record({
        {L"name"_k, L"ダミー組版"_v},
        {L"en"_k, L"Greeked Text"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args117) mutable -> V {
            V v_rng = args117[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.01), V(0.018)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.055), V(0.07)})}});
        })},
        {L"draw"_k, formula([=](Arguments args118) mutable -> V {
            V v_env = args118[0];
            V v_Q = args118[1];
            V v_ctx = args118[2];
            V item119 = v_env;
            V v_W = item119[L"W"_k];
            V v_H = item119[L"H"_k];
            V v_sc = item119[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_lh = (v_U * V(0.037));
            V v_bh = (v_U * V(0.012));
            V v_cols = (V(v_W > v_H) ? V(3) : V(2));
            V v_gut = (v_W * V(0.04));
            V v_cw = (((v_W * V(0.86)) - (v_gut * (v_cols - V(1)))) / v_cols);
            V v_sc0 = ((v_env[L"t"_k] * v_U) * ([&](V t)->V{return bool(t) ? t : V(0.013);})(v_Q[L"spd"_k]));
            V v_r0 = V(std::floor(((v_sc0 / v_lh)).number()));
            V v_oy = (-(v_sc0 - (v_r0 * v_lh)));
            V v_rows = minimum({V(70), (V(std::ceil(((v_H / v_lh)).number())) + V(1))});
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.06);})(v_Q[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_c = V(0); V(v_c < v_cols); (v_c++)){
                verifyBudget();
                for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                    verifyBudget();
                    V v_id = ((v_r0 + v_j) + (v_c * V(11)));
                    V v_m = v_wrap({v_id, V(7)});
                    if(V(v_m == V(6))){
                        continue;
                    }
                    V v_len = (V(v_m == V(5)) ? (V(0.25) + (V(0.5) * root[L"r"_k]({v_s, v_id, v_c}))) : (V(0.86) + (V(0.14) * root[L"r"_k]({v_s, v_id, v_c}))));
                    V v_ind = (V(v_m == V(0)) ? (v_cw * V(0.06)) : V(0));
                    v_ctx.invoke(L"rect"_k, {(((v_W * V(0.07)) + (v_c * (v_cw + v_gut))) + v_ind), (v_oy + (v_j * v_lh)), ((v_cw * v_len) - v_ind), v_bh});
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    V v_SEG = list({V(63), V(6), V(91), V(79), V(102), V(109), V(125), V(7), V(127), V(111)});
    V v_segPath = formula([=](Arguments args120) mutable -> V {
        V v_ctx = args120[0];
        V v_x = args120[1];
        V v_y = args120[2];
        V v_w = args120[3];
        V v_h = args120[4];
        V v_i = args120[5];
        V v_th = (v_w * V(0.17));
        V v_g = (v_th * V(0.14));
        V v_hl = (v_w - v_th);
        V v_vl = ((v_h / V(2)) - (v_th / V(2)));
        V v_q = (v_th / V(2));
        V v_hz = formula([=](Arguments args121) mutable -> V {
            V v_sx = args121[0];
            V v_sy = args121[1];
            v_ctx.invoke(L"moveTo"_k, {(v_sx + v_g), v_sy});
            v_ctx.invoke(L"lineTo"_k, {((v_sx + v_q) + v_g), (v_sy - v_q)});
            v_ctx.invoke(L"lineTo"_k, {(((v_sx + v_hl) - v_q) - v_g), (v_sy - v_q)});
            v_ctx.invoke(L"lineTo"_k, {((v_sx + v_hl) - v_g), v_sy});
            v_ctx.invoke(L"lineTo"_k, {(((v_sx + v_hl) - v_q) - v_g), (v_sy + v_q)});
            v_ctx.invoke(L"lineTo"_k, {((v_sx + v_q) + v_g), (v_sy + v_q)});
            v_ctx.invoke(L"closePath"_k);
            return {};
        });
        V v_vt = formula([=](Arguments args122) mutable -> V {
            V v_sx = args122[0];
            V v_sy = args122[1];
            v_ctx.invoke(L"moveTo"_k, {v_sx, (v_sy + v_g)});
            v_ctx.invoke(L"lineTo"_k, {(v_sx + v_q), ((v_sy + v_q) + v_g)});
            v_ctx.invoke(L"lineTo"_k, {(v_sx + v_q), (((v_sy + v_vl) - v_q) - v_g)});
            v_ctx.invoke(L"lineTo"_k, {v_sx, ((v_sy + v_vl) - v_g)});
            v_ctx.invoke(L"lineTo"_k, {(v_sx - v_q), (((v_sy + v_vl) - v_q) - v_g)});
            v_ctx.invoke(L"lineTo"_k, {(v_sx - v_q), ((v_sy + v_q) + v_g)});
            v_ctx.invoke(L"closePath"_k);
            return {};
        });
        V v_L = (v_x + v_q);
        V v_R = ((v_x + v_w) - v_q);
        V v_T = (v_y + v_q);
        V v_M = (v_y + (v_h / V(2)));
        V v_B = ((v_y + v_h) - v_q);
        if(V(v_i == V(0))){
            v_hz({v_L, v_T});
        }else{
            if(V(v_i == V(1))){
                v_vt({v_R, v_T});
            }else{
                if(V(v_i == V(2))){
                    v_vt({v_R, v_M});
                }else{
                    if(V(v_i == V(3))){
                        v_hz({v_L, v_B});
                    }else{
                        if(V(v_i == V(4))){
                            v_vt({v_L, v_M});
                        }else{
                            if(V(v_i == V(5))){
                                v_vt({v_L, v_T});
                            }else{
                                v_hz({v_L, v_M});
                            }
                        }
                    }
                }
            }
        }
        return {};
    });
    v_bg({L"xpSevenSeg"_v, record({
        {L"name"_k, L"巨大7セグ"_v},
        {L"en"_k, L"Giant Segments"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args123) mutable -> V {
            V v_rng = args123[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"rate"_k, v_rng.invoke(L"range"_k, {V(0.6), V(1.1)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.09)})}});
        })},
        {L"draw"_k, formula([=](Arguments args124) mutable -> V {
            V v_env = args124[0];
            V v_Q = args124[1];
            V v_ctx = args124[2];
            V item125 = v_env;
            V v_W = item125[L"W"_k];
            V v_H = item125[L"H"_k];
            V v_sc = item125[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_tt = (v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.8);})(v_Q[L"rate"_k]));
            V v_n0 = V(std::floor((v_tt).number()));
            V v_m = root[L"smooth"_k]({V(0), V(0.22), (v_tt - v_n0)});
            V v_nd = (V(v_W > (v_H * V(1.2))) ? V(3) : V(2));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_Q[L"k"_k]);
            V v_gap = V(0.24);
            V v_dw = minimum({((v_W * V(0.84)) / (v_nd + ((v_nd - V(1)) * v_gap))), ((v_H * V(0.66)) / V(1.85))});
            V v_dh = (v_dw * V(1.85));
            V v_x0 = ((v_W - (v_dw * (v_nd + ((v_nd - V(1)) * v_gap)))) / V(2));
            V v_y0 = ((v_H - v_dh) / V(2));
            (v_ctx.at(L"globalAlpha"_k) = v_fadeIn({v_env}));
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"transform"_k, {V(1), V(0), (-V(0.07)), V(1), V(0), V(0)});
            v_ctx.invoke(L"translate"_k, {((-v_W) / V(2)), ((-v_H) / V(2))});
            V v_cur = ((v_s % V(500)) + v_n0);
            V v_prv = (v_cur - V(1));
            V v_B = list({list({}), list({}), list({})});
            for(V v_d = V(0); V(v_d < v_nd); (v_d++)){
                verifyBudget();
                V v_p10 = V(std::pow((V(10)).number(), (((v_nd - V(1)) - v_d)).number()));
                V v_a = v_SEG[(V(std::floor(((v_cur / v_p10)).number())) % V(10))];
                V v_b = v_SEG[(V(std::floor(((v_prv / v_p10)).number())) % V(10))];
                for(V v_i = V(0); V(v_i < V(7)); (v_i++)){
                    verifyBudget();
                    V v_on = ((v_a >> v_i) & V(1));
                    V v_was = ((v_b >> v_i) & V(1));
                    v_B[(([&](V t)->V{return bool(t) ? v_was : t;})(v_on) ? V(2) : (([&](V t)->V{return bool(t) ? V(!v_was) : t;})(V(!v_on)) ? V(0) : V(1)))].invoke(L"push"_k, {v_d, v_i, v_on});
                }
            }
            for(V v_q = V(0); V(v_q < V(3)); (v_q++)){
                verifyBudget();
                V v_L = v_B[v_q];
                if(V(!v_L[L"length"_k])){
                    continue;
                }
                for(V v_z = V(0); V(v_z < V(2)); (v_z++)){
                    verifyBudget();
                    v_ctx.invoke(L"beginPath"_k);
                    V v_any = V(false);
                    for(V v_j = V(0); V(v_j < v_L[L"length"_k]); (v_j += V(3))){
                        verifyBudget();
                        if(([&](V t)->V{return bool(t) ? V(v_L[(v_j + V(2))] != v_z) : t;})(V(v_q == V(1)))){
                            continue;
                        }
                        if(([&](V t)->V{return bool(t) ? v_z : t;})(V(v_q != V(1)))){
                            continue;
                        }
                        v_segPath({v_ctx, (v_x0 + ((v_L[v_j] * v_dw) * (V(1) + v_gap))), v_y0, v_dw, v_dh, v_L[(v_j + V(1))]});
                        (v_any = V(true));
                    }
                    if(V(!v_any)){
                        continue;
                    }
                    V v_v = (V(v_q == V(2)) ? V(1) : (V(v_q == V(0)) ? V(0) : (v_z ? v_m : (V(1) - v_m))));
                    (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * (V(0.22) + (V(0.78) * v_v)))}));
                    v_ctx.invoke(L"fill"_k);
                }
            }
            return {};
        })}
    })});
    v_bg({L"xpCropMarks"_v, record({
        {L"name"_k, L"見当マーク"_v},
        {L"en"_k, L"Register Marks"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args126) mutable -> V {
            V v_rng = args126[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"sp"_k, v_rng.invoke(L"range"_k, {V(0.32), V(0.4)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.19), V(0.23)})}});
        })},
        {L"draw"_k, formula([=](Arguments args127) mutable -> V {
            V v_env = args127[0];
            V v_Q = args127[1];
            V v_ctx = args127[2];
            V item128 = v_env;
            V v_W = item128[L"W"_k];
            V v_H = item128[L"H"_k];
            V v_sc = item128[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_t = v_env[L"t"_k];
            V v_e = v_fadeIn({v_env});
            V v_sp = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.36);})(v_Q[L"sp"_k]));
            V v_r = (v_U * V(0.02));
            V v_arm = ((v_U * V(0.038)) * v_e);
            V v_ox = (v_wrap({((v_t * v_U) * V(0.012)), v_sp}) - (v_sp / V(2)));
            V v_oy = (v_wrap({((v_t * v_U) * V(0.007)), v_sp}) - (v_sp / V(2)));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : V(0.14);})(v_Q[L"k"_k])}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.002)}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_y = v_oy, v_j = V(0); ([&](V t)->V{return bool(t) ? V(v_j < V(12)) : t;})(V(v_y < (v_H + v_sp))); ((v_y += v_sp), (v_j++))){
                verifyBudget();
                for(V v_x = v_ox, v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(12)) : t;})(V(v_x < (v_W + v_sp))); ((v_x += v_sp), (v_i++))){
                    verifyBudget();
                    V v_a = ((v_t * V(0.25)) * (((v_i + v_j) % V(2)) ? V(1) : (-V(1))));
                    V v_c = (V(std::cos((v_a).number())) * v_arm);
                    V v_d = (V(std::sin((v_a).number())) * v_arm);
                    v_dot({v_ctx, v_x, v_y, v_r});
                    v_ctx.invoke(L"moveTo"_k, {(v_x - v_c), (v_y - v_d)});
                    v_ctx.invoke(L"lineTo"_k, {(v_x + v_c), (v_y + v_d)});
                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_d), (v_y - v_c)});
                    v_ctx.invoke(L"lineTo"_k, {(v_x - v_d), (v_y + v_c)});
                }
            }
            V v_m = (v_U * V(0.05));
            V v_l = ((v_U * V(0.05)) * v_e);
            V sourceentry129 = list({list({v_m, v_m, V(1), V(1)}), list({(v_W - v_m), v_m, (-V(1)), V(1)}), list({v_m, (v_H - v_m), V(1), (-V(1))}), list({(v_W - v_m), (v_H - v_m), (-V(1)), (-V(1))})});
            for(V entry129 : sourceentry129.each()){
                verifyBudget();
                V item130 = entry129;
                V v_cx = item130[0u];
                V v_cy = item130[1u];
                V v_sx = item130[2u];
                V v_sy = item130[3u];
                v_ctx.invoke(L"moveTo"_k, {v_cx, (v_cy - ((v_sy * v_l) * V(0.2)))});
                v_ctx.invoke(L"lineTo"_k, {v_cx, (v_cy - ((v_sy * v_l) * (-V(1))))});
                v_ctx.invoke(L"moveTo"_k, {(v_cx - ((v_sx * v_l) * V(0.2))), v_cy});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (v_sx * v_l)), v_cy});
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bg({L"xpScanner"_v, record({
        {L"name"_k, L"スキャナーの光"_v},
        {L"en"_k, L"Scanner Beam"_v},
        {L"tags"_k, list({L"glitch"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args131) mutable -> V {
            V v_rng = args131[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.35), V(0.55)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.13)})}});
        })},
        {L"draw"_k, formula([=](Arguments args132) mutable -> V {
            V v_env = args132[0];
            V v_Q = args132[1];
            V v_ctx = args132[2];
            V item133 = v_env;
            V v_W = item133[L"W"_k];
            V v_H = item133[L"H"_k];
            V v_sc = item133[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env});
            V v_hz = V(v_H > v_W);
            V v_L = (v_hz ? v_H : v_W);
            V v_X = (v_hz ? v_W : v_H);
            V v_lc = v_lightOf({v_sc});
            V v_k = (([&](V t)->V{return bool(t) ? t : V(0.11);})(v_Q[L"k"_k]) * v_e);
            V v_x = (v_L * (V(0.5) - (V(0.56) * V(std::cos((((v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.45);})(v_Q[L"spd"_k])) + (([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]) % V(6)))).number())))));
            V v_bw = (v_U * V(0.11));
            if(v_hz){
                v_ctx.invoke(L"transform"_k, {V(0), V(1), V(1), V(0), V(0), V(0)});
            }
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (V(0.035) * v_e)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), maximum({V(0), v_x}), v_X});
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {(v_x - v_bw), V(0), (v_x + v_bw), V(0)});
            v_g.invoke(L"addColorStop"_k, {V(0), v_A({v_lc, V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(0.5), v_A({v_lc, v_k})});
            v_g.invoke(L"addColorStop"_k, {V(1), v_A({v_lc, V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {(v_x - v_bw), V(0), (v_bw * V(2)), v_X});
            (v_ctx.at(L"fillStyle"_k) = v_A({v_lc, (v_k * V(2.2))}));
            v_ctx.invoke(L"fillRect"_k, {(v_x - (v_LW({v_env, V(0.0015)}) / V(2))), V(0), v_LW({v_env, V(0.0015)}), v_X});
            return {};
        })}
    })});
    v_bg({L"xpStepBlocks"_v, record({
        {L"name"_k, L"階段ブロック"_v},
        {L"en"_k, L"Stair Blocks"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args134) mutable -> V {
            V v_rng = args134[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"per"_k, v_rng.invoke(L"int"_k, {V(5), V(8)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.7)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.055)})}});
        })},
        {L"draw"_k, formula([=](Arguments args135) mutable -> V {
            V v_env = args135[0];
            V v_Q = args135[1];
            V v_ctx = args135[2];
            V item136 = v_env;
            V v_W = item136[L"W"_k];
            V v_H = item136[L"H"_k];
            V v_sc = item136[L"sc"_k];
            V v_U = v_Umin({v_env});
            V v_cell = (v_U * V(0.11));
            V v_per = ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"per"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.045);})(v_Q[L"k"_k]);
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_fr = (v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.55);})(v_Q[L"spd"_k]));
            V v_fl = V(std::floor((v_fr).number()));
            V v_sh = v_wrap({((v_fl + v_E[L"inOutCubic"_k]({v_clamp({((v_fr - v_fl) * V(2.2))})})) * v_cell), (v_cell * v_per)});
            V v_n = minimum({V(40), ((V(std::ceil(((v_W / v_cell)).number())) + v_per) + V(1))});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], v_k}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_h = (((v_cell * V(0.6)) * (V(1) + (v_i % v_per))) * v_e);
                v_ctx.invoke(L"rect"_k, {(((v_i * v_cell) + v_sh) - (v_cell * v_per)), (v_H - v_h), (v_cell + V(0.5)), v_h});
            }
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"accent"_k], (v_k * V(1.1))}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_h = (((v_cell * V(0.6)) * (V(1) + ((v_per - V(1)) - (v_i % v_per)))) * v_e);
                v_ctx.invoke(L"rect"_k, {((v_i * v_cell) - v_sh), V(0), (v_cell + V(0.5)), v_h});
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"xpRadar"_v, record({
        {L"name"_k, L"レーダー"_v},
        {L"en"_k, L"Radar Sweep"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args137) mutable -> V {
            V v_rng = args137[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"cx"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.25), V(0.75)})})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.56)})})}, {L"spd"_k, ([&]()->V{V before42388=v_rng.invoke(L"range"_k, {V(0.45), V(0.7)});return before42388 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.09), V(0.11)})}});
        })},
        {L"draw"_k, formula([=](Arguments args138) mutable -> V {
            V v_env = args138[0];
            V v_Q = args138[1];
            V v_ctx = args138[2];
            V item139 = v_env;
            V v_W = item139[L"W"_k];
            V v_H = item139[L"H"_k];
            V v_sc = item139[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_cx = (v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cx"_k]));
            V v_cy = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"cy"_k]));
            V v_R = V(std::hypot((v_W).number(), (v_H).number()));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_Q[L"k"_k]);
            V v_sp = ([&](V t)->V{return bool(t) ? t : V(0.55);})(v_Q[L"spd"_k]);
            V v_dir = (V(v_sp < V(0)) ? (-V(1)) : V(1));
            V v_ang = (v_env[L"t"_k] * v_sp);
            V v_NS = V(18);
            V v_da = (V(4.5) * v_DEG);
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            for(V v_i = V(0); V(v_i < v_NS); (v_i++)){
                verifyBudget();
                V v_a0 = (v_ang - ((v_dir * v_i) * v_da));
                V v_a1 = (v_ang - ((v_dir * (v_i + V(1.04))) * v_da));
                (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(std::pow(((V(1) - (v_i / v_NS))).number(), (V(1.6)).number())))}));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a0).number())) * v_R)), (v_cy + (V(std::sin((v_a0).number())) * v_R))});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a1).number())) * v_R)), (v_cy + (V(std::sin((v_a1).number())) * v_R))});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
            }
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(1.3))}));
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.0018)}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(1); V(v_i <= V(5)); (v_i++)){
                verifyBudget();
                v_dot({v_ctx, v_cx, v_cy, (((v_U * V(0.2)) * v_i) * (V(0.8) + (V(0.2) * v_e)))});
            }
            v_ctx.invoke(L"moveTo"_k, {V(0), v_cy});
            v_ctx.invoke(L"lineTo"_k, {v_W, v_cy});
            v_ctx.invoke(L"moveTo"_k, {v_cx, V(0)});
            v_ctx.invoke(L"lineTo"_k, {v_cx, v_H});
            v_ctx.invoke(L"stroke"_k);
            for(V v_i = V(0); V(v_i < V(6)); (v_i++)){
                verifyBudget();
                V v_a = (root[L"r"_k]({v_s, v_i, V(1)}) * v_TAU);
                V v_r = (v_U * (V(0.15) + (V(0.6) * root[L"r"_k]({v_s, v_i, V(2)}))));
                V v_age = (v_wrap({(v_dir * (v_ang - v_a)), v_TAU}) / v_TAU);
                (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"accent"_k], (V(0.5) * V(std::pow(((V(1) - v_age)).number(), (V(3)).number())))}));
                v_ctx.invoke(L"beginPath"_k);
                v_dot({v_ctx, (v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r)), (v_U * V(0.009))});
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_bg({L"xpLoadBars"_v, record({
        {L"name"_k, L"進む横棒"_v},
        {L"en"_k, L"Progress Bars"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args140) mutable -> V {
            V v_rng = args140[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(6), V(8)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.09)})}});
        })},
        {L"draw"_k, formula([=](Arguments args141) mutable -> V {
            V v_env = args141[0];
            V v_Q = args141[1];
            V v_ctx = args141[2];
            V item142 = v_env;
            V v_W = item142[L"W"_k];
            V v_H = item142[L"H"_k];
            V v_sc = item142[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(7);})(v_Q[L"n"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_Q[L"k"_k]);
            V v_bh = (v_U * V(0.02));
            V v_e = v_fadeIn({v_env});
            (v_ctx.at(L"lineWidth"_k) = v_LW({v_env, V(0.0018)}));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_w = (v_W * (V(0.3) + (V(0.55) * root[L"r"_k]({v_s, v_i, V(1)}))));
                V v_x = (V(root[L"r"_k]({v_s, v_i, V(2)}) < V(0.5)) ? (v_W * V(0.06)) : ((v_W * V(0.94)) - v_w));
                V v_y = (((v_H * ((v_i + V(0.5)) + (V(0.25) * root[L"rs"_k]({v_s, v_i, V(3)})))) / v_n) - (v_bh / V(2)));
                V v_p = v_wrap({((v_env[L"t"_k] * (V(0.05) + (V(0.07) * root[L"r"_k]({v_s, v_i, V(4)})))) + root[L"r"_k]({v_s, v_i, V(5)})), V(1)});
                V v_pe = v_E[L"inOutCubic"_k]({v_clamp({(v_p / V(0.82))})});
                (v_ctx.at(L"globalAlpha"_k) = ((v_e * root[L"smooth"_k]({V(0), V(0.04), v_p})) * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}))));
                (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(1.5))}));
                v_ctx.invoke(L"strokeRect"_k, {v_x, v_y, v_w, v_bh});
                (v_ctx.at(L"fillStyle"_k) = v_A({(V(v_i == (v_s % v_n)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (V(v_i == (v_s % v_n)) ? (v_k * V(2.4)) : v_k)}));
                v_ctx.invoke(L"fillRect"_k, {v_x, v_y, (v_w * v_pe), v_bh});
                (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(1.5))}));
                v_ctx.invoke(L"fillRect"_k, {v_x, (v_y + (v_bh * V(1.8))), (v_w * V(0.12)), (v_bh * V(0.3))});
            }
            return {};
        })}
    })});
}
}
