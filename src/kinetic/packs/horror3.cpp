// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_horror3
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_horror3(V root){
    V v_E = root[L"E"_k];
    V v_P = L"horror"_v;
    V v_TAGS = list({L"horror"_v});
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_key = args1[1];
        V v_def = args1[2];
        return root[L"register"_k]({v_g, v_key, assign({record({{L"set"_k, L"horror"_v}}), v_def}), v_P});
    });
    V v_clamp = root[L"clamp"_k];
    V v_TAU = root[L"TAU"_k];
    V v_DEG = root[L"DEG"_k];
    V v_U = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        return minimum({v_env[L"W"_k], v_env[L"H"_k]});
    });
    V v_isDark = formula([=](Arguments args3) mutable -> V {
        V v_c = args3[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_lightOf = formula([=](Arguments args4) mutable -> V {
        V v_sc = args4[0];
        return (V(root[L"lum"_k]({v_sc[L"fg"_k]}) > root[L"lum"_k]({v_sc[L"bg"_k]})) ? v_sc[L"fg"_k] : v_sc[L"bg"_k]);
    });
    V v_nightC = formula([=](Arguments args5) mutable -> V {
        V v_sc = args5[0];
        return root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (v_isDark({v_sc[L"bg"_k]}) ? V(0.72) : V(0.9))});
    });
    V v_layC = formula([=](Arguments args6) mutable -> V {
        V v_sc = args6[0];
        V v_k = args6[1];
        return root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], v_k});
    });
    V v_center = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        V v_bb = args7[1];
        return ([&](V t)->V{return bool(t) ? t : record({{L"x0"_k, (v_env[L"W"_k] * V(0.35))}, {L"x1"_k, (v_env[L"W"_k] * V(0.65))}, {L"y0"_k, (v_env[L"H"_k] * V(0.4))}, {L"y1"_k, (v_env[L"H"_k] * V(0.6))}, {L"cx"_k, (v_env[L"W"_k] / V(2))}, {L"cy"_k, (v_env[L"H"_k] / V(2))}});})(v_bb);
    });
    V v_inOut = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        V v_d = fallback(args8[1], V(0.35));
        return (v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / v_d)})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
    });
    V v_wrap = formula([=](Arguments args9) mutable -> V {
        V v_v = args9[0];
        V v_m = args9[1];
        return (((v_v % v_m) + v_m) % v_m);
    });
    V v_overlaps = formula([=](Arguments args10) mutable -> V {
        V v_bb = args10[0];
        V v_x0 = args10[1];
        V v_y0 = args10[2];
        V v_x1 = args10[3];
        V v_y1 = args10[4];
        V v_pad = fallback(args10[5], V(0));
        return V(!([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_bb[L"y1"_k] + v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_y1 < (v_bb[L"y0"_k] - v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_x0 > (v_bb[L"x1"_k] + v_pad));})(V(v_x1 < (v_bb[L"x0"_k] - v_pad))))));
    });
    V v_NOISE = list({});
    V v_noiseCv = formula([=](Arguments args11) mutable -> V {
        V v_k = args11[0];
        (v_k = (((v_k % V(4)) + V(4)) % V(4)));
        if(v_NOISE[v_k]){
            return v_NOISE[v_k];
        }
        V v_w = V(128);
        V v_h = V(96);
        V v_c = makeCanvas();
        (v_c.at(L"width"_k) = v_w);
        (v_c.at(L"height"_k) = v_h);
        V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
        V v_id = v_x.invoke(L"createImageData"_k, {v_w, v_h});
        for(V v_i = V(0); V(v_i < (v_w * v_h)); (v_i++)){
            verifyBudget();
            V v_v = (V(std::pow((root[L"r"_k]({v_i, v_k, V(5511)})).number(), (V(1.3)).number())) * V(255));
            (v_id[L"data"_k].at((v_i * V(4))) = (v_id[L"data"_k].at(((v_i * V(4)) + V(1))) = (v_id[L"data"_k].at(((v_i * V(4)) + V(2))) = v_v)));
            (v_id[L"data"_k].at(((v_i * V(4)) + V(3))) = V(255));
        }
        v_x.invoke(L"putImageData"_k, {v_id, V(0), V(0)});
        (v_NOISE.at(v_k) = v_c);
        return v_c;
    });
    V v_bgRun = cache();
    V v_bgT = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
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
    V v_bgReg = formula([=](Arguments args13) mutable -> V {
        V v_k = args13[0];
        V v_d = args13[1];
        return v_reg({L"bg"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args14) mutable -> V {
                V v_env = args14[0];
                V v_Pm = args14[1];
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup15{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_env, ([&](V t)->V{return bool(t) ? t : record();})(v_Pm), v_ctx});
                }}
                return {};
            })}
        })})});
    });
    V v_lamp = formula([=](Arguments args16) mutable -> V {
        V v_t = args16[0];
        V v_seed = args16[1];
        V v_rate = fallback(args16[2], V(1));
        V v_st = V(std::floor(((v_t * V(24))).number()));
        V v_run = (v_st >> V(2));
        if(V(root[L"r"_k]({v_seed, v_run, V(7)}) < (V(0.1) * v_rate))){
            return (V(root[L"r"_k]({v_seed, v_st, V(8)}) < V(0.5)) ? V(0.15) : V(0.55));
        }
        return (V(0.88) + (V(0.12) * root[L"r"_k]({v_seed, v_st, V(9)})));
    });
    v_reg({L"decor"_v, L"hrScratches"_v, record({
        {L"name"_k, L"引っ掻き傷"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"slash"_v},
        {L"draw"_k, formula([=](Arguments args17) mutable -> V {
            V v_env = args17[0];
            V v_bb0 = args17[1];
            V v_Pd = args17[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item18 = v_env;
            V v_W = item18[L"W"_k];
            V v_H = item18[L"H"_k];
            V v_sc = item18[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            V v_n = ([&](V t)->V{return bool(t) ? t : V(2);})(v_Pd[L"n"_k]);
            for(V v_g = V(0); V(v_g < v_n); (v_g++)){
                verifyBudget();
                V v_e = (v_E[L"outExpo"_k]({v_clamp({(((v_env[L"lt"_k] - V(0.08)) - (v_g * V(0.18))) / V(0.16))})}) * v_out);
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_corner = ((v_g + (v_Pd[L"v"_k] | V(0))) % V(4));
                V v_right = V((v_corner % V(2)) == V(1));
                V v_low = V(v_corner >= V(2));
                V v_L = (v_u * root[L"rr"_k]({V(0.28), V(0.42), v_s, v_g, V(1)}));
                V v_ang = ((((v_right ? (-V(1)) : V(1)) * root[L"rr"_k]({V(55), V(75), v_s, v_g, V(2)})) * v_DEG) * (v_low ? (-V(1)) : V(1)));
                V v_cx = (v_right ? root[L"rr"_k]({(v_W * V(0.72)), (v_W * V(0.9)), v_s, v_g, V(3)}) : root[L"rr"_k]({(v_W * V(0.1)), (v_W * V(0.28)), v_s, v_g, V(3)}));
                V v_cy = (v_low ? root[L"rr"_k]({(v_H * V(0.72)), (v_H * V(0.88)), v_s, v_g, V(4)}) : root[L"rr"_k]({(v_H * V(0.12)), (v_H * V(0.28)), v_s, v_g, V(4)}));
                if(v_overlaps({v_bb, (v_cx - (v_L / V(2))), (v_cy - (v_L / V(2))), (v_cx + (v_L / V(2))), (v_cy + (v_L / V(2))), (v_u * V(0.02))})){
                    (v_cy = (v_low ? maximum({v_cy, (v_bb[L"y1"_k] + (v_L * V(0.6)))}) : minimum({v_cy, (v_bb[L"y0"_k] - (v_L * V(0.6)))})));
                }
                V v_dx = V(std::sin((v_ang).number()));
                V v_dy = (-V(std::cos((v_ang).number())));
                V v_px = V(std::cos((v_ang).number()));
                V v_py = V(std::sin((v_ang).number()));
                V v_col = (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) > V(1.8)) : t;})((v_g % V(2))) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
                for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                    verifyBudget();
                    V v_off = (((v_k - V(1.5)) * v_u) * V(0.042));
                    V v_len = ((v_L * (V(0.75) + (V(0.3) * root[L"r"_k]({v_s, v_g, v_k, V(5)})))) * v_e);
                    V v_st = ((root[L"r"_k]({v_s, v_g, v_k, V(6)}) * v_L) * V(0.1));
                    V v_x0 = (((v_cx + (v_px * v_off)) - ((v_dx * v_L) / V(2))) + (v_dx * v_st));
                    V v_y0 = (((v_cy + (v_py * v_off)) - ((v_dy * v_L) / V(2))) + (v_dy * v_st));
                    V v_m = V(10);
                    V v_pts = list({});
                    for(V v_i = V(0); V(v_i <= v_m); (v_i++)){
                        verifyBudget();
                        V v_f = (v_i / v_m);
                        V v_j = ((root[L"rs"_k]({v_s, v_g, v_k, v_i}) * v_u) * V(0.004));
                        v_pts.invoke(L"push"_k, {list({((v_x0 + ((v_dx * v_len) * v_f)) + (v_px * v_j)), ((v_y0 + ((v_dy * v_len) * v_f)) + (v_py * v_j))})});
                    }
                    V v_lw = (v_u * V(0.011));
                    for(V v_i = V(0); V(v_i < v_m); (v_i++)){
                        verifyBudget();
                        v_env.invoke(L"line"_k, {list({v_pts[v_i], v_pts[(v_i + V(1))]}), v_col, maximum({V(1), (v_lw * V(std::sin((((V(3.141592653589793) * (v_i + V(0.5))) / v_m)).number())))}), V(0.85), V(false)});
                    }
                }
            }
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"hrSigil"_v, record({
        {L"name"_k, L"魔法陣"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v})})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"rings"_v},
        {L"draw"_k, formula([=](Arguments args19) mutable -> V {
            V v_env = args19[0];
            V v_bb0 = args19[1];
            V v_Pd = args19[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item20 = v_env;
            V v_W = item20[L"W"_k];
            V v_H = item20[L"H"_k];
            V v_sc = item20[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_e = v_E[L"inOutSine"_k]({v_clamp({(v_env[L"lt"_k] / V(1.2))})});
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            if(V(v_out <= V(0))){
                return V{};
            }
            V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_R = minimum({(v_u * V(0.46)), ((maximum({(v_bb[L"x1"_k] - v_bb[L"x0"_k]), (v_bb[L"y1"_k] - v_bb[L"y0"_k])}) * V(0.62)) + (v_u * V(0.08)))});
            V v_col = (v_isDark({v_sc[L"bg"_k]}) ? v_layC({v_sc, V(0.3)}) : v_layC({v_sc, V(0.28)}));
            V v_lw = maximum({V(1.2), (v_u * V(0.0022))});
            V v_rot = (((v_env[L"ltb"_k] * V(4)) * (v_Pd[L"right"_k] ? (-V(1)) : V(1))) * v_DEG);
            V v_a = v_out;
            v_env.invoke(L"arc"_k, {v_cx, v_cy, v_R, (-V(90)), ((-V(90)) + (V(360) * v_e)), v_col, (v_lw * V(1.4)), v_a, V(false)});
            v_env.invoke(L"arc"_k, {v_cx, v_cy, (v_R * V(0.9)), V(90), (V(90) + (V(360) * v_e)), v_col, v_lw, v_a, V(false)});
            v_env.invoke(L"arc"_k, {v_cx, v_cy, (v_R * V(0.62)), (-V(90)), ((-V(90)) + (V(360) * v_e)), v_col, v_lw, (v_a * V(0.8)), V(false)});
            V v_pts = list({});
            for(V v_i = V(0); V(v_i <= V(7)); (v_i++)){
                verifyBudget();
                V v_an = ((v_rot - (V(3.141592653589793) / V(2))) + ((((v_i * V(3)) % V(7)) / V(7)) * v_TAU));
                v_pts.invoke(L"push"_k, {list({(v_cx + ((V(std::cos((v_an).number())) * v_R) * V(0.9))), (v_cy + ((V(std::sin((v_an).number())) * v_R) * V(0.9)))})});
            }
            v_env.invoke(L"polyPartial"_k, {v_pts, v_clamp({((v_env[L"lt"_k] - V(0.3)) / V(1.2))}), v_col, v_lw, v_a, V(false)});
            V v_m = V(42);
            for(V v_i = V(0); V(v_i < (v_m * v_e)); (v_i++)){
                verifyBudget();
                V v_an = ((v_rot * (-V(0.6))) + ((v_i / v_m) * v_TAU));
                V v_t = (root[L"h"_k]({v_s, v_i, V(3)}) % V(4));
                V v_r0 = (v_R * V(0.915));
                V v_r1 = (v_R * V(0.985));
                V v_c = V(std::cos((v_an).number()));
                V v_sn = V(std::sin((v_an).number()));
                if(V(v_t == V(0))){
                    v_env.invoke(L"line"_k, {list({list({(v_cx + (v_c * v_r0)), (v_cy + (v_sn * v_r0))}), list({(v_cx + (v_c * v_r1)), (v_cy + (v_sn * v_r1))})}), v_col, v_lw, v_a, V(false)});
                }else{
                    if(V(v_t == V(1))){
                        v_env.invoke(L"circle"_k, {(v_cx + ((v_c * (v_r0 + v_r1)) / V(2))), (v_cy + ((v_sn * (v_r0 + v_r1)) / V(2))), (v_R * V(0.012)), V(nullptr), v_col, v_lw, v_a, V(false)});
                    }else{
                        if(V(v_t == V(2))){
                            V v_q = ((v_r0 + v_r1) / V(2));
                            V v_d = (v_R * V(0.018));
                            v_env.invoke(L"line"_k, {list({list({((v_cx + (v_c * v_q)) - (v_sn * v_d)), ((v_cy + (v_sn * v_q)) + (v_c * v_d))}), list({((v_cx + (v_c * v_q)) + (v_sn * v_d)), ((v_cy + (v_sn * v_q)) - (v_c * v_d))})}), v_col, v_lw, v_a, V(false)});
                        }
                    }
                }
            }
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"hrWatchEye"_v, record({
        {L"name"_k, L"見ている目"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v})})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"reticle"_v},
        {L"draw"_k, formula([=](Arguments args21) mutable -> V {
            V v_env = args21[0];
            V v_bb0 = args21[1];
            V v_Pd = args21[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item22 = v_env;
            V v_W = item22[L"W"_k];
            V v_H = item22[L"H"_k];
            V v_sc = item22[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_ew = (v_u * (v_Pd[L"big"_k] ? V(0.22) : V(0.16)));
            V v_eh = (v_ew * V(0.26));
            V v_x = (v_Pd[L"right"_k] ? ((v_W - (v_u * V(0.07))) - (v_ew / V(2))) : ((v_u * V(0.07)) + (v_ew / V(2))));
            V v_y = (v_Pd[L"low"_k] ? ((v_H - (v_u * V(0.08))) - v_eh) : ((v_u * V(0.08)) + v_eh));
            if(v_overlaps({v_bb, (v_x - (v_ew / V(2))), (v_y - v_eh), (v_x + (v_ew / V(2))), (v_y + v_eh), (v_u * V(0.02))})){
                (v_y = (v_Pd[L"low"_k] ? maximum({v_y, minimum({(v_H - (v_eh * V(1.2))), (v_bb[L"y1"_k] + (v_eh * V(1.6)))})}) : minimum({v_y, maximum({(v_eh * V(1.2)), (v_bb[L"y0"_k] - (v_eh * V(1.6)))})})));
            }
            V v_open = (v_E[L"outCubic"_k]({v_clamp({((v_env[L"lt"_k] - V(0.2)) / V(0.6))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_bt = v_env[L"ltb"_k];
            for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                verifyBudget();
                V v_at = ((V(0.9) + (root[L"r"_k]({v_s, v_k, V(5)}) * V(3))) + (v_k * V(1.3)));
                V v_d = V(std::abs(((v_bt - v_at)).number()));
                if(V(v_d < V(0.08))){
                    (v_open *= (v_d / V(0.08)));
                }
            }
            if(V(v_open <= V(0.01))){
                v_env.invoke(L"line"_k, {list({list({(v_x - (v_ew / V(2))), v_y}), list({(v_x + (v_ew / V(2))), v_y})}), v_sc[L"fg"_k], maximum({V(1.2), (v_u * V(0.003))}), ((V(0.8) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))) * v_clamp({(v_env[L"lt"_k] / V(0.2))})), V(false)});
                return V{};
            }
            V v_col = v_sc[L"fg"_k];
            V v_lw = maximum({V(1.2), (v_u * V(0.003))});
            V v_ctx = v_env[L"ctx"_k];
            V v_lid = formula([=](Arguments args23) mutable -> V {
                V v_sgn = args23[0];
                V v_pts = list({});
                for(V v_i = V(0); V(v_i <= V(16)); (v_i++)){
                    verifyBudget();
                    V v_f = (v_i / V(16));
                    V v_xx = ((v_x - (v_ew / V(2))) + (v_ew * v_f));
                    v_pts.invoke(L"push"_k, {list({v_xx, (v_y + (((v_sgn * V(std::sin(((V(3.141592653589793) * v_f)).number()))) * v_eh) * v_open))})});
                }
                return v_pts;
            });
            V v_top = v_lid({(-V(1))});
            V v_bot = v_lid({V(1)});
            V v_tx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_ty = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_an = V(std::atan2(((v_ty - v_y)).number(), ((v_tx - v_x)).number()));
            V v_look = minimum({V(1), (V(std::hypot(((v_tx - v_x)).number(), ((v_ty - v_y)).number())) / v_u)});
            V v_ix = ((v_x + (((V(std::cos((v_an).number())) * v_ew) * V(0.18)) * v_look)) + ((root[L"noise1"_k]({(v_bt * V(0.8)), v_s}) * v_ew) * V(0.03)));
            V v_iy = (v_y + (((V(std::sin((v_an).number())) * v_eh) * V(0.3)) * v_look));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_top.invoke(L"forEach"_k, {formula([&](Arguments args24) mutable -> V {
                V v_p = args24[0];
                V v_i = args24[1];
                return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
            })});
            for(V v_i = (v_bot[L"length"_k] - V(1)); V(v_i >= V(0)); (v_i--)){
                verifyBudget();
                v_ctx.invoke(L"lineTo"_k, {v_bot[v_i][V(0)], v_bot[v_i][V(1)]});
            }
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"clip"_k);
            v_env.invoke(L"circle"_k, {v_ix, v_iy, (v_eh * V(0.78)), V(nullptr), v_col, v_lw, V(1), V(false)});
            v_env.invoke(L"circle"_k, {v_ix, v_iy, (v_eh * V(0.34)), (v_isDark({v_sc[L"bg"_k]}) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), V(nullptr), V(0), V(1), V(false)});
            v_ctx.invoke(L"restore"_k);
            v_env.invoke(L"line"_k, {v_top, v_col, (v_lw * V(1.3)), V(1), V(false)});
            v_env.invoke(L"line"_k, {v_bot, v_col, v_lw, V(1), V(false)});
            for(V v_k = V(0); V(v_k < V(5)); (v_k++)){
                verifyBudget();
                V v_f = (V(0.2) + (v_k * V(0.15)));
                V v_p = v_top[round((v_f * V(16)))];
                v_env.invoke(L"line"_k, {list({v_p, list({(v_p[V(0)] + (((v_f - V(0.5)) * v_ew) * V(0.12))), (v_p[V(1)] - ((v_eh * V(0.35)) * v_open))})}), v_col, (v_lw * V(0.8)), V(0.8), V(false)});
            }
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"hrStaticPatch"_v, record({
        {L"name"_k, L"砂嵐の欠片"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"glitchRects"_v},
        {L"draw"_k, formula([=](Arguments args25) mutable -> V {
            V v_env = args25[0];
            V v_bb0 = args25[1];
            V v_Pd = args25[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item26 = v_env;
            V v_W = item26[L"W"_k];
            V v_H = item26[L"H"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_st = v_env[L"step"_k];
            V v_u = v_U({v_env});
            V v_ctx = v_env[L"ctx"_k];
            V v_a0 = v_inOut({v_env, V(0.2)});
            if(V(v_a0 <= V(0))){
                return V{};
            }
            V v_n = (V(3) + (([&](V t)->V{return bool(t) ? t : V(2);})(v_Pd[L"n"_k]) * V(2)));
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                if(V(root[L"r"_k]({v_s, v_k, v_st, V(1)}) < V(0.35))){
                    continue;
                }
                V v_w = (v_u * root[L"rr"_k]({V(0.06), V(0.2), v_s, v_k, V(2)}));
                V v_h = (v_u * root[L"rr"_k]({V(0.02), V(0.07), v_s, v_k, V(3)}));
                V v_edge = (root[L"h"_k]({v_s, v_k, V(4)}) % V(4));
                V v_x = (root[L"r"_k]({v_s, v_k, V(5)}) * (v_W - v_w));
                V v_y = (root[L"r"_k]({v_s, v_k, V(6)}) * (v_H - v_h));
                if(V(v_edge == V(0))){
                    (v_y = (root[L"rr"_k]({V(0.02), V(0.18), v_s, v_k, V(7)}) * v_H));
                }else{
                    if(V(v_edge == V(1))){
                        (v_y = ((v_H - v_h) - (root[L"rr"_k]({V(0.02), V(0.18), v_s, v_k, V(7)}) * v_H)));
                    }else{
                        if(V(v_edge == V(2))){
                            (v_x = (root[L"rr"_k]({V(0.01), V(0.1), v_s, v_k, V(7)}) * v_W));
                        }else{
                            (v_x = ((v_W - v_w) - (root[L"rr"_k]({V(0.01), V(0.1), v_s, v_k, V(7)}) * v_W)));
                        }
                    }
                }
                (v_x += ((root[L"rs"_k]({v_s, v_k, (v_st >> V(1)), V(8)}) * v_u) * V(0.02)));
                if(v_overlaps({v_bb, v_x, v_y, (v_x + v_w), (v_y + v_h), (v_u * V(0.02))})){
                    continue;
                }
                V v_N = v_noiseCv({(v_st + v_k)});
                V v_sx = V(std::floor(((root[L"r"_k]({v_s, v_k, v_st, V(9)}) * V(64))).number()));
                V v_sy = V(std::floor(((root[L"r"_k]({v_s, v_k, v_st, V(10)}) * V(48))).number()));
                (v_ctx.at(L"globalAlpha"_k) = (v_a0 * root[L"rr"_k]({V(0.45), V(0.85), v_s, v_k, v_st, V(11)})));
                v_ctx.invoke(L"drawImage"_k, {v_N, v_sx, v_sy, V(48), V(24), v_x, v_y, v_w, v_h});
            }
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"hrDustBeam"_v, record({
        {L"name"_k, L"光の筋と埃"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"emotional"_v})})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"back"_v},
        {L"subtle"_k, V(true)},
        {L"ae"_k, L"sparks"_v},
        {L"draw"_k, formula([=](Arguments args27) mutable -> V {
            V v_env = args27[0];
            V v_bb0 = args27[1];
            V v_Pd = args27[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V item28 = v_env;
            V v_W = item28[L"W"_k];
            V v_H = item28[L"H"_k];
            V v_sc = item28[L"sc"_k];
            V v_ctx = item28[L"ctx"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_a = v_inOut({v_env, V(0.8)});
            if(V(v_a <= V(0))){
                return V{};
            }
            V v_L = v_lightOf({v_sc});
            V v_right = V(!V(!v_Pd[L"right"_k]));
            V v_x0 = (v_right ? (v_W * V(0.78)) : (v_W * V(0.22)));
            V v_w0 = (v_W * V(0.12));
            V v_w1 = (v_W * V(0.34));
            V v_sl = (((v_right ? (-V(1)) : V(1)) * v_W) * V(0.28));
            V v_poly = list({list({(v_x0 - (v_w0 / V(2))), (-V(2))}), list({(v_x0 + (v_w0 / V(2))), (-V(2))}), list({((v_x0 + v_sl) + (v_w1 / V(2))), (v_H + V(2))}), list({((v_x0 + v_sl) - (v_w1 / V(2))), (v_H + V(2))})});
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), V(0), V(0), v_H});
            V v_k = (v_isDark({v_sc[L"bg"_k]}) ? V(0.1) : V(0.22));
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_L, (v_k * v_a).invoke(L"toFixed"_k, {V(3)})})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_L, V(0)})});
            v_ctx.invoke(L"save"_k);
            if(V(!v_isDark({v_sc[L"bg"_k]}))){
                (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_nightC({v_sc}), (V(0.12) * v_a).invoke(L"toFixed"_k, {V(3)})}));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(-V(10)), (-V(10)), (v_W + V(20)), (v_H + V(20))});
                v_poly.invoke(L"forEach"_k, {formula([&](Arguments args29) mutable -> V {
                    V v_p = args29[0];
                    V v_i = args29[1];
                    return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
                })});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
            }
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"beginPath"_k);
            v_poly.invoke(L"forEach"_k, {formula([&](Arguments args30) mutable -> V {
                V v_p = args30[0];
                V v_i = args30[1];
                return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
            })});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"clip"_k);
            V v_dustC = (v_isDark({v_sc[L"bg"_k]}) ? v_L : v_sc[L"sub"_k]);
            V v_t = v_env[L"ltb"_k];
            for(V v_i = V(0); V(v_i < V(46)); (v_i++)){
                verifyBudget();
                V v_fy = v_wrap({(root[L"r"_k]({v_s, v_i, V(1)}) + (v_t * root[L"rr"_k]({V(0.004), V(0.02), v_s, v_i, V(2)}))), V(1)});
                V v_y = (v_fy * v_H);
                V v_f = root[L"r"_k]({v_s, v_i, V(3)});
                V v_cx = (v_x0 + (v_sl * v_fy));
                V v_ww = (v_w0 + ((v_w1 - v_w0) * v_fy));
                V v_x = ((v_cx + ((v_f - V(0.5)) * v_ww)) + ((V(std::sin((((v_t * V(0.7)) + v_i)).number())) * v_u) * V(0.01)));
                v_env.invoke(L"circle"_k, {v_x, v_y, (v_u * root[L"rr"_k]({V(0.0012), V(0.0035), v_s, v_i, V(4)})), v_dustC, V(nullptr), V(0), ((v_a * (V(0.35) + (V(0.35) * V(std::sin((((v_t * V(1.5)) + v_i)).number()))))) * (V(1) - (v_fy * V(0.6)))), V(false)});
            }
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"hrDrips"_v, record({
        {L"name"_k, L"垂れる墨"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"blobs"_v},
        {L"draw"_k, formula([=](Arguments args31) mutable -> V {
            V v_env = args31[0];
            V v_bb0 = args31[1];
            V v_Pd = args31[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item32 = v_env;
            V v_W = item32[L"W"_k];
            V v_H = item32[L"H"_k];
            V v_sc = item32[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            if(V(v_out <= V(0))){
                return V{};
            }
            V v_col = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k], V(0.35)}) : v_nightC({v_sc}));
            V v_band = ((v_u * V(0.03)) * v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / V(0.4))})}));
            V v_pts = list({list({(-V(4)), (-V(4))}), list({(v_W + V(4)), (-V(4))})});
            for(V v_i = V(40); V(v_i >= V(0)); (v_i--)){
                verifyBudget();
                v_pts.invoke(L"push"_k, {list({((v_W * v_i) / V(40)), (v_band * (V(0.6) + (V(0.6) * root[L"r"_k]({v_s, v_i, V(1)}))))})});
            }
            v_env.invoke(L"poly"_k, {v_pts, v_col, (V(0.9) * v_out), V(false)});
            V v_n = (V(7) + ((v_Pd[L"n"_k] | V(0)) * V(3)));
            V v_lim = maximum({(v_band * V(2)), (v_bb[L"y0"_k] - (v_u * V(0.05)))});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_x = (v_W * (V(0.03) + (V(0.94) * root[L"r"_k]({v_s, v_k, V(2)}))));
                V v_g = v_E[L"outCubic"_k]({v_clamp({((v_env[L"lt"_k] - (root[L"r"_k]({v_s, v_k, V(3)}) * V(0.8))) / (V(2.5) + (root[L"r"_k]({v_s, v_k, V(4)}) * V(3))))})});
                V v_L = ((v_u * root[L"rr"_k]({V(0.06), V(0.3), v_s, v_k, V(5)})) * v_g);
                if(([&](V t)->V{return bool(t) ? V(v_x < (v_bb[L"x1"_k] + (v_u * V(0.03)))) : t;})(V(v_x > (v_bb[L"x0"_k] - (v_u * V(0.03)))))){
                    (v_L = minimum({v_L, (v_lim - v_band)}));
                }
                if(V(v_L <= V(1))){
                    continue;
                }
                V v_w = (v_u * root[L"rr"_k]({V(0.004), V(0.012), v_s, v_k, V(6)}));
                v_env.invoke(L"poly"_k, {list({list({(v_x - v_w), (v_band * V(0.5))}), list({(v_x + v_w), (v_band * V(0.5))}), list({(v_x + (v_w * V(0.7))), (v_band + v_L)}), list({(v_x - (v_w * V(0.7))), (v_band + v_L)})}), v_col, (V(0.9) * v_out), V(false)});
                v_env.invoke(L"circle"_k, {v_x, (v_band + v_L), (v_w * V(1.35)), v_col, V(nullptr), V(0), (V(0.9) * v_out), V(false)});
            }
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"hrCracks"_v, record({
        {L"name"_k, L"ひび割れ"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v, L"glitch"_v})})},
        {L"w"_k, V(0.7)},
        {L"layer"_k, L"front"_v},
        {L"ae"_k, L"lineBurst"_v},
        {L"draw"_k, formula([=](Arguments args33) mutable -> V {
            V v_env = args33[0];
            V v_bb0 = args33[1];
            V v_Pd = args33[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_center({v_env, v_bb0});
            V item34 = v_env;
            V v_W = item34[L"W"_k];
            V v_H = item34[L"H"_k];
            V v_sc = item34[L"sc"_k];
            V v_s = (v_Pd[L"seed"_k] | V(0));
            V v_u = v_U({v_env});
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            if(V(v_out <= V(0))){
                return V{};
            }
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / V(1.6))})});
            V v_ox = (v_Pd[L"right"_k] ? v_W : V(0));
            V v_oy = (v_Pd[L"low"_k] ? v_H : V(0));
            V v_col = v_sc[L"fg"_k];
            V v_lw = maximum({V(1), (v_u * V(0.0018))});
            V v_base = V(std::atan2((((v_H / V(2)) - v_oy)).number(), (((v_W / V(2)) - v_ox)).number()));
            auto* state_v_branch_1 = pool->make(V{});
            (*state_v_branch_1) = formula([=](Arguments args35) mutable -> V {
                V v_x = args35[0];
                V v_y = args35[1];
                V v_an = args35[2];
                V v_len = args35[3];
                V v_depth = args35[4];
                V v_id = args35[5];
                V v_pts = list({list({v_x, v_y})});
                V v_cx = v_x;
                V v_cy = v_y;
                V v_m = V(7);
                for(V v_i = V(1); V(v_i <= v_m); (v_i++)){
                    verifyBudget();
                    V v_a = (v_an + (root[L"rs"_k]({v_s, v_id, v_i, V(1)}) * V(0.5)));
                    (v_cx += ((V(std::cos((v_a).number())) * v_len) / v_m));
                    (v_cy += ((V(std::sin((v_a).number())) * v_len) / v_m));
                    if(v_overlaps({v_bb, v_cx, v_cy, v_cx, v_cy, (v_u * V(0.03))})){
                        break;
                    }
                    v_pts.invoke(L"push"_k, {list({v_cx, v_cy})});
                }
                v_env.invoke(L"polyPartial"_k, {v_pts, v_clamp({((v_e * (V(1) + (v_depth * V(0.2)))) - (v_depth * V(0.25)))}), v_col, (v_lw * (V(1.4) - (v_depth * V(0.35)))), (V(0.75) * v_out), V(false)});
                if(V(v_depth < V(2))){
                    for(V v_k = V(0); V(v_k < V(2)); (v_k++)){
                        verifyBudget();
                        V v_j = (V(2) + (root[L"h"_k]({v_s, v_id, v_k, V(3)}) % ([&](V t)->V{return bool(t) ? t : V(1);})((v_pts[L"length"_k] - V(1)))));
                        V v_p = v_pts[minimum({v_j, (v_pts[L"length"_k] - V(1))})];
                        (*state_v_branch_1)({v_p[V(0)], v_p[V(1)], (v_an + ((v_k ? V(0.6) : (-V(0.6))) * root[L"rr"_k]({V(0.6), V(1.2), v_s, v_id, v_k, V(4)}))), (v_len * V(0.5)), (v_depth + V(1)), (((v_id * V(3)) + v_k) + V(1))});
                    }
                }
                return {};
            });
            for(V v_r = V(0); V(v_r < V(3)); (v_r++)){
                verifyBudget();
                (*state_v_branch_1)({v_ox, v_oy, ((v_base + ((v_r - V(1)) * V(0.35))) + (root[L"rs"_k]({v_s, v_r, V(9)}) * V(0.15))), (v_u * root[L"rr"_k]({V(0.28), V(0.42), v_s, v_r, V(10)})), V(0), (v_r + V(1))});
            }
            return {};
        })}
    })});
    v_bgReg({L"hrFailingLamp"_v, record({
        {L"ae"_k, L"vignettePulse"_v},
        {L"name"_k, L"切れかけの灯"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args36) mutable -> V {
            V v_rng = args36[0];
            return record({{L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000000)})}, {L"x"_k, v_rng.invoke(L"range"_k, {V(0.35), V(0.65)})}, {L"rate"_k, v_rng.invoke(L"range"_k, {V(0.7), V(1.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args37) mutable -> V {
            V v_env = args37[0];
            V v_Pm = args37[1];
            V v_ctx = args37[2];
            V item38 = v_env;
            V v_W = item38[L"W"_k];
            V v_H = item38[L"H"_k];
            V v_sc = item38[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_u = v_U({v_env});
            V v_lv = v_lamp({v_t, (v_Pm[L"seed"_k] | V(0)), ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"rate"_k])});
            V v_fi = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.6))})});
            V v_L = v_lightOf({v_sc});
            V v_dk = v_nightC({v_sc});
            V v_cx = (v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Pm[L"x"_k]));
            V v_cy = ((-v_u) * V(0.1));
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, (V(std::hypot((v_W).number(), (v_H).number())) * V(0.9))});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_L, (((v_isDark({v_sc[L"bg"_k]}) ? V(0.16) : V(0.3)) * v_lv) * v_fi).invoke(L"toFixed"_k, {V(3)})})});
            v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_L, (((v_isDark({v_sc[L"bg"_k]}) ? V(0.04) : V(0.08)) * v_lv) * v_fi).invoke(L"toFixed"_k, {V(3)})})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_L, V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
            V v_v = v_ctx.invoke(L"createRadialGradient"_k, {(v_W / V(2)), (v_H / V(2)), (minimum({v_W, v_H}) * V(0.3)), (v_W / V(2)), (v_H / V(2)), (V(std::hypot((v_W).number(), (v_H).number())) * V(0.6))});
            v_v.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_dk, V(0)})});
            v_v.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_dk, ((V(0.75) - (V(0.25) * v_lv)) * v_fi).invoke(L"toFixed"_k, {V(3)})})});
            (v_ctx.at(L"fillStyle"_k) = v_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
            (v_ctx.at(L"globalAlpha"_k) = ((V(0.25) + (V(0.5) * v_lv)) * v_fi));
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, (v_isDark({v_sc[L"bg"_k]}) ? V(0.35) : V(0.15))}));
            v_ctx.invoke(L"fillRect"_k, {(v_cx - (v_u * V(0.12))), (v_u * V(0.012)), (v_u * V(0.24)), maximum({V(2), (v_u * V(0.006))})});
            return {};
        })}
    })});
    v_bgReg({L"hrCorridor"_v, record({
        {L"ae"_k, L"squareTunnel"_v},
        {L"name"_k, L"暗い廊下"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v})})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args39) mutable -> V {
            V v_rng = args39[0];
            return record({{L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000000)})}, {L"vx"_k, v_rng.invoke(L"range"_k, {V(0.44), V(0.56)})}, {L"vy"_k, v_rng.invoke(L"range"_k, {V(0.44), V(0.54)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.45)})}, {L"doors"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"draw"_k, formula([=](Arguments args40) mutable -> V {
            V v_env = args40[0];
            V v_Pm = args40[1];
            V v_ctx = args40[2];
            V item41 = v_env;
            V v_W = item41[L"W"_k];
            V v_H = item41[L"H"_k];
            V v_sc = item41[L"sc"_k];
            V v_t = v_bgT({v_env});
            V v_u = v_U({v_env});
            V v_fi = v_E[L"outCubic"_k]({v_clamp({(v_t / V(0.6))})});
            V v_vx = (v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Pm[L"vx"_k]));
            V v_vy = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Pm[L"vy"_k]));
            V v_bw = (v_W * V(0.08));
            V v_bh = (v_H * V(0.1));
            V v_col = v_layC({v_sc, (v_isDark({v_sc[L"bg"_k]}) ? V(0.28) : V(0.22))});
            V v_lw = maximum({V(1.2), (v_u * V(0.0026))});
            V v_at = formula([=](Arguments args42) mutable -> V {
                V v_z = args42[0];
                V v_fx = args42[1];
                V v_fy = args42[2];
                return list({((v_vx + ((v_fx - v_vx) * v_z)) + (((v_bw * (V(v_fx < v_vx) ? (-V(1)) : V(1))) * (V(1) - v_z)) * V(0))), (v_vy + ((v_fy - v_vy) * v_z))});
            });
            V v_back = list({list({(v_vx - v_bw), (v_vy - v_bh)}), list({(v_vx + v_bw), (v_vy - v_bh)}), list({(v_vx + v_bw), (v_vy + v_bh)}), list({(v_vx - v_bw), (v_vy + v_bh)})});
            V v_corners = list({list({V(0), V(0)}), list({v_W, V(0)}), list({v_W, v_H}), list({V(0), v_H})});
            V v_lv = v_lamp({v_env[L"t"_k], ((v_Pm[L"seed"_k] | V(0)) + V(1)), V(1)});
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_vx, v_vy, V(0), v_vx, v_vy, (maximum({v_bw, v_bh}) * V(3))});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_lightOf({v_sc}), (((v_isDark({v_sc[L"bg"_k]}) ? V(0.22) : V(0.3)) * v_lv) * v_fi).invoke(L"toFixed"_k, {V(3)})})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_lightOf({v_sc}), V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {(v_vx - (v_bw * V(4))), (v_vy - (v_bh * V(4))), (v_bw * V(8)), (v_bh * V(8))});
            (v_ctx.at(L"strokeStyle"_k) = v_col);
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            (v_ctx.at(L"globalAlpha"_k) = v_fi);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"moveTo"_k, {v_corners[v_i][V(0)], v_corners[v_i][V(1)]});
                v_ctx.invoke(L"lineTo"_k, {v_back[v_i][V(0)], v_back[v_i][V(1)]});
            }
            v_ctx.invoke(L"rect"_k, {(v_vx - v_bw), (v_vy - v_bh), (v_bw * V(2)), (v_bh * V(2))});
            V v_n = V(7);
            V v_sp = ([&](V t)->V{return bool(t) ? t : V(0.35);})(v_Pm[L"spd"_k]);
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_f = v_wrap({((v_k / v_n) + ((v_t * v_sp) * V(0.12))), V(1)});
                V v_z = V(std::pow((v_f).number(), (V(2.2)).number()));
                V v_x0 = root[L"lerp"_k]({(v_vx - v_bw), V(0), v_z});
                V v_x1 = root[L"lerp"_k]({(v_vx + v_bw), v_W, v_z});
                V v_y0 = root[L"lerp"_k]({(v_vy - v_bh), V(0), v_z});
                V v_y1 = root[L"lerp"_k]({(v_vy + v_bh), v_H, v_z});
                v_ctx.invoke(L"moveTo"_k, {v_x0, v_y0});
                v_ctx.invoke(L"lineTo"_k, {v_x1, v_y0});
                v_ctx.invoke(L"moveTo"_k, {v_x0, v_y1});
                v_ctx.invoke(L"lineTo"_k, {v_x1, v_y1});
                if(([&](V t)->V{return bool(t) ? V((v_k % V(2)) == V(0)) : t;})(v_Pm[L"doors"_k])){
                    V v_z2 = V(std::pow((v_wrap({(v_f + V(0.05)), V(1)})).number(), (V(2.2)).number()));
                    if(V(v_z2 > v_z)){
                        V sourceentry43 = list({V(0), V(1)});
                        for(V entry43 : sourceentry43.each()){
                            verifyBudget();
                            V v_side = entry43;
                            V v_xa = (v_side ? v_x1 : v_x0);
                            V v_xb = (v_side ? root[L"lerp"_k]({(v_vx + v_bw), v_W, v_z2}) : root[L"lerp"_k]({(v_vx - v_bw), V(0), v_z2}));
                            V v_ya = root[L"lerp"_k]({v_y0, v_y1, V(0.25)});
                            V v_yb = root[L"lerp"_k]({root[L"lerp"_k]({(v_vy - v_bh), V(0), v_z2}), root[L"lerp"_k]({(v_vy + v_bh), v_H, v_z2}), V(0.25)});
                            v_ctx.invoke(L"moveTo"_k, {v_xa, v_y1});
                            v_ctx.invoke(L"lineTo"_k, {v_xa, v_ya});
                            v_ctx.invoke(L"lineTo"_k, {v_xb, v_yb});
                            v_ctx.invoke(L"lineTo"_k, {v_xb, root[L"lerp"_k]({(v_vy + v_bh), v_H, v_z2})});
                        }
                    }
                }
            }
            v_ctx.invoke(L"stroke"_k);
            V v_v = v_ctx.invoke(L"createRadialGradient"_k, {v_vx, v_vy, (minimum({v_W, v_H}) * V(0.2)), v_vx, v_vy, (V(std::hypot((v_W).number(), (v_H).number())) * V(0.65))});
            v_v.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_nightC({v_sc}), V(0)})});
            v_v.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_nightC({v_sc}), (V(0.55) * v_fi).invoke(L"toFixed"_k, {V(3)})})});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            (v_ctx.at(L"fillStyle"_k) = v_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
            return {};
        })}
    })});
    v_bgReg({L"hrMold"_v, record({
        {L"ae"_k, L"meshBlobs"_v},
        {L"name"_k, L"広がる染み"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.7)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args44) mutable -> V {
            V v_rng = args44[0];
            return record({{L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000000)})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(5)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.14)})}});
        })},
        {L"draw"_k, formula([=](Arguments args45) mutable -> V {
            V v_env = args45[0];
            V v_Pm = args45[1];
            V v_ctx = args45[2];
            V item46 = v_env;
            V v_W = item46[L"W"_k];
            V v_H = item46[L"H"_k];
            V v_sc = item46[L"sc"_k];
            V v_t = v_bgT({v_env});
            V v_u = v_U({v_env});
            V v_s = (v_Pm[L"seed"_k] | V(0));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_Pm[L"k"_k]);
            V v_stain = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], root[L"mix"_k]({v_sc[L"fg"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"sub"_k];})(v_sc[L"accent2"_k]), V(0.5)}), v_k}) : root[L"mix"_k]({v_sc[L"bg"_k], root[L"mix"_k]({v_sc[L"sub"_k], L"#000000"_v, V(0.3)}), (v_k * V(1.4))}));
            V v_rim = (v_isDark({v_sc[L"bg"_k]}) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], (v_k * V(1.6))}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (v_k * V(1.3))}));
            for(V v_i = V(0); V(v_i < ([&](V t)->V{return bool(t) ? t : V(4);})(v_Pm[L"n"_k])); (v_i++)){
                verifyBudget();
                V v_edge = (root[L"h"_k]({v_s, v_i, V(1)}) % V(4));
                V v_f = root[L"r"_k]({v_s, v_i, V(2)});
                V v_cx = (V(v_edge == V(0)) ? (v_f * v_W) : (V(v_edge == V(1)) ? v_W : (V(v_edge == V(2)) ? (v_f * v_W) : V(0))));
                V v_cy = (V(v_edge == V(0)) ? V(0) : (V(v_edge == V(1)) ? (v_f * v_H) : (V(v_edge == V(2)) ? v_H : (v_f * v_H))));
                V v_R = (((v_u * root[L"rr"_k]({V(0.25), V(0.5), v_s, v_i, V(3)})) * (V(0.35) + (V(0.65) * v_E[L"outCubic"_k]({v_clamp({(v_t / root[L"rr"_k]({V(8), V(14), v_s, v_i, V(4)}))})})))) * v_E[L"outCubic"_k]({v_clamp({(v_t / V(0.8))})}));
                V v_m = V(36);
                V v_pts = list({});
                for(V v_j = V(0); V(v_j < v_m); (v_j++)){
                    verifyBudget();
                    V v_a = ((v_j / v_m) * v_TAU);
                    V v_r = (v_R * ((V(0.7) + (V(0.45) * root[L"noise1"_k]({(v_j * V(0.45)), (v_s + v_i)}))) + (V(0.04) * V(std::sin((((v_t * V(0.3)) + v_j)).number())))));
                    v_pts.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r))})});
                }
                v_env.invoke(L"blob"_k, {v_pts, v_stain, V(0.9), V(false)});
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"strokeStyle"_k) = v_rim);
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_u * V(0.003))}));
                (v_ctx.at(L"globalAlpha"_k) = V(0.6));
                v_ctx.invoke(L"beginPath"_k);
                v_pts.invoke(L"forEach"_k, {formula([&](Arguments args47) mutable -> V {
                    V v_p = args47[0];
                    V v_j = args47[1];
                    return (v_j ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
                })});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"stroke"_k);
                v_ctx.invoke(L"restore"_k);
                for(V v_j = V(0); V(v_j < V(14)); (v_j++)){
                    verifyBudget();
                    V v_a = (root[L"r"_k]({v_s, v_i, v_j, V(5)}) * v_TAU);
                    V v_r = (v_R * root[L"rr"_k]({V(1.02), V(1.25), v_s, v_i, v_j, V(6)}));
                    v_env.invoke(L"circle"_k, {(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r)), (v_u * root[L"rr"_k]({V(0.002), V(0.008), v_s, v_i, v_j, V(7)})), v_stain, V(nullptr), V(0), V(0.9), V(false)});
                }
            }
            return {};
        })}
    })});
    v_bgReg({L"hrDeadTrees"_v, record({
        {L"ae"_k, L"mountains"_v},
        {L"name"_k, L"枯れ木の森"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"emotional"_v})})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args48) mutable -> V {
            V v_rng = args48[0];
            return record({{L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000000)})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(5), V(8)})}, {L"fog"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.2)})}});
        })},
        {L"draw"_k, formula([=](Arguments args49) mutable -> V {
            V v_env = args49[0];
            V v_Pm = args49[1];
            V v_ctx = args49[2];
            V item50 = v_env;
            V v_W = item50[L"W"_k];
            V v_H = item50[L"H"_k];
            V v_sc = item50[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_u = v_U({v_env});
            V v_s = (v_Pm[L"seed"_k] | V(0));
            V v_fi = v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / V(0.8))})});
            V v_layers = list({list({V(0.07), V(0.75), V(0.8)}), list({V(0.13), V(1), V(1.15)})});
            v_layers.invoke(L"forEach"_k, {formula([&](Arguments args51) mutable -> V {
                V item52 = args51[0];
                V v_k = item52[0u];
                V v_hk = item52[1u];
                V v_sk = item52[2u];
                V v_l = args51[1];
                V v_col = (v_isDark({v_sc[L"bg"_k]}) ? v_layC({v_sc, (v_k * V(0.9))}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (v_k * V(1.6))}));
                (v_ctx.at(L"strokeStyle"_k) = v_col);
                (v_ctx.at(L"lineCap"_k) = L"round"_v);
                (v_ctx.at(L"globalAlpha"_k) = v_fi);
                V v_n = (([&](V t)->V{return bool(t) ? t : V(6);})(v_Pm[L"n"_k]) + (v_l * V(2)));
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_x = ((v_W * ((v_i + V(0.5)) + (root[L"rs"_k]({v_s, v_l, v_i, V(1)}) * V(0.35)))) / v_n);
                    V v_h = ((v_H * root[L"rr"_k]({V(0.7), V(1.05), v_s, v_l, v_i, V(2)})) * v_hk);
                    V v_sw = (V(std::sin(((((v_t * V(0.4)) + v_i) + v_l)).number())) * V(0.012));
                    auto* state_v_seg_2 = pool->make(V{});
                    (*state_v_seg_2) = formula([=](Arguments args53) mutable -> V {
                        V v_x0 = args53[0];
                        V v_y0 = args53[1];
                        V v_an = args53[2];
                        V v_len = args53[3];
                        V v_d = args53[4];
                        V v_id = args53[5];
                        V v_x1 = (v_x0 + (V(std::cos((v_an).number())) * v_len));
                        V v_y1 = (v_y0 + (V(std::sin((v_an).number())) * v_len));
                        (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (((v_u * V(0.02)) * v_sk) * V(std::pow((V(0.55)).number(), (v_d).number())))}));
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"moveTo"_k, {v_x0, v_y0});
                        v_ctx.invoke(L"lineTo"_k, {v_x1, v_y1});
                        v_ctx.invoke(L"stroke"_k);
                        if(V(v_d >= V(4))){
                            return V{};
                        }
                        V v_nb = V(2);
                        for(V v_b = V(0); V(v_b < v_nb); (v_b++)){
                            verifyBudget();
                            (*state_v_seg_2)({v_x1, v_y1, ((v_an + ((v_b ? V(1) : (-V(1))) * root[L"rr"_k]({V(0.25), V(0.7), v_s, v_id, v_b, V(3)}))) + (v_sw * (v_d + V(1)))), (v_len * root[L"rr"_k]({V(0.55), V(0.78), v_s, v_id, v_b, V(4)})), (v_d + V(1)), (((v_id * V(2)) + v_b) + V(1))});
                        }
                        return {};
                    });
                    (*state_v_seg_2)({v_x, (v_H + V(2)), (((-V(3.141592653589793)) / V(2)) + (root[L"rs"_k]({v_s, v_l, v_i, V(5)}) * V(0.08))), (v_h * V(0.42)), V(0), ((((v_l * V(50)) + v_i) * V(64)) + V(1))});
                }
                return {};
            })});
            V v_f = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_H * V(0.45)), V(0), v_H});
            v_f.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_lightOf({v_sc}), V(0)})});
            v_f.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({(v_isDark({v_sc[L"bg"_k]}) ? v_layC({v_sc, V(0.5)}) : v_sc[L"bg"_k]), (([&](V t)->V{return bool(t) ? t : V(0.15);})(v_Pm[L"fog"_k]) * v_fi).invoke(L"toFixed"_k, {V(3)})})});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            (v_ctx.at(L"fillStyle"_k) = v_f);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_H * V(0.45)), v_W, (v_H * V(0.55))});
            return {};
        })}
    })});
    V v_KM = formula([=](Arguments args54) mutable -> V {
        V v_env = args54[0];
        return v_clamp({(([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]) * V(1.25)), V(0), V(1.25)});
    });
    v_reg({L"cam"_v, L"hrNervous"_v, record({
        {L"ae"_k, L"handheld"_v},
        {L"name"_k, L"怯えた手持ち"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args55) mutable -> V {
            V v_rng = args55[0];
            return record({{L"f"_k, v_rng.invoke(L"range"_k, {V(0.9), V(1.3)})}, {L"jerk"_k, v_rng.invoke(L"range"_k, {V(0.6), V(1)})}});
        })},
        {L"get"_k, formula([=](Arguments args56) mutable -> V {
            V v_env = args56[0];
            V v_Pm = args56[1];
            V v_K = v_KM({v_env});
            V v_f = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"f"_k]);
            V v_t = v_env[L"lt"_k];
            V v_sd = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_x = (((((root[L"noise1"_k]({((v_t * v_f) * V(1.7)), v_sd}) * V(0.6)) + (root[L"noise1"_k]({((v_t * v_f) * V(5.3)), (v_sd + V(1))}) * V(0.4))) * v_env[L"W"_k]) * V(0.009)) * v_K);
            V v_y = ((((((root[L"noise1"_k]({((v_t * v_f) * V(1.4)), (v_sd + V(2))}) * V(0.6)) + (root[L"noise1"_k]({((v_t * v_f) * V(4.7)), (v_sd + V(3))}) * V(0.4))) * v_env[L"H"_k]) * V(0.011)) * v_K) + (((V(std::sin(((v_t * V(2.2))).number())) * v_env[L"H"_k]) * V(0.004)) * v_K));
            V v_rot = ((root[L"noise1"_k]({((v_t * v_f) * V(1.1)), (v_sd + V(4))}) * V(1.2)) * v_K);
            V v_per = V(1.6);
            V v_cyc = V(std::floor(((v_t / v_per)).number()));
            V v_since = ((v_t - (v_cyc * v_per)) - ((root[L"r"_k]({v_sd, v_cyc, V(5)}) * v_per) * V(0.6)));
            if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_sd, v_cyc, V(6)}) < (V(0.65) * ([&](V t)->V{return bool(t) ? t : V(0.8);})(v_Pm[L"jerk"_k]))) : t;})(V(v_since > V(0)))){
                V v_d = (V(std::exp((((-v_since) * V(9))).number())) * v_K);
                (v_x += (((root[L"rs"_k]({v_sd, v_cyc, V(7)}) * v_env[L"W"_k]) * V(0.025)) * v_d));
                (v_y += (((root[L"rs"_k]({v_sd, v_cyc, V(8)}) * v_env[L"H"_k]) * V(0.03)) * v_d));
                (v_rot += ((root[L"rs"_k]({v_sd, v_cyc, V(9)}) * V(3)) * v_d));
            }
            return record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_rot}, {L"s"_k, V(1.03)}, {L"blur"_k, V(0)}});
        })}
    })});
    v_reg({L"cam"_v, L"hrDutchSnap"_v, record({
        {L"ae"_k, L"dutch"_v},
        {L"name"_k, L"不意の傾き"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.7)},
        {L"strong"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args57) mutable -> V {
            V v_rng = args57[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.65)})}, {L"a"_k, ([&]()->V{V before24569=v_rng.invoke(L"range"_k, {V(3), V(4.8)});return before24569 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}});
        })},
        {L"get"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_Pm = args58[1];
            V v_K = v_KM({v_env});
            V v_d = v_env[L"cut"_k][L"dur"_k];
            V v_u = v_clamp({(v_env[L"lt"_k] / maximum({V(0.3), v_d}))});
            V v_q = v_clamp({((v_env[L"lt"_k] - (v_d * ([&](V t)->V{return bool(t) ? t : V(0.55);})(v_Pm[L"at"_k]))) / V(0.1))});
            V v_e = v_E[L"outBack"_k]({v_q, V(2.5)});
            return record({{L"s"_k, ((V(1) + ((V(0.045) * v_K) * v_E[L"inOutSine"_k]({v_u}))) + ((V(0.02) * v_K) * v_e))}, {L"rot"_k, ((([&](V t)->V{return bool(t) ? t : V(4);})(v_Pm[L"a"_k]) * minimum({V(1), v_K})) * v_e)}, {L"y"_k, ((((-v_env[L"H"_k]) * V(0.006)) * v_K) * v_e)}});
        })}
    })});
    V v_evS = formula([=](Arguments args59) mutable -> V {
        V v_ev = args59[0];
        return root[L"h"_k]({round((v_ev[L"t"_k] * V(1000))), V(9127)});
    });
    V v_fx = formula([=](Arguments args60) mutable -> V {
        V v_k = args60[0];
        V v_d = args60[1];
        return v_reg({L"fx"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args61) mutable -> V {
                V v_ctx = args61[0];
                V v_ev = args61[1];
                V v_k2 = args61[2];
                V v_I = args61[3];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup62{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_ctx, v_ev, v_clamp({v_k2}), v_I});
                }}
                return {};
            })}
        })})});
    });
    v_fx({L"hrSubliminal"_v, record({
        {L"name"_k, L"サブリミナル"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(2)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"invert"_v},
        {L"draw"_k, formula([=](Arguments args63) mutable -> V {
            V v_ctx = args63[0];
            V v_ev = args63[1];
            V v_k = args63[2];
            V v_I = args63[3];
            V item64 = v_I;
            V v_cw = item64[L"cw"_k];
            V v_ch = item64[L"ch"_k];
            V v_S = item64[L"S"_k];
            V v_sc = item64[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            if(V(v_k > V(0.55))){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_z = (V(1.25) + (V(0.2) * root[L"r"_k]({v_s, V(1)})));
            V v_cx = (v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.08))));
            V v_cy = (v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(3)}) * V(0.08))));
            v_ctx.invoke(L"drawImage"_k, {v_S, (v_cx - (v_cx * v_z)), (v_cy - (v_cy * v_z)), (v_cw * v_z), (v_ch * v_z)});
            (v_ctx.at(L"globalCompositeOperation"_k) = L"difference"_v);
            (v_ctx.at(L"fillStyle"_k) = L"#ffffff"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalCompositeOperation"_k) = L"multiply"_v);
            (v_ctx.at(L"fillStyle"_k) = root[L"fitContrast"_k]({v_sc[L"accent"_k], L"#ffffff"_v, V(2.5)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            (v_ctx.at(L"globalAlpha"_k) = V(0.25));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"hrSignalLoss"_v, record({
        {L"name"_k, L"映像の途切れ"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"editorial"_v})})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(9)},
        {L"pre"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"blackFrame"_v},
        {L"draw"_k, formula([=](Arguments args65) mutable -> V {
            V v_ctx = args65[0];
            V v_ev = args65[1];
            V v_k = args65[2];
            V v_I = args65[3];
            V item66 = v_I;
            V v_cw = item66[L"cw"_k];
            V v_ch = item66[L"ch"_k];
            V v_S = item66[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_st = ((v_I[L"step"_k] * V(7)) + v_s);
            if(V(v_k < V(0.3))){
                V v_q = (v_k / V(0.3));
                V v_n = V(10);
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_y = V(std::floor((((v_ch * v_i) / v_n)).number()));
                    V v_h = V(std::ceil(((v_ch / v_n)).number()));
                    if(V(root[L"r"_k]({v_st, v_i, V(1)}) < (V(0.5) * v_q))){
                        v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_y, v_cw, v_h, (((root[L"rs"_k]({v_st, v_i, V(2)}) * v_cw) * V(0.12)) * v_q), v_y, v_cw, v_h});
                    }
                }
                (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_q));
                (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
                return V{};
            }
            if(V(v_k < V(0.78))){
                (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
                V v_fs = maximum({V(10), round((minimum({v_cw, v_ch}) * V(0.035)))});
                (v_ctx.at(L"font"_k) = root[L"fontCSS"_k]({L"mono"_v, v_fs}));
                (v_ctx.at(L"textAlign"_k) = L"left"_v);
                (v_ctx.at(L"textBaseline"_k) = L"middle"_v);
                (v_ctx.at(L"fillStyle"_k) = L"#ffffff"_v);
                (v_ctx.at(L"globalAlpha"_k) = (V((v_I[L"step"_k] % V(4)) < V(3)) ? V(0.85) : V(0.3)));
                v_ctx.invoke(L"fillText"_k, {L"NO SIGNAL"_v, (v_cw * V(0.06)), (v_ch * V(0.08))});
                (v_ctx.at(L"globalAlpha"_k) = V(0.6));
                v_ctx.invoke(L"fillText"_k, {(L"CH "_v + string((V(3) + (v_s % V(9)))).invoke(L"padStart"_k, {V(2), L"0"_v})), (v_cw * V(0.06)), ((v_ch * V(0.08)) + (v_fs * V(1.5)))});
                return V{};
            }
            V v_q = ((v_k - V(0.78)) / V(0.22));
            V v_oy = round((((V(1) - v_q) * v_ch) * V(0.5)));
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_oy});
            v_ctx.invoke(L"drawImage"_k, {v_S, V(0), (v_oy - v_ch)});
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_oy - maximum({V(3), (v_ch * V(0.03))})), v_cw, maximum({V(3), (v_ch * V(0.03))})});
            return {};
        })}
    })});
    v_fx({L"hrPassingShadow"_v, record({
        {L"name"_k, L"横切る影"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.5)},
        {L"dur"_k, V(5)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args67) mutable -> V {
            V v_ctx = args67[0];
            V v_ev = args67[1];
            V v_k = args67[2];
            V v_I = args67[3];
            V item68 = v_I;
            V v_cw = item68[L"cw"_k];
            V v_ch = item68[L"ch"_k];
            V v_s = v_evS({v_ev});
            V v_dir = (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_M = minimum({v_cw, v_ch});
            V v_x = (V(v_dir > V(0)) ? root[L"lerp"_k]({((-v_cw) * V(0.25)), (v_cw * V(1.25)), v_k}) : root[L"lerp"_k]({(v_cw * V(1.25)), ((-v_cw) * V(0.25)), v_k}));
            V v_w = (v_M * root[L"rr"_k]({V(0.22), V(0.32), v_s, V(2)}));
            V v_h = (v_ch * V(1.1));
            V v_top = (v_ch * root[L"rr"_k]({V(0.05), V(0.2), v_s, V(3)}));
            V v_dk = v_isDark({v_I[L"sc"_k][L"bg"_k]});
            (v_ctx.at(L"fillStyle"_k) = (v_dk ? root[L"mix"_k]({v_I[L"sc"_k][L"fg"_k], v_I[L"sc"_k][L"bg"_k], V(0.35)}) : L"#000000"_v));
            V v_fig = formula([=](Arguments args69) mutable -> V {
                V v_g = args69[0];
                V v_a = args69[1];
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {v_x, (v_top + (v_w * V(0.35))), ((v_w * V(0.3)) * v_g), ((v_w * V(0.38)) * v_g), V(0), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {(v_x - ((v_w * V(0.5)) * v_g)), v_h});
                v_ctx.invoke(L"quadraticCurveTo"_k, {(v_x - ((v_w * V(0.55)) * v_g)), (v_top + (v_w * V(0.75))), v_x, (v_top + (v_w * (V(0.7) - (V(0.05) * v_g))))});
                v_ctx.invoke(L"quadraticCurveTo"_k, {(v_x + ((v_w * V(0.55)) * v_g)), (v_top + (v_w * V(0.75))), (v_x + ((v_w * V(0.5)) * v_g)), v_h});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
                return {};
            });
            v_fig({V(1.12), (v_dk ? V(0.15) : V(0.3))});
            v_fig({V(1), (v_dk ? V(0.3) : V(0.65))});
            (v_ctx.at(L"filter"_k) = L"none"_v);
            return {};
        })}
    })});
    V v_trReg = formula([=](Arguments args70) mutable -> V {
        V v_k = args70[0];
        V v_d = args70[1];
        return v_reg({L"trans"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args71) mutable -> V {
                V v_ctx = args71[0];
                V v_A = args71[1];
                V v_B = args71[2];
                V v_p = args71[3];
                V v_I = args71[4];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup72{[&](){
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
        })})});
    });
    v_trReg({L"hrStaticCut"_v, record({
        {L"name"_k, L"砂嵐カット"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.4)},
        {L"ae"_k, L"pixelate"_v},
        {L"plan"_k, formula([=](Arguments args73) mutable -> V {
            V v_rng = args73[0];
            return record({{L"roll"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"draw"_k, formula([=](Arguments args74) mutable -> V {
            V v_ctx = args74[0];
            V v_A = args74[1];
            V v_B = args74[2];
            V v_p = args74[3];
            V v_I = args74[4];
            V v_Pm = args74[5];
            V item75 = v_I;
            V v_cw = item75[L"cw"_k];
            V v_ch = item75[L"ch"_k];
            V v_st = v_I[L"step"_k];
            V v_src = (V(v_p < V(0.5)) ? v_A : v_B);
            V v_nz = (V(v_p < V(0.5)) ? v_E[L"inQuad"_k]({(v_p / V(0.5))}) : (V(1) - v_E[L"outQuad"_k]({((v_p - V(0.5)) / V(0.5))})));
            V v_oy = (v_Pm[L"roll"_k] ? round((((V(std::sin(((v_p * V(3.141592653589793))).number())) * v_ch) * V(0.08)) * (V(v_p < V(0.5)) ? V(1) : (-V(1))))) : V(0));
            v_ctx.invoke(L"drawImage"_k, {v_src, V(0), v_oy});
            if(v_oy){
                v_ctx.invoke(L"drawImage"_k, {v_src, V(0), (V(v_oy > V(0)) ? (v_oy - v_ch) : (v_oy + v_ch))});
            }
            V v_N = v_noiseCv({v_st});
            V v_pat = v_ctx.invoke(L"createPattern"_k, {v_N, L"repeat"_v});
            V v_sz = maximum({V(1), round((v_ch / V(400)))});
            try{
                v_pat.invoke(L"setTransform"_k, {makeMatrix(list({(v_sz * V(2)), V(0), V(0), v_sz, (((-V(std::floor(((root[L"r"_k]({v_st, V(1)}) * V(128))).number()))) * v_sz) * V(2)), ((-V(std::floor(((root[L"r"_k]({v_st, V(2)}) * V(96))).number()))) * v_sz)}))});
            }catch(const std::exception&){
            }
            (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
            (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), (v_nz * V(1.15))}));
            (v_ctx.at(L"fillStyle"_k) = v_pat);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_nz));
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), (root[L"r"_k]({v_st, V(3)}) * v_ch), v_cw, (v_ch * V(0.12))});
            return {};
        })}
    })});
    v_trReg({L"hrBlink"_v, record({
        {L"name"_k, L"まばたき"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.45)},
        {L"ae"_k, L"irisOpen"_v},
        {L"plan"_k, formula([=](Arguments args76) mutable -> V {
            V v_rng = args76[0];
            return record({{L"half"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args77) mutable -> V {
            V v_ctx = args77[0];
            V v_A = args77[1];
            V v_B = args77[2];
            V v_p = args77[3];
            V v_I = args77[4];
            V v_Pm = args77[5];
            V item78 = v_I;
            V v_cw = item78[L"cw"_k];
            V v_ch = item78[L"ch"_k];
            V v_src = (V(v_p < V(0.5)) ? v_A : v_B);
            V v_c = (V(v_p < V(0.5)) ? v_E[L"inCubic"_k]({(v_p / V(0.5))}) : (V(1) - v_E[L"outCubic"_k]({((v_p - V(0.5)) / V(0.5))})));
            v_ctx.invoke(L"drawImage"_k, {v_src, V(0), V(0)});
            if(V(v_c <= V(0))){
                return V{};
            }
            V v_h = (((v_ch / V(2)) * v_c) * V(1.02));
            V v_bow = ((v_ch * V(0.18)) * (V(1) - (v_c * V(0.6))));
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {V(0), V(0)});
            v_ctx.invoke(L"lineTo"_k, {v_cw, V(0)});
            v_ctx.invoke(L"lineTo"_k, {v_cw, (v_h - v_bow)});
            v_ctx.invoke(L"quadraticCurveTo"_k, {(v_cw / V(2)), (v_h + v_bow), V(0), (v_h - v_bow)});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {V(0), v_ch});
            v_ctx.invoke(L"lineTo"_k, {v_cw, v_ch});
            v_ctx.invoke(L"lineTo"_k, {v_cw, ((v_ch - v_h) + v_bow)});
            v_ctx.invoke(L"quadraticCurveTo"_k, {(v_cw / V(2)), ((v_ch - v_h) - v_bow), V(0), ((v_ch - v_h) + v_bow)});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), V(0), V(0), v_ch});
            v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0.6)"_v});
            v_g.invoke(L"addColorStop"_k, {V(0.5), L"rgba(0,0,0,0)"_v});
            v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(0,0,0,0.6)"_v});
            (v_ctx.at(L"globalAlpha"_k) = v_c);
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    V v_LAY = record({{L"hrFlashlight"_k, V(1.6)}, {L"hrDoorGap"_k, V(1.3)}, {L"hrWallScrawl"_k, V(1.2)}, {L"hrCctv"_k, V(1.2)}, {L"hrOuija"_k, V(0.9)}, {L"hrMissing"_k, V(1)}, {L"hrWrongOne"_k, V(1.5)}, {L"hrRisingDark"_k, V(1.3)}, {L"hrRedacted"_k, V(1)}, {L"hrStaticTv"_k, V(1)}, {L"hrSpiritPhoto"_k, V(1)}, {L"hrWrongShadow"_k, V(1.3)}, {L"center"_k, V(1.1)}, {L"vcols"_k, V(1.2)}, {L"pop"_k, V(0.3)}});
    V v_ENT = record({{L"hrBlinkCreep"_k, V(1.3)}, {L"hrJumpScare"_k, V(0.9)}, {L"hrUneasy"_k, V(1.6)}, {L"hrVhold"_k, V(1.1)}, {L"hrMirrorSnap"_k, V(1)}, {L"hrManifest"_k, V(1.6)}, {L"hrClawReveal"_k, V(1)}, {L"blur"_k, V(1.2)}, {L"flicker"_k, V(1.2)}, {L"pop"_k, V(0.2)}, {L"bounceBig"_k, V(0.1)}, {L"bubbles"_k, V(0.1)}});
    V v_EXI = record({{L"hrPulledDown"_k, V(1.4)}, {L"hrLookBack"_k, V(1.3)}, {L"hrTurnAway"_k, V(1.2)}, {L"hrShiver"_k, V(1.2)}, {L"hrSwallow"_k, V(1.3)}, {L"hrFlickerDie"_k, V(1.3)}, {L"hrDrain"_k, V(1.2)}, {L"blur"_k, V(1.1)}, {L"popOut"_k, V(0.1)}, {L"balloonOff"_k, V(0.1)}});
    V v_S = record({
        {L"hrRuin"_k, record({
            {L"name"_k, L"廃墟"_v},
            {L"desc"_k, L"褪せた緑灰色・錆の赤・明朝の残響"_v},
            {L"moods"_k, list({L"horror"_v})},
            {L"set"_k, L"horror"_v},
            {L"schemes"_k, list({record({{L"bg"_k, L"#161B18"_v}, {L"fg"_k, L"#D3DACF"_v}, {L"sub"_k, L"#7D887E"_v}, {L"accent"_k, L"#B0473A"_v}, {L"accent2"_k, L"#6E8B6B"_v}, {L"ink"_k, L"#D3DACF"_v}, {L"dim"_k, L"#1F2621"_v}, {L"ghostA"_k, L"#5E7A62"_v}, {L"ghostB"_k, L"#8A3A30"_v}}), record({{L"bg"_k, L"#8C958A"_v}, {L"fg"_k, L"#141814"_v}, {L"sub"_k, L"#2E362F"_v}, {L"accent"_k, L"#6A1A14"_v}, {L"accent2"_k, L"#E4E8DF"_v}, {L"ink"_k, L"#141814"_v}, {L"dim"_k, L"#848D82"_v}, {L"ghostA"_k, L"#3F4D41"_v}, {L"ghostB"_k, L"#6A1A14"_v}}), record({{L"bg"_k, L"#0C0F0D"_v}, {L"fg"_k, L"#A9B8A6"_v}, {L"sub"_k, L"#5D6B5E"_v}, {L"accent"_k, L"#C24A3A"_v}, {L"accent2"_k, L"#A9B8A6"_v}, {L"ink"_k, L"#A9B8A6"_v}, {L"dim"_k, L"#161B17"_v}, {L"ghostA"_k, L"#2F4A36"_v}, {L"ghostB"_k, L"#5E1E18"_v}})})},
            {L"fonts"_k, record({{L"display"_k, list({L"mincho_black"_v, L"shippori"_v})}, {L"serif"_k, list({L"mincho"_v, L"mincho_light"_v})}, {L"body"_k, list({L"mincho_light"_v})}, {L"mono"_k, list({L"mono"_v})}})},
            {L"texture"_k, record({{L"grain"_k, V(1)}, {L"paper"_k, V(0.15)}, {L"scan"_k, V(0.1)}})},
            {L"ghost"_k, V(0.55)},
            {L"bias"_k, record({{L"layout"_k, v_LAY}, {L"enter"_k, v_ENT}, {L"exit"_k, v_EXI}, {L"treat"_k, record({{L"hrEroded"_k, V(1.6)}, {L"hrInkBleed"_k, V(1.2)}, {L"hrDoubleExp"_k, V(1.2)}, {L"hrRedact"_k, V(0.6)}, {L"rainbow"_k, V(0.1)}, {L"sticker"_k, V(0.1)}})}, {L"bg"_k, record({{L"hrFailingLamp"_k, V(1.6)}, {L"hrCorridor"_k, V(1.4)}, {L"hrMold"_k, V(1.4)}, {L"hrDeadTrees"_k, V(1.2)}, {L"polka"_k, V(0.1)}, {L"candy"_k, V(0.1)}})}, {L"cam"_k, record({{L"hrNervous"_k, V(1.4)}, {L"hrDutchSnap"_k, V(1.1)}, {L"handheld"_k, V(1.2)}, {L"bounce"_k, V(0.1)}, {L"jelly"_k, V(0.1)}})}, {L"fx"_k, record({{L"hrPassingShadow"_k, V(1.2)}, {L"hrSubliminal"_k, V(1)}, {L"hrSignalLoss"_k, V(0.8)}, {L"dustScratches"_k, V(1.2)}, {L"starGlint"_k, V(0.1)}})}})},
            {L"decor"_k, record({{L"hrDustBeam"_k, V(1.6)}, {L"hrCracks"_k, V(1.2)}, {L"hrSigil"_k, V(0.8)}, {L"hrScratches"_k, V(1)}, {L"hrWatchEye"_k, V(0.6)}, {L"hrDrips"_k, V(0.8)}, {L"confetti"_k, V(0.05)}, {L"heartsStars"_k, V(0.05)}})},
            {L"hud"_k, V(false)},
            {L"glow"_k, V(0.4)}
        })},
        {L"hrNightRec"_k, record({
            {L"name"_k, L"深夜の録画"_v},
            {L"desc"_k, L"真っ黒な画面・監視映像の白と赤・砂嵐"_v},
            {L"moods"_k, list({L"horror"_v})},
            {L"set"_k, L"horror"_v},
            {L"schemes"_k, list({record({{L"bg"_k, L"#050505"_v}, {L"fg"_k, L"#EDEDED"_v}, {L"sub"_k, L"#8A8A8A"_v}, {L"accent"_k, L"#E3261E"_v}, {L"accent2"_k, L"#FFFFFF"_v}, {L"ink"_k, L"#EDEDED"_v}, {L"dim"_k, L"#121212"_v}, {L"ghostA"_k, L"#6E6E6E"_v}, {L"ghostB"_k, L"#E3261E"_v}}), record({{L"bg"_k, L"#0B0E0B"_v}, {L"fg"_k, L"#D8F0D8"_v}, {L"sub"_k, L"#6F866F"_v}, {L"accent"_k, L"#FF3A2A"_v}, {L"accent2"_k, L"#D8F0D8"_v}, {L"ink"_k, L"#D8F0D8"_v}, {L"dim"_k, L"#141A14"_v}, {L"ghostA"_k, L"#3E6B3E"_v}, {L"ghostB"_k, L"#FF3A2A"_v}}), record({{L"bg"_k, L"#DADADA"_v}, {L"fg"_k, L"#0A0A0A"_v}, {L"sub"_k, L"#4A4A4A"_v}, {L"accent"_k, L"#C8140E"_v}, {L"accent2"_k, L"#0A0A0A"_v}, {L"ink"_k, L"#0A0A0A"_v}, {L"dim"_k, L"#CCCCCC"_v}, {L"ghostA"_k, L"#8A8A8A"_v}, {L"ghostB"_k, L"#C8140E"_v}})})},
            {L"fonts"_k, record({{L"display"_k, list({L"gothic_bold"_v, L"gothic_black"_v})}, {L"serif"_k, list({L"mincho"_v})}, {L"body"_k, list({L"gothic_med"_v})}, {L"mono"_k, list({L"mono"_v, L"dot"_v})}})},
            {L"texture"_k, record({{L"grain"_k, V(1.2)}, {L"paper"_k, V(0)}, {L"scan"_k, V(0.7)}})},
            {L"ghost"_k, V(0.8)},
            {L"bias"_k, record({
                {L"layout"_k, assign({record(), v_LAY, record({{L"hrCctv"_k, V(2.2)}, {L"hrStaticTv"_k, V(1.6)}, {L"hrRedacted"_k, V(1.3)}, {L"type"_k, V(1.2)}})})},
                {L"enter"_k, assign({record(), v_ENT, record({{L"hrVhold"_k, V(1.8)}, {L"glitchIn"_k, V(1)}})})},
                {L"exit"_k, assign({record(), v_EXI, record({{L"hrFlickerDie"_k, V(1.8)}, {L"glitch"_k, V(1)}})})},
                {L"treat"_k, record({{L"hrDoubleExp"_k, V(1.4)}, {L"hrRedact"_k, V(1.2)}, {L"glitchSplit"_k, V(1)}, {L"rainbow"_k, V(0.1)}})},
                {L"bg"_k, record({{L"hrFailingLamp"_k, V(1.4)}, {L"hrCorridor"_k, V(1.6)}, {L"vhsBand"_k, V(1.4)}, {L"noiseField"_k, V(1)}, {L"polka"_k, V(0.1)}})},
                {L"cam"_k, record({{L"hrNervous"_k, V(1.8)}, {L"hrDutchSnap"_k, V(1)}, {L"handheld"_k, V(1.2)}, {L"jelly"_k, V(0.1)}})},
                {L"fx"_k, record({{L"hrSignalLoss"_k, V(1.6)}, {L"hrSubliminal"_k, V(1.3)}, {L"hrPassingShadow"_k, V(1)}, {L"tvStatic"_k, V(1.4)}, {L"trackingNoise"_k, V(1.2)}, {L"vhsRoll"_k, V(1.2)}, {L"starGlint"_k, V(0.1)}})}
            })},
            {L"decor"_k, record({{L"hrStaticPatch"_k, V(1.6)}, {L"hrWatchEye"_k, V(1)}, {L"hrCracks"_k, V(0.8)}, {L"hrScratches"_k, V(0.8)}, {L"timecodeBar"_k, V(1)}, {L"hud"_k, V(1)}, {L"confetti"_k, V(0.05)}})},
            {L"hud"_k, V(true)},
            {L"glow"_k, V(0.5)},
            {L"glitchBoost"_k, V(1.2)}
        })},
        {L"hrCurse"_k, record({
            {L"name"_k, L"呪いの手紙"_v},
            {L"desc"_k, L"黄ばんだ便箋・褪せた墨・暗い赤の書き込み"_v},
            {L"moods"_k, list({L"horror"_v})},
            {L"set"_k, L"horror"_v},
            {L"schemes"_k, list({record({{L"bg"_k, L"#D8CBA4"_v}, {L"fg"_k, L"#2A2017"_v}, {L"sub"_k, L"#6B5B45"_v}, {L"accent"_k, L"#7E1410"_v}, {L"accent2"_k, L"#3F3326"_v}, {L"ink"_k, L"#2A2017"_v}, {L"dim"_k, L"#CDBF97"_v}, {L"ghostA"_k, L"#9A2A20"_v}, {L"ghostB"_k, L"#8A7A5E"_v}, {L"paper"_k, V(true)}}), record({{L"bg"_k, L"#1C140E"_v}, {L"fg"_k, L"#E3D5B0"_v}, {L"sub"_k, L"#9A8866"_v}, {L"accent"_k, L"#B8261C"_v}, {L"accent2"_k, L"#E3D5B0"_v}, {L"ink"_k, L"#E3D5B0"_v}, {L"dim"_k, L"#271D15"_v}, {L"ghostA"_k, L"#6E1510"_v}, {L"ghostB"_k, L"#5A4A34"_v}, {L"paper"_k, V(true)}}), record({{L"bg"_k, L"#C4B28A"_v}, {L"fg"_k, L"#3A0D0A"_v}, {L"sub"_k, L"#6E4A3A"_v}, {L"accent"_k, L"#1E1812"_v}, {L"accent2"_k, L"#7E1410"_v}, {L"ink"_k, L"#3A0D0A"_v}, {L"dim"_k, L"#B9A67D"_v}, {L"ghostA"_k, L"#7E1410"_v}, {L"ghostB"_k, L"#6E5E44"_v}, {L"paper"_k, V(true)}})})},
            {L"fonts"_k, record({{L"display"_k, list({L"klee"_v, L"brush"_v, L"mincho_black"_v})}, {L"serif"_k, list({L"klee"_v, L"mincho"_v})}, {L"body"_k, list({L"klee"_v, L"mincho"_v})}, {L"mono"_k, list({L"mono"_v})}})},
            {L"texture"_k, record({{L"grain"_k, V(0.7)}, {L"paper"_k, V(1)}, {L"scan"_k, V(0)}})},
            {L"ghost"_k, V(0.4)},
            {L"bias"_k, record({{L"layout"_k, assign({record(), v_LAY, record({{L"hrWallScrawl"_k, V(2)}, {L"hrMissing"_k, V(1.6)}, {L"hrSpiritPhoto"_k, V(1.5)}, {L"hrOuija"_k, V(1.3)}, {L"hrCctv"_k, V(0.5)}, {L"letterPaper"_k, V(1.2)}})})}, {L"enter"_k, assign({record(), v_ENT, record({{L"hrClawReveal"_k, V(1.4)}, {L"inkBleed"_k, V(1.4)}})})}, {L"exit"_k, assign({record(), v_EXI, record({{L"hrDrain"_k, V(1.8)}, {L"burn"_k, V(1)}})})}, {L"treat"_k, record({{L"hrInkBleed"_k, V(1.8)}, {L"hrEroded"_k, V(1.3)}, {L"hrRedact"_k, V(0.8)}, {L"sticker"_k, V(0.1)}, {L"chrome"_k, V(0.1)}})}, {L"bg"_k, record({{L"hrMold"_k, V(1.8)}, {L"hrFailingLamp"_k, V(1)}, {L"tornPaper"_k, V(1)}, {L"polka"_k, V(0.1)}})}, {L"cam"_k, record({{L"hrNervous"_k, V(1)}, {L"hrDutchSnap"_k, V(1.2)}, {L"driftDiag"_k, V(1)}})}, {L"fx"_k, record({{L"hrSubliminal"_k, V(1.2)}, {L"hrPassingShadow"_k, V(1)}, {L"filmBurn"_k, V(1)}, {L"dustScratches"_k, V(1.4)}, {L"starGlint"_k, V(0.1)}})}})},
            {L"decor"_k, record({{L"hrDrips"_k, V(1.6)}, {L"hrScratches"_k, V(1.2)}, {L"hrSigil"_k, V(1.2)}, {L"hrCracks"_k, V(0.8)}, {L"crossOut"_k, V(1)}, {L"scribbleCircle"_k, V(0.8)}, {L"confetti"_k, V(0.05)}})},
            {L"hud"_k, V(false)},
            {L"glow"_k, V(0.3)}
        })}
    });
    V sourceentry79 = entries(v_S);
    for(V entry79 : sourceentry79.each()){
        verifyBudget();
        V item80 = entry79;
        V v_k = item80[0u];
        V v_v = item80[1u];
        if(root[L"STYLES"_k][v_k]){
            continue;
        }
        (root[L"STYLES"_k].at(v_k) = v_v);
        if(V(!root[L"STYLE_ORDER"_k].invoke(L"includes"_k, {v_k}))){
            root[L"STYLE_ORDER"_k].invoke(L"push"_k, {v_k});
        }
    }
}
}
