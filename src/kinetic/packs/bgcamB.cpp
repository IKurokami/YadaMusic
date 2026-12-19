// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_bgcamB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_bgcamB(V root){
    V v_E = root[L"E"_k];
    V v_PK = L"bgcamB"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_k = args1[1];
        V v_d = args1[2];
        return root[L"register"_k]({v_g, v_k, v_d, v_PK});
    });
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_isDark = formula([=](Arguments args2) mutable -> V {
        V v_c = args2[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_layC = formula([=](Arguments args3) mutable -> V {
        V v_sc = args3[0];
        V v_k = args3[1];
        return root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], v_k});
    });
    V v_tintC = formula([=](Arguments args4) mutable -> V {
        V v_sc = args4[0];
        V v_k = args4[1];
        return root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], v_k});
    });
    V v_Umin = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return minimum({v_env[L"W"_k], v_env[L"H"_k]});
    });
    V v_bs = formula([=](Arguments args6) mutable -> V {
        V v_rng = args6[0];
        return v_rng.invoke(L"int"_k, {V(1), V(1000000000)});
    });
    V v_wrap = formula([=](Arguments args7) mutable -> V {
        V v_v = args7[0];
        V v_m = args7[1];
        return (((v_v % v_m) + v_m) % v_m);
    });
    V v_fract = formula([=](Arguments args8) mutable -> V {
        V v_v = args8[0];
        return (v_v - V(std::floor((v_v).number())));
    });
    V v_hues = formula([=](Arguments args9) mutable -> V {
        V v_sc = args9[0];
        V v_out = list({});
        V sourceentry10 = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k], v_sc[L"fg"_k]});
        for(V entry10 : sourceentry10.each()){
            verifyBudget();
            V v_c = entry10;
            if(([&](V t)->V{return bool(t) ? t : V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) < V(1.25));})(V(!v_c))){
                continue;
            }
            V v_k = v_c.invoke(L"toLowerCase"_k);
            if(V(!v_out.invoke(L"some"_k, {formula([&](Arguments args11) mutable -> V {
                V v_o = args11[0];
                return V(v_o.invoke(L"toLowerCase"_k) == v_k);
            })}))){
                v_out.invoke(L"push"_k, {v_c});
            }
        }
        return (v_out[L"length"_k] ? v_out : list({v_sc[L"fg"_k]}));
    });
    V v_glowOf = formula([=](Arguments args12) mutable -> V {
        V v_sc = args12[0];
        V v_L = root[L"lum"_k]({v_sc[L"bg"_k]});
        V sourceentry13 = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k], v_sc[L"fg"_k]});
        for(V entry13 : sourceentry13.each()){
            verifyBudget();
            V v_c = entry13;
            if(([&](V t)->V{return bool(t) ? V(root[L"lum"_k]({v_c}) > (v_L + V(0.25))) : t;})(v_c)){
                return v_c;
            }
        }
        return v_sc[L"fg"_k];
    });
    V v_lightOn = formula([=](Arguments args14) mutable -> V {
        V v_sc = args14[0];
        return (v_isDark({v_sc[L"bg"_k]}) ? v_glowOf({v_sc}) : (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.78)) ? L"#FFFFFF"_v : root[L"mix"_k]({v_sc[L"accent"_k], L"#FFFFFF"_v, V(0.2)})));
    });
    V v_bgRun = cache();
    V v_bgT = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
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
    V v_fadeIn = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_d = fallback(args16[1], V(0.6));
        return v_E[L"outCubic"_k]({v_clamp({(v_bgT({v_env}) / v_d)})});
    });
    V v_bgReg = formula([=](Arguments args17) mutable -> V {
        V v_k = args17[0];
        V v_d = args17[1];
        return v_reg({L"bg"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args18) mutable -> V {
                V v_env = args18[0];
                V v_P = args18[1];
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup19{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_env, ([&](V t)->V{return bool(t) ? t : record();})(v_P), v_ctx});
                }}
                return {};
            })}
        })})});
    });
    V v_CV = cache();
    V v_mkCv = formula([=](Arguments args20) mutable -> V {
        V v_w = args20[0];
        V v_h = args20[1];
        V v_c = makeCanvas();
        (v_c.at(L"width"_k) = maximum({V(1), V(std::ceil((v_w).number()))}));
        (v_c.at(L"height"_k) = maximum({V(1), V(std::ceil((v_h).number()))}));
        return v_c;
    });
    V v_cached = formula([=](Arguments args21) mutable -> V {
        V v_key = args21[0];
        V v_make = args21[1];
        V v_c = v_CV.invoke(L"get"_k, {v_key});
        if(v_c){
            v_CV.invoke(L"delete"_k, {v_key});
            v_CV.invoke(L"set"_k, {v_key, v_c});
            return v_c;
        }
        while(V(v_CV[L"size"_k] >= V(40))){
            verifyBudget();
            v_CV.invoke(L"delete"_k, {v_CV.invoke(L"keys"_k).invoke(L"next"_k)[L"value"_k]});
        }
        (v_c = v_make({}));
        v_CV.invoke(L"set"_k, {v_key, v_c});
        return v_c;
    });
    V v_resQ = formula([=](Arguments args22) mutable -> V {
        V v_env = args22[0];
        return minimum({V(2), maximum({V(0.1), ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k])})});
    });
    V v_tileCv = formula([=](Arguments args23) mutable -> V {
        V v_key = args23[0];
        V v_env = args23[1];
        V v_pw = args23[2];
        V v_ph = args23[3];
        V v_paint = args23[4];
        V v_q = v_resQ({v_env});
        V v_w = maximum({V(2), round((v_pw * v_q))});
        V v_h = maximum({V(2), round((v_ph * v_q))});
        return v_cached({(L""_v + string(v_key) + L"|"_v + string(v_w) + L"x"_v + string(v_h)), formula([=](Arguments ) mutable -> V {
            V v_c = v_mkCv({v_w, v_h});
            V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
            v_x.invoke(L"scale"_k, {(v_w / v_pw), (v_h / v_ph)});
            v_paint({v_x, v_pw, v_ph});
            return v_c;
        })});
    });
    V v_fillTile = formula([=](Arguments args25) mutable -> V {
        V v_ctx = args25[0];
        V v_cv = args25[1];
        V v_pw = args25[2];
        V v_ph = args25[3];
        V v_x0 = args25[4];
        V v_y0 = args25[5];
        V v_w = args25[6];
        V v_h = args25[7];
        V v_ox = fallback(args25[8], V(0));
        V v_oy = fallback(args25[9], V(0));
        V v_pat = v_ctx.invoke(L"createPattern"_k, {v_cv, L"repeat"_v});
        if(V(!v_pat)){
            return V{};
        }
        V v_m = v_ctx.invoke(L"getTransform"_k);
        V v_kx = ((v_m[L"a"_k] * v_pw) / v_cv[L"width"_k]);
        V v_ky = ((v_m[L"d"_k] * v_ph) / v_cv[L"height"_k]);
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"fillStyle"_k) = v_pat);
        if(([&](V t)->V{return bool(t) ? V(V(std::abs(((v_ky - V(1))).number())) < V(0.05)) : t;})(([&](V t)->V{return bool(t) ? V(V(std::abs(((v_kx - V(1))).number())) < V(0.05)) : t;})(([&](V t)->V{return bool(t) ? V(!v_m[L"c"_k]) : t;})(V(!v_m[L"b"_k]))))){
            V v_ex = round((v_m[L"e"_k] + (v_ox * v_m[L"a"_k])));
            V v_fy = round((v_m[L"f"_k] + (v_oy * v_m[L"d"_k])));
            v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), v_ex, v_fy});
            v_ctx.invoke(L"fillRect"_k, {((v_m[L"e"_k] + (v_x0 * v_m[L"a"_k])) - v_ex), ((v_m[L"f"_k] + (v_y0 * v_m[L"d"_k])) - v_fy), (v_w * v_m[L"a"_k]), (v_h * v_m[L"d"_k])});
        }else{
            V v_sx = (v_pw / v_cv[L"width"_k]);
            V v_sy = (v_ph / v_cv[L"height"_k]);
            v_ctx.invoke(L"translate"_k, {v_ox, v_oy});
            v_ctx.invoke(L"scale"_k, {v_sx, v_sy});
            v_ctx.invoke(L"fillRect"_k, {((v_x0 - v_ox) / v_sx), ((v_y0 - v_oy) / v_sy), (v_w / v_sx), (v_h / v_sy)});
        }
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    V v_hash2 = formula([=](Arguments args26) mutable -> V {
        V v_x = args26[0];
        V v_y = args26[1];
        V v_s = args26[2];
        V v_h = (((imul((v_x | V(0)), V(374761393)) + imul((v_y | V(0)), V(668265263))) + imul((v_s | V(0)), V(144665))) | V(0));
        (v_h = imul((v_h ^ shift(v_h, V(13))), V(1274126177)));
        (v_h ^= shift(v_h, V(16)));
        return (shift(v_h, V(0)) / V(4294967296));
    });
    V v_noise2 = formula([=](Arguments args27) mutable -> V {
        V v_x = args27[0];
        V v_y = args27[1];
        V v_s = args27[2];
        V v_ix = V(std::floor((v_x).number()));
        V v_iy = V(std::floor((v_y).number()));
        V v_fx = (v_x - v_ix);
        V v_fy = (v_y - v_iy);
        V v_u = ((v_fx * v_fx) * (V(3) - (V(2) * v_fx)));
        V v_v = ((v_fy * v_fy) * (V(3) - (V(2) * v_fy)));
        V v_a = v_hash2({v_ix, v_iy, v_s});
        V v_b = v_hash2({(v_ix + V(1)), v_iy, v_s});
        V v_c = v_hash2({v_ix, (v_iy + V(1)), v_s});
        V v_d = v_hash2({(v_ix + V(1)), (v_iy + V(1)), v_s});
        return (((v_a + ((v_b - v_a) * v_u)) + ((v_c - v_a) * v_v)) + (((((v_a - v_b) - v_c) + v_d) * v_u) * v_v));
    });
    V v_fbm2 = formula([=](Arguments args28) mutable -> V {
        V v_x = args28[0];
        V v_y = args28[1];
        V v_s = args28[2];
        V v_oct = fallback(args28[3], V(3));
        V v_v = V(0);
        V v_a = V(0.5);
        V v_f = V(1);
        V v_n = V(0);
        for(V v_i = V(0); V(v_i < v_oct); (v_i++)){
            verifyBudget();
            (v_v += (v_noise2({(v_x * v_f), (v_y * v_f), (v_s + (v_i * V(101)))}) * v_a));
            (v_n += v_a);
            (v_a *= V(0.5));
            (v_f *= V(2.03));
        }
        return (v_v / v_n);
    });
    V v_fbm1 = formula([=](Arguments args29) mutable -> V {
        V v_x = args29[0];
        V v_s = args29[1];
        V v_oct = fallback(args29[2], V(3));
        V v_v = V(0);
        V v_a = V(0.5);
        V v_f = V(1);
        V v_n = V(0);
        for(V v_i = V(0); V(v_i < v_oct); (v_i++)){
            verifyBudget();
            (v_v += (root[L"noise1"_k]({(v_x * v_f), (v_s + (v_i * V(53)))}) * v_a));
            (v_n += v_a);
            (v_a *= V(0.5));
            (v_f *= V(2.1));
        }
        return (v_v / v_n);
    });
    V v_conic = formula([=](Arguments args30) mutable -> V {
        V v_ctx = args30[0];
        V v_a = args30[1];
        V v_x = args30[2];
        V v_y = args30[3];
        return (v_ctx[L"createConicGradient"_k] ? v_ctx.invoke(L"createConicGradient"_k, {v_a, v_x, v_y}) : V(nullptr));
    });
    V v_pathPoly = formula([=](Arguments args31) mutable -> V {
        V v_ctx = args31[0];
        V v_pts = args31[1];
        v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
        for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
            verifyBudget();
            v_ctx.invoke(L"lineTo"_k, {v_pts[v_i][V(0)], v_pts[v_i][V(1)]});
        }
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    V v_PL = cache();
    V v_plate = formula([=](Arguments args32) mutable -> V {
        V v_key = args32[0];
        V v_env = args32[1];
        V v_mx = args32[2];
        V v_my = args32[3];
        V v_paint = args32[4];
        V v_q = v_resQ({v_env});
        V v_w = (V(std::ceil((((v_env[L"W"_k] + v_mx) * v_q)).number())) + V(2));
        V v_h = (V(std::ceil((((v_env[L"H"_k] + v_my) * v_q)).number())) + V(2));
        V v_k = (L""_v + string(v_key) + L"|"_v + string(v_w) + L"x"_v + string(v_h));
        auto cached = root[L"cachedPlate"_k];
        if(cached){
            auto image = cached({v_k});
            if(image)return image;
        }
        V v_c = v_PL.invoke(L"get"_k, {v_k});
        if(v_c){
            v_PL.invoke(L"delete"_k, {v_k});
            v_PL.invoke(L"set"_k, {v_k, v_c});
            return v_c;
        }
        V v_px = (v_w * v_h);
        V sourceentry33 = v_PL.invoke(L"values"_k);
        for(V entry33 : sourceentry33.each()){
            verifyBudget();
            V v_v = entry33;
            (v_px += (v_v[L"width"_k] * v_v[L"height"_k]));
        }
        V v_budget = maximum({V(30000000), ((v_w * v_h) * V(3.2))});
        while(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_px > v_budget);})(V(v_PL[L"size"_k] >= V(12))) : t;})(v_PL[L"size"_k])){
            verifyBudget();
            V v_k0 = v_PL.invoke(L"keys"_k).invoke(L"next"_k)[L"value"_k];
            V v_v = v_PL.invoke(L"get"_k, {v_k0});
            (v_px -= (v_v[L"width"_k] * v_v[L"height"_k]));
            v_PL.invoke(L"delete"_k, {v_k0});
        }
        (v_c = v_mkCv({v_w, v_h}));
        V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
        v_x.invoke(L"scale"_k, {v_q, v_q});
        v_paint({v_x, (v_w / v_q), (v_h / v_q)});
        if(cached)cached({v_k,v_c});
        v_PL.invoke(L"set"_k, {v_k, v_c});
        return v_c;
    });
    V v_blit = formula([=](Arguments args34) mutable -> V {
        V v_ctx = args34[0];
        V v_env = args34[1];
        V v_cv = args34[2];
        V v_ox = args34[3];
        V v_oy = args34[4];
        V v_m = v_ctx.invoke(L"getTransform"_k);
        V v_s = (v_m[L"a"_k] / v_resQ({v_env}));
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), v_m[L"e"_k], v_m[L"f"_k]});
        V v_dx = (-round((v_ox * v_m[L"a"_k])));
        V v_dy = (-round((v_oy * v_m[L"a"_k])));
        if(V(V(std::abs(((v_s - V(1))).number())) < V(0.001))){
            v_ctx.invoke(L"drawImage"_k, {v_cv, v_dx, v_dy});
        }else{
            v_ctx.invoke(L"drawImage"_k, {v_cv, v_dx, v_dy, (v_cv[L"width"_k] * v_s), (v_cv[L"height"_k] * v_s)});
        }
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    V v_LOWC = cache();
    V v_drawLow = formula([=](Arguments args35) mutable -> V {
        V v_ctx = args35[0];
        V v_env = args35[1];
        V v_div = args35[2];
        V v_fn = args35[3];
        V v_q = ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k]);
        V v_w = maximum({V(8), V(std::ceil((((v_env[L"W"_k] * v_q) / v_div)).number()))});
        V v_h = maximum({V(8), V(std::ceil((((v_env[L"H"_k] * v_q) / v_div)).number()))});
        V v_k = ((v_w + L"x"_v) + v_h);
        V v_c = v_LOWC.invoke(L"get"_k, {v_k});
        if(V(!v_c)){
            if(V(v_LOWC[L"size"_k] > V(3))){
                v_LOWC.invoke(L"clear"_k);
            }
            (v_c = v_mkCv({v_w, v_h}));
            v_LOWC.invoke(L"set"_k, {v_k, v_c});
        }
        V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
        v_x.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
        (v_x.at(L"globalAlpha"_k) = V(1));
        (v_x.at(L"globalCompositeOperation"_k) = L"source-over"_v);
        v_x.invoke(L"clearRect"_k, {V(0), V(0), v_w, v_h});
        v_x.invoke(L"setTransform"_k, {(v_w / v_env[L"W"_k]), V(0), V(0), (v_h / v_env[L"H"_k]), V(0), V(0)});
        v_fn({v_x, (v_w / v_env[L"W"_k])});
        v_x.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
        (v_ctx.at(L"imageSmoothingEnabled"_k) = V(true));
        v_ctx.invoke(L"drawImage"_k, {v_c, V(0), V(0), v_env[L"W"_k], v_env[L"H"_k]});
        return {};
    });
    V v_auroraStrip = formula([=](Arguments args36) mutable -> V {
        V v_col = args36[0];
        return v_cached({(L"aurS|"_v + v_col), formula([=](Arguments ) mutable -> V {
            V v_c = v_mkCv({V(4), V(256)});
            V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
            V v_g = v_x.invoke(L"createLinearGradient"_k, {V(0), V(0), V(0), V(256)});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_col, V(0.22)})});
            v_g.invoke(L"addColorStop"_k, {V(0.88), root[L"rgba"_k]({v_col, V(0.85)})});
            v_g.invoke(L"addColorStop"_k, {V(0.94), root[L"rgba"_k]({v_col, V(1)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, V(0)})});
            (v_x.at(L"fillStyle"_k) = v_g);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), V(4), V(256)});
            return v_c;
        })});
    });
    v_bgReg({L"auroraRibbons"_v, record({
        {L"name"_k, L"オーロラ"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args38) mutable -> V {
            V v_rng = args38[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}, {L"y"_k, v_rng.invoke(L"range"_k, {V(0.36), V(0.48)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.28)})}, {L"c0"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args39) mutable -> V {
            V v_env = args39[0];
            V v_P = args39[1];
            V v_ctx = args39[2];
            V item40 = v_env;
            V v_W = item40[L"W"_k];
            V v_H = item40[L"H"_k];
            V v_sc = item40[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_t = v_env[L"t"_k];
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_cols = v_hues({v_sc});
            V v_e = v_fadeIn({v_env, V(1.2)});
            V v_N = v_clamp({round((v_W / V(18))), V(50), V(120)});
            V v_cw = (v_W / v_N);
            V v_k = ((([&](V t)->V{return bool(t) ? t : V(0.24);})(v_P[L"k"_k]) * v_e) * (v_dk ? V(1.25) : V(0.8)));
            V v_lite = v_cols.invoke(L"filter"_k, {formula([&](Arguments args41) mutable -> V {
                V v_c = args41[0];
                return V(root[L"lum"_k]({v_c}) > (root[L"lum"_k]({v_sc[L"bg"_k]}) + V(0.12)));
            })});
            V v_lc = (v_dk ? (v_lite[L"length"_k] ? v_lite : list({v_lightOn({v_sc})})) : list({v_lightOn({v_sc}), v_sc[L"accent"_k]}));
            v_drawLow({v_ctx, v_env, V(4), formula([=](Arguments args42) mutable -> V {
                V v_x = args42[0];
                V v_q = args42[1];
                (v_x.at(L"imageSmoothingEnabled"_k) = V(true));
                for(V v_r = V(0); V(v_r < ([&](V t)->V{return bool(t) ? t : V(2);})(v_P[L"n"_k])); (v_r++)){
                    verifyBudget();
                    V v_col = v_lc[((([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"c0"_k]) + v_r) % v_lc[L"length"_k])];
                    V v_strip = v_auroraStrip({v_col});
                    V v_base = (v_H * ((([&](V t)->V{return bool(t) ? t : V(0.42);})(v_P[L"y"_k]) + (v_r * V(0.1))) - V(0.05)));
                    V v_dir = ((v_r % V(2)) ? (-V(1)) : V(1));
                    V v_ph = (((v_s % V(97)) * V(0.13)) + (v_r * V(2.1)));
                    for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
                        verifyBudget();
                        V v_u = (v_i / v_N);
                        V v_xx = ((v_i * v_cw) - (v_cw / V(2)));
                        V v_y = ((v_base + ((v_H * V(0.07)) * V(std::sin((((((v_u * v_TAU) * V(0.75)) + ((v_t * V(0.3)) * v_dir)) + v_ph)).number())))) + ((v_H * V(0.045)) * root[L"noise1"_k]({((v_u * V(3.5)) + ((v_t * V(0.22)) * v_dir)), (v_s + (v_r * V(7)))})));
                        V v_h = (((maximum({v_W, v_H}) * (V(0.24) + (V(0.12) * root[L"noise1"_k]({((v_u * V(2.6)) - (v_t * V(0.15))), ((v_s + (v_r * V(13))) + V(5))})))) * (V(1) - ((V(0.3) * v_r) / V(3)))) * (V(0.8) + (V(0.2) * v_e)));
                        V v_ray = (V(std::pow(((V(0.5) + (V(0.5) * root[L"noise1"_k]({((v_u * V(34)) + ((v_t * V(0.9)) * v_dir)), (v_s + (v_r * V(31)))})))).number(), (V(1.4)).number())) * (V(0.7) + (V(0.3) * root[L"noise1"_k]({((v_u * V(13)) - (v_t * V(0.4))), (v_s + (v_r * V(3)))}))));
                        V v_a = ((((v_k * (V(0.2) + (V(1.1) * v_ray))) * root[L"smooth"_k]({V(0), V(0.18), v_u})) * root[L"smooth"_k]({V(1), V(0.82), v_u})) * (V(0.75) + (V(0.25) * root[L"noise1"_k]({((v_u * V(1.5)) + (v_t * V(0.1))), (v_s + v_r)}))));
                        if(V(v_a <= V(0.004))){
                            continue;
                        }
                        V v_x0 = (round((v_xx * v_q)) / v_q);
                        V v_x1 = (round(((v_xx + v_cw) * v_q)) / v_q);
                        if(V(v_x1 <= v_x0)){
                            continue;
                        }
                        (v_x.at(L"globalAlpha"_k) = v_a);
                        v_x.invoke(L"drawImage"_k, {v_strip, V(0), V(0), V(4), V(256), v_x0, (v_y - v_h), (v_x1 - v_x0), (v_h * V(1.07))});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"meshBlobs"_v, record({
        {L"name"_k, L"メッシュグラデ"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args43) mutable -> V {
            V v_rng = args43[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args44) mutable -> V {
            V v_env = args44[0];
            V v_P = args44[1];
            V v_ctx = args44[2];
            V item45 = v_env;
            V v_W = item45[L"W"_k];
            V v_H = item45[L"H"_k];
            V v_sc = item45[L"sc"_k];
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_t = v_env[L"t"_k];
            V v_cols = v_hues({v_sc});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_fadeIn({v_env, V(1)});
            V v_R0 = (maximum({v_W, v_H}) * V(0.5));
            V v_n = ([&](V t)->V{return bool(t) ? t : V(3);})(v_P[L"n"_k]);
            v_drawLow({v_ctx, v_env, V(6), formula([=](Arguments args46) mutable -> V {
                V v_x = args46[0];
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_w1 = root[L"rr"_k]({V(0.16), V(0.3), v_s, v_i, V(1)});
                    V v_w2 = root[L"rr"_k]({V(0.14), V(0.26), v_s, v_i, V(2)});
                    V v_cx = (v_W * (V(0.5) + (V(0.42) * V(std::sin((((v_t * v_w1) + (root[L"r"_k]({v_s, v_i, V(3)}) * v_TAU))).number())))));
                    V v_cy = (v_H * (V(0.5) + (V(0.4) * V(std::cos((((v_t * v_w2) + (root[L"r"_k]({v_s, v_i, V(4)}) * v_TAU))).number())))));
                    V v_R = ((v_R0 * root[L"rr"_k]({V(0.75), V(1.1), v_s, v_i, V(5)})) * (V(1) + (V(0.08) * V(std::sin((((v_t * V(0.45)) + (v_i * V(1.7)))).number())))));
                    V v_c = root[L"mix"_k]({v_sc[L"bg"_k], v_cols[(v_i % v_cols[L"length"_k])], (([&](V t)->V{return bool(t) ? t : V(0.25);})(v_P[L"k"_k]) * (v_dk ? V(1) : V(0.75)))});
                    V v_g = v_x.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, v_R});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_c, (V(0.95) * v_e)})});
                    v_g.invoke(L"addColorStop"_k, {V(0.45), root[L"rgba"_k]({v_c, (V(0.5) * v_e)})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_c, V(0)})});
                    (v_x.at(L"fillStyle"_k) = v_g);
                    V v_x0 = maximum({V(0), (v_cx - v_R)});
                    V v_y0 = maximum({V(0), (v_cy - v_R)});
                    V v_x1 = minimum({v_W, (v_cx + v_R)});
                    V v_y1 = minimum({v_H, (v_cy + v_R)});
                    if(([&](V t)->V{return bool(t) ? V(v_y1 > v_y0) : t;})(V(v_x1 > v_x0))){
                        v_x.invoke(L"fillRect"_k, {v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"duotoneSweep"_v, record({
        {L"name"_k, L"二色スイープ"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args47) mutable -> V {
            V v_rng = args47[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({list({V(0.5), V(1.2)}), list({(-V(0.15)), V(1.1)}), list({V(1.15), V(1.1)}), list({V(0.5), (-V(0.2))}), list({(-V(0.1)), (-V(0.1))})})})}, {L"spd"_k, ([&]()->V{V before11876=v_rng.invoke(L"range"_k, {V(0.08), V(0.14)});return before11876 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.14), V(0.2)})}, {L"a0"_k, v_rng.invoke(L"range"_k, {V(0), V(6.28)})}});
        })},
        {L"draw"_k, formula([=](Arguments args48) mutable -> V {
            V v_env = args48[0];
            V v_P = args48[1];
            V v_ctx = args48[2];
            V item49 = v_env;
            V v_W = item49[L"W"_k];
            V v_H = item49[L"H"_k];
            V v_sc = item49[L"sc"_k];
            V v_cols = v_hues({v_sc});
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.16);})(v_P[L"k"_k]);
            V v_cA = root[L"mix"_k]({v_sc[L"bg"_k], v_cols[V(0)], v_k});
            V v_cB = root[L"mix"_k]({v_sc[L"bg"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_cols[V(1)]), v_k});
            V v_pos = ([&](V t)->V{return bool(t) ? t : list({V(0.5), V(1.2)});})(v_P[L"pos"_k]);
            V v_cx = (v_W * v_pos[V(0)]);
            V v_cy = (v_H * v_pos[V(1)]);
            V v_a = (([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"a0"_k]) + (v_env[L"t"_k] * ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_P[L"spd"_k])));
            v_drawLow({v_ctx, v_env, V(6), formula([=](Arguments args50) mutable -> V {
                V v_x = args50[0];
                V v_g = v_conic({v_x, v_a, v_cx, v_cy});
                if(v_g){
                    v_g.invoke(L"addColorStop"_k, {V(0), v_cA});
                    v_g.invoke(L"addColorStop"_k, {V(0.25), v_cB});
                    v_g.invoke(L"addColorStop"_k, {V(0.5), v_cA});
                    v_g.invoke(L"addColorStop"_k, {V(0.75), v_cB});
                    v_g.invoke(L"addColorStop"_k, {V(1), v_cA});
                }else{
                    (v_g = v_x.invoke(L"createLinearGradient"_k, {V(0), V(0), v_W, v_H}));
                    v_g.invoke(L"addColorStop"_k, {V(0), v_cA});
                    v_g.invoke(L"addColorStop"_k, {V(1), v_cB});
                }
                (v_x.at(L"globalAlpha"_k) = (V(0.9) * v_e));
                (v_x.at(L"fillStyle"_k) = v_g);
                v_x.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
                V v_g2 = v_conic({v_x, ((v_a * V(1.6)) + V(1)), v_cx, v_cy});
                if(v_g2){
                    V v_hl = root[L"rgba"_k]({v_lightOn({v_sc}), (V(0.07) * v_e)});
                    V v_z = L"rgba(0,0,0,0)"_v;
                    v_g2.invoke(L"addColorStop"_k, {V(0), v_z});
                    v_g2.invoke(L"addColorStop"_k, {V(0.06), v_hl});
                    v_g2.invoke(L"addColorStop"_k, {V(0.12), v_z});
                    v_g2.invoke(L"addColorStop"_k, {V(0.56), v_z});
                    v_g2.invoke(L"addColorStop"_k, {V(0.62), v_hl});
                    v_g2.invoke(L"addColorStop"_k, {V(0.68), v_z});
                    v_g2.invoke(L"addColorStop"_k, {V(1), v_z});
                    (v_x.at(L"globalAlpha"_k) = V(1));
                    (v_x.at(L"fillStyle"_k) = v_g2);
                    v_x.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"horizonGlow"_v, record({
        {L"name"_k, L"惑星の縁"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args51) mutable -> V {
            V v_rng = args51[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"cx"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.7)})}, {L"R"_k, v_rng.invoke(L"range"_k, {V(1.3), V(2.1)})}, {L"top"_k, v_rng.invoke(L"range"_k, {V(0.7), V(0.8)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.28), V(0.4)})}});
        })},
        {L"draw"_k, formula([=](Arguments args52) mutable -> V {
            V v_env = args52[0];
            V v_P = args52[1];
            V v_ctx = args52[2];
            V item53 = v_env;
            V v_W = item53[L"W"_k];
            V v_H = item53[L"H"_k];
            V v_sc = item53[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_fadeIn({v_env, V(1.1)});
            V v_U = v_Umin({v_env});
            V v_R = (maximum({v_W, v_H}) * ([&](V t)->V{return bool(t) ? t : V(1.6);})(v_P[L"R"_k]));
            V v_cx = ((v_W * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_P[L"cx"_k])) + ((v_W * V(0.03)) * V(std::sin((((v_t * V(0.08)) + (([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]) % V(9)))).number()))));
            V v_cy = ((((v_H * ([&](V t)->V{return bool(t) ? t : V(0.75);})(v_P[L"top"_k])) + v_R) + (((V(1) - v_e) * v_H) * V(0.25))) + ((v_H * V(0.008)) * V(std::sin(((v_t * V(0.25))).number()))));
            V v_gc = (v_dk ? v_glowOf({v_sc}) : v_tintC({v_sc, V(0.8)}));
            V v_k = (([&](V t)->V{return bool(t) ? t : V(0.32);})(v_P[L"k"_k]) * (v_dk ? V(1) : V(0.55)));
            (v_ctx.at(L"fillStyle"_k) = (v_dk ? root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.42)}) : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.05)})));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R, V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            V v_breathe = (V(0.85) + (V(0.15) * V(std::sin(((v_t * V(0.7))).number()))));
            V v_top = maximum({V(0), (v_cy - (v_R * V(1.22)))});
            if(V(v_top < v_H)){
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, (v_R * V(0.97)), v_cx, v_cy, (v_R * V(1.22))});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_gc, V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(0.1), root[L"rgba"_k]({v_gc, ((v_k * V(0.25)) * v_breathe)})});
                v_g.invoke(L"addColorStop"_k, {V(0.123), root[L"rgba"_k]({v_gc, (v_k * v_breathe)})});
                v_g.invoke(L"addColorStop"_k, {V(0.2), root[L"rgba"_k]({v_gc, ((v_k * V(0.45)) * v_breathe)})});
                v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_gc, (v_k * V(0.12))})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_gc, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {V(0), v_top, v_W, (v_H - v_top)});
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, (v_R * V(0.97)), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
            }
            (v_ctx.at(L"strokeStyle"_k) = root[L"rgba"_k]({v_gc, minimum({V(0.8), (v_k * V(1.6))})}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.0022))}));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R, V(3.141592653589793), v_TAU});
            v_ctx.invoke(L"stroke"_k);
            V v_fa = (((-V(3.141592653589793)) / V(2)) + (V(0.22) * V(std::sin((((v_t * V(0.12)) + (([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]) % V(13)))).number()))));
            V v_fx = (v_cx + (V(std::cos((v_fa).number())) * v_R));
            V v_fy = (v_cy + (V(std::sin((v_fa).number())) * v_R));
            V v_fr = (v_U * V(0.3));
            V v_g2 = v_ctx.invoke(L"createRadialGradient"_k, {v_fx, v_fy, V(0), v_fx, v_fy, v_fr});
            v_g2.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({(v_dk ? v_gc : v_lightOn({v_sc})), ((v_k * V(0.9)) * v_breathe)})});
            v_g2.invoke(L"addColorStop"_k, {V(0.3), root[L"rgba"_k]({v_gc, (v_k * V(0.25))})});
            v_g2.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_gc, V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g2);
            v_ctx.invoke(L"fillRect"_k, {(v_fx - v_fr), (v_fy - v_fr), (v_fr * V(2)), (v_fr * V(2))});
            return {};
        })}
    })});
    v_bgReg({L"seigaiha"_v, record({
        {L"name"_k, L"青海波"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args54) mutable -> V {
            V v_rng = args54[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"R"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.1)})}, {L"rings"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.075), V(0.1)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V v_P = args55[1];
            V v_ctx = args55[2];
            V item56 = v_env;
            V v_W = item56[L"W"_k];
            V v_H = item56[L"H"_k];
            V v_sc = item56[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_R = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_P[L"R"_k]));
            V v_rings = ([&](V t)->V{return bool(t) ? t : V(4);})(v_P[L"rings"_k]);
            V v_e = v_fadeIn({v_env, V(0.7)});
            V v_col = (v_P[L"acc"_k] ? v_tintC({v_sc, (([&](V t)->V{return bool(t) ? t : V(0.09);})(v_P[L"k"_k]) * V(1.6))}) : v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.09);})(v_P[L"k"_k])}));
            V v_fillCol = v_layC({v_sc, (([&](V t)->V{return bool(t) ? t : V(0.09);})(v_P[L"k"_k]) * V(0.35))});
            V v_key = (L"sgh|"_v + string(v_col) + L"|"_v + string(v_rings) + L"|"_v + string(v_R.invoke(L"toFixed"_k, {V(2)})));
            V v_pl = v_plate({v_key, v_env, (V(2) * v_R), v_R, formula([=](Arguments args57) mutable -> V {
                V v_x = args57[0];
                V v_w = args57[1];
                V v_h = args57[2];
                V v_tile = v_tileCv({v_key, v_env, (V(2) * v_R), v_R, formula([=](Arguments args58) mutable -> V {
                    V v_y = args58[0];
                    V v_lw = (v_R * V(0.075));
                    for(V v_j = (-V(3)); V(v_j <= V(4)); (v_j++)){
                        verifyBudget();
                        for(V v_i = (-V(1)); V(v_i <= V(2)); (v_i++)){
                            verifyBudget();
                            V v_cx = (((v_i * V(2)) * v_R) + ((v_j & V(1)) ? v_R : V(0)));
                            V v_cy = ((v_j * v_R) / V(2));
                            (v_y.at(L"globalCompositeOperation"_k) = L"destination-out"_v);
                            (v_y.at(L"fillStyle"_k) = L"#000"_v);
                            v_y.invoke(L"beginPath"_k);
                            v_y.invoke(L"arc"_k, {v_cx, v_cy, v_R, V(0), v_TAU});
                            v_y.invoke(L"fill"_k);
                            (v_y.at(L"globalCompositeOperation"_k) = L"source-over"_v);
                            (v_y.at(L"fillStyle"_k) = v_fillCol);
                            v_y.invoke(L"beginPath"_k);
                            v_y.invoke(L"arc"_k, {v_cx, v_cy, ((v_R / v_rings) * V(0.62)), V(0), v_TAU});
                            v_y.invoke(L"fill"_k);
                            (v_y.at(L"strokeStyle"_k) = v_col);
                            (v_y.at(L"lineWidth"_k) = v_lw);
                            v_y.invoke(L"beginPath"_k);
                            for(V v_m = V(0); V(v_m < v_rings); (v_m++)){
                                verifyBudget();
                                V v_r = ((v_R * (V(1) - (v_m / v_rings))) - (v_lw * V(0.6)));
                                if(V(v_r > v_lw)){
                                    v_y.invoke(L"moveTo"_k, {(v_cx + v_r), v_cy});
                                    v_y.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), v_TAU});
                                }
                            }
                            v_y.invoke(L"stroke"_k);
                        }
                    }
                    return {};
                })});
                v_fillTile({v_x, v_tile, (V(2) * v_R), v_R, V(0), V(0), v_w, v_h});
                return {};
            })});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            v_blit({v_ctx, v_env, v_pl, v_wrap({(((v_t * v_R) * V(0.22)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k])), (V(2) * v_R)}), v_wrap({(((v_R * V(0.5)) + ((V(std::sin(((v_t * V(0.5))).number())) * v_R) * V(0.08))) - (((V(1) - v_e) * v_R) * V(0.5))), v_R})});
            return {};
        })}
    })});
    v_bgReg({L"asanoha"_v, record({
        {L"name"_k, L"麻の葉"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args59) mutable -> V {
            V v_rng = args59[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.14)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.09), V(0.12)})}, {L"dx"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"sweep"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.12)})}});
        })},
        {L"draw"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V v_P = args60[1];
            V v_ctx = args60[2];
            V item61 = v_env;
            V v_W = item61[L"W"_k];
            V v_H = item61[L"H"_k];
            V v_sc = item61[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_a = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.12);})(v_P[L"a"_k]));
            V v_h = ((v_a * V(std::sqrt((V(3)).number()))) / V(2));
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_col = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.09);})(v_P[L"k"_k])});
            V v_key = (L"asa|"_v + string(v_col) + L"|"_v + string(v_a.invoke(L"toFixed"_k, {V(2)})));
            V v_pl = v_plate({v_key, v_env, v_a, (V(2) * v_h), formula([=](Arguments args62) mutable -> V {
                V v_x = args62[0];
                V v_w = args62[1];
                V v_hh = args62[2];
                V v_tile = v_tileCv({v_key, v_env, v_a, (V(2) * v_h), formula([=](Arguments args63) mutable -> V {
                    V v_y = args63[0];
                    V v_pt = formula([=](Arguments args64) mutable -> V {
                        V v_r = args64[0];
                        V v_i = args64[1];
                        return list({((v_i * v_a) + ((v_r & V(1)) ? (v_a / V(2)) : V(0))), (v_r * v_h)});
                    });
                    (v_y.at(L"strokeStyle"_k) = v_col);
                    (v_y.at(L"lineWidth"_k) = maximum({V(0.8), (v_a * V(0.018))}));
                    (v_y.at(L"lineCap"_k) = L"round"_v);
                    v_y.invoke(L"beginPath"_k);
                    V v_tri = formula([=](Arguments args65) mutable -> V {
                        V v_A = args65[0];
                        V v_B = args65[1];
                        V v_C = args65[2];
                        V v_gx = (((v_A[V(0)] + v_B[V(0)]) + v_C[V(0)]) / V(3));
                        V v_gy = (((v_A[V(1)] + v_B[V(1)]) + v_C[V(1)]) / V(3));
                        v_y.invoke(L"moveTo"_k, {v_A[V(0)], v_A[V(1)]});
                        v_y.invoke(L"lineTo"_k, {v_B[V(0)], v_B[V(1)]});
                        v_y.invoke(L"lineTo"_k, {v_C[V(0)], v_C[V(1)]});
                        v_y.invoke(L"closePath"_k);
                        V sourceentry66 = list({v_A, v_B, v_C});
                        for(V entry66 : sourceentry66.each()){
                            verifyBudget();
                            V v_Q = entry66;
                            v_y.invoke(L"moveTo"_k, {v_gx, v_gy});
                            v_y.invoke(L"lineTo"_k, {v_Q[V(0)], v_Q[V(1)]});
                        }
                        return {};
                    });
                    for(V v_r = (-V(2)); V(v_r <= V(3)); (v_r++)){
                        verifyBudget();
                        for(V v_i = (-V(2)); V(v_i <= V(2)); (v_i++)){
                            verifyBudget();
                            if(V(!(v_r & V(1)))){
                                v_tri({v_pt({v_r, v_i}), v_pt({v_r, (v_i + V(1))}), v_pt({(v_r + V(1)), v_i})});
                                v_tri({v_pt({(v_r + V(1)), v_i}), v_pt({(v_r + V(1)), (v_i + V(1))}), v_pt({v_r, (v_i + V(1))})});
                            }else{
                                v_tri({v_pt({v_r, v_i}), v_pt({v_r, (v_i + V(1))}), v_pt({(v_r + V(1)), (v_i + V(1))})});
                                v_tri({v_pt({(v_r + V(1)), v_i}), v_pt({(v_r + V(1)), (v_i + V(1))}), v_pt({v_r, v_i})});
                            }
                        }
                    }
                    v_y.invoke(L"stroke"_k);
                    return {};
                })});
                v_fillTile({v_x, v_tile, v_a, (V(2) * v_h), V(0), V(0), v_w, v_hh});
                return {};
            })});
            V v_ox = v_wrap({(((v_t * v_a) * V(0.08)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dx"_k])), v_a});
            V v_oy = v_wrap({(((v_t * v_h) * V(0.05)) + ((V(1) - v_e) * v_h)), (V(2) * v_h)});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            v_blit({v_ctx, v_env, v_pl, v_ox, v_oy});
            V v_D = (v_W + v_H);
            V v_c = ((v_wrap({((v_bgT({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.09);})(v_P[L"sweep"_k])) + V(0.4)), V(1.5)}) - V(0.25)) * v_D);
            V v_bw = (v_Umin({v_env}) * V(0.22));
            V sourceentry67 = list({list({V(1), V(0.4)}), list({V(0.6), V(0.4)}), list({V(0.3), V(0.45)})});
            for(V entry67 : sourceentry67.each()){
                verifyBudget();
                V item68 = entry67;
                V v_f = item68[0u];
                V v_al = item68[1u];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {(v_c - (v_bw * v_f)), V(0)});
                v_ctx.invoke(L"lineTo"_k, {(v_c + (v_bw * v_f)), V(0)});
                v_ctx.invoke(L"lineTo"_k, {((v_c + (v_bw * v_f)) - v_H), v_H});
                v_ctx.invoke(L"lineTo"_k, {((v_c - (v_bw * v_f)) - v_H), v_H});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"clip"_k);
                (v_ctx.at(L"globalAlpha"_k) = (v_e * v_al));
                v_blit({v_ctx, v_env, v_pl, v_ox, v_oy});
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    })});
    v_bgReg({L"houndstooth"_v, record({
        {L"name"_k, L"千鳥格子"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args69) mutable -> V {
            V v_rng = args69[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"c"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.055)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.055), V(0.075)})}, {L"dx"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"draw"_k, formula([=](Arguments args70) mutable -> V {
            V v_env = args70[0];
            V v_P = args70[1];
            V v_ctx = args70[2];
            V item71 = v_env;
            V v_W = item71[L"W"_k];
            V v_H = item71[L"H"_k];
            V v_sc = item71[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_c = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.045);})(v_P[L"c"_k]));
            V v_e = v_fadeIn({v_env, V(0.6)});
            V v_col = (v_P[L"acc"_k] ? v_tintC({v_sc, (([&](V t)->V{return bool(t) ? t : V(0.065);})(v_P[L"k"_k]) * V(1.7))}) : v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.065);})(v_P[L"k"_k])}));
            V v_key = (L"hnd|"_v + string(v_col) + L"|"_v + string(v_c.invoke(L"toFixed"_k, {V(2)})));
            V v_pl = v_plate({v_key, v_env, (V(2) * v_c), (V(2) * v_c), formula([=](Arguments args72) mutable -> V {
                V v_x = args72[0];
                V v_w = args72[1];
                V v_h = args72[2];
                V v_tile = v_tileCv({v_key, v_env, (V(2) * v_c), (V(2) * v_c), formula([=](Arguments args73) mutable -> V {
                    V v_y = args73[0];
                    (v_y.at(L"fillStyle"_k) = v_col);
                    v_y.invoke(L"beginPath"_k);
                    V sourceentry74 = list({list({V(0), V(0)}), list({(V(2) * v_c), V(0)}), list({V(0), (V(2) * v_c)}), list({(V(2) * v_c), (V(2) * v_c)}), list({((-V(2)) * v_c), V(0)}), list({V(0), ((-V(2)) * v_c)})});
                    for(V entry74 : sourceentry74.each()){
                        verifyBudget();
                        V item75 = entry74;
                        V v_ox = item75[0u];
                        V v_oy = item75[1u];
                        v_y.invoke(L"rect"_k, {v_ox, v_oy, v_c, v_c});
                        V sourceentry76 = list({list({(v_ox + v_c), v_oy}), list({v_ox, (v_oy + v_c)})});
                        for(V entry76 : sourceentry76.each()){
                            verifyBudget();
                            V item77 = entry76;
                            V v_bx = item77[0u];
                            V v_by = item77[1u];
                            v_pathPoly({v_y, list({list({v_bx, v_by}), list({(v_bx + (v_c / V(2))), v_by}), list({v_bx, (v_by + (v_c / V(2)))})})});
                            v_pathPoly({v_y, list({list({(v_bx + v_c), v_by}), list({(v_bx + v_c), (v_by + (v_c / V(2)))}), list({(v_bx + (v_c / V(2))), (v_by + v_c)}), list({v_bx, (v_by + v_c)})})});
                        }
                    }
                    v_y.invoke(L"fill"_k);
                    return {};
                })});
                v_fillTile({v_x, v_tile, (V(2) * v_c), (V(2) * v_c), V(0), V(0), v_w, v_h});
                return {};
            })});
            V v_d = ((v_t * v_c) * V(0.35));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            v_blit({v_ctx, v_env, v_pl, v_wrap({(v_d * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dx"_k])), (V(2) * v_c)}), v_wrap({(v_d * V(0.6)), (V(2) * v_c)})});
            return {};
        })}
    })});
    v_bgReg({L"herringbone"_v, record({
        {L"name"_k, L"ヘリンボーン"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args78) mutable -> V {
            V v_rng = args78[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"u"_k, v_rng.invoke(L"range"_k, {V(0.032), V(0.045)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.1)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"rot"_k, v_rng.invoke(L"pick"_k, {list({V(45), V(45), (-V(45))})})}});
        })},
        {L"draw"_k, formula([=](Arguments args79) mutable -> V {
            V v_env = args79[0];
            V v_P = args79[1];
            V v_ctx = args79[2];
            V item80 = v_env;
            V v_W = item80[L"W"_k];
            V v_H = item80[L"H"_k];
            V v_sc = item80[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_u = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.038);})(v_P[L"u"_k]));
            V v_e = v_fadeIn({v_env, V(0.7)});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_P[L"k"_k]);
            V v_rot = ([&](V t)->V{return bool(t) ? t : V(45);})(v_P[L"rot"_k]);
            V v_cA = v_layC({v_sc, v_k});
            V v_cB = v_layC({v_sc, (v_k * V(0.45))});
            V v_key = (L"hrb|"_v + string(v_cA) + L"|"_v + string(v_cB) + L"|"_v + string(v_u.invoke(L"toFixed"_k, {V(2)})));
            V v_Pd = ((V(4) * v_u) * V(1.4142135623730951));
            V v_pl = v_plate({((v_key + L"|"_v) + v_rot), v_env, v_Pd, v_Pd, formula([=](Arguments args81) mutable -> V {
                V v_x = args81[0];
                V v_w = args81[1];
                V v_h = args81[2];
                V v_tile = v_tileCv({v_key, v_env, (V(4) * v_u), (V(4) * v_u), formula([=](Arguments args82) mutable -> V {
                    V v_y = args82[0];
                    V v_g = (v_u * V(0.1));
                    V v_brick = formula([=](Arguments args83) mutable -> V {
                        V v_x0 = args83[0];
                        V v_y0 = args83[1];
                        V v_bw = args83[2];
                        V v_bh = args83[3];
                        V v_c = args83[4];
                        (v_y.at(L"fillStyle"_k) = v_c);
                        v_y.invoke(L"fillRect"_k, {((v_x0 * v_u) + v_g), ((v_y0 * v_u) + v_g), ((v_bw * v_u) - (V(2) * v_g)), ((v_bh * v_u) - (V(2) * v_g))});
                        return {};
                    });
                    for(V v_kk = (-V(8)); V(v_kk <= V(8)); (v_kk++)){
                        verifyBudget();
                        for(V v_m = (-V(4)); V(v_m <= V(4)); (v_m++)){
                            verifyBudget();
                            V v_bx = (v_kk + (V(2) * v_m));
                            V v_by = (v_kk - (V(2) * v_m));
                            if(([&](V t)->V{return bool(t) ? t : V(v_by < (-V(3)));})(([&](V t)->V{return bool(t) ? t : V(v_by > V(6));})(([&](V t)->V{return bool(t) ? t : V(v_bx < (-V(3)));})(V(v_bx > V(6)))))){
                                continue;
                            }
                            v_brick({v_bx, v_by, V(2), V(1), v_cA});
                            v_brick({(v_bx + V(2)), (v_by - V(1)), V(1), V(2), v_cB});
                        }
                    }
                    return {};
                })});
                V v_D = ((V(std::hypot((v_w).number(), (v_h).number())) / V(2)) + (V(4) * v_u));
                v_x.invoke(L"translate"_k, {(v_w / V(2)), (v_h / V(2))});
                v_x.invoke(L"rotate"_k, {(v_rot * v_DEG)});
                v_fillTile({v_x, v_tile, (V(4) * v_u), (V(4) * v_u), (-v_D), (-v_D), (V(2) * v_D), (V(2) * v_D)});
                return {};
            })});
            V v_sp = (((v_t * v_u) * V(0.6)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            v_blit({v_ctx, v_env, v_pl, (V(v_rot > V(0)) ? (v_Pd / V(2)) : v_wrap({v_sp, v_Pd})), (V(v_rot > V(0)) ? v_wrap({v_sp, v_Pd}) : (v_Pd / V(2)))});
            V v_L = (v_W + v_H);
            V v_bx = ((v_wrap({(v_t * V(0.1)), V(1.6)}) - V(0.3)) * v_L);
            V v_bw = (v_Umin({v_env}) * V(0.35));
            V v_hc = v_lightOn({v_sc});
            V v_gl = v_ctx.invoke(L"createLinearGradient"_k, {(v_bx - v_bw), V(0), (v_bx + v_bw), V(0)});
            v_gl.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_hc, V(0)})});
            v_gl.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_hc, (v_isDark({v_sc[L"bg"_k]}) ? V(0.035) : V(0.08))})});
            v_gl.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_hc, V(0)})});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_gl);
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"transform"_k, {V(1), V(0), (-V(0.6)), V(1), V(0), V(0)});
            v_ctx.invoke(L"fillRect"_k, {(v_bx - v_bw), V(0), (v_bw * V(2)), v_H});
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
    v_bgReg({L"argyle"_v, record({
        {L"name"_k, L"アーガイル"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args84) mutable -> V {
            V v_rng = args84[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"dw"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.22)})}, {L"asp"_k, v_rng.invoke(L"range"_k, {V(1.3), V(1.5)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.085)})}, {L"up"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"draw"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V v_P = args85[1];
            V v_ctx = args85[2];
            V item86 = v_env;
            V v_W = item86[L"W"_k];
            V v_H = item86[L"H"_k];
            V v_sc = item86[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_dw = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.18);})(v_P[L"dw"_k]));
            V v_dh = (v_dw * ([&](V t)->V{return bool(t) ? t : V(1.4);})(v_P[L"asp"_k]));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_P[L"k"_k]);
            V v_e = v_fadeIn({v_env, V(0.6)});
            V v_cA = v_layC({v_sc, v_k});
            V v_cB = v_tintC({v_sc, (v_k * V(1.6))});
            V v_cL = v_layC({v_sc, (v_k * V(3))});
            V v_kd = (L"arg|"_v + string(v_cA) + L"|"_v + string(v_cB) + L"|"_v + string(v_dw.invoke(L"toFixed"_k, {V(2)})) + L"|"_v + string(v_dh.invoke(L"toFixed"_k, {V(2)})));
            V v_kl = (L"argL|"_v + string(v_cL) + L"|"_v + string(v_dw.invoke(L"toFixed"_k, {V(2)})) + L"|"_v + string(v_dh.invoke(L"toFixed"_k, {V(2)})));
            V v_dia = v_plate({v_kd, v_env, (V(2) * v_dw), (V(2) * v_dh), formula([=](Arguments args87) mutable -> V {
                V v_x = args87[0];
                V v_w = args87[1];
                V v_h = args87[2];
                return v_fillTile({v_x, v_tileCv({v_kd, v_env, (V(2) * v_dw), (V(2) * v_dh), formula([=](Arguments args88) mutable -> V {
                    V v_y = args88[0];
                    for(V v_j = (-V(1)); V(v_j <= V(2)); (v_j++)){
                        verifyBudget();
                        for(V v_i = (-V(1)); V(v_i <= V(2)); (v_i++)){
                            verifyBudget();
                            (v_y.at(L"fillStyle"_k) = (((v_i + v_j) & V(1)) ? v_cB : v_cA));
                            v_y.invoke(L"beginPath"_k);
                            V v_cx = (v_i * v_dw);
                            V v_cy = (v_j * v_dh);
                            v_pathPoly({v_y, list({list({v_cx, (v_cy - (v_dh / V(2)))}), list({(v_cx + (v_dw / V(2))), v_cy}), list({v_cx, (v_cy + (v_dh / V(2)))}), list({(v_cx - (v_dw / V(2))), v_cy})})});
                            v_y.invoke(L"fill"_k);
                        }
                    }
                    return {};
                })}), (V(2) * v_dw), (V(2) * v_dh), V(0), V(0), v_w, v_h});
            })});
            V v_lines = v_plate({v_kl, v_env, v_dw, v_dh, formula([=](Arguments args89) mutable -> V {
                V v_x = args89[0];
                V v_w = args89[1];
                V v_h = args89[2];
                return v_fillTile({v_x, v_tileCv({v_kl, v_env, v_dw, v_dh, formula([=](Arguments args90) mutable -> V {
                    V v_y = args90[0];
                    V v_L = V(std::hypot((v_dw).number(), (v_dh).number()));
                    (v_y.at(L"strokeStyle"_k) = v_cL);
                    (v_y.at(L"lineWidth"_k) = maximum({V(0.8), (v_dw * V(0.012))}));
                    v_y.invoke(L"setLineDash"_k, {list({(v_L / V(12)), (v_L / V(12))})});
                    V sourceentry91 = list({list({V(0), V(0)}), list({v_dw, V(0)}), list({V(0), v_dh}), list({(-v_dw), V(0)}), list({V(0), (-v_dh)})});
                    for(V entry91 : sourceentry91.each()){
                        verifyBudget();
                        V item92 = entry91;
                        V v_ox = item92[0u];
                        V v_oy = item92[1u];
                        v_y.invoke(L"beginPath"_k);
                        v_y.invoke(L"moveTo"_k, {(v_ox - (v_dw / V(2))), v_oy});
                        v_y.invoke(L"lineTo"_k, {(v_ox + (v_dw / V(2))), (v_oy + v_dh)});
                        v_y.invoke(L"stroke"_k);
                        v_y.invoke(L"beginPath"_k);
                        v_y.invoke(L"moveTo"_k, {(v_ox + (v_dw / V(2))), v_oy});
                        v_y.invoke(L"lineTo"_k, {(v_ox - (v_dw / V(2))), (v_oy + v_dh)});
                        v_y.invoke(L"stroke"_k);
                    }
                    return {};
                })}), v_dw, v_dh, V(0), V(0), v_w, v_h});
            })});
            V v_d = (((v_t * v_dh) * V(0.1)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"up"_k]));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            v_blit({v_ctx, v_env, v_dia, v_wrap({(v_dw - (v_W / V(2))), (V(2) * v_dw)}), v_wrap({(v_d - (((V(1) - v_e) * v_dh) * V(0.3))), (V(2) * v_dh)})});
            (v_ctx.at(L"globalAlpha"_k) = (v_e * V(0.9)));
            v_blit({v_ctx, v_env, v_lines, v_wrap({(((v_dw / V(2)) - (v_W / V(2))) - (v_d * V(0.6))), v_dw}), v_wrap({(-v_d), v_dh})});
            return {};
        })}
    })});
    v_bgReg({L"tartan"_v, record({
        {L"name"_k, L"タータン"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args93) mutable -> V {
            V v_rng = args93[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"S"_k, v_rng.invoke(L"range"_k, {V(0.34), V(0.5)})}, {L"w1"_k, v_rng.invoke(L"range"_k, {V(0.18), V(0.28)})}, {L"w2"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.13)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.085), V(0.115)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"draw"_k, formula([=](Arguments args94) mutable -> V {
            V v_env = args94[0];
            V v_P = args94[1];
            V v_ctx = args94[2];
            V item95 = v_env;
            V v_W = item95[L"W"_k];
            V v_H = item95[L"H"_k];
            V v_sc = item95[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_S = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.42);})(v_P[L"S"_k]));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_P[L"k"_k]);
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_cA = v_layC({v_sc, v_k});
            V v_cB = (v_P[L"acc"_k] ? v_tintC({v_sc, (v_k * V(1.5))}) : v_layC({v_sc, (v_k * V(0.6))}));
            V v_cL = v_layC({v_sc, (v_k * V(1.6))});
            V v_cT = v_tintC({v_sc, (v_k * V(2.4))});
            V v_w1 = ([&](V t)->V{return bool(t) ? t : V(0.22);})(v_P[L"w1"_k]);
            V v_w2 = ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_P[L"w2"_k]);
            V v_key = (L"tart|"_v + string(v_cA) + L"|"_v + string(v_cB) + L"|"_v + string(v_cL) + L"|"_v + string(v_cT) + L"|"_v + string(v_w1.invoke(L"toFixed"_k, {V(3)})) + L"|"_v + string(v_w2.invoke(L"toFixed"_k, {V(3)})) + L"|"_v + string(v_S.invoke(L"toFixed"_k, {V(1)})));
            V v_sett = list({list({V(0), v_w1, v_cA, V(0.6)}), list({(v_w1 + V(0.04)), V(0.012), v_cL, V(0.9)}), list({(v_w1 + V(0.1)), v_w2, v_cB, V(0.55)}), list({V(0.72), V(0.008), v_cT, V(0.9)}), list({V(0.84), V(0.02), v_cL, V(0.7)})});
            V v_stripe = formula([=](Arguments args96) mutable -> V {
                V v_x = args96[0];
                V v_len = args96[1];
                V v_span = args96[2];
                V sourceentry97 = v_sett;
                for(V entry97 : sourceentry97.each()){
                    verifyBudget();
                    V item98 = entry97;
                    V v_p = item98[0u];
                    V v_w = item98[1u];
                    V v_c = item98[2u];
                    V v_a = item98[3u];
                    (v_x.at(L"globalAlpha"_k) = v_a);
                    (v_x.at(L"fillStyle"_k) = v_c);
                    for(V v_o = V(0); V(v_o < (v_len + v_S)); (v_o += v_S)){
                        verifyBudget();
                        v_x.invoke(L"fillRect"_k, {(v_o + (v_p * v_S)), V(0), (v_w * v_S), v_span});
                        v_x.invoke(L"fillRect"_k, {((v_o + v_S) - ((v_p + v_w) * v_S)), V(0), (v_w * v_S), v_span});
                    }
                }
                (v_x.at(L"globalAlpha"_k) = V(1));
                return {};
            });
            V v_vert = v_plate({(v_key + L"|v"_v), v_env, v_S, V(0), formula([=](Arguments args99) mutable -> V {
                V v_x = args99[0];
                V v_w = args99[1];
                V v_h = args99[2];
                return v_stripe({v_x, v_w, v_h});
            })});
            V v_hor = v_plate({(v_key + L"|h"_v), v_env, V(0), v_S, formula([=](Arguments args100) mutable -> V {
                V v_x = args100[0];
                V v_w = args100[1];
                V v_h = args100[2];
                v_x.invoke(L"transform"_k, {V(0), V(1), V(1), V(0), V(0), V(0)});
                v_stripe({v_x, v_h, v_w});
                return {};
            })});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            v_blit({v_ctx, v_env, v_vert, v_wrap({(((-v_t) * v_S) * V(0.035)), v_S}), V(0)});
            v_blit({v_ctx, v_env, v_hor, V(0), v_wrap({(((v_t * v_S) * V(0.025)) + (v_S * V(0.37))), v_S})});
            return {};
        })}
    })});
    v_bgReg({L"chevron"_v, record({
        {L"name"_k, L"山形"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args101) mutable -> V {
            V v_rng = args101[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"p"_k, v_rng.invoke(L"range"_k, {V(0.13), V(0.19)})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.28), V(0.42)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.055), V(0.075)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args102) mutable -> V {
            V v_env = args102[0];
            V v_P = args102[1];
            V v_ctx = args102[2];
            V item103 = v_env;
            V v_W = item103[L"W"_k];
            V v_H = item103[L"H"_k];
            V v_sc = item103[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_p = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.16);})(v_P[L"p"_k]));
            V v_D = (v_p * V(0.5));
            V v_A = (v_p * ([&](V t)->V{return bool(t) ? t : V(0.35);})(v_P[L"amp"_k]));
            V v_e = v_fadeIn({v_env, V(0.6)});
            V v_col = (v_P[L"acc"_k] ? v_tintC({v_sc, (([&](V t)->V{return bool(t) ? t : V(0.065);})(v_P[L"k"_k]) * V(1.7))}) : v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.065);})(v_P[L"k"_k])}));
            V v_key = (L"chev|"_v + string(v_col) + L"|"_v + string(v_p.invoke(L"toFixed"_k, {V(2)})) + L"|"_v + string(v_A.invoke(L"toFixed"_k, {V(2)})));
            V v_pl = v_plate({v_key, v_env, v_p, v_D, formula([=](Arguments args104) mutable -> V {
                V v_x = args104[0];
                V v_w = args104[1];
                V v_h = args104[2];
                return v_fillTile({v_x, v_tileCv({v_key, v_env, v_p, v_D, formula([=](Arguments args105) mutable -> V {
                    V v_y = args105[0];
                    (v_y.at(L"fillStyle"_k) = v_col);
                    v_y.invoke(L"beginPath"_k);
                    for(V v_j = (-V(2)); V(v_j <= V(3)); (v_j++)){
                        verifyBudget();
                        V v_y0 = ((v_j * v_D) + (v_A / V(2)));
                        v_pathPoly({v_y, list({list({(-V(1)), v_y0}), list({(v_p / V(2)), (v_y0 - v_A)}), list({(v_p + V(1)), v_y0}), list({(v_p + V(1)), (v_y0 + (v_D / V(2)))}), list({(v_p / V(2)), ((v_y0 - v_A) + (v_D / V(2)))}), list({(-V(1)), (v_y0 + (v_D / V(2)))})})});
                    }
                    v_y.invoke(L"fill"_k);
                    return {};
                })}), v_p, v_D, V(0), V(0), v_w, v_h});
            })});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            v_blit({v_ctx, v_env, v_pl, v_wrap({(((v_p / V(2)) - (v_W / V(2))) + ((V(std::sin(((v_t * V(0.3))).number())) * v_p) * V(0.1))), v_p}), v_wrap({(((((-v_t) * v_D) * V(0.4)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k])) + ((V(1) - v_e) * v_D)), v_D})});
            return {};
        })}
    })});
    v_bgReg({L"isoCubes"_v, record({
        {L"name"_k, L"立方体"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args106) mutable -> V {
            V v_rng = args106[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"s"_k, v_rng.invoke(L"range"_k, {V(0.055), V(0.075)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.11)})}, {L"spd"_k, ([&]()->V{V before26861=v_rng.invoke(L"range"_k, {V(0.2), V(0.35)});return before26861 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"l0"_k, v_rng.invoke(L"range"_k, {V(0), V(6.28)})}});
        })},
        {L"draw"_k, formula([=](Arguments args107) mutable -> V {
            V v_env = args107[0];
            V v_P = args107[1];
            V v_ctx = args107[2];
            V item108 = v_env;
            V v_W = item108[L"W"_k];
            V v_H = item108[L"H"_k];
            V v_sc = item108[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_s = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.065);})(v_P[L"s"_k]));
            V v_r3 = V(std::sqrt((V(3)).number()));
            V v_pw = (v_r3 * v_s);
            V v_ph = (V(3) * v_s);
            V v_e = v_fadeIn({v_env, V(0.6)});
            V v_col = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.09);})(v_P[L"k"_k])});
            V v_faces = list({L"top"_v, L"left"_v, L"right"_v}).invoke(L"map"_k, {formula([&](Arguments args109) mutable -> V {
                V v_f = args109[0];
                V v_fi = args109[1];
                V v_key = (L"iso|"_v + string(v_f) + L"|"_v + string(v_col) + L"|"_v + string(v_s.invoke(L"toFixed"_k, {V(2)})));
                return v_plate({v_key, v_env, v_pw, v_ph, formula([=](Arguments args110) mutable -> V {
                    V v_x = args110[0];
                    V v_w = args110[1];
                    V v_h = args110[2];
                    return v_fillTile({v_x, v_tileCv({v_key, v_env, v_pw, v_ph, formula([=](Arguments args111) mutable -> V {
                        V v_y = args111[0];
                        (v_y.at(L"fillStyle"_k) = v_col);
                        v_y.invoke(L"beginPath"_k);
                        for(V v_n2 = (-V(2)); V(v_n2 <= V(3)); (v_n2++)){
                            verifyBudget();
                            for(V v_n1 = (-V(3)); V(v_n1 <= V(3)); (v_n1++)){
                                verifyBudget();
                                V v_cx = ((v_n1 * v_pw) + ((v_n2 * v_pw) / V(2)));
                                V v_cy = ((v_n2 * V(1.5)) * v_s);
                                V v_T = list({v_cx, (v_cy - v_s)});
                                V v_UR = list({(v_cx + (v_pw / V(2))), (v_cy - (v_s / V(2)))});
                                V v_LR = list({(v_cx + (v_pw / V(2))), (v_cy + (v_s / V(2)))});
                                V v_B = list({v_cx, (v_cy + v_s)});
                                V v_LL = list({(v_cx - (v_pw / V(2))), (v_cy + (v_s / V(2)))});
                                V v_UL = list({(v_cx - (v_pw / V(2))), (v_cy - (v_s / V(2)))});
                                V v_C = list({v_cx, v_cy});
                                v_pathPoly({v_y, (V(v_fi == V(0)) ? list({v_T, v_UR, v_C, v_UL}) : (V(v_fi == V(1)) ? list({v_UL, v_C, v_B, v_LL}) : list({v_UR, v_LR, v_B, v_C})))});
                            }
                        }
                        v_y.invoke(L"fill"_k);
                        return {};
                    })}), v_pw, v_ph, V(0), V(0), v_w, v_h});
                })});
            })});
            V v_L = (([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"l0"_k]) + (v_t * ([&](V t)->V{return bool(t) ? t : V(0.25);})(v_P[L"spd"_k])));
            V v_dirs = list({((-V(3.141592653589793)) / V(2)), ((V(3.141592653589793) * V(5)) / V(6)), (V(3.141592653589793) / V(6))});
            V v_ox = v_wrap({((v_t * v_s) * V(0.25)), v_pw});
            V v_oy = v_wrap({((((v_t * v_s) * V(0.25)) / v_r3) * V(1.5)), v_ph});
            v_faces.invoke(L"forEach"_k, {formula([&](Arguments args112) mutable -> V {
                V v_cv = args112[0];
                V v_fi = args112[1];
                (v_ctx.at(L"globalAlpha"_k) = (v_e * (V(0.25) + (V(0.75) * (V(0.5) + (V(0.5) * V(std::cos(((v_L - v_dirs[v_fi])).number()))))))));
                v_blit({v_ctx, v_env, v_cv, v_ox, v_oy});
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"hexGrid"_v, record({
        {L"name"_k, L"六角格子"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args113) mutable -> V {
            V v_rng = args113[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"s"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.07)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.09), V(0.12)})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"ring"_v, L"ring"_v, L"sparkle"_v})})}});
        })},
        {L"draw"_k, formula([=](Arguments args114) mutable -> V {
            V v_env = args114[0];
            V v_P = args114[1];
            V v_ctx = args114[2];
            V item115 = v_env;
            V v_W = item115[L"W"_k];
            V v_H = item115[L"H"_k];
            V v_sc = item115[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_s = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.06);})(v_P[L"s"_k]));
            V v_r3 = V(std::sqrt((V(3)).number()));
            V v_e = v_fadeIn({v_env, V(0.7)});
            V v_cols = (V(std::ceil(((v_W / (v_r3 * v_s))).number())) + V(2));
            V v_rows = (V(std::ceil(((v_H / (V(1.5) * v_s))).number())) + V(2));
            V v_rr = (v_s * V(0.9));
            V v_cx0 = (v_W / V(2));
            V v_cy0 = (v_H / V(2));
            V v_lines = makePath();
            V v_lit = list({makePath(), makePath(), makePath()});
            V v_R = (V(std::hypot((v_W).number(), (v_H).number())) / V(2));
            V v_hex = formula([=](Arguments args116) mutable -> V {
                V v_p = args116[0];
                V v_x = args116[1];
                V v_y = args116[2];
                V v_r = args116[3];
                for(V v_m = V(0); V(v_m < V(6)); (v_m++)){
                    verifyBudget();
                    V v_a = (((v_m * V(60)) - V(30)) * v_DEG);
                    V v_px = (v_x + (V(std::cos((v_a).number())) * v_r));
                    V v_py = (v_y + (V(std::sin((v_a).number())) * v_r));
                    if(v_m){
                        v_p.invoke(L"lineTo"_k, {v_px, v_py});
                    }else{
                        v_p.invoke(L"moveTo"_k, {v_px, v_py});
                    }
                }
                v_p.invoke(L"closePath"_k);
                return {};
            });
            V v_tw = V(std::floor(((v_t * V(3))).number()));
            for(V v_j = (-V(1)); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                for(V v_i = (-V(1)); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_x = (((v_i + ((v_j & V(1)) ? V(0.5) : V(0))) * v_r3) * v_s);
                    V v_y = ((v_j * V(1.5)) * v_s);
                    V v_d = (V(std::hypot(((v_x - v_cx0)).number(), ((v_y - v_cy0)).number())) / v_R);
                    if(V(v_d > (v_e * V(1.2)))){
                        continue;
                    }
                    v_hex({v_lines, v_x, v_y, v_rr});
                    V v_v;
                    if(V(v_P[L"mode"_k] == L"sparkle"_v)){
                        (v_v = (V(root[L"r"_k]({v_sd, v_i, v_j, v_tw}) < V(0.05)) ? (V(1) - (v_fract({(v_t * V(3))}) * V(0.6))) : V(0)));
                    }else{
                        (v_v = (V(std::pow(((V(0.5) + (V(0.5) * V(std::cos(((((v_d * V(3.2)) - (v_t * V(0.55))) * v_TAU)).number()))))).number(), (V(6)).number())) * (V(0.6) + (V(0.4) * root[L"r"_k]({v_sd, v_i, v_j})))));
                    }
                    if(V(v_v > V(0.2))){
                        v_hex({v_lit[(V(v_v > V(0.75)) ? V(2) : (V(v_v > V(0.45)) ? V(1) : V(0)))], v_x, v_y, (v_rr * V(0.86))});
                    }
                }
            }
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_P[L"k"_k]);
            (v_ctx.at(L"strokeStyle"_k) = v_layC({v_sc, v_k}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.0022))}));
            v_ctx.invoke(L"stroke"_k, {v_lines});
            list({V(0.5), V(1), V(1.6)}).invoke(L"forEach"_k, {formula([&](Arguments args117) mutable -> V {
                V v_m = args117[0];
                V v_l = args117[1];
                (v_ctx.at(L"fillStyle"_k) = v_tintC({v_sc, (v_k * v_m)}));
                v_ctx.invoke(L"fill"_k, {v_lit[v_l]});
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"triTess"_v, record({
        {L"name"_k, L"三角モザイク"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args118) mutable -> V {
            V v_rng = args118[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.15)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.1)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}});
        })},
        {L"draw"_k, formula([=](Arguments args119) mutable -> V {
            V v_env = args119[0];
            V v_P = args119[1];
            V v_ctx = args119[2];
            V item120 = v_env;
            V v_W = item120[L"W"_k];
            V v_H = item120[L"H"_k];
            V v_sc = item120[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_a = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.12);})(v_P[L"a"_k]));
            V v_h = ((v_a * V(std::sqrt((V(3)).number()))) / V(2));
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_paths = list({makePath(), makePath(), makePath(), makePath()});
            V v_cols = (V(std::ceil(((v_W / v_a)).number())) + V(2));
            V v_rows = (V(std::ceil(((v_H / v_h)).number())) + V(1));
            V v_sweep = ((v_wrap({(v_t * V(0.07)), V(1.6)}) - V(0.3)) * (v_W + v_H));
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                for(V v_i = (-V(1)); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_y0 = (v_r * v_h);
                    V v_y1 = (v_y0 + v_h);
                    V v_off = ((v_r & V(1)) ? (v_a / V(2)) : V(0));
                    for(V v_up = V(0); V(v_up < V(2)); (v_up++)){
                        verifyBudget();
                        V v_x0 = (((v_i * v_a) + v_off) + (v_up ? (v_a / V(2)) : V(0)));
                        V v_tri = (v_up ? list({list({v_x0, v_y1}), list({(v_x0 + v_a), v_y1}), list({(v_x0 + (v_a / V(2))), v_y0})}) : list({list({v_x0, v_y0}), list({(v_x0 + v_a), v_y0}), list({(v_x0 + (v_a / V(2))), v_y1})}));
                        V v_gx = (v_x0 + (v_a / V(2)));
                        V v_gy = (v_up ? (v_y0 + (v_h * V(0.66))) : (v_y0 + (v_h * V(0.33))));
                        V v_v = v_fbm2({(((v_gx / v_U) * V(1.6)) + (v_t * V(0.12))), (((v_gy / v_U) * V(1.6)) - (v_t * V(0.07))), v_sd, V(2)});
                        (v_v += (V(0.35) * V(std::exp(((-V(std::pow(((((v_gx + v_gy) - v_sweep) / (v_U * V(0.35)))).number(), (V(2)).number())))).number()))));
                        (v_v = ((v_v * v_e) + ((root[L"r"_k]({v_sd, v_r, v_i, v_up}) - V(0.5)) * V(0.12))));
                        V v_lv = (V(v_v > V(0.78)) ? V(3) : (V(v_v > V(0.62)) ? V(2) : (V(v_v > V(0.46)) ? V(1) : (V(v_v > V(0.3)) ? V(0) : (-V(1))))));
                        if(V(v_lv < V(0))){
                            continue;
                        }
                        V v_p = v_paths[v_lv];
                        v_p.invoke(L"moveTo"_k, {v_tri[V(0)][V(0)], v_tri[V(0)][V(1)]});
                        v_p.invoke(L"lineTo"_k, {v_tri[V(1)][V(0)], v_tri[V(1)][V(1)]});
                        v_p.invoke(L"lineTo"_k, {v_tri[V(2)][V(0)], v_tri[V(2)][V(1)]});
                        v_p.invoke(L"closePath"_k);
                    }
                }
            }
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.085);})(v_P[L"k"_k]);
            V v_cf = (v_P[L"acc"_k] ? v_tintC : v_layC);
            list({V(0.35), V(0.65), V(1), V(1.45)}).invoke(L"forEach"_k, {formula([&](Arguments args121) mutable -> V {
                V v_m = args121[0];
                V v_l = args121[1];
                (v_ctx.at(L"fillStyle"_k) = (([&](V t)->V{return bool(t) ? v_P[L"acc"_k] : t;})(V(v_l == V(3))) ? v_tintC({v_sc, ((v_k * v_m) * V(1.4))}) : v_cf({v_sc, (v_k * v_m)})));
                v_ctx.invoke(L"fill"_k, {v_paths[v_l]});
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"moire"_v, record({
        {L"name"_k, L"モアレ"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args122) mutable -> V {
            V v_rng = args122[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"gap"_k, v_rng.invoke(L"range"_k, {V(0.016), V(0.022)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.11)})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.09)})}});
        })},
        {L"draw"_k, formula([=](Arguments args123) mutable -> V {
            V v_env = args123[0];
            V v_P = args123[1];
            V v_ctx = args123[2];
            V item124 = v_env;
            V v_W = item124[L"W"_k];
            V v_H = item124[L"H"_k];
            V v_sc = item124[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_U = v_Umin({v_env});
            V v_gap = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.018);})(v_P[L"gap"_k]));
            V v_amp = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_P[L"amp"_k]));
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_s = (([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]) % V(17));
            V v_col = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_P[L"k"_k])});
            V v_M = (v_amp * V(2.2));
            V v_pl = v_plate({(L"moi|"_v + string(v_col) + L"|"_v + string(v_gap.invoke(L"toFixed"_k, {V(2)})) + L"|"_v + string(v_M.invoke(L"toFixed"_k, {V(1)}))), v_env, (v_M * V(2)), (v_M * V(2)), formula([=](Arguments args125) mutable -> V {
                V v_x = args125[0];
                V v_w = args125[1];
                V v_h = args125[2];
                V v_cx = (v_w / V(2));
                V v_cy = (v_h / V(2));
                V v_Rm = (V(std::hypot((v_w).number(), (v_h).number())) / V(2));
                (v_x.at(L"lineWidth"_k) = (v_gap * V(0.42)));
                (v_x.at(L"strokeStyle"_k) = v_col);
                v_x.invoke(L"beginPath"_k);
                for(V v_r = v_gap; V(v_r < v_Rm); (v_r += v_gap)){
                    verifyBudget();
                    v_x.invoke(L"moveTo"_k, {(v_cx + v_r), v_cy});
                    v_x.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), v_TAU});
                }
                v_x.invoke(L"stroke"_k);
                return {};
            })});
            V v_cs = list({list({(v_amp * V(std::sin((((v_t * V(0.33)) + v_s)).number()))), ((v_amp * V(0.7)) * V(std::cos((((v_t * V(0.27)) + v_s)).number())))}), list({((-v_amp) * V(std::sin(((((v_t * V(0.29)) + v_s) + V(1))).number()))), (((-v_amp) * V(0.7)) * V(std::cos(((((v_t * V(0.37)) + v_s) + V(2))).number())))})});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            V sourceentry126 = v_cs;
            for(V entry126 : sourceentry126.each()){
                verifyBudget();
                V item127 = entry126;
                V v_dx = item127[0u];
                V v_dy = item127[1u];
                v_blit({v_ctx, v_env, v_pl, (v_M - v_dx), (v_M - v_dy)});
            }
            return {};
        })}
    })});
    v_bgReg({L"squareTunnel"_v, record({
        {L"name"_k, L"四角トンネル"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args128) mutable -> V {
            V v_rng = args128[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"r"_k, v_rng.invoke(L"range"_k, {V(1.22), V(1.32)})}, {L"twist"_k, ([&]()->V{V before32888=v_rng.invoke(L"range"_k, {V(3), V(7)});return before32888 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.35), V(0.6)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.07)})}});
        })},
        {L"draw"_k, formula([=](Arguments args129) mutable -> V {
            V v_env = args129[0];
            V v_P = args129[1];
            V v_ctx = args129[2];
            V item130 = v_env;
            V v_W = item130[L"W"_k];
            V v_H = item130[L"H"_k];
            V v_sc = item130[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_U = v_Umin({v_env});
            V v_r = ([&](V t)->V{return bool(t) ? t : V(1.26);})(v_P[L"r"_k]);
            V v_lr = V(std::log((v_r).number()));
            V v_e = v_fadeIn({v_env, V(0.5)});
            V v_z = ((v_t * ([&](V t)->V{return bool(t) ? t : V(0.45);})(v_P[L"spd"_k])) + ((V(1) - v_e) * V(1.5)));
            V v_S0 = (v_U * V(0.08));
            V v_maxS = (V(std::hypot((v_W).number(), (v_H).number())) * V(1.05));
            V v_nLo = (V(std::floor(((v_z - (V(std::log(((v_maxS / v_S0)).number())) / v_lr))).number())) - V(2));
            (v_nLo -= (((v_nLo % V(2)) + V(2)) % V(2)));
            V v_nHi = V(std::ceil(((v_z - (V(std::log((((v_U * V(0.035)) / v_S0)).number())) / v_lr))).number()));
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"beginPath"_k);
            for(V v_n = v_nLo; ([&](V t)->V{return bool(t) ? V((v_n - v_nLo) < V(60)) : t;})(V(v_n <= v_nHi)); (v_n++)){
                verifyBudget();
                V v_hs = (v_S0 * V(std::pow((v_r).number(), ((v_z - v_n)).number())));
                V v_a = ((((v_z - v_n) * ([&](V t)->V{return bool(t) ? t : V(5);})(v_P[L"twist"_k])) + (v_t * V(4))) * v_DEG);
                V v_c = (V(std::cos((v_a).number())) * v_hs);
                V v_s = (V(std::sin((v_a).number())) * v_hs);
                v_ctx.invoke(L"moveTo"_k, {(v_c - v_s), (v_s + v_c)});
                v_ctx.invoke(L"lineTo"_k, {((-v_c) - v_s), ((-v_s) + v_c)});
                v_ctx.invoke(L"lineTo"_k, {((-v_c) + v_s), ((-v_s) - v_c)});
                v_ctx.invoke(L"lineTo"_k, {(v_c + v_s), (v_s - v_c)});
                v_ctx.invoke(L"closePath"_k);
            }
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.06);})(v_P[L"k"_k])}));
            v_ctx.invoke(L"fill"_k, {L"evenodd"_v});
            return {};
        })}
    })});
    v_bgReg({L"spiralArms"_v, record({
        {L"name"_k, L"渦巻き"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args131) mutable -> V {
            V v_rng = args131[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(6)})}, {L"b"_k, v_rng.invoke(L"range"_k, {V(0.26), V(0.38)})}, {L"spd"_k, ([&]()->V{V before34128=v_rng.invoke(L"range"_k, {V(0.14), V(0.24)});return before34128 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.055), V(0.075)})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.56)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args132) mutable -> V {
            V v_env = args132[0];
            V v_P = args132[1];
            V v_ctx = args132[2];
            V item133 = v_env;
            V v_W = item133[L"W"_k];
            V v_H = item133[L"H"_k];
            V v_sc = item133[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_U = v_Umin({v_env});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(4);})(v_P[L"n"_k]);
            V v_b = ([&](V t)->V{return bool(t) ? t : V(0.32);})(v_P[L"b"_k]);
            V v_e = v_fadeIn({v_env, V(0.7)});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_P[L"cy"_k]));
            V v_r0 = (v_U * V(0.09));
            V v_Rm = (V(std::hypot((v_W).number(), (v_H).number())) * V(0.62));
            V v_thMax = (V(std::log(((v_Rm / v_r0)).number())) / v_b);
            V v_w = (V(3.141592653589793) / v_n);
            V v_steps = V(72);
            V v_rot = ((v_t * ([&](V t)->V{return bool(t) ? t : V(0.18);})(v_P[L"spd"_k])) + (((V(1) - v_e) * V(1.2)) * sign(([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"spd"_k]))));
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.065);})(v_P[L"k"_k])}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_base = (v_rot + ((v_k * v_TAU) / v_n));
                for(V v_i = V(0); V(v_i <= v_steps); (v_i++)){
                    verifyBudget();
                    V v_th = ((v_thMax * v_i) / v_steps);
                    V v_r = ((v_r0 * V(std::exp(((v_b * v_th)).number()))) * (V(0.4) + (V(0.6) * v_e)));
                    V v_a = (v_base + v_th);
                    (v_i ? v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r))}) : v_ctx.invoke(L"moveTo"_k, {(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r))}));
                }
                for(V v_i = v_steps; V(v_i >= V(0)); (v_i--)){
                    verifyBudget();
                    V v_th = ((v_thMax * v_i) / v_steps);
                    V v_r = ((v_r0 * V(std::exp(((v_b * v_th)).number()))) * (V(0.4) + (V(0.6) * v_e)));
                    V v_a = ((v_base + v_th) + v_w);
                    v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r))});
                }
                v_ctx.invoke(L"closePath"_k);
            }
            v_ctx.invoke(L"fill"_k);
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, (v_U * V(0.42))});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_sc[L"bg"_k], V(0.8)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_sc[L"bg"_k], V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {(v_cx - (v_U * V(0.42))), (v_cy - (v_U * V(0.42))), (v_U * V(0.84)), (v_U * V(0.84))});
            return {};
        })}
    })});
    V v_MS = list({list({}), list({list({V(3), V(2)})}), list({list({V(2), V(1)})}), list({list({V(3), V(1)})}), list({list({V(0), V(1)})}), list({list({V(0), V(1)}), list({V(3), V(2)})}), list({list({V(0), V(2)})}), list({list({V(3), V(0)})}), list({list({V(3), V(0)})}), list({list({V(0), V(2)})}), list({list({V(3), V(0)}), list({V(2), V(1)})}), list({list({V(0), V(1)})}), list({list({V(3), V(1)})}), list({list({V(2), V(1)})}), list({list({V(3), V(2)})}), list({})});
    v_bgReg({L"topoLines"_v, record({
        {L"name"_k, L"等高線"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args134) mutable -> V {
            V v_rng = args134[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(10), V(14)})}, {L"fs"_k, v_rng.invoke(L"range"_k, {V(1.2), V(1.7)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.11), V(0.15)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args135) mutable -> V {
            V v_env = args135[0];
            V v_P = args135[1];
            V v_ctx = args135[2];
            V item136 = v_env;
            V v_W = item136[L"W"_k];
            V v_H = item136[L"H"_k];
            V v_sc = item136[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_cell = (v_U / V(24));
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_nx = (V(std::ceil(((v_W / v_cell)).number())) + V(1));
            V v_ny = (V(std::ceil(((v_H / v_cell)).number())) + V(1));
            V v_fs = (([&](V t)->V{return bool(t) ? t : V(1.4);})(v_P[L"fs"_k]) / v_U);
            V v_f = array((v_nx * v_ny));
            for(V v_j = V(0); V(v_j < v_ny); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_nx); (v_i++)){
                    verifyBudget();
                    V v_X = ((v_i * v_cell) * v_fs);
                    V v_Y = ((v_j * v_cell) * v_fs);
                    V v_rx = ((v_X * V(0.8)) - (v_Y * V(0.6)));
                    V v_ry = ((v_X * V(0.6)) + (v_Y * V(0.8)));
                    V v_v = v_fbm2({((v_rx + (v_t * V(0.035))) + (V(0.35) * v_noise2({(v_ry * V(0.7)), (v_rx * V(0.7)), (v_sd + V(5))}))), (v_ry - (v_t * V(0.025))), v_sd, V(3)});
                    (v_f.at(((v_j * v_nx) + v_i)) = v_clamp({(((v_v - V(0.5)) * V(2.1)) + V(0.5)), (-V(0.2)), V(1.2)}));
                }
            }
            V v_n = ([&](V t)->V{return bool(t) ? t : V(12);})(v_P[L"n"_k]);
            V v_d = (V(1) / v_n);
            V v_z = ((v_t * V(0.06)) + ((V(1) - v_e) * V(2)));
            V v_lines = makePath();
            V v_major = makePath();
            for(V v_m = (-V(1)); V(v_m <= (v_n + V(1))); (v_m++)){
                verifyBudget();
                V v_L = ((v_m + v_fract({v_z})) * v_d);
                V v_g = (v_m - V(std::floor((v_z).number())));
                V v_p = (V((((v_g % V(4)) + V(4)) % V(4)) == V(0)) ? v_major : v_lines);
                for(V v_j = V(0); V(v_j < (v_ny - V(1))); (v_j++)){
                    verifyBudget();
                    for(V v_i = V(0); V(v_i < (v_nx - V(1))); (v_i++)){
                        verifyBudget();
                        V v_a = v_f[((v_j * v_nx) + v_i)];
                        V v_b = v_f[(((v_j * v_nx) + v_i) + V(1))];
                        V v_c = v_f[((((v_j + V(1)) * v_nx) + v_i) + V(1))];
                        V v_dd = v_f[(((v_j + V(1)) * v_nx) + v_i)];
                        V v_idx = ((((V(v_a > v_L) ? V(8) : V(0)) | (V(v_b > v_L) ? V(4) : V(0))) | (V(v_c > v_L) ? V(2) : V(0))) | (V(v_dd > v_L) ? V(1) : V(0)));
                        if(([&](V t)->V{return bool(t) ? t : V(v_idx == V(15));})(V(v_idx == V(0)))){
                            continue;
                        }
                        V v_pt = formula([=](Arguments args137) mutable -> V {
                            V v_ed = args137[0];
                            return (V(v_ed == V(0)) ? list({(v_i + ((v_L - v_a) / (v_b - v_a))), v_j}) : (V(v_ed == V(1)) ? list({(v_i + V(1)), (v_j + ((v_L - v_b) / (v_c - v_b)))}) : (V(v_ed == V(2)) ? list({(v_i + ((v_L - v_dd) / (v_c - v_dd))), (v_j + V(1))}) : list({v_i, (v_j + ((v_L - v_a) / (v_dd - v_a)))}))));
                        });
                        V sourceentry138 = v_MS[v_idx];
                        for(V entry138 : sourceentry138.each()){
                            verifyBudget();
                            V item139 = entry138;
                            V v_e0 = item139[0u];
                            V v_e1 = item139[1u];
                            V v_p0 = v_pt({v_e0});
                            V v_p1 = v_pt({v_e1});
                            v_p.invoke(L"moveTo"_k, {(v_p0[V(0)] * v_cell), (v_p0[V(1)] * v_cell)});
                            v_p.invoke(L"lineTo"_k, {(v_p1[V(0)] * v_cell), (v_p1[V(1)] * v_cell)});
                        }
                    }
                }
            }
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.13);})(v_P[L"k"_k]);
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_layC({v_sc, v_k}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.0018))}));
            v_ctx.invoke(L"stroke"_k, {v_lines});
            (v_ctx.at(L"strokeStyle"_k) = (v_P[L"acc"_k] ? v_tintC({v_sc, (v_k * V(2.2))}) : v_layC({v_sc, (v_k * V(1.6))})));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1.5), (v_U * V(0.0036))}));
            v_ctx.invoke(L"stroke"_k, {v_major});
            return {};
        })}
    })});
    v_bgReg({L"ridgePlot"_v, record({
        {L"name"_k, L"稜線グラフ"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args140) mutable -> V {
            V v_rng = args140[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(18), V(26)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.15), V(0.2)})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.1)})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"center"_v, L"wide"_v})})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.18), V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args141) mutable -> V {
            V v_env = args141[0];
            V v_P = args141[1];
            V v_ctx = args141[2];
            V item142 = v_env;
            V v_W = item142[L"W"_k];
            V v_H = item142[L"H"_k];
            V v_sc = item142[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(22);})(v_P[L"n"_k]);
            V v_e = v_fadeIn({v_env, V(1)});
            V v_x0 = (v_W * V(0.06));
            V v_x1 = (v_W * V(0.94));
            V v_y0 = (v_H * V(0.2));
            V v_y1 = (v_H * V(0.94));
            V v_gap = ((v_y1 - v_y0) / (v_n - V(1)));
            V v_m = v_clamp({round(((v_x1 - v_x0) / (v_U * V(0.012)))), V(60), V(170)});
            V v_amp = ((v_H * ([&](V t)->V{return bool(t) ? t : V(0.085);})(v_P[L"amp"_k])) * (V(v_W < v_H) ? V(0.6) : V(1)));
            V v_lc = v_layC({v_sc, ([&](V t)->V{return bool(t) ? t : V(0.17);})(v_P[L"k"_k])});
            V v_fillC = root[L"rgba"_k]({v_sc[L"bg"_k], (([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_env[L"st"_k][L"texture"_k][L"paper"_k] > V(0.5)) : t;})(v_env[L"st"_k][L"texture"_k]);})(v_sc[L"paper"_k]) ? V(0.72) : V(0.9))});
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.0022))}));
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            (v_ctx.at(L"strokeStyle"_k) = v_lc);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_base = (v_y0 + (v_i * v_gap));
                V v_grow = v_E[L"outCubic"_k]({v_clamp({((v_e * V(1.6)) - ((v_i / v_n) * V(0.6)))})});
                V v_pts = list({});
                for(V v_j = V(0); V(v_j <= v_m); (v_j++)){
                    verifyBudget();
                    V v_u = (v_j / v_m);
                    V v_x = v_lerp({v_x0, v_x1, v_u});
                    V v_env1 = (V(v_P[L"mode"_k] == L"wide"_v) ? (V(0.3) + (V(0.7) * V(std::pow((V(std::sin(((V(3.141592653589793) * v_u)).number()))).number(), (V(2)).number())))) : (V(0.08) + (V(0.92) * V(std::exp(((-V(std::pow((((v_u - V(0.5)) / V(0.16))).number(), (V(2)).number())))).number())))));
                    V v_v = V(std::pow(((V(0.5) + (V(0.5) * v_fbm1({(((v_u * V(7)) + (v_t * ([&](V t)->V{return bool(t) ? t : V(0.24);})(v_P[L"spd"_k]))) + (v_i * V(0.41))), (v_sd + (v_i * V(7))), V(3)})))).number(), (V(2.4)).number()));
                    v_pts.invoke(L"push"_k, {list({v_x, ((v_base - ((((v_amp * v_env1) * v_v) * V(2.2)) * v_grow)) - ((v_H * V(0.002)) * root[L"noise1"_k]({((v_u * V(40)) + v_i), v_sd})))})});
                }
                (v_ctx.at(L"fillStyle"_k) = v_fillC);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {v_x0, (v_base + V(1))});
                V sourceentry143 = v_pts;
                for(V entry143 : sourceentry143.each()){
                    verifyBudget();
                    V v_p = entry143;
                    v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]});
                }
                v_ctx.invoke(L"lineTo"_k, {v_x1, (v_base + V(1))});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_pts.invoke(L"forEach"_k, {formula([&](Arguments args144) mutable -> V {
                    V v_p = args144[0];
                    V v_q = args144[1];
                    return (v_q ? v_ctx.invoke(L"lineTo"_k, {v_p[V(0)], v_p[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
                })});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_bgReg({L"starfield"_v, record({
        {L"name"_k, L"星空"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args145) mutable -> V {
            V v_rng = args145[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"ang"_k, ([&]()->V{V before39755=v_rng.invoke(L"range"_k, {(-V(0.3)), V(0.3)});return before39755 + (v_rng.invoke(L"chance"_k, {V(0.5)}) ? V(3.141592653589793) : V(0));}())}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.8), V(1.3)})}, {L"shoot"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"draw"_k, formula([=](Arguments args146) mutable -> V {
            V v_env = args146[0];
            V v_P = args146[1];
            V v_ctx = args146[2];
            V item147 = v_env;
            V v_W = item147[L"W"_k];
            V v_H = item147[L"H"_k];
            V v_sc = item147[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_col = (v_dk ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.92)}) : (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.78)) ? L"#FFFFFF"_v : v_layC({v_sc, V(0.5)})));
            V v_area = V(std::sqrt((((v_W * v_H) / (V(1920) * V(1080)))).number()));
            V v_vx = V(std::cos((([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"ang"_k])).number()));
            V v_vy = V(std::sin((([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"ang"_k])).number()));
            V v_spd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"spd"_k]);
            V v_layers = list({list({V(90), V(0.0013), V(0.006), V(0.45)}), list({V(46), V(0.002), V(0.018), V(0.65)}), list({V(18), V(0.0032), V(0.045), V(0.85)})});
            (v_ctx.at(L"fillStyle"_k) = v_col);
            v_layers.invoke(L"forEach"_k, {formula([&](Arguments args148) mutable -> V {
                V item149 = args148[0];
                V v_cnt = item149[0u];
                V v_rad = item149[1u];
                V v_sp = item149[2u];
                V v_aB = item149[3u];
                V v_l = args148[1];
                V v_n = round((v_cnt * v_area));
                V v_v = ((v_U * v_sp) * v_spd);
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_x = (v_wrap({(((root[L"r"_k]({v_sd, v_l, v_i, V(1)}) * v_W) * V(1.1)) + ((v_t * v_v) * v_vx)), (v_W * V(1.1))}) - (v_W * V(0.05)));
                    V v_y = (v_wrap({(((root[L"r"_k]({v_sd, v_l, v_i, V(2)}) * v_H) * V(1.1)) + ((v_t * v_v) * v_vy)), (v_H * V(1.1))}) - (v_H * V(0.05)));
                    V v_r = ((v_U * v_rad) * (V(0.6) + (V(0.8) * root[L"r"_k]({v_sd, v_l, v_i, V(3)}))));
                    V v_tw = (V(0.5) + (V(0.5) * V(std::sin((((v_t * (V(1.1) + (V(2.6) * root[L"r"_k]({v_sd, v_l, v_i, V(4)})))) + (v_i * V(1.7)))).number()))));
                    V v_a = (((v_aB * (V(0.45) + (V(0.55) * v_tw))) * v_e) * (v_dk ? V(1) : V(0.65)));
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    if(V(v_l < V(2))){
                        v_ctx.invoke(L"fillRect"_k, {(v_x - v_r), (v_y - v_r), (v_r * V(2)), (v_r * V(2))});
                    }else{
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
                        v_ctx.invoke(L"fill"_k);
                        if(V(root[L"r"_k]({v_sd, v_l, v_i, V(5)}) < V(0.5))){
                            (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.5)));
                            V v_L = (v_r * (V(4) + (V(3) * v_tw)));
                            V v_th = maximum({V(0.6), (v_r * V(0.25))});
                            v_ctx.invoke(L"fillRect"_k, {(v_x - v_L), (v_y - (v_th / V(2))), (v_L * V(2)), v_th});
                            v_ctx.invoke(L"fillRect"_k, {(v_x - (v_th / V(2))), (v_y - v_L), v_th, (v_L * V(2))});
                        }
                    }
                }
                return {};
            })});
            if(V(v_P[L"shoot"_k] != V(false))){
                V v_per = V(3.4);
                V v_idx = V(std::floor(((v_t / v_per)).number()));
                V v_age = ((v_t - (v_idx * v_per)) - (root[L"r"_k]({v_sd, v_idx, V(8)}) * V(1.5)));
                if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_sd, v_idx, V(9)}) < V(0.85)) : t;})(([&](V t)->V{return bool(t) ? V(v_age < V(0.75)) : t;})(V(v_age > V(0))))){
                    V v_q = (v_age / V(0.75));
                    V v_sx = (v_W * root[L"rr"_k]({V(0.15), V(0.7), v_sd, v_idx, V(1)}));
                    V v_sy = (v_H * root[L"rr"_k]({V(0.05), V(0.35), v_sd, v_idx, V(2)}));
                    V v_ang = ((root[L"rr"_k]({V(20), V(38), v_sd, v_idx, V(3)}) * v_DEG) * (V(root[L"r"_k]({v_sd, v_idx, V(4)}) < V(0.5)) ? V(1) : (-V(1))));
                    V v_dx = (V(std::cos((v_ang).number())) * (V(v_ang < V(0)) ? (-V(1)) : V(1)));
                    V v_dy = V(std::abs((V(std::sin((v_ang).number()))).number()));
                    V v_L = (v_U * V(0.55));
                    V v_hx = (v_sx + ((v_dx * v_L) * v_E[L"outQuad"_k]({v_q})));
                    V v_hy = (v_sy + ((v_dy * v_L) * v_E[L"outQuad"_k]({v_q})));
                    V v_tl = ((v_U * V(0.16)) * V(std::sin(((V(3.141592653589793) * v_q)).number())));
                    V v_g = v_ctx.invoke(L"createLinearGradient"_k, {v_hx, v_hy, (v_hx - (v_dx * v_tl)), (v_hy - (v_dy * v_tl))});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, ((V(0.8) * v_e) * (V(1) - (v_q * V(0.6))))})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, V(0)})});
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    (v_ctx.at(L"strokeStyle"_k) = v_g);
                    (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.002))}));
                    (v_ctx.at(L"lineCap"_k) = L"round"_v);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {v_hx, v_hy});
                    v_ctx.invoke(L"lineTo"_k, {(v_hx - (v_dx * v_tl)), (v_hy - (v_dy * v_tl))});
                    v_ctx.invoke(L"stroke"_k);
                }
            }
            return {};
        })}
    })});
    v_bgReg({L"nightMoon"_v, record({
        {L"name"_k, L"月夜"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args150) mutable -> V {
            V v_rng = args150[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"R"_k, v_rng.invoke(L"range"_k, {V(0.11), V(0.15)})}, {L"phase"_k, v_rng.invoke(L"pick"_k, {list({L"full"_v, L"crescent"_v, L"crescent"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.18), V(0.26)})}});
        })},
        {L"draw"_k, formula([=](Arguments args151) mutable -> V {
            V v_env = args151[0];
            V v_P = args151[1];
            V v_ctx = args151[2];
            V item152 = v_env;
            V v_W = item152[L"W"_k];
            V v_H = item152[L"H"_k];
            V v_sc = item152[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_fadeIn({v_env, V(1.2)});
            V v_side = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"side"_k]);
            V v_port = V(v_H > v_W);
            V v_R = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.13);})(v_P[L"R"_k]));
            V v_mx = (v_W * (V(0.5) + (v_side * (v_port ? V(0.2) : V(0.3)))));
            V v_my = ((v_H * (v_port ? V(0.2) : V(0.27))) + (((V(1) - v_e) * v_H) * V(0.06)));
            V v_moonC = (v_dk ? root[L"mix"_k]({v_sc[L"bg"_k], (V(v_glowOf({v_sc}) == v_sc[L"fg"_k]) ? v_sc[L"fg"_k] : root[L"mix"_k]({v_sc[L"fg"_k], v_glowOf({v_sc}), V(0.3)})), ([&](V t)->V{return bool(t) ? t : V(0.22);})(v_P[L"k"_k])}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#FFFFFF"_v, V(0.55)}));
            V v_haloC = (v_dk ? v_moonC : root[L"mix"_k]({v_sc[L"bg"_k], L"#FFFFFF"_v, V(0.7)}));
            V v_nS = round((V(28) * V(std::sqrt((((v_W * v_H) / (V(1920) * V(1080)))).number()))));
            (v_ctx.at(L"fillStyle"_k) = (v_dk ? v_layC({v_sc, V(0.55)}) : v_layC({v_sc, V(0.2)})));
            for(V v_i = V(0); V(v_i < v_nS); (v_i++)){
                verifyBudget();
                V v_x = (root[L"r"_k]({v_sd, v_i, V(1)}) * v_W);
                V v_y = ((root[L"r"_k]({v_sd, v_i, V(2)}) * v_H) * V(0.62));
                V v_r = (v_U * root[L"rr"_k]({V(0.001), V(0.0024), v_sd, v_i, V(3)}));
                if(V(V(std::hypot(((v_x - v_mx)).number(), ((v_y - v_my)).number())) < (v_R * V(2.2)))){
                    continue;
                }
                (v_ctx.at(L"globalAlpha"_k) = (v_e * (V(0.2) + (V(0.4) * (V(0.5) + (V(0.5) * V(std::sin((((v_t * root[L"rr"_k]({V(0.8), V(2.4), v_sd, v_i, V(4)})) + v_i)).number()))))))));
                v_ctx.invoke(L"fillRect"_k, {(v_x - v_r), (v_y - v_r), (v_r * V(2)), (v_r * V(2))});
            }
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            V v_br = (V(0.9) + (V(0.1) * V(std::sin(((v_t * V(0.7))).number()))));
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_mx, v_my, (v_R * V(0.9)), v_mx, v_my, (v_R * V(3.4))});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_haloC, ((v_dk ? V(0.35) : V(0.5)) * v_br)})});
            v_g.invoke(L"addColorStop"_k, {V(0.3), root[L"rgba"_k]({v_haloC, ((v_dk ? V(0.1) : V(0.18)) * v_br)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_haloC, V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {(v_mx - (v_R * V(3.4))), (v_my - (v_R * V(3.4))), (v_R * V(6.8)), (v_R * V(6.8))});
            v_ctx.invoke(L"save"_k);
            if(V(v_P[L"phase"_k] == L"crescent"_v)){
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(v_mx - (v_R * V(2))), (v_my - (v_R * V(2))), (v_R * V(4)), (v_R * V(4))});
                v_ctx.invoke(L"arc"_k, {(v_mx + ((v_side * v_R) * V(0.42))), (v_my - (v_R * V(0.22))), (v_R * V(0.9)), V(0), v_TAU});
                v_ctx.invoke(L"clip"_k, {L"evenodd"_v});
            }
            (v_ctx.at(L"fillStyle"_k) = v_moonC);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_mx, v_my, v_R, V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            if(V(v_P[L"phase"_k] != L"crescent"_v)){
                (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_moonC, v_sc[L"bg"_k], V(0.22)}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(0); V(v_i < V(6)); (v_i++)){
                    verifyBudget();
                    V v_a = (root[L"r"_k]({v_sd, v_i, V(11)}) * v_TAU);
                    V v_d = ((v_R * V(std::sqrt((root[L"r"_k]({v_sd, v_i, V(12)})).number()))) * V(0.7));
                    V v_cr = (v_R * root[L"rr"_k]({V(0.08), V(0.2), v_sd, v_i, V(13)}));
                    v_ctx.invoke(L"moveTo"_k, {((v_mx + (V(std::cos((v_a).number())) * v_d)) + v_cr), (v_my + (V(std::sin((v_a).number())) * v_d))});
                    v_ctx.invoke(L"arc"_k, {(v_mx + (V(std::cos((v_a).number())) * v_d)), (v_my + (V(std::sin((v_a).number())) * v_d)), v_cr, V(0), v_TAU});
                }
                v_ctx.invoke(L"fill"_k);
            }
            v_ctx.invoke(L"restore"_k);
            V v_cloudC = (v_dk ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.07)}) : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.05)}));
            V v_cap = formula([=](Arguments args153) mutable -> V {
                V v_x = args153[0];
                V v_y = args153[1];
                V v_w = args153[2];
                V v_h = args153[3];
                v_ctx.invoke(L"moveTo"_k, {(v_x + (v_h / V(2))), v_y});
                v_ctx.invoke(L"lineTo"_k, {((v_x + v_w) - (v_h / V(2))), v_y});
                v_ctx.invoke(L"arc"_k, {((v_x + v_w) - (v_h / V(2))), (v_y + (v_h / V(2))), (v_h / V(2)), ((-V(3.141592653589793)) / V(2)), (V(3.141592653589793) / V(2))});
                v_ctx.invoke(L"lineTo"_k, {(v_x + (v_h / V(2))), (v_y + v_h)});
                v_ctx.invoke(L"arc"_k, {(v_x + (v_h / V(2))), (v_y + (v_h / V(2))), (v_h / V(2)), (V(3.141592653589793) / V(2)), (V(3.141592653589793) * V(1.5))});
                v_ctx.invoke(L"closePath"_k);
                return {};
            });
            (v_ctx.at(L"fillStyle"_k) = v_cloudC);
            for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                verifyBudget();
                V v_w = (v_U * root[L"rr"_k]({V(0.4), V(0.7), v_sd, v_i, V(21)}));
                V v_h = (v_U * root[L"rr"_k]({V(0.02), V(0.03), v_sd, v_i, V(22)}));
                V v_L = (v_W + (v_w * V(2)));
                V v_x = (v_wrap({((((v_i + (root[L"r"_k]({v_sd, v_i, V(23)}) * V(0.5))) / V(3)) * v_L) + ((v_t * v_U) * root[L"rr"_k]({V(0.025), V(0.045), v_sd, v_i, V(24)}))), v_L}) - v_w);
                V v_y = ((v_my + ((v_R * (v_i - V(1))) * V(0.8))) + (v_R * root[L"rr"_k]({(-V(0.2)), V(0.3), v_sd, v_i, V(25)})));
                (v_ctx.at(L"globalAlpha"_k) = (v_e * V(0.7)));
                v_ctx.invoke(L"beginPath"_k);
                v_cap({v_x, v_y, v_w, v_h});
                v_cap({(v_x + (v_w * root[L"rr"_k]({V(0.15), V(0.4), v_sd, v_i, V(26)}))), (v_y - (v_h * V(0.75))), (v_w * V(0.45)), (v_h * V(0.9))});
                v_cap({(v_x + (v_w * root[L"rr"_k]({V(0.35), V(0.6), v_sd, v_i, V(27)}))), (v_y + (v_h * V(0.7))), (v_w * V(0.5)), (v_h * V(0.8))});
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_bgReg({L"skyline"_v, record({
        {L"name"_k, L"街並み"_v},
        {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args154) mutable -> V {
            V v_rng = args154[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.11)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"win"_k, v_rng.invoke(L"range"_k, {V(0.22), V(0.34)})}});
        })},
        {L"draw"_k, formula([=](Arguments args155) mutable -> V {
            V v_env = args155[0];
            V v_P = args155[1];
            V v_ctx = args155[2];
            V item156 = v_env;
            V v_W = item156[L"W"_k];
            V v_H = item156[L"H"_k];
            V v_sc = item156[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.09);})(v_P[L"k"_k]);
            V v_Lp = (maximum({v_W, v_H}) * V(1.5));
            V v_rise = (((V(1) - v_e) * v_H) * V(0.25));
            V v_gc = (v_dk ? v_glowOf({v_sc}) : v_sc[L"accent"_k]);
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_H * V(0.5)), V(0), v_H});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_gc, V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_gc, ((v_dk ? V(0.1) : V(0.08)) * v_e)})});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_H * V(0.5)), v_W, (v_H * V(0.5))});
            V v_winLit = (v_dk ? root[L"mix"_k]({v_sc[L"bg"_k], v_glowOf({v_sc}), V(0.4)}) : root[L"mix"_k]({v_layC({v_sc, (v_k * V(1.1))}), L"#FFFFFF"_v, V(0.55)}));
            list({list({V(0.6), V(0.12), V(0.34), V(0.012)}), list({V(1.1), V(0.06), V(0.2), V(0.03)})}).invoke(L"forEach"_k, {formula([&](Arguments args157) mutable -> V {
                V item158 = args157[0];
                V v_km = item158[0u];
                V v_h0 = item158[1u];
                V v_h1 = item158[2u];
                V v_v = item158[3u];
                V v_l = args157[1];
                V v_col = v_layC({v_sc, (v_k * v_km)});
                V v_off = v_wrap({(((v_t * v_U) * v_v) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k])), v_Lp});
                V v_body = makePath();
                V v_wins = makePath();
                V v_x = V(0);
                V v_b = V(0);
                while(([&](V t)->V{return bool(t) ? V(v_b < V(80)) : t;})(V(v_x < v_Lp))){
                    verifyBudget();
                    V v_w = (v_U * root[L"rr"_k]({V(0.05), V(0.12), v_sd, v_l, v_b, V(1)}));
                    V v_gapW = (v_U * root[L"rr"_k]({V(0), V(0.012), v_sd, v_l, v_b, V(2)}));
                    V v_h = ((v_H * root[L"rr"_k]({v_h0, v_h1, v_sd, v_l, v_b, V(3)})) * (V(v_W < v_H) ? V(0.75) : V(1)));
                    V v_tier = V(root[L"r"_k]({v_sd, v_l, v_b, V(4)}) < V(0.35));
                    V v_ant = V(root[L"r"_k]({v_sd, v_l, v_b, V(5)}) < V(0.25));
                    V sourceentry159 = list({(v_x - v_off), ((v_x - v_off) + v_Lp)});
                    for(V entry159 : sourceentry159.each()){
                        verifyBudget();
                        V v_X0 = entry159;
                        if(([&](V t)->V{return bool(t) ? t : V((v_X0 + v_w) < V(0));})(V(v_X0 > v_W))){
                            continue;
                        }
                        V v_top = ((v_H - v_h) + v_rise);
                        v_body.invoke(L"rect"_k, {v_X0, v_top, v_w, (v_h + V(2))});
                        if(v_tier){
                            v_body.invoke(L"rect"_k, {(v_X0 + (v_w * V(0.2))), (v_top - (v_h * V(0.12))), (v_w * V(0.6)), ((v_h * V(0.12)) + V(1))});
                        }
                        if(v_ant){
                            v_body.invoke(L"rect"_k, {((v_X0 + (v_w * V(0.5))) - V(1)), (v_top - (v_h * (v_tier ? V(0.32) : V(0.2)))), maximum({V(1.5), (v_U * V(0.002))}), (v_h * V(0.2))});
                        }
                        V v_cw = (v_U * V(0.022));
                        V v_ch = (v_U * V(0.03));
                        V v_nx = V(std::floor((((v_w - (v_cw * V(0.4))) / v_cw)).number()));
                        V v_ny = V(std::floor((((v_h - v_ch) / v_ch)).number()));
                        for(V v_wy = V(0); ([&](V t)->V{return bool(t) ? V(v_wy < V(30)) : t;})(V(v_wy < v_ny)); (v_wy++)){
                            verifyBudget();
                            for(V v_wx = V(0); V(v_wx < v_nx); (v_wx++)){
                                verifyBudget();
                                V v_ph = V(std::floor((((v_t * V(0.25)) + (root[L"r"_k]({v_sd, v_l, v_b, v_wx, v_wy}) * V(7)))).number()));
                                if(V(root[L"r"_k]({(v_sd + v_ph), ((v_l * V(97)) + v_b), v_wx, v_wy}) > ([&](V t)->V{return bool(t) ? t : V(0.28);})(v_P[L"win"_k]))){
                                    continue;
                                }
                                v_wins.invoke(L"rect"_k, {(((v_X0 + ((v_w - (v_nx * v_cw)) / V(2))) + (v_wx * v_cw)) + (v_cw * V(0.3))), ((v_top + (v_ch * V(0.7))) + (v_wy * v_ch)), (v_cw * V(0.4)), (v_ch * V(0.45))});
                            }
                        }
                    }
                    (v_x += (v_w + v_gapW));
                    (v_b++);
                }
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                (v_ctx.at(L"fillStyle"_k) = v_col);
                v_ctx.invoke(L"fill"_k, {v_body});
                (v_ctx.at(L"globalAlpha"_k) = (v_l ? V(0.8) : V(0.5)));
                (v_ctx.at(L"fillStyle"_k) = v_winLit);
                v_ctx.invoke(L"fill"_k, {v_wins});
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"sunsetSun"_v, record({
        {L"name"_k, L"夕日"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args160) mutable -> V {
            V v_rng = args160[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"hz"_k, v_rng.invoke(L"range"_k, {V(0.7), V(0.76)})}, {L"R"_k, v_rng.invoke(L"range"_k, {V(0.12), V(0.16)})}, {L"cx"_k, v_rng.invoke(L"pick"_k, {list({v_rng.invoke(L"range"_k, {V(0.22), V(0.34)}), v_rng.invoke(L"range"_k, {V(0.66), V(0.78)})})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.28), V(0.36)})}});
        })},
        {L"draw"_k, formula([=](Arguments args161) mutable -> V {
            V v_env = args161[0];
            V v_P = args161[1];
            V v_ctx = args161[2];
            V item162 = v_env;
            V v_W = item162[L"W"_k];
            V v_H = item162[L"H"_k];
            V v_sc = item162[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_fadeIn({v_env, V(1.2)});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.35);})(v_P[L"k"_k]);
            V v_hz = ((v_H * ([&](V t)->V{return bool(t) ? t : V(0.72);})(v_P[L"hz"_k])) * (V(v_W < v_H) ? V(0.97) : V(1)));
            V v_R = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.14);})(v_P[L"R"_k]));
            V v_cx = (v_W * (V(v_W < v_H) ? (V(0.5) + ((([&](V t)->V{return bool(t) ? t : V(0.3);})(v_P[L"cx"_k]) - V(0.5)) * V(0.6))) : ([&](V t)->V{return bool(t) ? t : V(0.3);})(v_P[L"cx"_k])));
            V v_bt = v_bgT({v_env});
            V v_cy = (((v_hz - (v_R * V(0.5))) + ((v_R * V(0.35)) * v_clamp({(v_bt / V(14))}))) + (((V(1) - v_e) * v_R) * V(0.9)));
            V v_sunBase = (v_dk ? v_glowOf({v_sc}) : v_sc[L"accent"_k]);
            V v_sunC = root[L"mix"_k]({v_sc[L"bg"_k], v_sunBase, (v_k * (v_dk ? V(1) : V(0.7)))});
            V v_sky = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_hz - (v_H * V(0.5))), V(0), v_hz});
            v_sky.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_sunBase, V(0)})});
            v_sky.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_sunBase, ((v_dk ? V(0.12) : V(0.1)) * v_e)})});
            (v_ctx.at(L"fillStyle"_k) = v_sky);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_hz - (v_H * V(0.5))), v_W, (v_H * V(0.5))});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {V(0), V(0), v_W, v_hz});
            v_ctx.invoke(L"clip"_k);
            V v_halo = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, v_R, v_cx, v_cy, (v_R * V(3))});
            v_halo.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_sunC, (V(0.45) * v_e)})});
            v_halo.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_sunC, V(0)})});
            (v_ctx.at(L"fillStyle"_k) = v_halo);
            v_ctx.invoke(L"fillRect"_k, {(v_cx - (v_R * V(3))), (v_cy - (v_R * V(3))), (v_R * V(6)), (v_R * V(6))});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_sunC);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R, V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"restore"_k);
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, V(0.14)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_hz - V(0.5)), v_W, maximum({V(1), (v_U * V(0.0016))})});
            (v_ctx.at(L"fillStyle"_k) = v_sunC);
            for(V v_j = V(0); V(v_j < V(18)); (v_j++)){
                verifyBudget();
                V v_y = (v_hz + ((v_U * V(0.012)) * V(std::pow(((v_j + V(1))).number(), (V(1.3)).number()))));
                if(V(v_y > v_H)){
                    break;
                }
                V v_q = (v_j / V(18));
                V v_hh = maximum({V(1.2), ((v_U * V(0.0035)) * (V(1) + (v_j * V(0.1))))});
                V v_wv = ((v_R * (V(1.25) - (v_q * V(0.6)))) * (V(0.55) + (V(0.45) * root[L"noise1"_k]({((v_t * V(1.3)) + (v_j * V(1.9))), v_sd}))));
                V v_xo = ((v_R * V(0.18)) * root[L"noise1"_k]({((v_t * V(0.9)) + (v_j * V(2.7))), (v_sd + V(3))}));
                (v_ctx.at(L"globalAlpha"_k) = (((v_e * V(0.75)) * (V(1) - v_q)) * (V(0.6) + (V(0.4) * root[L"noise1"_k]({((v_t * V(2)) + v_j), (v_sd + V(5))})))));
                V v_split = (V(0.2) + (V(0.15) * root[L"noise1"_k]({((v_t * V(1.7)) + (v_j * V(3.3))), (v_sd + V(9))})));
                v_ctx.invoke(L"fillRect"_k, {((v_cx + v_xo) - v_wv), v_y, (v_wv * (V(1) - v_split)), v_hh});
                v_ctx.invoke(L"fillRect"_k, {(((v_cx + v_xo) - v_wv) + (v_wv * (V(1) + v_split))), v_y, (v_wv * (V(1) - v_split)), v_hh});
            }
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, V(0.08)}));
            for(V v_j = V(0); V(v_j < V(7)); (v_j++)){
                verifyBudget();
                V v_y = (v_hz + ((v_H - v_hz) * (V(0.12) + (v_j * V(0.13)))));
                V v_x = (v_wrap({((((v_t * v_U) * V(0.03)) * ((v_j % V(2)) ? V(1) : (-V(1)))) + (root[L"r"_k]({v_sd, v_j, V(31)}) * v_W)), (v_W * V(1.4))}) - (v_W * V(0.2)));
                (v_ctx.at(L"globalAlpha"_k) = (v_e * V(0.8)));
                v_ctx.invoke(L"fillRect"_k, {v_x, v_y, (v_U * root[L"rr"_k]({V(0.15), V(0.4), v_sd, v_j, V(32)})), maximum({V(1), (v_U * V(0.0018))})});
            }
            return {};
        })}
    })});
    v_bgReg({L"oceanWaves"_v, record({
        {L"name"_k, L"海の波"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args163) mutable -> V {
            V v_rng = args163[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(9), V(13)})}, {L"hz"_k, v_rng.invoke(L"range"_k, {V(0.48), V(0.58)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.12), V(0.17)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"draw"_k, formula([=](Arguments args164) mutable -> V {
            V v_env = args164[0];
            V v_P = args164[1];
            V v_ctx = args164[2];
            V item165 = v_env;
            V v_W = item165[L"W"_k];
            V v_H = item165[L"H"_k];
            V v_sc = item165[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(11);})(v_P[L"n"_k]);
            V v_hz = ([&](V t)->V{return bool(t) ? t : V(0.52);})(v_P[L"hz"_k]);
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            V v_m = v_clamp({round((v_W / (v_U * V(0.012)))), V(60), V(200)});
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_q = ((v_i + V(1)) / v_n);
                V v_y0 = ((v_H * (v_hz + ((V(1) - v_hz) * V(std::pow((v_q).number(), (V(1.55)).number()))))) + ((((V(1) - v_e) * v_H) * V(0.15)) * v_q));
                V v_A = (v_U * (V(0.004) + (V(0.028) * V(std::pow((v_q).number(), (V(1.4)).number())))));
                V v_lam = (v_W * (V(0.07) + (V(0.3) * v_q)));
                V v_w = (V(0.9) + (V(0.5) * root[L"r"_k]({v_sd, v_i, V(1)})));
                V v_ph = (root[L"r"_k]({v_sd, v_i, V(2)}) * v_TAU);
                v_ctx.invoke(L"beginPath"_k);
                for(V v_j = V(0); V(v_j <= v_m); (v_j++)){
                    verifyBudget();
                    V v_x = ((v_W * v_j) / v_m);
                    V v_u = ((v_x / v_lam) * v_TAU);
                    V v_y = (v_y0 + (v_A * ((V(std::sin((((v_u - ((v_t * v_w) * v_dir)) + v_ph)).number())) + (V(0.35) * V(std::sin(((((v_u * V(2.3)) + (((v_t * v_w) * V(1.3)) * v_dir)) + (v_ph * V(2)))).number())))) + (V(0.2) * root[L"noise1"_k]({(((v_x / v_U) * V(3)) + (v_t * V(0.4))), (v_sd + v_i)})))));
                    (v_j ? v_ctx.invoke(L"lineTo"_k, {v_x, v_y}) : v_ctx.invoke(L"moveTo"_k, {v_x, v_y}));
                }
                (v_ctx.at(L"globalAlpha"_k) = v_e);
                (v_ctx.at(L"strokeStyle"_k) = v_layC({v_sc, (([&](V t)->V{return bool(t) ? t : V(0.14);})(v_P[L"k"_k]) * (V(0.45) + (V(0.75) * v_q)))}));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * (V(0.0014) + (V(0.0035) * v_q)))}));
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_bgReg({L"rainWindow"_v, record({
        {L"name"_k, L"雨の窓"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args166) mutable -> V {
            V v_rng = args166[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"ang"_k, ([&]()->V{V before52059=v_rng.invoke(L"range"_k, {V(4), V(13)});return before52059 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"n"_k, v_rng.invoke(L"int"_k, {V(100), V(140)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.15), V(0.2)})}, {L"drops"_k, v_rng.invoke(L"int"_k, {V(16), V(24)})}});
        })},
        {L"draw"_k, formula([=](Arguments args167) mutable -> V {
            V v_env = args167[0];
            V v_P = args167[1];
            V v_ctx = args167[2];
            V item168 = v_env;
            V v_W = item168[L"W"_k];
            V v_H = item168[L"H"_k];
            V v_sc = item168[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(0.6)});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.15);})(v_P[L"k"_k]);
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_area = V(std::sqrt((((v_W * v_H) / (V(1920) * V(1080)))).number()));
            V v_n = round((([&](V t)->V{return bool(t) ? t : V(70);})(v_P[L"n"_k]) * v_area));
            V v_tn = V(std::tan(((([&](V t)->V{return bool(t) ? t : V(8);})(v_P[L"ang"_k]) * v_DEG)).number()));
            V v_span = (v_W + (v_H * V(std::abs((v_tn).number()))));
            (v_ctx.at(L"strokeStyle"_k) = v_layC({v_sc, v_k}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.0016))}));
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            (v_ctx.at(L"globalAlpha"_k) = (v_e * V(0.85)));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_v = (v_H * root[L"rr"_k]({V(1.3), V(2.1), v_sd, v_i, V(1)}));
                V v_L = (v_H * root[L"rr"_k]({V(0.03), V(0.09), v_sd, v_i, V(2)}));
                V v_y = (v_wrap({((root[L"r"_k]({v_sd, v_i, V(4)}) * (v_H + v_L)) + (v_t * v_v)), (v_H + v_L)}) - v_L);
                V v_x = (((root[L"r"_k]({v_sd, v_i, V(3)}) * v_span) - (V(v_tn > V(0)) ? (v_H * v_tn) : V(0))) + (v_y * v_tn));
                v_ctx.invoke(L"moveTo"_k, {v_x, v_y});
                v_ctx.invoke(L"lineTo"_k, {(v_x + (v_L * v_tn)), (v_y + v_L)});
            }
            v_ctx.invoke(L"stroke"_k);
            V v_fog = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_H * V(0.62)), V(0), v_H});
            v_fog.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_sc[L"fg"_k], V(0)})});
            v_fog.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_sc[L"fg"_k], (V(0.05) * v_e)})});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            (v_ctx.at(L"fillStyle"_k) = v_fog);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_H * V(0.62)), v_W, (v_H * V(0.38))});
            V v_dc = v_layC({v_sc, (v_k * V(1.5))});
            V v_hc = (v_dk ? v_layC({v_sc, (v_k * V(3.5))}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#FFFFFF"_v, V(0.7)}));
            for(V v_i = V(0); V(v_i < ([&](V t)->V{return bool(t) ? t : V(12);})(v_P[L"drops"_k])); (v_i++)){
                verifyBudget();
                V v_per = root[L"rr"_k]({V(3.5), V(6.5), v_sd, v_i, V(11)});
                V v_u = (v_wrap({(v_t + (root[L"r"_k]({v_sd, v_i, V(12)}) * v_per)), v_per}) / v_per);
                V v_u0 = V(0.6);
                V v_cyc = V(std::floor((((v_t + (root[L"r"_k]({v_sd, v_i, V(12)}) * v_per)) / v_per)).number()));
                V v_x0 = (root[L"rr"_k]({V(0.03), V(0.97), v_sd, v_i, v_cyc, V(13)}) * v_W);
                V v_y0 = (root[L"rr"_k]({V(0.04), V(0.7), v_sd, v_i, v_cyc, V(14)}) * v_H);
                V v_r = (v_U * root[L"rr"_k]({V(0.008), V(0.019), v_sd, v_i, V(15)}));
                V v_x = v_x0;
                V v_y = v_y0;
                V v_a = (v_e * v_clamp({(v_u / V(0.08))}));
                if(V(v_u < v_u0)){
                    (v_r *= (V(0.65) + ((V(0.35) * v_u) / v_u0)));
                }else{
                    V v_q = ((v_u - v_u0) / (V(1) - v_u0));
                    (v_y = (v_y0 + ((v_E[L"inQuad"_k]({v_q}) * v_H) * V(1.15))));
                    (v_x = (v_x0 + ((v_U * V(0.006)) * V(std::sin((((v_q * V(18)) + v_i)).number())))));
                    (v_ctx.at(L"globalAlpha"_k) = ((v_e * V(0.55)) * (V(1) - (v_q * V(0.5)))));
                    (v_ctx.at(L"strokeStyle"_k) = v_dc);
                    (v_ctx.at(L"lineWidth"_k) = (v_r * V(0.45)));
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {v_x0, v_y0});
                    v_ctx.invoke(L"quadraticCurveTo"_k, {(v_x0 + ((v_U * V(0.004)) * V(std::sin((v_i).number())))), ((v_y0 + v_y) / V(2)), v_x, (v_y - (v_r * V(0.8)))});
                    v_ctx.invoke(L"stroke"_k);
                }
                if(V((v_y - v_r) > v_H)){
                    continue;
                }
                (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.9)));
                (v_ctx.at(L"fillStyle"_k) = v_dc);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {v_x, v_y, (v_r * V(0.9)), v_r, V(0), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.7)));
                (v_ctx.at(L"fillStyle"_k) = v_hc);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {(v_x - (v_r * V(0.3))), (v_y - (v_r * V(0.35))), (v_r * V(0.28)), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    V v_softDot = formula([=](Arguments args169) mutable -> V {
        V v_col = args169[0];
        return v_cached({(L"dot|"_v + v_col), formula([=](Arguments ) mutable -> V {
            V v_c = v_mkCv({V(64), V(64)});
            V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
            V v_g = v_x.invoke(L"createRadialGradient"_k, {V(32), V(32), V(0), V(32), V(32), V(32)});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, V(1)})});
            v_g.invoke(L"addColorStop"_k, {V(0.45), root[L"rgba"_k]({v_col, V(0.75)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, V(0)})});
            (v_x.at(L"fillStyle"_k) = v_g);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), V(64), V(64)});
            return v_c;
        })});
    });
    v_bgReg({L"snowLayers"_v, record({
        {L"name"_k, L"雪"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args171) mutable -> V {
            V v_rng = args171[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"wind"_k, v_rng.invoke(L"range"_k, {(-V(0.45)), V(0.45)})}, {L"dens"_k, v_rng.invoke(L"range"_k, {V(0.85), V(1.2)})}});
        })},
        {L"draw"_k, formula([=](Arguments args172) mutable -> V {
            V v_env = args172[0];
            V v_P = args172[1];
            V v_ctx = args172[2];
            V item173 = v_env;
            V v_W = item173[L"W"_k];
            V v_H = item173[L"H"_k];
            V v_sc = item173[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(1)});
            V v_col = (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.88)) ? root[L"mix"_k]({v_sc[L"bg"_k], L"#FFFFFF"_v, V(0.92)}) : v_layC({v_sc, V(0.35)}));
            V v_spr = v_softDot({v_col});
            V v_area = (V(std::sqrt((((v_W * v_H) / (V(1920) * V(1080)))).number())) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dens"_k]));
            V v_layers = list({list({V(70), V(0.0045), V(0.05), V(0.012), V(0.5)}), list({V(36), V(0.009), V(0.09), V(0.02), V(0.6)}), list({V(11), V(0.02), V(0.16), V(0.035), V(0.32)})});
            v_layers.invoke(L"forEach"_k, {formula([&](Arguments args174) mutable -> V {
                V item175 = args174[0];
                V v_cnt = item175[0u];
                V v_sz = item175[1u];
                V v_v = item175[2u];
                V v_sw = item175[3u];
                V v_aB = item175[4u];
                V v_l = args174[1];
                V v_n = round((v_cnt * v_area));
                V v_vy = (v_H * v_v);
                V v_vx = (v_vy * ([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"wind"_k]));
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_s = ((v_U * v_sz) * (V(0.7) + (V(0.6) * root[L"r"_k]({v_sd, v_l, v_i, V(1)}))));
                    V v_f = root[L"rr"_k]({V(0.5), V(1.3), v_sd, v_l, v_i, V(2)});
                    V v_y = (v_wrap({(((root[L"r"_k]({v_sd, v_l, v_i, V(3)}) * v_H) * V(1.2)) + ((v_t * v_vy) * (V(0.8) + (V(0.4) * root[L"r"_k]({v_sd, v_l, v_i, V(4)}))))), (v_H * V(1.2))}) - (v_H * V(0.1)));
                    V v_x = (v_wrap({((((root[L"r"_k]({v_sd, v_l, v_i, V(5)}) * v_W) * V(1.1)) + (v_t * v_vx)) + ((V(std::sin((((v_t * v_f) + v_i)).number())) * v_U) * v_sw)), (v_W * V(1.1))}) - (v_W * V(0.05)));
                    (v_ctx.at(L"globalAlpha"_k) = ((v_aB * v_e) * (V(0.6) + (V(0.4) * root[L"r"_k]({v_sd, v_l, v_i, V(6)})))));
                    v_ctx.invoke(L"drawImage"_k, {v_spr, (v_x - v_s), (v_y - v_s), (v_s * V(2)), (v_s * V(2))});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"fireworks"_v, record({
        {L"name"_k, L"花火"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args176) mutable -> V {
            V v_rng = args176[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(0.55), V(0.8)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.55)})}});
        })},
        {L"draw"_k, formula([=](Arguments args177) mutable -> V {
            V v_env = args177[0];
            V v_P = args177[1];
            V v_ctx = args177[2];
            V item178 = v_env;
            V v_W = item178[L"W"_k];
            V v_H = item178[L"H"_k];
            V v_sc = item178[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_fadeIn({v_env, V(0.3)});
            V v_cols = v_hues({v_sc});
            V v_per = ([&](V t)->V{return bool(t) ? t : V(0.65);})(v_P[L"per"_k]);
            V v_idx = V(std::floor(((v_t / v_per)).number()));
            V v_launch = V(0.45);
            V v_life = V(2);
            V v_K = ((([&](V t)->V{return bool(t) ? t : V(0.48);})(v_P[L"k"_k]) * v_e) * (v_dk ? V(1) : V(0.6)));
            V v_g = (v_U * V(0.11));
            if(v_dk){
                (v_ctx.at(L"globalCompositeOperation"_k) = L"screen"_v);
            }
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            for(V v_b = (v_idx - V(5)); V(v_b <= v_idx); (v_b++)){
                verifyBudget();
                V v_t0 = ((v_b * v_per) + ((root[L"r"_k]({v_sd, v_b, V(1)}) * v_per) * V(0.5)));
                V v_age = (v_t - v_t0);
                if(([&](V t)->V{return bool(t) ? t : V(v_age > (v_launch + v_life));})(V(v_age < V(0)))){
                    continue;
                }
                V v_ox = (v_W * root[L"rr"_k]({V(0.1), V(0.9), v_sd, v_b, V(2)}));
                V v_oy = (v_H * root[L"rr"_k]({V(0.1), V(0.48), v_sd, v_b, V(3)}));
                V v_base = v_cols[(root[L"h"_k]({v_sd, v_b, V(4)}) % v_cols[L"length"_k])];
                V v_c = (v_dk ? v_base : root[L"mix"_k]({v_base, v_sc[L"bg"_k], V(0.2)}));
                if(V(v_age < v_launch)){
                    V v_q = v_E[L"outQuad"_k]({(v_age / v_launch)});
                    V v_y = v_lerp({(v_H * V(1.02)), v_oy, v_q});
                    V v_y2 = v_lerp({(v_H * V(1.02)), v_oy, v_E[L"outQuad"_k]({(maximum({V(0), (v_age - V(0.12))}) / v_launch)})});
                    (v_ctx.at(L"globalAlpha"_k) = (v_K * V(0.6)));
                    (v_ctx.at(L"strokeStyle"_k) = v_c);
                    (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.0022))}));
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {(v_ox + ((V(std::sin(((v_age * V(30))).number())) * v_U) * V(0.002))), v_y});
                    v_ctx.invoke(L"lineTo"_k, {v_ox, v_y2});
                    v_ctx.invoke(L"stroke"_k);
                    continue;
                }
                V v_a = (v_age - v_launch);
                V v_n0 = (V(28) + (root[L"h"_k]({v_sd, v_b, V(5)}) % V(14)));
                V v_n = (v_n0 * V(2));
                V v_V = (v_U * root[L"rr"_k]({V(0.7), V(1.05), v_sd, v_b, V(6)}));
                V v_fade = V(std::pow(((V(1) - (v_a / v_life))).number(), (V(1.6)).number()));
                V v_pos = formula([=](Arguments args179) mutable -> V {
                    V v_j = args179[0];
                    V v_tt = args179[1];
                    V v_sp = args179[2];
                    V v_th = args179[3];
                    V v_d = ((v_sp * (V(1) - V(std::exp((((-V(2.6)) * v_tt)).number())))) / V(2.6));
                    return list({(v_ox + (V(std::cos((v_th).number())) * v_d)), ((v_oy + (V(std::sin((v_th).number())) * v_d)) + (((V(0.5) * v_g) * v_tt) * v_tt))});
                });
                (v_ctx.at(L"strokeStyle"_k) = v_c);
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.0024))}));
                (v_ctx.at(L"globalAlpha"_k) = (v_K * v_fade));
                v_ctx.invoke(L"beginPath"_k);
                V v_heads = list({});
                for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                    verifyBudget();
                    V v_ring = V(v_j >= v_n0);
                    V v_th = (((((v_j % v_n0) / v_n0) * v_TAU) + (v_ring ? (V(3.141592653589793) / v_n0) : V(0))) + (root[L"rs"_k]({v_sd, v_b, v_j}) * V(0.1)));
                    V v_sp = ((v_V * (v_ring ? V(0.55) : V(1))) * (V(0.85) + (V(0.15) * root[L"r"_k]({v_sd, v_b, v_j, V(7)}))));
                    V v_p1 = v_pos({v_j, v_a, v_sp, v_th});
                    V v_p0 = v_pos({v_j, maximum({V(0), (v_a - V(0.16))}), v_sp, v_th});
                    v_ctx.invoke(L"moveTo"_k, {v_p0[V(0)], v_p0[V(1)]});
                    v_ctx.invoke(L"lineTo"_k, {v_p1[V(0)], v_p1[V(1)]});
                    v_heads.invoke(L"push"_k, {v_p1});
                }
                v_ctx.invoke(L"stroke"_k);
                (v_ctx.at(L"fillStyle"_k) = (v_dk ? root[L"mix"_k]({v_c, L"#FFFFFF"_v, V(0.5)}) : v_c));
                for(V v_j = V(0); V(v_j < v_heads[L"length"_k]); (v_j++)){
                    verifyBudget();
                    if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_sd, v_b, v_j, v_env[L"step"_k]}) < V(0.35)) : t;})(V(v_a > V(0.9)))){
                        continue;
                    }
                    (v_ctx.at(L"globalAlpha"_k) = (v_K * v_fade));
                    V v_r = (v_U * V(0.0028));
                    v_ctx.invoke(L"fillRect"_k, {(v_heads[v_j][V(0)] - v_r), (v_heads[v_j][V(1)] - v_r), (v_r * V(2)), (v_r * V(2))});
                }
                if(V(v_a < V(0.25))){
                    V v_fr = (v_U * V(0.12));
                    V v_gg = v_ctx.invoke(L"createRadialGradient"_k, {v_ox, v_oy, V(0), v_ox, v_oy, v_fr});
                    v_gg.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_c, ((v_K * V(0.6)) * (V(1) - (v_a / V(0.25))))})});
                    v_gg.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_c, V(0)})});
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    (v_ctx.at(L"fillStyle"_k) = v_gg);
                    v_ctx.invoke(L"fillRect"_k, {(v_ox - v_fr), (v_oy - v_fr), (v_fr * V(2)), (v_fr * V(2))});
                }
            }
            return {};
        })}
    })});
    v_bgReg({L"cloudLayers"_v, record({
        {L"name"_k, L"雲"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args180) mutable -> V {
            V v_rng = args180[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.09)})}});
        })},
        {L"draw"_k, formula([=](Arguments args181) mutable -> V {
            V v_env = args181[0];
            V v_P = args181[1];
            V v_ctx = args181[2];
            V item182 = v_env;
            V v_W = item182[L"W"_k];
            V v_H = item182[L"H"_k];
            V v_sc = item182[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(1)});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.075);})(v_P[L"k"_k]);
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            V v_layers = list({list({V(0.1), V(0.3), V(0.55), V(0.012), V(0.55)}), list({V(0.3), V(0.55), V(0.8), V(0.026), V(0.8)}), list({V(0.72), V(0.98), V(1.15), V(0.05), V(1.1)})});
            v_layers.invoke(L"forEach"_k, {formula([&](Arguments args183) mutable -> V {
                V item184 = args183[0];
                V v_ya = item184[0u];
                V v_yb = item184[1u];
                V v_scl = item184[2u];
                V v_v = item184[3u];
                V v_km = item184[4u];
                V v_l = args183[1];
                V v_cw0 = ((v_U * V(0.5)) * v_scl);
                V v_Lp = (v_W + (v_cw0 * V(2.4)));
                V v_path = makePath();
                for(V v_c = V(0); V(v_c < V(4)); (v_c++)){
                    verifyBudget();
                    V v_cw = (v_cw0 * root[L"rr"_k]({V(0.75), V(1.2), v_sd, v_l, v_c, V(1)}));
                    V v_x = (v_wrap({((((v_c + (root[L"r"_k]({v_sd, v_l, v_c, V(2)}) * V(0.6))) / V(4)) * v_Lp) + (((v_t * v_U) * v_v) * v_dir)), v_Lp}) - (v_cw * V(1.2)));
                    V v_y = ((v_H * root[L"rr"_k]({v_ya, v_yb, v_sd, v_l, v_c, V(3)})) + ((((V(1) - v_e) * v_H) * V(0.05)) * (v_l + V(1))));
                    V v_np = (V(5) + (root[L"h"_k]({v_sd, v_l, v_c}) % V(3)));
                    V v_rmin = V(1000000000);
                    for(V v_p = V(0); V(v_p < v_np); (v_p++)){
                        verifyBudget();
                        V v_f = ((v_p + V(0.5)) / v_np);
                        V v_pr = ((((v_cw / v_np) * (V(0.75) + (V(1.05) * V(std::sin(((V(3.141592653589793) * v_f)).number()))))) * (V(0.85) + (V(0.3) * root[L"r"_k]({v_sd, v_l, v_c, v_p, V(4)})))) * (V(1) + (V(0.04) * V(std::sin(((((v_t * V(0.6)) + v_p) + v_c)).number())))));
                        V v_px = ((v_x + (v_cw * v_f)) + ((root[L"rs"_k]({v_sd, v_l, v_c, v_p, V(5)}) * v_cw) * V(0.03)));
                        v_path.invoke(L"moveTo"_k, {(v_px + v_pr), (v_y - v_pr)});
                        v_path.invoke(L"arc"_k, {v_px, (v_y - v_pr), v_pr, V(0), v_TAU});
                        (v_rmin = minimum({v_rmin, v_pr}));
                    }
                    v_path.invoke(L"rect"_k, {(v_x + ((v_cw * V(0.5)) / v_np)), (v_y - v_rmin), (v_cw * (V(1) - (V(1) / v_np))), v_rmin});
                }
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, (v_k * v_km)}));
                v_ctx.invoke(L"fill"_k, {v_path});
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"mountains"_v, record({
        {L"name"_k, L"山並み"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args185) mutable -> V {
            V v_rng = args185[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.1)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"mist"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"draw"_k, formula([=](Arguments args186) mutable -> V {
            V v_env = args186[0];
            V v_P = args186[1];
            V v_ctx = args186[2];
            V item187 = v_env;
            V v_W = item187[L"W"_k];
            V v_H = item187[L"H"_k];
            V v_sc = item187[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(1.1)});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(3);})(v_P[L"n"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.085);})(v_P[L"k"_k]);
            V v_m = v_clamp({round((v_W / (v_U * V(0.01)))), V(60), V(220)});
            V v_port = V(v_H > v_W);
            for(V v_l = V(0); V(v_l < v_n); (v_l++)){
                verifyBudget();
                V v_q = (V(v_n > V(1)) ? (v_l / (v_n - V(1))) : V(1));
                V v_base = ((v_H * ((v_port ? V(0.68) : V(0.64)) + (V(0.14) * v_q))) + ((((V(1) - v_e) * v_H) * V(0.3)) * (V(1) - (v_q * V(0.4)))));
                V v_A = ((v_H * (v_port ? V(0.17) : V(0.3))) * (V(1) - (V(0.35) * v_q)));
                V v_off = ((((v_t * V(0.012)) * (v_l + V(1))) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k])) + (v_l * V(7.3)));
                V v_sc2 = (v_U * (V(0.42) + (V(0.2) * (V(1) - v_q))));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {(-V(2)), (v_H + V(2))});
                for(V v_j = V(0); V(v_j <= v_m); (v_j++)){
                    verifyBudget();
                    V v_x = ((v_W * v_j) / v_m);
                    V v_X = ((v_x / v_sc2) + v_off);
                    V v_v = V(0);
                    V v_amp = V(1);
                    V v_f = V(1);
                    V v_nrm = V(0);
                    for(V v_o = V(0); V(v_o < V(4)); (v_o++)){
                        verifyBudget();
                        (v_v += ((V(1) - V(std::abs((root[L"noise1"_k]({(v_X * v_f), ((v_sd + (v_l * V(31))) + (v_o * V(7)))})).number()))) * v_amp));
                        (v_nrm += v_amp);
                        (v_amp *= V(0.48));
                        (v_f *= V(2.2));
                    }
                    (v_v = v_clamp({(((v_v / v_nrm) - V(0.4)) * V(1.8))}));
                    v_ctx.invoke(L"lineTo"_k, {v_x, (v_base - (v_A * V(std::pow((v_v).number(), (V(2)).number()))))});
                }
                v_ctx.invoke(L"lineTo"_k, {(v_W + V(2)), (v_H + V(2))});
                v_ctx.invoke(L"closePath"_k);
                (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, (v_k * (V(0.45) + (V(0.75) * v_q)))}));
                (v_ctx.at(L"globalAlpha"_k) = V(1));
                v_ctx.invoke(L"fill"_k);
                if(([&](V t)->V{return bool(t) ? V(v_l < (v_n - V(1))) : t;})(V(v_P[L"mist"_k] != V(false)))){
                    V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_base - (v_A * V(0.25))), V(0), (v_base + (v_H * V(0.06)))});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_sc[L"bg"_k], V(0)})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_sc[L"bg"_k], V(0.55)})});
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"fillRect"_k, {V(0), (v_base - (v_A * V(0.25))), v_W, ((v_A * V(0.25)) + (v_H * V(0.06)))});
                    (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_sc[L"bg"_k], V(0.55)}));
                    v_ctx.invoke(L"fillRect"_k, {V(0), (v_base + (v_H * V(0.06))), v_W, v_H});
                }
            }
            return {};
        })}
    })});
    v_bgReg({L"filmStrip"_v, record({
        {L"name"_k, L"フィルム"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args188) mutable -> V {
            V v_rng = args188[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.6), V(1.2)})}, {L"scratch"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"draw"_k, formula([=](Arguments args189) mutable -> V {
            V v_env = args189[0];
            V v_P = args189[1];
            V v_ctx = args189[2];
            V item190 = v_env;
            V v_W = item190[L"W"_k];
            V v_H = item190[L"H"_k];
            V v_sc = item190[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_E[L"outExpo"_k]({v_clamp({(v_bgT({v_env}) / V(0.55))})});
            V v_vert = V(v_H > v_W);
            V v_b = (v_U * V(0.085));
            V v_L = (v_vert ? v_H : v_W);
            V v_slide = (((V(1) - v_e) * v_b) * V(1.3));
            V v_band = (v_dk ? v_layC({v_sc, V(0.05)}) : v_layC({v_sc, V(0.13)}));
            V v_hole = (v_dk ? v_layC({v_sc, V(0.17)}) : root[L"mix"_k]({v_sc[L"bg"_k], L"#FFFFFF"_v, V(0.55)}));
            V v_edge = (v_dk ? v_layC({v_sc, V(0.12)}) : v_layC({v_sc, V(0.22)}));
            V v_p = (v_b * V(0.62));
            V v_hw = (v_b * V(0.3));
            V v_hh = (v_b * V(0.38));
            V v_off = v_wrap({(((v_t * v_p) * ([&](V t)->V{return bool(t) ? t : V(0.9);})(v_P[L"spd"_k])) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k])), v_p});
            V v_R = formula([=](Arguments args191) mutable -> V {
                V v_a = args191[0];
                V v_c = args191[1];
                V v_w = args191[2];
                V v_h = args191[3];
                return (v_vert ? v_ctx.invoke(L"rect"_k, {v_c, v_a, v_h, v_w}) : v_ctx.invoke(L"rect"_k, {v_a, v_c, v_w, v_h}));
            });
            V sourceentry192 = list({V(0), V(1)});
            for(V entry192 : sourceentry192.each()){
                verifyBudget();
                V v_side = entry192;
                V v_c0 = (v_side ? (((v_vert ? v_W : v_H) - v_b) + v_slide) : (-v_slide));
                (v_ctx.at(L"fillStyle"_k) = v_band);
                v_ctx.invoke(L"beginPath"_k);
                v_R({V(0), v_c0, v_L, v_b});
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"fillStyle"_k) = v_edge);
                v_ctx.invoke(L"beginPath"_k);
                v_R({V(0), (v_side ? v_c0 : ((v_c0 + v_b) - maximum({V(1), (v_U * V(0.002))}))), v_L, maximum({V(1), (v_U * V(0.002))})});
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"fillStyle"_k) = v_hole);
                v_ctx.invoke(L"beginPath"_k);
                for(V v_a = (v_off - v_p); V(v_a < (v_L + v_p)); (v_a += v_p)){
                    verifyBudget();
                    V v_x = (v_a + ((v_p - v_hw) / V(2)));
                    V v_y = ((v_c0 + ((v_b - v_hh) / V(2))) + (v_side ? (v_b * V(0.12)) : ((-v_b) * V(0.12))));
                    V v_r = (v_b * V(0.06));
                    if(v_vert){
                        (v_ctx[L"roundRect"_k] ? v_ctx.invoke(L"roundRect"_k, {v_y, v_x, v_hh, v_hw, v_r}) : v_ctx.invoke(L"rect"_k, {v_y, v_x, v_hh, v_hw}));
                    }else{
                        (v_ctx[L"roundRect"_k] ? v_ctx.invoke(L"roundRect"_k, {v_x, v_y, v_hw, v_hh, v_r}) : v_ctx.invoke(L"rect"_k, {v_x, v_y, v_hw, v_hh}));
                    }
                }
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"fillStyle"_k) = v_edge);
                v_ctx.invoke(L"beginPath"_k);
                for(V v_a = (v_wrap({v_off, (v_p * V(4))}) - (v_p * V(4))); V(v_a < (v_L + v_p)); (v_a += (v_p * V(4)))){
                    verifyBudget();
                    v_R({v_a, (v_c0 + (v_b * (v_side ? V(0.72) : V(0.08)))), maximum({V(1), (v_U * V(0.002))}), (v_b * V(0.2))});
                }
                v_ctx.invoke(L"fill"_k);
            }
            if(V(v_P[L"scratch"_k] != V(false))){
                V v_st = v_env[L"step"_k];
                (v_ctx.at(L"fillStyle"_k) = (v_dk ? v_layC({v_sc, V(0.35)}) : v_layC({v_sc, V(0.3)})));
                for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                    verifyBudget();
                    if(V(root[L"r"_k]({v_sd, v_st, v_i, V(1)}) > V(0.55))){
                        continue;
                    }
                    V v_x = ((root[L"r"_k]({v_sd, (v_st >> V(2)), v_i, V(2)}) * (v_vert ? v_H : v_W)) + ((root[L"rs"_k]({v_sd, v_st, v_i, V(3)}) * v_U) * V(0.004)));
                    V v_w = maximum({V(1), (v_U * root[L"rr"_k]({V(0.0008), V(0.002), v_sd, v_st, v_i, V(4)}))});
                    (v_ctx.at(L"globalAlpha"_k) = (v_e * root[L"rr"_k]({V(0.1), V(0.22), v_sd, v_st, v_i, V(5)})));
                    if(v_vert){
                        v_ctx.invoke(L"fillRect"_k, {V(0), v_x, v_W, v_w});
                    }else{
                        v_ctx.invoke(L"fillRect"_k, {v_x, V(0), v_w, v_H});
                    }
                }
                for(V v_i = V(0); V(v_i < V(6)); (v_i++)){
                    verifyBudget();
                    if(V(root[L"r"_k]({v_sd, v_st, v_i, V(6)}) > V(0.5))){
                        continue;
                    }
                    V v_r = (v_U * root[L"rr"_k]({V(0.001), V(0.003), v_sd, v_st, v_i, V(7)}));
                    (v_ctx.at(L"globalAlpha"_k) = (v_e * V(0.25)));
                    v_ctx.invoke(L"fillRect"_k, {(root[L"r"_k]({v_sd, v_st, v_i, V(8)}) * v_W), (root[L"r"_k]({v_sd, v_st, v_i, V(9)}) * v_H), (v_r * V(2)), (v_r * V(1.4))});
                }
            }
            return {};
        })}
    })});
    V v_vhsNoise = formula([=](Arguments args193) mutable -> V {
        V v_col = args193[0];
        V v_w = args193[1];
        V v_h = args193[2];
        V v_v = args193[3];
        return v_cached({(L"vhs|"_v + string(v_col) + L"|"_v + string(v_w) + L"x"_v + string(v_h) + L"|"_v + string(v_v)), formula([=](Arguments ) mutable -> V {
            V v_c = v_mkCv({v_w, v_h});
            V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
            V v_id = v_x.invoke(L"createImageData"_k, {v_w, v_h});
            V v_d = v_id[L"data"_k];
            V item195 = root[L"hex"_k]({v_col});
            V v_r = item195[0u];
            V v_g = item195[1u];
            V v_b = item195[2u];
            for(V v_y = V(0); V(v_y < v_h); (v_y++)){
                verifyBudget();
                V v_row = (V(0.35) + (V(0.65) * v_hash2({V(3), v_y, ((v_v * V(13)) + V(1))})));
                for(V v_i = V(0); V(v_i < v_w); (v_i++)){
                    verifyBudget();
                    V v_n = v_hash2({(v_i >> V(1)), v_y, ((v_v * V(7)) + V(2))});
                    (v_n = ((v_n * v_n) * v_n));
                    if(V(v_hash2({(v_i >> V(4)), v_y, ((v_v * V(5)) + V(3))}) > V(0.94))){
                        (v_n = maximum({v_n, (V(0.55) + (V(0.45) * v_hash2({v_i, v_y, (v_v + V(9))})))}));
                    }
                    V v_o = (((v_y * v_w) + v_i) * V(4));
                    (v_d.at(v_o) = v_r);
                    (v_d.at((v_o + V(1))) = v_g);
                    (v_d.at((v_o + V(2))) = v_b);
                    (v_d.at((v_o + V(3))) = round((V(255) * v_clamp({(v_n * v_row)}))));
                }
            }
            v_x.invoke(L"putImageData"_k, {v_id, V(0), V(0)});
            return v_c;
        })});
    });
    v_bgReg({L"vhsBand"_v, record({
        {L"name"_k, L"VHSノイズ"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args196) mutable -> V {
            V v_rng = args196[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"h"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.12)})}, {L"spd"_k, ([&]()->V{V before65570=v_rng.invoke(L"range"_k, {V(0.08), V(0.16)});return before65570 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.22), V(0.32)})}});
        })},
        {L"draw"_k, formula([=](Arguments args197) mutable -> V {
            V v_env = args197[0];
            V v_P = args197[1];
            V v_ctx = args197[2];
            V item198 = v_env;
            V v_W = item198[L"W"_k];
            V v_H = item198[L"H"_k];
            V v_sc = item198[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_fadeIn({v_env, V(0.3)});
            V v_st = v_env[L"step"_k];
            V v_q = (minimum({V(1), ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k])}) * V(0.5));
            V v_nw = maximum({V(64), V(std::ceil(((v_W * v_q)).number()))});
            V v_nh = maximum({V(32), V(std::ceil((((v_H * V(0.2)) * v_q)).number()))});
            V v_col = (v_dk ? v_sc[L"fg"_k] : root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], V(0.2)}));
            V v_k = ((([&](V t)->V{return bool(t) ? t : V(0.26);})(v_P[L"k"_k]) * v_e) * (v_dk ? V(1) : V(0.75)));
            V v_nz = v_vhsNoise({v_col, v_nw, v_nh, (((v_st % V(3)) + V(3)) % V(3))});
            V v_bh = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.09);})(v_P[L"h"_k]));
            V v_y = (v_wrap({(((v_t * v_H) * ([&](V t)->V{return bool(t) ? t : V(0.12);})(v_P[L"spd"_k])) + (root[L"r"_k]({v_sd, V(1)}) * v_H)), (v_H * V(1.3))}) - (v_H * V(0.15)));
            (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
            V v_sh = minimum({v_nh, V(std::ceil(((v_bh * v_q)).number()))});
            V v_sy = V(std::floor(((root[L"r"_k]({v_sd, v_st, V(2)}) * maximum({V(1), (v_nh - v_sh)}))).number()));
            (v_ctx.at(L"globalAlpha"_k) = v_k);
            v_ctx.invoke(L"drawImage"_k, {v_nz, V(0), v_sy, v_nw, v_sh, ((root[L"rs"_k]({v_sd, v_st, V(3)}) * v_U) * V(0.01)), v_y, v_W, v_bh});
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_y - (v_bh * V(0.6))), V(0), (v_y + (v_bh * V(1.4)))});
            V v_lc = v_lightOn({v_sc});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_lc, V(0)})});
            v_g.invoke(L"addColorStop"_k, {V(0.4), root[L"rgba"_k]({v_lc, (v_dk ? V(0.05) : V(0.1))})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_lc, V(0)})});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), (v_y - (v_bh * V(0.6))), v_W, (v_bh * V(2))});
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, (v_dk ? V(0.3) : V(0.2))}));
            for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                verifyBudget();
                V v_ly = (v_y + (v_bh * root[L"r"_k]({v_sd, (v_st >> V(1)), v_i, V(4)})));
                V v_lx = ((root[L"r"_k]({v_sd, v_st, v_i, V(5)}) * v_W) * V(0.6));
                (v_ctx.at(L"globalAlpha"_k) = (v_e * V(0.5)));
                v_ctx.invoke(L"fillRect"_k, {v_lx, v_ly, (v_W * root[L"rr"_k]({V(0.2), V(0.6), v_sd, v_st, v_i, V(6)})), maximum({V(1), (v_U * V(0.0016))})});
            }
            V v_hb = (v_H * V(0.028));
            V v_rows = V(4);
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                V v_ry = ((v_H - v_hb) + ((v_hb * v_r) / v_rows));
                V v_dx = (((root[L"rs"_k]({v_sd, v_st, v_r, V(7)}) * v_U) * V(0.03)) + (((v_U * V(0.02)) * (v_rows - v_r)) / v_rows));
                (v_ctx.at(L"globalAlpha"_k) = (v_k * V(0.9)));
                v_ctx.invoke(L"drawImage"_k, {v_nz, V(0), ((v_sy + (v_r * V(3))) % maximum({V(1), (v_nh - V(2))})), v_nw, V(2), v_dx, v_ry, v_W, ((v_hb / v_rows) + V(0.5))});
            }
            return {};
        })}
    })});
    v_bgReg({L"tornPaper"_v, record({
        {L"name"_k, L"破れ紙"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args199) mutable -> V {
            V v_rng = args199[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"v"_k, v_rng.invoke(L"pick"_k, {list({L"tb"_v, L"tb"_v, L"diag"_v, L"side"_v})})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.08)})}});
        })},
        {L"draw"_k, formula([=](Arguments args200) mutable -> V {
            V v_env = args200[0];
            V v_P = args200[1];
            V v_ctx = args200[2];
            V item201 = v_env;
            V v_W = item201[L"W"_k];
            V v_H = item201[L"H"_k];
            V v_sc = item201[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_bt = v_bgT({v_env});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.065);})(v_P[L"k"_k]);
            V v_v = ([&](V t)->V{return bool(t) ? t : L"tb"_v;})(v_P[L"v"_k]);
            if(([&](V t)->V{return bool(t) ? V(v_H > v_W) : t;})(V(v_v == L"side"_v))){
                (v_v = L"tb"_v);
            }
            V v_S = (V(v_v == L"diag"_v) ? list({list({list({((-v_W) * V(0.05)), (v_H * V(0.58))}), list({(v_W * V(0.5)), (v_H * V(1.05))}), list({(-V(0.7)), V(0.7)})}), list({list({(v_W * V(0.55)), ((-v_H) * V(0.05))}), list({(v_W * V(1.05)), (v_H * V(0.48))}), list({V(0.7), (-V(0.7))})})}) : (V(v_v == L"side"_v) ? list({list({list({(v_W * V(0.13)), ((-v_H) * V(0.05))}), list({(v_W * V(0.1)), (v_H * V(1.05))}), list({(-V(1)), V(0)})}), list({list({(v_W * V(0.9)), ((-v_H) * V(0.05))}), list({(v_W * V(0.87)), (v_H * V(1.05))}), list({V(1), V(0)})})}) : list({list({list({((-v_W) * V(0.05)), (v_H * V(0.83))}), list({(v_W * V(1.05)), (v_H * V(0.79))}), list({V(0), V(1)})}), list({list({((-v_W) * V(0.05)), (v_H * V(0.13))}), list({(v_W * V(1.05)), (v_H * V(0.17))}), list({V(0), (-V(1))})})})));
            V v_tones = (v_dk ? list({v_layC({v_sc, v_k}), root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], (v_k * V(1.6))})}) : list({root[L"mix"_k]({v_sc[L"bg"_k], L"#FFFFFF"_v, V(0.5)}), v_layC({v_sc, v_k})}));
            v_S.invoke(L"forEach"_k, {formula([&](Arguments args202) mutable -> V {
                V item203 = args202[0];
                V v_A = item203[0u];
                V v_B = item203[1u];
                V v_nrm = item203[2u];
                V v_i = args202[1];
                V v_inP = v_E[L"outCubic"_k]({v_clamp({((v_bt - (v_i * V(0.12))) / V(0.6))})});
                V v_push = ((((V(1) - v_inP) * v_U) * V(0.35)) + ((V(std::sin((((v_t * V(0.5)) + (v_i * V(2)))).number())) * v_U) * V(0.004)));
                V v_ox = (v_nrm[V(0)] * v_push);
                V v_oy = (v_nrm[V(1)] * v_push);
                V v_len = V(std::hypot(((v_B[V(0)] - v_A[V(0)])).number(), ((v_B[V(1)] - v_A[V(1)])).number()));
                V v_N = minimum({V(260), V(std::ceil(((v_len / (v_U * V(0.009)))).number()))});
                V v_tx = ((v_B[V(0)] - v_A[V(0)]) / v_len);
                V v_ty = ((v_B[V(1)] - v_A[V(1)]) / v_len);
                V v_pts = list({});
                for(V v_j = V(0); V(v_j <= v_N); (v_j++)){
                    verifyBudget();
                    V v_u = (v_j / v_N);
                    V v_o = (v_U * (((V(0.018) * root[L"noise1"_k]({(v_u * V(9)), (v_sd + (v_i * V(17)))})) + (V(0.007) * root[L"noise1"_k]({(v_u * V(45)), (v_sd + (v_i * V(5)))}))) + (V(0.0035) * root[L"rs"_k]({v_sd, v_i, v_j}))));
                    v_pts.invoke(L"push"_k, {list({(((v_A[V(0)] + ((v_B[V(0)] - v_A[V(0)]) * v_u)) + (v_nrm[V(0)] * v_o)) + v_ox), (((v_A[V(1)] + ((v_B[V(1)] - v_A[V(1)]) * v_u)) + (v_nrm[V(1)] * v_o)) + v_oy)})});
                }
                V v_far = V(std::hypot((v_W).number(), (v_H).number()));
                V v_poly = v_pts.invoke(L"concat"_k, {list({list({(((v_B[V(0)] + (v_nrm[V(0)] * v_far)) + v_ox) + ((v_tx * v_far) * V(0.2))), (((v_B[V(1)] + (v_nrm[V(1)] * v_far)) + v_oy) + ((v_ty * v_far) * V(0.2)))}), list({(((v_A[V(0)] + (v_nrm[V(0)] * v_far)) + v_ox) - ((v_tx * v_far) * V(0.2))), (((v_A[V(1)] + (v_nrm[V(1)] * v_far)) + v_oy) - ((v_ty * v_far) * V(0.2)))})})});
                V v_sd2 = (v_U * V(0.008));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(((-v_nrm[V(0)]) * v_sd2) * V(0.5)), ((((-v_nrm[V(1)]) * v_sd2) * V(0.5)) + (v_sd2 * V(0.6)))});
                (v_ctx.at(L"fillStyle"_k) = (L"rgba(0,0,0,"_v + string((v_dk ? V(0.35) : V(0.1))) + L")"_v));
                v_ctx.invoke(L"beginPath"_k);
                v_pathPoly({v_ctx, v_poly});
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"fillStyle"_k) = v_tones[(v_i % V(2))]);
                v_ctx.invoke(L"beginPath"_k);
                v_pathPoly({v_ctx, v_poly});
                v_ctx.invoke(L"fill"_k);
                (v_ctx.at(L"strokeStyle"_k) = (v_dk ? v_layC({v_sc, (v_k * V(2.4))}) : root[L"mix"_k]({v_tones[(v_i % V(2))], L"#FFFFFF"_v, V(0.75)})));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.004))}));
                (v_ctx.at(L"lineJoin"_k) = L"round"_v);
                v_ctx.invoke(L"beginPath"_k);
                v_pts.invoke(L"forEach"_k, {formula([&](Arguments args204) mutable -> V {
                    V v_p = args204[0];
                    V v_q = args204[1];
                    return (v_q ? v_ctx.invoke(L"lineTo"_k, {(v_p[V(0)] - ((v_nrm[V(0)] * v_U) * V(0.002))), (v_p[V(1)] - ((v_nrm[V(1)] * v_U) * V(0.002)))}) : v_ctx.invoke(L"moveTo"_k, {v_p[V(0)], v_p[V(1)]}));
                })});
                v_ctx.invoke(L"stroke"_k);
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"godRays"_v, record({
        {L"name"_k, L"光芒"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args205) mutable -> V {
            V v_rng = args205[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"x"_k, v_rng.invoke(L"pick"_k, {list({v_rng.invoke(L"range"_k, {V(0.12), V(0.35)}), v_rng.invoke(L"range"_k, {V(0.65), V(0.88)}), V(0.5)})})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(7), V(11)})}, {L"spread"_k, v_rng.invoke(L"range"_k, {V(45), V(75)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.11), V(0.16)})}, {L"dust"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"draw"_k, formula([=](Arguments args206) mutable -> V {
            V v_env = args206[0];
            V v_P = args206[1];
            V v_ctx = args206[2];
            V item207 = v_env;
            V v_W = item207[L"W"_k];
            V v_H = item207[L"H"_k];
            V v_sc = item207[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_fadeIn({v_env, V(1)});
            V v_rc = (v_dk ? v_lightOn({v_sc}) : (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.8)) ? L"#FFFFFF"_v : root[L"mix"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k], V(0.3)})));
            V v_k = ((([&](V t)->V{return bool(t) ? t : V(0.13);})(v_P[L"k"_k]) * v_e) * (v_dk ? V(1.35) : V(1.4)));
            V v_sx = ((v_W * ([&](V t)->V{return t.present() ? t : V(0.5);})(v_P[L"x"_k])) + ((v_W * V(0.04)) * V(std::sin((((v_t * V(0.1)) + (v_sd % V(7)))).number()))));
            V v_sy = ((-v_H) * V(0.12));
            V v_L = (V(std::hypot((v_W).number(), (v_H).number())) * V(1.25));
            V v_n = ([&](V t)->V{return bool(t) ? t : V(9);})(v_P[L"n"_k]);
            V v_base = V(std::atan2((((v_H * V(0.55)) - v_sy)).number(), (((v_W * V(0.5)) - v_sx)).number()));
            v_drawLow({v_ctx, v_env, V(4), formula([=](Arguments args208) mutable -> V {
                V v_x = args208[0];
                V v_paths = list({makePath(), makePath(), makePath()});
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_a = (v_base + ((((([&](V t)->V{return bool(t) ? t : V(60);})(v_P[L"spread"_k]) * ((v_i / (v_n - V(1))) - V(0.5))) + (root[L"rs"_k]({v_sd, v_i, V(1)}) * V(4))) + (V(3) * root[L"noise1"_k]({((v_t * V(0.15)) + (v_i * V(1.3))), v_sd}))) * v_DEG));
                    V v_w = (((V(1.2) + (V(3.6) * root[L"r"_k]({v_sd, v_i, V(2)}))) * v_DEG) * (V(0.75) + (V(0.25) * root[L"noise1"_k]({((v_t * V(0.4)) + v_i), (v_sd + V(7))}))));
                    V v_lv = (V(0.5) + (V(0.5) * root[L"noise1"_k]({((v_t * V(0.35)) + (v_i * V(2.1))), (v_sd + V(3))})));
                    V v_dim = (V(v_lv > V(0.66)) ? V(0) : (V(v_lv > V(0.33)) ? V(1) : V(2)));
                    list({V(0.45), V(1), V(1.8)}).invoke(L"forEach"_k, {formula([&](Arguments args209) mutable -> V {
                        V v_f = args209[0];
                        V v_q = args209[1];
                        V v_p = v_paths[minimum({V(2), (v_q + v_dim)})];
                        V v_ww = (v_w * v_f);
                        v_p.invoke(L"moveTo"_k, {v_sx, v_sy});
                        v_p.invoke(L"lineTo"_k, {(v_sx + (V(std::cos(((v_a - (v_ww / V(2)))).number())) * v_L)), (v_sy + (V(std::sin(((v_a - (v_ww / V(2)))).number())) * v_L))});
                        v_p.invoke(L"lineTo"_k, {(v_sx + (V(std::cos(((v_a + (v_ww / V(2)))).number())) * v_L)), (v_sy + (V(std::sin(((v_a + (v_ww / V(2)))).number())) * v_L))});
                        v_p.invoke(L"closePath"_k);
                        return {};
                    })});
                }
                V v_g = v_x.invoke(L"createRadialGradient"_k, {v_sx, v_sy, V(0), v_sx, v_sy, v_L});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_rc, minimum({V(1), (v_k * V(1.3))})})});
                v_g.invoke(L"addColorStop"_k, {V(0.3), root[L"rgba"_k]({v_rc, (v_k * V(0.6))})});
                v_g.invoke(L"addColorStop"_k, {V(0.7), root[L"rgba"_k]({v_rc, (v_k * V(0.12))})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_rc, V(0)})});
                (v_x.at(L"fillStyle"_k) = v_g);
                list({V(0.55), V(0.3), V(0.16)}).invoke(L"forEach"_k, {formula([&](Arguments args210) mutable -> V {
                    V v_m = args210[0];
                    V v_l = args210[1];
                    (v_x.at(L"globalAlpha"_k) = v_m);
                    v_x.invoke(L"fill"_k, {v_paths[v_l]});
                    return {};
                })});
                return {};
            })});
            if(V(v_P[L"dust"_k] != V(false))){
                (v_ctx.at(L"fillStyle"_k) = v_rc);
                for(V v_i = V(0); V(v_i < V(26)); (v_i++)){
                    verifyBudget();
                    V v_x = v_wrap({(((root[L"r"_k]({v_sd, v_i, V(11)}) * v_W) + (((v_t * v_U) * root[L"rs"_k]({v_sd, v_i, V(12)})) * V(0.02))) + ((V(std::sin((((v_t * V(0.5)) + v_i)).number())) * v_U) * V(0.01))), v_W});
                    V v_y = v_wrap({((root[L"r"_k]({v_sd, v_i, V(13)}) * v_H) + ((v_t * v_U) * root[L"rr"_k]({(-V(0.02)), V(0.01), v_sd, v_i, V(14)}))), v_H});
                    V v_r = (v_U * root[L"rr"_k]({V(0.0012), V(0.003), v_sd, v_i, V(15)}));
                    V v_near = v_clamp({(V(1) - (V(std::hypot(((v_x - v_sx)).number(), ((v_y - v_sy)).number())) / v_L))});
                    (v_ctx.at(L"globalAlpha"_k) = ((v_e * (V(0.15) + (V(0.35) * v_near))) * (V(0.5) + (V(0.5) * V(std::sin((((v_t * root[L"rr"_k]({V(0.8), V(2), v_sd, v_i, V(16)})) + v_i)).number()))))));
                    v_ctx.invoke(L"fillRect"_k, {(v_x - v_r), (v_y - v_r), (v_r * V(2)), (v_r * V(2))});
                }
            }
            return {};
        })}
    })});
    v_bgReg({L"vignettePulse"_v, record({
        {L"name"_k, L"色の周辺光"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args211) mutable -> V {
            V v_rng = args211[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.42)})}, {L"two"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"rate"_k, v_rng.invoke(L"range"_k, {V(0.35), V(0.55)})}});
        })},
        {L"draw"_k, formula([=](Arguments args212) mutable -> V {
            V v_env = args212[0];
            V v_P = args212[1];
            V v_ctx = args212[2];
            V item213 = v_env;
            V v_W = item213[L"W"_k];
            V v_H = item213[L"H"_k];
            V v_sc = item213[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_cols = v_hues({v_sc});
            V v_pulse = (v_env[L"beat"_k] ? (V(0.62) + (V(0.38) * V(std::exp((((-v_env[L"beat"_k][L"since"_k]) * V(4))).number())))) : (V(0.75) + (V(0.25) * V(std::sin((((v_t * v_TAU) * ([&](V t)->V{return bool(t) ? t : V(0.45);})(v_P[L"rate"_k]))).number())))));
            V v_k = (((([&](V t)->V{return bool(t) ? t : V(0.35);})(v_P[L"k"_k]) * v_e) * v_pulse) * (v_dk ? V(1) : V(0.8)));
            V v_cA = root[L"mix"_k]({v_sc[L"bg"_k], v_cols[V(0)], V(0.7)});
            V v_cB = root[L"mix"_k]({v_sc[L"bg"_k], ([&](V t)->V{return bool(t) ? t : v_cols[V(0)];})(v_cols[V(1)]), V(0.7)});
            V v_R = (V(std::hypot((v_W).number(), (v_H).number())) / V(2));
            v_drawLow({v_ctx, v_env, V(6), formula([=](Arguments args214) mutable -> V {
                V v_x = args214[0];
                if(V(v_P[L"two"_k] != V(false))){
                    V sourceentry215 = list({list({V(0), V(0), v_cA, V(0)}), list({v_W, v_H, v_cB, V(1.7)})});
                    for(V entry215 : sourceentry215.each()){
                        verifyBudget();
                        V item216 = entry215;
                        V v_cx = item216[0u];
                        V v_cy = item216[1u];
                        V v_c = item216[2u];
                        V v_ph = item216[3u];
                        V v_rr = (v_R * (V(1.25) + (V(0.08) * V(std::sin((((v_t * V(0.6)) + v_ph)).number())))));
                        V v_g = v_x.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, v_rr});
                        v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_c, v_k})});
                        v_g.invoke(L"addColorStop"_k, {V(0.45), root[L"rgba"_k]({v_c, (v_k * V(0.35))})});
                        v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_c, V(0)})});
                        (v_x.at(L"fillStyle"_k) = v_g);
                        v_x.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
                    }
                }else{
                    V v_g = v_x.invoke(L"createRadialGradient"_k, {(v_W / V(2)), (v_H / V(2)), ((v_U * V(0.32)) * (V(1.08) - (V(0.12) * v_pulse))), (v_W / V(2)), (v_H / V(2)), (v_R * V(1.05))});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_cA, V(0)})});
                    v_g.invoke(L"addColorStop"_k, {V(0.6), root[L"rgba"_k]({v_cA, (v_k * V(0.45))})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_cA, (v_k * V(1.1))})});
                    (v_x.at(L"fillStyle"_k) = v_g);
                    v_x.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_bgReg({L"kaleidoscope"_v, record({
        {L"name"_k, L"万華鏡"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args217) mutable -> V {
            V v_rng = args217[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(6), V(8), V(8), V(10)})})}, {L"m"_k, v_rng.invoke(L"int"_k, {V(6), V(9)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.075), V(0.1)})}, {L"spd"_k, ([&]()->V{V before74359=v_rng.invoke(L"range"_k, {V(0.05), V(0.1)});return before74359 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}});
        })},
        {L"draw"_k, formula([=](Arguments args218) mutable -> V {
            V v_env = args218[0];
            V v_P = args218[1];
            V v_ctx = args218[2];
            V item219 = v_env;
            V v_W = item219[L"W"_k];
            V v_H = item219[L"H"_k];
            V v_sc = item219[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_n = ([&](V t)->V{return bool(t) ? t : V(8);})(v_P[L"n"_k]);
            V v_m = ([&](V t)->V{return bool(t) ? t : V(7);})(v_P[L"m"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.085);})(v_P[L"k"_k]);
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_R = (V(std::hypot((v_W).number(), (v_H).number())) * V(0.58));
            V v_seg = (V(3.141592653589793) / v_n);
            V v_r0 = (v_U * V(0.13));
            V v_rot = (v_t * ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_P[L"spd"_k]));
            V v_fillP = makePath();
            V v_lineP = makePath();
            V v_put = formula([=](Arguments args220) mutable -> V {
                V v_p = args220[0];
                V v_type = args220[1];
                V v_x = args220[2];
                V v_y = args220[3];
                V v_s = args220[4];
                V v_a = args220[5];
                V v_flip = args220[6];
                V v_c = V(std::cos((v_a).number()));
                V v_si = V(std::sin((v_a).number()));
                V v_T = formula([=](Arguments args221) mutable -> V {
                    V v_px = args221[0];
                    V v_py = args221[1];
                    return list({((v_x + (v_px * v_c)) - ((v_py * v_flip) * v_si)), ((v_y + (v_px * v_si)) + ((v_py * v_flip) * v_c))});
                });
                if(V(v_type == V(2))){
                    v_p.invoke(L"moveTo"_k, {(v_x + (v_s * V(0.55))), v_y});
                    v_p.invoke(L"arc"_k, {v_x, v_y, (v_s * V(0.55)), V(0), v_TAU});
                    return V{};
                }
                V v_pts = (V(v_type == V(0)) ? list({list({v_s, V(0)}), list({((-v_s) / V(2)), (v_s * V(0.8))}), list({((-v_s) / V(2)), ((-v_s) * V(0.3))})}) : list({list({v_s, V(0)}), list({V(0), (v_s * V(0.42))}), list({((-v_s) * V(0.7)), V(0)}), list({V(0), ((-v_s) * V(0.42))})}));
                V v_q = v_pts.invoke(L"map"_k, {formula([&](Arguments args222) mutable -> V {
                    V item223 = args222[0];
                    V v_u = item223[0u];
                    V v_v = item223[1u];
                    return v_T({v_u, v_v});
                })});
                v_p.invoke(L"moveTo"_k, {v_q[V(0)][V(0)], v_q[V(0)][V(1)]});
                for(V v_i = V(1); V(v_i < v_q[L"length"_k]); (v_i++)){
                    verifyBudget();
                    v_p.invoke(L"lineTo"_k, {v_q[v_i][V(0)], v_q[v_i][V(1)]});
                }
                v_p.invoke(L"closePath"_k);
                return {};
            });
            for(V v_j = V(0); V(v_j < v_m); (v_j++)){
                verifyBudget();
                V v_type = (root[L"h"_k]({v_sd, v_j}) % V(3));
                V v_v = (V(0.6) + (V(0.8) * root[L"r"_k]({v_sd, v_j, V(2)})));
                V v_r = (v_r0 + v_wrap({((root[L"r"_k]({v_sd, v_j, V(1)}) * (v_R - v_r0)) + (((v_t * v_U) * V(0.05)) * v_v)), (v_R - v_r0)}));
                V v_fade = ((v_clamp({((v_r - v_r0) / (v_U * V(0.15)))}) * v_clamp({((v_R - v_r) / (v_U * V(0.2)))})) * v_e);
                if(V(v_fade <= V(0.02))){
                    continue;
                }
                V v_phi = (v_seg * (V(0.15) + (V(0.7) * (V(0.5) + (V(0.5) * V(std::sin(((((v_t * V(0.35)) * v_v) + (v_j * V(1.9)))).number())))))));
                V v_s = ((v_r * (V(0.09) + (V(0.1) * root[L"r"_k]({v_sd, v_j, V(3)})))) * v_fade);
                V v_own = (((v_t * root[L"rs"_k]({v_sd, v_j, V(4)})) * V(1.2)) + v_j);
                V v_p = (V(root[L"r"_k]({v_sd, v_j, V(5)}) < V(0.35)) ? v_lineP : v_fillP);
                for(V v_q = V(0); V(v_q < v_n); (v_q++)){
                    verifyBudget();
                    V v_b = (v_rot + ((v_q * V(2)) * v_seg));
                    v_put({v_p, v_type, (v_cx + (V(std::cos(((v_b + v_phi)).number())) * v_r)), (v_cy + (V(std::sin(((v_b + v_phi)).number())) * v_r)), v_s, ((v_b + v_phi) + v_own), V(1)});
                    v_put({v_p, v_type, (v_cx + (V(std::cos(((v_b - v_phi)).number())) * v_r)), (v_cy + (V(std::sin(((v_b - v_phi)).number())) * v_r)), v_s, ((v_b - v_phi) - v_own), (-V(1))});
                }
            }
            (v_ctx.at(L"fillStyle"_k) = v_layC({v_sc, v_k}));
            v_ctx.invoke(L"fill"_k, {v_fillP});
            (v_ctx.at(L"strokeStyle"_k) = v_tintC({v_sc, (v_k * V(2.4))}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.0028))}));
            v_ctx.invoke(L"stroke"_k, {v_lineP});
            (v_ctx.at(L"strokeStyle"_k) = v_layC({v_sc, (v_k * V(0.9))}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_U * V(0.002))}));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            v_ctx.invoke(L"beginPath"_k);
            V sourceentry224 = list({list({(v_U * V(0.46)), (-V(1))}), list({(v_U * V(0.82)), V(1)})});
            for(V entry224 : sourceentry224.each()){
                verifyBudget();
                V item225 = entry224;
                V v_rr = item225[0u];
                V v_dir = item225[1u];
                for(V v_q = V(0); V(v_q <= (V(2) * v_n)); (v_q++)){
                    verifyBudget();
                    V v_a = ((((-v_rot) * v_dir) * V(1.5)) + (v_q * v_seg));
                    V v_x = (v_cx + (V(std::cos((v_a).number())) * v_rr));
                    V v_y = (v_cy + (V(std::sin((v_a).number())) * v_rr));
                    (v_q ? v_ctx.invoke(L"lineTo"_k, {v_x, v_y}) : v_ctx.invoke(L"moveTo"_k, {v_x, v_y}));
                }
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    V v_marbleCv = formula([=](Arguments args226) mutable -> V {
        V v_P = args226[0];
        V v_px = args226[1];
        V v_c1 = args226[2];
        V v_c2 = args226[3];
        return v_cached({(L"marb|"_v + string(v_P[L"seed"_k]) + L"|"_v + string(v_px) + L"|"_v + string(v_c1) + L"|"_v + string(v_c2) + L"|"_v + string((v_P[L"acc"_k] ? V(1) : V(0)))), formula([=](Arguments ) mutable -> V {
            V v_c = v_mkCv({v_px, v_px});
            V v_x = v_c.invoke(L"getContext"_k, {L"2d"_v});
            V v_id = v_x.invoke(L"createImageData"_k, {v_px, v_px});
            V v_d = v_id[L"data"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_a = ([&](V t)->V{return bool(t) ? t : V(0.7);})(v_P[L"ang"_k]);
            V v_ca = V(std::cos((v_a).number()));
            V v_sa = V(std::sin((v_a).number()));
            V v_cb = V(std::cos(((v_a + V(1.1))).number()));
            V v_sb = V(std::sin(((v_a + V(1.1))).number()));
            V v_fq = (([&](V t)->V{return bool(t) ? t : V(3);})(v_P[L"freq"_k]) * v_TAU);
            V v_tb = ([&](V t)->V{return bool(t) ? t : V(5);})(v_P[L"turb"_k]);
            V v_A = root[L"hex"_k]({v_c1});
            V v_B = root[L"hex"_k]({v_c2});
            for(V v_j = V(0); V(v_j < v_px); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_px); (v_i++)){
                    verifyBudget();
                    V v_u = (v_i / v_px);
                    V v_v = (v_j / v_px);
                    V v_X = (v_u * V(3));
                    V v_Y = (v_v * V(3));
                    V v_s1 = V(std::sin((((((v_u * v_ca) + (v_v * v_sa)) * v_fq) + (v_fbm2({v_X, v_Y, v_sd, V(4)}) * v_tb))).number()));
                    V v_w1 = (V(1) - V(std::abs((v_s1).number())));
                    V v_cloud = v_clamp({((v_fbm2({((v_X * V(0.9)) + V(11)), (v_Y * V(0.9)), (v_sd + V(21)), V(2)}) - V(0.42)) * V(1.6))});
                    V v_a1 = (((V(std::pow((v_w1).number(), (V(14)).number())) * (V(0.45) + (V(0.55) * v_noise2({((v_X * V(2.2)) + V(3)), (v_Y * V(2.2)), (v_sd + V(3))})))) + (V(std::pow((v_w1).number(), (V(4)).number())) * V(0.08))) + (v_cloud * V(0.22)));
                    V v_a2 = V(0);
                    if(v_P[L"acc"_k]){
                        V v_s2 = V(std::sin(((((((v_u * v_cb) + (v_v * v_sb)) * v_fq) * V(1.6)) + ((v_fbm2({((v_X * V(1.4)) + V(5)), (v_Y * V(1.4)), (v_sd + V(9)), V(3)}) * v_tb) * V(1.3)))).number()));
                        (v_a2 = (V(std::pow(((V(1) - V(std::abs((v_s2).number())))).number(), (V(12)).number())) * V(0.5)));
                    }
                    V v_al = (v_a1 + (v_a2 * (V(1) - v_a1)));
                    V v_o = (((v_j * v_px) + v_i) * V(4));
                    if(V(v_al <= V(0.003))){
                        (v_d.at((v_o + V(3))) = V(0));
                        continue;
                    }
                    V v_f = ((v_a2 * (V(1) - v_a1)) / v_al);
                    (v_d.at(v_o) = (v_A[V(0)] + ((v_B[V(0)] - v_A[V(0)]) * v_f)));
                    (v_d.at((v_o + V(1))) = (v_A[V(1)] + ((v_B[V(1)] - v_A[V(1)]) * v_f)));
                    (v_d.at((v_o + V(2))) = (v_A[V(2)] + ((v_B[V(2)] - v_A[V(2)]) * v_f)));
                    (v_d.at((v_o + V(3))) = round((V(255) * v_clamp({v_al}))));
                }
            }
            v_x.invoke(L"putImageData"_k, {v_id, V(0), V(0)});
            return v_c;
        })});
    });
    v_bgReg({L"marble"_v, record({
        {L"name"_k, L"大理石"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args228) mutable -> V {
            V v_rng = args228[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"ang"_k, v_rng.invoke(L"range"_k, {V(0), V(3.14)})}, {L"freq"_k, v_rng.invoke(L"range"_k, {V(1.4), V(2.2)})}, {L"turb"_k, v_rng.invoke(L"range"_k, {V(7), V(10)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.17), V(0.22)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"draw"_k, formula([=](Arguments args229) mutable -> V {
            V v_env = args229[0];
            V v_P = args229[1];
            V v_ctx = args229[2];
            V item230 = v_env;
            V v_W = item230[L"W"_k];
            V v_H = item230[L"H"_k];
            V v_sc = item230[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_e = v_fadeIn({v_env, V(1)});
            V v_U = v_Umin({v_env});
            V v_M = (v_U * V(0.12));
            V v_s = (([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]) % V(13));
            V v_c2 = (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) > V(1.3)) ? v_sc[L"accent"_k] : ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"accent2"_k]));
            V v_key = (L"marbP|"_v + string(v_P[L"seed"_k]) + L"|"_v + string(([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"ang"_k]).invoke(L"toFixed"_k, {V(3)})) + L"|"_v + string(([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"freq"_k]).invoke(L"toFixed"_k, {V(3)})) + L"|"_v + string(([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"turb"_k]).invoke(L"toFixed"_k, {V(3)})) + L"|"_v + string((v_P[L"acc"_k] ? V(1) : V(0))) + L"|"_v + string(v_sc[L"fg"_k]) + L"|"_v + string(v_c2));
            V v_pl = v_plate({v_key, v_env, (v_M * V(2)), (v_M * V(2)), formula([=](Arguments args231) mutable -> V {
                V v_x = args231[0];
                V v_w = args231[1];
                V v_h = args231[2];
                V v_D = maximum({v_w, v_h});
                V v_px = v_clamp({round((v_D * minimum({V(0.2), (v_resQ({v_env}) * V(0.28))}))), V(96), V(440)});
                (v_x.at(L"imageSmoothingEnabled"_k) = V(true));
                (v_x.at(L"imageSmoothingQuality"_k) = L"high"_v);
                v_x.invoke(L"drawImage"_k, {v_marbleCv({v_P, v_px, v_sc[L"fg"_k], v_c2}), ((v_w - v_D) / V(2)), ((v_h - v_D) / V(2)), v_D, v_D});
                return {};
            })});
            (v_ctx.at(L"globalAlpha"_k) = ((([&](V t)->V{return bool(t) ? t : V(0.23);})(v_P[L"k"_k]) * v_e) * (v_isDark({v_sc[L"bg"_k]}) ? V(1) : V(0.8))));
            v_blit({v_ctx, v_env, v_pl, (v_M + ((v_M * V(0.9)) * V(std::sin(((((v_t * V(0.06)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k])) + v_s)).number())))), (v_M + ((v_M * V(0.9)) * V(std::cos((((v_t * V(0.045)) + (v_s * V(2)))).number()))))});
            return {};
        })}
    })});
    v_bgReg({L"paperCut"_v, record({
        {L"name"_k, L"切り絵"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args232) mutable -> V {
            V v_rng = args232[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"L"_k, v_rng.invoke(L"int"_k, {V(3), V(4)})}, {L"lobes"_k, v_rng.invoke(L"int"_k, {V(5), V(9)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.09)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"p"_k, v_rng.invoke(L"range"_k, {V(2.4), V(3.2)})}});
        })},
        {L"draw"_k, formula([=](Arguments args233) mutable -> V {
            V v_env = args233[0];
            V v_P = args233[1];
            V v_ctx = args233[2];
            V item234 = v_env;
            V v_W = item234[L"W"_k];
            V v_H = item234[L"H"_k];
            V v_sc = item234[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"seed"_k]);
            V v_U = v_Umin({v_env});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_bt = v_bgT({v_env});
            V v_L = ([&](V t)->V{return bool(t) ? t : V(3);})(v_P[L"L"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.075);})(v_P[L"k"_k]);
            V v_pe = (V(2) / ([&](V t)->V{return bool(t) ? t : V(2.8);})(v_P[L"p"_k]));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_N = V(144);
            V v_lobes = ([&](V t)->V{return bool(t) ? t : V(6);})(v_P[L"lobes"_k]);
            for(V v_i = V(0); V(v_i < v_L); (v_i++)){
                verifyBudget();
                V v_d = (V(v_L > V(1)) ? (((v_L - V(1)) - v_i) / (v_L - V(1))) : V(0));
                V v_inP = v_E[L"outCubic"_k]({v_clamp({((v_bt - (v_i * V(0.1))) / V(0.8))})});
                V v_grow = (V(1) + ((V(1) - v_inP) * V(0.7)));
                V v_rx = ((v_W * (V(0.41) + (V(0.17) * (V(1) - v_d)))) * v_grow);
                V v_ry = ((v_H * (V(0.38) + (V(0.17) * (V(1) - v_d)))) * v_grow);
                V v_ph = (root[L"r"_k]({v_sd, v_i, V(1)}) * v_TAU);
                V v_sw = ((v_t * V(0.25)) * ((v_i % V(2)) ? V(1) : (-V(1))));
                V v_ox = (((V(std::sin((((v_t * V(0.35)) + v_i)).number())) * v_U) * V(0.006)) * (v_i + V(1)));
                V v_oy = (((V(std::cos((((v_t * V(0.3)) + v_i)).number())) * v_U) * V(0.004)) * (v_i + V(1)));
                V v_path = makePath();
                v_path.invoke(L"rect"_k, {(-v_W), (-v_H), (v_W * V(3)), (v_H * V(3))});
                for(V v_j = V(0); V(v_j < v_N); (v_j++)){
                    verifyBudget();
                    V v_th = ((v_j / v_N) * v_TAU);
                    V v_c = V(std::cos((v_th).number()));
                    V v_s = V(std::sin((v_th).number()));
                    V v_wv = ((V(1) + (V(0.035) * V(std::sin((((((v_lobes + v_i) * v_th) + v_ph) + v_sw)).number())))) + (V(0.014) * V(std::sin(((((((v_lobes * V(2)) + V(3)) * v_th) - (v_ph * V(1.3))) - (v_sw * V(0.7)))).number()))));
                    V v_x = ((v_cx + v_ox) + (((v_rx * sign(v_c)) * V(std::pow((V(std::abs((v_c).number()))).number(), (v_pe).number()))) * v_wv));
                    V v_y = ((v_cy + v_oy) + (((v_ry * sign(v_s)) * V(std::pow((V(std::abs((v_s).number()))).number(), (v_pe).number()))) * v_wv));
                    (v_j ? v_path.invoke(L"lineTo"_k, {v_x, v_y}) : v_path.invoke(L"moveTo"_k, {v_x, v_y}));
                }
                v_path.invoke(L"closePath"_k);
                V v_sh = (v_U * V(0.009));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_sh * V(0.4)), v_sh});
                (v_ctx.at(L"fillStyle"_k) = (L"rgba(0,0,0,"_v + string((v_dk ? V(0.32) : V(0.12))) + L")"_v));
                v_ctx.invoke(L"fill"_k, {v_path, L"evenodd"_v});
                v_ctx.invoke(L"restore"_k);
                V v_hue = (([&](V t)->V{return bool(t) ? (v_i % V(2)) : t;})(v_P[L"acc"_k]) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
                (v_ctx.at(L"fillStyle"_k) = (v_dk ? root[L"mix"_k]({v_sc[L"bg"_k], v_hue, (v_k * (V(0.5) + ((V(0.7) * (v_i + V(1))) / v_L)))}) : root[L"mix"_k]({v_sc[L"bg"_k], ((v_i % V(2)) ? v_hue : L"#FFFFFF"_v), (((v_i % V(2)) ? v_k : V(0.35)) * (V(0.6) + ((V(0.5) * (v_i + V(1))) / v_L)))})));
                v_ctx.invoke(L"fill"_k, {v_path, L"evenodd"_v});
            }
            return {};
        })}
    })});
    V v_KM = formula([=](Arguments args235) mutable -> V {
        V v_env = args235[0];
        return v_clamp({(([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]) * V(1.25)), V(0), V(1.25)});
    });
    V v_cuOf = formula([=](Arguments args236) mutable -> V {
        V v_env = args236[0];
        return v_clamp({(v_env[L"lt"_k] / maximum({V(0.3), v_env[L"cut"_k][L"dur"_k]}))});
    });
    V v_lagOf = formula([=](Arguments args237) mutable -> V {
        V v_env = args237[0];
        return maximum({V(0), (([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]) - v_env[L"lt"_k])});
    });
    V v_seedOf = formula([=](Arguments args238) mutable -> V {
        V v_env = args238[0];
        return (v_env[L"cut"_k][L"seed"_k] | V(0));
    });
    V v_beatSince = formula([=](Arguments args239) mutable -> V {
        V v_env = args239[0];
        V v_per = args239[1];
        if(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.15)) : t;})(v_env[L"beat"_k])){
            V v_s = (v_env[L"beat"_k][L"since"_k] - v_lagOf({v_env}));
            if(V(v_s < V(0))){
                (v_s += v_env[L"beat"_k][L"len"_k]);
            }
            return v_s;
        }
        return v_wrap({v_env[L"lt"_k], v_per});
    });
    v_reg({L"cam"_v, L"orbitDrift"_v, record({
        {L"name"_k, L"周回"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args240) mutable -> V {
            V v_rng = args240[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a0"_k, v_rng.invoke(L"range"_k, {V(0), V(6.28)})}, {L"sp"_k, v_rng.invoke(L"range"_k, {V(1.1), V(1.6)})}});
        })},
        {L"get"_k, formula([=](Arguments args241) mutable -> V {
            V v_env = args241[0];
            V v_P = args241[1];
            V v_K = v_KM({v_env});
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            V v_th = (([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"a0"_k]) + ((v_d * v_env[L"lt"_k]) * ([&](V t)->V{return bool(t) ? t : V(1.3);})(v_P[L"sp"_k])));
            V v_r = v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / V(0.7))})});
            return record({{L"x"_k, ((((V(std::cos((v_th).number())) * v_env[L"W"_k]) * V(0.016)) * v_K) * v_r)}, {L"y"_k, ((((V(std::sin((v_th).number())) * v_env[L"H"_k]) * V(0.02)) * v_K) * v_r)}, {L"rot"_k, ((((V(std::sin((v_th).number())) * V(0.9)) * v_K) * v_r) * v_d)}, {L"s"_k, V(1.02)}});
        })}
    })});
    v_reg({L"cam"_v, L"barrelRoll"_v, record({
        {L"name"_k, L"バレルロール"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.5)},
        {L"strong"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args242) mutable -> V {
            V v_rng = args242[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(70), V(110)})}, {L"d"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.55)})}});
        })},
        {L"get"_k, formula([=](Arguments args243) mutable -> V {
            V v_env = args243[0];
            V v_P = args243[1];
            V v_K = minimum({V(1), v_KM({v_env})});
            V v_q = v_clamp({(v_env[L"lt"_k] / ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_P[L"d"_k]))});
            if(V(v_q >= V(1))){
                return record();
            }
            V v_r = (V(1) - v_E[L"outBack"_k]({v_q, V(1.3)}));
            return record({{L"rot"_k, (((([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]) * ([&](V t)->V{return bool(t) ? t : V(90);})(v_P[L"a"_k])) * v_K) * v_r)}, {L"s"_k, (V(1) - ((V(0.12) * v_K) * V(std::sin(((V(3.141592653589793) * minimum({V(1), (v_q * V(1.25))}))).number()))))}, {L"blur"_k, ((V(9) * v_K) * v_clamp({(V(1) - (v_q * V(2.2)))}))}});
        })}
    })});
    v_reg({L"cam"_v, L"pendulumSway"_v, record({
        {L"name"_k, L"振り子"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args244) mutable -> V {
            V v_rng = args244[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(1.8), V(2.6)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(2), V(3)})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"get"_k, formula([=](Arguments args245) mutable -> V {
            V v_env = args245[0];
            V v_P = args245[1];
            V v_K = v_KM({v_env});
            V v_damp = (V(0.75) + (V(0.25) * V(std::exp((((-v_env[L"lt"_k]) * V(0.6))).number()))));
            V v_L = (v_env[L"W"_k] * V(0.62));
            V v_phi = (((((([&](V t)->V{return bool(t) ? t : V(2.2);})(v_P[L"a"_k]) * v_K) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"side"_k])) * V(std::cos((((v_env[L"lt"_k] / ([&](V t)->V{return bool(t) ? t : V(2.4);})(v_P[L"per"_k])) * v_TAU)).number()))) * v_damp) * v_DEG);
            return record({{L"x"_k, ((-v_L) * V(std::sin((v_phi).number())))}, {L"y"_k, ((-v_L) * (V(1) - V(std::cos((v_phi).number()))))}, {L"rot"_k, (v_phi / v_DEG)}, {L"s"_k, V(1.02)}});
        })}
    })});
    v_reg({L"cam"_v, L"focusIn"_v, record({
        {L"name"_k, L"ピント合わせ"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args246) mutable -> V {
            V v_rng = args246[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.5), V(0.8)})}, {L"b"_k, v_rng.invoke(L"range"_k, {V(10), V(15)})}});
        })},
        {L"get"_k, formula([=](Arguments args247) mutable -> V {
            V v_env = args247[0];
            V v_P = args247[1];
            V v_K = v_KM({v_env});
            V v_q = v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / ([&](V t)->V{return bool(t) ? t : V(0.65);})(v_P[L"d"_k]))})});
            return record({{L"blur"_k, (((V(1) - v_q) * ([&](V t)->V{return bool(t) ? t : V(12);})(v_P[L"b"_k])) * minimum({V(1), v_K}))}, {L"s"_k, ((V(1) + (V(0.03) * (V(1) - v_q))) + ((V(0.012) * v_K) * v_cuOf({v_env})))}});
        })}
    })});
    v_reg({L"cam"_v, L"rackFocus"_v, record({
        {L"name"_k, L"ピンぼけ"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args248) mutable -> V {
            V v_rng = args248[0];
            return record({{L"b"_k, v_rng.invoke(L"range"_k, {V(5), V(8)})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.6), V(0.7)})}});
        })},
        {L"get"_k, formula([=](Arguments args249) mutable -> V {
            V v_env = args249[0];
            V v_P = args249[1];
            V v_K = v_KM({v_env});
            V v_dur = v_env[L"cut"_k][L"dur"_k];
            V v_st = maximum({(v_dur * ([&](V t)->V{return bool(t) ? t : V(0.65);})(v_P[L"at"_k])), (v_dur - V(0.9))});
            V v_q = v_E[L"inOutSine"_k]({v_clamp({((v_env[L"lt"_k] - v_st) / maximum({V(0.2), (v_dur - v_st)}))})});
            return record({{L"blur"_k, ((v_q * ([&](V t)->V{return bool(t) ? t : V(6.5);})(v_P[L"b"_k])) * minimum({V(1), v_K}))}, {L"s"_k, (V(1.01) - ((V(0.02) * v_q) * v_K))}, {L"y"_k, ((v_env[L"H"_k] * V(0.004)) * v_q)}});
        })}
    })});
    v_reg({L"cam"_v, L"earthquake"_v, record({
        {L"name"_k, L"地震"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.5)},
        {L"strong"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args250) mutable -> V {
            V v_rng = args250[0];
            return record({{L"per"_k, v_rng.invoke(L"range"_k, {V(0.55), V(0.8)})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.85), V(1.1)})}});
        })},
        {L"get"_k, formula([=](Arguments args251) mutable -> V {
            V v_env = args251[0];
            V v_P = args251[1];
            V v_K = (v_KM({v_env}) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"a"_k]));
            V v_hit = V(std::exp((((-v_beatSince({v_env, ([&](V t)->V{return bool(t) ? t : V(0.65);})(v_P[L"per"_k])})) * V(7))).number()));
            V v_amp = (v_K * (V(0.14) + v_hit));
            V v_sd = v_seedOf({v_env});
            V v_st = v_env[L"step"_k];
            return record({{L"x"_k, (((root[L"rs"_k]({v_sd, v_st, V(11)}) * v_env[L"W"_k]) * V(0.005)) * v_amp)}, {L"y"_k, (((root[L"rs"_k]({v_sd, v_st, V(12)}) * v_env[L"H"_k]) * V(0.014)) * v_amp)}, {L"rot"_k, ((root[L"rs"_k]({v_sd, v_st, V(13)}) * V(0.45)) * v_amp)}, {L"s"_k, (V(1.02) + ((V(0.012) * v_hit) * v_K))}, {L"blur"_k, ((V(1.5) * v_hit) * v_K)}});
        })}
    })});
    v_reg({L"cam"_v, L"floatNoise"_v, record({
        {L"name"_k, L"浮遊"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args252) mutable -> V {
            V v_rng = args252[0];
            return record({{L"f"_k, v_rng.invoke(L"range"_k, {V(0.8), V(1.2)})}});
        })},
        {L"get"_k, formula([=](Arguments args253) mutable -> V {
            V v_env = args253[0];
            V v_P = args253[1];
            V v_K = v_KM({v_env});
            V v_t = (v_env[L"lt"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"f"_k]));
            V v_sd = (v_seedOf({v_env}) + V(7));
            return record({{L"x"_k, (((root[L"noise1"_k]({(v_t * V(0.6)), v_sd}) * v_env[L"W"_k]) * V(0.02)) * v_K)}, {L"y"_k, (((((root[L"noise1"_k]({((v_t * V(0.5)) + V(5)), (v_sd + V(1))}) * V(0.7)) + (V(0.3) * V(std::sin(((v_t * V(1.3))).number())))) * v_env[L"H"_k]) * V(0.024)) * v_K)}, {L"rot"_k, ((root[L"noise1"_k]({((v_t * V(0.3)) + V(9)), (v_sd + V(2))}) * V(1.3)) * v_K)}, {L"s"_k, (V(1.025) + (V(0.012) * V(std::sin(((v_t * V(0.8))).number()))))}});
        })}
    })});
    v_reg({L"cam"_v, L"vertigo"_v, record({
        {L"name"_k, L"めまい"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args254) mutable -> V {
            V v_rng = args254[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.05), V(0.07)})}});
        })},
        {L"get"_k, formula([=](Arguments args255) mutable -> V {
            V v_env = args255[0];
            V v_P = args255[1];
            V v_K = v_KM({v_env});
            V v_z = v_E[L"inOutSine"_k]({v_cuOf({v_env})});
            V v_w = V(std::sin(((v_env[L"lt"_k] * V(2.3))).number()));
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            return record({{L"s"_k, (V(1) + ((([&](V t)->V{return bool(t) ? t : V(0.06);})(v_P[L"a"_k]) * v_K) * v_z))}, {L"sx"_k, (V(1) + (((V(0.03) * v_K) * v_z) * v_w))}, {L"sy"_k, (V(1) - (((V(0.026) * v_K) * v_z) * v_w))}, {L"skx"_k, ((((V(2.2) * v_K) * v_z) * V(std::sin(((v_env[L"lt"_k] * V(1.7))).number()))) * v_d)}, {L"rot"_k, ((((V(0.8) * v_K) * v_z) * V(std::sin((((v_env[L"lt"_k] * V(1.1)) + V(1))).number()))) * v_d)}});
        })}
    })});
    v_reg({L"cam"_v, L"tiltDown"_v, record({
        {L"name"_k, L"ティルトダウン"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args256) mutable -> V {
            V v_rng = args256[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.024), V(0.032)})}});
        })},
        {L"get"_k, formula([=](Arguments args257) mutable -> V {
            V v_env = args257[0];
            V v_P = args257[1];
            V v_K = v_KM({v_env});
            V v_q = v_E[L"outCubic"_k]({v_cuOf({v_env})});
            V v_a = ((v_env[L"H"_k] * ([&](V t)->V{return bool(t) ? t : V(0.028);})(v_P[L"a"_k])) * v_K);
            return record({{L"y"_k, (v_a * (V(1.2) - (V(1.6) * v_q)))}, {L"s"_k, (V(1.035) - (V(0.02) * v_q))}});
        })}
    })});
    v_reg({L"cam"_v, L"spiralIn"_v, record({
        {L"name"_k, L"渦ズーム"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"plan"_k, formula([=](Arguments args258) mutable -> V {
            V v_rng = args258[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a0"_k, v_rng.invoke(L"range"_k, {V(0), V(6.28)})}, {L"d"_k, v_rng.invoke(L"range"_k, {V(0.9), V(1.3)})}});
        })},
        {L"get"_k, formula([=](Arguments args259) mutable -> V {
            V v_env = args259[0];
            V v_P = args259[1];
            V v_K = v_KM({v_env});
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / ([&](V t)->V{return bool(t) ? t : V(1.1);})(v_P[L"d"_k]))})});
            V v_r = (V(1) - v_e);
            V v_th = (([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"a0"_k]) + (((v_d * v_e) * v_TAU) * V(0.8)));
            return record({{L"x"_k, ((((V(std::cos((v_th).number())) * v_env[L"W"_k]) * V(0.03)) * v_K) * v_r)}, {L"y"_k, ((((V(std::sin((v_th).number())) * v_env[L"H"_k]) * V(0.035)) * v_K) * v_r)}, {L"rot"_k, ((((-v_d) * V(7)) * v_K) * v_r)}, {L"s"_k, ((V(1) - ((V(0.08) * v_K) * v_r)) + ((V(0.015) * v_K) * v_cuOf({v_env})))}});
        })}
    })});
    V v_snapCache = cache();
    V v_snapTime = formula([=](Arguments args260) mutable -> V {
        V v_env = args260[0];
        V v_at = args260[1];
        V v_c = v_env[L"cut"_k];
        V v_v = v_snapCache.invoke(L"get"_k, {v_c});
        if(V((v_v).present())){
            return v_v;
        }
        (v_v = (v_c[L"dur"_k] * v_at));
        V sourceentry261 = ([&](V t)->V{return bool(t) ? t : list({});})(([&](V t)->V{return bool(t) ? v_env[L"plan"_k][L"beats"_k] : t;})(v_env[L"plan"_k]));
        for(V entry261 : sourceentry261.each()){
            verifyBudget();
            V v_b = entry261;
            V v_r = (v_b - v_c[L"start"_k]);
            if(([&](V t)->V{return bool(t) ? V(v_r <= (v_c[L"dur"_k] * V(0.72))) : t;})(V(v_r >= (v_c[L"dur"_k] * V(0.38))))){
                (v_v = v_r);
                break;
            }
        }
        v_snapCache.invoke(L"set"_k, {v_c, v_v});
        return v_v;
    });
    v_reg({L"cam"_v, L"snapPan"_v, record({
        {L"name"_k, L"スナップパン"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args262) mutable -> V {
            V v_rng = args262[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.024), V(0.032)})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.45), V(0.6)})}});
        })},
        {L"get"_k, formula([=](Arguments args263) mutable -> V {
            V v_env = args263[0];
            V v_P = args263[1];
            V v_K = v_KM({v_env});
            V v_dur = v_env[L"cut"_k][L"dur"_k];
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            V v_A = (((v_env[L"W"_k] * ([&](V t)->V{return bool(t) ? t : V(0.028);})(v_P[L"a"_k])) * v_K) * v_d);
            V v_drift = ((((v_env[L"W"_k] * V(0.005)) * v_K) * v_d) * (v_cuOf({v_env}) - V(0.5)));
            if(V(v_dur < V(1.1))){
                return record({{L"x"_k, ((v_A * V(0.5)) * (V(1) - (V(2) * v_cuOf({v_env}))))}, {L"s"_k, V(1.02)}});
            }
            V v_dt = (v_env[L"lt"_k] - v_snapTime({v_env, ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_P[L"at"_k])}));
            V v_q = v_E[L"inOutCubic"_k]({v_clamp({(v_dt / V(0.16))})});
            V v_bell = (([&](V t)->V{return bool(t) ? V(v_dt < V(0.16)) : t;})(V(v_dt > V(0))) ? V(std::sin((((V(3.141592653589793) * v_dt) / V(0.16))).number())) : V(0));
            return record({{L"x"_k, ((v_A * (V(1) - (V(2) * v_q))) - v_drift)}, {L"s"_k, (V(1.02) + (V(0.015) * v_bell))}, {L"skx"_k, ((((-v_d) * V(5)) * v_K) * v_bell)}, {L"blur"_k, ((V(14) * v_K) * v_bell)}});
        })}
    })});
    v_reg({L"cam"_v, L"jelly"_v, record({
        {L"name"_k, L"ぷるん"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args264) mutable -> V {
            V v_rng = args264[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.065)})}, {L"f"_k, v_rng.invoke(L"range"_k, {V(18), V(24)})}});
        })},
        {L"get"_k, formula([=](Arguments args265) mutable -> V {
            V v_env = args265[0];
            V v_P = args265[1];
            V v_K = v_KM({v_env});
            V v_t = v_env[L"lt"_k];
            V v_f = ([&](V t)->V{return bool(t) ? t : V(21);})(v_P[L"f"_k]);
            V v_w = (V(std::exp((((-v_t) * V(5))).number())) * V(std::cos(((v_t * v_f)).number())));
            if(([&](V t)->V{return bool(t) ? V(v_t > V(0.6)) : t;})(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.2)) : t;})(v_env[L"beat"_k]))){
                V v_s = v_beatSince({v_env, V(0.6)});
                (v_w += ((V(0.45) * V(std::exp((((-v_s) * V(7))).number()))) * V(std::cos(((v_s * v_f)).number()))));
            }
            V v_A = (([&](V t)->V{return bool(t) ? t : V(0.055);})(v_P[L"a"_k]) * v_K);
            return record({{L"sx"_k, (V(1) + (v_A * v_w))}, {L"sy"_k, (V(1) - ((v_A * v_w) * V(0.9)))}, {L"y"_k, (((v_env[L"H"_k] * V(0.008)) * v_K) * v_w)}, {L"s"_k, V(1.01)}});
        })}
    })});
}
}
