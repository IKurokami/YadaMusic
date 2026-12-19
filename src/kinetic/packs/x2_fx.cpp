// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_fx
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_fx(V root){
    V v_E = root[L"E"_k];
    V v_P = L"x2fx"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_isDark = formula([=](Arguments args1) mutable -> V {
        V v_c = args1[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_bell = formula([=](Arguments args2) mutable -> V {
        V v_k = args2[0];
        return V(std::sin(((V(3.141592653589793) * v_clamp({v_k}))).number()));
    });
    V v_evS = formula([=](Arguments args3) mutable -> V {
        V v_ev = args3[0];
        return root[L"h"_k]({round((v_ev[L"t"_k] * V(1000))), V(5519)});
    });
    V v_ampOf = formula([=](Arguments args4) mutable -> V {
        V v_ev = args4[0];
        return v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_ev[L"amp"_k]), V(0.3), V(1.6)});
    });
    V v_amp1 = formula([=](Arguments args5) mutable -> V {
        V v_ev = args5[0];
        return v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_ev[L"amp"_k]), V(0.5), V(1.3)});
    });
    V v_ahr = formula([=](Arguments args6) mutable -> V {
        V v_k = args6[0];
        V v_a = args6[1];
        V v_b = args6[2];
        V v_inE = fallback(args6[3], v_E[L"outCubic"_k]);
        V v_outE = fallback(args6[4], v_E[L"inCubic"_k]);
        return (V(v_k < v_a) ? v_inE({(v_k / v_a)}) : (V(v_k > v_b) ? (V(1) - v_outE({((v_k - v_b) / maximum({V(0.001), (V(1) - v_b)}))})) : V(1)));
    });
    V v_punch = formula([=](Arguments args7) mutable -> V {
        V v_k = args7[0];
        V v_a = fallback(args7[1], V(0.25));
        return (V(v_k < v_a) ? v_E[L"outExpo"_k]({(v_k / v_a)}) : (V(1) - v_E[L"inOutCubic"_k]({((v_k - v_a) / (V(1) - v_a))})));
    });
    V v_spring = formula([=](Arguments args8) mutable -> V {
        V v_k = args8[0];
        V v_a = fallback(args8[1], V(0.2));
        if(V(v_k < v_a)){
            return v_E[L"outCubic"_k]({(v_k / v_a)});
        }
        V v_q = ((v_k - v_a) / (V(1) - v_a));
        return ((V(std::exp((((-V(2.2)) * v_q)).number())) * V(std::cos((((v_q * v_TAU) * V(1.25))).number()))) * (V(1) - v_q));
    });
    V v_bounceOut = formula([=](Arguments args9) mutable -> V {
        V v_x = args9[0];
        V v_n = V(7.5625);
        V v_d = V(2.75);
        if(V(v_x < (V(1) / v_d))){
            return ((v_n * v_x) * v_x);
        }
        if(V(v_x < (V(2) / v_d))){
            return ([&]()->V{V before1227=([&]()->V{V before1227=(v_n * (v_x -= (V(1.5) / v_d)));return before1227 * v_x;}());return before1227 + V(0.75);}());
        }
        if(V(v_x < (V(2.5) / v_d))){
            return ([&]()->V{V before1282=([&]()->V{V before1282=(v_n * (v_x -= (V(2.25) / v_d)));return before1282 * v_x;}());return before1282 + V(0.9375);}());
        }
        return ([&]()->V{V before1323=([&]()->V{V before1323=(v_n * (v_x -= (V(2.625) / v_d)));return before1323 * v_x;}());return before1323 + V(0.984375);}());
    });
    V v_pop = formula([=](Arguments args10) mutable -> V {
        V v_sc = args10[0];
        return ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}).invoke(L"find"_k, {formula([&](Arguments args11) mutable -> V {
            V v_c = args11[0];
            return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) > V(1.6)) : t;})(v_c);
        })}));
    });
    V v_tints = formula([=](Arguments args12) mutable -> V {
        V v_sc = args12[0];
        V v_l = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k]}).invoke(L"filter"_k, {formula([&](Arguments args13) mutable -> V {
            V v_c = args13[0];
            return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) > V(1.3)) : t;})(v_c);
        })});
        return (v_l[L"length"_k] ? v_l : list({v_sc[L"fg"_k]}));
    });
    V v_shade = formula([=](Arguments args14) mutable -> V {
        V v_sc = args14[0];
        return (v_isDark({v_sc[L"bg"_k]}) ? L"#000000"_v : (v_isDark({v_sc[L"ink"_k]}) ? v_sc[L"ink"_k] : (v_isDark({v_sc[L"fg"_k]}) ? v_sc[L"fg"_k] : L"#111111"_v)));
    });
    V v_bgFill = formula([=](Arguments args15) mutable -> V {
        V v_ctx = args15[0];
        V v_I = args15[1];
        (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
        v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_I[L"cw"_k], v_I[L"ch"_k]});
        return {};
    });
    V v_cx2 = formula([=](Arguments args16) mutable -> V {
        V v_c = args16[0];
        V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
        v_x.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
        (v_x.at(L"globalAlpha"_k) = V(1));
        (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
        (v_x.at(L"filter"_k) = L"none"_v);
        (v_x.at(L"imageSmoothingEnabled"_k) = V(true));
        return v_x;
    });
    V v_inkMask = formula([=](Arguments args17) mutable -> V {
        V v_T = args17[0];
        V v_S = args17[1];
        V v_sc = args17[2];
        V v_col = args17[3];
        V v_dk = args17[4];
        V v_w = v_T[L"width"_k];
        V v_h = v_T[L"height"_k];
        V v_x = v_cx2({v_T});
        (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
        v_x.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_w, v_h});
        (v_x.at(L"globalCompositeOperation"_k) = L"difference"_v);
        (v_x.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
        v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
        (v_x.at(L"globalCompositeOperation"_k) = L"saturation"_v);
        (v_x.at(L"fillStyle"_k) = L"#808080"_v);
        v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
        (v_x.at(L"globalCompositeOperation"_k) = L"multiply"_v);
        v_x.invoke(L"drawImage"_k, {v_T, V(0), V(0)});
        (v_x.at(L"globalCompositeOperation"_k) = L"color-dodge"_v);
        (v_x.at(L"fillStyle"_k) = L"#a8a8a8"_v);
        v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
        if(v_dk){
            (v_x.at(L"globalCompositeOperation"_k) = L"multiply"_v);
            (v_x.at(L"fillStyle"_k) = v_col);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
        }else{
            (v_x.at(L"globalCompositeOperation"_k) = L"difference"_v);
            (v_x.at(L"fillStyle"_k) = L"#ffffff"_v);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            (v_x.at(L"globalCompositeOperation"_k) = L"screen"_v);
            (v_x.at(L"fillStyle"_k) = v_col);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
        }
        (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
        return v_T;
    });
    V v_half = formula([=](Arguments args18) mutable -> V {
        V v_n = args18[0];
        return maximum({V(2), round((v_n / V(2)))});
    });
    V v_drawScaled = formula([=](Arguments args19) mutable -> V {
        V v_ctx = args19[0];
        V v_img = args19[1];
        V v_s = args19[2];
        V v_cx = args19[3];
        V v_cy = args19[4];
        V v_cw = args19[5];
        V v_ch = args19[6];
        return v_ctx.invoke(L"drawImage"_k, {v_img, V(0), V(0), v_img[L"width"_k], v_img[L"height"_k], (v_cx - (v_cx * v_s)), (v_cy - (v_cy * v_s)), (v_cw * v_s), (v_ch * v_s)});
    });
    V v_fx = formula([=](Arguments args20) mutable -> V {
        V v_k = args20[0];
        V v_d = args20[1];
        return root[L"register"_k]({L"fx"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args21) mutable -> V {
                V v_ctx = args21[0];
                V v_ev = args21[1];
                V v_k2 = args21[2];
                V v_I = args21[3];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup22{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_ctx, v_ev, v_clamp({(V(std::isfinite((v_k2).number())) ? v_k2 : V(1))}), v_I});
                }}
                return {};
            })}
        })}), v_P});
    });
    v_fx({L"xrShearSnap"_v, record({
        {L"name"_k, L"シアー戻し"_v},
        {L"en"_k, L"Shear Snap"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1.1)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"shake"_v},
        {L"draw"_k, formula([=](Arguments args23) mutable -> V {
            V v_ctx = args23[0];
            V v_ev = args23[1];
            V v_k = args23[2];
            V v_I = args23[3];
            V item24 = v_I;
            V v_cw = item24[L"cw"_k];
            V v_ch = item24[L"ch"_k];
            V v_S = item24[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_sk = ((((V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1))) * V(0.24)) * v_amp1({v_ev})) * v_spring({v_k, V(0.2)}));
            if(V(V(std::abs((v_sk).number())) < V(0.0015))){
                return V{};
            }
            v_bgFill({v_ctx, v_I});
            if(V(root[L"r"_k]({v_s, V(2)}) < V(0.75))){
                v_ctx.invoke(L"setTransform"_k, {V(1), V(0), v_sk, V(1), (((-v_sk) * v_ch) / V(2)), V(0)});
            }else{
                v_ctx.invoke(L"setTransform"_k, {V(1), (v_sk * V(0.55)), V(0), V(1), V(0), ((((-v_sk) * V(0.55)) * v_cw) / V(2))});
            }
            v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0)});
            return {};
        })}
    })});
    v_fx({L"xrColumnDrop"_v, record({
        {L"name"_k, L"列落ち"_v},
        {L"en"_k, L"Column Drop"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args25) mutable -> V {
            V v_ctx = args25[0];
            V v_ev = args25[1];
            V v_k = args25[2];
            V v_I = args25[3];
            V item26 = v_I;
            V v_cw = item26[L"cw"_k];
            V v_ch = item26[L"ch"_k];
            V v_S = item26[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_n = (V(10) + (root[L"h"_k]({v_s, V(1)}) % V(8)));
            V v_rev = V(root[L"r"_k]({v_s, V(2)}) < V(0.5));
            V v_a = v_amp1({v_ev});
            V v_up = (V(root[L"r"_k]({v_s, V(4)}) < V(0.3)) ? (-V(1)) : V(1));
            v_bgFill({v_ctx, v_I});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_x0 = round(((v_i * v_cw) / v_n));
                V v_x1 = round((((v_i + V(1)) * v_cw) / v_n));
                V v_u = v_clamp({((v_k - (((v_rev ? ((v_n - V(1)) - v_i) : v_i) / (v_n - V(1))) * V(0.42))) / V(0.58))});
                V v_e = (V(v_u < V(0.38)) ? v_E[L"inQuad"_k]({(v_u / V(0.38))}) : (V(1) - v_E[L"inOutCubic"_k]({((v_u - V(0.38)) / V(0.62))})));
                V v_dy = round(((((v_up * v_ch) * (V(0.09) + (V(0.15) * root[L"r"_k]({v_s, v_i, V(3)})))) * v_a) * v_e));
                v_ctx.invoke(L"drawImage"_k, {v_S, v_x0, V(0), (v_x1 - v_x0), v_ch, v_x0, v_dy, (v_x1 - v_x0), v_ch});
            }
            return {};
        })}
    })});
    v_fx({L"xrQuadCycle"_v, record({
        {L"name"_k, L"四分割めぐり"_v},
        {L"en"_k, L"Quadrant Lap"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"block"_v},
        {L"draw"_k, formula([=](Arguments args27) mutable -> V {
            V v_ctx = args27[0];
            V v_ev = args27[1];
            V v_k = args27[2];
            V v_I = args27[3];
            V item28 = v_I;
            V v_cw = item28[L"cw"_k];
            V v_ch = item28[L"ch"_k];
            V v_S = item28[L"S"_k];
            if(([&](V t)->V{return bool(t) ? t : V(v_k >= V(1));})(V(!v_S))){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_cwD = (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : V(3));
            V v_f = (v_k * V(4));
            V v_j = minimum({V(3), V(std::floor((v_f).number()))});
            V v_fr = v_E[L"inOutCubic"_k]({v_clamp({(v_f - v_j)})});
            V v_SL = list({list({V(0), V(0)}), list({V(1), V(0)}), list({V(1), V(1)}), list({V(0), V(1)})});
            V v_hw = (v_cw / V(2));
            V v_hh = (v_ch / V(2));
            V v_sh = (V(1) - ((V(0.08) * v_amp1({v_ev})) * v_bell({v_k})));
            v_bgFill({v_ctx, v_I});
            for(V v_q = V(0); V(v_q < V(4)); (v_q++)){
                verifyBudget();
                V v_A = v_SL[((v_q + (v_j * v_cwD)) % V(4))];
                V v_B = v_SL[((v_q + ((v_j + V(1)) * v_cwD)) % V(4))];
                V v_px = (v_lerp({v_A[V(0)], v_B[V(0)], v_fr}) * v_hw);
                V v_py = (v_lerp({v_A[V(1)], v_B[V(1)], v_fr}) * v_hh);
                v_ctx.invoke(L"drawImage"_k, {v_S, (v_SL[v_q][V(0)] * v_hw), (v_SL[v_q][V(1)] * v_hh), v_hw, v_hh, (v_px + ((v_hw * (V(1) - v_sh)) / V(2))), (v_py + ((v_hh * (V(1) - v_sh)) / V(2))), (v_hw * v_sh), (v_hh * v_sh)});
            }
            return {};
        })}
    })});
    v_fx({L"xrFlipTiles"_v, record({
        {L"name"_k, L"パネル返し"_v},
        {L"en"_k, L"Flip Tiles"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(9)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"block"_v},
        {L"draw"_k, formula([=](Arguments args29) mutable -> V {
            V v_ctx = args29[0];
            V v_ev = args29[1];
            V v_k = args29[2];
            V v_I = args29[3];
            V item30 = v_I;
            V v_cw = item30[L"cw"_k];
            V v_ch = item30[L"ch"_k];
            V v_S = item30[L"S"_k];
            V v_sc = item30[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_m = minimum({v_cw, v_ch});
            V v_gx = maximum({V(3), round((v_cw / (v_m / V(3.2))))});
            V v_gy = maximum({V(3), round((v_ch / (v_m / V(3.2))))});
            V v_rev = V(root[L"r"_k]({v_s, V(1)}) < V(0.5));
            V v_back = v_pop({v_sc});
            V v_back2 = root[L"mix"_k]({v_back, v_sc[L"bg"_k], V(0.35)});
            V v_part = (V(0.55) + (V(0.35) * v_clamp({(v_ampOf({v_ev}) - V(0.3))})));
            for(V v_j = V(0); V(v_j < v_gy); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_gx); (v_i++)){
                    verifyBudget();
                    if(V(root[L"r"_k]({v_s, v_i, v_j, V(2)}) > v_part)){
                        continue;
                    }
                    V v_x0 = round(((v_i * v_cw) / v_gx));
                    V v_x1 = round((((v_i + V(1)) * v_cw) / v_gx));
                    V v_y0 = round(((v_j * v_ch) / v_gy));
                    V v_y1 = round((((v_j + V(1)) * v_ch) / v_gy));
                    V v_tw = (v_x1 - v_x0);
                    V v_th = (v_y1 - v_y0);
                    V v_u = v_clamp({((v_k - ((((v_rev ? ((v_gx - V(1)) - v_i) : v_i) + v_j) / ((v_gx + v_gy) - V(2))) * V(0.45))) / V(0.55))});
                    if(([&](V t)->V{return bool(t) ? t : V(v_u >= V(1));})(V(v_u <= V(0)))){
                        continue;
                    }
                    V v_c = V(std::cos(((v_TAU * v_E[L"inOutCubic"_k]({v_u}))).number()));
                    V v_w = (v_tw * V(std::abs((v_c).number())));
                    V v_xx = (v_x0 + ((v_tw - v_w) / V(2)));
                    (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                    v_ctx.invoke(L"fillRect"_k, {v_x0, v_y0, v_tw, v_th});
                    if(V(v_w < V(0.5))){
                        continue;
                    }
                    if(V(v_c >= V(0))){
                        v_ctx.invoke(L"drawImage"_k, {v_S, v_x0, v_y0, v_tw, v_th, v_xx, v_y0, v_w, v_th});
                    }else{
                        (v_ctx.at(L"fillStyle"_k) = (((v_i + v_j) % V(2)) ? v_back : v_back2));
                        v_ctx.invoke(L"fillRect"_k, {v_xx, v_y0, v_w, v_th});
                    }
                }
            }
            return {};
        })}
    })});
    v_fx({L"xrWaist"_v, record({
        {L"name"_k, L"くびれ"_v},
        {L"en"_k, L"Waist Pinch"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args31) mutable -> V {
            V v_ctx = args31[0];
            V v_ev = args31[1];
            V v_k = args31[2];
            V v_I = args31[3];
            V item32 = v_I;
            V v_cw = item32[L"cw"_k];
            V v_ch = item32[L"ch"_k];
            V v_S = item32[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_A = (((V(root[L"r"_k]({v_s, V(1)}) < V(0.35)) ? (-V(0.2)) : V(0.3)) * v_amp1({v_ev})) * v_punch({v_k, V(0.28)}));
            V v_N = V(54);
            V v_yc = (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.06)));
            if(V(V(std::abs((v_A).number())) < V(0.003))){
                return V{};
            }
            v_bgFill({v_ctx, v_I});
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_y0 = V(std::floor((((v_i * v_ch) / v_N)).number()));
                V v_y1 = V(std::floor(((((v_i + V(1)) * v_ch) / v_N)).number()));
                V v_v = (((((v_y0 + v_y1) / V(2)) / v_ch) - v_yc) * V(2));
                V v_w = (v_cw * (V(1) - (v_A * V(std::exp((((-(v_v * v_v)) / V(0.16))).number())))));
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_y0, v_cw, (v_y1 - v_y0), ((v_cw - v_w) / V(2)), v_y0, v_w, (v_y1 - v_y0)});
            }
            return {};
        })}
    })});
    v_fx({L"xrSyncBend"_v, record({
        {L"name"_k, L"同期曲がり"_v},
        {L"en"_k, L"Sync Bend"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(5)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args33) mutable -> V {
            V v_ctx = args33[0];
            V v_ev = args33[1];
            V v_k = args33[2];
            V v_I = args33[3];
            V item34 = v_I;
            V v_cw = item34[L"cw"_k];
            V v_ch = item34[L"ch"_k];
            V v_S = item34[L"S"_k];
            V v_sc = item34[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_st = ((v_I[L"step"_k] * V(7)) + v_s);
            V v_top = V(root[L"r"_k]({v_s, V(1)}) < V(0.7));
            V v_dir = (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_zone = (v_ch * V(0.78));
            V v_N = V(44);
            V v_A = ((((v_dir * v_cw) * V(0.34)) * v_amp1({v_ev})) * v_bell({v_k}));
            if(V(V(std::abs((v_A).number())) < V(1))){
                return V{};
            }
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_a0 = V(std::floor((((v_i * v_zone) / v_N)).number()));
                V v_a1 = V(std::floor(((((v_i + V(1)) * v_zone) / v_N)).number()));
                V v_h = (v_a1 - v_a0);
                V v_y = (v_top ? v_a0 : (v_ch - v_a1));
                V v_v = (V(1) - ((v_i + V(0.5)) / v_N));
                V v_dx = ((v_A * V(std::pow((v_v).number(), (V(1.7)).number()))) + ((((root[L"rs"_k]({v_st, v_i, V(3)}) * v_cw) * V(0.006)) * v_v) * v_bell({v_k})));
                (v_dx = (((v_dx % v_cw) + v_cw) % v_cw));
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                v_ctx.invoke(L"fillRect"_k, {V(0), v_y, v_cw, v_h});
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_y, v_cw, v_h, v_dx, v_y, v_cw, v_h});
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_y, v_cw, v_h, (v_dx - v_cw), v_y, v_cw, v_h});
            }
            return {};
        })}
    })});
    v_fx({L"xrAccordion"_v, record({
        {L"name"_k, L"蛇腹"_v},
        {L"en"_k, L"Bellows"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args35) mutable -> V {
            V v_ctx = args35[0];
            V v_ev = args35[1];
            V v_k = args35[2];
            V v_I = args35[3];
            V item36 = v_I;
            V v_cw = item36[L"cw"_k];
            V v_ch = item36[L"ch"_k];
            V v_S = item36[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_n = (V(2) * (V(4) + (root[L"h"_k]({v_s, V(1)}) % V(3))));
            V v_w0 = (v_cw / v_n);
            V v_q = ((((V(0.62) * v_amp1({v_ev})) * V(std::sin(((v_k * v_TAU)).number()))) * (V(1) - (V(0.35) * v_k))) * (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(1) : (-V(1))));
            if(V(V(std::abs((v_q).number())) < V(0.004))){
                return V{};
            }
            V v_x = V(0);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_wd = (v_w0 * (V(1) + ((v_i % V(2)) ? (-v_q) : v_q)));
                v_ctx.invoke(L"drawImage"_k, {v_S, (v_i * v_w0), V(0), v_w0, v_ch, v_x, V(0), (v_wd + V(0.6)), v_ch});
                if(V(((v_i % V(2)) ? (-v_q) : v_q) < V(0))){
                    (v_ctx.at(L"fillStyle"_k) = (L"rgba(0,0,0,"_v + string((V(0.42) * V(std::abs((v_q).number()))).invoke(L"toFixed"_k, {V(3)})) + L")"_v));
                    v_ctx.invoke(L"fillRect"_k, {v_x, V(0), (v_wd + V(0.6)), v_ch});
                }
                (v_x += v_wd);
            }
            return {};
        })}
    })});
    v_fx({L"xrDropBounce"_v, record({
        {L"name"_k, L"着地バウンド"_v},
        {L"en"_k, L"Drop Bounce"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(9)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"shake"_v},
        {L"draw"_k, formula([=](Arguments args37) mutable -> V {
            V v_ctx = args37[0];
            V v_ev = args37[1];
            V v_k = args37[2];
            V v_I = args37[3];
            V item38 = v_I;
            V v_cw = item38[L"cw"_k];
            V v_ch = item38[L"ch"_k];
            V v_S = item38[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_lift = (V(v_k < V(0.16)) ? v_E[L"outCubic"_k]({(v_k / V(0.16))}) : (V(1) - v_bounceOut({((v_k - V(0.16)) / V(0.84))})));
            V v_o = (-round((((v_ch * V(0.2)) * v_amp1({v_ev})) * v_lift)));
            if(V(!v_o)){
                return V{};
            }
            v_bgFill({v_ctx, v_I});
            v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_o});
            v_ctx.invoke(L"drawImage"_k, {v_S, V(0), (v_o + v_ch)});
            return {};
        })}
    })});
    v_fx({L"xrDiscTurn"_v, record({
        {L"name"_k, L"円盤まわし"_v},
        {L"en"_k, L"Disc Turn"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"shake"_v},
        {L"draw"_k, formula([=](Arguments args39) mutable -> V {
            V v_ctx = args39[0];
            V v_ev = args39[1];
            V v_k = args39[2];
            V v_I = args39[3];
            V item40 = v_I;
            V v_cw = item40[L"cw"_k];
            V v_ch = item40[L"ch"_k];
            V v_S = item40[L"S"_k];
            V v_sc = item40[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_m = (minimum({v_cw, v_ch}) / V(2));
            V v_cx = (v_cw / V(2));
            V v_cy = (v_ch / V(2));
            V v_e = v_spring({v_k, V(0.22)});
            V v_dir = (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1)));
            if(V(V(std::abs((v_e).number())) < V(0.004))){
                return V{};
            }
            V v_R = list({V(0.97), V(0.66), V(0.36)});
            V v_T = list({V(1), (-V(1.7)), V(2.6)});
            V v_lw = maximum({V(1), (v_m * V(0.006))});
            for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                verifyBudget();
                V v_r = (v_R[v_i] * v_m);
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), v_TAU});
                v_ctx.invoke(L"clip"_k);
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                v_ctx.invoke(L"fillRect"_k, {(v_cx - v_r), (v_cy - v_r), (v_r * V(2)), (v_r * V(2))});
                v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
                v_ctx.invoke(L"rotate"_k, {(((((v_T[v_i] * v_dir) * V(15)) * v_DEG) * v_amp1({v_ev})) * v_e)});
                v_ctx.invoke(L"drawImage"_k, {v_S, (-v_cx), (-v_cy)});
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = (v_clamp({(V(std::abs((v_e).number())) * V(1.5))}) * V(0.7)));
                (v_ctx.at(L"strokeStyle"_k) = v_pop({v_sc}));
                (v_ctx.at(L"lineWidth"_k) = v_lw);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, (v_r - (v_lw / V(2))), V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            return {};
        })}
    })});
    v_fx({L"xrStretchWave"_v, record({
        {L"name"_k, L"伸び波"_v},
        {L"en"_k, L"Stretch Wave"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args41) mutable -> V {
            V v_ctx = args41[0];
            V v_ev = args41[1];
            V v_k = args41[2];
            V v_I = args41[3];
            V item42 = v_I;
            V v_cw = item42[L"cw"_k];
            V v_ch = item42[L"ch"_k];
            V v_S = item42[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_N = V(80);
            V v_dir = V(root[L"r"_k]({v_s, V(1)}) < V(0.5));
            V v_x0 = (v_cw * (v_dir ? v_lerp({(-V(0.3)), V(1.3), v_k}) : v_lerp({V(1.3), (-V(0.3)), v_k})));
            V v_sig = (v_cw * V(0.1));
            V v_a = (V(0.85) * v_amp1({v_ev}));
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_xa = V(std::floor((((v_i * v_cw) / v_N)).number()));
                V v_xb = V(std::floor(((((v_i + V(1)) * v_cw) / v_N)).number()));
                V v_d = ((((v_xa + v_xb) / V(2)) - v_x0) / v_sig);
                V v_sy = (V(1) + (v_a * V(std::exp((((-v_d) * v_d)).number()))));
                if(V(v_sy < V(1.004))){
                    continue;
                }
                v_ctx.invoke(L"drawImage"_k, {v_S, v_xa, V(0), (v_xb - v_xa), v_ch, v_xa, ((v_ch / V(2)) * (V(1) - v_sy)), (v_xb - v_xa), (v_ch * v_sy)});
            }
            return {};
        })}
    })});
    v_fx({L"xrDiagSlice"_v, record({
        {L"name"_k, L"斜め裂き"_v},
        {L"en"_k, L"Diagonal Cut"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args43) mutable -> V {
            V v_ctx = args43[0];
            V v_ev = args43[1];
            V v_k = args43[2];
            V v_I = args43[3];
            V item44 = v_I;
            V v_cw = item44[L"cw"_k];
            V v_ch = item44[L"ch"_k];
            V v_S = item44[L"S"_k];
            V v_sc = item44[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_e = v_punch({v_k, V(0.3)});
            V v_th = (((V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1))) * (V(18) + (V(20) * root[L"r"_k]({v_s, V(2)})))) * v_DEG);
            V v_D = V(std::hypot((v_cw).number(), (v_ch).number()));
            V v_d = (((minimum({v_cw, v_ch}) * V(0.13)) * v_amp1({v_ev})) * v_e);
            V v_cx = (v_cw / V(2));
            V v_cy = (v_ch / V(2));
            if(V(v_d < V(0.5))){
                return V{};
            }
            v_bgFill({v_ctx, v_I});
            for(V v_hf = V(0); V(v_hf < V(2)); (v_hf++)){
                verifyBudget();
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
                v_ctx.invoke(L"rotate"_k, {v_th});
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(-v_D), (v_hf ? V(0) : (-v_D)), (V(2) * v_D), v_D});
                v_ctx.invoke(L"clip"_k);
                v_ctx.invoke(L"translate"_k, {(v_hf ? (-v_d) : v_d), V(0)});
                v_ctx.invoke(L"rotate"_k, {(-v_th)});
                v_ctx.invoke(L"drawImage"_k, {v_S, (-v_cx), (-v_cy)});
                v_ctx.invoke(L"restore"_k);
            }
            V v_lw = maximum({V(1.5), (minimum({v_cw, v_ch}) * V(0.004))});
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {v_th});
            (v_ctx.at(L"globalAlpha"_k) = v_clamp({(v_e * V(1.4))}));
            (v_ctx.at(L"fillStyle"_k) = v_pop({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {(-v_D), ((-v_lw) / V(2)), (V(2) * v_D), v_lw});
            return {};
        })}
    })});
    v_fx({L"xrBandZoom"_v, record({
        {L"name"_k, L"段ズーム"_v},
        {L"en"_k, L"Band Zoom"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args45) mutable -> V {
            V v_ctx = args45[0];
            V v_ev = args45[1];
            V v_k = args45[2];
            V v_I = args45[3];
            V item46 = v_I;
            V v_cw = item46[L"cw"_k];
            V v_ch = item46[L"ch"_k];
            V v_S = item46[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_nb = (V(4) + (root[L"h"_k]({v_s, V(1)}) % V(3)));
            V v_e = (v_punch({v_k, V(0.22)}) * v_amp1({v_ev}));
            if(V(v_e < V(0.004))){
                return V{};
            }
            for(V v_b = V(0); V(v_b < v_nb); (v_b++)){
                verifyBudget();
                V v_y0 = round(((v_b * v_ch) / v_nb));
                V v_y1 = round((((v_b + V(1)) * v_ch) / v_nb));
                V v_z = (V(1) + (v_e * (V(0.03) + (V(0.2) * root[L"r"_k]({v_s, v_b, V(2)})))));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {V(0), v_y0, v_cw, (v_y1 - v_y0)});
                v_ctx.invoke(L"clip"_k);
                v_drawScaled({v_ctx, v_S, v_z, (v_cw * (V(0.5) + (root[L"rs"_k]({v_s, v_b, V(3)}) * V(0.12)))), ((v_y0 + v_y1) / V(2)), v_cw, v_ch});
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    })});
    v_fx({L"xrRibbonTwist"_v, record({
        {L"name"_k, L"ねじれ"_v},
        {L"en"_k, L"Ribbon Twist"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(10)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args47) mutable -> V {
            V v_ctx = args47[0];
            V v_ev = args47[1];
            V v_k = args47[2];
            V v_I = args47[3];
            V item48 = v_I;
            V v_cw = item48[L"cw"_k];
            V v_ch = item48[L"ch"_k];
            V v_S = item48[L"S"_k];
            V v_sc = item48[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_N = V(40);
            V v_down = V(root[L"r"_k]({v_s, V(1)}) < V(0.5));
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_y0 = V(std::floor((((v_i * v_ch) / v_N)).number()));
                V v_h = (V(std::floor(((((v_i + V(1)) * v_ch) / v_N)).number())) - v_y0);
                V v_u = v_clamp({((v_k - (V(0.5) * (v_down ? (v_i / v_N) : (V(1) - (v_i / v_N))))) / V(0.5))});
                if(([&](V t)->V{return bool(t) ? t : V(v_u >= V(1));})(V(v_u <= V(0)))){
                    continue;
                }
                V v_c = V(std::cos(((v_TAU * v_E[L"inOutCubic"_k]({v_u}))).number()));
                V v_w = (v_cw * V(std::abs((v_c).number())));
                V v_x = ((v_cw - v_w) / V(2));
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                v_ctx.invoke(L"fillRect"_k, {V(0), v_y0, v_cw, v_h});
                if(V(v_w < V(1))){
                    continue;
                }
                if(V(v_c < V(0))){
                    v_ctx.invoke(L"setTransform"_k, {(-V(1)), V(0), V(0), V(1), v_cw, V(0)});
                    v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_y0, v_cw, v_h, v_x, v_y0, v_w, v_h});
                    v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
                }else{
                    v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_y0, v_cw, v_h, v_x, v_y0, v_w, v_h});
                }
                (v_ctx.at(L"fillStyle"_k) = (L"rgba(0,0,0,"_v + string(((V(1) - V(std::abs((v_c).number()))) * V(0.22)).invoke(L"toFixed"_k, {V(3)})) + L")"_v));
                v_ctx.invoke(L"fillRect"_k, {v_x, v_y0, v_w, v_h});
            }
            return {};
        })}
    })});
    v_fx({L"xrSlotReel"_v, record({
        {L"name"_k, L"リール回転"_v},
        {L"en"_k, L"Slot Reels"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(10)},
        {L"pre"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args49) mutable -> V {
            V v_ctx = args49[0];
            V v_ev = args49[1];
            V v_k = args49[2];
            V v_I = args49[3];
            V item50 = v_I;
            V v_cw = item50[L"cw"_k];
            V v_ch = item50[L"ch"_k];
            V v_S = item50[L"S"_k];
            V v_sc = item50[L"sc"_k];
            if(([&](V t)->V{return bool(t) ? t : V(v_k >= V(1));})(V(!v_S))){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_n = ((V(v_cw >= v_ch) ? V(3) : V(2)) + (root[L"h"_k]({v_s, V(1)}) % V(2)));
            V v_lag = V(0.14);
            V v_a = v_amp1({v_ev});
            v_bgFill({v_ctx, v_I});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_x0 = round(((v_i * v_cw) / v_n));
                V v_w = (round((((v_i + V(1)) * v_cw) / v_n)) - v_x0);
                V v_u = v_clamp({((v_k - (v_i * v_lag)) / (V(1) - ((v_n - V(1)) * v_lag)))});
                V v_dir = (((v_i + (root[L"h"_k]({v_s, V(2)}) % V(2))) % V(2)) ? (-V(1)) : V(1));
                V v_sp = (((v_bell({v_u}) * v_ch) * V(0.035)) * v_a);
                for(V v_c = V(2); V(v_c >= V(0)); (v_c--)){
                    verifyBudget();
                    V v_o = ((((v_dir * ((v_E[L"inOutCubic"_k]({v_u}) * v_ch) + (v_c ? (V(v_c == V(1)) ? v_sp : (-v_sp)) : V(0)))) % v_ch) + v_ch) % v_ch);
                    (v_ctx.at(L"globalAlpha"_k) = (v_c ? V(0.4) : V(1)));
                    if(([&](V t)->V{return bool(t) ? V(v_sp < V(1)) : t;})(v_c)){
                        continue;
                    }
                    v_ctx.invoke(L"drawImage"_k, {v_S, v_x0, V(0), v_w, v_ch, v_x0, v_o, v_w, v_ch});
                    v_ctx.invoke(L"drawImage"_k, {v_S, v_x0, V(0), v_w, v_ch, v_x0, (v_o - v_ch), v_w, v_ch});
                }
            }
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_bell({v_k})));
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"fg"_k]);
            V v_lw = maximum({V(1), round((minimum({v_cw, v_ch}) * V(0.003)))});
            for(V v_i = V(1); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"fillRect"_k, {(round(((v_i * v_cw) / v_n)) - (v_lw / V(2))), V(0), v_lw, v_ch});
            }
            return {};
        })}
    })});
    v_fx({L"xrCrossSplit"_v, record({
        {L"name"_k, L"十字割り"_v},
        {L"en"_k, L"Cross Split"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"block"_v},
        {L"draw"_k, formula([=](Arguments args51) mutable -> V {
            V v_ctx = args51[0];
            V v_ev = args51[1];
            V v_k = args51[2];
            V v_I = args51[3];
            V item52 = v_I;
            V v_cw = item52[L"cw"_k];
            V v_ch = item52[L"ch"_k];
            V v_S = item52[L"S"_k];
            V v_sc = item52[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_e = v_punch({v_k, V(0.25)});
            V v_g = (((minimum({v_cw, v_ch}) * V(0.04)) * v_amp1({v_ev})) * v_e);
            if(V(v_g < V(0.5))){
                return V{};
            }
            V v_xs = round((v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(1)}) * V(0.1)))));
            V v_ys = round((v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.06)))));
            v_bgFill({v_ctx, v_I});
            v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_xs, v_ys, (-v_g), (-v_g), v_xs, v_ys});
            v_ctx.invoke(L"drawImage"_k, {v_S, v_xs, V(0), (v_cw - v_xs), v_ys, (v_xs + v_g), (-v_g), (v_cw - v_xs), v_ys});
            v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_ys, v_xs, (v_ch - v_ys), (-v_g), (v_ys + v_g), v_xs, (v_ch - v_ys)});
            v_ctx.invoke(L"drawImage"_k, {v_S, v_xs, v_ys, (v_cw - v_xs), (v_ch - v_ys), (v_xs + v_g), (v_ys + v_g), (v_cw - v_xs), (v_ch - v_ys)});
            V v_lw = maximum({V(1), (minimum({v_cw, v_ch}) * V(0.003))});
            (v_ctx.at(L"globalAlpha"_k) = v_clamp({(v_e * V(1.3))}));
            (v_ctx.at(L"fillStyle"_k) = v_pop({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {(v_xs - (v_lw / V(2))), V(0), v_lw, v_ch});
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_ys - (v_lw / V(2))), v_cw, v_lw});
            return {};
        })}
    })});
    v_fx({L"xrLongShadow"_v, record({
        {L"name"_k, L"ロングシャドウ"_v},
        {L"en"_k, L"Long Shadow"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"chroma"_v},
        {L"draw"_k, formula([=](Arguments args53) mutable -> V {
            V v_ctx = args53[0];
            V v_ev = args53[1];
            V v_k = args53[2];
            V v_I = args53[3];
            V item54 = v_I;
            V v_cw = item54[L"cw"_k];
            V v_ch = item54[L"ch"_k];
            V v_S = item54[L"S"_k];
            V v_sc = item54[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_ahr({v_k, V(0.3), V(0.6), v_E[L"outCubic"_k], v_E[L"inOutCubic"_k]});
            V v_L = (((minimum({v_cw, v_ch}) * V(0.085)) * v_amp1({v_ev})) * v_e);
            if(V(v_L < V(1))){
                return V{};
            }
            V v_hw = v_half({v_cw});
            V v_hh = v_half({v_ch});
            V v_T = v_inkMask({v_I.invoke(L"tmp"_k, {v_hw, v_hh}), v_S, v_sc, (V(root[L"r"_k]({v_s, V(1)}) < V(0.6)) ? v_sc[L"accent"_k] : ([&](V t)->V{return bool(t) ? t : v_sc[L"accent"_k];})(v_sc[L"accent2"_k])), v_dk});
            V v_ang = ((V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(45) : V(135)) * v_DEG);
            V v_n = maximum({V(2), minimum({V(18), V(std::ceil(((v_L / maximum({V(1), (v_cw / V(700))}))).number()))})});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"lighten"_v : L"darken"_v));
            for(V v_i = v_n; V(v_i >= V(1)); (v_i--)){
                verifyBudget();
                v_ctx.invoke(L"drawImage"_k, {v_T, V(0), V(0), v_hw, v_hh, (((V(std::cos((v_ang).number())) * v_L) * v_i) / v_n), (((V(std::sin((v_ang).number())) * v_L) * v_i) / v_n), v_cw, v_ch});
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"lighten"_v : L"darken"_v));
            v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0)});
            return {};
        })}
    })});
    v_fx({L"xrWaterMirror"_v, record({
        {L"name"_k, L"水鏡"_v},
        {L"en"_k, L"Water Mirror"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(12)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args55) mutable -> V {
            V v_ctx = args55[0];
            V v_ev = args55[1];
            V v_k = args55[2];
            V v_I = args55[3];
            V item56 = v_I;
            V v_cw = item56[L"cw"_k];
            V v_ch = item56[L"ch"_k];
            V v_S = item56[L"S"_k];
            V v_sc = item56[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_lift = v_ahr({v_k, V(0.3), V(0.68), v_E[L"outCubic"_k], v_E[L"inCubic"_k]});
            V v_depth = (((v_ch * V(0.34)) * v_clamp({v_ampOf({v_ev}), V(0.8), V(1.1)})) * v_lift);
            if(V(v_depth < V(2))){
                return V{};
            }
            V v_y0 = round((v_ch - v_depth));
            V v_N = V(22);
            V v_hs = (v_depth / v_N);
            V v_sh = (v_hs * V(1.55));
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), v_y0, v_cw, (v_ch - v_y0)});
            for(V v_j = V(0); V(v_j < v_N); (v_j++)){
                verifyBudget();
                V v_sy = (v_y0 - ((v_j + V(1)) * v_sh));
                if(V(v_sy < V(0))){
                    break;
                }
                V v_dx = (((V(std::sin((((v_j * V(0.85)) + (v_k * V(16)))).number())) * v_cw) * V(0.0035)) * (V(1) + (v_j * V(0.22))));
                v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), (-V(1)), v_dx, (v_y0 + ((v_j + V(1)) * v_hs))});
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_sy, v_cw, v_sh, V(0), V(0), v_cw, (v_hs + V(0.6))});
            }
            v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_y0, V(0), v_ch});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_sc[L"bg"_k], V(0.3)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_sc[L"bg"_k], V(0.8)})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), v_y0, v_cw, (v_ch - v_y0)});
            (v_ctx.at(L"globalAlpha"_k) = (V(0.7) * v_lift));
            (v_ctx.at(L"fillStyle"_k) = v_pop({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_y0 - V(1)), v_cw, maximum({V(1), (v_ch * V(0.003))})});
            return {};
        })}
    })});
    v_fx({L"xrSwingEcho"_v, record({
        {L"name"_k, L"振り子残像"_v},
        {L"en"_k, L"Swing Echo"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"shake"_v},
        {L"draw"_k, formula([=](Arguments args57) mutable -> V {
            V v_ctx = args57[0];
            V v_ev = args57[1];
            V v_k = args57[2];
            V v_I = args57[3];
            V item58 = v_I;
            V v_cw = item58[L"cw"_k];
            V v_ch = item58[L"ch"_k];
            V v_S = item58[L"S"_k];
            V v_sc = item58[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_e = v_punch({v_k, V(0.3)});
            V v_th = (((V(3.4) * v_DEG) * v_amp1({v_ev})) * v_e);
            V v_up = V(root[L"r"_k]({v_s, V(1)}) < V(0.3));
            if(V(v_th < V(0.0006))){
                return V{};
            }
            V v_px = (v_cw / V(2));
            V v_py = (v_up ? ((-v_ch) * V(0.9)) : (v_ch * V(1.9)));
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_isDark({v_sc[L"bg"_k]}) ? L"lighten"_v : L"darken"_v));
            for(V v_i = V(3); V(v_i >= V(1)); (v_i--)){
                verifyBudget();
                V sourceentry59 = list({(-V(1)), V(1)});
                for(V entry59 : sourceentry59.each()){
                    verifyBudget();
                    V v_sg = entry59;
                    (v_ctx.at(L"globalAlpha"_k) = (v_clamp({(v_e * V(2))}) * (V(0.62) - (v_i * V(0.14)))));
                    v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
                    v_ctx.invoke(L"translate"_k, {v_px, v_py});
                    v_ctx.invoke(L"rotate"_k, {((v_sg * v_th) * v_i)});
                    v_ctx.invoke(L"drawImage"_k, {v_S, (-v_px), (-v_py)});
                }
            }
            return {};
        })}
    })});
    v_fx({L"xrBandRepeat"_v, record({
        {L"name"_k, L"帯リピート"_v},
        {L"en"_k, L"Band Repeat"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args60) mutable -> V {
            V v_ctx = args60[0];
            V v_ev = args60[1];
            V v_k = args60[2];
            V v_I = args60[3];
            V item61 = v_I;
            V v_cw = item61[L"cw"_k];
            V v_ch = item61[L"ch"_k];
            V v_S = item61[L"S"_k];
            V v_sc = item61[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_e = v_punch({v_k, V(0.3)});
            V v_bh = round((v_ch * V(0.26)));
            V v_y0 = round(((v_ch / V(2)) - (v_bh / V(2))));
            V v_sp = (((v_bh * V(0.92)) * v_clamp({v_amp1({v_ev}), V(0.7), V(1.1)})) * v_e);
            if(V(v_sp < V(1))){
                return V{};
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_isDark({v_sc[L"bg"_k]}) ? L"lighten"_v : L"darken"_v));
            for(V v_i = V(3); V(v_i >= V(1)); (v_i--)){
                verifyBudget();
                V sourceentry62 = list({(-V(1)), V(1)});
                for(V entry62 : sourceentry62.each()){
                    verifyBudget();
                    V v_sg = entry62;
                    (v_ctx.at(L"globalAlpha"_k) = (v_clamp({(v_e * V(2.5))}) * (V(0.7) - (v_i * V(0.16)))));
                    v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_y0, v_cw, v_bh, V(0), (v_y0 + ((v_sg * v_sp) * v_i)), v_cw, v_bh});
                }
            }
            return {};
        })}
    })});
    v_fx({L"xrNested"_v, record({
        {L"name"_k, L"入れ子"_v},
        {L"en"_k, L"Nested Frames"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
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
            V v_s = v_evS({v_ev});
            V v_e = v_punch({v_k, V(0.3)});
            V v_f = (V(1) - ((V(0.27) * v_amp1({v_ev})) * v_e));
            if(V(v_f > V(0.997))){
                return V{};
            }
            V v_cx = (v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(1)}) * V(0.08))));
            V v_cy = (v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.06))));
            V v_lw = maximum({V(1), (minimum({v_cw, v_ch}) * V(0.004))});
            (v_ctx.at(L"strokeStyle"_k) = v_pop({v_sc}));
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            V v_z = V(1);
            for(V v_i = V(1); V(v_i <= V(4)); (v_i++)){
                verifyBudget();
                (v_z *= v_f);
                V v_x = (v_cx - (v_cx * v_z));
                V v_y = (v_cy - (v_cy * v_z));
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_cw, v_ch, v_x, v_y, (v_cw * v_z), (v_ch * v_z)});
                (v_ctx.at(L"globalAlpha"_k) = (v_clamp({(v_e * V(1.5))}) * V(0.85)));
                v_ctx.invoke(L"strokeRect"_k, {v_x, v_y, (v_cw * v_z), (v_ch * v_z)});
            }
            return {};
        })}
    })});
    v_fx({L"xrThumbRow"_v, record({
        {L"name"_k, L"サムネ列"_v},
        {L"en"_k, L"Thumb Row"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(12)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"block"_v},
        {L"draw"_k, formula([=](Arguments args65) mutable -> V {
            V v_ctx = args65[0];
            V v_ev = args65[1];
            V v_k = args65[2];
            V v_I = args65[3];
            V item66 = v_I;
            V v_cw = item66[L"cw"_k];
            V v_ch = item66[L"ch"_k];
            V v_S = item66[L"S"_k];
            V v_sc = item66[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_n = (V(v_cw >= v_ch) ? V(5) : V(4));
            V v_a = v_clamp({v_amp1({v_ev}), V(0.8), V(1.15)});
            V v_tw = ((((v_cw * V(0.86)) / v_n) * V(0.86)) * v_a);
            V v_th = ((v_tw * v_ch) / v_cw);
            V v_gap = ((v_cw - (v_n * v_tw)) / (v_n + V(1)));
            V v_top = V(root[L"r"_k]({v_s, V(1)}) < V(0.35));
            V v_yb = (v_top ? (v_ch * V(0.045)) : ((v_ch * V(0.955)) - v_th));
            V v_rev = V(root[L"r"_k]({v_s, V(2)}) < V(0.5));
            V v_lw = maximum({V(1), (minimum({v_cw, v_ch}) * V(0.004))});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_o = ((v_rev ? ((v_n - V(1)) - v_i) : v_i) * V(0.06));
                V v_z = (v_E[L"outBack"_k]({v_clamp({((v_k - v_o) / V(0.22))}), V(1.6)}) * (V(1) - v_E[L"inCubic"_k]({v_clamp({(((v_k - V(0.66)) - (v_o * V(0.5))) / V(0.2))})})));
                if(V(v_z < V(0.02))){
                    continue;
                }
                V v_w = (v_tw * v_z);
                V v_h = (v_th * v_z);
                V v_x = ((v_gap + (v_i * (v_tw + v_gap))) + ((v_tw - v_w) / V(2)));
                V v_y = (v_yb + ((v_th - v_h) / V(2)));
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_w, v_h});
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_cw, v_ch, v_x, v_y, v_w, v_h});
                (v_ctx.at(L"strokeStyle"_k) = ((v_i % V(2)) ? v_sc[L"fg"_k] : v_pop({v_sc})));
                (v_ctx.at(L"lineWidth"_k) = v_lw);
                v_ctx.invoke(L"strokeRect"_k, {v_x, v_y, v_w, v_h});
            }
            return {};
        })}
    })});
    v_fx({L"xrLoupe"_v, record({
        {L"name"_k, L"虫めがね"_v},
        {L"en"_k, L"Loupe Pass"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(12)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args67) mutable -> V {
            V v_ctx = args67[0];
            V v_ev = args67[1];
            V v_k = args67[2];
            V v_I = args67[3];
            V item68 = v_I;
            V v_cw = item68[L"cw"_k];
            V v_ch = item68[L"ch"_k];
            V v_S = item68[L"S"_k];
            V v_sc = item68[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_m = minimum({v_cw, v_ch});
            V v_r = (((v_m * V(0.21)) * V(std::sqrt((v_amp1({v_ev})).number()))) * v_ahr({v_k, V(0.22), V(0.75), formula([=](Arguments args69) mutable -> V {
                V v_x = args69[0];
                return v_E[L"outBack"_k]({v_x, V(1.4)});
            }), v_E[L"inCubic"_k]}));
            if(V(!V(v_r >= V(1)))){
                return V{};
            }
            V v_dir = V(root[L"r"_k]({v_s, V(1)}) < V(0.5));
            V v_p = v_E[L"inOutSine"_k]({v_k});
            V v_x = (v_cw * (v_dir ? v_lerp({V(0.26), V(0.74), v_p}) : v_lerp({V(0.74), V(0.26), v_p})));
            V v_y = ((v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.05)))) - ((V(std::sin(((v_p * V(3.141592653589793))).number())) * v_ch) * V(0.03)));
            V v_z = V(1.6);
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
            v_ctx.invoke(L"clip"_k);
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {(v_x - v_r), (v_y - v_r), (V(2) * v_r), (V(2) * v_r)});
            v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_cw, v_ch, (v_x - (v_x * v_z)), (v_y - (v_y * v_z)), (v_cw * v_z), (v_ch * v_z)});
            v_ctx.invoke(L"restore"_k);
            V v_lw = maximum({V(1.5), (v_m * V(0.007))});
            (v_ctx.at(L"strokeStyle"_k) = v_sc[L"fg"_k]);
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"strokeStyle"_k) = v_pop({v_sc}));
            (v_ctx.at(L"lineWidth"_k) = (v_lw * V(0.6)));
            (v_ctx.at(L"globalAlpha"_k) = V(0.8));
            if(V(v_r > (v_lw * V(3)))){
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_x, v_y, (v_r - (v_lw * V(1.6))), (-V(2.4)), (-V(1.5))});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_fx({L"xrEdgeBars"_v, record({
        {L"name"_k, L"端フラッシュ"_v},
        {L"en"_k, L"Edge Bars"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args70) mutable -> V {
            V v_ctx = args70[0];
            V v_ev = args70[1];
            V v_k = args70[2];
            V v_I = args70[3];
            V item71 = v_I;
            V v_cw = item71[L"cw"_k];
            V v_ch = item71[L"ch"_k];
            V v_sc = item71[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_vert = V(root[L"r"_k]({v_s, V(1)}) < (V(v_cw >= v_ch) ? V(0.3) : V(0.55)));
            V v_L = (v_vert ? v_cw : v_ch);
            V v_M = (v_vert ? v_ch : v_cw);
            V v_e = (V(v_k < V(0.14)) ? v_E[L"outExpo"_k]({(v_k / V(0.14))}) : V(std::pow(((V(1) - ((v_k - V(0.14)) / V(0.86)))).number(), (V(1.6)).number())));
            V v_th = (((v_L * V(0.06)) * v_amp1({v_ev})) * v_e);
            V v_col = v_pop({v_sc});
            if(V(v_th < V(0.5))){
                return V{};
            }
            V v_R = formula([=](Arguments args72) mutable -> V {
                V v_a = args72[0];
                V v_w = args72[1];
                return (v_vert ? v_ctx.invoke(L"fillRect"_k, {v_a, V(0), v_w, v_M}) : v_ctx.invoke(L"fillRect"_k, {V(0), v_a, v_M, v_w}));
            });
            V v_gl = ((v_L * V(0.2)) * v_e);
            V sourceentry73 = list({V(0), V(1)});
            for(V entry73 : sourceentry73.each()){
                verifyBudget();
                V v_sd = entry73;
                V v_g = (v_vert ? v_ctx.invoke(L"createLinearGradient"_k, {(v_sd ? v_cw : V(0)), V(0), (v_sd ? (v_cw - v_gl) : v_gl), V(0)}) : v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_sd ? v_ch : V(0)), V(0), (v_sd ? (v_ch - v_gl) : v_gl)}));
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, (V(0.5) * v_e)})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, V(0)})});
                (v_ctx.at(L"globalCompositeOperation"_k) = (v_isDark({v_sc[L"bg"_k]}) ? L"screen"_v : L"multiply"_v));
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_R({(v_sd ? (v_L - v_gl) : V(0)), v_gl});
                (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
                (v_ctx.at(L"fillStyle"_k) = v_col);
                v_R({(v_sd ? (v_L - v_th) : V(0)), v_th});
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"fg"_k]);
                (v_ctx.at(L"globalAlpha"_k) = v_e);
                v_R({(v_sd ? (v_L - (v_th * V(1.45))) : (v_th * V(1.3))), (v_th * V(0.15))});
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            return {};
        })}
    })});
    v_fx({L"xrSpotlight"_v, record({
        {L"name"_k, L"スポット"_v},
        {L"en"_k, L"Spotlight Pass"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(12)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args74) mutable -> V {
            V v_ctx = args74[0];
            V v_ev = args74[1];
            V v_k = args74[2];
            V v_I = args74[3];
            V item75 = v_I;
            V v_cw = item75[L"cw"_k];
            V v_ch = item75[L"ch"_k];
            V v_sc = item75[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_a = (v_ahr({v_k, V(0.2), V(0.72)}) * v_clamp({v_ampOf({v_ev}), V(0.6), V(1.1)}));
            if(V(v_a < V(0.01))){
                return V{};
            }
            V v_r = (minimum({v_cw, v_ch}) * V(0.3));
            V v_dir = V(root[L"r"_k]({v_s, V(1)}) < V(0.5));
            V v_p = v_E[L"inOutSine"_k]({v_k});
            V v_x = (v_cw * (v_dir ? v_lerp({V(0.2), V(0.8), v_p}) : v_lerp({V(0.8), V(0.2), v_p})));
            V v_y = (v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.06))));
            V v_col = v_shade({v_sc});
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_x, v_y, (v_r * V(0.7)), v_x, v_y, (v_r * V(1.3))});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, ((v_isDark({v_sc[L"bg"_k]}) ? V(0.8) : V(0.6)) * v_a)})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"xrColorStrobe"_v, record({
        {L"name"_k, L"色ストロボ"_v},
        {L"en"_k, L"Color Strobe"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args76) mutable -> V {
            V v_ctx = args76[0];
            V v_ev = args76[1];
            V v_k = args76[2];
            V v_I = args76[3];
            V item77 = v_I;
            V v_cw = item77[L"cw"_k];
            V v_ch = item77[L"ch"_k];
            V v_sc = item77[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_cols = v_tints({v_sc});
            V v_seg = minimum({V(2), V(std::floor(((v_k * V(3))).number()))});
            V v_fr = ((v_k * V(3)) - v_seg);
            V v_a = ((v_clamp({v_ampOf({v_ev}), V(0.5), V(1)}) * (V(1) - (V(0.55) * v_fr))) * (V(1) - ((v_k * v_k) * v_k)));
            V v_col = v_cols[((v_seg + (root[L"h"_k]({v_s, V(1)}) % v_cols[L"length"_k])) % v_cols[L"length"_k])];
            if(V(v_a < V(0.01))){
                return V{};
            }
            (v_ctx.at(L"globalAlpha"_k) = (V(0.95) * v_a));
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_isDark({v_sc[L"bg"_k]}) ? L"multiply"_v : L"screen"_v));
            (v_ctx.at(L"fillStyle"_k) = v_col);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = (V(0.22) * v_a));
            (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"xrExposureDip"_v, record({
        {L"name"_k, L"露出落ち"_v},
        {L"en"_k, L"Exposure Dip"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(9)},
        {L"pre"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args78) mutable -> V {
            V v_ctx = args78[0];
            V v_ev = args78[1];
            V v_k = args78[2];
            V v_I = args78[3];
            V item79 = v_I;
            V v_cw = item79[L"cw"_k];
            V v_ch = item79[L"ch"_k];
            V v_sc = item79[L"sc"_k];
            V v_a = v_clamp({v_ampOf({v_ev}), V(0.6), V(1.1)});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_d = (V(v_k < V(0.28)) ? v_E[L"outCubic"_k]({(v_k / V(0.28))}) : (V(1) - v_E[L"inOutCubic"_k]({v_clamp({((v_k - V(0.28)) / V(0.34))})})));
            V v_o = (V(v_k > V(0.55)) ? v_bell({((v_k - V(0.55)) / V(0.45))}) : V(0));
            if(V(v_d > V(0.005))){
                (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_shade({v_sc}), (((v_dk ? V(0.86) : V(0.7)) * v_a) * v_d)}));
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            }
            if(V(v_o > V(0.005))){
                if(v_dk){
                    (v_ctx.at(L"globalCompositeOperation"_k) = L"screen"_v);
                    (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_sc[L"fg"_k], ((V(0.13) * v_a) * v_o)}));
                }else{
                    (v_ctx.at(L"fillStyle"_k) = (L"rgba(255,255,255,"_v + string(((V(0.4) * v_a) * v_o).invoke(L"toFixed"_k, {V(3)})) + L")"_v));
                }
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            }
            return {};
        })}
    })});
    v_fx({L"xrTileLights"_v, record({
        {L"name"_k, L"タイル点灯"_v},
        {L"en"_k, L"Tile Lights"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args80) mutable -> V {
            V v_ctx = args80[0];
            V v_ev = args80[1];
            V v_k = args80[2];
            V v_I = args80[3];
            V item81 = v_I;
            V v_cw = item81[L"cw"_k];
            V v_ch = item81[L"ch"_k];
            V v_sc = item81[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_m = minimum({v_cw, v_ch});
            V v_gx = maximum({V(3), round((v_cw / (v_m / V(4.5))))});
            V v_gy = maximum({V(3), round((v_ch / (v_m / V(4.5))))});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_a = v_clamp({v_ampOf({v_ev}), V(0.6), V(1.2)});
            V v_cols = v_tints({v_sc});
            V v_rev = V(root[L"r"_k]({v_s, V(1)}) < V(0.5));
            V v_gp = maximum({V(1), round((v_m * V(0.004)))});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
            for(V v_j = V(0); V(v_j < v_gy); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_gx); (v_i++)){
                    verifyBudget();
                    if(V(root[L"r"_k]({v_s, v_i, v_j, V(2)}) > V(0.62))){
                        continue;
                    }
                    V v_u = v_clamp({((v_k - ((((v_rev ? ((v_gx - V(1)) - v_i) : v_i) + v_j) / ((v_gx + v_gy) - V(2))) * V(0.62))) / V(0.38))});
                    if(([&](V t)->V{return bool(t) ? t : V(v_u >= V(1));})(V(v_u <= V(0)))){
                        continue;
                    }
                    V v_x0 = round(((v_i * v_cw) / v_gx));
                    V v_x1 = round((((v_i + V(1)) * v_cw) / v_gx));
                    V v_y0 = round(((v_j * v_ch) / v_gy));
                    V v_y1 = round((((v_j + V(1)) * v_ch) / v_gy));
                    (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), (((V(v_u < V(0.2)) ? V(1) : (V(1) - v_E[L"outQuad"_k]({((v_u - V(0.2)) / V(0.8))}))) * V(0.62)) * v_a)}));
                    (v_ctx.at(L"fillStyle"_k) = v_cols[(root[L"h"_k]({v_s, v_i, v_j, V(3)}) % v_cols[L"length"_k])]);
                    v_ctx.invoke(L"fillRect"_k, {(v_x0 + v_gp), (v_y0 + v_gp), ((v_x1 - v_x0) - (V(2) * v_gp)), ((v_y1 - v_y0) - (V(2) * v_gp))});
                }
            }
            return {};
        })}
    })});
    v_fx({L"xrCrosshair"_v, record({
        {L"name"_k, L"照準ロック"_v},
        {L"en"_k, L"Target Lock"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(10)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args82) mutable -> V {
            V v_ctx = args82[0];
            V v_ev = args82[1];
            V v_k = args82[2];
            V v_I = args82[3];
            V item83 = v_I;
            V v_cw = item83[L"cw"_k];
            V v_ch = item83[L"ch"_k];
            V v_sc = item83[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_m = minimum({v_cw, v_ch});
            V v_a = v_clamp({v_ampOf({v_ev}), V(0.7), V(1.3)});
            V v_col = v_pop({v_sc});
            V v_tx = round((v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(1)}) * V(0.16)))));
            V v_ty = round((v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.12)))));
            V v_lw = maximum({V(1), round(((v_m * V(0.004)) * v_a))});
            V v_p = v_E[L"outExpo"_k]({v_clamp({(v_k / V(0.42))})});
            V v_fade = (V(v_k > V(0.62)) ? (V(1) - v_E[L"inQuad"_k]({((v_k - V(0.62)) / V(0.38))})) : V(1));
            V v_x = v_lerp({(V(root[L"r"_k]({v_s, V(3)}) < V(0.5)) ? V(0) : v_cw), v_tx, v_p});
            V v_y = v_lerp({(V(root[L"r"_k]({v_s, V(4)}) < V(0.5)) ? V(0) : v_ch), v_ty, v_p});
            (v_ctx.at(L"globalAlpha"_k) = (v_fade * v_clamp({(v_k * V(12))})));
            (v_ctx.at(L"fillStyle"_k) = v_col);
            v_ctx.invoke(L"fillRect"_k, {(v_x - (v_lw / V(2))), V(0), v_lw, v_ch});
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_y - (v_lw / V(2))), v_cw, v_lw});
            if(V(v_k > V(0.38))){
                V v_q = ((v_k - V(0.38)) / V(0.62));
                V v_r = (((v_m * V(0.045)) * v_a) * (V(1) + (V(1.6) * v_E[L"outCubic"_k]({v_q}))));
                V v_t = (v_r * V(0.45));
                (v_ctx.at(L"globalAlpha"_k) = (V(1) - v_E[L"inQuad"_k]({v_q})));
                (v_ctx.at(L"strokeStyle"_k) = v_sc[L"fg"_k]);
                (v_ctx.at(L"lineWidth"_k) = (v_lw * V(1.5)));
                v_ctx.invoke(L"beginPath"_k);
                V sourceentry84 = list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(1), V(1)}), list({(-V(1)), V(1)})});
                for(V entry84 : sourceentry84.each()){
                    verifyBudget();
                    V item85 = entry84;
                    V v_sx = item85[0u];
                    V v_sy = item85[1u];
                    v_ctx.invoke(L"moveTo"_k, {(v_tx + (v_sx * v_r)), (v_ty + (v_sy * (v_r - v_t)))});
                    v_ctx.invoke(L"lineTo"_k, {(v_tx + (v_sx * v_r)), (v_ty + (v_sy * v_r))});
                    v_ctx.invoke(L"lineTo"_k, {(v_tx + (v_sx * (v_r - v_t))), (v_ty + (v_sy * v_r))});
                }
                v_ctx.invoke(L"stroke"_k);
                if(V(v_q < V(0.25))){
                    (v_ctx.at(L"globalCompositeOperation"_k) = L"difference"_v);
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    (v_ctx.at(L"fillStyle"_k) = L"#ffffff"_v);
                    v_ctx.invoke(L"fillRect"_k, {(v_tx - v_r), (v_ty - v_r), (V(2) * v_r), (V(2) * v_r)});
                }
            }
            return {};
        })}
    })});
    v_fx({L"xrLampFlicker"_v, record({
        {L"name"_k, L"明滅"_v},
        {L"en"_k, L"Lamp Flicker"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args86) mutable -> V {
            V v_ctx = args86[0];
            V v_ev = args86[1];
            V v_k = args86[2];
            V v_I = args86[3];
            V item87 = v_I;
            V v_cw = item87[L"cw"_k];
            V v_ch = item87[L"ch"_k];
            V v_sc = item87[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_v = root[L"r"_k]({v_I[L"step"_k], v_s, V(1)});
            V v_lvl = (V(v_k < V(0.12)) ? V(0.8) : (V(v_v < V(0.3)) ? V(0.78) : (V(v_v < V(0.55)) ? V(0.42) : (V(v_v < V(0.75)) ? V(0.14) : V(0)))));
            V v_a = minimum({V(0.88), ((v_lvl * v_clamp({v_ampOf({v_ev}), V(0.6), V(1.15)})) * V(std::pow(((V(1) - v_k)).number(), (V(0.6)).number())))});
            if(V(v_a < V(0.01))){
                return V{};
            }
            (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_shade({v_sc}), v_a}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"xrZebra"_v, record({
        {L"name"_k, L"ゼブラ"_v},
        {L"en"_k, L"Zebra Stripes"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"invert"_v},
        {L"draw"_k, formula([=](Arguments args88) mutable -> V {
            V v_ctx = args88[0];
            V v_ev = args88[1];
            V v_k = args88[2];
            V v_I = args88[3];
            V item89 = v_I;
            V v_cw = item89[L"cw"_k];
            V v_ch = item89[L"ch"_k];
            V v_sc = item89[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_e = v_ahr({v_k, V(0.22), V(0.7)});
            V v_D = ((V(std::hypot((v_cw).number(), (v_ch).number())) / V(2)) + V(2));
            V v_p = maximum({V(6), (minimum({v_cw, v_ch}) / V(26))});
            V v_duty = ((V(0.5) * v_e) * v_clamp({v_ampOf({v_ev}), V(0.7), V(1.1)}));
            if(V(v_duty < V(0.02))){
                return V{};
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_isDark({v_sc[L"bg"_k]}) ? L"multiply"_v : L"screen"_v));
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"translate"_k, {(v_cw / V(2)), (v_ch / V(2))});
            v_ctx.invoke(L"rotate"_k, {((V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(45) : (-V(45))) * v_DEG)});
            V v_o = (((v_k * V(3)) * v_p) % v_p);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_x = (((-v_D) + v_o) - v_p), v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(400)) : t;})(V(v_x < v_D)); ((v_x += v_p), (v_i++))){
                verifyBudget();
                v_ctx.invoke(L"rect"_k, {v_x, (-v_D), (v_p * v_duty), (V(2) * v_D)});
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_fx({L"xrCrossFringe"_v, record({
        {L"name"_k, L"十字色ズレ"_v},
        {L"en"_k, L"Cross Fringe"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(5)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"chroma"_v},
        {L"draw"_k, formula([=](Arguments args90) mutable -> V {
            V v_ctx = args90[0];
            V v_ev = args90[1];
            V v_k = args90[2];
            V v_I = args90[3];
            V item91 = v_I;
            V v_cw = item91[L"cw"_k];
            V v_ch = item91[L"ch"_k];
            V v_S = item91[L"S"_k];
            V v_sc = item91[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_d = ((V(0.1) * v_amp1({v_ev})) * v_punch({v_k, V(0.2)}));
            if(V(v_d < V(0.002))){
                return V{};
            }
            V v_hw = v_half({v_cw});
            V v_hh = v_half({v_ch});
            V v_s = v_evS({v_ev});
            V v_sw = V(root[L"r"_k]({v_s, V(1)}) < V(0.5));
            V v_T1 = v_inkMask({v_I.invoke(L"tmp"_k, {v_hw, v_hh}), v_S, v_sc, (v_sw ? v_sc[L"ghostB"_k] : v_sc[L"ghostA"_k]), v_dk});
            V v_T2 = v_inkMask({v_I.invoke(L"tmp2"_k, {v_hw, v_hh}), v_S, v_sc, (v_sw ? v_sc[L"ghostA"_k] : v_sc[L"ghostB"_k]), v_dk});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
            (v_ctx.at(L"globalAlpha"_k) = V(0.95));
            v_ctx.invoke(L"drawImage"_k, {v_T1, V(0), V(0), v_hw, v_hh, V(0), ((((-v_ch) * v_d) * V(1.6)) / V(2)), v_cw, (v_ch * (V(1) + (v_d * V(1.6))))});
            v_ctx.invoke(L"drawImage"_k, {v_T2, V(0), V(0), v_hw, v_hh, (((-v_cw) * v_d) / V(2)), V(0), (v_cw * (V(1) + v_d)), v_ch});
            return {};
        })}
    })});
    v_fx({L"xrCheckerInvert"_v, record({
        {L"name"_k, L"チェック反転"_v},
        {L"en"_k, L"Checker Invert"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"invert"_v},
        {L"draw"_k, formula([=](Arguments args92) mutable -> V {
            V v_ctx = args92[0];
            V v_ev = args92[1];
            V v_k = args92[2];
            V v_I = args92[3];
            V item93 = v_I;
            V v_cw = item93[L"cw"_k];
            V v_ch = item93[L"ch"_k];
            V v_s = v_evS({v_ev});
            V v_c = (minimum({v_cw, v_ch}) / (V(4) + (root[L"h"_k]({v_s, V(1)}) % V(2))));
            V v_nx = ((V(std::ceil((((v_cw / v_c) / V(2))).number())) * V(2)) + V(1));
            V v_ny = ((V(std::ceil((((v_ch / v_c) / V(2))).number())) * V(2)) + V(1));
            V v_e = ((V(v_k < V(0.5)) ? v_ahr({(v_k * V(2)), V(0.5), V(0.82)}) : v_ahr({((v_k - V(0.5)) * V(2)), V(0.18), V(0.5)})) * minimum({V(1), v_ampOf({v_ev})}));
            V v_ph = (V(v_k < V(0.5)) ? V(0) : V(1));
            V v_sd = (v_c * v_e);
            if(V(v_sd < V(0.5))){
                return V{};
            }
            V v_ox = ((v_cw - (v_nx * v_c)) / V(2));
            V v_oy = ((v_ch - (v_ny * v_c)) / V(2));
            (v_ctx.at(L"globalCompositeOperation"_k) = L"difference"_v);
            (v_ctx.at(L"fillStyle"_k) = L"#ffffff"_v);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_j = V(0); V(v_j < v_ny); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_nx); (v_i++)){
                    verifyBudget();
                    if(V((((v_i + v_j) + v_ph) % V(2)) == V(0))){
                        v_ctx.invoke(L"rect"_k, {((v_ox + (v_i * v_c)) + ((v_c - v_sd) / V(2))), ((v_oy + (v_j * v_c)) + ((v_c - v_sd) / V(2))), v_sd, v_sd});
                    }
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_fx({L"xrStripeMosaic"_v, record({
        {L"name"_k, L"縞モザイク"_v},
        {L"en"_k, L"Stripe Mosaic"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"mosaic"_v},
        {L"draw"_k, formula([=](Arguments args94) mutable -> V {
            V v_ctx = args94[0];
            V v_ev = args94[1];
            V v_k = args94[2];
            V v_I = args94[3];
            V item95 = v_I;
            V v_cw = item95[L"cw"_k];
            V v_ch = item95[L"ch"_k];
            V v_S = item95[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_e = v_punch({v_k, V(0.3)});
            V v_rows = V(root[L"r"_k]({v_s, V(1)}) < V(0.3));
            V v_L = (v_rows ? v_ch : v_cw);
            V v_n = maximum({V(6), round(v_lerp({(v_L / V(3)), (v_L / (V(40) + (V(50) * v_clamp({(v_ampOf({v_ev}) - V(0.3))})))), v_E[L"outCubic"_k]({v_e})}))});
            if(V(v_e < V(0.02))){
                return V{};
            }
            V v_w = (v_rows ? v_half({v_cw}) : v_n);
            V v_h = (v_rows ? v_n : v_half({v_ch}));
            V v_T = v_I.invoke(L"tmp"_k, {v_w, v_h});
            V v_x = v_cx2({v_T});
            (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
            v_x.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_w, v_h});
            (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
            (v_ctx.at(L"globalAlpha"_k) = v_clamp({(v_e * V(3))}));
            v_ctx.invoke(L"drawImage"_k, {v_T, V(0), V(0), v_w, v_h, V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"xrFourTints"_v, record({
        {L"name"_k, L"四色パネル"_v},
        {L"en"_k, L"Four Tints"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"chroma"_v},
        {L"draw"_k, formula([=](Arguments args96) mutable -> V {
            V v_ctx = args96[0];
            V v_ev = args96[1];
            V v_k = args96[2];
            V v_I = args96[3];
            V item97 = v_I;
            V v_cw = item97[L"cw"_k];
            V v_ch = item97[L"ch"_k];
            V v_sc = item97[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_a = (v_ahr({v_k, V(0.12), V(0.7)}) * minimum({V(1), v_ampOf({v_ev})}));
            V v_rot = (V(std::floor(((v_k * V(4))).number())) + (root[L"h"_k]({v_s, V(1)}) % V(4)));
            if(V(v_a < V(0.01))){
                return V{};
            }
            V v_base = v_tints({v_sc});
            V v_cols = list({V(0), V(1), V(2), V(3)}).invoke(L"map"_k, {formula([&](Arguments args98) mutable -> V {
                V v_i = args98[0];
                return (V(v_i < v_base[L"length"_k]) ? v_base[v_i] : root[L"mix"_k]({v_base[(v_i % v_base[L"length"_k])], v_sc[L"fg"_k], V(0.5)}));
            })});
            V v_xs = round((v_cw / V(2)));
            V v_ys = round((v_ch / V(2)));
            V v_Q = list({list({V(0), V(0), v_xs, v_ys}), list({v_xs, V(0), (v_cw - v_xs), v_ys}), list({v_xs, v_ys, (v_cw - v_xs), (v_ch - v_ys)}), list({V(0), v_ys, v_xs, (v_ch - v_ys)})});
            for(V v_q = V(0); V(v_q < V(4)); (v_q++)){
                verifyBudget();
                (v_ctx.at(L"fillStyle"_k) = v_cols[((v_q + v_rot) % V(4))]);
                (v_ctx.at(L"globalCompositeOperation"_k) = (v_isDark({v_sc[L"bg"_k]}) ? L"multiply"_v : L"screen"_v));
                (v_ctx.at(L"globalAlpha"_k) = (V(0.95) * v_a));
                v_ctx.call(L"fillRect"_k, flatten({v_Q[v_q]}).items());
                (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
                (v_ctx.at(L"globalAlpha"_k) = (V(0.2) * v_a));
                v_ctx.call(L"fillRect"_k, flatten({v_Q[v_q]}).items());
            }
            return {};
        })}
    })});
    v_fx({L"xrClockInvert"_v, record({
        {L"name"_k, L"時計反転"_v},
        {L"en"_k, L"Clock Invert"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(10)},
        {L"pre"_k, V(5)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"invert"_v},
        {L"draw"_k, formula([=](Arguments args99) mutable -> V {
            V v_ctx = args99[0];
            V v_ev = args99[1];
            V v_k = args99[2];
            V v_I = args99[3];
            V item100 = v_I;
            V v_cw = item100[L"cw"_k];
            V v_ch = item100[L"ch"_k];
            V v_sc = item100[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_cx = (v_cw / V(2));
            V v_cy = (v_ch / V(2));
            V v_R = V(std::hypot((v_cw).number(), (v_ch).number()));
            V v_a0 = (((-V(3.141592653589793)) / V(2)) + (((root[L"h"_k]({v_s, V(1)}) % V(4)) * V(3.141592653589793)) / V(2)));
            V v_ccw = V(root[L"r"_k]({v_s, V(2)}) < V(0.5));
            V v_b = (V(v_k < V(0.5)) ? V(0) : v_E[L"inOutCubic"_k]({((v_k - V(0.5)) * V(2))}));
            V v_f = (V(v_k < V(0.5)) ? v_E[L"inOutCubic"_k]({(v_k * V(2))}) : V(1));
            if(V((v_f - v_b) < V(0.002))){
                return V{};
            }
            V v_sg = (v_ccw ? (-V(1)) : V(1));
            V v_A = (v_a0 + ((v_sg * v_TAU) * v_b));
            V v_B = (v_a0 + ((v_sg * v_TAU) * v_f));
            (v_ctx.at(L"globalCompositeOperation"_k) = L"difference"_v);
            (v_ctx.at(L"fillStyle"_k) = L"#ffffff"_v);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R, v_A, v_B, v_ccw});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            (v_ctx.at(L"strokeStyle"_k) = v_pop({v_sc}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1.5), (minimum({v_cw, v_ch}) * V(0.005))}));
            V v_h = (V(v_k < V(0.5)) ? v_B : v_A);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
            v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_h).number())) * v_R)), (v_cy + (V(std::sin((v_h).number())) * v_R))});
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_fx({L"xrScanBurst"_v, record({
        {L"name"_k, L"走査線バースト"_v},
        {L"en"_k, L"Scanline Burst"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args101) mutable -> V {
            V v_ctx = args101[0];
            V v_ev = args101[1];
            V v_k = args101[2];
            V v_I = args101[3];
            V item102 = v_I;
            V v_cw = item102[L"cw"_k];
            V v_ch = item102[L"ch"_k];
            V v_sc = item102[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_a = (V(std::pow(((V(1) - v_k)).number(), (V(0.9)).number())) * minimum({V(1), v_ampOf({v_ev})}));
            if(V(v_a < V(0.01))){
                return V{};
            }
            V v_p = v_lerp({maximum({V(4), (v_ch / V(150))}), (v_ch / V(8)), v_E[L"inQuad"_k]({v_k})});
            V v_th = ((v_p * V(0.5)) * (V(0.35) + (V(0.65) * v_a)));
            V v_o = ((((((v_k * v_ch) * V(0.35)) * (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1)))) % v_p) + v_p) % v_p);
            (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), (v_a * V(1.6))}));
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_y = (v_o - v_p), v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(600)) : t;})(V(v_y < v_ch)); ((v_y += v_p), (v_i++))){
                verifyBudget();
                v_ctx.invoke(L"rect"_k, {V(0), v_y, v_cw, v_th});
            }
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_a));
            (v_ctx.at(L"fillStyle"_k) = v_pop({v_sc}));
            v_ctx.invoke(L"beginPath"_k);
            V v_hl = maximum({V(1), (v_ch * V(0.0015))});
            if(V(v_p > (v_ch / V(40)))){
                for(V v_y = (v_o - v_p), v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_i < V(80)) : t;})(V(v_y < v_ch)); ((v_y += v_p), (v_i++))){
                    verifyBudget();
                    v_ctx.invoke(L"rect"_k, {V(0), (v_y + v_th), v_cw, v_hl});
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_fx({L"xrDotWave"_v, record({
        {L"name"_k, L"ドット波"_v},
        {L"en"_k, L"Dot Wave"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(9)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"mosaic"_v},
        {L"draw"_k, formula([=](Arguments args103) mutable -> V {
            V v_ctx = args103[0];
            V v_ev = args103[1];
            V v_k = args103[2];
            V v_I = args103[3];
            V item104 = v_I;
            V v_cw = item104[L"cw"_k];
            V v_ch = item104[L"ch"_k];
            V v_sc = item104[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_m = minimum({v_cw, v_ch});
            V v_p = (v_m / V(19));
            V v_cn = (root[L"h"_k]({v_s, V(1)}) % V(4));
            V v_ox = ((v_cn & V(1)) ? v_cw : V(0));
            V v_oy = ((v_cn & V(2)) ? v_ch : V(0));
            V v_D = V(std::hypot((v_cw).number(), (v_ch).number()));
            V v_band = (v_D * V(0.2));
            V v_R = v_lerp({(-v_band), (v_D + v_band), v_E[L"outQuad"_k]({v_k})});
            V v_rm = ((v_p * V(0.47)) * v_clamp({v_ampOf({v_ev}), V(0.7), V(1.05)}));
            (v_ctx.at(L"fillStyle"_k) = v_pop({v_sc}));
            v_ctx.invoke(L"beginPath"_k);
            V v_nx = (V(std::ceil(((v_cw / v_p)).number())) + V(1));
            V v_ny = (V(std::ceil(((v_ch / v_p)).number())) + V(1));
            for(V v_j = V(0); V(v_j < v_ny); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_nx); (v_i++)){
                    verifyBudget();
                    V v_x = ((v_i + ((v_j % V(2)) * V(0.5))) * v_p);
                    V v_y = (v_j * v_p);
                    V v_d = (V(std::abs(((V(std::hypot(((v_x - v_ox)).number(), ((v_y - v_oy)).number())) - v_R)).number())) / v_band);
                    if(V(v_d >= V(1))){
                        continue;
                    }
                    V v_r = (v_rm * V(std::cos((((v_d * V(3.141592653589793)) / V(2))).number())));
                    if(V(v_r < V(0.4))){
                        continue;
                    }
                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_fx({L"xrDropout"_v, record({
        {L"name"_k, L"欠落"_v},
        {L"en"_k, L"Dropout"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(5)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"block"_v},
        {L"draw"_k, formula([=](Arguments args105) mutable -> V {
            V v_ctx = args105[0];
            V v_ev = args105[1];
            V v_k = args105[2];
            V v_I = args105[3];
            V item106 = v_I;
            V v_cw = item106[L"cw"_k];
            V v_ch = item106[L"ch"_k];
            V v_sc = item106[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_st = ((v_I[L"step"_k] * V(29)) + v_s);
            V v_B = maximum({V(4), round((minimum({v_cw, v_ch}) / V(10)))});
            V v_n = round((((V(4) + (root[L"h"_k]({v_s, V(1)}) % V(4))) * v_amp1({v_ev})) * (V(1) - v_k)));
            V v_nx = V(std::ceil(((v_cw / v_B)).number()));
            V v_ny = V(std::ceil(((v_ch / v_B)).number()));
            V v_lw = maximum({V(1), round((v_B * V(0.05)))});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_gw = (V(1) + (root[L"h"_k]({v_st, v_i, V(2)}) % V(4)));
                V v_gh = (V(1) + (root[L"h"_k]({v_st, v_i, V(3)}) % V(2)));
                V v_x = ((root[L"h"_k]({v_st, v_i, V(4)}) % maximum({V(1), ((v_nx - v_gw) + V(1))})) * v_B);
                V v_y = (round(((v_ny * (V(0.2) + (V(0.6) * root[L"r"_k]({v_st, v_i, V(5)})))) - (v_gh / V(2)))) * v_B);
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                v_ctx.invoke(L"fillRect"_k, {v_x, v_y, (v_gw * v_B), (v_gh * v_B)});
                (v_ctx.at(L"fillStyle"_k) = (V(root[L"r"_k]({v_st, v_i, V(6)}) < V(0.5)) ? v_sc[L"ghostA"_k] : v_sc[L"ghostB"_k]));
                (v_ctx.at(L"globalAlpha"_k) = V(0.8));
                if(V(root[L"r"_k]({v_st, v_i, V(7)}) < V(0.5))){
                    v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_lw, (v_gh * v_B)});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {v_x, ((v_y + (v_gh * v_B)) - v_lw), (v_gw * v_B), v_lw});
                }
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            return {};
        })}
    })});
    v_fx({L"xrTapeCrease"_v, record({
        {L"name"_k, L"テープ折れ"_v},
        {L"en"_k, L"Tape Crease"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args107) mutable -> V {
            V v_ctx = args107[0];
            V v_ev = args107[1];
            V v_k = args107[2];
            V v_I = args107[3];
            V item108 = v_I;
            V v_cw = item108[L"cw"_k];
            V v_ch = item108[L"ch"_k];
            V v_S = item108[L"S"_k];
            V v_sc = item108[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_amt = V(std::pow((v_bell({v_k})).number(), (V(0.6)).number()));
            V v_a = v_amp1({v_ev});
            V v_up = V(root[L"r"_k]({v_s, V(1)}) < V(0.5));
            V v_dir = (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_y0 = (v_ch * (v_up ? v_lerp({V(0.8), V(0.2), v_k}) : v_lerp({V(0.2), V(0.8), v_k})));
            V v_hb = (((v_ch * V(0.05)) * v_a) * v_amt);
            if(V(v_hb < V(1))){
                return V{};
            }
            V v_M = V(12);
            V v_sq = V(1.8);
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_y0 - v_hb), v_cw, (V(2) * v_hb)});
            for(V v_j = V(0); V(v_j < v_M); (v_j++)){
                verifyBudget();
                V v_v = (v_j / v_M);
                V v_tri = (V(1) - V(std::abs((((V(2) * (v_v + (V(0.5) / v_M))) - V(1))).number())));
                v_ctx.invoke(L"drawImage"_k, {v_S, V(0), ((v_y0 - (v_sq * v_hb)) + (((V(2) * v_sq) * v_hb) * v_v)), v_cw, (((V(2) * v_sq) * v_hb) / v_M), (((((v_dir * v_cw) * V(0.04)) * v_a) * v_amt) * v_tri), ((v_y0 - v_hb) + ((V(2) * v_hb) * v_v)), v_cw, (((V(2) * v_hb) / v_M) + V(0.6))});
            }
            V v_lw = maximum({V(1), (v_ch * V(0.003))});
            (v_ctx.at(L"fillStyle"_k) = (v_isDark({v_sc[L"bg"_k]}) ? (L"rgba(255,255,255,"_v + string((V(0.6) * v_amt).invoke(L"toFixed"_k, {V(3)})) + L")"_v) : root[L"rgba"_k]({v_shade({v_sc}), (V(0.45) * v_amt)})));
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_y0 - (v_lw / V(2))), v_cw, v_lw});
            (v_ctx.at(L"fillStyle"_k) = (L"rgba(0,0,0,"_v + string((V(0.3) * v_amt).invoke(L"toFixed"_k, {V(3)})) + L")"_v));
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_y0 + (v_lw / V(2))), v_cw, (v_hb * V(0.5))});
            return {};
        })}
    })});
    v_fx({L"xrMoire"_v, record({
        {L"name"_k, L"モアレ"_v},
        {L"en"_k, L"Moire Rings"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(10)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args109) mutable -> V {
            V v_ctx = args109[0];
            V v_ev = args109[1];
            V v_k = args109[2];
            V v_I = args109[3];
            V item110 = v_I;
            V v_cw = item110[L"cw"_k];
            V v_ch = item110[L"ch"_k];
            V v_sc = item110[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_m = minimum({v_cw, v_ch});
            V v_g = (v_m / V(24));
            V v_e = v_ahr({v_k, V(0.25), V(0.6), v_E[L"outCubic"_k], v_E[L"inOutCubic"_k]});
            V v_al = ((V(0.2) * v_e) * v_clamp({v_ampOf({v_ev}), V(0.6), V(1.1)}));
            if(V(v_al < V(0.01))){
                return V{};
            }
            V v_R = (V(std::hypot((v_cw).number(), (v_ch).number())) * V(0.56));
            V v_n = minimum({V(60), V(std::ceil(((v_R / v_g)).number()))});
            V v_ang = ((root[L"r"_k]({v_s, V(1)}) * v_TAU) + (v_k * V(0.9)));
            V v_sep = (v_m * (V(0.03) + (V(0.1) * v_k)));
            (v_ctx.at(L"strokeStyle"_k) = root[L"rgba"_k]({v_sc[L"fg"_k], v_al}));
            (v_ctx.at(L"lineWidth"_k) = (v_g * V(0.32)));
            V sourceentry111 = list({(-V(1)), V(1)});
            for(V entry111 : sourceentry111.each()){
                verifyBudget();
                V v_sg = entry111;
                V v_cx = ((v_cw / V(2)) + ((V(std::cos((v_ang).number())) * v_sep) * v_sg));
                V v_cy = ((v_ch / V(2)) + ((V(std::sin((v_ang).number())) * v_sep) * v_sg));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(1); V(v_i <= v_n); (v_i++)){
                    verifyBudget();
                    v_ctx.invoke(L"moveTo"_k, {(v_cx + (v_i * v_g)), v_cy});
                    v_ctx.invoke(L"arc"_k, {v_cx, v_cy, (v_i * v_g), V(0), v_TAU});
                }
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_fx({L"xrPixelSparks"_v, record({
        {L"name"_k, L"画素はじけ"_v},
        {L"en"_k, L"Pixel Sparks"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"block"_v},
        {L"draw"_k, formula([=](Arguments args112) mutable -> V {
            V v_ctx = args112[0];
            V v_ev = args112[1];
            V v_k = args112[2];
            V v_I = args112[3];
            V item113 = v_I;
            V v_cw = item113[L"cw"_k];
            V v_ch = item113[L"ch"_k];
            V v_sc = item113[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_st = ((v_I[L"step"_k] * V(17)) + v_s);
            V v_q = maximum({V(2), round((minimum({v_cw, v_ch}) * V(0.016)))});
            V v_n = round(((V(54) * v_amp1({v_ev})) * V(std::pow((v_bell({v_k})).number(), (V(0.7)).number()))));
            V v_cols = v_tints({v_sc}).invoke(L"concat"_k, {list({v_sc[L"fg"_k]})});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_z = (v_q * (V(1) + (root[L"h"_k]({v_st, v_i, V(1)}) % V(3))));
                V v_x = (V(std::floor((((root[L"r"_k]({v_st, v_i, V(2)}) * v_cw) / v_q)).number())) * v_q);
                V v_y = (V(std::floor((((root[L"r"_k]({v_st, v_i, V(3)}) * v_ch) / v_q)).number())) * v_q);
                (v_ctx.at(L"fillStyle"_k) = v_cols[(root[L"h"_k]({v_st, v_i, V(4)}) % v_cols[L"length"_k])]);
                if(V(root[L"r"_k]({v_st, v_i, V(5)}) < V(0.3))){
                    v_ctx.invoke(L"fillRect"_k, {v_x, v_y, (v_z * (V(2) + (root[L"h"_k]({v_st, v_i, V(6)}) % V(4)))), v_q});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_z, v_z});
                }
            }
            return {};
        })}
    })});
    v_fx({L"xrLetterSnap"_v, record({
        {L"name"_k, L"帯スナップ"_v},
        {L"en"_k, L"Letterbox Snap"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"dur"_k, V(10)},
        {L"pre"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args114) mutable -> V {
            V v_ctx = args114[0];
            V v_ev = args114[1];
            V v_k = args114[2];
            V v_I = args114[3];
            V item115 = v_I;
            V v_cw = item115[L"cw"_k];
            V v_ch = item115[L"ch"_k];
            V v_sc = item115[L"sc"_k];
            V v_e = (V(v_k < V(0.22)) ? v_E[L"outBack"_k]({(v_k / V(0.22)), V(2.2)}) : (V(v_k > V(0.7)) ? (V(1) - v_E[L"inCubic"_k]({((v_k - V(0.7)) / V(0.3))})) : V(1)));
            V v_hb = (((v_ch * (V(v_cw >= v_ch) ? V(0.125) : V(0.075))) * v_clamp({v_ampOf({v_ev}), V(0.7), V(1.2)})) * v_e);
            if(V(v_hb < V(0.5))){
                return V{};
            }
            V v_dkst = list({v_sc[L"ink"_k], v_sc[L"fg"_k], v_sc[L"bg"_k]}).invoke(L"reduce"_k, {formula([&](Arguments args116) mutable -> V {
                V v_p = args116[0];
                V v_c = args116[1];
                return (V(root[L"lum"_k]({v_c}) < root[L"lum"_k]({v_p})) ? v_c : v_p);
            })});
            V v_col = (V(root[L"contrast"_k]({v_dkst, v_sc[L"bg"_k]}) > V(1.25)) ? v_dkst : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.2)}));
            V v_lw = maximum({V(1), (v_ch * V(0.003))});
            (v_ctx.at(L"fillStyle"_k) = v_col);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_hb});
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_ch - v_hb), v_cw, v_hb});
            (v_ctx.at(L"fillStyle"_k) = v_pop({v_sc}));
            (v_ctx.at(L"globalAlpha"_k) = v_clamp({v_e}));
            v_ctx.invoke(L"fillRect"_k, {V(0), v_hb, v_cw, v_lw});
            v_ctx.invoke(L"fillRect"_k, {V(0), ((v_ch - v_hb) - v_lw), v_cw, v_lw});
            return {};
        })}
    })});
    v_fx({L"xrBlink"_v, record({
        {L"name"_k, L"まばたき"_v},
        {L"en"_k, L"Eye Blink"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(9)},
        {L"pre"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"draw"_k, formula([=](Arguments args117) mutable -> V {
            V v_ctx = args117[0];
            V v_ev = args117[1];
            V v_k = args117[2];
            V v_I = args117[3];
            V item118 = v_I;
            V v_cw = item118[L"cw"_k];
            V v_ch = item118[L"ch"_k];
            V v_sc = item118[L"sc"_k];
            V v_b = (V(4) / V(9));
            V v_c = (V(v_k < v_b) ? v_E[L"inQuad"_k]({(v_k / v_b)}) : (V(1) - v_E[L"outQuad"_k]({((v_k - v_b) / (V(1) - v_b))})));
            if(V(v_c < V(0.003))){
                return V{};
            }
            V v_rx = ((v_cw * V(0.8)) * V(std::pow(((V(1) - v_c)).number(), (V(0.22)).number())));
            V v_ry = ((v_ch * V(0.86)) * (V(1) - v_c));
            V v_cx = (v_cw / V(2));
            V v_cy = (v_ch / V(2));
            (v_ctx.at(L"fillStyle"_k) = (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.08)) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.1)}) : v_shade({v_sc})));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {V(0), V(0), v_cw, v_ch});
            if(V(v_ry > V(0.5))){
                v_ctx.invoke(L"moveTo"_k, {(v_cx + v_rx), v_cy});
                v_ctx.invoke(L"ellipse"_k, {v_cx, v_cy, v_rx, v_ry, V(0), V(0), v_TAU});
            }
            v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
            if(V(v_ry > V(1))){
                (v_ctx.at(L"globalAlpha"_k) = v_clamp({(v_c * V(2))}));
                (v_ctx.at(L"strokeStyle"_k) = v_pop({v_sc}));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1.5), (v_ch * V(0.005))}));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {v_cx, v_cy, v_rx, v_ry, V(0), V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_fx({L"xrBorderPunch"_v, record({
        {L"name"_k, L"枠パンチ"_v},
        {L"en"_k, L"Border Punch"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1.2)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args119) mutable -> V {
            V v_ctx = args119[0];
            V v_ev = args119[1];
            V v_k = args119[2];
            V v_I = args119[3];
            V item120 = v_I;
            V v_cw = item120[L"cw"_k];
            V v_ch = item120[L"ch"_k];
            V v_S = item120[L"S"_k];
            V v_sc = item120[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_e = (V(v_k < V(0.2)) ? v_E[L"outBack"_k]({(v_k / V(0.2)), V(2)}) : (V(1) - v_E[L"inOutCubic"_k]({((v_k - V(0.2)) / V(0.8))})));
            V v_a = v_amp1({v_ev});
            V v_t = (((minimum({v_cw, v_ch}) * V(0.055)) * v_a) * v_e);
            if(V(v_t < V(0.5))){
                return V{};
            }
            V v_z = (V(1) - ((V(0.07) * v_a) * v_e));
            v_bgFill({v_ctx, v_I});
            v_drawScaled({v_ctx, v_S, v_z, (v_cw / V(2)), (v_ch / V(2)), v_cw, v_ch});
            (v_ctx.at(L"fillStyle"_k) = v_pop({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_t});
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_ch - v_t), v_cw, v_t});
            v_ctx.invoke(L"fillRect"_k, {V(0), v_t, v_t, (v_ch - (V(2) * v_t))});
            v_ctx.invoke(L"fillRect"_k, {(v_cw - v_t), v_t, v_t, (v_ch - (V(2) * v_t))});
            V v_lw = maximum({V(1), (minimum({v_cw, v_ch}) * V(0.003))});
            V v_o = (v_t * V(1.35));
            (v_ctx.at(L"globalAlpha"_k) = v_clamp({v_e}));
            (v_ctx.at(L"strokeStyle"_k) = v_sc[L"fg"_k]);
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            v_ctx.invoke(L"strokeRect"_k, {v_o, v_o, (v_cw - (V(2) * v_o)), (v_ch - (V(2) * v_o))});
            return {};
        })}
    })});
    v_fx({L"xrCornerFold"_v, record({
        {L"name"_k, L"角折れ"_v},
        {L"en"_k, L"Corner Fold"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(10)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args121) mutable -> V {
            V v_ctx = args121[0];
            V v_ev = args121[1];
            V v_k = args121[2];
            V v_I = args121[3];
            V item122 = v_I;
            V v_cw = item122[L"cw"_k];
            V v_ch = item122[L"ch"_k];
            V v_sc = item122[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_cn = (root[L"h"_k]({v_s, V(1)}) % V(4));
            V v_f = (((minimum({v_cw, v_ch}) * V(0.4)) * v_amp1({v_ev})) * v_ahr({v_k, V(0.3), V(0.62), v_E[L"outCubic"_k], v_E[L"inOutCubic"_k]}));
            if(V(v_f < V(1))){
                return V{};
            }
            v_ctx.invoke(L"setTransform"_k, {((v_cn & V(1)) ? (-V(1)) : V(1)), V(0), V(0), ((v_cn & V(2)) ? (-V(1)) : V(1)), ((v_cn & V(1)) ? v_cw : V(0)), ((v_cn & V(2)) ? v_ch : V(0))});
            V v_tri = formula([=](Arguments args123) mutable -> V {
                V v_x0 = args123[0];
                V v_y0 = args123[1];
                V v_x1 = args123[2];
                V v_y1 = args123[3];
                V v_x2 = args123[4];
                V v_y2 = args123[5];
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {v_x0, v_y0});
                v_ctx.invoke(L"lineTo"_k, {v_x1, v_y1});
                v_ctx.invoke(L"lineTo"_k, {v_x2, v_y2});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
                return {};
            });
            V v_sh = v_ctx.invoke(L"createLinearGradient"_k, {(v_f / V(2)), (v_f / V(2)), (v_f * V(0.68)), (v_f * V(0.68))});
            v_sh.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0.34)"_v});
            v_sh.invoke(L"addColorStop"_k, {V(1), L"rgba(0,0,0,0)"_v});
            (v_ctx.at(L"fillStyle"_k) = v_sh);
            v_tri({(v_f * V(1.25)), V(0), V(0), (v_f * V(1.25)), (v_f * V(1.25)), (v_f * V(1.25))});
            (v_ctx.at(L"fillStyle"_k) = v_pop({v_sc}));
            v_tri({V(0), V(0), v_f, V(0), V(0), v_f});
            (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], (v_isDark({v_sc[L"bg"_k]}) ? V(0.24) : V(0.1))}));
            v_tri({v_f, V(0), V(0), v_f, v_f, v_f});
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {(v_f / V(2)), (v_f / V(2)), v_f, v_f});
            v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0.28)"_v});
            v_g.invoke(L"addColorStop"_k, {V(0.5), L"rgba(0,0,0,0)"_v});
            v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(255,255,255,0.1)"_v});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_tri({v_f, V(0), V(0), v_f, v_f, v_f});
            (v_ctx.at(L"strokeStyle"_k) = v_sc[L"fg"_k]);
            (v_ctx.at(L"globalAlpha"_k) = V(0.6));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (minimum({v_cw, v_ch}) * V(0.003))}));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_f, V(0)});
            v_ctx.invoke(L"lineTo"_k, {V(0), v_f});
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
}
}
