// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_fxB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_fxB(V root){
    V v_E = root[L"E"_k];
    V v_PK = L"fxB"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_clamp = root[L"clamp"_k];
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
        return root[L"h"_k]({round((v_ev[L"t"_k] * V(1000))), V(9127)});
    });
    V v_ampOf = formula([=](Arguments args4) mutable -> V {
        V v_ev = args4[0];
        return v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_ev[L"amp"_k]), V(0.3), V(1.6)});
    });
    V v_ahr = formula([=](Arguments args5) mutable -> V {
        V v_k = args5[0];
        V v_a = args5[1];
        V v_b = args5[2];
        V v_inE = fallback(args5[3], v_E[L"outCubic"_k]);
        V v_outE = fallback(args5[4], v_E[L"inCubic"_k]);
        return (V(v_k < v_a) ? v_inE({(v_k / v_a)}) : (V(v_k > v_b) ? (V(1) - v_outE({((v_k - v_b) / maximum({V(0.001), (V(1) - v_b)}))})) : V(1)));
    });
    V v_hueD = formula([=](Arguments args6) mutable -> V {
        V v_a = args6[0];
        V v_b = args6[1];
        V v_d = (V(std::abs(((v_a - v_b)).number())) % V(360));
        return (V(v_d > V(180)) ? (V(360) - v_d) : v_d);
    });
    V v_lightest = formula([=](Arguments args7) mutable -> V {
        V v_list = args7[0];
        return v_list.invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}).invoke(L"reduce"_k, {formula([&](Arguments args8) mutable -> V {
            V v_a = args8[0];
            V v_b = args8[1];
            return (V(root[L"lum"_k]({v_b}) > root[L"lum"_k]({v_a})) ? v_b : v_a);
        })});
    });
    V v_darkest = formula([=](Arguments args9) mutable -> V {
        V v_list = args9[0];
        return v_list.invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}).invoke(L"reduce"_k, {formula([&](Arguments args10) mutable -> V {
            V v_a = args10[0];
            V v_b = args10[1];
            return (V(root[L"lum"_k]({v_b}) < root[L"lum"_k]({v_a})) ? v_b : v_a);
        })});
    });
    V v_vivid = formula([=](Arguments args11) mutable -> V {
        V v_sc = args11[0];
        V v_fb = fallback(args11[1], L"#4FB8FF"_v);
        V v_best = V(nullptr);
        V v_bv = V(0.18);
        V sourceentry12 = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k], v_sc[L"fg"_k]});
        for(V entry12 : sourceentry12.each()){
            verifyBudget();
            V v_c = entry12;
            if(V(!v_c)){
                continue;
            }
            V item13 = root[L"toHsl"_k]({v_c});
            V v_s = item13[1u];
            V v_l = item13[2u];
            V v_v = (v_s * (V(1) - (V(std::abs(((v_l - V(0.55))).number())) * V(1.1))));
            if(V(v_v > v_bv)){
                (v_bv = v_v);
                (v_best = v_c);
            }
        }
        return ([&](V t)->V{return bool(t) ? t : v_fb;})(v_best);
    });
    V v_huePair = formula([=](Arguments args14) mutable -> V {
        V v_sc = args14[0];
        V v_cs = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k], v_sc[L"fg"_k], v_sc[L"bg"_k]}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}).invoke(L"map"_k, {formula([&](Arguments args15) mutable -> V {
            V v_c = args15[0];
            V item16 = root[L"toHsl"_k]({v_c});
            V v_h = item16[0u];
            V v_s = item16[1u];
            V v_l = item16[2u];
            return record({{L"h"_k, v_h}, {L"v"_k, (v_s * (V(1) - (V(std::abs(((v_l - V(0.5))).number())) * V(1.2))))}});
        })}).invoke(L"sort"_k, {formula([&](Arguments args17) mutable -> V {
            V v_p = args17[0];
            V v_q = args17[1];
            return (v_q[L"v"_k] - v_p[L"v"_k]);
        })});
        if(([&](V t)->V{return bool(t) ? t : V(v_cs[V(0)][L"v"_k] < V(0.15));})(V(!v_cs[L"length"_k]))){
            return list({V(330), V(195)});
        }
        V v_B = v_cs.invoke(L"find"_k, {formula([&](Arguments args18) mutable -> V {
            V v_p = args18[0];
            return ([&](V t)->V{return bool(t) ? V(v_hueD({v_p[L"h"_k], v_cs[V(0)][L"h"_k]}) > V(50)) : t;})(V(v_p[L"v"_k] > V(0.15)));
        })});
        return list({v_cs[V(0)][L"h"_k], (v_B ? v_B[L"h"_k] : (v_cs[V(0)][L"h"_k] + V(170)))});
    });
    V v_BUF = list({});
    V v_buf = formula([=](Arguments args19) mutable -> V {
        V v_i = args19[0];
        V v_w = args19[1];
        V v_h = args19[2];
        (v_w = maximum({V(1), (v_w | V(0))}));
        (v_h = maximum({V(1), (v_h | V(0))}));
        V v_c = v_BUF[v_i];
        if(V(!v_c)){
            (v_c = makeCanvas());
            (v_BUF.at(v_i) = v_c);
        }
        if(([&](V t)->V{return bool(t) ? t : V(v_c[L"height"_k] != v_h);})(V(v_c[L"width"_k] != v_w))){
            (v_c.at(L"width"_k) = v_w);
            (v_c.at(L"height"_k) = v_h);
        }
        return v_c;
    });
    V v_cx2 = formula([=](Arguments args20) mutable -> V {
        V v_c = args20[0];
        V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
        v_x.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
        (v_x.at(L"globalAlpha"_k) = V(1));
        (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
        (v_x.at(L"filter"_k) = L"none"_v);
        (v_x.at(L"imageSmoothingEnabled"_k) = V(true));
        return v_x;
    });
    V v_greyMask = formula([=](Arguments args21) mutable -> V {
        V v_T = args21[0];
        V v_S = args21[1];
        V v_sc = args21[2];
        V v_w = args21[3];
        V v_h = args21[4];
        V v_dk = args21[5];
        V v_x = v_cx2({v_T});
        (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
        v_x.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_w, v_h});
        (v_x.at(L"globalCompositeOperation"_k) = L"difference"_v);
        (v_x.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
        v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
        (v_x.at(L"globalCompositeOperation"_k) = L"saturation"_v);
        (v_x.at(L"fillStyle"_k) = L"#808080"_v);
        v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
        if(V(!v_dk)){
            (v_x.at(L"globalCompositeOperation"_k) = L"difference"_v);
            (v_x.at(L"fillStyle"_k) = L"#ffffff"_v);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
        }
        return v_T;
    });
    V v_tintMask = formula([=](Arguments args22) mutable -> V {
        V v_T = args22[0];
        V v_M = args22[1];
        V v_col = args22[2];
        V v_dk = args22[3];
        V v_x = v_cx2({v_T});
        V v_w = v_T[L"width"_k];
        V v_h = v_T[L"height"_k];
        (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
        v_x.invoke(L"drawImage"_k, {v_M, V(0), V(0)});
        (v_x.at(L"globalCompositeOperation"_k) = (v_dk ? L"multiply"_v : L"screen"_v));
        (v_x.at(L"fillStyle"_k) = v_col);
        v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
        return v_T;
    });
    V v_drawScaled = formula([=](Arguments args23) mutable -> V {
        V v_ctx = args23[0];
        V v_img = args23[1];
        V v_s = args23[2];
        V v_cx = args23[3];
        V v_cy = args23[4];
        V v_cw = args23[5];
        V v_ch = args23[6];
        return v_ctx.invoke(L"drawImage"_k, {v_img, V(0), V(0), v_img[L"width"_k], v_img[L"height"_k], (v_cx - (v_cx * v_s)), (v_cy - (v_cy * v_s)), (v_cw * v_s), (v_ch * v_s)});
    });
    V v_fx = formula([=](Arguments args24) mutable -> V {
        V v_k = args24[0];
        V v_d = args24[1];
        return root[L"register"_k]({L"fx"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args25) mutable -> V {
                V v_ctx = args25[0];
                V v_ev = args25[1];
                V v_k2 = args25[2];
                V v_I = args25[3];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup26{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_ctx, v_ev, v_clamp({v_k2}), v_I});
                }}
                return {};
            })}
        })}), v_PK});
    });
    v_fx({L"radialChroma"_v, record({
        {L"name"_k, L"放射色収差"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"chroma"_v},
        {L"draw"_k, formula([=](Arguments args27) mutable -> V {
            V v_ctx = args27[0];
            V v_ev = args27[1];
            V v_k = args27[2];
            V v_I = args27[3];
            V item28 = v_I;
            V v_cw = item28[L"cw"_k];
            V v_ch = item28[L"ch"_k];
            V v_S = item28[L"S"_k];
            V v_sc = item28[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_s = v_evS({v_ev});
            V v_d = ((((V(0.03) + (V(0.016) * root[L"r"_k]({v_s, V(1)}))) * v_ampOf({v_ev})) * (V(0.4) + (V(0.6) * v_E[L"outQuad"_k]({v_k})))) * (V(v_k > V(0.8)) ? (V(1) - ((v_k - V(0.8)) * V(2.5))) : V(1)));
            V v_w = maximum({V(2), round((v_cw / V(3)))});
            V v_h = maximum({V(2), round((v_ch / V(3)))});
            V v_M = v_greyMask({v_buf({V(0), v_w, v_h}), v_S, v_sc, v_w, v_h, v_dk});
            V v_R = v_tintMask({v_buf({V(1), v_w, v_h}), v_M, L"#FF3020"_v, v_dk});
            V v_C = v_tintMask({v_buf({V(2), v_w, v_h}), v_M, L"#18E0FF"_v, v_dk});
            V v_cx = (v_cw / V(2));
            V v_cy = (v_ch / V(2));
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
            (v_ctx.at(L"globalAlpha"_k) = V(0.95));
            v_drawScaled({v_ctx, v_R, (V(1) + v_d), v_cx, v_cy, v_cw, v_ch});
            v_drawScaled({v_ctx, v_C, (V(1) - (v_d * V(0.7))), v_cx, v_cy, v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = V(0.45));
            v_drawScaled({v_ctx, v_R, (V(1) + (v_d * V(2.2))), v_cx, v_cy, v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"bloomFlash"_v, record({
        {L"name"_k, L"ブルーム"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"flash"_v},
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
            V v_a = (v_clamp({v_ampOf({v_ev}), V(0.5), V(1.3)}) * (V(v_k < V(0.12)) ? v_E[L"outCubic"_k]({(v_k / V(0.12))}) : V(std::pow(((V(1) - ((v_k - V(0.12)) / V(0.88)))).number(), (V(1.5)).number()))));
            if(V(v_a < V(0.02))){
                return V{};
            }
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_w1 = maximum({V(4), round((v_cw / V(6)))});
            V v_h1 = maximum({V(4), round((v_ch / V(6)))});
            V v_w2 = maximum({V(2), round((v_cw / V(24)))});
            V v_h2 = maximum({V(2), round((v_ch / V(24)))});
            V v_T1 = v_buf({V(0), v_w1, v_h1});
            V v_x1 = v_cx2({v_T1});
            (v_x1.at(L"globalCompositeOperation"_k) = L"copy"_v);
            if(v_I[L"allowFilter"_k]){
                (v_x1.at(L"filter"_k) = (L"blur("_v + string(maximum({V(1), (v_w1 / V(220))}).invoke(L"toFixed"_k, {V(1)})) + L"px)"_v));
            }
            v_x1.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_w1, v_h1});
            (v_x1.at(L"filter"_k) = L"none"_v);
            V v_T2 = v_buf({V(1), v_w2, v_h2});
            V v_x2 = v_cx2({v_T2});
            (v_x2.at(L"globalCompositeOperation"_k) = L"copy"_v);
            if(v_I[L"allowFilter"_k]){
                (v_x2.at(L"filter"_k) = L"blur(1.5px)"_v);
            }
            v_x2.invoke(L"drawImage"_k, {v_T1, V(0), V(0), v_w2, v_h2});
            (v_x2.at(L"filter"_k) = L"none"_v);
            V v_cx = (v_cw / V(2));
            V v_cy = (v_ch / V(2));
            if(v_dk){
                (v_ctx.at(L"globalCompositeOperation"_k) = L"screen"_v);
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                v_ctx.invoke(L"drawImage"_k, {v_T1, V(0), V(0), v_cw, v_ch});
                (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), (v_a * V(1.25))}));
                v_drawScaled({v_ctx, v_T2, V(1.05), v_cx, v_cy, v_cw, v_ch});
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_sc[L"fg"_k], (V(0.1) * v_a).invoke(L"toFixed"_k, {V(3)})}));
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            }else{
                (v_ctx.at(L"globalCompositeOperation"_k) = L"screen"_v);
                (v_ctx.at(L"globalAlpha"_k) = (V(0.75) * v_a));
                v_ctx.invoke(L"drawImage"_k, {v_T1, V(0), V(0), v_cw, v_ch});
                (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_a));
                v_drawScaled({v_ctx, v_T2, V(1.04), v_cx, v_cy, v_cw, v_ch});
            }
            return {};
        })}
    })});
    v_fx({L"bulge"_v, record({
        {L"name"_k, L"魚眼"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(5)},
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
            V v_pinch = V(root[L"r"_k]({v_s, V(1)}) < V(0.25));
            V v_amt = (V(v_k < V(0.3)) ? v_E[L"outCubic"_k]({(v_k / V(0.3))}) : (V(1) - v_E[L"inOutCubic"_k]({((v_k - V(0.3)) / V(0.7))})));
            V v_A = v_clamp({(((v_pinch ? (-V(0.26)) : V(0.27)) * v_clamp({v_ampOf({v_ev}), V(0.5), V(1.35)})) * v_amt), (-V(0.36)), V(0.38)});
            if(V(V(std::abs((v_A).number())) < V(0.004))){
                return V{};
            }
            V v_cx = (v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.05))));
            V v_cy = (v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(3)}) * V(0.04))));
            V v_g = formula([=](Arguments args33) mutable -> V {
                V v_u = args33[0];
                return (v_u * (V(1) - (v_A * (V(1) - (v_u * v_u)))));
            });
            V v_map = formula([=](Arguments args34) mutable -> V {
                V v_u = args34[0];
                V v_c = args34[1];
                V v_L = args34[2];
                return (v_c + (v_u * (V(v_u < V(0)) ? v_c : (v_L - v_c))));
            });
            V v_N = V(40);
            V v_T = v_buf({V(0), v_cw, v_ch});
            V v_x = v_cx2({v_T});
            v_x.invoke(L"clearRect"_k, {V(0), V(0), v_cw, v_ch});
            V v_p = V(0);
            V v_ps = V(0);
            for(V v_i = V(1); V(v_i <= v_N); (v_i++)){
                verifyBudget();
                V v_u = ((-V(1)) + ((V(2) * v_i) / v_N));
                V v_d = (V(v_i == v_N) ? v_cw : round(v_map({v_u, v_cx, v_cw})));
                V v_sx = (V(v_i == v_N) ? v_cw : v_map({v_g({v_u}), v_cx, v_cw}));
                if(([&](V t)->V{return bool(t) ? V(v_sx > v_ps) : t;})(V(v_d > v_p))){
                    v_x.invoke(L"drawImage"_k, {v_S, v_ps, V(0), (v_sx - v_ps), v_ch, v_p, V(0), (v_d - v_p), v_ch});
                }
                (v_p = v_d);
                (v_ps = v_sx);
            }
            v_ctx.invoke(L"clearRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_p = V(0));
            (v_ps = V(0));
            for(V v_i = V(1); V(v_i <= v_N); (v_i++)){
                verifyBudget();
                V v_u = ((-V(1)) + ((V(2) * v_i) / v_N));
                V v_d = (V(v_i == v_N) ? v_ch : round(v_map({v_u, v_cy, v_ch})));
                V v_sy = (V(v_i == v_N) ? v_ch : v_map({v_g({v_u}), v_cy, v_ch}));
                if(([&](V t)->V{return bool(t) ? V(v_sy > v_ps) : t;})(V(v_d > v_p))){
                    v_ctx.invoke(L"drawImage"_k, {v_T, V(0), v_ps, v_cw, (v_sy - v_ps), V(0), v_p, v_cw, (v_d - v_p)});
                }
                (v_p = v_d);
                (v_ps = v_sy);
            }
            return {};
        })}
    })});
    v_fx({L"pixelSort"_v, record({
        {L"name"_k, L"ピクセルソート"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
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
            V v_a = v_ampOf({v_ev});
            V v_s = v_evS({v_ev});
            V v_st = ((v_I[L"step"_k] * V(19)) + v_s);
            V v_up = V(root[L"r"_k]({v_s, V(1)}) < V(0.3));
            V v_xa = (v_cw * root[L"rr"_k]({V(0.02), V(0.35), v_st, V(1)}));
            V v_xb = minimum({v_cw, (v_xa + (v_cw * root[L"rr"_k]({V(0.4), V(0.7), v_st, V(2)})))});
            V v_x = round(v_xa);
            V v_i = V(0);
            while(([&](V t)->V{return bool(t) ? V(v_i < V(200)) : t;})(V(v_x < v_xb))){
                verifyBudget();
                V v_wr = maximum({V(1), round((v_cw * root[L"rr"_k]({V(0.002), V(0.009), v_st, v_i, V(3)})))});
                V v_on = ([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_st, v_i, V(4)}) < V(0.85)) : t;})(V(root[L"noise1"_k]({((v_x / v_cw) * V(9)), (v_st + V(5))}) > (-V(0.25))));
                if(v_on){
                    V v_n1 = ((root[L"noise1"_k]({((v_x / v_cw) * V(7)), (v_st + V(9))}) * V(0.5)) + V(0.5));
                    V v_n2 = ((root[L"noise1"_k]({((v_x / v_cw) * V(23)), (v_st + V(13))}) * V(0.5)) + V(0.5));
                    V v_win = (v_ch * (V(0.08) + (V(0.12) * v_n1)));
                    V v_str = (V(1) + ((V(0.5) + (V(2) * v_n2)) * v_a));
                    if(V(!v_up)){
                        V v_y0 = (v_ch * (V(0.36) + (V(0.12) * v_n2)));
                        V v_dh = minimum({(v_ch - v_y0), (v_win * v_str)});
                        v_ctx.invoke(L"drawImage"_k, {v_S, v_x, v_y0, v_wr, v_win, v_x, v_y0, v_wr, v_dh});
                    }else{
                        V v_y1 = (v_ch * (V(0.64) - (V(0.12) * v_n2)));
                        V v_dh = minimum({v_y1, (v_win * v_str)});
                        v_ctx.invoke(L"drawImage"_k, {v_S, v_x, (v_y1 - v_win), v_wr, v_win, v_x, (v_y1 - v_dh), v_wr, v_dh});
                    }
                }
                (v_x += v_wr);
                (v_i++);
            }
            return {};
        })}
    })});
    V v_ROWS = cache();
    V v_rowTile = formula([=](Arguments args37) mutable -> V {
        V v_L = args37[0];
        V v_t = v_ROWS.invoke(L"get"_k, {v_L});
        if(v_t){
            return v_t;
        }
        (v_t = makeCanvas());
        (v_t.at(L"width"_k) = V(1));
        (v_t.at(L"height"_k) = (V(2) * v_L));
        V v_x = v_t.invoke(L"getContext"_k, {L"2d"_v});
        (v_x.at(L"fillStyle"_k) = L"#000"_v);
        v_x.invoke(L"fillRect"_k, {V(0), V(0), V(1), v_L});
        v_ROWS.invoke(L"set"_k, {v_L, v_t});
        return v_t;
    });
    v_fx({L"interlace"_v, record({
        {L"name"_k, L"インターレース"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args38) mutable -> V {
            V v_ctx = args38[0];
            V v_ev = args38[1];
            V v_k = args38[2];
            V v_I = args38[3];
            V item39 = v_I;
            V v_cw = item39[L"cw"_k];
            V v_ch = item39[L"ch"_k];
            V v_S = item39[L"S"_k];
            V v_sc = item39[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_a = v_ampOf({v_ev});
            V v_st = ((v_I[L"step"_k] * V(7)) + v_evS({v_ev}));
            V v_L = maximum({V(1), round((v_ch / V(200)))});
            V v_dx = (((((V(root[L"r"_k]({v_st, V(1)}) < V(0.5)) ? V(1) : (-V(1))) * v_cw) * (V(0.012) + (V(0.02) * root[L"r"_k]({v_st, V(2)})))) * v_a) * (V(1) - (V(0.45) * v_k)));
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"drawImage"_k, {v_S, round(((-v_dx) * V(0.35))), V(0)});
            V v_T = v_buf({V(0), v_cw, v_ch});
            V v_x = v_cx2({v_T});
            v_x.invoke(L"clearRect"_k, {V(0), V(0), v_cw, v_ch});
            v_x.invoke(L"drawImage"_k, {v_S, round(v_dx), V(0)});
            (v_x.at(L"globalCompositeOperation"_k) = L"destination-in"_v);
            V v_pat = v_x.invoke(L"createPattern"_k, {v_rowTile({v_L}), L"repeat"_v});
            try{
                v_pat.invoke(L"setTransform"_k, {makeMatrix(list({V(1), V(0), V(0), V(1), V(0), ((v_I[L"step"_k] % V(2)) * v_L)}))});
            }catch(const std::exception&){
            }
            (v_x.at(L"fillStyle"_k) = v_pat);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"drawImage"_k, {v_T, V(0), V(0)});
            return {};
        })}
    })});
    v_fx({L"macroBlock"_v, record({
        {L"name"_k, L"ブロックノイズ"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"block"_v},
        {L"draw"_k, formula([=](Arguments args40) mutable -> V {
            V v_ctx = args40[0];
            V v_ev = args40[1];
            V v_k = args40[2];
            V v_I = args40[3];
            V item41 = v_I;
            V v_cw = item41[L"cw"_k];
            V v_ch = item41[L"ch"_k];
            V v_S = item41[L"S"_k];
            V v_sc = item41[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_a = v_ampOf({v_ev});
            V v_st = ((v_I[L"step"_k] * V(23)) + v_evS({v_ev}));
            V v_B = maximum({V(6), round((minimum({v_cw, v_ch}) / V(18)))});
            V v_nx = V(std::ceil(((v_cw / v_B)).number()));
            V v_ny = V(std::ceil(((v_ch / v_B)).number()));
            V v_T = v_buf({V(3), V(3), V(3)});
            V v_tx = v_cx2({v_T});
            (v_tx.at(L"globalCompositeOperation"_k) = L"copy"_v);
            V v_nC = (V(2) + (root[L"h"_k]({v_st, V(1)}) % V(3)));
            for(V v_c = V(0); V(v_c < v_nC); (v_c++)){
                verifyBudget();
                V v_gw = minimum({v_nx, (V(3) + (root[L"h"_k]({v_st, v_c, V(2)}) % V(7)))});
                V v_gh = (V(1) + (root[L"h"_k]({v_st, v_c, V(3)}) % V(3)));
                V v_i0 = V(std::floor(((root[L"r"_k]({v_st, v_c, V(4)}) * ((v_nx - v_gw) + V(1)))).number()));
                V v_j0 = round(((v_ny * (V(0.38) + (V(0.24) * root[L"r"_k]({v_st, v_c, V(5)})))) - (v_gh / V(2))));
                for(V v_j = V(0); V(v_j < v_gh); (v_j++)){
                    verifyBudget();
                    for(V v_i = V(0); V(v_i < v_gw); (v_i++)){
                        verifyBudget();
                        V v_id = ((v_i * V(16)) + v_j);
                        if(V(root[L"r"_k]({v_st, v_c, v_id, V(6)}) < V(0.12))){
                            continue;
                        }
                        V v_bx = ((v_i0 + v_i) * v_B);
                        V v_by = (v_clamp({(v_j0 + v_j), V(0), (v_ny - V(1))}) * v_B);
                        V v_bw = minimum({v_B, (v_cw - v_bx)});
                        V v_bh = minimum({v_B, (v_ch - v_by)});
                        V v_m = root[L"r"_k]({v_st, v_c, v_id, V(7)});
                        if(([&](V t)->V{return bool(t) ? t : V(v_bh < V(1));})(V(v_bw < V(1)))){
                            continue;
                        }
                        if(V(v_m < V(0.42))){
                            V v_n = (V(1) + (root[L"h"_k]({v_st, v_c, v_id, V(9)}) % V(3)));
                            v_ctx.invoke(L"drawImage"_k, {v_S, v_bx, v_by, v_bw, V(1), v_bx, v_by, v_bw, minimum({(v_ch - v_by), (v_B * v_n)})});
                        }else{
                            if(V(v_m < V(0.7))){
                                v_tx.invoke(L"drawImage"_k, {v_S, v_bx, v_by, v_bw, v_bh, V(0), V(0), V(3), V(3)});
                                (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
                                v_ctx.invoke(L"drawImage"_k, {v_T, V(0), V(0), V(3), V(3), v_bx, v_by, v_bw, v_bh});
                                (v_ctx.at(L"imageSmoothingEnabled"_k) = V(true));
                            }else{
                                if(V(v_m < V(0.9))){
                                    V v_sx = v_clamp({(v_bx + (((V(root[L"r"_k]({v_st, v_c, v_id, V(10)}) < V(0.5)) ? (-V(1)) : V(1)) * (V(1) + (root[L"h"_k]({v_st, v_c, v_id, V(12)}) % V(2)))) * v_B)), V(0), (v_cw - v_bw)});
                                    v_ctx.invoke(L"drawImage"_k, {v_S, v_sx, v_by, v_bw, v_bh, v_bx, v_by, v_bw, v_bh});
                                }else{
                                    v_ctx.invoke(L"drawImage"_k, {v_S, minimum({(v_cw - V(1)), (v_bx + (v_bw / V(2)))}), minimum({(v_ch - V(1)), (v_by + (v_bh / V(2)))}), V(1), V(1), v_bx, v_by, v_bw, v_bh});
                                }
                            }
                        }
                        if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_st, v_c, v_id, V(8)}) < (V(0.06) * v_a)) : t;})(V(v_m >= V(0.42)))){
                            (v_ctx.at(L"globalCompositeOperation"_k) = L"difference"_v);
                            (v_ctx.at(L"globalAlpha"_k) = V(0.3));
                            (v_ctx.at(L"fillStyle"_k) = (V(root[L"r"_k]({v_st, v_c, v_id, V(11)}) < V(0.5)) ? v_sc[L"ghostA"_k] : v_sc[L"ghostB"_k]));
                            v_ctx.invoke(L"fillRect"_k, {v_bx, v_by, v_bw, v_bh});
                            (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
                            (v_ctx.at(L"globalAlpha"_k) = V(1));
                        }
                    }
                }
            }
            return {};
        })}
    })});
    V v_DOT = cache();
    V v_dotTile = formula([=](Arguments args42) mutable -> V {
        V v_c = args42[0];
        V v_r = args42[1];
        V v_key = ((v_c + L"|"_v) + v_r);
        V v_t = v_DOT.invoke(L"get"_k, {v_key});
        if(v_t){
            return v_t;
        }
        (v_t = makeCanvas());
        (v_t.at(L"width"_k) = (v_t.at(L"height"_k) = v_c));
        V v_x = v_t.invoke(L"getContext"_k, {L"2d"_v});
        (v_x.at(L"fillStyle"_k) = L"#000"_v);
        v_x.invoke(L"beginPath"_k);
        for(V v_j = (-V(1)); V(v_j <= V(1)); (v_j++)){
            verifyBudget();
            for(V v_i = (-V(1)); V(v_i <= V(1)); (v_i++)){
                verifyBudget();
                v_x.invoke(L"moveTo"_k, {(((v_c / V(2)) + (v_i * v_c)) + v_r), ((v_c / V(2)) + (v_j * v_c))});
                v_x.invoke(L"arc"_k, {((v_c / V(2)) + (v_i * v_c)), ((v_c / V(2)) + (v_j * v_c)), v_r, V(0), v_TAU});
            }
        }
        v_x.invoke(L"fill"_k);
        if(V(v_DOT[L"size"_k] > V(64))){
            v_DOT.invoke(L"clear"_k);
        }
        v_DOT.invoke(L"set"_k, {v_key, v_t});
        return v_t;
    });
    v_fx({L"halftone"_v, record({
        {L"name"_k, L"網点"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(5)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"mosaic"_v},
        {L"draw"_k, formula([=](Arguments args43) mutable -> V {
            V v_ctx = args43[0];
            V v_ev = args43[1];
            V v_k = args43[2];
            V v_I = args43[3];
            V item44 = v_I;
            V v_cw = item44[L"cw"_k];
            V v_ch = item44[L"ch"_k];
            V v_sc = item44[L"sc"_k];
            V v_c = maximum({V(5), round((minimum({v_cw, v_ch}) / V(44)))});
            V v_amt = v_ahr({v_k, V(0.3), V(0.72)});
            V v_r = (round(((v_c * root[L"lerp"_k]({V(0.72), V(0.42), v_amt})) * V(4))) / V(4));
            if(V(v_r >= (v_c * V(0.71)))){
                return V{};
            }
            V v_pat = v_ctx.invoke(L"createPattern"_k, {v_dotTile({v_c, v_r}), L"repeat"_v});
            try{
                V v_q = (V(45) * v_DEG);
                v_pat.invoke(L"setTransform"_k, {makeMatrix(list({V(std::cos((v_q).number())), V(std::sin((v_q).number())), (-V(std::sin((v_q).number()))), V(std::cos((v_q).number())), (v_cw / V(2)), (v_ch / V(2))}))});
            }catch(const std::exception&){
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = L"destination-in"_v);
            (v_ctx.at(L"fillStyle"_k) = v_pat);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            if(([&](V t)->V{return bool(t) ? v_I[L"opt"_k][L"transparent"_k] : t;})(v_I[L"opt"_k])){
                return V{};
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = L"destination-over"_v);
            (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.16)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"duotone"_v, record({
        {L"name"_k, L"ダブルトーン"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"chroma"_v},
        {L"draw"_k, formula([=](Arguments args45) mutable -> V {
            V v_ctx = args45[0];
            V v_ev = args45[1];
            V v_k = args45[2];
            V v_I = args45[3];
            V item46 = v_I;
            V v_cw = item46[L"cw"_k];
            V v_ch = item46[L"ch"_k];
            V v_sc = item46[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_a = (v_clamp({v_ampOf({v_ev}), V(0.6), V(1)}) * v_ahr({v_k, V(0.12), V(0.7)}));
            if(V(v_a < V(0.02))){
                return V{};
            }
            V item47 = v_huePair({v_sc});
            V v_h1 = item47[0u];
            V v_h2 = item47[1u];
            if(V(root[L"r"_k]({v_s, V(1)}) < V(0.4))){
                ([&]()->V{
                    V item48 = list({v_h2, v_h1});
                    v_h1 = item48[0u];
                    v_h2 = item48[1u];
                return {}; }());
            }
            V v_dark = root[L"hsl"_k]({v_h1, V(0.8), V(0.15)});
            V v_light = root[L"hsl"_k]({v_h2, V(1), V(0.76)});
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"globalCompositeOperation"_k) = L"saturation"_v);
            (v_ctx.at(L"fillStyle"_k) = L"#808080"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalCompositeOperation"_k) = L"multiply"_v);
            (v_ctx.at(L"fillStyle"_k) = v_light);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalCompositeOperation"_k) = L"screen"_v);
            (v_ctx.at(L"fillStyle"_k) = v_dark);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    auto* state_v_BAYER_1 = pool->make(V{});
    (*state_v_BAYER_1) = V(nullptr);
    V v_bayerTile = formula([=](Arguments ) mutable -> V {
        if((*state_v_BAYER_1)){
            return (*state_v_BAYER_1);
        }
        V v_M = list({list({V(0)})});
        while(V(v_M[L"length"_k] < V(8))){
            verifyBudget();
            V v_n = v_M[L"length"_k];
            V v_N = list({});
            for(V v_y = V(0); V(v_y < (V(2) * v_n)); (v_y++)){
                verifyBudget();
                v_N.invoke(L"push"_k, {list({})});
                for(V v_x = V(0); V(v_x < (V(2) * v_n)); (v_x++)){
                    verifyBudget();
                    V v_v = (V(4) * v_M[(v_y % v_n)][(v_x % v_n)]);
                    v_N[v_y].invoke(L"push"_k, {(v_v + list({list({V(0), V(2)}), list({V(3), V(1)})})[(V(v_y < v_n) ? V(0) : V(1))][(V(v_x < v_n) ? V(0) : V(1))])});
                }
            }
            (v_M = v_N);
        }
        V v_c = makeCanvas();
        (v_c.at(L"width"_k) = (v_c.at(L"height"_k) = V(8)));
        V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
        for(V v_y = V(0); V(v_y < V(8)); (v_y++)){
            verifyBudget();
            for(V v_i = V(0); V(v_i < V(8)); (v_i++)){
                verifyBudget();
                V v_g = round((((v_M[v_y][v_i] + V(0.5)) / V(64)) * V(127.5)));
                (v_x.at(L"fillStyle"_k) = (L"rgb("_v + string(v_g) + L","_v + string(v_g) + L","_v + string(v_g) + L")"_v));
                v_x.invoke(L"fillRect"_k, {v_i, v_y, V(1), V(1)});
            }
        }
        ((*state_v_BAYER_1) = v_c);
        return v_c;
    });
    v_fx({L"ditherBit"_v, record({
        {L"name"_k, L"1bitディザ"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"mosaic"_v},
        {L"draw"_k, formula([=](Arguments args50) mutable -> V {
            V v_ctx = args50[0];
            V v_ev = args50[1];
            V v_k = args50[2];
            V v_I = args50[3];
            V item51 = v_I;
            V v_cw = item51[L"cw"_k];
            V v_ch = item51[L"ch"_k];
            V v_S = item51[L"S"_k];
            V v_sc = item51[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_p = maximum({V(2), (round((v_ch / V(200))) * (V(v_k < V(0.34)) ? V(2) : V(1)))});
            V v_w = V(std::ceil(((v_cw / v_p)).number()));
            V v_h = V(std::ceil(((v_ch / v_p)).number()));
            V v_T = v_buf({V(2), v_w, v_h});
            V v_x = v_cx2({v_T});
            (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
            (v_x.at(L"fillStyle"_k) = v_x.invoke(L"createPattern"_k, {v_bayerTile({}), L"repeat"_v}));
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            (v_x.at(L"globalCompositeOperation"_k) = L"lighter"_v);
            (v_x.at(L"globalAlpha"_k) = V(0.5));
            v_x.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_w, v_h});
            (v_x.at(L"globalAlpha"_k) = V(1));
            (v_x.at(L"globalCompositeOperation"_k) = L"saturation"_v);
            (v_x.at(L"fillStyle"_k) = L"#808080"_v);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            V v_T2 = v_buf({V(3), v_w, v_h});
            V v_y = v_cx2({v_T2});
            (v_y.at(L"globalCompositeOperation"_k) = L"copy"_v);
            if(v_I[L"allowFilter"_k]){
                (v_y.at(L"filter"_k) = L"contrast(60)"_v);
            }
            v_y.invoke(L"drawImage"_k, {v_T, V(0), V(0)});
            (v_y.at(L"filter"_k) = L"none"_v);
            V v_c0 = v_darkest({list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k]})});
            V v_c1 = v_lightest({list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k]})});
            (v_y.at(L"globalCompositeOperation"_k) = L"multiply"_v);
            (v_y.at(L"fillStyle"_k) = v_c1);
            v_y.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            (v_y.at(L"globalCompositeOperation"_k) = L"screen"_v);
            (v_y.at(L"fillStyle"_k) = v_c0);
            v_y.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
            v_ctx.invoke(L"drawImage"_k, {v_T2, V(0), V(0), v_w, v_h, V(0), V(0), (v_w * v_p), (v_h * v_p)});
            (v_ctx.at(L"imageSmoothingEnabled"_k) = V(true));
            return {};
        })}
    })});
    v_fx({L"rotateSnap"_v, record({
        {L"name"_k, L"傾きスナップ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(5)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"shake"_v},
        {L"draw"_k, formula([=](Arguments args52) mutable -> V {
            V v_ctx = args52[0];
            V v_ev = args52[1];
            V v_k = args52[2];
            V v_I = args52[3];
            V item53 = v_I;
            V v_cw = item53[L"cw"_k];
            V v_ch = item53[L"ch"_k];
            V v_S = item53[L"S"_k];
            V v_sc = item53[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_dir = (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_e = (V(v_k < V(0.12)) ? V(1) : (V(std::exp((((-V(4.5)) * (v_k - V(0.12)))).number())) * V(std::cos(((((v_k - V(0.12)) * V(3.141592653589793)) * V(2.4))).number()))));
            V v_th = ((((v_dir * (V(3) + (V(2) * root[L"r"_k]({v_s, V(2)})))) * v_clamp({v_ampOf({v_ev}), V(0.5), V(1.3)})) * v_e) * v_DEG);
            if(V(V(std::abs((v_th).number())) < V(0.0006))){
                return V{};
            }
            V v_c = V(std::abs((V(std::cos((v_th).number()))).number()));
            V v_sn = V(std::abs((V(std::sin((v_th).number()))).number()));
            V v_z = (maximum({(((v_cw * v_c) + (v_ch * v_sn)) / v_cw), (((v_cw * v_sn) + (v_ch * v_c)) / v_ch)}) * (V(1) + (V(0.025) * V(std::abs((v_e).number())))));
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"translate"_k, {(v_cw / V(2)), (v_ch / V(2))});
            v_ctx.invoke(L"rotate"_k, {v_th});
            v_ctx.invoke(L"scale"_k, {v_z, v_z});
            v_ctx.invoke(L"drawImage"_k, {v_S, ((-v_cw) / V(2)), ((-v_ch) / V(2))});
            if(V(v_k < V(0.12))){
                (v_ctx.at(L"globalAlpha"_k) = V(0.35));
                v_ctx.invoke(L"rotate"_k, {((-v_th) * V(0.45))});
                v_ctx.invoke(L"drawImage"_k, {v_S, ((-v_cw) / V(2)), ((-v_ch) / V(2))});
            }
            return {};
        })}
    })});
    v_fx({L"echoFrames"_v, record({
        {L"name"_k, L"残像エコー"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args54) mutable -> V {
            V v_ctx = args54[0];
            V v_ev = args54[1];
            V v_k = args54[2];
            V v_I = args54[3];
            V item55 = v_I;
            V v_cw = item55[L"cw"_k];
            V v_ch = item55[L"ch"_k];
            V v_S = item55[L"S"_k];
            V v_sc = item55[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_a = v_clamp({v_ampOf({v_ev}), V(0.5), V(1.3)});
            V v_ang = (V(root[L"r"_k]({v_s, V(1)}) < V(0.65)) ? (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(0) : V(3.141592653589793)) : (((V(root[L"r"_k]({v_s, V(3)}) < V(0.5)) ? V(0.25) : V(0.75)) * V(3.141592653589793)) + (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(0) : V(3.141592653589793))));
            V v_d = ((minimum({v_cw, v_ch}) * (V(0.02) + (V(0.035) * v_E[L"outCubic"_k]({v_k})))) * v_a);
            V v_fade = (V(v_k < V(0.1)) ? V(1) : (V(1) - v_E[L"inQuad"_k]({((v_k - V(0.1)) / V(0.9))})));
            if(V(v_fade < V(0.02))){
                return V{};
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"lighten"_v : L"darken"_v));
            for(V v_i = V(4); V(v_i >= V(1)); (v_i--)){
                verifyBudget();
                (v_ctx.at(L"globalAlpha"_k) = (v_fade * (V(0.64) - (v_i * V(0.12)))));
                v_ctx.invoke(L"drawImage"_k, {v_S, round(((V(std::cos((v_ang).number())) * v_d) * v_i)), round(((V(std::sin((v_ang).number())) * v_d) * v_i))});
            }
            return {};
        })}
    })});
    v_fx({L"kaleido"_v, record({
        {L"name"_k, L"万華鏡"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"block"_v},
        {L"draw"_k, formula([=](Arguments args56) mutable -> V {
            V v_ctx = args56[0];
            V v_ev = args56[1];
            V v_k = args56[2];
            V v_I = args56[3];
            V item57 = v_I;
            V v_cw = item57[L"cw"_k];
            V v_ch = item57[L"ch"_k];
            V v_S = item57[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_n = (V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? V(6) : V(8));
            V v_th = (v_TAU / v_n);
            V v_R = V(std::hypot((v_cw).number(), (v_ch).number()));
            V v_cx = (v_cw / V(2));
            V v_cy = (v_ch / V(2));
            V v_rot = ((root[L"r"_k]({v_s, V(2)}) * v_TAU) + ((v_k * V(0.5)) * (V(root[L"r"_k]({v_s, V(3)}) < V(0.5)) ? V(1) : (-V(1)))));
            V v_src = (V(root[L"r"_k]({v_s, V(4)}) < V(0.5)) ? V(0) : V(3.141592653589793));
            V v_z = (V(1.05) + (V(0.12) * v_k));
            (v_ctx.at(L"globalAlpha"_k) = (V(v_k > V(0.75)) ? (V(1) - (((v_k - V(0.75)) / V(0.25)) * V(0.5))) : V(1)));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
                v_ctx.invoke(L"rotate"_k, {(v_rot + (v_i * v_th))});
                if((v_i % V(2))){
                    v_ctx.invoke(L"scale"_k, {V(1), (-V(1))});
                }
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {V(0), V(0)});
                v_ctx.invoke(L"arc"_k, {V(0), V(0), v_R, (((-v_th) / V(2)) - V(0.006)), ((v_th / V(2)) + V(0.006))});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"clip"_k);
                v_ctx.invoke(L"rotate"_k, {(-v_src)});
                v_ctx.invoke(L"scale"_k, {v_z, v_z});
                v_ctx.invoke(L"drawImage"_k, {v_S, (-v_cx), (-v_cy)});
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    })});
    v_fx({L"bandInvert"_v, record({
        {L"name"_k, L"帯反転"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"invert"_v},
        {L"draw"_k, formula([=](Arguments args58) mutable -> V {
            V v_ctx = args58[0];
            V v_ev = args58[1];
            V v_k = args58[2];
            V v_I = args58[3];
            V item59 = v_I;
            V v_cw = item59[L"cw"_k];
            V v_ch = item59[L"ch"_k];
            V v_s = v_evS({v_ev});
            V v_st = ((v_I[L"step"_k] * V(13)) + v_s);
            V v_n = (V(2) + (root[L"h"_k]({v_st, V(1)}) % V(4)));
            V v_vert = V(root[L"r"_k]({v_s, V(2)}) < V(0.22));
            V v_L = (v_vert ? v_cw : v_ch);
            V v_M = (v_vert ? v_ch : v_cw);
            V v_a = v_clamp({v_ampOf({v_ev}), V(0.6), V(1.3)});
            (v_ctx.at(L"globalCompositeOperation"_k) = L"difference"_v);
            (v_ctx.at(L"fillStyle"_k) = L"#ffffff"_v);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_h = maximum({V(2), ((v_L * root[L"rr"_k]({V(0.012), V(0.12), v_st, v_i, V(3)})) * v_a)});
                V v_y = round(((v_L * root[L"rr"_k]({V(0.12), V(0.88), v_st, v_i, V(4)})) - (v_h / V(2))));
                V v_part = V(root[L"r"_k]({v_st, v_i, V(5)}) < V(0.35));
                V v_x0 = (v_part ? (v_M * root[L"rr"_k]({V(0), V(0.5), v_st, v_i, V(6)})) : V(0));
                V v_w = (v_part ? (v_M * root[L"rr"_k]({V(0.25), V(0.6), v_st, v_i, V(7)})) : v_M);
                if(v_vert){
                    v_ctx.invoke(L"fillRect"_k, {v_y, v_x0, v_h, v_w});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {v_x0, v_y, v_w, v_h});
                }
            }
            return {};
        })}
    })});
    v_fx({L"lightRays"_v, record({
        {L"name"_k, L"光芒"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args60) mutable -> V {
            V v_ctx = args60[0];
            V v_ev = args60[1];
            V v_k = args60[2];
            V v_I = args60[3];
            V item61 = v_I;
            V v_cw = item61[L"cw"_k];
            V v_ch = item61[L"ch"_k];
            V v_sc = item61[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_a = ((v_clamp({v_ampOf({v_ev}), V(0.5), V(1.2)}) * V(std::pow((v_bell({v_k})).number(), (V(0.6)).number()))) * (V(0.9) + (V(0.1) * root[L"r"_k]({v_I[L"step"_k], V(5)}))));
            if(V(v_a < V(0.02))){
                return V{};
            }
            V v_cx = (v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(1)}) * V(0.12))));
            V v_cy = (v_ch * (V(0.42) + (root[L"rs"_k]({v_s, V(2)}) * V(0.1))));
            V v_M = minimum({v_cw, v_ch});
            V v_R = (V(std::hypot((v_cw).number(), (v_ch).number())) * (V(0.4) + (V(0.6) * v_E[L"outCubic"_k]({v_k}))));
            V v_n = (V(12) + (root[L"h"_k]({v_s, V(3)}) % V(8)));
            V v_rot = ((root[L"r"_k]({v_s, V(4)}) * v_TAU) + ((v_k * V(0.22)) * (V(root[L"r"_k]({v_s, V(7)}) < V(0.5)) ? V(1) : (-V(1)))));
            V v_col = (v_dk ? root[L"mix"_k]({v_sc[L"fg"_k], L"#ffffff"_v, V(0.3)}) : root[L"mix"_k]({v_vivid({v_sc}), L"#ffffff"_v, V(0.35)}));
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, v_R});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, (V(0.55) * v_a).invoke(L"toFixed"_k, {V(3)})})});
            v_g.invoke(L"addColorStop"_k, {V(0.3), root[L"rgba"_k]({v_col, (V(0.24) * v_a).invoke(L"toFixed"_k, {V(3)})})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, V(0)})});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_an = ((v_rot + ((v_i / v_n) * v_TAU)) + (root[L"rs"_k]({v_s, v_i, V(5)}) * V(0.12)));
                V v_w = ((v_TAU / v_n) * root[L"rr"_k]({V(0.14), V(0.45), v_s, v_i, V(6)}));
                v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos(((v_an - (v_w / V(2)))).number())) * v_R)), (v_cy + (V(std::sin(((v_an - (v_w / V(2)))).number())) * v_R))});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos(((v_an + (v_w / V(2)))).number())) * v_R)), (v_cy + (V(std::sin(((v_an + (v_w / V(2)))).number())) * v_R))});
                v_ctx.invoke(L"closePath"_k);
            }
            v_ctx.invoke(L"fill"_k);
            V v_g2 = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, (v_M * V(0.3))});
            v_g2.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, (V(0.4) * v_a).invoke(L"toFixed"_k, {V(3)})})});
            v_g2.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g2);
            v_ctx.invoke(L"fillRect"_k, {(v_cx - (v_M * V(0.3))), (v_cy - (v_M * V(0.3))), (v_M * V(0.6)), (v_M * V(0.6))});
            return {};
        })}
    })});
    v_fx({L"anamorphic"_v, record({
        {L"name"_k, L"アナモフレア"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(7)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args62) mutable -> V {
            V v_ctx = args62[0];
            V v_ev = args62[1];
            V v_k = args62[2];
            V v_I = args62[3];
            V item63 = v_I;
            V v_cw = item63[L"cw"_k];
            V v_ch = item63[L"ch"_k];
            V v_sc = item63[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_a = ((v_clamp({v_ampOf({v_ev}), V(0.5), V(1.2)}) * V(std::pow((v_bell({v_k})).number(), (V(0.5)).number()))) * (V(0.88) + (V(0.12) * root[L"r"_k]({v_I[L"step"_k], V(7)}))));
            if(V(v_a < V(0.02))){
                return V{};
            }
            V v_col = v_vivid({v_sc});
            V v_M = minimum({v_cw, v_ch});
            V v_dir = (V(root[L"r"_k]({v_s, V(3)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_y = (v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(1)}) * V(0.1))));
            V v_x = ((v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.22)))) + ((((v_k - V(0.5)) * v_cw) * V(0.14)) * v_dir));
            V v_ell = formula([=](Arguments args64) mutable -> V {
                V v_sx = args64[0];
                V v_sy = args64[1];
                V v_stops = args64[2];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_y});
                v_ctx.invoke(L"scale"_k, {v_sx, v_sy});
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {V(0), V(0), V(0), V(0), V(0), V(1)});
                V sourceentry65 = v_stops;
                for(V entry65 : sourceentry65.each()){
                    verifyBudget();
                    V item66 = entry65;
                    V v_o = item66[0u];
                    V v_c = item66[1u];
                    v_g.invoke(L"addColorStop"_k, {v_o, v_c});
                }
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {V(0), V(0), V(1), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
                return {};
            });
            if(v_dk){
                (v_ctx.at(L"globalCompositeOperation"_k) = L"screen"_v);
                v_ell({(v_cw * V(0.8)), (v_M * V(0.05)), list({list({V(0), root[L"rgba"_k]({v_col, (V(0.55) * v_a).invoke(L"toFixed"_k, {V(3)})})}), list({V(0.4), root[L"rgba"_k]({v_col, (V(0.18) * v_a).invoke(L"toFixed"_k, {V(3)})})}), list({V(1), root[L"rgba"_k]({v_col, V(0)})})})});
                v_ell({(v_cw * V(0.62)), (v_M * V(0.0065)), list({list({V(0), (L"rgba(255,255,255,"_v + string((V(0.95) * v_a).invoke(L"toFixed"_k, {V(3)})) + L")"_v)}), list({V(0.5), root[L"rgba"_k]({root[L"mix"_k]({v_col, L"#ffffff"_v, V(0.5)}), (V(0.6) * v_a).invoke(L"toFixed"_k, {V(3)})})}), list({V(1), root[L"rgba"_k]({v_col, V(0)})})})});
                v_ell({(v_M * V(0.07)), (v_M * V(0.07)), list({list({V(0), (L"rgba(255,255,255,"_v + string((V(0.8) * v_a).invoke(L"toFixed"_k, {V(3)})) + L")"_v)}), list({V(1), L"rgba(255,255,255,0)"_v})})});
                for(V v_j = V(0); V(v_j < V(3)); (v_j++)){
                    verifyBudget();
                    V v_f = list({V(0.55), V(1.1), V(1.7)})[v_j];
                    V v_gx = ((v_cw / V(2)) + (((v_cw / V(2)) - v_x) * v_f));
                    V v_gy = ((v_ch / V(2)) + (((v_ch / V(2)) - v_y) * v_f));
                    V v_r = (v_M * list({V(0.03), V(0.06), V(0.02)})[v_j]);
                    (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_col, (V(0.14) * v_a).invoke(L"toFixed"_k, {V(3)})}));
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"arc"_k, {v_gx, v_gy, v_r, V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                }
            }else{
                V v_c2 = root[L"mix"_k]({v_col, L"#ffffff"_v, V(0.2)});
                (v_ctx.at(L"globalCompositeOperation"_k) = L"multiply"_v);
                v_ell({(v_cw * V(0.85)), (v_M * V(0.06)), list({list({V(0), root[L"rgba"_k]({v_c2, (V(0.7) * v_a).invoke(L"toFixed"_k, {V(3)})})}), list({V(0.45), root[L"rgba"_k]({v_c2, (V(0.25) * v_a).invoke(L"toFixed"_k, {V(3)})})}), list({V(1), root[L"rgba"_k]({v_c2, V(0)})})})});
                v_ell({(v_cw * V(0.65)), (v_M * V(0.008)), list({list({V(0), root[L"rgba"_k]({v_col, v_a.invoke(L"toFixed"_k, {V(3)})})}), list({V(0.6), root[L"rgba"_k]({v_col, (V(0.6) * v_a).invoke(L"toFixed"_k, {V(3)})})}), list({V(1), root[L"rgba"_k]({v_col, V(0)})})})});
                v_ell({(v_M * V(0.05)), (v_M * V(0.05)), list({list({V(0), root[L"rgba"_k]({v_col, (V(0.5) * v_a).invoke(L"toFixed"_k, {V(3)})})}), list({V(1), root[L"rgba"_k]({v_col, V(0)})})})});
            }
            return {};
        })}
    })});
    v_fx({L"heartbeat"_v, record({
        {L"name"_k, L"鼓動"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(10)},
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
            V v_pulse = formula([=](Arguments args69) mutable -> V {
                V v_x = args69[0];
                V v_c = args69[1];
                V v_w = args69[2];
                V v_u = ((v_x - v_c) / v_w);
                return (([&](V t)->V{return bool(t) ? t : V(v_u > V(1));})(V(v_u < V(0))) ? V(0) : (V(v_u < V(0.22)) ? v_E[L"outCubic"_k]({(v_u / V(0.22))}) : (V(1) - v_E[L"inOutCubic"_k]({((v_u - V(0.22)) / V(0.78))}))));
            });
            V v_p = (maximum({v_pulse({v_k, V(0), V(0.36)}), (V(0.8) * v_pulse({v_k, V(0.44), V(0.56)}))}) * v_clamp({v_ampOf({v_ev}), V(0.5), V(1.2)}));
            if(V(v_p < V(0.01))){
                return V{};
            }
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_M = minimum({v_cw, v_ch});
            V v_R = (V(std::hypot((v_cw).number(), (v_ch).number())) / V(2));
            v_drawScaled({v_ctx, v_S, (V(1) + (V(0.03) * v_p)), (v_cw / V(2)), (v_ch / V(2)), v_cw, v_ch});
            V v_col = (v_dk ? root[L"mix"_k]({v_vivid({v_sc}), L"#000000"_v, V(0.1)}) : root[L"mix"_k]({v_vivid({v_sc}), L"#000000"_v, V(0.25)}));
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {(v_cw / V(2)), (v_ch / V(2)), (v_M * (V(0.52) - (V(0.2) * v_p))), (v_cw / V(2)), (v_ch / V(2)), v_R});
            V v_pk = (v_dk ? V(0.55) : V(0.8));
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(0.6), root[L"rgba"_k]({v_col, ((V(0.4) * v_pk) * v_p).invoke(L"toFixed"_k, {V(3)})})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, (v_pk * v_p).invoke(L"toFixed"_k, {V(3)})})});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    auto* state_v_STATIC_2 = pool->make(V{});
    (*state_v_STATIC_2) = V(nullptr);
    V v_staticTex = formula([=](Arguments ) mutable -> V {
        if((*state_v_STATIC_2)){
            return (*state_v_STATIC_2);
        }
        V v_n = V(256);
        V v_c = makeCanvas();
        (v_c.at(L"width"_k) = (v_c.at(L"height"_k) = v_n));
        V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
        V v_id = v_x.invoke(L"createImageData"_k, {v_n, v_n});
        for(V v_y = V(0); V(v_y < v_n); (v_y++)){
            verifyBudget();
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_v = (V(std::pow((root[L"r"_k]({v_i, v_y, V(77)})).number(), (V(1.3)).number())) * V(255));
                V v_q = (((v_y * v_n) + v_i) * V(4));
                (v_id[L"data"_k].at(v_q) = (v_id[L"data"_k].at((v_q + V(1))) = (v_id[L"data"_k].at((v_q + V(2))) = v_v)));
                (v_id[L"data"_k].at((v_q + V(3))) = V(255));
            }
        }
        v_x.invoke(L"putImageData"_k, {v_id, V(0), V(0)});
        ((*state_v_STATIC_2) = v_c);
        return v_c;
    });
    v_fx({L"tvStatic"_v, record({
        {L"name"_k, L"砂嵐"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(5)},
        {L"pre"_k, V(2)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"ae"_k, L"block"_v},
        {L"draw"_k, formula([=](Arguments args71) mutable -> V {
            V v_ctx = args71[0];
            V v_ev = args71[1];
            V v_k = args71[2];
            V v_I = args71[3];
            V item72 = v_I;
            V v_cw = item72[L"cw"_k];
            V v_ch = item72[L"ch"_k];
            V v_st = ((v_I[L"step"_k] * V(3)) + v_evS({v_ev}));
            V v_b = V(0.4);
            V v_cov = ((V(v_k < v_b) ? (V(0.5) + (V(0.5) * v_E[L"outQuad"_k]({(v_k / v_b)}))) : (V(1) - v_E[L"outQuad"_k]({((v_k - v_b) / (V(1) - v_b))}))) * v_clamp({v_ampOf({v_ev}), V(0.7), V(1.1)}));
            if(V(v_cov < V(0.02))){
                return V{};
            }
            V v_N = v_staticTex({});
            V v_sz = maximum({V(1), round((v_ch / V(540)))});
            V v_pat = v_ctx.invoke(L"createPattern"_k, {v_N, L"repeat"_v});
            try{
                v_pat.invoke(L"setTransform"_k, {makeMatrix(list({(v_sz * V(2)), V(0), V(0), v_sz, (((-V(std::floor(((root[L"r"_k]({v_st, V(1)}) * V(256))).number()))) * v_sz) * V(2)), ((-V(std::floor(((root[L"r"_k]({v_st, V(2)}) * V(256))).number()))) * v_sz)}))});
            }catch(const std::exception&){
            }
            (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
            (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_cov}));
            (v_ctx.at(L"fillStyle"_k) = v_pat);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = (V(0.3) * v_cov));
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            V v_by = (((root[L"r"_k]({v_st, V(3)}) * V(1.2)) - V(0.1)) * v_ch);
            v_ctx.invoke(L"fillRect"_k, {V(0), v_by, v_cw, (v_ch * V(0.16))});
            (v_ctx.at(L"fillStyle"_k) = L"#ffffff"_v);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_cov));
            for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"fillRect"_k, {V(0), (root[L"r"_k]({v_st, v_i, V(4)}) * v_ch), v_cw, maximum({V(1), (v_ch * V(0.003))})});
            }
            return {};
        })}
    })});
    v_fx({L"dustScratches"_v, record({
        {L"name"_k, L"フィルム傷"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args73) mutable -> V {
            V v_ctx = args73[0];
            V v_ev = args73[1];
            V v_k = args73[2];
            V v_I = args73[3];
            V item74 = v_I;
            V v_cw = item74[L"cw"_k];
            V v_ch = item74[L"ch"_k];
            V v_sc = item74[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_st = ((v_I[L"step"_k] * V(31)) + v_s);
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_a = (v_ahr({v_k, V(0.08), V(0.7)}) * v_clamp({v_ampOf({v_ev}), V(0.6), V(1.2)}));
            if(V(v_a < V(0.02))){
                return V{};
            }
            V v_M = minimum({v_cw, v_ch});
            V v_lw = maximum({V(1), (v_M * V(0.0017))});
            V v_LT = L"rgba(255,253,245,"_v;
            V v_DK = L"rgba(24,16,8,"_v;
            (v_ctx.at(L"fillStyle"_k) = (((V(root[L"r"_k]({v_st, V(1)}) < V(0.5)) ? v_LT : v_DK) + ((V(0.06) * v_a) * root[L"r"_k]({v_st, V(2)})).invoke(L"toFixed"_k, {V(3)})) + L")"_v));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            V v_nS = (V(1) + (root[L"h"_k]({v_s, V(3)}) % V(3)));
            for(V v_i = V(0); V(v_i < v_nS); (v_i++)){
                verifyBudget();
                if(V(root[L"r"_k]({v_st, v_i, V(4)}) < V(0.18))){
                    continue;
                }
                V v_x = ((v_cw * (V(0.1) + (V(0.8) * root[L"r"_k]({v_s, v_i, V(5)})))) + ((root[L"rs"_k]({v_st, v_i, V(6)}) * v_M) * V(0.012)));
                V v_y0 = (V(root[L"r"_k]({v_s, v_i, V(7)}) < V(0.5)) ? (-V(2)) : ((v_ch * V(0.5)) * root[L"r"_k]({v_st, v_i, V(8)})));
                V v_y1 = (V(root[L"r"_k]({v_s, v_i, V(9)}) < V(0.5)) ? (v_ch + V(2)) : (v_y0 + (v_ch * root[L"rr"_k]({V(0.3), V(0.7), v_st, v_i, V(10)}))));
                (v_ctx.at(L"strokeStyle"_k) = (((v_dk ? v_LT : v_DK) + (V(0.55) * v_a).invoke(L"toFixed"_k, {V(3)})) + L")"_v));
                (v_ctx.at(L"lineWidth"_k) = (v_lw * root[L"rr"_k]({V(0.7), V(1.7), v_s, v_i, V(11)})));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {v_x, v_y0});
                v_ctx.invoke(L"quadraticCurveTo"_k, {(v_x + ((root[L"rs"_k]({v_st, v_i, V(12)}) * v_M) * V(0.008))), ((v_y0 + v_y1) / V(2)), (v_x + ((root[L"rs"_k]({v_s, v_i, V(13)}) * v_M) * V(0.006))), v_y1});
                v_ctx.invoke(L"stroke"_k);
            }
            V v_nD = (V(7) + (root[L"h"_k]({v_st, V(14)}) % V(9)));
            for(V v_i = V(0); V(v_i < v_nD); (v_i++)){
                verifyBudget();
                V v_x = (root[L"r"_k]({v_st, v_i, V(15)}) * v_cw);
                V v_y = (root[L"r"_k]({v_st, v_i, V(16)}) * v_ch);
                V v_r = (v_M * root[L"rr"_k]({V(0.0018), V(0.007), v_st, v_i, V(17)}));
                V v_c = (((V(root[L"r"_k]({v_st, v_i, V(18)}) < (v_dk ? V(0.7) : V(0.25))) ? v_LT : v_DK) + (root[L"rr"_k]({V(0.45), V(0.9), v_st, v_i, V(19)}) * v_a).invoke(L"toFixed"_k, {V(3)})) + L")"_v);
                if(V(root[L"r"_k]({v_st, v_i, V(20)}) < V(0.72))){
                    (v_ctx.at(L"fillStyle"_k) = v_c);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"ellipse"_k, {v_x, v_y, v_r, (v_r * root[L"rr"_k]({V(0.45), V(1), v_st, v_i, V(21)})), (root[L"r"_k]({v_st, v_i, V(22)}) * v_TAU), V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                }else{
                    V v_L = (v_M * root[L"rr"_k]({V(0.02), V(0.06), v_st, v_i, V(23)}));
                    V v_an = (root[L"r"_k]({v_st, v_i, V(24)}) * v_TAU);
                    (v_ctx.at(L"strokeStyle"_k) = v_c);
                    (v_ctx.at(L"lineWidth"_k) = (v_lw * V(0.8)));
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {v_x, v_y});
                    v_ctx.invoke(L"bezierCurveTo"_k, {((v_x + ((V(std::cos((v_an).number())) * v_L) * V(0.4))) + ((root[L"rs"_k]({v_st, v_i, V(25)}) * v_L) * V(0.4))), (v_y + ((V(std::sin((v_an).number())) * v_L) * V(0.4))), (v_x + ((V(std::cos(((v_an + V(0.8))).number())) * v_L) * V(0.8))), (v_y + ((V(std::sin(((v_an + V(0.8))).number())) * v_L) * V(0.8))), (v_x + (V(std::cos(((v_an + V(0.3))).number())) * v_L)), (v_y + (V(std::sin(((v_an + V(0.3))).number())) * v_L))});
                    v_ctx.invoke(L"stroke"_k);
                }
            }
            return {};
        })}
    })});
    V v_rrect = formula([=](Arguments args75) mutable -> V {
        V v_ctx = args75[0];
        V v_x = args75[1];
        V v_y = args75[2];
        V v_w = args75[3];
        V v_h = args75[4];
        V v_r = args75[5];
        (v_r = minimum({v_r, (v_w / V(2)), (v_h / V(2))}));
        v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), v_y, (v_x + v_w), (v_y + v_h), v_r});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), (v_y + v_h), v_x, (v_y + v_h), v_r});
        v_ctx.invoke(L"arcTo"_k, {v_x, (v_y + v_h), v_x, v_y, v_r});
        v_ctx.invoke(L"arcTo"_k, {v_x, v_y, (v_x + v_w), v_y, v_r});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    v_fx({L"filmAdvance"_v, record({
        {L"name"_k, L"フィルム送り"_v},
        {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(9)},
        {L"pre"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args76) mutable -> V {
            V v_ctx = args76[0];
            V v_ev = args76[1];
            V v_k = args76[2];
            V v_I = args76[3];
            V item77 = v_I;
            V v_cw = item77[L"cw"_k];
            V v_ch = item77[L"ch"_k];
            V v_S = item77[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_dir = (V(root[L"r"_k]({v_s, V(1)}) < V(0.7)) ? V(1) : (-V(1)));
            V v_env = v_ahr({v_k, V(0.22), V(0.78), v_E[L"inOutCubic"_k], v_E[L"inOutCubic"_k]});
            if(V(v_env < V(0.002))){
                return V{};
            }
            V v_z = (V(1) - (V(0.17) * v_env));
            V v_fw = (v_cw * v_z);
            V v_fh = (v_ch * v_z);
            V v_x0 = ((v_cw - v_fw) / V(2));
            V v_gap = maximum({V(2), (v_ch * V(0.03))});
            V v_pitch = (v_fh + v_gap);
            V v_off = ((v_E[L"inOutCubic"_k]({v_clamp({((v_k - V(0.2)) / V(0.6))})}) * v_pitch) * v_dir);
            V v_yc = (((v_ch - v_fh) / V(2)) - v_off);
            (v_ctx.at(L"fillStyle"_k) = L"#0d0b09"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            for(V v_j = (-V(2)); V(v_j <= V(2)); (v_j++)){
                verifyBudget();
                V v_y = (v_yc + (v_j * v_pitch));
                if(([&](V t)->V{return bool(t) ? t : V((v_y + v_fh) < V(0));})(V(v_y > v_ch))){
                    continue;
                }
                v_ctx.invoke(L"drawImage"_k, {v_S, v_x0, v_y, v_fw, v_fh});
            }
            if(V(v_x0 > V(3))){
                V v_hp = (v_pitch / V(4));
                V v_hw = (v_x0 * V(0.42));
                V v_hh = (v_hp * V(0.46));
                (v_ctx.at(L"fillStyle"_k) = (L"rgba(236,230,218,"_v + string((V(0.9) * v_env).invoke(L"toFixed"_k, {V(3)})) + L")"_v));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_y = ((((v_yc % v_hp) + v_hp) % v_hp) - v_hp); V(v_y < v_ch); (v_y += v_hp)){
                    verifyBudget();
                    v_rrect({v_ctx, (v_x0 * V(0.29)), (v_y + ((v_hp - v_hh) / V(2))), v_hw, v_hh, (v_hw * V(0.2))});
                    v_rrect({v_ctx, ((v_cw - (v_x0 * V(0.29))) - v_hw), (v_y + ((v_hp - v_hh) / V(2))), v_hw, v_hh, (v_hw * V(0.2))});
                }
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_fx({L"perspectiveTilt"_v, record({
        {L"name"_k, L"パース揺れ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"shake"_v},
        {L"draw"_k, formula([=](Arguments args78) mutable -> V {
            V v_ctx = args78[0];
            V v_ev = args78[1];
            V v_k = args78[2];
            V v_I = args78[3];
            V item79 = v_I;
            V v_cw = item79[L"cw"_k];
            V v_ch = item79[L"ch"_k];
            V v_S = item79[L"S"_k];
            V v_sc = item79[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_cols = V(root[L"r"_k]({v_s, V(1)}) < (V(v_cw >= v_ch) ? V(0.7) : V(0.35)));
            V v_dir = (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_e = (V(v_k < V(0.25)) ? v_E[L"outCubic"_k]({(v_k / V(0.25))}) : (V(std::cos((((((v_k - V(0.25)) / V(0.75)) * V(3.141592653589793)) * V(1.5))).number())) * V(std::exp(((((-V(2.6)) * (v_k - V(0.25))) / V(0.75))).number()))));
            V v_phi = ((((v_dir * (V(30) + (V(10) * root[L"r"_k]({v_s, V(3)})))) * v_clamp({v_ampOf({v_ev}), V(0.5), V(1.2)})) * v_e) * v_DEG);
            if(V(V(std::abs((v_phi).number())) < V(0.002))){
                return V{};
            }
            V v_L = (v_cols ? v_cw : v_ch);
            V v_Mx = (v_cols ? v_ch : v_cw);
            V v_hl = (v_L / V(2));
            V v_D = (V(1.15) * maximum({v_cw, v_ch}));
            V v_co = V(std::cos((v_phi).number()));
            V v_si = V(std::sin((v_phi).number()));
            (v_ctx.at(L"fillStyle"_k) = (v_isDark({v_sc[L"bg"_k]}) ? v_sc[L"bg"_k] : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.1)})));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            V v_N = V(48);
            V v_sw = (v_L / v_N);
            V v_pd = V(nullptr);
            for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
                verifyBudget();
                V v_u = ((-V(1)) + ((V(2) * v_i) / v_N));
                V v_p = (v_D / (v_D + ((v_u * v_hl) * v_si)));
                V v_d = (v_hl + (((v_u * v_hl) * v_co) * v_p));
                if(v_pd){
                    V v_h = ((v_Mx * (v_pd[V(1)] + v_p)) / V(2));
                    V v_x = v_pd[V(0)];
                    V v_w = ((v_d - v_pd[V(0)]) + V(0.7));
                    V v_s0 = ((v_i - V(1)) * v_sw);
                    if(v_cols){
                        v_ctx.invoke(L"drawImage"_k, {v_S, v_s0, V(0), v_sw, v_ch, v_x, ((v_ch - v_h) / V(2)), v_w, v_h});
                    }else{
                        v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_s0, v_cw, v_sw, ((v_cw - v_h) / V(2)), v_x, v_h, v_w});
                    }
                }
                (v_pd = list({v_d, v_p}));
            }
            return {};
        })}
    })});
    v_fx({L"ripple"_v, record({
        {L"name"_k, L"波紋"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(10)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args80) mutable -> V {
            V v_ctx = args80[0];
            V v_ev = args80[1];
            V v_k = args80[2];
            V v_I = args80[3];
            V item81 = v_I;
            V v_cw = item81[L"cw"_k];
            V v_ch = item81[L"ch"_k];
            V v_S = item81[L"S"_k];
            V v_sc = item81[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_cx = (v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(1)}) * V(0.1))));
            V v_cy = (v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.08))));
            V v_M = minimum({v_cw, v_ch});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_Rmax = V(std::hypot((maximum({v_cx, (v_cw - v_cx)})).number(), (maximum({v_cy, (v_ch - v_cy)})).number()));
            V v_lam = (v_M * V(0.1));
            V v_front = (((V(0.05) + (V(0.95) * v_E[L"outQuad"_k]({v_k}))) * v_Rmax) * V(1.05));
            V v_A = (((v_M * V(0.022)) * v_clamp({v_ampOf({v_ev}), V(0.5), V(1.3)})) * (V(1) - (V(0.7) * v_k)));
            V v_dr = (v_lam / V(5));
            V v_r0 = maximum({V(0), (v_front - (V(2.6) * v_lam))});
            for(V v_r = v_r0, v_n = V(0); ([&](V t)->V{return bool(t) ? V(v_n < V(40)) : t;})(V(v_r < (v_front + v_dr))); ((v_r += v_dr), (v_n++))){
                verifyBudget();
                V v_rm = (v_r + (v_dr / V(2)));
                V v_ph = ((v_front - v_rm) / v_lam);
                V v_env = (V(std::exp((((-v_ph) * V(0.8))).number())) * v_clamp({((v_ph * V(4)) + V(1))}));
                V v_disp = ((v_A * V(std::sin(((v_ph * v_TAU)).number()))) * v_env);
                if(([&](V t)->V{return bool(t) ? t : V(v_rm < V(2));})(V(V(std::abs((v_disp).number())) < V(0.3)))){
                    continue;
                }
                V v_m = v_clamp({(v_rm / maximum({V(1), (v_rm - v_disp)})), V(0.7), V(1.4)});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, ((v_r + v_dr) + V(0.6)), V(0), v_TAU});
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, maximum({V(0), (v_r - V(0.6))}), V(0), v_TAU, V(true)});
                v_ctx.invoke(L"clip"_k);
                v_ctx.invoke(L"drawImage"_k, {v_S, (v_cx - (v_cx * v_m)), (v_cy - (v_cy * v_m)), (v_cw * v_m), (v_ch * v_m)});
                v_ctx.invoke(L"restore"_k);
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_dr * V(0.9))}));
            for(V v_j = V(0); V(v_j < V(3)); (v_j++)){
                verifyBudget();
                V v_rc = (v_front - (v_lam * (v_j + V(0.25))));
                if(V(v_rc <= V(2))){
                    continue;
                }
                V v_al = ((V(0.16) * V(std::exp((((-v_j) * V(0.9))).number()))) * (V(1) - (V(0.6) * v_k)));
                (v_ctx.at(L"strokeStyle"_k) = (v_dk ? (L"rgba(255,255,255,"_v + string(v_al.invoke(L"toFixed"_k, {V(3)})) + L")"_v) : root[L"rgba"_k]({root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], V(0.4)}), v_al.invoke(L"toFixed"_k, {V(3)})})));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_rc, V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    V v_inkCol = formula([=](Arguments args82) mutable -> V {
        V v_sc = args82[0];
        return (v_isDark({v_sc[L"bg"_k]}) ? v_lightest({list({v_sc[L"fg"_k], v_sc[L"ink"_k], L"#FFFFFF"_v})}) : v_darkest({list({v_sc[L"fg"_k], v_sc[L"ink"_k], L"#111111"_v})}));
    });
    v_fx({L"focusLines"_v, record({
        {L"name"_k, L"集中線"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args83) mutable -> V {
            V v_ctx = args83[0];
            V v_ev = args83[1];
            V v_k = args83[2];
            V v_I = args83[3];
            V item84 = v_I;
            V v_cw = item84[L"cw"_k];
            V v_ch = item84[L"ch"_k];
            V v_sc = item84[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_st = ((v_I[L"step"_k] * V(5)) + v_s);
            V v_a = v_ahr({v_k, V(0.1), V(0.72)});
            if(V(v_a < V(0.02))){
                return V{};
            }
            V v_cx = ((v_cw / V(2)) + ((root[L"rs"_k]({v_s, V(1)}) * v_cw) * V(0.03)));
            V v_cy = ((v_ch / V(2)) + ((root[L"rs"_k]({v_s, V(2)}) * v_ch) * V(0.03)));
            V v_M = minimum({v_cw, v_ch});
            V v_rx = (v_cw * (V(0.4) + (V(0.06) * (V(1) - v_a))));
            V v_ry = (v_ch * (V(0.34) + (V(0.06) * (V(1) - v_a))));
            V v_R = (V(std::hypot((v_cw).number(), (v_ch).number())) * V(0.75));
            V v_n = (V(90) + (root[L"h"_k]({v_s, V(3)}) % V(50)));
            (v_ctx.at(L"fillStyle"_k) = v_inkCol({v_sc}));
            (v_ctx.at(L"globalAlpha"_k) = (V(0.85) * v_a));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_an = (((v_i + (root[L"r"_k]({v_st, v_i, V(4)}) * V(0.8))) / v_n) * v_TAU);
                V v_w = (v_M * root[L"rr"_k]({V(0.002), V(0.011), v_st, v_i, V(5)}));
                V v_tip = root[L"rr"_k]({V(1), V(1.45), v_st, v_i, V(6)});
                V v_tx = (v_cx + ((V(std::cos((v_an).number())) * v_rx) * v_tip));
                V v_ty = (v_cy + ((V(std::sin((v_an).number())) * v_ry) * v_tip));
                V v_nx = (-V(std::sin((v_an).number())));
                V v_ny = V(std::cos((v_an).number()));
                V v_ox = (v_cx + (V(std::cos((v_an).number())) * v_R));
                V v_oy = (v_cy + (V(std::sin((v_an).number())) * v_R));
                v_ctx.invoke(L"moveTo"_k, {v_tx, v_ty});
                v_ctx.invoke(L"lineTo"_k, {(v_ox + (v_nx * v_w)), (v_oy + (v_ny * v_w))});
                v_ctx.invoke(L"lineTo"_k, {(v_ox - (v_nx * v_w)), (v_oy - (v_ny * v_w))});
                v_ctx.invoke(L"closePath"_k);
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_fx({L"speedLines"_v, record({
        {L"name"_k, L"流線"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args85) mutable -> V {
            V v_ctx = args85[0];
            V v_ev = args85[1];
            V v_k = args85[2];
            V v_I = args85[3];
            V item86 = v_I;
            V v_cw = item86[L"cw"_k];
            V v_ch = item86[L"ch"_k];
            V v_sc = item86[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_a = v_ahr({v_k, V(0.12), V(0.7)});
            if(V(v_a < V(0.02))){
                return V{};
            }
            V v_vert = (V(v_cw < v_ch) ? V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) : V(root[L"r"_k]({v_s, V(1)}) < V(0.15)));
            V v_dir = (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_L = (v_vert ? v_ch : v_cw);
            V v_M = (v_vert ? v_cw : v_ch);
            V v_n = (V(22) + (root[L"h"_k]({v_s, V(3)}) % V(12)));
            V v_c1 = v_inkCol({v_sc});
            V v_c2 = v_vivid({v_sc});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_q = root[L"r"_k]({v_s, v_i, V(4)});
                if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, v_i, V(9)}) < V(0.8)) : t;})(V(V(std::abs(((v_q - V(0.5))).number())) < V(0.12)))){
                    (v_q = (V(v_q < V(0.5)) ? (V(0.38) - (root[L"r"_k]({v_s, v_i, V(10)}) * V(0.33))) : (V(0.62) + (root[L"r"_k]({v_s, v_i, V(10)}) * V(0.33)))));
                }
                V v_p = (v_q * v_M);
                V v_len = (v_L * root[L"rr"_k]({V(0.15), V(0.55), v_s, v_i, V(5)}));
                V v_th = maximum({V(1), (v_M * root[L"rr"_k]({V(0.002), V(0.008), v_s, v_i, V(6)}))});
                V v_sp = root[L"rr"_k]({V(1.3), V(2.6), v_s, v_i, V(7)});
                V v_f = ((root[L"r"_k]({v_s, v_i, V(8)}) + (v_k * v_sp)) % V(1));
                V v_head = (((-v_len) * V(0.2)) + (v_f * (v_L + (v_len * V(1.2)))));
                V v_tail = (v_head - v_len);
                V v_H = (V(v_dir > V(0)) ? v_head : (v_L - v_head));
                V v_Tl = (V(v_dir > V(0)) ? v_tail : (v_L - v_tail));
                (v_ctx.at(L"globalAlpha"_k) = (v_a * root[L"rr"_k]({V(0.4), V(0.9), v_s, v_i, V(11)})));
                (v_ctx.at(L"fillStyle"_k) = (V(root[L"r"_k]({v_s, v_i, V(12)}) < V(0.22)) ? v_c2 : v_c1));
                v_ctx.invoke(L"beginPath"_k);
                if(V(!v_vert)){
                    v_ctx.invoke(L"moveTo"_k, {v_Tl, v_p});
                    v_ctx.invoke(L"lineTo"_k, {v_H, (v_p - (v_th / V(2)))});
                    v_ctx.invoke(L"lineTo"_k, {v_H, (v_p + (v_th / V(2)))});
                }else{
                    v_ctx.invoke(L"moveTo"_k, {v_p, v_Tl});
                    v_ctx.invoke(L"lineTo"_k, {(v_p - (v_th / V(2))), v_H});
                    v_ctx.invoke(L"lineTo"_k, {(v_p + (v_th / V(2))), v_H});
                }
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_fx({L"starGlint"_v, record({
        {L"name"_k, L"キラッ"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(9)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args87) mutable -> V {
            V v_ctx = args87[0];
            V v_ev = args87[1];
            V v_k = args87[2];
            V v_I = args87[3];
            V item88 = v_I;
            V v_cw = item88[L"cw"_k];
            V v_ch = item88[L"ch"_k];
            V v_sc = item88[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_M = minimum({v_cw, v_ch});
            V v_col = v_vivid({v_sc});
            V v_n = (V(2) + (root[L"h"_k]({v_s, V(1)}) % V(3)));
            V v_port = V(v_ch > v_cw);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_t0 = ((v_i * V(0.16)) + (root[L"r"_k]({v_s, v_i, V(4)}) * V(0.06)));
                V v_u = ((v_k - v_t0) / V(0.55));
                if(([&](V t)->V{return bool(t) ? t : V(v_u >= V(1));})(V(v_u <= V(0)))){
                    continue;
                }
                V v_g = V(std::pow((V(std::sin(((V(3.141592653589793) * v_u)).number()))).number(), (V(0.8)).number()));
                V v_R = (((v_M * (V(0.1) + (V(0.07) * root[L"r"_k]({v_s, v_i, V(5)})))) * v_g) * v_clamp({v_ampOf({v_ev}), V(0.6), V(1.3)}));
                V v_x = (v_cw * (V(0.5) + (root[L"rs"_k]({v_s, v_i, V(2)}) * (v_port ? V(0.3) : V(0.34)))));
                V v_y = (v_ch * (V(0.5) + (root[L"rs"_k]({v_s, v_i, V(3)}) * (v_port ? V(0.14) : V(0.1)))));
                V v_rot = (((root[L"rs"_k]({v_s, v_i, V(6)}) * V(12)) + (v_u * V(30))) * v_DEG);
                if(V(v_R < V(0.5))){
                    continue;
                }
                V v_glow = v_ctx.invoke(L"createRadialGradient"_k, {v_x, v_y, V(0), v_x, v_y, (v_R * V(0.6))});
                v_glow.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, (V(0.55) * v_g).invoke(L"toFixed"_k, {V(3)})})});
                v_glow.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, V(0)})});
                (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"source-over"_v));
                (v_ctx.at(L"fillStyle"_k) = v_glow);
                v_ctx.invoke(L"fillRect"_k, {(v_x - v_R), (v_y - v_R), (V(2) * v_R), (V(2) * v_R)});
                v_ctx.invoke(L"beginPath"_k);
                for(V v_j = V(0); V(v_j < V(16)); (v_j++)){
                    verifyBudget();
                    V v_an = (v_rot + ((v_j * V(3.141592653589793)) / V(8)));
                    V v_rr = ((v_j % V(2)) ? (v_R * V(0.07)) : (V((v_j % V(4)) == V(0)) ? v_R : (v_R * V(0.42))));
                    if(v_j){
                        v_ctx.invoke(L"lineTo"_k, {(v_x + (V(std::cos((v_an).number())) * v_rr)), (v_y + (V(std::sin((v_an).number())) * v_rr))});
                    }else{
                        v_ctx.invoke(L"moveTo"_k, {(v_x + (V(std::cos((v_an).number())) * v_rr)), (v_y + (V(std::sin((v_an).number())) * v_rr))});
                    }
                }
                v_ctx.invoke(L"closePath"_k);
                (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
                (v_ctx.at(L"fillStyle"_k) = (v_dk ? L"#FFFFFF"_v : v_col));
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"fillStyle"_k) = L"#FFFFFF"_v);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_x, v_y, (v_R * V(0.08)), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_fx({L"colorBars"_v, record({
        {L"name"_k, L"カラーバー"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"slice"_v},
        {L"draw"_k, formula([=](Arguments args89) mutable -> V {
            V v_ctx = args89[0];
            V v_ev = args89[1];
            V v_k = args89[2];
            V v_I = args89[3];
            V item90 = v_I;
            V v_cw = item90[L"cw"_k];
            V v_ch = item90[L"ch"_k];
            V v_sc = item90[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_vert = V(root[L"r"_k]({v_s, V(1)}) < (V(v_cw >= v_ch) ? V(0.35) : V(0.15)));
            V v_dir = (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_cols = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k], v_sc[L"fg"_k]}).invoke(L"filter"_k, {formula([&](Arguments args91) mutable -> V {
                V v_c = args91[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) > V(1.35)) : t;})(v_c);
            })});
            if(V(!v_cols[L"length"_k])){
                (v_cols = list({v_inkCol({v_sc})}));
            }
            V v_L = (v_vert ? v_cw : v_ch);
            V v_M = (v_vert ? v_ch : v_cw);
            V v_n = (V(4) + (root[L"h"_k]({v_s, V(3)}) % V(4)));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_th = maximum({V(2), (v_L * root[L"rr"_k]({V(0.008), V(0.045), v_s, v_i, V(4)}))});
                V v_d = (root[L"r"_k]({v_s, v_i, V(5)}) * V(0.4));
                V v_sp = root[L"rr"_k]({V(0.9), V(1.5), v_s, v_i, V(6)});
                V v_u = v_clamp({(((v_k - v_d) / (V(1) - v_d)) * v_sp)});
                if(([&](V t)->V{return bool(t) ? t : V(v_u >= V(1));})(V(v_u <= V(0)))){
                    continue;
                }
                V v_pos = root[L"lerp"_k]({(-v_th), (v_L + v_th), v_u});
                if(V(v_dir < V(0))){
                    (v_pos = (v_L - v_pos));
                }
                V v_part = V(root[L"r"_k]({v_s, v_i, V(7)}) < V(0.4));
                V v_m0 = (v_part ? (v_M * root[L"rr"_k]({V(0), V(0.5), v_s, v_i, V(8)})) : V(0));
                V v_mw = (v_part ? (v_M * root[L"rr"_k]({V(0.3), V(0.6), v_s, v_i, V(9)})) : v_M);
                (v_ctx.at(L"globalAlpha"_k) = V(0.92));
                (v_ctx.at(L"fillStyle"_k) = v_cols[((v_i + (root[L"h"_k]({v_s, V(10)}) % v_cols[L"length"_k])) % v_cols[L"length"_k])]);
                if(v_vert){
                    v_ctx.invoke(L"fillRect"_k, {(v_pos - (v_th / V(2))), v_m0, v_th, v_mw});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {v_m0, (v_pos - (v_th / V(2))), v_mw, v_th});
                }
            }
            return {};
        })}
    })});
    v_fx({L"zoomStutter"_v, record({
        {L"name"_k, L"ズーム連打"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args92) mutable -> V {
            V v_ctx = args92[0];
            V v_ev = args92[1];
            V v_k = args92[2];
            V v_I = args92[3];
            V item93 = v_I;
            V v_cw = item93[L"cw"_k];
            V v_ch = item93[L"ch"_k];
            V v_S = item93[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_j = minimum({V(2), V(std::floor(((v_k * V(3))).number()))});
            V v_a = v_clamp({v_ampOf({v_ev}), V(0.5), V(1.3)});
            V v_z = (V(1) + (((v_j + V(1)) * (V(0.035) + (V(0.012) * root[L"r"_k]({v_s, V(1)})))) * v_a));
            v_drawScaled({v_ctx, v_S, v_z, (v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(2), v_j}) * V(0.04)))), (v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(3), v_j}) * V(0.04)))), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"negativeRing"_v, record({
        {L"name"_k, L"反転リング"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"invert"_v},
        {L"draw"_k, formula([=](Arguments args94) mutable -> V {
            V v_ctx = args94[0];
            V v_ev = args94[1];
            V v_k = args94[2];
            V v_I = args94[3];
            V item95 = v_I;
            V v_cw = item95[L"cw"_k];
            V v_ch = item95[L"ch"_k];
            V v_s = v_evS({v_ev});
            V v_M = minimum({v_cw, v_ch});
            V v_dia = V(root[L"r"_k]({v_s, V(1)}) < V(0.35));
            V v_cx = ((v_cw / V(2)) + ((root[L"rs"_k]({v_s, V(2)}) * v_cw) * V(0.05)));
            V v_cy = ((v_ch / V(2)) + ((root[L"rs"_k]({v_s, V(3)}) * v_ch) * V(0.05)));
            V v_Rm = (V(std::hypot((v_cw).number(), (v_ch).number())) * (v_dia ? V(0.75) : V(0.56)));
            V v_shape = formula([=](Arguments args96) mutable -> V {
                V v_r = args96[0];
                if(v_dia){
                    v_ctx.invoke(L"moveTo"_k, {v_cx, (v_cy - v_r)});
                    v_ctx.invoke(L"lineTo"_k, {(v_cx + v_r), v_cy});
                    v_ctx.invoke(L"lineTo"_k, {v_cx, (v_cy + v_r)});
                    v_ctx.invoke(L"lineTo"_k, {(v_cx - v_r), v_cy});
                    v_ctx.invoke(L"closePath"_k);
                }else{
                    v_ctx.invoke(L"moveTo"_k, {(v_cx + v_r), v_cy});
                    v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), v_TAU});
                }
                return {};
            });
            V v_ring = formula([=](Arguments args97) mutable -> V {
                V v_p = args97[0];
                V v_th = args97[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_p >= V(1));})(V(v_p <= V(0)))){
                    return V{};
                }
                V v_r = (v_E[L"outCubic"_k]({v_p}) * v_Rm);
                V v_r0 = maximum({V(0), (v_r - (v_th * (V(1) - (V(0.55) * v_p))))});
                v_ctx.invoke(L"beginPath"_k);
                v_shape({v_r});
                if(V(v_r0 > V(0.5))){
                    v_shape({v_r0});
                }
                v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
                return {};
            });
            (v_ctx.at(L"globalCompositeOperation"_k) = L"difference"_v);
            (v_ctx.at(L"fillStyle"_k) = L"#ffffff"_v);
            V v_a = v_clamp({v_ampOf({v_ev}), V(0.6), V(1.3)});
            v_ring({((v_k * V(1.05)) + V(0.04)), ((v_M * V(0.16)) * v_a)});
            v_ring({((v_k - V(0.22)) * V(1.35)), ((v_M * V(0.05)) * v_a)});
            return {};
        })}
    })});
    V v_invHex = formula([=](Arguments args98) mutable -> V {
        V v_h = args98[0];
        V item99 = root[L"hex"_k]({v_h});
        V v_r = item99[0u];
        V v_g = item99[1u];
        V v_b = item99[2u];
        return root[L"toHex"_k]({(V(255) - v_r), (V(255) - v_g), (V(255) - v_b)});
    });
    v_fx({L"edgeDetect"_v, record({
        {L"name"_k, L"輪郭抽出"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"invert"_v},
        {L"draw"_k, formula([=](Arguments args100) mutable -> V {
            V v_ctx = args100[0];
            V v_ev = args100[1];
            V v_k = args100[2];
            V v_I = args100[3];
            V item101 = v_I;
            V v_cw = item101[L"cw"_k];
            V v_ch = item101[L"ch"_k];
            V v_S = item101[L"S"_k];
            V v_sc = item101[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_a = v_ahr({v_k, V(0.1), V(0.72)});
            if(V(v_a < V(0.02))){
                return V{};
            }
            V v_w = maximum({V(2), round((v_cw / V(2)))});
            V v_h = maximum({V(2), round((v_ch / V(2)))});
            V v_o = maximum({V(1), round((v_h / V(320)))});
            V v_T = v_buf({V(0), v_w, v_h});
            V v_x = v_cx2({v_T});
            (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
            v_x.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_w, v_h});
            (v_x.at(L"globalCompositeOperation"_k) = L"difference"_v);
            v_x.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_cw, v_ch, v_o, v_o, v_w, v_h});
            (v_x.at(L"globalCompositeOperation"_k) = L"saturation"_v);
            (v_x.at(L"fillStyle"_k) = L"#808080"_v);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            V v_T2 = v_buf({V(1), v_w, v_h});
            V v_y = v_cx2({v_T2});
            (v_y.at(L"globalCompositeOperation"_k) = L"copy"_v);
            v_y.invoke(L"drawImage"_k, {v_T, V(0), V(0)});
            (v_y.at(L"globalCompositeOperation"_k) = L"color-burn"_v);
            (v_y.at(L"fillStyle"_k) = L"#EDEDED"_v);
            v_y.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            (v_y.at(L"globalCompositeOperation"_k) = L"lighter"_v);
            v_y.invoke(L"drawImage"_k, {v_T2, V(0), V(0)});
            v_y.invoke(L"drawImage"_k, {v_T2, V(0), V(0)});
            V v_edge = (v_dk ? root[L"mix"_k]({v_vivid({v_sc}), L"#ffffff"_v, V(0.45)}) : v_darkest({list({v_sc[L"fg"_k], v_sc[L"ink"_k], L"#111111"_v})}));
            (v_y.at(L"globalCompositeOperation"_k) = L"multiply"_v);
            (v_y.at(L"fillStyle"_k) = (v_dk ? v_edge : v_invHex({v_edge})));
            v_y.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            if(v_dk){
                (v_y.at(L"globalCompositeOperation"_k) = L"screen"_v);
                (v_y.at(L"fillStyle"_k) = root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.6)}));
                v_y.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            }else{
                (v_y.at(L"globalCompositeOperation"_k) = L"difference"_v);
                (v_y.at(L"fillStyle"_k) = L"#ffffff"_v);
                v_y.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
                (v_y.at(L"globalCompositeOperation"_k) = L"multiply"_v);
                (v_y.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                v_y.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            }
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            v_ctx.invoke(L"drawImage"_k, {v_T2, V(0), V(0), v_w, v_h, V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"shatter"_v, record({
        {L"name"_k, L"ガラス割れ"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.5)},
        {L"dur"_k, V(8)},
        {L"pre"_k, V(1)},
        {L"amp"_k, V(1)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"block"_v},
        {L"draw"_k, formula([=](Arguments args102) mutable -> V {
            V v_ctx = args102[0];
            V v_ev = args102[1];
            V v_k = args102[2];
            V v_I = args102[3];
            V item103 = v_I;
            V v_cw = item103[L"cw"_k];
            V v_ch = item103[L"ch"_k];
            V v_S = item103[L"S"_k];
            V v_sc = item103[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_M = minimum({v_cw, v_ch});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_a = v_clamp({v_ampOf({v_ev}), V(0.6), V(1.3)});
            V v_px = (v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(1)}) * V(0.15))));
            V v_py = (v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.12))));
            V v_n = (V(9) + (root[L"h"_k]({v_s, V(3)}) % V(4)));
            V v_radii = list({V(0), (v_M * root[L"rr"_k]({V(0.1), V(0.17), v_s, V(4)})), (v_M * root[L"rr"_k]({V(0.32), V(0.45), v_s, V(5)})), (V(std::hypot((v_cw).number(), (v_ch).number())) * V(1.1))});
            V v_ang = list({});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_ang.invoke(L"push"_k, {(((v_i + (root[L"rs"_k]({v_s, v_i, V(6)}) * V(0.35))) / v_n) * v_TAU)});
            }
            V v_V = formula([=](Arguments args104) mutable -> V {
                V v_i = args104[0];
                V v_j = args104[1];
                if(V(!v_j)){
                    return list({v_px, v_py});
                }
                V v_q = (v_ang[(v_i % v_n)] + (root[L"rs"_k]({v_s, (v_i % v_n), v_j, V(7)}) * V(0.12)));
                V v_r = (v_radii[v_j] * (V(v_j < V(3)) ? (V(1) + (root[L"rs"_k]({v_s, (v_i % v_n), v_j, V(8)}) * V(0.18))) : V(1)));
                return list({(v_px + (V(std::cos((v_q).number())) * v_r)), (v_py + (V(std::sin((v_q).number())) * v_r))});
            });
            V v_b = (V(1) / V(8));
            V v_u = ((v_k - v_b) / (V(1) - v_b));
            V v_sep = (V(v_u <= V(0)) ? V(0) : (V(v_u < V(0.28)) ? v_E[L"outCubic"_k]({(v_u / V(0.28))}) : (V(1) - v_E[L"inOutCubic"_k]({((v_u - V(0.28)) / V(0.72))}))));
            V v_crack = (V(v_u <= V(0)) ? V(1) : maximum({V(0), (V(1) - (v_u * V(1.4)))}));
            V v_shards = list({});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                for(V v_j = V(0); V(v_j < V(3)); (v_j++)){
                    verifyBudget();
                    V v_pts = (v_j ? list({v_V({v_i, v_j}), v_V({(v_i + V(1)), v_j}), v_V({(v_i + V(1)), (v_j + V(1))}), v_V({v_i, (v_j + V(1))})}) : list({v_V({v_i, V(0)}), v_V({v_i, V(1)}), v_V({(v_i + V(1)), V(1)})}));
                    V v_cxm = (v_pts.invoke(L"reduce"_k, {formula([&](Arguments args105) mutable -> V {
                        V v_t = args105[0];
                        V v_p = args105[1];
                        return (v_t + v_p[V(0)]);
                    }), V(0)}) / v_pts[L"length"_k]);
                    V v_cym = (v_pts.invoke(L"reduce"_k, {formula([&](Arguments args106) mutable -> V {
                        V v_t = args106[0];
                        V v_p = args106[1];
                        return (v_t + v_p[V(1)]);
                    }), V(0)}) / v_pts[L"length"_k]);
                    V v_dx = (v_cxm - v_px);
                    V v_dy = (v_cym - v_py);
                    V v_dl = ([&](V t)->V{return bool(t) ? t : V(1);})(V(std::hypot((v_dx).number(), (v_dy).number())));
                    V v_d = ((((v_sep * v_M) * (v_dk ? V(0.04) : V(0.028))) * v_a) * ((V(0.5) + (V(0.3) * v_j)) + (V(0.5) * root[L"r"_k]({v_s, v_i, v_j, V(9)}))));
                    v_shards.invoke(L"push"_k, {record({{L"pts"_k, v_pts}, {L"cxm"_k, v_cxm}, {L"cym"_k, v_cym}, {L"ox"_k, ((v_dx / v_dl) * v_d)}, {L"oy"_k, ((v_dy / v_dl) * v_d)}, {L"rot"_k, (((v_sep * root[L"rs"_k]({v_s, v_i, v_j, V(10)})) * V(4)) * v_DEG)}})});
                }
            }
            if(V(v_sep > V(0.002))){
                (v_ctx.at(L"fillStyle"_k) = (v_dk ? L"#000000"_v : root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.55)})));
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
                V sourceentry107 = v_shards;
                for(V entry107 : sourceentry107.each()){
                    verifyBudget();
                    V v_sh = entry107;
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {(v_sh[L"cxm"_k] + v_sh[L"ox"_k]), (v_sh[L"cym"_k] + v_sh[L"oy"_k])});
                    v_ctx.invoke(L"rotate"_k, {v_sh[L"rot"_k]});
                    v_ctx.invoke(L"translate"_k, {(-v_sh[L"cxm"_k]), (-v_sh[L"cym"_k])});
                    v_ctx.invoke(L"beginPath"_k);
                    v_sh[L"pts"_k].invoke(L"forEach"_k, {formula([&](Arguments args108) mutable -> V {
                        V v_p = args108[0];
                        V v_i = args108[1];
                        return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
                    })});
                    v_ctx.invoke(L"closePath"_k);
                    v_ctx.invoke(L"clip"_k);
                    v_ctx.invoke(L"drawImage"_k, {v_S, V(0), V(0)});
                    v_ctx.invoke(L"restore"_k);
                }
            }
            V v_la = maximum({v_crack, (v_sep * V(0.6))});
            if(V(v_la > V(0.02))){
                (v_ctx.at(L"strokeStyle"_k) = (v_dk ? (L"rgba(255,255,255,"_v + string((V(0.75) * v_la).invoke(L"toFixed"_k, {V(3)})) + L")"_v) : root[L"rgba"_k]({v_darkest({list({v_sc[L"fg"_k], v_sc[L"ink"_k]})}), (V(0.6) * v_la).invoke(L"toFixed"_k, {V(3)})})));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_M * V(0.0022))}));
                (v_ctx.at(L"lineJoin"_k) = L"round"_v);
                v_ctx.invoke(L"beginPath"_k);
                V sourceentry109 = v_shards;
                for(V entry109 : sourceentry109.each()){
                    verifyBudget();
                    V v_sh = entry109;
                    V v_c = V(std::cos((v_sh[L"rot"_k]).number()));
                    V v_si = V(std::sin((v_sh[L"rot"_k]).number()));
                    v_sh[L"pts"_k].invoke(L"forEach"_k, {formula([&](Arguments args110) mutable -> V {
                        V v_p = args110[0];
                        V v_i = args110[1];
                        V v_X = (((v_sh[L"cxm"_k] + v_sh[L"ox"_k]) + ((v_p[V(0)] - v_sh[L"cxm"_k]) * v_c)) - ((v_p[V(1)] - v_sh[L"cym"_k]) * v_si));
                        V v_Y = (((v_sh[L"cym"_k] + v_sh[L"oy"_k]) + ((v_p[V(0)] - v_sh[L"cxm"_k]) * v_si)) + ((v_p[V(1)] - v_sh[L"cym"_k]) * v_c));
                        if(v_i){
                            v_ctx.invoke(L"lineTo"_k, {v_X, v_Y});
                        }else{
                            v_ctx.invoke(L"moveTo"_k, {v_X, v_Y});
                        }
                        return {};
                    })});
                    v_ctx.invoke(L"closePath"_k);
                }
                v_ctx.invoke(L"stroke"_k);
            }
            if(V(v_k < (v_b * V(1.5)))){
                V v_f = (V(1) - (v_k / (v_b * V(1.5))));
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_px, v_py, V(0), v_px, v_py, (v_M * V(0.25))});
                v_g.invoke(L"addColorStop"_k, {V(0), (L"rgba(255,255,255,"_v + string((V(0.85) * v_f).invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
                v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(255,255,255,0)"_v});
                (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"source-over"_v));
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {(v_px - (v_M * V(0.25))), (v_py - (v_M * V(0.25))), (v_M * V(0.5)), (v_M * V(0.5))});
            }
            return {};
        })}
    })});
    v_fx({L"defocus"_v, record({
        {L"name"_k, L"ピンぼけ"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(8)},
        {L"pre"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args111) mutable -> V {
            V v_ctx = args111[0];
            V v_ev = args111[1];
            V v_k = args111[2];
            V v_I = args111[3];
            V item112 = v_I;
            V v_cw = item112[L"cw"_k];
            V v_ch = item112[L"ch"_k];
            V v_S = item112[L"S"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_amt = ((V(v_k < V(0.5)) ? v_E[L"inOutCubic"_k]({(v_k / V(0.5))}) : (V(1) - v_E[L"inOutCubic"_k]({((v_k - V(0.5)) / V(0.5))}))) * v_clamp({v_ampOf({v_ev}), V(0.6), V(1.2)}));
            if(V(v_amt < V(0.01))){
                return V{};
            }
            V v_w = maximum({V(2), V(std::ceil(((v_cw / V(4))).number()))});
            V v_h = maximum({V(2), V(std::ceil(((v_ch / V(4))).number()))});
            V v_T = v_buf({V(0), v_w, v_h});
            V v_x = v_cx2({v_T});
            (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
            if(v_I[L"allowFilter"_k]){
                (v_x.at(L"filter"_k) = (L"blur("_v + string(((v_amt * v_h) / V(55)).invoke(L"toFixed"_k, {V(2)})) + L"px)"_v));
                v_x.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_w, v_h});
                (v_x.at(L"filter"_k) = L"none"_v);
            }else{
                V v_w2 = maximum({V(2), V(std::ceil(((v_w / (V(1) + (V(3) * v_amt)))).number()))});
                V v_h2 = maximum({V(2), V(std::ceil(((v_h / (V(1) + (V(3) * v_amt)))).number()))});
                V v_T2 = v_buf({V(1), v_w2, v_h2});
                V v_y = v_cx2({v_T2});
                (v_y.at(L"globalCompositeOperation"_k) = L"copy"_v);
                v_y.invoke(L"drawImage"_k, {v_S, V(0), V(0), v_w2, v_h2});
                v_x.invoke(L"drawImage"_k, {v_T2, V(0), V(0), v_w, v_h});
            }
            (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), (v_amt * V(1.8))}));
            v_drawScaled({v_ctx, v_T, (V(1) + (V(0.025) * v_amt)), (v_cw / V(2)), (v_ch / V(2)), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"snapshot"_v, record({
        {L"name"_k, L"シャッター"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"dur"_k, V(10)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args113) mutable -> V {
            V v_ctx = args113[0];
            V v_ev = args113[1];
            V v_k = args113[2];
            V v_I = args113[3];
            V item114 = v_I;
            V v_cw = item114[L"cw"_k];
            V v_ch = item114[L"ch"_k];
            V v_S = item114[L"S"_k];
            V v_sc = item114[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_M = minimum({v_cw, v_ch});
            V v_env = (V(v_k < V(0.16)) ? v_E[L"outBack"_k]({(v_k / V(0.16)), V(1.4)}) : (V(v_k > V(0.8)) ? (V(1) - v_E[L"inOutCubic"_k]({((v_k - V(0.8)) / V(0.2))})) : V(1)));
            if(V(v_env > V(0.002))){
                V v_z = (V(1) - (V(0.15) * v_env));
                V v_rot = ((((V(root[L"r"_k]({v_s, V(1)}) < V(0.5)) ? (-V(1)) : V(1)) * (V(2) + (V(2.5) * root[L"r"_k]({v_s, V(2)})))) * v_env) * v_DEG);
                V v_bw = ((v_M * V(0.024)) * v_clamp({v_env, V(0), V(1)}));
                V v_fw = (v_cw * v_z);
                V v_fh = (v_ch * v_z);
                V v_bb = (v_bw * V(3.2));
                (v_ctx.at(L"globalAlpha"_k) = v_clamp({(v_env * V(1.2))}));
                (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (v_isDark({v_sc[L"bg"_k]}) ? V(0.5) : V(0.45))}));
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                v_ctx.invoke(L"translate"_k, {(v_cw / V(2)), (v_ch / V(2))});
                v_ctx.invoke(L"rotate"_k, {v_rot});
                (v_ctx.at(L"fillStyle"_k) = (L"rgba(0,0,0,"_v + string((V(0.3) * v_env).invoke(L"toFixed"_k, {V(3)})) + L")"_v));
                v_ctx.invoke(L"fillRect"_k, {((((-v_fw) / V(2)) - v_bw) + (v_M * V(0.012))), ((((-v_fh) / V(2)) - v_bw) + (v_M * V(0.02))), (v_fw + (V(2) * v_bw)), ((v_fh + v_bw) + v_bb)});
                (v_ctx.at(L"fillStyle"_k) = L"#F7F5F0"_v);
                v_ctx.invoke(L"fillRect"_k, {(((-v_fw) / V(2)) - v_bw), (((-v_fh) / V(2)) - v_bw), (v_fw + (V(2) * v_bw)), ((v_fh + v_bw) + v_bb)});
                v_ctx.invoke(L"drawImage"_k, {v_S, ((-v_fw) / V(2)), ((-v_fh) / V(2)), v_fw, v_fh});
                v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
            }
            if(V(v_k < V(0.22))){
                (v_ctx.at(L"fillStyle"_k) = (L"rgba(255,255,255,"_v + string((V(0.9) * (V(1) - (v_k / V(0.22)))).invoke(L"toFixed"_k, {V(3)})) + L")"_v));
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            }
            return {};
        })}
    })});
    v_fx({L"squash"_v, record({
        {L"name"_k, L"伸縮"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(6)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args115) mutable -> V {
            V v_ctx = args115[0];
            V v_ev = args115[1];
            V v_k = args115[2];
            V v_I = args115[3];
            V item116 = v_I;
            V v_cw = item116[L"cw"_k];
            V v_ch = item116[L"ch"_k];
            V v_S = item116[L"S"_k];
            V v_sc = item116[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_hor = V(root[L"r"_k]({v_s, V(1)}) < V(0.6));
            V v_e = ((V(std::cos((((v_k * V(3.141592653589793)) * V(2.5))).number())) * V(std::exp((((-V(1.8)) * v_k)).number()))) * (V(1) - V(std::pow((v_k).number(), (V(6)).number()))));
            V v_a = ((V(0.17) * v_clamp({v_ampOf({v_ev}), V(0.5), V(1.3)})) * v_e);
            if(V(V(std::abs((v_a).number())) < V(0.002))){
                return V{};
            }
            V v_sx = (v_hor ? (V(1) + v_a) : (V(1) - (v_a * V(0.6))));
            V v_sy = (v_hor ? (V(1) - (v_a * V(0.6))) : (V(1) + v_a));
            (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"drawImage"_k, {v_S, ((v_cw / V(2)) - ((v_cw * v_sx) / V(2))), ((v_ch / V(2)) - ((v_ch * v_sy) / V(2))), (v_cw * v_sx), (v_ch * v_sy)});
            return {};
        })}
    })});
    v_fx({L"scanBar"_v, record({
        {L"name"_k, L"スキャン"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args117) mutable -> V {
            V v_ctx = args117[0];
            V v_ev = args117[1];
            V v_k = args117[2];
            V v_I = args117[3];
            V item118 = v_I;
            V v_cw = item118[L"cw"_k];
            V v_ch = item118[L"ch"_k];
            V v_S = item118[L"S"_k];
            V v_sc = item118[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_down = V(root[L"r"_k]({v_s, V(1)}) < V(0.7));
            V v_st = ((v_I[L"step"_k] * V(3)) + v_s);
            V v_bh = (v_ch * V(0.05));
            V v_yy = ((-v_bh) + (v_k * (v_ch + (V(2) * v_bh))));
            V v_y = (v_down ? v_yy : (v_ch - v_yy));
            V v_y0 = (v_down ? maximum({V(0), v_y}) : V(0));
            V v_y1 = (v_down ? v_ch : minimum({v_ch, v_y}));
            if(V(v_y1 > v_y0)){
                (v_ctx.at(L"fillStyle"_k) = (v_dk ? L"rgba(0,0,0,0.6)"_v : root[L"rgba"_k]({v_sc[L"bg"_k], V(0.7)})));
                v_ctx.invoke(L"fillRect"_k, {V(0), v_y0, v_cw, (v_y1 - v_y0)});
            }
            V v_band = (v_ch * V(0.035));
            V v_sy = v_clamp({(v_down ? (v_y - v_band) : v_y), V(0), (v_ch - V(1))});
            V v_sh = minimum({v_band, (v_ch - v_sy)});
            if(V(v_sh > V(1))){
                for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                    verifyBudget();
                    V v_hh = (v_sh / V(3));
                    V v_yy2 = (v_sy + (v_i * v_hh));
                    v_ctx.invoke(L"drawImage"_k, {v_S, V(0), v_yy2, v_cw, v_hh, ((root[L"rs"_k]({v_st, v_i, V(2)}) * v_cw) * V(0.012)), v_yy2, v_cw, v_hh});
                }
            }
            V v_col = (v_dk ? root[L"mix"_k]({v_vivid({v_sc}), L"#ffffff"_v, V(0.4)}) : v_vivid({v_sc}));
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_y - v_bh), V(0), (v_y + v_bh)});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_col, (v_dk ? V(0.5) : V(0.35))})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, V(0)})});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_dk ? L"screen"_v : L"multiply"_v));
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_y - v_bh), v_cw, (v_bh * V(2))});
            (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            (v_ctx.at(L"fillStyle"_k) = (v_dk ? L"#FFFFFF"_v : v_col));
            (v_ctx.at(L"globalAlpha"_k) = V(0.9));
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_y - maximum({V(1), (v_ch * V(0.0015))})), v_cw, maximum({V(2), (v_ch * V(0.003))})});
            return {};
        })}
    })});
    v_fx({L"loopScroll"_v, record({
        {L"name"_k, L"横ループ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(6)},
        {L"pre"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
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
            V v_s = v_evS({v_ev});
            V v_vert = (V(v_cw < v_ch) ? V(root[L"r"_k]({v_s, V(1)}) < V(0.6)) : V(root[L"r"_k]({v_s, V(1)}) < V(0.2)));
            V v_dir = (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_L = (v_vert ? v_ch : v_cw);
            V v_q = v_E[L"inOutCubic"_k]({v_k});
            V v_o = (((((v_q * v_L) * v_dir) % v_L) + v_L) % v_L);
            V v_v = (V(v_k < V(0.5)) ? ((V(12) * v_k) * v_k) : ((V(12) * (V(1) - v_k)) * (V(1) - v_k)));
            V v_blur = (((v_L * V(0.05)) * v_v) / V(3));
            V v_wrap = formula([=](Arguments args121) mutable -> V {
                V v_c = args121[0];
                V v_img = args121[1];
                V v_off = args121[2];
                V v_W = args121[3];
                V v_H = args121[4];
                if(v_vert){
                    v_c.invoke(L"drawImage"_k, {v_img, V(0), (v_off - v_H), v_W, v_H});
                    v_c.invoke(L"drawImage"_k, {v_img, V(0), v_off, v_W, v_H});
                }else{
                    v_c.invoke(L"drawImage"_k, {v_img, (v_off - v_W), V(0), v_W, v_H});
                    v_c.invoke(L"drawImage"_k, {v_img, v_off, V(0), v_W, v_H});
                }
                return {};
            });
            if(V(v_blur < V(2))){
                v_wrap({v_ctx, v_S, v_o, v_cw, v_ch});
                return V{};
            }
            V v_w = maximum({V(2), round((v_cw / V(2)))});
            V v_h = maximum({V(2), round((v_ch / V(2)))});
            V v_T = v_buf({V(0), v_w, v_h});
            V v_x = v_cx2({v_T});
            (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
            (v_x.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_w, v_h});
            (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            v_wrap({v_x, v_S, (v_o / V(2)), v_w, v_h});
            V v_T2 = v_buf({V(1), v_w, v_h});
            V v_y = v_cx2({v_T2});
            (v_y.at(L"globalCompositeOperation"_k) = L"copy"_v);
            v_y.invoke(L"drawImage"_k, {v_T, V(0), V(0)});
            (v_y.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            V v_n = V(6);
            for(V v_i = V(1); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_d = (((((v_i / (v_n - V(1))) - V(0.5)) * v_blur) / V(2)) * v_dir);
                (v_y.at(L"globalAlpha"_k) = (V(1) / (v_i + V(1))));
                if(v_vert){
                    v_y.invoke(L"drawImage"_k, {v_T, V(0), v_d});
                    v_y.invoke(L"drawImage"_k, {v_T, V(0), (v_d - (sign(([&](V t)->V{return bool(t) ? t : V(1);})(v_d)) * v_h))});
                }else{
                    v_y.invoke(L"drawImage"_k, {v_T, v_d, V(0)});
                    v_y.invoke(L"drawImage"_k, {v_T, (v_d - (sign(([&](V t)->V{return bool(t) ? t : V(1);})(v_d)) * v_w)), V(0)});
                }
            }
            v_ctx.invoke(L"drawImage"_k, {v_T2, V(0), V(0), v_w, v_h, V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
}
}
