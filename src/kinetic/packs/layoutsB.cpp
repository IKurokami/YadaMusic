// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_layoutsB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_layoutsB(V root){
    V v_buildCloud=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"layoutsB"_v;
    V v_clean = formula([=](Arguments args1) mutable -> V {
        V v_t = args1[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_slotsOf = formula([=](Arguments args2) mutable -> V {
        V v_t = args2[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s\\u3000]+", L"g"), L" "_v})});
    });
    V v_romaOf = formula([=](Arguments args3) mutable -> V {
        V v_t = args3[0];
        V v_c = v_clean({v_t});
        if(V(!regex(L"[\\u3041-\\u30ff]", L"").invoke(L"test"_k, {v_c}))){
            return V(nullptr);
        }
        V v_r = root[L"romaji"_k]({v_c});
        return (v_r ? v_r.invoke(L"toUpperCase"_k) : V(nullptr));
    });
    V v_splitL = formula([=](Arguments args4) mutable -> V {
        V v_t = args4[0];
        V v_per = args4[1];
        V v_ls = root[L"splitLines"_k]({v_t, v_per}).invoke(L"split"_k, {L"\n"_v});
        V v_out = list({});
        V sourceentry5 = v_ls;
        for(V entry5 : sourceentry5.each()){
            verifyBudget();
            V v_l = entry5;
            if(([&](V t)->V{return bool(t) ? flatten({v_l}).invoke(L"every"_k, {formula([&](Arguments args6) mutable -> V {
                V v_c = args6[0];
                return ([&](V t)->V{return bool(t) ? t : V(v_c == L" "_v);})(root[L"isPunct"_k]({v_c}));
            })}) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_l);
            }else{
                v_out.invoke(L"push"_k, {v_l});
            }
        }
        return v_out.invoke(L"join"_k, {L"\n"_v});
    });
    V v_fontsOf = formula([=](Arguments args7) mutable -> V {
        V v_st = args7[0];
        V v_roles = args7[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_monoF = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_inE = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        V v_d = fallback(args9[1], V(0.35));
        V v_delay = fallback(args9[2], V(0));
        return v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_outK = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_gIn = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        return ([&](V t)->V{return bool(t) ? V(v_env[L"pOut"_k] <= V(0)) : t;})(V(v_env[L"lt"_k] < V(0.6)));
    });
    V v_plateHold = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        return V(!list({L"still"_v, L"jitter"_v, L"breathe"_v, L"glitchtick"_v}).invoke(L"includes"_k, {v_env[L"cut"_k][L"hold"_k]}));
    });
    V v_bbRect = formula([=](Arguments args13) mutable -> V {
        V v_x0 = args13[0];
        V v_y0 = args13[1];
        V v_x1 = args13[2];
        V v_y1 = args13[3];
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}, {L"boxes"_k, list({})}});
    });
    V v_U = root[L"unionBB"_k];
    V v_miAt = formula([=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        V v_t = args14[1];
        return (maximum({V(0), v_t}) / maximum({V(0.005), ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_env[L"cut"_k][L"stagger"_k])}));
    });
    V v__onc = cache();
    V v_onCol = formula([=](Arguments args15) mutable -> V {
        V v_sc = args15[0];
        V v_fill = args15[1];
        V v_key = ((((v_fill + v_sc[L"bg"_k]) + v_sc[L"fg"_k]) + v_sc[L"ink"_k]) + v_sc[L"accent"_k]);
        V v_v = v__onc.invoke(L"get"_k, {v_key});
        if(v_v){
            return v_v;
        }
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry16 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"sub"_k]});
        for(V entry16 : sourceentry16.each()){
            verifyBudget();
            V v_c = entry16;
            if(([&](V t)->V{return bool(t) ? t : V(v_c == v_fill);})(V(!v_c))){
                continue;
            }
            V v_k = root[L"contrast"_k]({v_c, v_fill});
            if(V(v_k > v_bv)){
                (v_bv = v_k);
                (v_best = v_c);
            }
        }
        (v_v = (V(v_bv >= V(2.4)) ? v_best : (V(root[L"lum"_k]({v_fill}) > V(0.5)) ? L"#111111"_v : L"#FFFFFF"_v)));
        if(V(v__onc[L"size"_k] > V(200))){
            v__onc.invoke(L"clear"_k);
        }
        v__onc.invoke(L"set"_k, {v_key, v_v});
        return v_v;
    });
    V v_plateCol = formula([=](Arguments args17) mutable -> V {
        V v_sc = args17[0];
        V v_pref = args17[1];
        V sourceentry18 = v_pref;
        for(V entry18 : sourceentry18.each()){
            verifyBudget();
            V v_c = entry18;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.6)) : t;})(v_c)){
                return v_c;
            }
        }
        return v_sc[L"fg"_k];
    });
    V v_glyphPts = formula([=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry20 = v_lay;
        for(V entry20 : sourceentry20.each()){
            verifyBudget();
            V v_g = entry20;
            if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
                continue;
            }
            v_out.invoke(L"push"_k, {record({{L"ch"_k, v_g[L"ch"_k]}, {L"x"_k, (v_it[L"x"_k] + (v_g[L"x"_k] * v_sx))}, {L"y"_k, (v_it[L"y"_k] + (v_g[L"y"_k] * v_sy))}, {L"w"_k, (v_g[L"w"_k] * v_sx)}, {L"h"_k, (v_g[L"h"_k] * v_sy)}, {L"li"_k, v_g[L"li"_k]}, {L"ci"_k, v_g[L"ci"_k]}, {L"i"_k, v_out[L"length"_k]}})});
        }
        return v_out;
    });
    V v_pathText = formula([=](Arguments args21) mutable -> V {
        V v_env = args21[0];
        V v_chars = args21[1];
        V v_font = args21[2];
        V v_size = args21[3];
        V v_fn = args21[4];
        V v_extra = args21[5];
        if(([&](V t)->V{return bool(t) ? t : V(v_size < V(1));})(V(!v_chars[L"length"_k]))){
            return V{};
        }
        V v_it = assign({record({{L"text"_k, v_chars.invoke(L"join"_k, {L""_v})}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"ghost"_k, V(false)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)});
        (v_it.at(L"_lay"_k) = root[L"layoutText"_k]({v_it}));
        (v_it.at(L"charFn"_k) = formula([=](Arguments args22) mutable -> V {
            V v_i = args22[0];
            V v_g = args22[1];
            V v_r = v_fn({v_i, v_g});
            if(V(!v_r)){
                return record({{L"hide"_k, V(true)}});
            }
            return record({{L"dx"_k, (v_r[L"x"_k] - v_g[L"x"_k])}, {L"dy"_k, (v_r[L"y"_k] - v_g[L"y"_k])}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_r[L"rot"_k])}, {L"s"_k, ([&](V t)->V{return t.present() ? t : V(1);})(v_r[L"s"_k])}, {L"a"_k, ([&](V t)->V{return t.present() ? t : V(1);})(v_r[L"a"_k])}, {L"color"_k, v_r[L"color"_k]}});
        }));
        v_env.invoke(L"draw"_k, {v_it});
        return {};
    });
    V v_mainLines = formula([=](Arguments args23) mutable -> V {
        V v_text = args23[0];
        V v_W = args23[1];
        V v_H = args23[2];
        V v_perL = fallback(args23[3], V(11));
        V v_perP = fallback(args23[4], V(5));
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        V v_n = root[L"glyphCount"_k]({v_t});
        V v_per = (V(v_W < v_H) ? v_perP : v_perL);
        if(V(v_n <= v_per)){
            return v_t;
        }
        return v_splitL({v_t, V(std::ceil(((v_n / V(std::ceil(((v_n / v_per)).number())))).number()))});
    });
    V v__pool = cache();
    V v_poolOf = formula([=](Arguments args24) mutable -> V {
        V v_cut = args24[0];
        V v_key = ((((root[L"lang"_k] + L"|"_v) + v_cut[L"lineText"_k]) + L"|"_v) + v_cut[L"text"_k]);
        V v_p = v__pool.invoke(L"get"_k, {v_key});
        if(V(!v_p)){
            V v_own = flatten({v_clean({(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"lineText"_k]) + v_cut[L"text"_k])})}).invoke(L"filter"_k, {formula([&](Arguments args25) mutable -> V {
                V v_c = args25[0];
                return ([&](V t)->V{return bool(t) ? V(v_c != L"・"_v) : t;})(([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(V(!root[L"isLatin"_k]({v_c}))));
            })});
            (v_p = v_own.invoke(L"concat"_k, {flatten({root[L"pool"_k]({L"kana"_v})}).invoke(L"filter"_k, {formula([&](Arguments args26) mutable -> V {
                V v_c = args26[0];
                V v_i = args26[1];
                return V((v_i % V(2)) == V(0));
            })})}));
            if(V(v__pool[L"size"_k] > V(100))){
                v__pool.invoke(L"clear"_k);
            }
            v__pool.invoke(L"set"_k, {v_key, v_p});
        }
        return v_p;
    });
    V v_rrPath = formula([=](Arguments args27) mutable -> V {
        V v_ctx = args27[0];
        V v_x = args27[1];
        V v_y = args27[2];
        V v_w = args27[3];
        V v_h = args27[4];
        V v_r = args27[5];
        (v_r = maximum({V(0), minimum({v_r, (v_w / V(2)), (v_h / V(2))})}));
        v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), v_y, (v_x + v_w), (v_y + v_h), v_r});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), (v_y + v_h), v_x, (v_y + v_h), v_r});
        v_ctx.invoke(L"arcTo"_k, {v_x, (v_y + v_h), v_x, v_y, v_r});
        v_ctx.invoke(L"arcTo"_k, {v_x, v_y, (v_x + v_w), v_y, v_r});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    root[L"register"_k]({L"layout"_v, L"rain"_v, record({
        {L"name"_k, L"文字の雨"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"busy"_k, V(true)},
        {L"fits"_k, formula([=](Arguments args28) mutable -> V {
            V v_n = args28[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2.4)}, {L"flicker"_k, V(1.4)}, {L"scramble"_k, V(1.4)}, {L"blur"_k, V(1.1)}, {L"type"_k, V(0.3)}, {L"wipe"_k, V(0.4)}, {L"slice"_k, V(0.4)}, {L"stretch"_k, V(0.5)}, {L"assemble"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args29) mutable -> V {
            V v_rng = args29[0];
            V v_cut = args29[1];
            V v_st = args29[2];
            V v_port = V(v_cut[L"H"_k] > v_cut[L"W"_k]);
            V v_monos = ([&](V t)->V{return bool(t) ? t : list({});})(v_st[L"fonts"_k][L"mono"_k]).invoke(L"filter"_k, {formula([&](Arguments args30) mutable -> V {
                V v_k = args30[0];
                return V(v_k == L"dot"_v);
            })});
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"rf"_k, (([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.5)}) : t;})(v_monos[L"length"_k]) ? L"dot"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v})})}))}, {L"orient"_k, (([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {(v_port ? V(0.6) : V(0.3))}) : t;})(V(v_cut[L"n"_k] <= V(7))) ? L"v"_v : L"h"_v)}, {L"density"_k, v_rng.invoke(L"range"_k, {V(0.5), V(0.72)})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.85), V(1.25)})}, {L"tint"_k, v_rng.invoke(L"pick"_k, {list({L"sub"_v, L"sub"_v, L"accent"_v})})}, {L"order"_k, v_rng.invoke(L"pick"_k, {list({L"ltr"_v, L"random"_v, L"random"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args31) mutable -> V {
            V v_env = args31[0];
            V item32 = v_env;
            V v_W = item32[L"W"_k];
            V v_H = item32[L"H"_k];
            V v_sc = item32[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_vert = V(v_Pm[L"orient"_k] == L"v"_v);
            V v_mt = (v_vert ? v_clean({v_cut[L"text"_k]}) : v_mainLines({v_cut[L"text"_k], v_W, v_H, V(11), V(6)}));
            V v_base = record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.1)}, {L"lead"_k, V(1.25)}, {L"vertical"_k, v_vert}});
            (v_base.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * (v_vert ? V(0.5) : V(0.84))), (v_H * (v_vert ? V(0.8) : V(0.5))), v_base}), (v_vert ? (v_H * V(0.15)) : (v_H * V(0.24)))}));
            V v_gl = v_glyphPts({v_base});
            V v_n = v_gl[L"length"_k];
            V v_lb = root[L"itemBox"_k]({v_base});
            V v_kx0 = (v_lb[L"x0"_k] - (v_base[L"size"_k] * V(0.3)));
            V v_kx1 = (v_lb[L"x1"_k] + (v_base[L"size"_k] * V(0.3)));
            V v_ky0 = (v_lb[L"y0"_k] - (v_base[L"size"_k] * V(0.3)));
            V v_ky1 = (v_lb[L"y1"_k] + (v_base[L"size"_k] * V(0.3)));
            V v_pool = v_poolOf({v_cut});
            V v_NP = v_pool[L"length"_k];
            V v_cell = root[L"clamp"_k]({(v_M * V(0.036)), V(16), V(64)});
            V v_cols = V(std::floor(((v_W / v_cell)).number()));
            V v_rows = V(std::ceil(((v_H / v_cell)).number()));
            V v_ox = ((v_W - (v_cols * v_cell)) / V(2));
            V v_bgA = (v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"ltb"_k] / V(0.35))})}) * v_outK({v_env}));
            V v_rs = (v_cell * V(0.72));
            V v_trk = ((v_cell - v_rs) / v_rs);
            V v_tail = (V(v_Pm[L"tint"_k] == L"accent"_v) ? v_sc[L"accent"_k] : v_sc[L"sub"_k]);
            if(V(v_bgA > V(0.01))){
                for(V v_c = V(0); V(v_c < v_cols); (v_c++)){
                    verifyBudget();
                    if(V(root[L"r"_k]({v_s, v_c, V(1)}) > v_Pm[L"density"_k])){
                        continue;
                    }
                    V v_v = (root[L"rr"_k]({V(8), V(16), v_s, v_c, V(2)}) * v_Pm[L"speed"_k]);
                    V v_Ls = root[L"rr"_k]({V(6), V(15), v_s, v_c, V(3)});
                    V v_per = ((v_rows + v_Ls) + root[L"rr"_k]({V(2), (v_rows * V(0.8)), v_s, v_c, V(4)}));
                    V v_hy = ((((v_env[L"ltb"_k] * v_v) + (root[L"r"_k]({v_s, v_c, V(5)}) * v_per)) % v_per) - V(1));
                    V v_r0 = maximum({V(0), V(std::ceil(((v_hy - v_Ls)).number()))});
                    V v_r1 = minimum({(v_rows - V(1)), V(std::floor((v_hy).number()))});
                    if(V(v_r1 < v_r0)){
                        continue;
                    }
                    V v_x = (v_ox + ((v_c + V(0.5)) * v_cell));
                    V v_chs = list({});
                    for(V v_r = v_r0; V(v_r <= v_r1); (v_r++)){
                        verifyBudget();
                        v_chs.invoke(L"push"_k, {v_pool[(root[L"h"_k]({v_s, v_c, v_r, V(std::floor((((v_env[L"step"_k] + (root[L"h"_k]({v_s, v_r, v_c}) & V(15))) / V(14))).number()))}) % v_NP)]});
                    }
                    V v_inK = ([&](V t)->V{return bool(t) ? V(v_x < v_kx1) : t;})(V(v_x > v_kx0));
                    v_env.invoke(L"draw"_k, {record({
                        {L"text"_k, v_chs.invoke(L"join"_k, {L""_v})},
                        {L"font"_k, v_Pm[L"rf"_k]},
                        {L"size"_k, v_rs},
                        {L"track"_k, v_trk},
                        {L"vertical"_k, V(true)},
                        {L"align"_k, L"left"_v},
                        {L"x"_k, v_x},
                        {L"y"_k, (((v_r0 * v_cell) + (v_cell * V(0.5))) - (v_rs * V(0.5)))},
                        {L"color"_k, v_sc[L"sub"_k]},
                        {L"ghost"_k, V(false)},
                        {L"alpha"_k, v_bgA},
                        {L"charFn"_k, formula([=](Arguments args33) mutable -> V {
                            V v_i = args33[0];
                            V v_r = (v_r0 + v_i);
                            V v_d = (v_hy - v_r);
                            V v_a = (V(v_d < V(1)) ? V(1) : (V(0.1) + (V(std::pow(((V(1) - (v_d / v_Ls))).number(), (V(1.4)).number())) * V(0.6))));
                            V v_cy = ((v_r + V(0.5)) * v_cell);
                            if(([&](V t)->V{return bool(t) ? V(v_cy < v_ky1) : t;})(([&](V t)->V{return bool(t) ? V(v_cy > v_ky0) : t;})(v_inK))){
                                (v_a *= V(0.22));
                            }
                            return (V(v_d < V(1)) ? record({{L"a"_k, v_a}, {L"color"_k, v_sc[L"fg"_k]}}) : record({{L"a"_k, v_a}}));
                        })}
                    })});
                }
            }
            V v_span = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.2)), V(0.1), V(0.5)});
            V v_fd = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.1)), V(0.14), V(0.26)});
            V v_rank = v_gl.invoke(L"map"_k, {formula([&](Arguments args34) mutable -> V {
                V v_g = args34[0];
                V v_i = args34[1];
                return v_i;
            })});
            if(V(v_Pm[L"order"_k] == L"random"_v)){
                v_rank.invoke(L"sort"_k, {formula([&](Arguments args35) mutable -> V {
                    V v_a = args35[0];
                    V v_b = args35[1];
                    return (root[L"r"_k]({v_s, v_a, V(31)}) - root[L"r"_k]({v_s, v_b, V(31)}));
                })});
            }
            V v_pos = array(v_n);
            v_rank.invoke(L"forEach"_k, {formula([&](Arguments args36) mutable -> V {
                V v_gi = args36[0];
                V v_k = args36[1];
                (v_pos.at(v_gi) = v_k);
                return {};
            })});
            V v_bb = V(nullptr);
            V v_trailN = V(8);
            V v_ts = root[L"clamp"_k]({(v_base[L"size"_k] * V(0.32)), (v_cell * V(0.8)), (v_cell * V(1.5))});
            V v_tsp = (v_ts * V(1.12));
            v_gl.invoke(L"forEach"_k, {formula([&](Arguments args37) mutable -> V {
                V v_g = args37[0];
                V v_i = args37[1];
                V v_k = (v_vert ? ((v_n - V(1)) - v_i) : v_pos[v_i]);
                V v_ta = ((V(0.05) + v_fd) + ((V(v_n > V(1)) ? (v_k / (v_n - V(1))) : V(0)) * v_span));
                V v_u = ((v_lt - (v_ta - v_fd)) / v_fd);
                if(([&](V t)->V{return bool(t) ? V(v_u < V(2)) : t;})(V(v_u > V(0)))){
                    V v_e = v_E[L"inQuad"_k]({minimum({V(1), v_u})});
                    V v_yh = root[L"lerp"_k]({((-v_tsp) * V(2)), v_g[L"y"_k], v_e});
                    V v_fade = (V(v_u < V(1)) ? V(1) : (V(1) - (v_u - V(1))));
                    V v_chs = list({});
                    for(V v_j = (v_trailN - V(1)); V(v_j >= V(0)); (v_j--)){
                        verifyBudget();
                        v_chs.invoke(L"push"_k, {v_pool[(root[L"h"_k]({v_s, v_i, v_j, (v_env[L"step"_k] >> V(1))}) % v_NP)]});
                    }
                    V v_hs = (V(v_u < V(1)) ? root[L"lerp"_k]({v_ts, v_base[L"size"_k], V(std::pow((v_u).number(), (V(3)).number()))}) : v_base[L"size"_k]);
                    v_env.invoke(L"draw"_k, {record({
                        {L"text"_k, v_chs.invoke(L"join"_k, {L""_v})},
                        {L"font"_k, v_Pm[L"rf"_k]},
                        {L"size"_k, v_ts},
                        {L"track"_k, V(0.12)},
                        {L"vertical"_k, V(true)},
                        {L"align"_k, L"left"_v},
                        {L"x"_k, v_g[L"x"_k]},
                        {L"y"_k, ((v_yh - (v_hs * V(0.5))) - (v_trailN * v_tsp))},
                        {L"color"_k, v_tail},
                        {L"ghost"_k, V(false)},
                        {L"alpha"_k, (v_fade * v_outK({v_env}))},
                        {L"charFn"_k, formula([=](Arguments args38) mutable -> V {
                            V v_j = args38[0];
                            return record({{L"a"_k, (V(std::pow((((v_j + V(1)) / v_trailN)).number(), (V(1.6)).number())) * V(0.95))}});
                        })}
                    })});
                    if(V(v_u < V(1))){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_hs}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, v_yh}, {L"vertical"_k, v_vert}, {L"color"_k, v_sc[L"fg"_k]}, {L"ghost"_k, V(false)}, {L"alpha"_k, (V(0.6) + (V(0.4) * v_u))}})});
                    }
                }
                V v_fl = root[L"clamp"_k]({((v_lt - v_ta) / V(0.45))});
                V v_it = record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_base[L"size"_k]}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, v_g[L"y"_k]}, {L"vertical"_k, v_vert}, {L"color"_k, (V(v_fl < V(1)) ? root[L"mix"_k]({v_sc[L"accent"_k], v_sc[L"fg"_k], v_E[L"outCubic"_k]({v_fl})}) : v_sc[L"fg"_k])}, {L"mi"_k, v_miAt({v_env, v_ta})}});
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                return {};
            })});
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"hanging"_v, record({
        {L"name"_k, L"吊り下げ"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args39) mutable -> V {
            V v_n = args39[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"drop"_k, V(1.8)}, {L"pop"_k, V(1.3)}, {L"cut"_k, V(1.5)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.3)}, {L"stretch"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args40) mutable -> V {
            V v_rng = args40[0];
            V v_cut = args40[1];
            V v_st = args40[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"arc"_v, L"wave"_v, L"random"_v, L"stair"_v})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"tag"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"rail"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.11)})}, {L"kick"_k, v_rng.invoke(L"range"_k, {V(0.16), V(0.26)})}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}});
        })},
        {L"render"_k, formula([=](Arguments args41) mutable -> V {
            V v_env = args41[0];
            V item42 = v_env;
            V v_W = item42[L"W"_k];
            V v_H = item42[L"H"_k];
            V v_sc = item42[L"sc"_k];
            V v_ctx = item42[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_chars = v_slotsOf({v_cut[L"text"_k]});
            V v_n = v_chars[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_rowsN = (([&](V t)->V{return bool(t) ? V(v_n > V(5)) : t;})(V(v_W < v_H)) ? V(2) : V(1));
            V v_per = V(std::ceil(((v_n / v_rowsN)).number()));
            V v_sp = (v_W * (V(v_rowsN > V(1)) ? (V(0.84) / (v_per + V(0.5))) : (V(0.88) / v_per)));
            V v_size = minimum({(v_sp * (v_Pm[L"tag"_k] ? V(0.76) : V(0.84))), (v_M * V(0.19))});
            V v_tagW = (v_size * V(1.12));
            V v_tagH = (v_size * V(1.36));
            V v_csize = (v_Pm[L"tag"_k] ? (v_size * V(0.8)) : v_size);
            V v_railY = (v_Pm[L"rail"_k] ? (v_H * V(0.075)) : (-V(2)));
            V v_out = v_outK({v_env});
            V v_inA = v_inE({v_env, V(0.45)});
            if(v_Pm[L"rail"_k]){
                v_env.invoke(L"line"_k, {list({list({((v_W * V(0.5)) - ((v_W * V(0.52)) * v_inA)), v_railY}), list({((v_W * V(0.5)) + ((v_W * V(0.52)) * v_inA)), v_railY})}), v_sc[L"sub"_k], maximum({V(1.2), (v_M * V(0.0022))}), (V(0.8) * v_out), V(false)});
            }
            V v_gap = root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.35)) / v_n), V(0.03), V(0.08)});
            V v_bb = V(nullptr);
            V v_strokeW = maximum({V(1), (v_M * V(0.0016))});
            V v_items = list({});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                if(V(v_chars[v_i] == L" "_v)){
                    continue;
                }
                V v_row = V(std::floor(((v_i / v_per)).number()));
                V v_j = (v_i - (v_row * v_per));
                V v_cnt = minimum({v_per, (v_n - (v_row * v_per))});
                V v_u = (V(v_cnt > V(1)) ? (v_j / (v_cnt - V(1))) : V(0.5));
                V v_amp = (V(v_rowsN > V(1)) ? V(0.45) : V(1));
                V v_dev;
                if(V(v_Pm[L"shape"_k] == L"arc"_v)){
                    (v_dev = ((((V(std::sin(((V(3.141592653589793) * v_u)).number())) - V(0.55)) * v_H) * V(0.13)) * v_Pm[L"dir"_k]));
                }else{
                    if(V(v_Pm[L"shape"_k] == L"wave"_v)){
                        (v_dev = ((V(std::sin(((((v_u * root[L"TAU"_k]) * V(1.1)) + v_Pm[L"ph"_k])).number())) * v_H) * V(0.08)));
                    }else{
                        if(V(v_Pm[L"shape"_k] == L"stair"_v)){
                            (v_dev = ((((v_u - V(0.5)) * v_H) * V(0.2)) * v_Pm[L"dir"_k]));
                        }else{
                            (v_dev = ((root[L"rs"_k]({v_s, v_i, V(3)}) * v_H) * V(0.08)));
                        }
                    }
                }
                (v_dev = maximum({((-v_H) * V(0.14)), minimum({(v_H * V(0.14)), (v_dev * v_amp)})}));
                V v_ax = (((v_W / V(2)) + ((v_j - ((v_cnt - V(1)) / V(2))) * v_sp)) + (V(v_rowsN > V(1)) ? ((v_row ? V(0.25) : (-V(0.25))) * v_sp) : V(0)));
                V v_cy = (V(v_rowsN > V(1)) ? ((v_row ? (v_H * V(0.64)) : (v_H * V(0.4))) + (v_dev * V(0.5))) : ((v_H * V(0.52)) + v_dev));
                V v_attach = (v_Pm[L"tag"_k] ? ((v_tagH * V(0.5)) - (v_tagH * V(0.1))) : (v_size * V(0.56)));
                V v_L = maximum({(v_H * V(0.06)), ((v_cy - v_attach) - v_railY)});
                V v_T = (V(1.5) * V(std::sqrt(((v_L / (v_H * V(0.45)))).number())));
                V v_w = (root[L"TAU"_k] / v_T);
                V v_ta = (V(0.12) + (v_i * v_gap));
                V v_tau = (v_lt - v_ta);
                V v_ampK = (([&](V t)->V{return bool(t) ? V(v_row == V(1)) : t;})(V(v_rowsN > V(1))) ? V(0.5) : V(1));
                V v_dk = ((v_sp / v_L) / root[L"DEG"_k]);
                V v_th = (((v_Pm[L"amp"_k] * v_dk) * v_ampK) * V(std::sin((((v_w * v_env[L"ltb"_k]) + (root[L"r"_k]({v_s, v_i, V(5)}) * V(6)))).number())));
                if(V(v_tau > V(0))){
                    (v_th += (((((v_Pm[L"kick"_k] * v_dk) * v_ampK) * (V(root[L"r"_k]({v_s, v_i, V(6)}) < V(0.5)) ? V(1) : (-V(1)))) * V(std::exp((((-v_tau) / V(0.7))).number()))) * V(std::sin((((v_w * v_tau) * V(1.3))).number()))));
                }
                V v_bounce = (V(v_tau > V(0)) ? (V(1) + ((V(0.05) * V(std::exp((((-v_tau) / V(0.18))).number()))) * V(std::cos(((v_tau * V(30))).number())))) : V(1));
                V v_r = (v_th * root[L"DEG"_k]);
                V v_grow = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - (v_ta - V(0.3))) / V(0.3))})});
                V v_Ls = ((v_L * v_bounce) * v_grow);
                V v_ex = (v_ax + (V(std::sin((v_r).number())) * v_Ls));
                V v_ey = (v_railY + (V(std::cos((v_r).number())) * v_Ls));
                if(V(v_grow > V(0))){
                    v_env.invoke(L"line"_k, {list({list({v_ax, v_railY}), list({v_ex, v_ey})}), v_sc[L"sub"_k], v_strokeW, (V(0.9) * v_out), V(false)});
                    if(v_Pm[L"rail"_k]){
                        v_env.invoke(L"circle"_k, {v_ax, v_railY, maximum({V(2.5), (v_M * V(0.004))}), v_sc[L"fg"_k], V(nullptr), V(0), v_out, V(false)});
                    }
                }
                V v_ccx = (v_ax + (V(std::sin((v_r).number())) * (v_Ls + v_attach)));
                V v_ccy = (v_railY + (V(std::cos((v_r).number())) * (v_Ls + v_attach)));
                v_items.invoke(L"push"_k, {record({{L"i"_k, v_i}, {L"ccx"_k, v_ccx}, {L"ccy"_k, v_ccy}, {L"th"_k, v_th}, {L"ta"_k, v_ta}, {L"tau"_k, v_tau}})});
            }
            V sourceentry43 = v_items;
            for(V entry43 : sourceentry43.each()){
                verifyBudget();
                V v_q = entry43;
                if(V(v_q[L"tau"_k] < V(0))){
                    continue;
                }
                if(v_Pm[L"tag"_k]){
                    V v_pc = ((v_q[L"i"_k] % V(2)) ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})}) : v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})}));
                    V v_e = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_q[L"tau"_k] / V(0.18))}), V(1.4)}) * v_out);
                    if(V(v_e > V(0))){
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"translate"_k, {v_q[L"ccx"_k], v_q[L"ccy"_k]});
                        v_ctx.invoke(L"rotate"_k, {((-v_q[L"th"_k]) * root[L"DEG"_k])});
                        v_ctx.invoke(L"scale"_k, {v_e, v_e});
                        v_env.invoke(L"rrect"_k, {((-v_tagW) / V(2)), ((-v_tagH) / V(2)), v_tagW, v_tagH, (v_tagW * V(0.12)), v_pc, V(1), v_gIn({v_env})});
                        v_env.invoke(L"circle"_k, {V(0), (((-v_tagH) / V(2)) + (v_tagH * V(0.1))), maximum({V(2), (v_size * V(0.055))}), v_sc[L"bg"_k], V(nullptr), V(0), V(1), V(false)});
                        v_ctx.invoke(L"restore"_k);
                    }
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_chars[v_q[L"i"_k]]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_csize}, {L"x"_k, (v_q[L"ccx"_k] + ((V(std::sin(((v_q[L"th"_k] * root[L"DEG"_k])).number())) * v_tagH) * V(0.06)))}, {L"y"_k, (v_q[L"ccy"_k] + ((V(std::cos(((v_q[L"th"_k] * root[L"DEG"_k])).number())) * v_tagH) * V(0.06)))}, {L"rot"_k, (-v_q[L"th"_k])}, {L"color"_k, v_onCol({v_sc, v_pc})}, {L"plain"_k, V(true)}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, v_q[L"ta"_k]})}})})}));
                }else{
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_chars[v_q[L"i"_k]]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_csize}, {L"x"_k, v_q[L"ccx"_k]}, {L"y"_k, v_q[L"ccy"_k]}, {L"rot"_k, (-v_q[L"th"_k])}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miAt({v_env, v_q[L"ta"_k]})}})})}));
                }
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"orbit"_v, record({
        {L"name"_k, L"周回"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args44) mutable -> V {
            V v_n = args44[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args45) mutable -> V {
            V v_rng = args45[0];
            V v_cut = args45[1];
            V v_st = args45[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fo"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v, L"display"_v})})})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"ring"_v, L"ring"_v, L"atom"_v, L"wide"_v})})}, {L"tilt"_k, ([&]()->V{V before14967=v_rng.invoke(L"range"_k, {V(5), V(13)});return before14967 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"speed"_k, ([&]()->V{V before15019=v_rng.invoke(L"range"_k, {V(22), V(40)});return before15019 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"unit"_k, v_rng.invoke(L"pick"_k, {list({L"line"_v, L"self"_v, L"line"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args46) mutable -> V {
            V v_env = args46[0];
            V item47 = v_env;
            V v_W = item47[L"W"_k];
            V v_H = item47[L"H"_k];
            V v_sc = item47[L"sc"_k];
            V v_ctx = item47[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(10), V(5)});
            V v_port = V(v_W < v_H);
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * (v_port ? V(0.64) : V(0.54))), (v_H * V(0.3)), record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}})}), (v_H * V(0.19))});
            V v_mm = root[L"measure"_k]({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}})});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_e = v_inE({v_env, V(0.7)});
            V v_out = v_outK({v_env});
            V v_txt = v_clean({v_cut[L"text"_k]});
            V v_line = v_clean({([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"lineText"_k])});
            V v_rom = v_romaOf({v_txt});
            V v_units = list({});
            v_units.invoke(L"push"_k, {(([&](V t)->V{return bool(t) ? V(flatten({v_line})[L"length"_k] <= V(40)) : t;})(([&](V t)->V{return bool(t) ? V(v_line != v_txt) : t;})(([&](V t)->V{return bool(t) ? v_line : t;})(V(v_Pm[L"unit"_k] == L"line"_v)))) ? (v_line + L"・"_v) : (v_txt + L"・"_v))});
            v_units.invoke(L"push"_k, {(v_rom ? (v_rom + L" ・ "_v) : (([&](V t)->V{return bool(t) ? V(v_cut[L"words"_k][L"length"_k] > V(1)) : t;})(v_cut[L"words"_k]) ? (v_cut[L"words"_k].invoke(L"join"_k, {L"・"_v}) + L"・"_v) : (v_txt + L" ・ "_v)))});
            V v_nR = (V(v_Pm[L"variant"_k] == L"atom"_v) ? V(2) : V(1));
            V v_rings = list({});
            for(V v_k = V(0); V(v_k < v_nR); (v_k++)){
                verifyBudget();
                V v_wide = V(v_Pm[L"variant"_k] == L"wide"_v);
                V v_rx0 = root[L"clamp"_k]({maximum({((v_mm[L"w"_k] / V(2)) + (v_size * (v_wide ? V(1.4) : V(1.05)))), (v_M * (v_wide ? V(0.44) : V(0.36)))}), (v_M * V(0.2)), (v_W * V(0.47))});
                V v_ry0 = minimum({(v_rx0 * V(0.62)), maximum({(v_rx0 * (V(v_Pm[L"variant"_k] == L"atom"_v) ? V(0.36) : (v_wide ? V(0.2) : V(0.27)))), ((v_mm[L"h"_k] / V(2)) + (v_size * (v_k ? V(0.75) : V(0.5))))})});
                V v_grow = ((V(0.7) + (V(0.3) * v_e)) * (V(1) + (V(0.25) * v_env[L"pOut"_k])));
                V v_rx = (v_rx0 * v_grow);
                V v_ry = (v_ry0 * v_grow);
                V v_tilt = ((V(v_Pm[L"variant"_k] == L"atom"_v) ? ((v_k ? (-V(1)) : V(1)) * ((V(std::abs((v_Pm[L"tilt"_k]).number())) * V(0.6)) + V(8))) : v_Pm[L"tilt"_k]) * root[L"DEG"_k]);
                V v_os = (root[L"clamp"_k]({(v_M * (v_wide ? V(0.05) : V(0.042))), V(14), V(64)}) * (v_k ? V(0.82) : V(1)));
                V v_unit = flatten({v_units[v_k]});
                V v_perim = (V(3.141592653589793) * ((V(3) * (v_rx + v_ry)) - V(std::sqrt(((((V(3) * v_rx) + v_ry) * (v_rx + (V(3) * v_ry)))).number()))));
                V v_cnt = maximum({minimum({v_unit[L"length"_k], V(44)}), minimum({V(44), V(std::floor(((v_perim / (v_os * V(1.7)))).number()))})});
                v_rings.invoke(L"push"_k, {record({{L"rx"_k, v_rx}, {L"ry"_k, v_ry}, {L"tilt"_k, v_tilt}, {L"os"_k, v_os}, {L"unit"_k, v_unit}, {L"cnt"_k, v_cnt}, {L"sp"_k, (v_Pm[L"speed"_k] * (v_k ? (-V(0.8)) : V(1)))}, {L"font"_k, (v_k ? v_monoF({v_env}) : v_Pm[L"fo"_k])}})});
            }
            V v_drawRing = formula([=](Arguments args48) mutable -> V {
                V v_R = args48[0];
                V v_front = args48[1];
                V v_cT = V(std::cos((v_R[L"tilt"_k]).number()));
                V v_sT = V(std::sin((v_R[L"tilt"_k]).number()));
                V v_a0 = (((v_env[L"ltb"_k] * v_R[L"sp"_k]) * root[L"DEG"_k]) + (root[L"r"_k]({v_s, V(9)}) * root[L"TAU"_k]));
                V v_chars = list({});
                for(V v_j = V(0); V(v_j < v_R[L"cnt"_k]); (v_j++)){
                    verifyBudget();
                    v_chars.invoke(L"push"_k, {v_R[L"unit"_k][(v_j % v_R[L"unit"_k][L"length"_k])]});
                }
                v_pathText({v_env, v_chars, v_R[L"font"_k], v_R[L"os"_k], formula([=](Arguments args49) mutable -> V {
                    V v_j = args49[0];
                    V v_a = (v_a0 + ((v_j / v_R[L"cnt"_k]) * root[L"TAU"_k]));
                    V v_z = V(std::sin((v_a).number()));
                    if(V(V(v_z >= V(0)) != v_front)){
                        return V(nullptr);
                    }
                    V v_lx = (V(std::cos((v_a).number())) * v_R[L"rx"_k]);
                    V v_ly = (v_z * v_R[L"ry"_k]);
                    V v_d = ((v_z + V(1)) / V(2));
                    V v_ch = v_chars[v_j];
                    V v_sep = V(v_ch == L"・"_v);
                    return record({{L"x"_k, ((v_cx + (v_lx * v_cT)) - (v_ly * v_sT))}, {L"y"_k, ((v_cy + (v_lx * v_sT)) + (v_ly * v_cT))}, {L"s"_k, (V(0.55) + (V(0.62) * v_d))}, {L"a"_k, (((V(0.18) + (V(0.82) * V(std::pow((v_d).number(), (V(1.3)).number())))) * v_e) * v_out)}, {L"color"_k, (v_sep ? v_sc[L"accent"_k] : (V(v_d > V(0.5)) ? v_sc[L"fg"_k] : v_sc[L"sub"_k]))}});
                })});
                return {};
            });
            V v_ellipse = formula([=](Arguments args50) mutable -> V {
                V v_R = args50[0];
                V v_front = args50[1];
                V v_pts = list({});
                V v_cT = V(std::cos((v_R[L"tilt"_k]).number()));
                V v_sT = V(std::sin((v_R[L"tilt"_k]).number()));
                for(V v_j = V(0); V(v_j <= V(40)); (v_j++)){
                    verifyBudget();
                    V v_a = (v_front ? ((v_j / V(40)) * V(3.141592653589793)) : (V(3.141592653589793) + ((v_j / V(40)) * V(3.141592653589793))));
                    V v_lx = ((V(std::cos((v_a).number())) * v_R[L"rx"_k]) * V(1));
                    V v_ly = (V(std::sin((v_a).number())) * v_R[L"ry"_k]);
                    v_pts.invoke(L"push"_k, {list({((v_cx + (v_lx * v_cT)) - (v_ly * v_sT)), ((v_cy + (v_lx * v_sT)) + (v_ly * v_cT))})});
                }
                return v_pts;
            });
            V v_lw = maximum({V(1), (v_M * V(0.0016))});
            V sourceentry51 = v_rings;
            for(V entry51 : sourceentry51.each()){
                verifyBudget();
                V v_R = entry51;
                v_env.invoke(L"line"_k, {v_ellipse({v_R, V(false)}), v_sc[L"sub"_k], v_lw, ((V(0.4) * v_e) * v_out), V(false)});
                v_drawRing({v_R, V(false)});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}, {L"color"_k, v_sc[L"fg"_k]}})});
            V v_wb = ([&](V t)->V{return bool(t) ? t : v_bbRect({(v_cx - (v_mm[L"w"_k] / V(2))), (v_cy - (v_mm[L"h"_k] / V(2))), (v_cx + (v_mm[L"w"_k] / V(2))), (v_cy + (v_mm[L"h"_k] / V(2)))});})(v_bb);
            V sourceentry52 = v_rings;
            for(V entry52 : sourceentry52.each()){
                verifyBudget();
                V v_R = entry52;
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(-v_W), (-v_H), (v_W * V(3)), (v_H * V(3))});
                    v_ctx.invoke(L"rect"_k, {(v_wb[L"x0"_k] - (v_size * V(0.12))), (v_wb[L"y0"_k] - (v_size * V(0.1))), ((v_wb[L"x1"_k] - v_wb[L"x0"_k]) + (v_size * V(0.24))), ((v_wb[L"y1"_k] - v_wb[L"y0"_k]) + (v_size * V(0.2)))});
                    v_ctx.invoke(L"clip"_k, {L"evenodd"_v});
                    v_env.invoke(L"line"_k, {v_ellipse({v_R, V(true)}), v_sc[L"sub"_k], v_lw, ((V(0.65) * v_e) * v_out), V(false)});
                    v_ctx.invoke(L"restore"_k);
                }
                v_drawRing({v_R, V(true)});
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"tunnel"_v, record({
        {L"name"_k, L"トンネル"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"emph"_k, V(1.3)},
        {L"busy"_k, V(true)},
        {L"fits"_k, formula([=](Arguments args53) mutable -> V {
            V v_n = args53[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args54) mutable -> V {
            V v_rng = args54[0];
            V v_cut = args54[1];
            V v_st = args54[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"fontC"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"q"_k, v_rng.invoke(L"range"_k, {V(1.42), V(1.62)})}, {L"speed"_k, ([&]()->V{V before19372=v_rng.invoke(L"range"_k, {V(0.22), V(0.42)});return before19372 * v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})});}())}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"fill"_v, L"alt"_v})})}, {L"unit"_k, v_rng.invoke(L"pick"_k, {list({L"line"_v, L"text"_v, L"line"_v})})}, {L"persp"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}});
        })},
        {L"render"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V item56 = v_env;
            V v_W = item56[L"W"_k];
            V v_H = item56[L"H"_k];
            V v_sc = item56[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(10), V(5)});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"fontC"_k], (v_W * (V(v_W < v_H) ? V(0.44) : V(0.5))), (v_H * V(0.26)), record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.15)}})}), (v_H * V(0.16))});
            V v_mm = root[L"measure"_k]({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"fontC"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.05)}, {L"lead"_k, V(1.15)}})});
            V v_hw = ((v_mm[L"w"_k] / V(2)) + (v_size * V(0.55)));
            V v_hh = ((v_mm[L"h"_k] / V(2)) + (v_size * V(0.5)));
            V v_ra = (V(v_W < v_H) ? minimum({V(0.95), V(std::sqrt((((v_hw / v_hh) * (v_W / v_H))).number()))}) : (v_W / v_H));
            V v_A = (v_W / V(2));
            V v_B = (v_A / v_ra);
            V v_s0 = maximum({(v_hw / v_A), (v_hh / v_B), V(0.12)});
            V v_q = v_Pm[L"q"_k];
            V v_Lmax = (V(std::log(((maximum({((v_W * V(0.66)) / v_A), ((v_H * V(0.66)) / v_B)}) / v_s0)).number())) / V(std::log((v_q).number())));
            V v_e = v_inE({v_env, V(0.6)});
            V v_out = v_outK({v_env});
            V v_phase0 = ((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) + (((V(1) - v_e) * V(1.2)) * sign(([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"speed"_k]))));
            V v_ph = (((v_phase0 % V(1)) + V(1)) % V(1));
            V v_unit = flatten({((([&](V t)->V{return bool(t) ? V(v_clean({v_cut[L"lineText"_k]}) != v_clean({v_cut[L"text"_k]})) : t;})(([&](V t)->V{return bool(t) ? v_cut[L"lineText"_k] : t;})(V(v_Pm[L"unit"_k] == L"line"_v))) ? v_cut[L"lineText"_k] : v_cut[L"text"_k]).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k) + L"　"_v)});
            V v_NU = v_unit[L"length"_k];
            V v_lw = maximum({V(1), (v_M * V(0.0015))});
            if(v_Pm[L"persp"_k]){
                V v_a0 = (v_s0 * v_A);
                V v_b0 = (v_s0 * v_B);
                V sourceentry57 = list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(1), V(1)}), list({(-V(1)), V(1)})});
                for(V entry57 : sourceentry57.each()){
                    verifyBudget();
                    V item58 = entry57;
                    V v_sx = item58[0u];
                    V v_sy = item58[1u];
                    v_env.invoke(L"line"_k, {list({list({(v_cx + ((v_sx * v_W) * V(0.75))), (v_cy + ((v_sy * v_H) * V(0.75)))}), list({(v_cx + (v_sx * v_a0)), (v_cy + (v_sy * v_b0))})}), v_sc[L"sub"_k], v_lw, ((V(0.28) * v_e) * v_out), V(false)});
                }
            }
            V v_K = (V(std::ceil((v_Lmax).number())) + V(1));
            for(V v_k = v_K; V(v_k >= V(0)); (v_k--)){
                verifyBudget();
                V v_L = ((v_k + v_ph) - V(1));
                if(([&](V t)->V{return bool(t) ? t : V(v_L > (v_Lmax + V(0.2)));})(V(v_L < V(0)))){
                    continue;
                }
                V v_sc1 = (v_s0 * V(std::pow((v_q).number(), (v_L).number())));
                V v_a = (v_sc1 * v_A);
                V v_b = (v_sc1 * v_B);
                V v_f = minimum({((v_sc1 * minimum({v_A, v_B})) * V(0.15)), (v_M * V(0.11))});
                if(V(v_f < V(3))){
                    continue;
                }
                V v_alpha = (((root[L"smooth"_k]({V(0), V(0.9), v_L}) * (V(0.3) + (V(0.7) * root[L"clamp"_k]({((v_L / v_Lmax) * V(1.4))})))) * v_e) * v_out);
                if(V(v_alpha < V(0.02))){
                    continue;
                }
                V v_outline = ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(((v_k + V(std::floor((v_phase0).number()))) % V(2)) == V(0)) : t;})(V(v_Pm[L"style"_k] == L"alt"_v));})(V(v_Pm[L"style"_k] == L"outline"_v));
                V v_col = (V(((v_k + V(std::floor((v_phase0).number()))) % V(3)) == V(0)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
                V v_inset = (v_f * V(0.62));
                auto* state_v_gi_2 = pool->make(V{});
                (*state_v_gi_2) = (((v_k * V(7)) + (V(std::floor((v_phase0).number())) * V(3))) % v_NU);
                V v_edge = formula([=](Arguments args59) mutable -> V {
                    V v_len = args59[0];
                    V v_out2 = list({});
                    V v_acc = V(0);
                    for(V v_t = V(0); V(v_t < V(80)); (v_t++)){
                        verifyBudget();
                        V v_ch = v_unit[(((*state_v_gi_2) + v_t) % v_NU)];
                        V v_ad = ((root[L"metrics"_k].invoke(L"adv"_k, {v_Pm[L"font"_k], v_ch}) * v_f) * V(1.06));
                        if(V((v_acc + v_ad) > v_len)){
                            ((*state_v_gi_2) += v_t);
                            break;
                        }
                        (v_acc += v_ad);
                        v_out2.invoke(L"push"_k, {v_ch});
                    }
                    return v_out2.invoke(L"join"_k, {L""_v});
                });
                V v_common = record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_f}, {L"track"_k, V(0.06)}, {L"ghost"_k, V(false)}, {L"alpha"_k, v_alpha}, {L"color"_k, v_col}});
                if(v_outline){
                    assign({v_common, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1), (v_f * V(0.035))})}, {L"strokeColor"_k, v_col}})});
                }
                V v_hl = ((V(2) * v_a) - (v_inset * V(2.4)));
                V v_vl = ((V(2) * v_b) - (v_inset * V(2.4)));
                v_env.invoke(L"draw"_k, {assign({record({{L"text"_k, v_edge({v_hl})}, {L"x"_k, v_cx}, {L"y"_k, ((v_cy - v_b) + v_inset)}}), v_common})});
                v_env.invoke(L"draw"_k, {assign({record({{L"text"_k, v_edge({v_vl})}, {L"x"_k, ((v_cx + v_a) - v_inset)}, {L"y"_k, v_cy}, {L"rot"_k, V(90)}}), v_common})});
                v_env.invoke(L"draw"_k, {assign({record({{L"text"_k, v_edge({v_hl})}, {L"x"_k, v_cx}, {L"y"_k, ((v_cy + v_b) - v_inset)}, {L"rot"_k, V(180)}}), v_common})});
                v_env.invoke(L"draw"_k, {assign({record({{L"text"_k, v_edge({v_vl})}, {L"x"_k, ((v_cx - v_a) + v_inset)}, {L"y"_k, v_cy}, {L"rot"_k, (-V(90))}}), v_common})});
                v_env.invoke(L"rect"_k, {(v_cx - v_a), (v_cy - v_b), (v_a * V(2)), v_lw, v_sc[L"sub"_k], (v_alpha * V(0.5)), V(false)});
                v_env.invoke(L"rect"_k, {(v_cx - v_a), ((v_cy + v_b) - v_lw), (v_a * V(2)), v_lw, v_sc[L"sub"_k], (v_alpha * V(0.5)), V(false)});
            }
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"fontC"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"track"_k, V(0.05)}, {L"lead"_k, V(1.15)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    }), v_P});
    V v__cloud = cache();
    root[L"register"_k]({L"layout"_v, L"wordCloud"_v, record({
        {L"name"_k, L"ワードクラウド"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"busy"_k, V(true)},
        {L"fits"_k, formula([=](Arguments args60) mutable -> V {
            V v_n = args60[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args61) mutable -> V {
            V v_rng = args61[0];
            V v_cut = args61[1];
            V v_st = args61[2];
            V v_pool = v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"body"_v})});
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"fonts"_k, list({v_rng.invoke(L"pick"_k, {v_pool}), v_rng.invoke(L"pick"_k, {v_pool}), v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v})})})})}, {L"vert"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0.3), V(0.5)})})}, {L"accentN"_k, v_rng.invoke(L"int"_k, {V(1), V(3)})}, {L"outlineK"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0.2), V(0.35)})})}, {L"wide"_k, v_rng.invoke(L"range"_k, {V(1.2), V(1.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V item63 = v_env;
            V v_W = item63[L"W"_k];
            V v_H = item63[L"H"_k];
            V v_sc = item63[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(9), V(5)});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * (V(v_W < v_H) ? V(0.7) : V(0.52))), (v_H * V(0.24)), record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}})}), (v_H * V(0.18))});
            V v_key = ((((((v_s + L"|"_v) + v_W) + L"x"_v) + v_H) + L"|"_v) + v_cut[L"text"_k]);
            V v_lay = v__cloud.invoke(L"get"_k, {v_key});
            if(V(!v_lay)){
                (v_lay = v_buildCloud({v_env, v_mt, v_size}));
                if(V(v__cloud[L"size"_k] > V(60))){
                    v__cloud.invoke(L"clear"_k);
                }
                v__cloud.invoke(L"set"_k, {v_key, v_lay});
            }
            V v_out = v_outK({v_env});
            v_lay.invoke(L"forEach"_k, {formula([&](Arguments args64) mutable -> V {
                V v_w = args64[0];
                V v_k = args64[1];
                V v_q = root[L"clamp"_k]({((v_env[L"lt"_k] - v_w[L"delay"_k]) / V(0.32))});
                if(V(v_q <= V(0))){
                    return V{};
                }
                V v_sq = (v_E[L"outBack"_k]({v_q, V(1.7)}) * (V(1) - (V(0.25) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
                V v_dx = ((root[L"noise1"_k]({((v_env[L"ltb"_k] * V(0.35)) + (v_k * V(3.1))), v_s}) * v_M) * V(0.004));
                V v_dy = ((root[L"noise1"_k]({((v_env[L"ltb"_k] * V(0.3)) + (v_k * V(5.7))), (v_s + V(1))}) * v_M) * V(0.004));
                V v_it = record({{L"text"_k, v_w[L"text"_k]}, {L"font"_k, v_w[L"font"_k]}, {L"size"_k, (v_w[L"size"_k] * v_sq)}, {L"x"_k, (v_w[L"x"_k] + v_dx)}, {L"y"_k, (v_w[L"y"_k] + v_dy)}, {L"vertical"_k, v_w[L"vertical"_k]}, {L"track"_k, V(0.02)}, {L"color"_k, (V(v_w[L"col"_k] == L"a"_v) ? v_sc[L"accent"_k] : (V(v_w[L"col"_k] == L"f"_v) ? v_sc[L"fg"_k] : v_sc[L"sub"_k]))}, {L"alpha"_k, ((minimum({V(1), (v_q * V(2.5))}) * v_out) * v_w[L"a"_k])}, {L"ghost"_k, V(false)}});
                if(v_w[L"outline"_k]){
                    assign({v_it, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1), (v_w[L"size"_k] * V(0.03))})}, {L"strokeColor"_k, v_it[L"color"_k]}})});
                }
                v_env.invoke(L"draw"_k, {v_it});
                return {};
            })});
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    }), v_P});
    bindFormula(v_buildCloud, [=](Arguments args65) mutable -> V {
        V v_env = args65[0];
        V v_mt = args65[1];
        V v_size = args65[2];
        V item66 = v_env;
        V v_W = item66[L"W"_k];
        V v_H = item66[L"H"_k];
        V v_cut = v_env[L"cut"_k];
        V v_Pm = v_cut[L"params"_k];
        V v_s = v_cut[L"seed"_k];
        V v_M = minimum({v_W, v_H});
        V v_txt = v_clean({v_cut[L"text"_k]});
        V v_pool = list({});
        V v_add = formula([=](Arguments args67) mutable -> V {
            V v_w = args67[0];
            (v_w = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_w)).invoke(L"trim"_k));
            if(([&](V t)->V{return bool(t) ? V(!flatten({v_w}).invoke(L"every"_k, {formula([&](Arguments args68) mutable -> V {
                V v_c = args68[0];
                return root[L"isPunct"_k]({v_c});
            })})) : t;})(([&](V t)->V{return bool(t) ? V(!v_pool.invoke(L"includes"_k, {v_w})) : t;})(([&](V t)->V{return bool(t) ? V(root[L"glyphCount"_k]({v_w}) <= V(14)) : t;})(v_w)))){
                v_pool.invoke(L"push"_k, {v_w});
            }
            return {};
        });
        ([&](V t)->V{return bool(t) ? t : list({});})(root[L"chunkText"_k]({([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])})).invoke(L"forEach"_k, {v_add});
        ([&](V t)->V{return bool(t) ? t : list({});})(v_cut[L"words"_k]).invoke(L"forEach"_k, {v_add});
        ([&](V t)->V{return bool(t) ? t : list({});})(root[L"segments"_k]({([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])})).invoke(L"forEach"_k, {formula([&](Arguments args69) mutable -> V {
            V v_g = args69[0];
            (v_g = v_g.invoke(L"trim"_k));
            if(([&](V t)->V{return bool(t) ? t : flatten({v_g}).invoke(L"some"_k, {formula([&](Arguments args70) mutable -> V {
                V v_c = args70[0];
                return root[L"isKanji"_k]({v_c});
            })});})(V(root[L"glyphCount"_k]({v_g}) >= V(2)))){
                v_add({v_g});
            }
            return {};
        })});
        V v_rom = v_romaOf({v_txt});
        if(v_rom){
            v_add({v_rom});
        }
        if(v_cut[L"note"_k]){
            v_add({v_cut[L"note"_k]});
        }
        v_add({v_txt});
        flatten({v_txt}).invoke(L"filter"_k, {formula([&](Arguments args71) mutable -> V {
            V v_c = args71[0];
            return root[L"isKanji"_k]({v_c});
        })}).invoke(L"forEach"_k, {v_add});
        if(V(root[L"glyphCount"_k]({([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"lineText"_k])}) <= V(14))){
            v_add({v_cut[L"lineText"_k]});
        }
        if(V(!v_pool[L"length"_k])){
            v_pool.invoke(L"push"_k, {([&](V t)->V{return bool(t) ? t : L"・"_v;})(v_txt)});
        }
        V v_mm = root[L"measure"_k]({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}})});
        V v_boxes = list({list({(((v_W / V(2)) - (v_mm[L"w"_k] / V(2))) - (v_size * V(0.25))), (((v_H / V(2)) - (v_mm[L"h"_k] / V(2))) - (v_size * V(0.18))), (((v_W / V(2)) + (v_mm[L"w"_k] / V(2))) + (v_size * V(0.25))), (((v_H / V(2)) + (v_mm[L"h"_k] / V(2))) + (v_size * V(0.18)))})});
        V v_out = list({});
        V v_port = V(v_W < v_H);
        V v_stretchX = (v_port ? V(0.75) : v_Pm[L"wide"_k]);
        V v_stretchY = (v_port ? V(1.3) : V(1));
        V v_maxR = (V(std::hypot((v_W).number(), (v_H).number())) * V(0.55));
        V v_acc = V(0);
        for(V v_k = V(0); ([&](V t)->V{return bool(t) ? V(v_out[L"length"_k] < V(44)) : t;})(V(v_k < V(70))); (v_k++)){
            verifyBudget();
            V v_word = v_pool[(v_k % v_pool[L"length"_k])];
            V v_latin = regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_word});
            V v_vertical = ([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, v_k, V(3)}) < v_Pm[L"vert"_k]) : t;})(([&](V t)->V{return bool(t) ? V(root[L"glyphCount"_k]({v_word}) <= V(6)) : t;})(V(!v_latin)));
            V v_tier = V(std::pow((V(0.95)).number(), (v_out[L"length"_k]).number()));
            V v_fs = maximum({(v_M * V(0.018)), minimum({((v_W * V(0.4)) / maximum({V(1.5), root[L"glyphCount"_k]({v_word})})), (v_size * V(0.6)), (((v_M * V(0.125)) * v_tier) * (V(0.65) + (V(0.7) * root[L"r"_k]({v_s, v_k, V(4)}))))})});
            V v_font = v_Pm[L"fonts"_k][(v_k % v_Pm[L"fonts"_k][L"length"_k])];
            V v_it = record({{L"text"_k, v_word}, {L"font"_k, v_font}, {L"size"_k, v_fs}, {L"track"_k, V(0.02)}, {L"vertical"_k, v_vertical}});
            V v_m = root[L"measure"_k]({v_it});
            V v_maxW = (v_W * V(0.9));
            V v_maxH = (v_H * V(0.9));
            if(([&](V t)->V{return bool(t) ? t : V(v_m[L"h"_k] > v_maxH);})(V(v_m[L"w"_k] > v_maxW))){
                V v_f = minimum({(v_maxW / v_m[L"w"_k]), (v_maxH / v_m[L"h"_k])});
                (v_fs *= v_f);
                (v_it.at(L"size"_k) = v_fs);
                (v_m = root[L"measure"_k]({v_it}));
            }
            V v_pad = (v_fs * V(0.12));
            V v_w2 = ((v_m[L"w"_k] / V(2)) + v_pad);
            V v_h2 = ((v_m[L"h"_k] / V(2)) + v_pad);
            V v_a0 = (root[L"r"_k]({v_s, v_k, V(5)}) * root[L"TAU"_k]);
            V v_placed = V(nullptr);
            for(V v_t = V(0); V(v_t < V(520)); (v_t++)){
                verifyBudget();
                V v_ang = (v_a0 + (v_t * V(0.42)));
                V v_rad = ((v_t / V(520)) * v_maxR);
                V v_x = ((v_W / V(2)) + ((V(std::cos((v_ang).number())) * v_rad) * v_stretchX));
                V v_y = ((v_H / V(2)) + (((V(std::sin((v_ang).number())) * v_rad) * v_stretchY) * V(0.8)));
                if(([&](V t)->V{return bool(t) ? t : V((v_y + v_h2) > (v_H * V(0.955)));})(([&](V t)->V{return bool(t) ? t : V((v_y - v_h2) < (v_H * V(0.045)));})(([&](V t)->V{return bool(t) ? t : V((v_x + v_w2) > (v_W * V(0.965)));})(V((v_x - v_w2) < (v_W * V(0.035))))))){
                    continue;
                }
                V v_hit = V(false);
                V sourceentry72 = v_boxes;
                for(V entry72 : sourceentry72.each()){
                    verifyBudget();
                    V v_b = entry72;
                    if(([&](V t)->V{return bool(t) ? V((v_y + v_h2) > v_b[V(1)]) : t;})(([&](V t)->V{return bool(t) ? V((v_y - v_h2) < v_b[V(3)]) : t;})(([&](V t)->V{return bool(t) ? V((v_x + v_w2) > v_b[V(0)]) : t;})(V((v_x - v_w2) < v_b[V(2)]))))){
                        (v_hit = V(true));
                        break;
                    }
                }
                if(V(!v_hit)){
                    (v_placed = list({v_x, v_y}));
                    break;
                }
            }
            if(V(!v_placed)){
                (v_acc++);
                if(V(v_acc > V(16))){
                    break;
                }
                continue;
            }
            v_boxes.invoke(L"push"_k, {list({(v_placed[V(0)] - v_w2), (v_placed[V(1)] - v_h2), (v_placed[V(0)] + v_w2), (v_placed[V(1)] + v_h2)})});
            V v_d = V(std::hypot((((v_placed[V(0)] - (v_W / V(2))) / v_W)).number(), (((v_placed[V(1)] - (v_H / V(2))) / v_H)).number()));
            V v_idx = v_out[L"length"_k];
            v_out.invoke(L"push"_k, {record({{L"text"_k, v_word}, {L"font"_k, v_font}, {L"size"_k, v_fs}, {L"x"_k, v_placed[V(0)]}, {L"y"_k, v_placed[V(1)]}, {L"vertical"_k, v_vertical}, {L"delay"_k, ((V(0.06) + (v_d * V(0.9))) + (v_idx * V(0.012)))}, {L"col"_k, (([&](V t)->V{return bool(t) ? V(list({V(4), V(9), V(15)}).invoke(L"indexOf"_k, {v_idx}) < v_Pm[L"accentN"_k]) : t;})(V(list({V(4), V(9), V(15)}).invoke(L"indexOf"_k, {v_idx}) >= V(0))) ? L"a"_v : ((v_idx % V(2)) ? L"s"_v : L"f"_v))}, {L"a"_k, ((v_idx % V(2)) ? V(0.8) : (V(0.5) + (V(0.2) * v_tier)))}, {L"outline"_k, V(root[L"r"_k]({v_s, v_k, V(7)}) < v_Pm[L"outlineK"_k])}})});
        }
        return v_out;
    });
    root[L"register"_k]({L"layout"_v, L"bounceLine"_v, record({
        {L"name"_k, L"跳ねる"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args73) mutable -> V {
            V v_n = args73[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"drop"_k, V(1.8)}, {L"pop"_k, V(1.5)}, {L"cut"_k, V(1.2)}, {L"slice"_k, V(0.4)}, {L"stretch"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args74) mutable -> V {
            V v_rng = args74[0];
            V v_cut = args74[1];
            V v_st = args74[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"wave"_v, L"wave"_v, L"beat"_v, L"hop"_v})})}, {L"hop"_k, v_rng.invoke(L"range"_k, {V(0.38), V(0.6)})}, {L"tempo"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.6)})}, {L"shadow"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"line"_k, v_rng.invoke(L"pick"_k, {list({L"line"_v, L"line"_v, L"dots"_v, L"none"_v})})}, {L"tilt"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V item76 = v_env;
            V v_W = item76[L"W"_k];
            V v_H = item76[L"H"_k];
            V v_sc = item76[L"sc"_k];
            V v_ctx = item76[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_n0 = root[L"glyphCount"_k]({v_cut[L"text"_k]});
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(11), V(6)});
            V v_nL = v_mt.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_base = record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_H / V(2)) + (V(v_nL > V(1)) ? V(0) : (v_H * V(0.03))))}, {L"track"_k, V(0.1)}, {L"lead"_k, V(2)}});
            (v_base.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * (V(v_nL > V(1)) ? V(0.52) : V(0.3))), v_base}), (v_H * V(0.2))}));
            V v_size = v_base[L"size"_k];
            V v_gl = v_glyphPts({v_base});
            V v_n = v_gl[L"length"_k];
            V v_out = v_outK({v_env});
            V v_inA = v_inE({v_env, V(0.5)});
            V v_hopH = (v_size * v_Pm[L"hop"_k]);
            V v_hd = root[L"clamp"_k]({(v_Pm[L"tempo"_k] * V(0.62)), V(0.22), V(0.34)});
            V v_sq = V(0.13);
            V v_prof = formula([=](Arguments args77) mutable -> V {
                V v_tau = args77[0];
                if(([&](V t)->V{return bool(t) ? t : V(v_tau > (v_hd + v_sq));})(V(v_tau < (-V(0.07))))){
                    return record({{L"h"_k, V(0)}, {L"sx"_k, V(1)}, {L"sy"_k, V(1)}});
                }
                if(V(v_tau < V(0))){
                    V v_k = V(std::sin((((V(3.141592653589793) * (v_tau + V(0.07))) / V(0.07))).number()));
                    return record({{L"h"_k, V(0)}, {L"sx"_k, (V(1) + (V(0.08) * v_k))}, {L"sy"_k, (V(1) - (V(0.1) * v_k))}});
                }
                if(V(v_tau < v_hd)){
                    V v_u = (v_tau / v_hd);
                    return record({{L"h"_k, ((V(4) * v_u) * (V(1) - v_u))}, {L"sx"_k, V(0.94)}, {L"sy"_k, V(1.08)}});
                }
                V v_k = V(std::sin((((V(3.141592653589793) * (v_tau - v_hd)) / v_sq)).number()));
                return record({{L"h"_k, V(0)}, {L"sx"_k, (V(1) + (V(0.2) * v_k))}, {L"sy"_k, (V(1) - (V(0.24) * v_k))}});
            });
            V v_start = V(0.25);
            V v_bb = V(nullptr);
            V v_lines = record();
            v_gl.invoke(L"forEach"_k, {formula([&](Arguments args78) mutable -> V {
                V v_g = args78[0];
                V v_i = args78[1];
                V v_tau = (-V(1));
                V v_t = (v_lt - v_start);
                if(V(v_t > (-V(0.1)))){
                    if(V(v_Pm[L"mode"_k] == L"wave"_v)){
                        V v_gap = minimum({V(0.09), (V(0.9) / v_n)});
                        V v_P = maximum({(v_Pm[L"tempo"_k] * V(2.2)), (((v_n * v_gap) + v_hd) + V(0.35))});
                        V v_tt = (v_t - (v_i * v_gap));
                        (v_tau = (V(v_tt < (-V(0.1))) ? (-V(1)) : (((v_tt + V(0.07)) % v_P) - V(0.07))));
                    }else{
                        if(V(v_Pm[L"mode"_k] == L"beat"_v)){
                            if(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.2)) : t;})(v_env[L"beat"_k])){
                                (v_tau = (V((v_env[L"beat"_k][L"index"_k] % v_n) == v_i) ? v_env[L"beat"_k][L"since"_k] : (-V(1))));
                            }else{
                                V v_k = V(std::floor(((v_t / v_Pm[L"tempo"_k])).number()));
                                (v_tau = (V((((v_k % v_n) + v_n) % v_n) == v_i) ? (v_t - (v_k * v_Pm[L"tempo"_k])) : (-V(1))));
                            }
                        }else{
                            V v_P = root[L"rr"_k]({V(0.9), V(1.7), v_s, v_i, V(7)});
                            V v_ph = (root[L"r"_k]({v_s, v_i, V(8)}) * v_P);
                            (v_tau = (((v_t + v_ph) % v_P) - V(0.07)));
                            if(V((v_t + v_ph) < (v_P - V(0.07)))){
                                (v_tau = (-V(1)));
                            }
                        }
                    }
                }
                V v_pr = v_prof({v_tau});
                V v_yb = (v_g[L"y"_k] + (v_size * V(0.5)));
                V v_lk = v_g[L"li"_k];
                if(V(!v_lines[v_lk])){
                    (v_lines.at(v_lk) = record({{L"x0"_k, (v_g[L"x"_k] - (v_g[L"w"_k] / V(2)))}, {L"x1"_k, (v_g[L"x"_k] + (v_g[L"w"_k] / V(2)))}, {L"y"_k, v_yb}}));
                }
                (v_lines[v_lk].at(L"x0"_k) = minimum({v_lines[v_lk][L"x0"_k], (v_g[L"x"_k] - (v_g[L"w"_k] / V(2)))}));
                (v_lines[v_lk].at(L"x1"_k) = maximum({v_lines[v_lk][L"x1"_k], (v_g[L"x"_k] + (v_g[L"w"_k] / V(2)))}));
                if(v_Pm[L"shadow"_k]){
                    V v_k = (V(1) - (v_pr[L"h"_k] * V(0.55)));
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_g[L"x"_k], (v_yb + (v_size * V(0.06)))});
                    v_ctx.invoke(L"scale"_k, {V(1), V(0.2)});
                    v_env.invoke(L"circle"_k, {V(0), V(0), (((v_size * V(0.34)) * v_k) * v_pr[L"sx"_k]), v_sc[L"sub"_k], V(nullptr), V(0), (((V(0.28) * v_k) * v_out) * v_inA), V(false)});
                    v_ctx.invoke(L"restore"_k);
                }
                V v_it = record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, ((v_yb - ((v_size * V(0.5)) * v_pr[L"sy"_k])) - (v_pr[L"h"_k] * v_hopH))}, {L"sx"_k, v_pr[L"sx"_k]}, {L"sy"_k, v_pr[L"sy"_k]}, {L"rot"_k, (([&](V t)->V{return bool(t) ? V(v_pr[L"h"_k] > V(0)) : t;})(v_Pm[L"tilt"_k]) ? ((V(std::sin(((((v_tau / v_hd) * V(3.141592653589793)) * V(2))).number())) * V(7)) * ((v_i % V(2)) ? V(1) : (-V(1)))) : V(0))}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_pr[L"h"_k] > V(0)) : t;})(V(v_Pm[L"mode"_k] == L"beat"_v)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"mi"_k, v_i}});
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                return {};
            })});
            V v_lw = maximum({V(1.5), (v_M * V(0.0022))});
            V sourceentry79 = keys(v_lines);
            for(V entry79 : sourceentry79.each()){
                verifyBudget();
                V v_k = entry79;
                V v_L = v_lines[v_k];
                V v_pad = (v_size * V(0.35));
                V v_x0 = (v_L[L"x0"_k] - v_pad);
                V v_x1 = (v_L[L"x1"_k] + v_pad);
                V v_y = (v_L[L"y"_k] + (v_size * V(0.1)));
                if(V(v_Pm[L"line"_k] == L"line"_v)){
                    v_env.invoke(L"line"_k, {list({list({v_x0, v_y}), list({root[L"lerp"_k]({v_x0, v_x1, v_inA}), v_y})}), v_sc[L"sub"_k], v_lw, (V(0.7) * v_out), V(false)});
                }else{
                    if(V(v_Pm[L"line"_k] == L"dots"_v)){
                        V v_m = maximum({V(4), round(((v_x1 - v_x0) / (v_size * V(0.25))))});
                        for(V v_j = V(0); V(v_j <= v_m); (v_j++)){
                            verifyBudget();
                            if(V((v_j / v_m) <= v_inA)){
                                v_env.invoke(L"circle"_k, {root[L"lerp"_k]({v_x0, v_x1, (v_j / v_m)}), v_y, (v_lw * V(1.2)), v_sc[L"sub"_k], V(nullptr), V(0), (V(0.8) * v_out), V(false)});
                            }
                        }
                    }
                }
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"elastic"_v, record({
        {L"name"_k, L"ゴム"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"portrait"_k, V(0.85)},
        {L"fits"_k, formula([=](Arguments args80) mutable -> V {
            V v_n = args80[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.6)}, {L"stretch"_k, V(0.3)}, {L"pop"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args81) mutable -> V {
            V v_rng = args81[0];
            V v_cut = args81[1];
            V v_st = args81[2];
            V v_port = V(v_cut[L"H"_k] > v_cut[L"W"_k]);
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"orient"_k, (v_port ? (V(v_cut[L"n"_k] <= V(5)) ? v_rng.invoke(L"pick"_k, {list({L"v"_v, L"v"_v, L"h"_v})}) : L"v"_v) : v_rng.invoke(L"pick"_k, {list({L"h"_v, L"h"_v, L"diag"_v})}))}, {L"ang"_k, ([&]()->V{V before32912=v_rng.invoke(L"range"_k, {V(6), V(12)});return before32912 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"every"_k, v_rng.invoke(L"range"_k, {V(1.1), V(1.6)})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.45)})}, {L"anchor"_k, v_rng.invoke(L"pick"_k, {list({L"dot"_v, L"ring"_v, L"pin"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args82) mutable -> V {
            V v_env = args82[0];
            V item83 = v_env;
            V v_W = item83[L"W"_k];
            V v_H = item83[L"H"_k];
            V v_sc = item83[L"sc"_k];
            V v_ctx = item83[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_vert = V(v_Pm[L"orient"_k] == L"v"_v);
            V v_txt = (v_vert ? v_clean({v_cut[L"text"_k]}) : string(v_cut[L"text"_k]).invoke(L"trim"_k));
            V v_ang = (V(v_Pm[L"orient"_k] == L"diag"_v) ? v_Pm[L"ang"_k] : V(0));
            V v_base = record({{L"text"_k, v_txt}, {L"font"_k, v_Pm[L"font"_k]}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"track"_k, V(0.08)}, {L"vertical"_k, v_vert}});
            V v_avail = (v_vert ? (v_H * V(0.58)) : (V(v_W < v_H) ? (v_W * V(0.7)) : (v_W * V(0.62))));
            (v_base.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_txt, v_Pm[L"font"_k], (v_vert ? (v_W * V(0.3)) : v_avail), (v_vert ? v_avail : (v_H * V(0.22))), v_base}), (v_H * V(0.2))}));
            V v_size = v_base[L"size"_k];
            V v_gl = v_glyphPts({v_base});
            V v_n = v_gl[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_along = formula([=](Arguments args84) mutable -> V {
                V v_g = args84[0];
                return (v_vert ? v_g[L"y"_k] : v_g[L"x"_k]);
            });
            V v_a0 = (v_along({v_gl[V(0)]}) - ((v_vert ? v_gl[V(0)][L"h"_k] : v_gl[V(0)][L"w"_k]) / V(2)));
            V v_a1 = (v_along({v_gl[(v_n - V(1))]}) + ((v_vert ? v_gl[(v_n - V(1))][L"h"_k] : v_gl[(v_n - V(1))][L"w"_k]) / V(2)));
            V v_gap = (v_size * V(0.85));
            V v_half = (((v_a1 - v_a0) / V(2)) + v_gap);
            V v_te = (v_lt - V(0.02));
            V v_spr = (V(v_te <= V(0)) ? V(0) : (V(1) - (V(std::exp((((-v_te) / V(0.1))).number())) * V(std::cos(((v_te * V(15))).number())))));
            V v_k = (maximum({V(0.04), v_spr}) * (V(1) + (V(0.6) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_tau = (-V(1));
            V v_ampK = V(1);
            if(([&](V t)->V{return bool(t) ? V(v_lt > V(0.5)) : t;})(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.2)) : t;})(v_env[L"beat"_k]))){
                (v_tau = v_env[L"beat"_k][L"since"_k]);
                (v_ampK = ((v_env[L"beat"_k][L"index"_k] % V(2)) ? V(0.55) : V(1)));
            }else{
                if(V(v_lt > V(0.45))){
                    (v_tau = ((v_lt - V(0.45)) % v_Pm[L"every"_k]));
                }
            }
            V v_A = (((v_size * v_Pm[L"amp"_k]) * v_ampK) * (V(v_lt < V(0.45)) ? V(0) : V(1)));
            V v_wv = formula([=](Arguments args85) mutable -> V {
                V v_u = args85[0];
                return (V(v_tau < V(0)) ? V(0) : (((v_A * V(std::sin(((V(3.141592653589793) * v_u)).number()))) * V(std::cos(((v_tau * V(22))).number()))) * V(std::exp((((-v_tau) / V(0.42))).number()))));
            });
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_cr = V(std::cos(((v_ang * root[L"DEG"_k])).number()));
            V v_sr = V(std::sin(((v_ang * root[L"DEG"_k])).number()));
            V v_P2 = formula([=](Arguments args86) mutable -> V {
                V v_a = args86[0];
                V v_d = args86[1];
                return (v_vert ? list({(v_cx + v_d), (v_cy + v_a)}) : list({((v_cx + (v_a * v_cr)) - (v_d * v_sr)), ((v_cy + (v_a * v_sr)) + (v_d * v_cr))}));
            });
            V v_aA = ((-v_half) * v_k);
            V v_aB = (v_half * v_k);
            V v_uOf = formula([=](Arguments args87) mutable -> V {
                V v_a = args87[0];
                return ((v_a - v_aA) / maximum({V(1), (v_aB - v_aA)}));
            });
            V v_out = v_outK({v_env});
            V v_inA = v_inE({v_env, V(0.3)});
            V v_lw = maximum({V(1.5), (v_size * V(0.03))});
            V v_seg = formula([=](Arguments args88) mutable -> V {
                V v_from = args88[0];
                V v_to = args88[1];
                V v_pts = list({});
                for(V v_j = V(0); V(v_j <= V(12)); (v_j++)){
                    verifyBudget();
                    V v_a = root[L"lerp"_k]({v_from, v_to, (v_j / V(12))});
                    v_pts.invoke(L"push"_k, {v_P2({v_a, v_wv({v_uOf({v_a})})})});
                }
                return v_pts;
            });
            V v_tA = ((v_a0 * v_k) - (v_size * V(0.12)));
            V v_tB = ((v_a1 * v_k) + (v_size * V(0.12)));
            v_env.invoke(L"line"_k, {v_seg({v_aA, v_tA}), v_sc[L"sub"_k], v_lw, ((V(0.9) * v_out) * v_inA), V(false)});
            v_env.invoke(L"line"_k, {v_seg({v_tB, v_aB}), v_sc[L"sub"_k], v_lw, ((V(0.9) * v_out) * v_inA), V(false)});
            V v_bb = V(nullptr);
            v_gl.invoke(L"forEach"_k, {formula([&](Arguments args89) mutable -> V {
                V v_g = args89[0];
                V v_i = args89[1];
                V v_a = (v_along({v_g}) * v_k);
                V v_u = v_uOf({v_a});
                V v_d = v_wv({v_u});
                V v_slope = ((v_wv({(v_u + V(0.01))}) - v_wv({(v_u - V(0.01))})) / (V(0.02) * maximum({V(1), (v_aB - v_aA)})));
                V item90 = v_P2({v_a, v_d});
                V v_x = item90[0u];
                V v_y = item90[1u];
                V v_st = root[L"clamp"_k]({v_k, V(0.15), V(1.6)});
                V v_it = record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"vertical"_k, v_vert}, {L"sx"_k, (v_vert ? (V(1) / V(std::sqrt((v_st).number()))) : v_st)}, {L"sy"_k, (v_vert ? v_st : (V(1) / V(std::sqrt((v_st).number()))))}, {L"rot"_k, (((v_vert ? (-V(std::atan((v_slope).number()))) : V(std::atan((v_slope).number()))) / root[L"DEG"_k]) + v_ang)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(0.5))}});
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
                return {};
            })});
            V v_R = maximum({V(5), (v_size * V(0.1))});
            V sourceentry91 = list({v_aA, v_aB});
            for(V entry91 : sourceentry91.each()){
                verifyBudget();
                V v_a = entry91;
                V item92 = v_P2({v_a, V(0)});
                V v_x = item92[0u];
                V v_y = item92[1u];
                V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_lt / V(0.2))}), V(2)}) * v_out);
                if(V(v_q <= V(0))){
                    continue;
                }
                if(V(v_Pm[L"anchor"_k] == L"dot"_v)){
                    v_env.invoke(L"circle"_k, {v_x, v_y, (v_R * v_q), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(true)});
                }else{
                    if(V(v_Pm[L"anchor"_k] == L"ring"_v)){
                        v_env.invoke(L"circle"_k, {v_x, v_y, ((v_R * V(1.3)) * v_q), V(nullptr), v_sc[L"accent"_k], (v_lw * V(1.3)), V(1), V(true)});
                        v_env.invoke(L"circle"_k, {v_x, v_y, ((v_R * V(0.45)) * v_q), v_sc[L"fg"_k], V(nullptr), V(0), V(1), V(false)});
                    }else{
                        V item93 = v_P2({v_a, ((-v_R) * V(3.2))});
                        V v_px = item93[0u];
                        V v_py = item93[1u];
                        v_env.invoke(L"line"_k, {list({list({v_px, v_py}), list({v_x, v_y})}), v_sc[L"fg"_k], v_lw, v_q, V(false)});
                        v_env.invoke(L"circle"_k, {v_px, v_py, ((v_R * V(0.9)) * v_q), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(true)});
                        v_env.invoke(L"circle"_k, {v_x, v_y, ((v_R * V(0.4)) * v_q), v_sc[L"fg"_k], V(nullptr), V(0), V(1), V(false)});
                    }
                }
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"crossBands"_v, record({
        {L"name"_k, L"交差帯"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"busy"_k, V(true)},
        {L"fits"_k, formula([=](Arguments args94) mutable -> V {
            V v_n = args94[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args95) mutable -> V {
            V v_rng = args95[0];
            V v_cut = args95[1];
            V v_st = args95[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"fb"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"ang"_k, v_rng.invoke(L"range"_k, {V(13), V(22)})}, {L"plate"_k, v_rng.invoke(L"pick"_k, {list({L"box"_v, L"double"_v, L"shadow"_v})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.7), V(1.2)})}, {L"swap"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"sep"_k, v_rng.invoke(L"pick"_k, {list({L"／"_v, L"・"_v, L"　"_v, L"×"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args96) mutable -> V {
            V v_env = args96[0];
            V item97 = v_env;
            V v_W = item97[L"W"_k];
            V v_H = item97[L"H"_k];
            V v_sc = item97[L"sc"_k];
            V v_ctx = item97[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_ang = (v_port ? (v_Pm[L"ang"_k] + V(16)) : v_Pm[L"ang"_k]);
            V v_bh = (v_M * (v_port ? V(0.12) : V(0.105)));
            V v_cols = list({v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})}), v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"sub"_k]})})});
            if(v_Pm[L"swap"_k]){
                v_cols.invoke(L"reverse"_k);
            }
            V v_len = (V(std::hypot((v_W).number(), (v_H).number())) * V(1.15));
            V v_unit = (((([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k]).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k) + L"　"_v) + v_Pm[L"sep"_k]) + L"　"_v);
            V v_fsz = (v_bh * V(0.46));
            V v_per = root[L"measure"_k]({record({{L"text"_k, v_unit}, {L"font"_k, v_Pm[L"fb"_k]}, {L"size"_k, v_fsz}, {L"track"_k, V(0.08)}})})[L"w"_k];
            V v_reps = minimum({V(40), (V(std::ceil((((v_len * V(1.2)) / maximum({V(1), v_per}))).number())) + V(2))});
            V v_outE = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            list({V(0), V(1)}).invoke(L"forEach"_k, {formula([&](Arguments args98) mutable -> V {
                V v_b = args98[0];
                V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - (v_b * V(0.08))) / V(0.5))})}) * (V(1) - v_outE));
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_a = ((v_b ? (-v_ang) : v_ang) * root[L"DEG"_k]);
                V v_dir = (v_b ? (-V(1)) : V(1));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
                v_ctx.invoke(L"rotate"_k, {v_a});
                V v_L = (v_len * v_e);
                V v_x0 = (V(v_dir > V(0)) ? ((-v_len) / V(2)) : ((v_len / V(2)) - v_L));
                v_env.invoke(L"rect"_k, {v_x0, ((-v_bh) / V(2)), v_L, v_bh, v_cols[v_b], V(1), V(v_lt < V(0.6))});
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_x0, ((-v_bh) / V(2)), v_L, v_bh});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"clip"_k);
                V v_off = (((((((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) * v_M) * V(0.12)) * v_dir) % v_per) + v_per) % v_per);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_unit.invoke(L"repeat"_k, {v_reps})}, {L"font"_k, v_Pm[L"fb"_k]}, {L"size"_k, v_fsz}, {L"track"_k, V(0.08)}, {L"align"_k, L"left"_v}, {L"x"_k, ((((-v_len) * V(0.6)) - v_per) + v_off)}, {L"y"_k, V(0)}, {L"color"_k, v_onCol({v_sc, v_cols[v_b]})}, {L"ghost"_k, V(false)}})});
                v_ctx.invoke(L"restore"_k);
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(9), V(5)});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * (v_port ? V(0.66) : V(0.5))), (v_H * V(0.24)), record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.12)}})}), (v_H * V(0.17))});
            V v_mm = root[L"measure"_k]({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.12)}})});
            V v_pw = (v_mm[L"w"_k] + (v_size * V(0.9)));
            V v_ph = (v_mm[L"h"_k] + (v_size * V(0.7)));
            V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.28))}), V(1.6)}) * (V(1) - v_outE));
            if(V(v_q > V(0))){
                V v_lw = maximum({V(2), (v_size * V(0.035))});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
                v_ctx.invoke(L"scale"_k, {v_q, v_q});
                if(V(v_Pm[L"plate"_k] == L"shadow"_v)){
                    V v_o = (v_size * V(0.12));
                    v_env.invoke(L"rect"_k, {(((-v_pw) / V(2)) + v_o), (((-v_ph) / V(2)) + v_o), v_pw, v_ph, v_cols[V(1)], V(1), V(false)});
                }
                v_env.invoke(L"rect"_k, {((-v_pw) / V(2)), ((-v_ph) / V(2)), v_pw, v_ph, v_sc[L"bg"_k], V(1), V(false)});
                v_env.invoke(L"rrect"_k, {((-v_pw) / V(2)), ((-v_ph) / V(2)), v_pw, v_ph, V(0), V(nullptr), V(1), V(false), v_sc[L"fg"_k], v_lw});
                if(V(v_Pm[L"plate"_k] == L"double"_v)){
                    V v_o = (v_lw * V(2.6));
                    v_env.invoke(L"rrect"_k, {(((-v_pw) / V(2)) + v_o), (((-v_ph) / V(2)) + v_o), (v_pw - (v_o * V(2))), (v_ph - (v_o * V(2))), V(0), V(nullptr), V(1), V(false), v_sc[L"fg"_k], (v_lw * V(0.5))});
                }
                v_ctx.invoke(L"restore"_k);
            }
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.12)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    }), v_P});
    V v_stickerPath = formula([=](Arguments args99) mutable -> V {
        V v_ctx = args99[0];
        V v_shape = args99[1];
        V v_w = args99[2];
        V v_h = args99[3];
        V v_grow = args99[4];
        V v_seed = args99[5];
        V v_x = (((-v_w) / V(2)) - v_grow);
        V v_y = (((-v_h) / V(2)) - v_grow);
        V v_W2 = (v_w + (v_grow * V(2)));
        V v_H2 = (v_h + (v_grow * V(2)));
        v_ctx.invoke(L"beginPath"_k);
        if(V(v_shape == L"circle"_v)){
            v_ctx.invoke(L"arc"_k, {V(0), V(0), (maximum({v_W2, v_H2}) / V(2)), V(0), root[L"TAU"_k]});
        }else{
            if(V(v_shape == L"burst"_v)){
                V v_R = ((maximum({v_W2, v_H2}) / V(2)) * V(1.08));
                V v_m = V(16);
                for(V v_i = V(0); V(v_i < (v_m * V(2))); (v_i++)){
                    verifyBudget();
                    V v_a = ((v_i / (v_m * V(2))) * root[L"TAU"_k]);
                    V v_r = ((v_i % V(2)) ? (v_R * V(0.84)) : v_R);
                    (v_i ? v_ctx.invoke(L"lineTo"_k, {(V(std::cos((v_a).number())) * v_r), (V(std::sin((v_a).number())) * v_r)}) : v_ctx.invoke(L"moveTo"_k, {(V(std::cos((v_a).number())) * v_r), (V(std::sin((v_a).number())) * v_r)}));
                }
                v_ctx.invoke(L"closePath"_k);
            }else{
                v_rrPath({v_ctx, v_x, v_y, v_W2, v_H2, (V(v_shape == L"pill"_v) ? (v_H2 / V(2)) : (minimum({v_W2, v_H2}) * V(0.2)))});
            }
        }
        return {};
    });
    root[L"register"_k]({L"layout"_v, L"stickerBomb"_v, record({
        {L"name"_k, L"ステッカー"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args100) mutable -> V {
            V v_n = args100[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2)}, {L"pop"_k, V(1.2)}, {L"slice"_k, V(0.4)}, {L"wipe"_k, V(0.5)}, {L"assemble"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args101) mutable -> V {
            V v_rng = args101[0];
            V v_cut = args101[1];
            V v_st = args101[2];
            V v_n = v_cut[L"n"_k];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"fs"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})})}, {L"main"_k, (V(v_n <= V(3)) ? v_rng.invoke(L"pick"_k, {list({L"circle"_v, L"burst"_v, L"rrect"_v})}) : (V(v_n <= V(5)) ? v_rng.invoke(L"pick"_k, {list({L"rrect"_v, L"burst"_v, L"pill"_v})}) : v_rng.invoke(L"pick"_k, {list({L"rrect"_v, L"pill"_v})})))}, {L"cnt"_k, v_rng.invoke(L"int"_k, {V(4), V(6)})}, {L"rot"_k, v_rng.invoke(L"range"_k, {(-V(5)), V(5)})}, {L"spin"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}});
        })},
        {L"render"_k, formula([=](Arguments args102) mutable -> V {
            V v_env = args102[0];
            V item103 = v_env;
            V v_W = item103[L"W"_k];
            V v_H = item103[L"H"_k];
            V v_sc = item103[L"sc"_k];
            V v_ctx = item103[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(8), V(5)});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * (v_port ? V(0.64) : V(0.5))), (v_H * V(0.26)), record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}})}), (v_H * (([&](V t)->V{return bool(t) ? t : V(v_Pm[L"main"_k] == L"burst"_v);})(V(v_Pm[L"main"_k] == L"circle"_v)) ? V(0.15) : V(0.19)))});
            V v_mm = root[L"measure"_k]({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}})});
            V v_pw = (v_mm[L"w"_k] + (v_size * V(0.8)));
            V v_ph = (v_mm[L"h"_k] + (v_size * V(0.6)));
            V v_dark = V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.45));
            V v_border = (v_dark ? v_sc[L"fg"_k] : v_sc[L"bg"_k]);
            V v_bw = maximum({V(4), (v_size * V(0.09))});
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            V v_grow = (V(1) + (V(0.08) * v_E[L"outCubic"_k]({v_env[L"pOut"_k]})));
            V v_slap = formula([=](Arguments args104) mutable -> V {
                V v_t0 = args104[0];
                V v_q = root[L"clamp"_k]({((v_lt - v_t0) / V(0.16))});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                return record({{L"s"_k, ((V(1) + (V(0.3) * V(std::pow(((V(1) - v_q)).number(), (V(2)).number())))) - ((V(0.06) * V(std::sin(((V(3.141592653589793) * v_q)).number()))) * (V(v_q < V(1)) ? V(1) : V(0))))}, {L"a"_k, minimum({V(1), (v_q * V(3))})}, {L"r"_k, ((V(1) - v_E[L"outCubic"_k]({v_q})) * V(14))}});
            });
            V v_drawSticker = formula([=](Arguments args105) mutable -> V {
                V v_x = args105[0];
                V v_y = args105[1];
                V v_rot = args105[2];
                V v_sh = args105[3];
                V v_w = args105[4];
                V v_h = args105[5];
                V v_fill = args105[6];
                V v_q = args105[7];
                V v_seed = args105[8];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_y});
                v_ctx.invoke(L"rotate"_k, {((v_rot + v_q[L"r"_k]) * root[L"DEG"_k])});
                v_ctx.invoke(L"scale"_k, {(v_q[L"s"_k] * v_grow), (v_q[L"s"_k] * v_grow)});
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    if(V(!v_dark)){
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"translate"_k, {(v_bw * V(0.5)), (v_bw * V(0.7))});
                        v_stickerPath({v_ctx, v_sh, v_w, v_h, v_bw, v_seed});
                        (v_ctx.at(L"globalAlpha"_k) = ((V(0.22) * v_q[L"a"_k]) * v_out));
                        (v_ctx.at(L"fillStyle"_k) = v_sc[L"fg"_k]);
                        v_ctx.invoke(L"fill"_k);
                        v_ctx.invoke(L"restore"_k);
                    }
                    v_stickerPath({v_ctx, v_sh, v_w, v_h, v_bw, v_seed});
                    (v_ctx.at(L"globalAlpha"_k) = (v_q[L"a"_k] * v_out));
                    (v_ctx.at(L"fillStyle"_k) = v_border);
                    v_ctx.invoke(L"fill"_k);
                    v_stickerPath({v_ctx, v_sh, v_w, v_h, V(0), v_seed});
                    (v_ctx.at(L"fillStyle"_k) = v_fill);
                    v_ctx.invoke(L"fill"_k);
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                }else{
                    if(([&](V t)->V{return bool(t) ? v_gIn({v_env}) : t;})(v_env[L"passColor"_k])){
                        v_stickerPath({v_ctx, v_sh, v_w, v_h, v_bw, v_seed});
                        (v_ctx.at(L"globalAlpha"_k) = v_q[L"a"_k]);
                        (v_ctx.at(L"fillStyle"_k) = v_env[L"passColor"_k]);
                        v_ctx.invoke(L"fill"_k);
                        (v_ctx.at(L"globalAlpha"_k) = V(1));
                    }
                }
                v_ctx.invoke(L"restore"_k);
                return {};
            });
            V v_txt = v_clean({v_cut[L"text"_k]});
            V v_pool = list({});
            V v_add = formula([=](Arguments args106) mutable -> V {
                V v_w = args106[0];
                (v_w = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_w)).invoke(L"trim"_k));
                if(([&](V t)->V{return bool(t) ? V(!v_pool.invoke(L"includes"_k, {v_w})) : t;})(([&](V t)->V{return bool(t) ? V(root[L"glyphCount"_k]({v_w}) <= V(12)) : t;})(([&](V t)->V{return bool(t) ? V(v_w != v_txt) : t;})(v_w)))){
                    v_pool.invoke(L"push"_k, {v_w});
                }
                return {};
            });
            ([&](V t)->V{return bool(t) ? t : list({});})(v_cut[L"words"_k]).invoke(L"forEach"_k, {v_add});
            V v_rom = v_romaOf({v_txt});
            if(v_rom){
                v_add({v_rom});
            }
            root[L"chunkText"_k]({([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"lineText"_k])}).invoke(L"forEach"_k, {v_add});
            v_add({(L"No."_v + string(((v_cut[L"line"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v}))});
            v_add({L"♡"_v});
            v_add({L"!!"_v});
            V v_fills = list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}).invoke(L"map"_k, {formula([&](Arguments args107) mutable -> V {
                V v_c = args107[0];
                return v_plateCol({v_sc, list({v_c})});
            })});
            V v_mainFill = v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"accent"_k]})});
            V v_shapes = list({L"circle"_v, L"rrect"_v, L"burst"_v, L"pill"_v});
            V v_cnt = v_Pm[L"cnt"_k];
            V v_hw = (v_pw / V(2));
            V v_hh = (v_ph / V(2));
            V v_items = list({});
            for(V v_k = V(0); V(v_k < v_cnt); (v_k++)){
                verifyBudget();
                V v_word = v_pool[(v_k % v_pool[L"length"_k])];
                V v_glyphs = root[L"glyphCount"_k]({v_word});
                V v_sh = (V(v_glyphs <= V(2)) ? (V(root[L"r"_k]({v_s, v_k, V(2)}) < V(0.5)) ? L"circle"_v : L"burst"_v) : (V(root[L"r"_k]({v_s, v_k, V(2)}) < V(0.5)) ? L"pill"_v : L"rrect"_v));
                V v_fsz = root[L"clamp"_k]({(v_M * root[L"rr"_k]({V(0.042), V(0.06), v_s, v_k, V(3)})), V(12), V(80)});
                V v_m = root[L"measure"_k]({record({{L"text"_k, v_word}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_fsz}, {L"track"_k, V(0.06)}})});
                V v_w = (v_m[L"w"_k] + (v_fsz * V(1)));
                V v_h = (v_fsz * V(1.7));
                if(([&](V t)->V{return bool(t) ? t : V(v_sh == L"burst"_v);})(V(v_sh == L"circle"_v))){
                    (v_w = (v_h = (maximum({v_m[L"w"_k], v_fsz}) + (v_fsz * V(1.2)))));
                }
                V v_a = ((((v_k / v_cnt) * root[L"TAU"_k]) + (root[L"rs"_k]({v_s, v_k, V(4)}) * V(0.35))) + v_Pm[L"spin"_k]);
                V v_x = ((v_W / V(2)) + (V(std::cos((v_a).number())) * (v_hw + (v_w * V(0.32)))));
                V v_y = ((v_H / V(2)) + (V(std::sin((v_a).number())) * (v_hh + (v_h * V(0.4)))));
                (v_x = root[L"clamp"_k]({v_x, ((v_W * V(0.05)) + (v_w / V(2))), ((v_W * V(0.95)) - (v_w / V(2)))}));
                (v_y = root[L"clamp"_k]({v_y, ((v_H * V(0.06)) + (v_h / V(2))), ((v_H * V(0.94)) - (v_h / V(2)))}));
                v_items.invoke(L"push"_k, {record({{L"word"_k, v_word}, {L"sh"_k, v_sh}, {L"fsz"_k, v_fsz}, {L"w"_k, v_w}, {L"h"_k, v_h}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, (root[L"rs"_k]({v_s, v_k, V(5)}) * V(18))}, {L"fill"_k, (V(v_fills[(v_k % v_fills[L"length"_k])] == v_mainFill) ? v_fills[((v_k + V(1)) % v_fills[L"length"_k])] : v_fills[(v_k % v_fills[L"length"_k])])}, {L"t0"_k, (V(0.14) + (v_k * V(0.07)))}})});
            }
            V sourceentry108 = v_items;
            for(V entry108 : sourceentry108.each()){
                verifyBudget();
                V v_it = entry108;
                V v_q = v_slap({v_it[L"t0"_k]});
                if(V(!v_q)){
                    continue;
                }
                v_drawSticker({v_it[L"x"_k], v_it[L"y"_k], v_it[L"rot"_k], v_it[L"sh"_k], v_it[L"w"_k], v_it[L"h"_k], v_it[L"fill"_k], v_q, v_s});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
                v_ctx.invoke(L"rotate"_k, {((v_it[L"rot"_k] + v_q[L"r"_k]) * root[L"DEG"_k])});
                v_ctx.invoke(L"scale"_k, {(v_q[L"s"_k] * v_grow), (v_q[L"s"_k] * v_grow)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_it[L"word"_k]}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_it[L"fsz"_k]}, {L"track"_k, V(0.06)}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_onCol({v_sc, v_it[L"fill"_k]})}, {L"alpha"_k, (v_q[L"a"_k] * v_out)}, {L"ghost"_k, V(false)}})});
                v_ctx.invoke(L"restore"_k);
            }
            V v_q = v_slap({V(0.02)});
            if(V(!v_q)){
                return V(nullptr);
            }
            V v_sh = v_Pm[L"main"_k];
            V v_w = v_pw;
            V v_h = v_ph;
            if(([&](V t)->V{return bool(t) ? t : V(v_sh == L"burst"_v);})(V(v_sh == L"circle"_v))){
                (v_w = (v_h = (maximum({v_pw, v_ph}) * V(1.02))));
            }
            v_drawSticker({(v_W / V(2)), (v_H / V(2)), v_Pm[L"rot"_k], v_sh, v_w, v_h, v_mainFill, v_q, v_s});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {((v_Pm[L"rot"_k] + v_q[L"r"_k]) * root[L"DEG"_k])});
            v_ctx.invoke(L"scale"_k, {v_q[L"s"_k], v_q[L"s"_k]});
            V v_lb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_onCol({v_sc, v_mainFill})}, {L"noHold"_k, v_plateHold({v_env})}})});
            v_ctx.invoke(L"restore"_k);
            return (v_lb ? v_bbRect({((v_W / V(2)) - (v_w / V(2))), ((v_H / V(2)) - (v_h / V(2))), ((v_W / V(2)) + (v_w / V(2))), ((v_H / V(2)) + (v_h / V(2)))}) : V(nullptr));
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"neon"_v, record({
        {L"name"_k, L"ネオン"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"treat"_k, V(false)},
        {L"fits"_k, formula([=](Arguments args109) mutable -> V {
            V v_n = args109[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"flicker"_k, V(2.6)}, {L"blur"_k, V(1.4)}, {L"cut"_k, V(1.3)}, {L"assemble"_k, V(0.3)}, {L"slice"_k, V(0.5)}, {L"scramble"_k, V(0.6)}})},
        {L"plan"_k, formula([=](Arguments args110) mutable -> V {
            V v_rng = args110[0];
            V v_cut = args110[1];
            V v_st = args110[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"tube"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"accent2"_v, L"fg"_v})})}, {L"frame"_k, v_rng.invoke(L"pick"_k, {list({L"box"_v, L"under"_v, L"bracket"_v, L"none"_v})})}, {L"flick"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"sub"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V item112 = v_env;
            V v_W = item112[L"W"_k];
            V v_H = item112[L"H"_k];
            V v_sc = item112[L"sc"_k];
            V v_ctx = item112[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(9), V(5)});
            V v_base = record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.08)}, {L"lead"_k, V(1.25)}});
            (v_base.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.72)), (v_H * V(0.34)), v_base}), (v_H * V(0.19))}));
            V v_size = v_base[L"size"_k];
            V v_dark = V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.45));
            V v_cand = (V(v_Pm[L"tube"_k] == L"accent2"_v) ? list({v_sc[L"accent2"_k], v_sc[L"accent"_k], v_sc[L"fg"_k]}) : (V(v_Pm[L"tube"_k] == L"fg"_v) ? list({v_sc[L"fg"_k], v_sc[L"accent"_k]}) : list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]})));
            V v_tube = ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_cand.invoke(L"find"_k, {formula([&](Arguments args113) mutable -> V {
                V v_c = args113[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(2.2)) : t;})(v_c);
            })}));
            V v_core = (v_dark ? root[L"mix"_k]({v_tube, L"#FFFFFF"_v, V(0.72)}) : root[L"mix"_k]({v_tube, L"#FFFFFF"_v, V(0.35)}));
            V v_EN = root[L"ENTER"_k][v_cut[L"enter"_k]];
            V v_EX = root[L"EXIT"_k][v_cut[L"exit"_k]];
            V v_solid = ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_env[L"pOut"_k] > V(0)) : t;})(([&](V t)->V{return bool(t) ? v_EX[L"pieces"_k] : t;})(v_EX));})(([&](V t)->V{return bool(t) ? V(v_env[L"pIn"_k] < V(1)) : t;})(([&](V t)->V{return bool(t) ? v_EN[L"pieces"_k] : t;})(v_EN)));
            V v_gl = v_glyphPts({v_base});
            V v_tw = maximum({V(1.5), (v_size * (v_dark ? V(0.05) : V(0.06)))});
            V v_cw = maximum({V(1), (v_size * V(0.018))});
            V v_glow = record({{L"color"_k, root[L"rgba"_k]({v_tube, (v_dark ? V(0.95) : V(0.55))})}, {L"blur"_k, minimum({V(60), (v_size * (v_dark ? V(0.24) : V(0.14)))})}});
            V v_bb = V(nullptr);
            V v_on = formula([=](Arguments args114) mutable -> V {
                V v_i = args114[0];
                V v_t0 = args114[1];
                V v_t = (v_lt - v_t0);
                if(V(v_t < V(0))){
                    return V(0);
                }
                if(V(v_t < V(0.32))){
                    return (V(root[L"r"_k]({v_s, v_i, v_env[L"step"_k], V(3)}) < (V(0.25) + (v_t * V(2)))) ? V(1) : V(0.12));
                }
                if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, v_i, V(std::floor(((v_env[L"step"_k] / V(2))).number())), V(4)}) < V(0.007)) : t;})(v_Pm[L"flick"_k])){
                    return V(0.2);
                }
                return V(1);
            });
            v_gl.invoke(L"forEach"_k, {formula([&](Arguments args115) mutable -> V {
                V v_g = args115[0];
                V v_i = args115[1];
                V v_t0 = (V(0.04) + (root[L"r"_k]({v_s, v_i, V(5)}) * V(0.28)));
                V v_k = v_on({v_i, v_t0});
                if(V(v_k <= V(0))){
                    return V{};
                }
                V v_common = record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, v_g[L"y"_k]}, {L"mi"_k, (v_i * V(0.4))}});
                if(v_solid){
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, assign({v_common, record({{L"color"_k, v_tube}, {L"shadow"_k, v_glow}, {L"alpha"_k, v_k}})})})}));
                    return V{};
                }
                V v_r = root[L"mainDraw"_k]({v_env, assign({record(), v_common, record({{L"fill"_k, V(false)}, {L"stroke"_k, v_tw}, {L"strokeColor"_k, v_tube}, {L"color"_k, v_tube}, {L"shadow"_k, (V(v_k > V(0.5)) ? v_glow : V(nullptr))}, {L"alpha"_k, v_k}})})});
                root[L"mainDraw"_k]({v_env, assign({record(), v_common, record({{L"fill"_k, V(false)}, {L"stroke"_k, v_cw}, {L"strokeColor"_k, v_core}, {L"color"_k, v_core}, {L"alpha"_k, (V(v_k > V(0.5)) ? V(1) : V(0.3))}, {L"ghost"_k, V(false)}})})});
                (v_bb = v_U({v_bb, v_r}));
                return {};
            })});
            V v_fb = ([&](V t)->V{return bool(t) ? t : v_bbRect({((v_W / V(2)) - V(10)), ((v_H / V(2)) - V(10)), ((v_W / V(2)) + V(10)), ((v_H / V(2)) + V(10))});})(v_bb);
            V v_fk = (v_on({V(99), V(0.22)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(([&](V t)->V{return bool(t) ? v_bb : t;})(([&](V t)->V{return bool(t) ? V(v_fk > V(0)) : t;})(V(v_Pm[L"frame"_k] != L"none"_v)))){
                V v_px = (v_size * V(0.55));
                V v_py = (v_size * V(0.42));
                V v_x0 = (v_fb[L"x0"_k] - v_px);
                V v_x1 = (v_fb[L"x1"_k] + v_px);
                V v_y0 = (v_fb[L"y0"_k] - v_py);
                V v_y1 = (v_fb[L"y1"_k] + v_py);
                V v_lw = maximum({V(1.5), (v_size * V(0.035))});
                V v_path = list({});
                if(V(v_Pm[L"frame"_k] == L"under"_v)){
                    v_path.invoke(L"push"_k, {list({list({(v_x0 + (v_px * V(0.5))), v_y1}), list({(v_x1 - (v_px * V(0.5))), v_y1})})});
                }else{
                    if(V(v_Pm[L"frame"_k] == L"bracket"_v)){
                        V v_c = (v_size * V(0.5));
                        v_path.invoke(L"push"_k, {list({list({v_x0, (v_y0 + v_c)}), list({v_x0, v_y0}), list({(v_x0 + v_c), v_y0})}), list({list({(v_x1 - v_c), v_y0}), list({v_x1, v_y0}), list({v_x1, (v_y0 + v_c)})}), list({list({v_x1, (v_y1 - v_c)}), list({v_x1, v_y1}), list({(v_x1 - v_c), v_y1})}), list({list({(v_x0 + v_c), v_y1}), list({v_x0, v_y1}), list({v_x0, (v_y1 - v_c)})})});
                    }
                }
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    v_ctx.invoke(L"save"_k);
                    (v_ctx.at(L"shadowColor"_k) = v_glow[L"color"_k]);
                    (v_ctx.at(L"shadowBlur"_k) = ((v_glow[L"blur"_k] * V(0.8)) * v_env[L"scale"_k]));
                    (v_ctx.at(L"lineCap"_k) = L"round"_v);
                    if(V(v_Pm[L"frame"_k] == L"box"_v)){
                        v_env.invoke(L"rrect"_k, {v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0), (v_size * V(0.3)), V(nullptr), v_fk, V(false), v_tube, v_lw});
                    }else{
                        v_path.invoke(L"forEach"_k, {formula([&](Arguments args116) mutable -> V {
                            V v_p = args116[0];
                            return v_env.invoke(L"line"_k, {v_p, v_tube, v_lw, v_fk, V(false)});
                        })});
                    }
                    v_ctx.invoke(L"restore"_k);
                    if(V(v_Pm[L"frame"_k] == L"box"_v)){
                        v_env.invoke(L"rrect"_k, {v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0), (v_size * V(0.3)), V(nullptr), v_fk, V(false), v_core, (v_lw * V(0.35))});
                    }else{
                        v_path.invoke(L"forEach"_k, {formula([&](Arguments args117) mutable -> V {
                            V v_p = args117[0];
                            return v_env.invoke(L"line"_k, {v_p, v_core, (v_lw * V(0.35)), v_fk, V(false)});
                        })});
                    }
                }else{
                    if(V(v_Pm[L"frame"_k] == L"box"_v)){
                        v_env.invoke(L"rrect"_k, {v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0), (v_size * V(0.3)), V(nullptr), v_fk, V(true), v_tube, v_lw});
                    }else{
                        v_path.invoke(L"forEach"_k, {formula([&](Arguments args118) mutable -> V {
                            V v_p = args118[0];
                            return v_env.invoke(L"line"_k, {v_p, v_tube, v_lw, v_fk, V(true)});
                        })});
                    }
                }
                if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(v_Pm[L"sub"_k])){
                    V v_rom = v_romaOf({v_cut[L"text"_k]});
                    V v_st = ([&](V t)->V{return bool(t) ? t : (V(v_cut[L"lineText"_k] != v_cut[L"text"_k]) ? v_cut[L"lineText"_k] : V(nullptr));})(v_rom);
                    if(v_st){
                        V v_fs = root[L"clamp"_k]({(v_size * V(0.2)), V(12), V(34)});
                        V v_c2 = ([&](V t)->V{return bool(t) ? t : v_sc[L"sub"_k];})(list({v_sc[L"accent2"_k], v_sc[L"fg"_k], v_sc[L"sub"_k]}).invoke(L"find"_k, {formula([&](Arguments args119) mutable -> V {
                            V v_c = args119[0];
                            return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(2)) : t;})(([&](V t)->V{return bool(t) ? V(v_c != v_tube) : t;})(v_c));
                        })}));
                        v_ctx.invoke(L"save"_k);
                        (v_ctx.at(L"shadowColor"_k) = root[L"rgba"_k]({v_c2, V(0.9)}));
                        (v_ctx.at(L"shadowBlur"_k) = ((v_fs * V(0.6)) * v_env[L"scale"_k]));
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_st}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_fs}, {L"track"_k, V(0.3)}, {L"x"_k, ((v_x0 + v_x1) / V(2))}, {L"y"_k, (v_y1 + (v_fs * V(1.6)))}, {L"color"_k, v_c2}, {L"alpha"_k, (v_fk * v_on({V(98), V(0.4)}))}, {L"ghost"_k, V(false)}})});
                        v_ctx.invoke(L"restore"_k);
                    }
                }
            }
            return v_bb;
        })}
    }), v_P});
    V v_cellRows = formula([=](Arguments args120) mutable -> V {
        V v_chs = args120[0];
        V v_W = args120[1];
        V v_H = args120[2];
        V v_maxPerRow = args120[3];
        V v_cellAsp = args120[4];
        V v_maxK = args120[5];
        V v_gapK = fallback(args120[6], V(0.14));
        V v_stagger = fallback(args120[7], V(false));
        V v_n = v_chs[L"length"_k];
        V v_rows = V(std::ceil(((v_n / v_maxPerRow)).number()));
        V v_per = V(std::ceil(((v_n / v_rows)).number()));
        V v_wk = ((v_per + ((v_per - V(1)) * v_gapK)) + (([&](V t)->V{return bool(t) ? V(v_rows > V(1)) : t;})(v_stagger) ? V(0.5) : V(0)));
        V v_hk = ((v_rows * v_cellAsp) + (((v_rows - V(1)) * v_gapK) * V(1.6)));
        V v_k = minimum({((v_W * V(0.86)) / v_wk), ((v_H * V(0.7)) / v_hk), v_maxK});
        V v_out = list({});
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_r = V(std::floor(((v_i / v_per)).number()));
            V v_j = (v_i - (v_r * v_per));
            V v_cnt = minimum({v_per, (v_n - (v_r * v_per))});
            V v_x = (((v_W / V(2)) + (((v_j - ((v_cnt - V(1)) / V(2))) * v_k) * (V(1) + v_gapK))) + (([&](V t)->V{return bool(t) ? V(v_rows > V(1)) : t;})(v_stagger) ? (((v_r % V(2)) ? V(0.25) : (-V(0.25))) * v_k) : V(0)));
            V v_y = ((v_H / V(2)) + (((v_r - ((v_rows - V(1)) / V(2))) * v_k) * (v_cellAsp + (v_gapK * V(1.6)))));
            v_out.invoke(L"push"_k, {record({{L"i"_k, v_i}, {L"ch"_k, v_chs[v_i]}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"r"_k, v_r}, {L"j"_k, v_j}})});
        }
        return record({{L"cells"_k, v_out}, {L"k"_k, v_k}, {L"rows"_k, v_rows}});
    });
    root[L"register"_k]({L"layout"_v, L"keycaps"_v, record({
        {L"name"_k, L"キーキャップ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args121) mutable -> V {
            V v_n = args121[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(10)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2.5)}, {L"pop"_k, V(1.2)}, {L"blur"_k, V(0.6)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.3)}, {L"stretch"_k, V(0.3)}, {L"assemble"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args122) mutable -> V {
            V v_rng = args122[0];
            V v_cut = args122[1];
            V v_st = args122[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"light"_v, L"light"_v, L"dark"_v})})}, {L"stagger"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"accent"_k, v_rng.invoke(L"int"_k, {V(0), V(20)})}, {L"legend"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"plate"_k, v_rng.invoke(L"chance"_k, {V(0.45)})}});
        })},
        {L"render"_k, formula([=](Arguments args123) mutable -> V {
            V v_env = args123[0];
            V item124 = v_env;
            V v_W = item124[L"W"_k];
            V v_H = item124[L"H"_k];
            V v_sc = item124[L"sc"_k];
            V v_ctx = item124[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_chs = v_slotsOf({v_cut[L"text"_k]});
            V v_n = v_chs[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_port = V(v_W < v_H);
            V item125 = v_cellRows({v_chs, v_W, v_H, (v_port ? V(4) : (V(v_n > V(8)) ? V(5) : V(10))), V(1.06), (v_M * V(0.26)), V(0.16), v_Pm[L"stagger"_k]});
            V v_cells = item125[L"cells"_k];
            V v_k = item125[L"k"_k];
            V v_rows = item125[L"rows"_k];
            V v_lightC = (V(root[L"lum"_k]({v_sc[L"fg"_k]}) > root[L"lum"_k]({v_sc[L"bg"_k]})) ? v_sc[L"fg"_k] : v_sc[L"bg"_k]);
            V v_darkC = (V(v_lightC == v_sc[L"fg"_k]) ? v_sc[L"bg"_k] : v_sc[L"fg"_k]);
            V v_d = (v_k * V(0.15));
            V v_rr = (v_k * V(0.16));
            V v_out = v_outK({v_env});
            V v_gap = root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.38)) / v_n), V(0.05), V(0.13)});
            V v_acc = (V(v_n > V(2)) ? (v_Pm[L"accent"_k] % v_n) : (-V(1)));
            V v_bb = V(nullptr);
            if(v_Pm[L"plate"_k]){
                V v_e = (v_inE({v_env, V(0.35)}) * v_out);
                V v_x0 = V(1000000000);
                V v_x1 = (-V(1000000000));
                V v_y0 = V(1000000000);
                V v_y1 = (-V(1000000000));
                V sourceentry126 = v_cells;
                for(V entry126 : sourceentry126.each()){
                    verifyBudget();
                    V v_c = entry126;
                    (v_x0 = minimum({v_x0, (v_c[L"x"_k] - (v_k / V(2)))}));
                    (v_x1 = maximum({v_x1, (v_c[L"x"_k] + (v_k / V(2)))}));
                    (v_y0 = minimum({v_y0, (v_c[L"y"_k] - (v_k / V(2)))}));
                    (v_y1 = maximum({v_y1, ((v_c[L"y"_k] + (v_k / V(2))) + v_d)}));
                }
                V v_p = (v_k * V(0.22));
                v_env.invoke(L"rrect"_k, {(v_x0 - v_p), (v_y0 - v_p), ((v_x1 - v_x0) + (v_p * V(2))), (((v_y1 - v_y0) + (v_p * V(2))) * v_e), (v_rr * V(1.4)), root[L"mix"_k]({v_sc[L"bg"_k], (V(v_darkC == v_sc[L"bg"_k]) ? v_lightC : v_darkC), V(0.1)}), V(1), V(false), v_sc[L"sub"_k], V(1)});
            }
            V sourceentry127 = v_cells;
            for(V entry127 : sourceentry127.each()){
                verifyBudget();
                V v_c = entry127;
                if(V(v_c[L"ch"_k] == L" "_v)){
                    continue;
                }
                V v_ti = (V(0.14) + (v_c[L"i"_k] * v_gap));
                V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_lt - (v_c[L"i"_k] * V(0.025))) / V(0.2))}), V(1.6)});
                if(([&](V t)->V{return bool(t) ? t : V(v_out <= V(0));})(V(v_q <= V(0)))){
                    continue;
                }
                V v_gh = v_gIn({v_env});
                V v_pr = V(0);
                V v_press = formula([=](Arguments args128) mutable -> V {
                    V v_t = args128[0];
                    return (V(v_t < V(0)) ? V(0) : (V(v_t < V(0.05)) ? (v_t / V(0.05)) : (V(v_t < V(0.09)) ? V(1) : (V(v_t < V(0.22)) ? (V(1) - ((v_t - V(0.09)) / V(0.13))) : V(0)))));
                });
                (v_pr = v_press({(v_lt - v_ti)}));
                V v_re = (v_lt - ((V(0.14) + (v_n * v_gap)) + V(0.3)));
                if(V(v_re > V(0))){
                    if(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.2)) : t;})(v_env[L"beat"_k])){
                        if(V((root[L"h"_k]({v_s, v_env[L"beat"_k][L"index"_k], V(3)}) % v_n) == v_c[L"i"_k])){
                            (v_pr = maximum({v_pr, v_press({v_env[L"beat"_k][L"since"_k]})}));
                        }
                    }else{
                        V v_P0 = V(0.55);
                        V v_kk = V(std::floor(((v_re / v_P0)).number()));
                        if(V((root[L"h"_k]({v_s, v_kk, V(3)}) % v_n) == v_c[L"i"_k])){
                            (v_pr = maximum({v_pr, v_press({(v_re - (v_kk * v_P0))})}));
                        }
                    }
                }
                V v_isA = V(v_c[L"i"_k] == v_acc);
                V v_top;
                V v_side;
                V v_leg;
                if(v_isA){
                    (v_top = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})}));
                    (v_side = root[L"mix"_k]({v_top, v_darkC, V(0.4)}));
                    (v_leg = v_onCol({v_sc, v_top}));
                }else{
                    if(V(v_Pm[L"style"_k] == L"light"_v)){
                        (v_top = v_lightC);
                        (v_side = root[L"mix"_k]({v_lightC, v_darkC, V(0.32)}));
                        (v_leg = v_darkC);
                    }else{
                        (v_top = root[L"mix"_k]({v_darkC, v_lightC, V(0.16)}));
                        (v_side = root[L"mix"_k]({v_darkC, v_lightC, V(0.06)}));
                        (v_leg = v_lightC);
                    }
                }
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_c[L"x"_k], v_c[L"y"_k]});
                v_ctx.invoke(L"scale"_k, {v_q, v_q});
                V v_dy = ((v_pr * v_d) * V(0.75));
                v_env.invoke(L"rrect"_k, {((-v_k) / V(2)), (((-v_k) / V(2)) + (v_d * V(0.35))), v_k, (v_k + (v_d * V(0.65))), v_rr, v_side, v_out, v_gh});
                V v_ins = (v_k * V(0.09));
                v_env.invoke(L"rrect"_k, {(((-v_k) / V(2)) + (v_ins * V(0.5))), (((-v_k) / V(2)) + v_dy), (v_k - v_ins), (v_k - (v_ins * V(0.9))), (v_rr * V(0.85)), root[L"mix"_k]({v_top, v_side, V(0.35)}), v_out, V(false)});
                v_env.invoke(L"rrect"_k, {(((-v_k) / V(2)) + v_ins), ((((-v_k) / V(2)) + v_dy) + (v_ins * V(0.35))), (v_k - (v_ins * V(2))), (v_k - (v_ins * V(2.1))), (v_rr * V(0.7)), v_top, v_out, V(false), (([&](V t)->V{return bool(t) ? V(!v_isA) : t;})(V(v_Pm[L"style"_k] == L"dark"_v)) ? v_sc[L"sub"_k] : V(nullptr)), V(1)});
                if(([&](V t)->V{return bool(t) ? V(v_lt > v_ti) : t;})(v_Pm[L"legend"_k])){
                    V v_rom = root[L"romaji"_k]({v_c[L"ch"_k]});
                    if(v_rom){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_rom.invoke(L"toUpperCase"_k)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_k * V(0.13))}, {L"align"_k, L"left"_v}, {L"x"_k, (((-v_k) / V(2)) + (v_ins * V(1.9)))}, {L"y"_k, ((((-v_k) / V(2)) + v_dy) + (v_ins * V(1.7)))}, {L"color"_k, v_leg}, {L"alpha"_k, (V(0.7) * v_out)}, {L"ghost"_k, V(false)}})});
                    }
                }
                v_ctx.invoke(L"restore"_k);
                V v_it = record({{L"text"_k, v_c[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_k * V(0.52))}, {L"x"_k, v_c[L"x"_k]}, {L"y"_k, ((v_c[L"y"_k] - (v_k * V(0.03))) + (v_dy * v_q))}, {L"color"_k, v_leg}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, v_ti})}});
                if(V(v_q < V(1))){
                    (v_it.at(L"size"_k) *= v_q);
                    (v_it.at(L"x"_k) = v_c[L"x"_k]);
                    (v_it.at(L"y"_k) = (v_c[L"y"_k] + ((v_it[L"y"_k] - v_c[L"y"_k]) * v_q)));
                }
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_it})}));
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"bubbles"_v, record({
        {L"name"_k, L"泡"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args129) mutable -> V {
            V v_n = args129[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"pop"_k, V(1.6)}, {L"cut"_k, V(1.5)}, {L"blur"_k, V(1.2)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.3)}, {L"stretch"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args130) mutable -> V {
            V v_rng = args130[0];
            V v_cut = args130[1];
            V v_st = args130[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"soap"_v, L"soap"_v, L"solid"_v, L"mixed"_v})})}, {L"rise"_k, v_rng.invoke(L"range"_k, {V(0.018), V(0.035)})}, {L"wob"_k, v_rng.invoke(L"range"_k, {V(0.6), V(1.2)})}, {L"motes"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args131) mutable -> V {
            V v_env = args131[0];
            V item132 = v_env;
            V v_W = item132[L"W"_k];
            V v_H = item132[L"H"_k];
            V v_sc = item132[L"sc"_k];
            V v_ctx = item132[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_chs = v_slotsOf({v_cut[L"text"_k]});
            V v_n = v_chs[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_port = V(v_W < v_H);
            V item133 = v_cellRows({v_chs, v_W, v_H, (v_port ? V(4) : V(7)), V(1.1), (v_M * V(0.3)), V(0.12), V(true)});
            V v_cells = item133[L"cells"_k];
            V v_k = item133[L"k"_k];
            V v_out = v_outK({v_env});
            V v_popK = (V(1) + (V(0.35) * v_E[L"outCubic"_k]({v_env[L"pOut"_k]})));
            V v_lift = (((-v_H) * v_Pm[L"rise"_k]) * v_env[L"ltb"_k]);
            if(v_Pm[L"motes"_k]){
                for(V v_m = V(0); V(v_m < V(14)); (v_m++)){
                    verifyBudget();
                    V v_sp = (root[L"rr"_k]({V(0.05), V(0.12), v_s, v_m, V(1)}) * v_H);
                    V v_per = ((v_H * V(1.2)) / v_sp);
                    V v_t = ((v_env[L"ltb"_k] + (root[L"r"_k]({v_s, v_m, V(2)}) * v_per)) % v_per);
                    V v_y = ((v_H * V(1.08)) - (v_t * v_sp));
                    V v_x = ((root[L"rr"_k]({V(0.04), V(0.96), v_s, v_m, V(3)}) * v_W) + ((V(std::sin((((v_env[L"ltb"_k] * V(1.7)) + v_m)).number())) * v_M) * V(0.012)));
                    V v_r = (root[L"rr"_k]({V(0.006), V(0.02), v_s, v_m, V(4)}) * v_M);
                    v_env.invoke(L"circle"_k, {v_x, v_y, v_r, V(nullptr), v_sc[L"sub"_k], maximum({V(1), (v_r * V(0.12))}), ((V(0.45) * v_out) * v_inE({v_env, V(0.5)})), V(false)});
                }
            }
            V v_bb = V(nullptr);
            V sourceentry134 = v_cells;
            for(V entry134 : sourceentry134.each()){
                verifyBudget();
                V v_c = entry134;
                if(V(v_c[L"ch"_k] == L" "_v)){
                    continue;
                }
                V v_kind = (root[L"isKanji"_k]({v_c[L"ch"_k]}) ? V(1) : (([&](V t)->V{return bool(t) ? t : root[L"isPunct"_k]({v_c[L"ch"_k]});})(root[L"isSmallKana"_k]({v_c[L"ch"_k]})) ? V(0.7) : V(0.86)));
                V v_R = (((v_k * V(0.5)) * v_kind) * (V(0.94) + (V(0.12) * root[L"r"_k]({v_s, v_c[L"i"_k], V(5)}))));
                V v_t0 = ((V(0.04) + (v_c[L"i"_k] * V(0.05))) + (root[L"r"_k]({v_s, v_c[L"i"_k], V(6)}) * V(0.08)));
                V v_q0 = root[L"clamp"_k]({((v_lt - v_t0) / V(0.3))});
                if(V(v_q0 <= V(0))){
                    continue;
                }
                V v_q = v_E[L"outBack"_k]({v_q0, V(2.2)});
                V v_ph = (root[L"r"_k]({v_s, v_c[L"i"_k], V(7)}) * root[L"TAU"_k]);
                V v_x = ((v_c[L"x"_k] + ((V(std::sin(((((v_env[L"ltb"_k] * V(1.6)) * v_Pm[L"wob"_k]) + v_ph)).number())) * v_R) * V(0.1))) + ((root[L"rs"_k]({v_s, v_c[L"i"_k], V(8)}) * v_k) * V(0.1)));
                V v_y = (((v_c[L"y"_k] + (v_lift * (V(0.7) + (V(0.6) * root[L"r"_k]({v_s, v_c[L"i"_k], V(9)}))))) + ((V(std::cos((((v_env[L"ltb"_k] * V(1.2)) + v_ph)).number())) * v_R) * V(0.06))) + ((root[L"rs"_k]({v_s, v_c[L"i"_k], V(10)}) * v_k) * V(0.14)));
                V v_solid = ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, v_c[L"i"_k], V(11)}) < V(0.4)) : t;})(V(v_Pm[L"style"_k] == L"mixed"_v));})(V(v_Pm[L"style"_k] == L"solid"_v));
                V v_Rr = ((v_R * v_q) * v_popK);
                V v_tc = v_sc[L"fg"_k];
                if(v_solid){
                    V v_f = (V((v_c[L"i"_k] % V(3)) == V(1)) ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})}) : v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"accent"_k]})}));
                    v_env.invoke(L"circle"_k, {v_x, v_y, v_Rr, v_f, V(nullptr), V(0), v_out, v_gIn({v_env})});
                    (v_tc = v_onCol({v_sc, v_f}));
                }else{
                    v_env.invoke(L"circle"_k, {v_x, v_y, v_Rr, v_sc[L"fg"_k], V(nullptr), V(0), (V(0.07) * v_out), V(false)});
                    v_env.invoke(L"circle"_k, {v_x, v_y, v_Rr, V(nullptr), v_sc[L"fg"_k], maximum({V(1.2), (v_R * V(0.035))}), (V(0.85) * v_out), v_gIn({v_env})});
                    v_env.invoke(L"arc"_k, {v_x, v_y, (v_Rr * V(0.78)), V(200), V(245), v_sc[L"fg"_k], maximum({V(1.5), (v_R * V(0.07))}), (V(0.9) * v_out), V(false)});
                    v_env.invoke(L"circle"_k, {(v_x + (v_Rr * V(0.52))), (v_y - (v_Rr * V(0.52))), maximum({V(1.5), (v_R * V(0.05))}), v_sc[L"fg"_k], V(nullptr), V(0), (V(0.9) * v_out), V(false)});
                }
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, ((v_R * V(1.05)) * minimum({V(1), v_q}))}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, v_t0})}})})}));
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"slotMachine"_v, record({
        {L"name"_k, L"スロット"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args135) mutable -> V {
            V v_n = args135[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(10)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"flicker"_k, V(0.6)}, {L"blur"_k, V(0.5)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.2)}, {L"assemble"_k, V(0.2)}, {L"type"_k, V(0.2)}})},
        {L"plan"_k, formula([=](Arguments args136) mutable -> V {
            V v_rng = args136[0];
            V v_cut = args136[1];
            V v_st = args136[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"cabinet"_v, L"window"_v, L"cabinet"_v})})}, {L"v"_k, v_rng.invoke(L"range"_k, {V(13), V(18)})}, {L"line"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args137) mutable -> V {
            V v_env = args137[0];
            V item138 = v_env;
            V v_W = item138[L"W"_k];
            V v_H = item138[L"H"_k];
            V v_sc = item138[L"sc"_k];
            V v_ctx = item138[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_chs = v_slotsOf({v_cut[L"text"_k]});
            V v_n = v_chs[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_port = V(v_W < v_H);
            V item139 = v_cellRows({v_chs, v_W, v_H, (v_port ? V(5) : V(10)), V(1.34), (v_M * V(0.24)), V(0.1)});
            V v_cells = item139[L"cells"_k];
            V v_k = item139[L"k"_k];
            V v_w = v_k;
            V v_h = (v_k * V(1.34));
            V v_step = (v_k * V(0.92));
            V v_gsz = (v_k * V(0.7));
            V v_pool = v_poolOf({v_cut});
            V v_NP = v_pool[L"length"_k];
            V v_out = v_outK({v_env});
            V v_inA = v_inE({v_env, V(0.25)});
            V v_gap = root[L"clamp"_k]({((v_cut[L"dur"_k] * V(0.3)) / v_n), V(0.08), V(0.2)});
            V v_t1 = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.16)), V(0.2), V(0.45)});
            V v_cab = V(v_Pm[L"style"_k] == L"cabinet"_v);
            V v_panel = v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})});
            V v_winC = (v_cab ? (V(v_onCol({v_sc, v_panel}) == v_sc[L"bg"_k]) ? v_sc[L"bg"_k] : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.06)})) : v_sc[L"bg"_k]);
            V v_glyC = (V(root[L"contrast"_k]({v_sc[L"fg"_k], v_winC}) > V(2.5)) ? v_sc[L"fg"_k] : v_onCol({v_sc, v_winC}));
            V v_x0 = V(1000000000);
            V v_x1 = (-V(1000000000));
            V v_y0 = V(1000000000);
            V v_y1 = (-V(1000000000));
            V sourceentry140 = v_cells;
            for(V entry140 : sourceentry140.each()){
                verifyBudget();
                V v_c = entry140;
                (v_x0 = minimum({v_x0, (v_c[L"x"_k] - (v_w / V(2)))}));
                (v_x1 = maximum({v_x1, (v_c[L"x"_k] + (v_w / V(2)))}));
                (v_y0 = minimum({v_y0, (v_c[L"y"_k] - (v_h / V(2)))}));
                (v_y1 = maximum({v_y1, (v_c[L"y"_k] + (v_h / V(2)))}));
            }
            if(v_cab){
                V v_p = (v_k * V(0.22));
                v_env.invoke(L"rrect"_k, {(v_x0 - v_p), (v_y0 - v_p), ((v_x1 - v_x0) + (v_p * V(2))), ((v_y1 - v_y0) + (v_p * V(2))), (v_p * V(1.2)), v_panel, (v_out * v_inA), v_gIn({v_env})});
            }
            V v_bb = V(nullptr);
            V sourceentry141 = v_cells;
            for(V entry141 : sourceentry141.each()){
                verifyBudget();
                V v_c = entry141;
                if(V(v_c[L"ch"_k] == L" "_v)){
                    continue;
                }
                V v_ts = (v_t1 + (v_c[L"i"_k] * v_gap));
                V v_tau = (v_ts - v_lt);
                V v_FIN = V(1000);
                V v_p = (V(v_tau > V(0)) ? (v_FIN - (v_Pm[L"v"_k] * v_tau)) : (v_FIN + ((V(0.22) * V(std::sin((((-v_tau) * V(30))).number()))) * V(std::exp(((v_tau / V(0.08))).number())))));
                V v_wx = (v_c[L"x"_k] - (v_w / V(2)));
                V v_wy = (v_c[L"y"_k] - (v_h / V(2)));
                v_env.invoke(L"rect"_k, {v_wx, v_wy, v_w, (v_h * v_inA), v_winC, v_out, V(false)});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_wx, v_wy, v_w, v_h});
                v_ctx.invoke(L"clip"_k);
                V v_fast = V(v_tau > V(0.05));
                V v_j0 = (V(std::floor((v_p).number())) - V(1));
                V v_j1 = (V(std::ceil((v_p).number())) + V(1));
                for(V v_j = v_j0; V(v_j <= v_j1); (v_j++)){
                    verifyBudget();
                    V v_y = (v_c[L"y"_k] + ((v_j - v_p) * v_step));
                    if(([&](V t)->V{return bool(t) ? V(v_tau <= V(0)) : t;})(V(v_j == v_FIN))){
                        continue;
                    }
                    V v_ch = (V(v_j == v_FIN) ? v_c[L"ch"_k] : v_pool[(root[L"h"_k]({v_s, v_c[L"i"_k], v_j}) % v_NP)]);
                    if(v_fast){
                        V sourceentry142 = list({(-V(0.16)), V(0.16)});
                        for(V entry142 : sourceentry142.each()){
                            verifyBudget();
                            V v_o = entry142;
                            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_gsz}, {L"x"_k, v_c[L"x"_k]}, {L"y"_k, (v_y + (v_o * v_step))}, {L"color"_k, v_glyC}, {L"alpha"_k, (V(0.22) * v_out)}, {L"ghost"_k, V(false)}})});
                        }
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_gsz}, {L"x"_k, v_c[L"x"_k]}, {L"y"_k, v_y}, {L"color"_k, v_glyC}, {L"alpha"_k, (V(0.5) * v_out)}, {L"ghost"_k, V(false)}})});
                    }else{
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_gsz}, {L"x"_k, v_c[L"x"_k]}, {L"y"_k, v_y}, {L"color"_k, v_glyC}, {L"alpha"_k, (V(0.9) * v_out)}, {L"ghost"_k, V(false)}})});
                    }
                }
                if(V(v_tau <= V(0))){
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_gsz}, {L"x"_k, v_c[L"x"_k]}, {L"y"_k, (v_c[L"y"_k] + ((v_FIN - v_p) * v_step))}, {L"color"_k, v_glyC}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, v_ts})}})})}));
                }
                v_ctx.invoke(L"restore"_k);
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    V v_g = v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_wy, V(0), (v_wy + v_h)});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_winC, V(0.95)})});
                    v_g.invoke(L"addColorStop"_k, {V(0.3), root[L"rgba"_k]({v_winC, V(0)})});
                    v_g.invoke(L"addColorStop"_k, {V(0.7), root[L"rgba"_k]({v_winC, V(0)})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_winC, V(0.95)})});
                    v_ctx.invoke(L"save"_k);
                    (v_ctx.at(L"globalAlpha"_k) = v_out);
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"fillRect"_k, {v_wx, v_wy, v_w, v_h});
                    v_ctx.invoke(L"restore"_k);
                }
                v_env.invoke(L"rrect"_k, {v_wx, v_wy, v_w, v_h, (v_k * V(0.06)), V(nullptr), (v_out * v_inA), V(false), (v_cab ? root[L"mix"_k]({v_panel, v_winC, V(0.5)}) : v_sc[L"fg"_k]), maximum({V(1.5), (v_k * V(0.02))})});
            }
            if(v_Pm[L"line"_k]){
                V v_rowsY = flatten({collection(v_cells.invoke(L"map"_k, {formula([&](Arguments args143) mutable -> V {
                    V v_c = args143[0];
                    return v_c[L"y"_k];
                })}))});
                V sourceentry144 = v_rowsY;
                for(V entry144 : sourceentry144.each()){
                    verifyBudget();
                    V v_y = entry144;
                    V v_tri = (v_k * V(0.1));
                    V v_xa = (v_x0 - (v_k * V(0.12)));
                    V v_xb = (v_x1 + (v_k * V(0.12)));
                    v_env.invoke(L"line"_k, {list({list({v_xa, v_y}), list({root[L"lerp"_k]({v_xa, v_xb, v_inA}), v_y})}), v_sc[L"accent"_k], maximum({V(1.2), (v_k * V(0.012))}), (V(0.7) * v_out), V(false)});
                    v_env.invoke(L"poly"_k, {list({list({(v_xa - (v_tri * V(1.6))), (v_y - v_tri)}), list({v_xa, v_y}), list({(v_xa - (v_tri * V(1.6))), (v_y + v_tri)})}), v_sc[L"accent"_k], (v_out * v_inA), V(false)});
                    v_env.invoke(L"poly"_k, {list({list({(v_xb + (v_tri * V(1.6))), (v_y - v_tri)}), list({v_xb, v_y}), list({(v_xb + (v_tri * V(1.6))), (v_y + v_tri)})}), v_sc[L"accent"_k], (v_out * v_inA), V(false)});
                }
            }
            return ([&](V t)->V{return bool(t) ? t : v_bbRect({v_x0, v_y0, v_x1, v_y1});})(v_bb);
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"flipBoard"_v, record({
        {L"name"_k, L"パタパタ"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args145) mutable -> V {
            V v_n = args145[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(3)}, {L"flicker"_k, V(0.5)}, {L"blur"_k, V(0.4)}, {L"slice"_k, V(0.2)}, {L"wipe"_k, V(0.3)}, {L"assemble"_k, V(0.2)}, {L"type"_k, V(0.3)}})},
        {L"plan"_k, formula([=](Arguments args146) mutable -> V {
            V v_rng = args146[0];
            V v_cut = args146[1];
            V v_st = args146[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"header"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"flips"_k, v_rng.invoke(L"int"_k, {V(3), V(5)})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"ink"_v, L"fg"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args147) mutable -> V {
            V v_env = args147[0];
            V item148 = v_env;
            V v_W = item148[L"W"_k];
            V v_H = item148[L"H"_k];
            V v_sc = item148[L"sc"_k];
            V v_ctx = item148[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_chs = flatten({string(v_cut[L"text"_k]).invoke(L"trim"_k)}).invoke(L"filter"_k, {formula([&](Arguments args149) mutable -> V {
                V v_c = args149[0];
                return V(v_c != L"　"_v);
            })});
            V v_n = v_chs[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_port = V(v_W < v_H);
            V item150 = v_cellRows({v_chs, v_W, v_H, (v_port ? V(5) : V(12)), V(1.32), (v_M * V(0.24)), V(0.08)});
            V v_cells = item150[L"cells"_k];
            V v_k = item150[L"k"_k];
            V v_rows = item150[L"rows"_k];
            V v_w = v_k;
            V v_h = (v_k * V(1.32));
            V v_gsz = (v_k * V(0.78));
            V v_panel = v_plateCol({v_sc, (V(v_Pm[L"style"_k] == L"fg"_v) ? list({v_sc[L"fg"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"fg"_k]}))});
            V v_flap = root[L"mix"_k]({v_panel, v_sc[L"bg"_k], V(0.08)});
            V v_gc = v_onCol({v_sc, v_panel});
            V v_pool = v_poolOf({v_cut});
            V v_NP = v_pool[L"length"_k];
            V v_fd = V(0.065);
            V v_t0 = V(0.06);
            V v_out = v_outK({v_env});
            V v_inA = v_inE({v_env, V(0.2)});
            V v_lw = maximum({V(1.5), (v_k * V(0.018))});
            V v_bb = V(nullptr);
            V v_x0 = V(1000000000);
            V v_x1 = (-V(1000000000));
            V v_y0 = V(1000000000);
            V sourceentry151 = v_cells;
            for(V entry151 : sourceentry151.each()){
                verifyBudget();
                V v_c = entry151;
                (v_x0 = minimum({v_x0, (v_c[L"x"_k] - (v_w / V(2)))}));
                (v_x1 = maximum({v_x1, (v_c[L"x"_k] + (v_w / V(2)))}));
                (v_y0 = minimum({v_y0, (v_c[L"y"_k] - (v_h / V(2)))}));
                V v_q = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - (v_c[L"i"_k] * V(0.02))) / V(0.18))})}) * v_out);
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_wx = (v_c[L"x"_k] - (v_w / V(2)));
                V v_wy = (v_c[L"y"_k] - (v_h / V(2)));
                v_env.invoke(L"rrect"_k, {v_wx, v_wy, v_w, v_h, (v_k * V(0.07)), v_panel, v_q, v_gIn({v_env})});
                V v_F = ((v_Pm[L"flips"_k] + (v_c[L"i"_k] % V(3))) + V(std::floor(((v_c[L"i"_k] * V(0.7))).number())));
                V v_settle = (v_t0 + (v_F * v_fd));
                V v_space = V(v_c[L"ch"_k] == L" "_v);
                V v_chAt = formula([=](Arguments args152) mutable -> V {
                    V v_m = args152[0];
                    return (V(v_m <= V(0)) ? L""_v : (V(v_m >= v_F) ? v_c[L"ch"_k] : v_pool[(root[L"h"_k]({v_s, v_c[L"i"_k], v_m}) % v_NP)]));
                });
                V v_u = ((v_lt - v_t0) / v_fd);
                V v_g = record({{L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_gsz}, {L"x"_k, v_c[L"x"_k]}, {L"y"_k, v_c[L"y"_k]}, {L"color"_k, v_gc}, {L"ghost"_k, V(false)}, {L"alpha"_k, v_q}});
                V v_half = formula([=](Arguments args153) mutable -> V {
                    V v_ch = args153[0];
                    V v_top = args153[1];
                    V v_sy = args153[2];
                    if(([&](V t)->V{return bool(t) ? t : V(v_sy <= V(0.01));})(([&](V t)->V{return bool(t) ? t : V(v_ch == L" "_v);})(V(!v_ch)))){
                        return V{};
                    }
                    v_env.invoke(L"draw"_k, {assign({record(), v_g, record({
                        {L"text"_k, v_ch},
                        {L"charFn"_k, formula([=](Arguments ) mutable -> V {
                            return record({{L"clipY"_k, (v_top ? list({(-V(0.75)), V(0)}) : list({V(0), V(0.75)}))}, {L"sy"_k, v_sy}});
                        })}
                    })})});
                    return {};
                });
                if(V(v_lt >= v_settle)){
                    if(V(!v_space)){
                        (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c[L"ch"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_gsz}, {L"x"_k, v_c[L"x"_k]}, {L"y"_k, v_c[L"y"_k]}, {L"color"_k, v_gc}, {L"alpha"_k, v_q}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, v_settle})}})})}));
                    }
                }else{
                    if(V(v_u > V(0))){
                        V v_m = V(std::floor((v_u).number()));
                        V v_f = (v_u - v_m);
                        V v_A = v_chAt({v_m});
                        V v_B = v_chAt({(v_m + V(1))});
                        v_half({v_B, V(true), V(1)});
                        v_half({v_A, V(false), V(1)});
                        V v_sy = (round((V(std::abs((V(std::cos(((v_f * V(3.141592653589793))).number()))).number())) * V(6))) / V(6));
                        v_ctx.invoke(L"save"_k);
                        if(V(v_f < V(0.5))){
                            v_env.invoke(L"rect"_k, {v_wx, (v_c[L"y"_k] - ((v_h / V(2)) * v_sy)), v_w, ((v_h / V(2)) * v_sy), v_flap, v_q, V(false)});
                            v_half({v_A, V(true), v_sy});
                            v_env.invoke(L"rect"_k, {v_wx, (v_c[L"y"_k] - ((v_h / V(2)) * v_sy)), v_w, ((v_h / V(2)) * v_sy), v_sc[L"bg"_k], ((v_q * v_f) * V(0.5)), V(false)});
                        }else{
                            v_env.invoke(L"rect"_k, {v_wx, v_c[L"y"_k], v_w, ((v_h / V(2)) * v_sy), v_flap, v_q, V(false)});
                            v_half({v_B, V(false), v_sy});
                            v_env.invoke(L"rect"_k, {v_wx, v_c[L"y"_k], v_w, ((v_h / V(2)) * v_sy), v_sc[L"bg"_k], ((v_q * (V(1) - v_f)) * V(0.5)), V(false)});
                        }
                        v_ctx.invoke(L"restore"_k);
                    }
                }
                v_env.invoke(L"rect"_k, {v_wx, (v_c[L"y"_k] - (v_lw / V(2))), v_w, v_lw, v_sc[L"bg"_k], v_q, V(false)});
                v_env.invoke(L"rect"_k, {(v_wx - (v_lw * V(0.6))), (v_c[L"y"_k] - (v_h * V(0.07))), (v_lw * V(1.2)), (v_h * V(0.14)), root[L"mix"_k]({v_panel, v_sc[L"bg"_k], V(0.5)}), v_q, V(false)});
                v_env.invoke(L"rect"_k, {((v_wx + v_w) - (v_lw * V(0.6))), (v_c[L"y"_k] - (v_h * V(0.07))), (v_lw * V(1.2)), (v_h * V(0.14)), root[L"mix"_k]({v_panel, v_sc[L"bg"_k], V(0.5)}), v_q, V(false)});
            }
            if(v_Pm[L"header"_k]){
                V v_fs = root[L"clamp"_k]({(v_k * V(0.2)), V(12), V(30)});
                V v_lab = (L"LINE "_v + string(string(((v_cut[L"line"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v})));
                V v_tm = root[L"fmtTime"_k]({v_cut[L"start"_k]});
                V v_a = (v_inA * v_out);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_lab}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_fs}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, v_x0}, {L"y"_k, (v_y0 - (v_fs * V(1.4)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_tm}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_fs}, {L"track"_k, V(0.2)}, {L"align"_k, L"right"_v}, {L"x"_k, v_x1}, {L"y"_k, (v_y0 - (v_fs * V(1.4)))}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"credits"_v, record({
        {L"name"_k, L"エンドロール"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args155) mutable -> V {
            V v_n = args155[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args156) mutable -> V {
            V v_rng = args156[0];
            V v_cut = args156[1];
            V v_st = args156[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"fc"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v})})})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"center"_v, L"side"_v, L"single"_v})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.035), V(0.06)})}, {L"off"_k, v_rng.invoke(L"range"_k, {V(0), V(10)})}});
        })},
        {L"render"_k, formula([=](Arguments args157) mutable -> V {
            V v_env = args157[0];
            V item158 = v_env;
            V v_W = item158[L"W"_k];
            V v_H = item158[L"H"_k];
            V v_sc = item158[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_port = V(v_W < v_H);
            V v_variant = (([&](V t)->V{return bool(t) ? V(v_Pm[L"variant"_k] == L"side"_v) : t;})(v_port) ? L"center"_v : v_Pm[L"variant"_k]);
            V v_side = V(v_variant == L"side"_v);
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, (v_side ? V(6) : V(10)), V(5)});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_side ? (v_W * V(0.44)) : (v_W * V(0.72))), (v_H * V(0.26)), record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.2)}})}), (v_H * V(0.16))});
            V v_mx = (v_side ? (v_W * V(0.3)) : (v_W / V(2)));
            V v_txt = v_clean({v_cut[L"text"_k]});
            V v_rom = v_romaOf({v_txt});
            V v_vals = list({});
            V v_seen = collection(V{});
            V v_add = formula([=](Arguments args159) mutable -> V {
                V v_r = args159[0];
                V v_v = args159[1];
                (v_v = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_v)).invoke(L"trim"_k));
                if(([&](V t)->V{return bool(t) ? V(!v_seen.invoke(L"has"_k, {v_v})) : t;})(v_v)){
                    v_seen.invoke(L"add"_k, {v_v});
                    v_vals.invoke(L"push"_k, {list({v_r, v_v})});
                }
                return {};
            });
            V v_line = ([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k]);
            v_add({L"詞"_v, v_line});
            root[L"chunkText"_k]({v_line}).invoke(L"forEach"_k, {formula([&](Arguments args160) mutable -> V {
                V v_c = args160[0];
                V v_i = args160[1];
                return v_add({(V(v_i == V(0)) ? L"語"_v : L""_v), v_c});
            })});
            ([&](V t)->V{return bool(t) ? t : list({});})(root[L"segments"_k]({v_line})).invoke(L"forEach"_k, {formula([&](Arguments args161) mutable -> V {
                V v_g = args161[0];
                if(V(root[L"glyphCount"_k]({v_g}) >= V(2))){
                    v_add({L""_v, v_g});
                }
                return {};
            })});
            if(v_rom){
                v_add({L"READING"_v, v_rom});
            }
            if(v_cut[L"note"_k]){
                v_add({L"NOTE"_v, v_cut[L"note"_k]});
            }
            v_add({L"LINE"_v, string(((v_cut[L"line"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v})});
            v_add({L"TIME"_v, root[L"fmtTime"_k]({v_cut[L"start"_k]})});
            V v_fs = root[L"clamp"_k]({(v_M * V(0.026)), V(14), V(36)});
            V v_rowH = (v_fs * V(2.3));
            V v_block = ((v_vals[L"length"_k] * v_rowH) + (v_rowH * V(2)));
            V v_scroll = (((v_env[L"ltb"_k] + v_Pm[L"off"_k]) * v_Pm[L"speed"_k]) * v_H);
            V v_a0 = (v_inE({v_env, V(0.6)}) * v_outK({v_env}));
            V v_cx = (v_side ? (v_W * V(0.74)) : (v_W / V(2)));
            V v_bandH = (v_side ? V(0) : ((((v_size * v_mt.invoke(L"split"_k, {L"\n"_v})[L"length"_k]) * V(1.25)) / V(2)) + (v_fs * V(2.2))));
            V v_lw = maximum({V(1), (v_M * V(0.0012))});
            for(V v_y = (((v_H * V(1.05)) - (v_scroll % v_block)) - (v_block * V(std::ceil((((v_H * V(1.1)) / v_block)).number())))), v_rep = V(0); ([&](V t)->V{return bool(t) ? V(v_rep < V(12)) : t;})(V(v_y < (v_H * V(1.05)))); ((v_y += v_block), (v_rep++))){
                verifyBudget();
                v_vals.invoke(L"forEach"_k, {formula([&](Arguments args162) mutable -> V {
                    V item163 = args162[0];
                    V v_r = item163[0u];
                    V v_v = item163[1u];
                    V v_i = args162[1];
                    V v_yy = (v_y + (v_i * v_rowH));
                    if(([&](V t)->V{return bool(t) ? t : V(v_yy > (v_H + v_rowH));})(V(v_yy < (-v_rowH)))){
                        return V{};
                    }
                    V v_edge = (root[L"smooth"_k]({(v_H * V(0.02)), (v_H * V(0.14)), v_yy}) * root[L"smooth"_k]({(v_H * V(0.98)), (v_H * V(0.86)), v_yy}));
                    V v_band = (v_side ? V(1) : root[L"smooth"_k]({v_bandH, (v_bandH + (v_fs * V(2))), V(std::abs(((v_yy - (v_H / V(2)))).number()))}));
                    V v_a = ((v_a0 * v_edge) * v_band);
                    if(V(v_a < V(0.01))){
                        return V{};
                    }
                    if(V(v_variant == L"single"_v)){
                        if(v_r){
                            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_r}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_fs * V(0.62))}, {L"track"_k, V(0.3)}, {L"x"_k, v_cx}, {L"y"_k, (v_yy - (v_fs * V(0.95)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_a * V(0.8))}, {L"ghost"_k, V(false)}})});
                        }
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_v}, {L"font"_k, v_Pm[L"fc"_k]}, {L"size"_k, v_fs}, {L"track"_k, V(0.12)}, {L"x"_k, v_cx}, {L"y"_k, v_yy}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * V(0.85))}, {L"ghost"_k, V(false)}})});
                    }else{
                        V v_g = (v_fs * V(0.9));
                        if(v_r){
                            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_r}, {L"font"_k, (regex(L"[A-Z]", L"").invoke(L"test"_k, {v_r}) ? v_monoF({v_env}) : v_Pm[L"fc"_k])}, {L"size"_k, (v_fs * V(0.72))}, {L"track"_k, V(0.25)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_cx - v_g)}, {L"y"_k, v_yy}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_a * V(0.85))}, {L"ghost"_k, V(false)}})});
                        }
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_v}, {L"font"_k, v_Pm[L"fc"_k]}, {L"size"_k, v_fs}, {L"track"_k, V(0.1)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_cx + v_g)}, {L"y"_k, v_yy}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * V(0.85))}, {L"ghost"_k, V(false)}})});
                    }
                    return {};
                })});
            }
            if(v_side){
                v_env.invoke(L"line"_k, {list({list({(v_W * V(0.52)), (v_H * V(0.2))}), list({(v_W * V(0.52)), ((v_H * V(0.2)) + ((v_H * V(0.6)) * v_inE({v_env, V(0.8)})))})}), v_sc[L"sub"_k], v_lw, (V(0.5) * v_outK({v_env})), V(false)});
            }
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_mx}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.06)}, {L"lead"_k, V(1.2)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"zoomRepeat"_v, record({
        {L"name"_k, L"連続拡大"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"emph"_k, V(1.5)},
        {L"busy"_k, V(true)},
        {L"fits"_k, formula([=](Arguments args164) mutable -> V {
            V v_n = args164[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args165) mutable -> V {
            V v_rng = args165[0];
            V v_cut = args165[1];
            V v_st = args165[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"alt"_v, L"alt"_v, L"outline"_v, L"fill"_v})})}, {L"twist"_k, (v_rng.invoke(L"chance"_k, {V(0.35)}) ? ([&]()->V{V before70900=v_rng.invoke(L"range"_k, {V(3), V(7)});return before70900 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}()) : V(0))}, {L"q"_k, v_rng.invoke(L"range"_k, {V(1.38), V(1.6)})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.35), V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args166) mutable -> V {
            V v_env = args166[0];
            V item167 = v_env;
            V v_W = item167[L"W"_k];
            V v_H = item167[L"H"_k];
            V v_sc = item167[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_M = minimum({v_W, v_H});
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(9), V(5)});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.64)), (v_H * V(0.3)), record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}})}), (v_H * V(0.2))});
            V v_mm = root[L"measure"_k]({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}})});
            V v_q = v_Pm[L"q"_k];
            V v_Lmax = (V(std::log(((maximum({(v_W / v_mm[L"w"_k]), (v_H / v_mm[L"h"_k])}) * V(2.6))).number())) / V(std::log((v_q).number())));
            V v_e = v_inE({v_env, V(0.5)});
            V v_out = v_outK({v_env});
            V v_ph0 = (((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) * v_Pm[L"dir"_k]) + (((V(1) - v_e) * V(1.5)) * v_Pm[L"dir"_k]));
            V v_ph = (((v_ph0 % V(1)) + V(1)) % V(1));
            V v_base = V(std::floor((v_ph0).number()));
            V v_K = minimum({V(9), (V(std::ceil((v_Lmax).number())) + V(1))});
            for(V v_k = v_K; V(v_k >= V(0)); (v_k--)){
                verifyBudget();
                V v_L = (v_k + v_ph);
                if(([&](V t)->V{return bool(t) ? t : V(v_L > v_Lmax);})(V(v_L < V(0.3)))){
                    continue;
                }
                V v_fs = (v_size * V(std::pow((v_q).number(), (v_L).number())));
                V v_a = ((((root[L"smooth"_k]({V(0.3), V(0.95), v_L}) * (V(1) - root[L"smooth"_k]({(v_Lmax * V(0.35)), v_Lmax, v_L}))) * v_e) * v_out) * V(0.7));
                if(V(v_a < V(0.02))){
                    continue;
                }
                V v_idx = (v_k - v_base);
                V v_outline = ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V((((v_idx % V(2)) + V(2)) % V(2)) == V(0)) : t;})(V(v_Pm[L"style"_k] == L"alt"_v));})(V(v_Pm[L"style"_k] == L"outline"_v));
                V v_it = record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_fs}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"rot"_k, (v_Pm[L"twist"_k] * v_L)}, {L"ghost"_k, V(false)}});
                if(v_outline){
                    assign({v_it, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.2), (v_fs * V(0.01))})}, {L"strokeColor"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_a * V(0.75))}})});
                }else{
                    assign({v_it, record({{L"color"_k, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"sub"_k], V(0.16)})}, {L"alpha"_k, v_a}})});
                }
                v_env.invoke(L"draw"_k, {v_it});
            }
            root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"fill"_k, V(false)}, {L"stroke"_k, (v_size * V(0.2))}, {L"strokeColor"_k, v_sc[L"bg"_k]}, {L"ghost"_k, V(false)}, {L"plain"_k, V(true)}})});
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"splitHalves"_v, record({
        {L"name"_k, L"上下割り"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"emph"_k, V(1.2)},
        {L"fits"_k, formula([=](Arguments args168) mutable -> V {
            V v_n = args168[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.8)}, {L"slice"_k, V(0.3)}, {L"wipe"_k, V(0.6)}})},
        {L"plan"_k, formula([=](Arguments args169) mutable -> V {
            V v_rng = args169[0];
            V v_cut = args169[1];
            V v_st = args169[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"slide"_v, L"slide"_v, L"shear"_v, L"duo"_v})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"line"_k, v_rng.invoke(L"pick"_k, {list({L"full"_v, L"short"_v})})}, {L"gap"_k, v_rng.invoke(L"pick"_k, {list({V(0.07), V(0.1), V(0.13)})})}});
        })},
        {L"render"_k, formula([=](Arguments args170) mutable -> V {
            V v_env = args170[0];
            V item171 = v_env;
            V v_W = item171[L"W"_k];
            V v_H = item171[L"H"_k];
            V v_sc = item171[L"sc"_k];
            V v_ctx = item171[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(11), V(5)});
            V v_lines = v_mt.invoke(L"split"_k, {L"\n"_v});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.84)), (v_H * V(0.5)), record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.3)}})}), (v_H * V(0.24))});
            V v_lead = ((v_size * V(1.3)) + (v_Pm[L"gap"_k] * v_size));
            V v_D = (v_W * V(0.32));
            V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.04)) / V(0.7))})});
            V v_ex = v_E[L"inExpo"_k]({v_env[L"pOut"_k]});
            V v_lw = maximum({V(1.5), (v_size * V(0.016))});
            V v_bb = V(nullptr);
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args172) mutable -> V {
                V v_ln = args172[0];
                V v_li = args172[1];
                V v_y = ((v_H / V(2)) + ((v_li - ((v_lines[L"length"_k] - V(1)) / V(2))) * v_lead));
                V v_m = root[L"measure"_k]({record({{L"text"_k, v_ln}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.04)}})});
                V v_dirL = (v_Pm[L"dir"_k] * ((v_li % V(2)) ? (-V(1)) : V(1)));
                V v_off = (((v_D * (V(1) - v_e)) + (V(v_Pm[L"variant"_k] == L"shear"_v) ? (((v_size * V(0.14)) * v_e) * (V(1) + (V(0.25) * V(std::sin(((v_env[L"ltb"_k] * V(1.7))).number()))))) : V(0))) + ((v_W * V(0.4)) * v_ex));
                V v_g = ((v_Pm[L"gap"_k] * v_size) / V(2));
                list({V(0), V(1)}).invoke(L"forEach"_k, {formula([&](Arguments args173) mutable -> V {
                    V v_h = args173[0];
                    V v_dx = (((v_h ? (-V(1)) : V(1)) * v_off) * v_dirL);
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    if(V(v_h == V(0))){
                        v_ctx.invoke(L"rect"_k, {(-v_W), ((v_y - (v_size * V(2))) - v_g), (v_W * V(3)), (v_size * V(2))});
                    }else{
                        v_ctx.invoke(L"rect"_k, {(-v_W), (v_y + v_g), (v_W * V(3)), (v_size * V(2))});
                    }
                    v_ctx.invoke(L"clip"_k);
                    V v_it = record({{L"text"_k, v_ln}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + v_dx)}, {L"y"_k, (v_y + (v_h ? v_g : (-v_g)))}, {L"track"_k, V(0.04)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, ((v_li * V(2)) + v_h)}});
                    if(([&](V t)->V{return bool(t) ? v_h : t;})(V(v_Pm[L"variant"_k] == L"duo"_v))){
                        assign({v_it, record({{L"color"_k, v_sc[L"accent"_k]}})});
                    }
                    V v_r = root[L"mainDraw"_k]({v_env, v_it});
                    v_ctx.invoke(L"restore"_k);
                    if(v_r){
                        (v_bb = v_U({v_bb, v_r}));
                    }
                    return {};
                })});
                V v_le = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.6))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                if(V(v_le > V(0))){
                    V v_half = (V(v_Pm[L"line"_k] == L"full"_v) ? (v_W * V(0.5)) : ((v_m[L"w"_k] / V(2)) + (v_size * V(0.7))));
                    v_env.invoke(L"line"_k, {list({list({((v_W / V(2)) - (v_half * v_le)), v_y}), list({((v_W / V(2)) + (v_half * v_le)), v_y})}), v_sc[L"accent"_k], v_lw, V(1), V(true)});
                    if(V(v_Pm[L"line"_k] == L"short"_v)){
                        v_env.invoke(L"circle"_k, {((v_W / V(2)) - (v_half * v_le)), v_y, (v_lw * V(1.6)), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(false)});
                        v_env.invoke(L"circle"_k, {((v_W / V(2)) + (v_half * v_le)), v_y, (v_lw * V(1.6)), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(false)});
                    }
                }
                return {};
            })});
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"columnsBig"_v, record({
        {L"name"_k, L"大小縦組"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"portrait"_k, V(1.4)},
        {L"fits"_k, formula([=](Arguments args174) mutable -> V {
            V v_n = args174[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(10)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args175) mutable -> V {
            V v_rng = args175[0];
            V v_cut = args175[1];
            V v_st = args175[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fs"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"left"_v, L"left"_v, L"right"_v})})}, {L"rule"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"bar"_v, L"dot"_v, L"none"_v})})}, {L"off"_k, v_rng.invoke(L"range"_k, {(-V(0.05)), V(0.05)})}});
        })},
        {L"render"_k, formula([=](Arguments args176) mutable -> V {
            V v_env = args176[0];
            V item177 = v_env;
            V v_W = item177[L"W"_k];
            V v_H = item177[L"H"_k];
            V v_sc = item177[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s\\u3000]+", L"g"), L" "_v});
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_size = minimum({root[L"fitSize"_k]({v_txt, v_Pm[L"font"_k], (v_port ? (v_W * V(0.44)) : (v_W * V(0.3))), (v_H * V(0.84)), record({{L"vertical"_k, V(true)}, {L"track"_k, V(0.02)}})}), (v_H * V(0.42))});
            V v_colH = root[L"measure"_k]({record({{L"text"_k, v_txt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"vertical"_k, V(true)}, {L"track"_k, V(0.02)}})})[L"h"_k];
            V v_left = V(v_Pm[L"side"_k] == L"left"_v);
            V v_hx = ((v_W * (v_port ? (v_left ? V(0.62) : V(0.38)) : (v_left ? V(0.58) : V(0.4)))) + (v_Pm[L"off"_k] * v_W));
            V v_top = ((v_H / V(2)) - (v_colH / V(2)));
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_txt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_hx}, {L"y"_k, (v_H / V(2))}, {L"vertical"_k, V(true)}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}})});
            V v_fs = root[L"clamp"_k]({(v_M * V(0.031)), V(14), V(44)});
            V v_perCol = maximum({V(4), V(std::floor((((v_colH * V(0.92)) / (v_fs * V(1.08)))).number()))});
            V v_line = string(([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_lineT = v_splitL({v_line, v_perCol});
            V v_rom = v_romaOf({v_txt});
            V v_sub2 = (v_rom ? v_rom : (v_cut[L"note"_k] ? string(v_cut[L"note"_k]) : (L"No."_v + string(string(((v_cut[L"line"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v})) + L" "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]})))));
            V v_sgn = (v_left ? (-V(1)) : V(1));
            V v_gap = ((v_size * V(0.5)) + (v_fs * V(1.9)));
            V v_x1 = (v_hx + (v_sgn * v_gap));
            V v_nL = v_lineT.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_x2 = (v_x1 + (v_sgn * (((v_nL * v_fs) * V(1.7)) + (v_fs * V(0.6)))));
            V v_reveal = formula([=](Arguments args178) mutable -> V {
                V v_t0 = args178[0];
                V v_cnt = args178[1];
                V v_k = V(std::floor(((root[L"clamp"_k]({((v_lt - v_t0) / V(0.7))}) * (v_cnt + V(0.99)))).number()));
                return formula([=](Arguments args179) mutable -> V {
                    V v_i = args179[0];
                    return (V(v_i >= v_k) ? record({{L"hide"_k, V(true)}}) : V(nullptr));
                });
            });
            V v_out = v_outK({v_env});
            V v_c1 = root[L"glyphCount"_k]({v_lineT});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_lineT}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_fs}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.7)}, {L"track"_k, V(0.06)}, {L"x"_k, (v_x1 + (((v_sgn * (v_nL - V(1))) * v_fs) * V(0.85)))}, {L"y"_k, v_top}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (V(0.9) * v_out)}, {L"ghost"_k, V(false)}, {L"charFn"_k, v_reveal({V(0.18), v_c1})}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_sub2}, {L"font"_k, (v_rom ? v_monoF({v_env}) : v_Pm[L"fs"_k])}, {L"size"_k, (v_fs * V(0.72))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.18)}, {L"x"_k, v_x2}, {L"y"_k, v_top}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (V(0.9) * v_out)}, {L"ghost"_k, V(false)}, {L"charFn"_k, v_reveal({V(0.35), (root[L"glyphCount"_k]({v_sub2}) + V(2))})}})});
            V v_lw = maximum({V(1), (v_M * V(0.0014))});
            if(v_Pm[L"rule"_k]){
                V v_rx = (v_hx + (v_sgn * ((v_size * V(0.5)) + (v_fs * V(0.85)))));
                v_env.invoke(L"line"_k, {list({list({v_rx, v_top}), list({v_rx, (v_top + (v_colH * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.1)) / V(0.6))})})))})}), v_sc[L"sub"_k], v_lw, (V(0.7) * v_out), V(false)});
            }
            if(V(v_Pm[L"mark"_k] != L"none"_v)){
                V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_lt - V(0.15)) / V(0.3))}), V(2)}) * v_out);
                if(V(v_Pm[L"mark"_k] == L"bar"_v)){
                    v_env.invoke(L"rect"_k, {(v_hx - (v_size * V(0.5))), (v_top - (v_size * V(0.28))), (v_size * v_q), maximum({V(3), (v_size * V(0.06))}), v_sc[L"accent"_k], V(1), V(true)});
                }else{
                    v_env.invoke(L"circle"_k, {(v_hx + (((v_size * V(0.5)) + (v_fs * V(0.85))) * v_sgn)), (v_top - (v_fs * V(0.9))), ((v_fs * V(0.28)) * v_q), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(true)});
                }
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"circleWords"_v, record({
        {L"name"_k, L"同心円"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args180) mutable -> V {
            V v_n = args180[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args181) mutable -> V {
            V v_rng = args181[0];
            V v_cut = args181[1];
            V v_st = args181[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fr"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v})})})}, {L"rings"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(3), V(3)})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(7), V(13)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"ticks"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"guides"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args182) mutable -> V {
            V v_env = args182[0];
            V item183 = v_env;
            V v_W = item183[L"W"_k];
            V v_H = item183[L"H"_k];
            V v_sc = item183[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_Rmax = (minimum({v_W, v_H}) * V(0.46));
            V v_gapR = (v_M * V(0.072));
            V v_R0 = (v_Rmax - (v_gapR * (v_Pm[L"rings"_k] - V(1))));
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s\\u3000]+", L"g"), L" "_v});
            V v_n = root[L"glyphCount"_k]({v_txt});
            V v_mt = (V(v_n <= V(4)) ? v_txt : v_splitL({v_txt, V(std::ceil(((v_n / V(std::ceil(((v_n / V(5))).number())))).number()))}));
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_R0 * V(1.45)), (v_R0 * V(1.05)), record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}})}), (v_R0 * V(0.55))});
            V v_rom = v_romaOf({v_txt});
            V v_units = list({(string(([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k) + L"　✦　"_v), (([&](V t)->V{return bool(t) ? t : v_txt;})(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? t : list({});})(v_cut[L"words"_k]).invoke(L"join"_k, {L" / "_v});})(v_rom)) + L"  —  "_v), (v_clean({v_txt}) + L"・"_v)});
            V v_out = v_outK({v_env});
            V v_lw = maximum({V(1), (v_M * V(0.0014))});
            for(V v_k = V(0); V(v_k < v_Pm[L"rings"_k]); (v_k++)){
                verifyBudget();
                V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - (v_k * V(0.08))) / V(0.7))})});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_R = ((v_R0 + (v_k * v_gapR)) * (V(0.9) + (V(0.1) * v_e)));
                V v_f = root[L"clamp"_k]({((v_gapR * V(0.46)) * (V(v_k == V(1)) ? V(0.8) : V(1))), V(10), V(52)});
                V v_font = (([&](V t)->V{return bool(t) ? v_rom : t;})(V(v_k == V(1))) ? v_monoF({v_env}) : v_Pm[L"fr"_k]);
                V v_unit = flatten({v_units[(v_k % v_units[L"length"_k])]});
                V v_uAdv = V(0);
                V sourceentry184 = v_unit;
                for(V entry184 : sourceentry184.each()){
                    verifyBudget();
                    V v_ch = entry184;
                    (v_uAdv += ((root[L"metrics"_k].invoke(L"adv"_k, {v_font, v_ch}) * v_f) * V(1.08)));
                }
                V v_reps = maximum({V(1), minimum({V(12), round(((root[L"TAU"_k] * v_R) / maximum({V(1), v_uAdv})))})});
                V v_chars = list({});
                for(V v_r = V(0); V(v_r < v_reps); (v_r++)){
                    verifyBudget();
                    v_chars.call(L"push"_k, flatten({v_unit}).items());
                }
                if(V(v_chars[L"length"_k] > V(160))){
                    (v_chars.setSize(unsigned((V(160)).integer())), V{});
                }
                V v_tot = v_chars.invoke(L"reduce"_k, {formula([&](Arguments args185) mutable -> V {
                    V v_a = args185[0];
                    V v_ch = args185[1];
                    return (v_a + ((root[L"metrics"_k].invoke(L"adv"_k, {v_font, v_ch}) * v_f) * V(1.08)));
                }), V(0)});
                V v_kk = ((root[L"TAU"_k] * v_R) / maximum({V(1), v_tot}));
                V v_a0 = (((((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) * ((v_k % V(2)) ? (-V(1)) : V(1))) * v_Pm[L"dir"_k]) + (root[L"r"_k]({v_s, v_k, V(3)}) * V(360))) * root[L"DEG"_k]);
                V v_acc = V(0);
                V v_pos = v_chars.invoke(L"map"_k, {formula([&](Arguments args186) mutable -> V {
                    V v_ch = args186[0];
                    V v_ad = (((root[L"metrics"_k].invoke(L"adv"_k, {v_font, v_ch}) * v_f) * V(1.08)) * v_kk);
                    V v_a = (v_a0 + ((v_acc + (v_ad / V(2))) / v_R));
                    (v_acc += v_ad);
                    return v_a;
                })});
                V v_col = (V(v_k == V(0)) ? v_sc[L"fg"_k] : v_sc[L"sub"_k]);
                v_pathText({v_env, v_chars, v_font, v_f, formula([=](Arguments args187) mutable -> V {
                    V v_i = args187[0];
                    V v_a = v_pos[v_i];
                    return record({{L"x"_k, (v_cx + (V(std::sin((v_a).number())) * v_R))}, {L"y"_k, (v_cy - (V(std::cos((v_a).number())) * v_R))}, {L"rot"_k, (v_a / root[L"DEG"_k])}, {L"a"_k, ((V(0.9) * v_e) * v_out)}, {L"color"_k, (V(v_chars[v_i] == L"✦"_v) ? v_sc[L"accent"_k] : v_col)}});
                })});
                if(v_Pm[L"guides"_k]){
                    v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R + (v_gapR * V(0.5))), V(nullptr), v_sc[L"sub"_k], v_lw, ((V(0.35) * v_e) * v_out), V(false)});
                }
                if(([&](V t)->V{return bool(t) ? v_Pm[L"guides"_k] : t;})(V(v_k == V(0)))){
                    v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R - (v_gapR * V(0.5))), V(nullptr), v_sc[L"sub"_k], v_lw, ((V(0.35) * v_e) * v_out), V(false)});
                }
            }
            if(v_Pm[L"ticks"_k]){
                V v_Rt = ((v_R0 + ((v_Pm[L"rings"_k] - V(1)) * v_gapR)) + (v_gapR * V(0.5)));
                V v_e = (v_inE({v_env, V(0.9)}) * v_out);
                V v_m = V(72);
                for(V v_i = V(0); V(v_i < v_m); (v_i++)){
                    verifyBudget();
                    if(V((v_i / v_m) > v_e)){
                        break;
                    }
                    V v_a = ((((v_i / v_m) * V(360)) - (((v_env[L"ltb"_k] * v_Pm[L"speed"_k]) * V(0.5)) * v_Pm[L"dir"_k])) * root[L"DEG"_k]);
                    V v_L = (V((v_i % V(6)) == V(0)) ? (v_gapR * V(0.3)) : (v_gapR * V(0.14)));
                    v_env.invoke(L"line"_k, {list({list({(v_cx + (V(std::sin((v_a).number())) * v_Rt)), (v_cy - (V(std::cos((v_a).number())) * v_Rt))}), list({(v_cx + (V(std::sin((v_a).number())) * (v_Rt + v_L))), (v_cy - (V(std::cos((v_a).number())) * (v_Rt + v_L)))})}), (V((v_i % V(18)) == V(0)) ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), v_lw, V(0.6), V(false)});
                }
            }
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    }), v_P});
    V v__dm = cache();
    V v__dmGrid = cache();
    auto* state_v__dmCv_1 = pool->make(V{});
    (*state_v__dmCv_1) = V(nullptr);
    V v_dotTile = formula([=](Arguments args188) mutable -> V {
        V v_col = args188[0];
        V v_shape = args188[1];
        V v_key = ((v_col + L"|"_v) + v_shape);
        V v_t = v__dmGrid.invoke(L"get"_k, {v_key});
        if(v_t){
            return v_t;
        }
        V v_T = V(64);
        V v_cv = makeCanvas();
        (v_cv.at(L"width"_k) = (v_cv.at(L"height"_k) = v_T));
        V v_x = v_cv.invoke(L"getContext"_k, {L"2d"_v});
        (v_x.at(L"fillStyle"_k) = v_col);
        v_x.invoke(L"beginPath"_k);
        V v_rr = (v_T * (V(v_shape == L"round"_v) ? V(0.38) : V(0.4)));
        if(V(v_shape == L"round"_v)){
            v_x.invoke(L"arc"_k, {(v_T / V(2)), (v_T / V(2)), v_rr, V(0), root[L"TAU"_k]});
        }else{
            v_x.invoke(L"rect"_k, {((v_T / V(2)) - v_rr), ((v_T / V(2)) - v_rr), (v_rr * V(2)), (v_rr * V(2))});
        }
        v_x.invoke(L"fill"_k);
        if(V(v__dmGrid[L"size"_k] > V(24))){
            v__dmGrid.invoke(L"clear"_k);
        }
        (v_t = record({{L"cv"_k, v_cv}, {L"T"_k, v_T}}));
        v__dmGrid.invoke(L"set"_k, {v_key, v_t});
        return v_t;
    });
    V v_dotSample = formula([=](Arguments args189) mutable -> V {
        V v_mt = args189[0];
        V v_font = args189[1];
        V v_D = args189[2];
        V v_lead = args189[3];
        V v_key = ((((((v_mt + L"|"_v) + v_font) + L"|"_v) + v_D) + L"|"_v) + v_lead);
        V v_r = v__dm.invoke(L"get"_k, {v_key});
        if(v_r){
            return v_r;
        }
        V v_SS = V(4);
        V v_fpx = ((v_D * v_SS) * V(0.94));
        V v_lay = root[L"layoutText"_k]({record({{L"text"_k, v_mt}, {L"font"_k, v_font}, {L"size"_k, v_fpx}, {L"lead"_k, v_lead}})});
        V v_cols = (V(std::ceil(((v_lay[L"W"_k] / v_SS)).number())) + V(2));
        V v_rows = (V(std::ceil(((v_lay[L"H"_k] / v_SS)).number())) + V(2));
        V v_cw = (v_cols * v_SS);
        V v_ch = (v_rows * v_SS);
        if(V(!(*state_v__dmCv_1))){
            ((*state_v__dmCv_1) = makeCanvas());
        }
        V v_cv = (*state_v__dmCv_1);
        (v_cv.at(L"width"_k) = v_cw);
        (v_cv.at(L"height"_k) = v_ch);
        V v_x = v_cv.invoke(L"getContext"_k, {L"2d"_v, record({{L"willReadFrequently"_k, V(true)}})});
        v_x.invoke(L"clearRect"_k, {V(0), V(0), v_cw, v_ch});
        (v_x.at(L"font"_k) = root[L"fontCSS"_k]({v_font, v_fpx}));
        (v_x.at(L"textAlign"_k) = L"center"_v);
        (v_x.at(L"textBaseline"_k) = L"middle"_v);
        (v_x.at(L"fillStyle"_k) = L"#fff"_v);
        V sourceentry190 = v_lay;
        for(V entry190 : sourceentry190.each()){
            verifyBudget();
            V v_g = entry190;
            if(([&](V t)->V{return bool(t) ? V(v_g[L"ch"_k] != L"　"_v) : t;})(V(v_g[L"ch"_k] != L" "_v))){
                v_x.invoke(L"fillText"_k, {v_g[L"ch"_k], ((v_cw / V(2)) + v_g[L"x"_k]), ((v_ch / V(2)) + v_g[L"y"_k])});
            }
        }
        V v_id = v_x.invoke(L"getImageData"_k, {V(0), V(0), v_cw, v_ch})[L"data"_k];
        V v_lit = list({});
        for(V v_r0 = V(0); V(v_r0 < v_rows); (v_r0++)){
            verifyBudget();
            for(V v_c0 = V(0); V(v_c0 < v_cols); (v_c0++)){
                verifyBudget();
                V v_a = V(0);
                for(V v_yy = V(0); V(v_yy < v_SS); (v_yy++)){
                    verifyBudget();
                    for(V v_xx = V(0); V(v_xx < v_SS); (v_xx++)){
                        verifyBudget();
                        (v_a += v_id[(((((((v_r0 * v_SS) + v_yy) * v_cw) + (v_c0 * v_SS)) + v_xx) * V(4)) + V(3))]);
                    }
                }
                if(V((v_a / ((v_SS * v_SS) * V(255))) > V(0.38))){
                    v_lit.invoke(L"push"_k, {v_c0, v_r0});
                }
            }
        }
        (v_r = record({{L"cols"_k, v_cols}, {L"rows"_k, v_rows}, {L"lit"_k, v_lit}, {L"fscale"_k, (V(0.94) * v_D)}, {L"D"_k, v_D}}));
        if(V(v__dm[L"size"_k] > V(40))){
            v__dm.invoke(L"clear"_k);
        }
        v__dm.invoke(L"set"_k, {v_key, v_r});
        return v_r;
    });
    root[L"register"_k]({L"layout"_v, L"dotMatrix"_v, record({
        {L"name"_k, L"ドット表示"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"treat"_k, V(false)},
        {L"fits"_k, formula([=](Arguments args191) mutable -> V {
            V v_n = args191[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2.5)}, {L"flicker"_k, V(1.6)}, {L"scramble"_k, V(0.2)}, {L"assemble"_k, V(0.2)}, {L"type"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args192) mutable -> V {
            V v_rng = args192[0];
            V v_cut = args192[1];
            V v_st = args192[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {list({L"dot"_v, L"gothic_black"_v, L"dot"_v})})}, {L"reveal"_k, v_rng.invoke(L"pick"_k, {list({L"sweep"_v, L"sweep"_v, L"scroll"_v, L"random"_v})})}, {L"panel"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"fg"_v})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"round"_v, L"round"_v, L"square"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args193) mutable -> V {
            V v_env = args193[0];
            V item194 = v_env;
            V v_W = item194[L"W"_k];
            V v_H = item194[L"H"_k];
            V v_sc = item194[L"sc"_k];
            V v_ctx = item194[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(8), V(4)});
            V v_lines = v_mt.invoke(L"split"_k, {L"\n"_v});
            V v_maxL = maximum(flatten({v_lines.invoke(L"map"_k, {formula([&](Arguments args195) mutable -> V {
                V v_l = args195[0];
                return ([&](V t)->V{return bool(t) ? t : V(1);})(root[L"glyphCount"_k]({v_l}));
            })})}).items());
            V v_D = root[L"clamp"_k]({V(std::floor((((v_W * V(0.86)) / ((v_maxL * v_M) * V(0.011)))).number())), V(10), V(16)});
            V v_lead = V(1.3);
            V v_smp = v_dotSample({v_mt, v_Pm[L"font"_k], v_D, v_lead});
            V v_p = minimum({((v_W * V(0.88)) / v_smp[L"cols"_k]), ((v_H * V(0.62)) / v_smp[L"rows"_k])});
            V v_gw = (v_smp[L"cols"_k] * v_p);
            V v_gh = (v_smp[L"rows"_k] * v_p);
            V v_gx = ((v_W / V(2)) - (v_gw / V(2)));
            V v_gy = ((v_H / V(2)) - (v_gh / V(2)));
            V v_dark = V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.45));
            V v_panel = (v_Pm[L"panel"_k] ? (v_dark ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.05)}) : (V(root[L"lum"_k]({v_sc[L"fg"_k]}) < root[L"lum"_k]({v_sc[L"ink"_k]})) ? v_sc[L"fg"_k] : v_sc[L"ink"_k])) : v_sc[L"bg"_k]);
            V v_litC = ([&](V t)->V{return bool(t) ? t : v_onCol({v_sc, v_panel});})(list({(V(v_Pm[L"col"_k] == L"accent"_v) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), v_sc[L"accent"_k], v_sc[L"fg"_k], v_sc[L"accent2"_k], v_sc[L"bg"_k]}).invoke(L"find"_k, {formula([&](Arguments args196) mutable -> V {
                V v_c = args196[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_panel}) >= V(2.5)) : t;})(v_c);
            })}));
            V v_offC = root[L"mix"_k]({v_panel, v_litC, V(0.13)});
            V v_out = v_outK({v_env});
            V v_inA = v_inE({v_env, V(0.3)});
            V v_rr = (v_p * (V(v_Pm[L"shape"_k] == L"round"_v) ? V(0.38) : V(0.4)));
            V v_dot = formula([=](Arguments args197) mutable -> V {
                V v_x = args197[0];
                V v_y = args197[1];
                if(V(v_Pm[L"shape"_k] == L"round"_v)){
                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_rr), v_y});
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, v_rr, V(0), root[L"TAU"_k]});
                }else{
                    v_ctx.invoke(L"rect"_k, {(v_x - v_rr), (v_y - v_rr), (v_rr * V(2)), (v_rr * V(2))});
                }
                return {};
            });
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V(nullptr);
            }
            if(V(v_out > V(0))){
                if(v_Pm[L"panel"_k]){
                    V v_pd = (v_p * V(1.2));
                    v_env.invoke(L"rrect"_k, {(v_gx - v_pd), (v_gy - v_pd), (v_gw + (v_pd * V(2))), (v_gh + (v_pd * V(2))), (v_p * V(1.2)), v_panel, (v_inA * v_out), V(false), root[L"mix"_k]({v_panel, v_litC, V(0.3)}), maximum({V(1), (v_p * V(0.12))})});
                }
                V v_tile = v_dotTile({v_offC, v_Pm[L"shape"_k]});
                V v_fr = root[L"clamp"_k]({(v_lt / V(0.3))});
                if(V(v_fr > V(0))){
                    V v_pat = v_ctx.invoke(L"createPattern"_k, {v_tile[L"cv"_k], L"repeat"_v});
                    V v_ok = V(true);
                    try{
                        v_pat.invoke(L"setTransform"_k, {makeMatrix(V{}).invoke(L"translate"_k, {v_gx, v_gy}).invoke(L"scale"_k, {(v_p / v_tile[L"T"_k])})});
                    }catch(const std::exception&){
                        (v_ok = V(false));
                    }
                    if(v_ok){
                        v_ctx.invoke(L"save"_k);
                        (v_ctx.at(L"globalAlpha"_k) = (v_inA * v_out));
                        (v_ctx.at(L"fillStyle"_k) = v_pat);
                        v_ctx.invoke(L"fillRect"_k, {v_gx, v_gy, (v_gw * v_fr), v_gh});
                        v_ctx.invoke(L"restore"_k);
                    }
                }
            }
            V v_T = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.3)), V(0.25), V(0.7)});
            V v_t0 = V(0.12);
            V v_u = root[L"clamp"_k]({((v_lt - v_t0) / v_T)});
            V v_shift = V(0);
            if(V(v_Pm[L"reveal"_k] == L"scroll"_v)){
                (v_shift = round(((V(1) - v_E[L"outCubic"_k]({v_u})) * v_smp[L"cols"_k])));
            }
            V v_front = (V(v_Pm[L"reveal"_k] == L"sweep"_v) ? ((v_u * (v_smp[L"cols"_k] + V(4))) - V(2)) : V(1000000000));
            V v_L = v_smp[L"lit"_k];
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            V v_any = V(false);
            for(V v_k = V(0); V(v_k < v_L[L"length"_k]); (v_k += V(2))){
                verifyBudget();
                V v_c = (v_L[v_k] + v_shift);
                V v_r = v_L[(v_k + V(1))];
                if(([&](V t)->V{return bool(t) ? t : V(v_c > v_front);})(V(v_c >= v_smp[L"cols"_k]))){
                    continue;
                }
                if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_s, v_L[v_k], v_r, V(7)}) > (v_u * V(1.05))) : t;})(V(v_Pm[L"reveal"_k] == L"random"_v))){
                    continue;
                }
                v_dot({(v_gx + ((v_c + V(0.5)) * v_p)), (v_gy + ((v_r + V(0.5)) * v_p))});
                (v_any = V(true));
            }
            if(V(!v_any)){
                v_ctx.invoke(L"rect"_k, {(-V(10)), (-V(10)), V(1), V(1)});
            }
            v_ctx.invoke(L"clip"_k);
            V v_fsz = (v_smp[L"fscale"_k] * v_p);
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_fsz}, {L"x"_k, ((v_W / V(2)) + (v_shift * v_p))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, v_lead}, {L"color"_k, v_litC}, {L"stroke"_k, (v_p * V(0.9))}, {L"strokeColor"_k, v_litC}, {L"strokeUnder"_k, V(true)}, {L"noHold"_k, V(true)}, {L"ghost"_k, V(false)}, {L"mi"_k, v_miAt({v_env, v_t0})}})});
            v_ctx.invoke(L"restore"_k);
            if(([&](V t)->V{return bool(t) ? V(v_u < V(1)) : t;})(([&](V t)->V{return bool(t) ? V(v_u > V(0)) : t;})(V(v_Pm[L"reveal"_k] == L"sweep"_v)))){
                V v_fc = V(std::floor((v_front).number()));
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = (V(0.9) * v_out));
                (v_ctx.at(L"fillStyle"_k) = v_sc[L"fg"_k]);
                v_ctx.invoke(L"beginPath"_k);
                for(V v_k = V(0); V(v_k < v_L[L"length"_k]); (v_k += V(2))){
                    verifyBudget();
                    if(V(v_L[v_k] == v_fc)){
                        v_dot({(v_gx + ((v_L[v_k] + V(0.5)) * v_p)), (v_gy + ((v_L[(v_k + V(1))] + V(0.5)) * v_p))});
                    }
                }
                v_ctx.invoke(L"fill"_k);
                v_ctx.invoke(L"restore"_k);
            }
            return (v_bb ? v_bbRect({v_gx, v_gy, (v_gx + v_gw), (v_gy + v_gh)}) : V(nullptr));
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"depthStack"_v, record({
        {L"name"_k, L"奥行き重ね"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"emph"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args198) mutable -> V {
            V v_n = args198[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args199) mutable -> V {
            V v_rng = args199[0];
            V v_cut = args199[1];
            V v_st = args199[2];
            V v_a = ([&]()->V{V before88512=v_rng.invoke(L"pick"_k, {list({(-V(150)), (-V(120)), (-V(60)), (-V(30)), V(30), V(60), V(120), V(150), (-V(90)), V(90)})});return before88512 + v_rng.invoke(L"range"_k, {(-V(12)), V(12)});}());
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"ang"_k, v_a}, {L"copies"_k, v_rng.invoke(L"int"_k, {V(5), V(8)})}, {L"dist"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.62)})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"outline"_v, L"dim"_v, L"lines"_v})})}, {L"sway"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args200) mutable -> V {
            V v_env = args200[0];
            V item201 = v_env;
            V v_W = item201[L"W"_k];
            V v_H = item201[L"H"_k];
            V v_sc = item201[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(9), V(5)});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.66)), (v_H * V(0.3)), record({{L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}})}), (v_H * V(0.2))});
            V v_a = (v_Pm[L"ang"_k] * root[L"DEG"_k]);
            V v_dx = V(std::cos((v_a).number()));
            V v_dy = V(std::sin((v_a).number()));
            V v_cx = ((v_W / V(2)) - ((v_dx * v_M) * V(0.05)));
            V v_cy = ((v_H / V(2)) - ((v_dy * v_M) * V(0.05)));
            V v_vx = (v_cx + ((v_dx * v_M) * v_Pm[L"dist"_k]));
            V v_vy = (v_cy + ((v_dy * v_M) * v_Pm[L"dist"_k]));
            if(v_Pm[L"sway"_k]){
                (v_vx += ((V(std::sin(((v_env[L"ltb"_k] * V(0.7))).number())) * v_M) * V(0.05)));
                (v_vy += ((V(std::cos(((v_env[L"ltb"_k] * V(0.55))).number())) * v_M) * V(0.035)));
            }
            V v_N = v_Pm[L"copies"_k];
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.7))})});
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            V v_depth = (v_e * v_out);
            V v_mm = root[L"measure"_k]({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}})});
            if(([&](V t)->V{return bool(t) ? V(v_depth > V(0.01)) : t;})(V(v_Pm[L"style"_k] == L"lines"_v))){
                V v_sN = (V(1) / (V(1) + ((v_N * V(0.26)) * v_depth)));
                V sourceentry202 = list({list({(-V(1)), (-V(1))}), list({V(1), (-V(1))}), list({V(1), V(1)}), list({(-V(1)), V(1)})});
                for(V entry202 : sourceentry202.each()){
                    verifyBudget();
                    V item203 = entry202;
                    V v_ox = item203[0u];
                    V v_oy = item203[1u];
                    V v_x0 = (v_cx + ((v_ox * v_mm[L"w"_k]) / V(2)));
                    V v_y0 = (v_cy + ((v_oy * v_mm[L"h"_k]) / V(2)));
                    V v_x1 = (root[L"lerp"_k]({v_cx, v_vx, (V(1) - v_sN)}) + (((v_ox * v_mm[L"w"_k]) / V(2)) * v_sN));
                    V v_y1 = (root[L"lerp"_k]({v_cy, v_vy, (V(1) - v_sN)}) + (((v_oy * v_mm[L"h"_k]) / V(2)) * v_sN));
                    v_env.invoke(L"line"_k, {list({list({v_x0, v_y0}), list({v_x1, v_y1})}), v_sc[L"sub"_k], maximum({V(1), (v_M * V(0.0013))}), (V(0.5) * v_out), V(false)});
                }
            }
            for(V v_k = v_N; V(v_k >= V(1)); (v_k--)){
                verifyBudget();
                V v_s1 = (V(1) / (V(1) + ((v_k * V(0.26)) * v_depth)));
                if(V(v_depth <= V(0.001))){
                    break;
                }
                V v_x = root[L"lerp"_k]({v_cx, v_vx, (V(1) - v_s1)});
                V v_y = root[L"lerp"_k]({v_cy, v_vy, (V(1) - v_s1)});
                V v_f = (v_k / v_N);
                V v_it = record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_size * v_s1)}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"ghost"_k, V(false)}});
                if(V(v_Pm[L"style"_k] == L"dim"_v)){
                    assign({v_it, record({{L"color"_k, root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"sub"_k], (V(0.55) - (V(0.4) * v_f))})}, {L"alpha"_k, v_out}})});
                }else{
                    assign({v_it, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1), ((v_size * v_s1) * V(0.014))})}, {L"strokeColor"_k, (V(v_k == V(1)) ? v_sc[L"accent"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, ((V(0.85) - (V(0.6) * v_f)) * v_out)}})});
                }
                v_env.invoke(L"draw"_k, {v_it});
            }
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"track"_k, V(0.03)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    }), v_P});
    V v_SPEC_FONTS = list({L"gothic_black"_v, L"mincho"_v, L"round"_v, L"dot"_v, L"brush"_v, L"pop"_v, L"dela"_v, L"tokumin"_v, L"zenkaku"_v, L"gothic_light"_v, L"mincho_black"_v, L"sansui"_v, L"mincho_light"_v});
    root[L"register"_k]({L"layout"_v, L"typeSpecimen"_v, record({
        {L"name"_k, L"書体見本"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"fits"_k, formula([=](Arguments args204) mutable -> V {
            V v_n = args204[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(8)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args205) mutable -> V {
            V v_rng = args205[0];
            V v_cut = args205[1];
            V v_st = args205[2];
            V v_main = v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})});
            V v_pool = v_SPEC_FONTS.invoke(L"filter"_k, {formula([&](Arguments args206) mutable -> V {
                V v_k = args206[0];
                return ([&](V t)->V{return bool(t) ? root[L"FONTS"_k][v_k] : t;})(V(v_k != v_main));
            })});
            for(V v_i = (v_pool[L"length"_k] - V(1)); V(v_i > V(0)); (v_i--)){
                verifyBudget();
                V v_j = v_rng.invoke(L"int"_k, {V(0), v_i});
                ([&]()->V{
                    V item207 = list({v_pool[v_j], v_pool[v_i]});
                    v_pool.at(v_i) = item207[0u];
                    v_pool.at(v_j) = item207[1u];
                return {}; }());
            }
            V v_port = V(v_cut[L"H"_k] > v_cut[L"W"_k]);
            return record({{L"main"_k, v_main}, {L"fonts"_k, v_pool.invoke(L"slice"_k, {V(0), V(6)})}, {L"grid"_k, (v_port ? L"list"_v : v_rng.invoke(L"pick"_k, {list({L"g2"_v, L"g3"_v, L"list"_v})}))}, {L"num"_k, v_rng.invoke(L"int"_k, {V(1), V(30)})}});
        })},
        {L"render"_k, formula([=](Arguments args208) mutable -> V {
            V v_env = args208[0];
            V item209 = v_env;
            V v_W = item209[L"W"_k];
            V v_H = item209[L"H"_k];
            V v_sc = item209[L"sc"_k];
            V v_ctx = item209[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_out = v_outK({v_env});
            V v_lw = maximum({V(1), (v_M * V(0.0014))});
            V v_cap = root[L"clamp"_k]({(v_M * V(0.017)), V(11), V(24)});
            V v_mono = v_monoF({v_env});
            V v_cells = list({});
            V v_mx = (v_W * V(0.07));
            V v_my = (v_H * V(0.1));
            V v_gw = (v_W - (v_mx * V(2)));
            V v_gh = (v_H - (v_my * V(2)));
            if(V(v_Pm[L"grid"_k] == L"g2"_v)){
                V v_g = (v_M * V(0.02));
                V v_cw = ((v_gw - v_g) / V(2));
                V v_ch = ((v_gh - v_g) / V(2));
                for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                    verifyBudget();
                    v_cells.invoke(L"push"_k, {record({{L"x"_k, (v_mx + ((v_i % V(2)) * (v_cw + v_g)))}, {L"y"_k, (v_my + (V(std::floor(((v_i / V(2))).number())) * (v_ch + v_g)))}, {L"w"_k, v_cw}, {L"h"_k, v_ch}, {L"font"_k, (V(v_i == V(0)) ? v_Pm[L"main"_k] : v_Pm[L"fonts"_k][(v_i - V(1))])}, {L"main"_k, V(v_i == V(0))}})});
                }
            }else{
                if(V(v_Pm[L"grid"_k] == L"g3"_v)){
                    V v_g = (v_M * V(0.018));
                    V v_cw = ((v_gw - (v_g * V(2))) / V(3));
                    V v_ch = ((v_gh - (v_g * V(2))) / V(3));
                    v_cells.invoke(L"push"_k, {record({{L"x"_k, v_mx}, {L"y"_k, v_my}, {L"w"_k, ((v_cw * V(2)) + v_g)}, {L"h"_k, ((v_ch * V(2)) + v_g)}, {L"font"_k, v_Pm[L"main"_k]}, {L"main"_k, V(true)}})});
                    V v_rest = list({list({V(2), V(0)}), list({V(2), V(1)}), list({V(0), V(2)}), list({V(1), V(2)}), list({V(2), V(2)})});
                    v_rest.invoke(L"forEach"_k, {formula([&](Arguments args210) mutable -> V {
                        V item211 = args210[0];
                        V v_c = item211[0u];
                        V v_r = item211[1u];
                        V v_i = args210[1];
                        return v_cells.invoke(L"push"_k, {record({{L"x"_k, (v_mx + (v_c * (v_cw + v_g)))}, {L"y"_k, (v_my + (v_r * (v_ch + v_g)))}, {L"w"_k, v_cw}, {L"h"_k, v_ch}, {L"font"_k, v_Pm[L"fonts"_k][v_i]}, {L"main"_k, V(false)}})});
                    })});
                }else{
                    V v_rowsN = (V(v_W < v_H) ? V(5) : V(4));
                    V v_hs = list({V(2.2)});
                    for(V v_i = V(1); V(v_i < v_rowsN); (v_i++)){
                        verifyBudget();
                        v_hs.invoke(L"push"_k, {V(1)});
                    }
                    V v_tot = v_hs.invoke(L"reduce"_k, {formula([&](Arguments args212) mutable -> V {
                        V v_a2 = args212[0];
                        V v_b = args212[1];
                        return (v_a2 + v_b);
                    }), V(0)});
                    V v_y = v_my;
                    v_hs.invoke(L"forEach"_k, {formula([&](Arguments args213) mutable -> V {
                        V v_hh = args213[0];
                        V v_i = args213[1];
                        V v_h = ((v_gh * v_hh) / v_tot);
                        v_cells.invoke(L"push"_k, {record({{L"x"_k, v_mx}, {L"y"_k, v_y}, {L"w"_k, v_gw}, {L"h"_k, v_h}, {L"font"_k, (V(v_i == V(0)) ? v_Pm[L"main"_k] : v_Pm[L"fonts"_k][(v_i - V(1))])}, {L"main"_k, V(v_i == V(0))}})});
                        (v_y += v_h);
                        return {};
                    })});
                }
            }
            V v_bb = V(nullptr);
            v_cells.invoke(L"forEach"_k, {formula([&](Arguments args214) mutable -> V {
                V v_c = args214[0];
                V v_i = args214[1];
                V v_d = (V(0.06) + (v_i * V(0.07)));
                V v_e = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - v_d) / V(0.4))})}) * v_out);
                if(V(v_e <= V(0))){
                    return V{};
                }
                v_env.invoke(L"line"_k, {list({list({v_c[L"x"_k], v_c[L"y"_k]}), list({(v_c[L"x"_k] + (v_c[L"w"_k] * v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - v_d) / V(0.5))})}))), v_c[L"y"_k]})}), (v_c[L"main"_k] ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), (v_c[L"main"_k] ? (v_lw * V(3)) : v_lw), ((v_c[L"main"_k] ? V(1) : V(0.6)) * v_out), V(false)});
                V v_F = ([&](V t)->V{return bool(t) ? t : record();})((([&](V t)->V{return bool(t) ? root[L"faceOf"_k] : t;})(root[L"FONTS"_k][v_c[L"font"_k]]) ? root[L"faceOf"_k]({v_c[L"font"_k]}) : root[L"FONTS"_k][v_c[L"font"_k]]));
                V v_label = (L""_v + string(string((v_Pm[L"num"_k] + v_i)).invoke(L"padStart"_k, {V(2), L"0"_v})) + L"  "_v + string(([&](V t)->V{return bool(t) ? t : v_c[L"font"_k];})(([&](V t)->V{return bool(t) ? t : v_F[L"label"_k];})(v_F[L"name"_k])).invoke(L"toUpperCase"_k)) + L"  "_v + string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_F[L"weight"_k])));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_label}, {L"font"_k, v_mono}, {L"size"_k, v_cap}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.08)}, {L"x"_k, v_c[L"x"_k]}, {L"y"_k, (v_c[L"y"_k] + (v_cap * V(1.1)))}, {L"color"_k, (v_c[L"main"_k] ? v_sc[L"accent"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}})});
                V v_list = V(v_Pm[L"grid"_k] == L"list"_v);
                V v_tw = (v_list ? (v_c[L"w"_k] * (v_c[L"main"_k] ? V(1) : V(0.8))) : (v_c[L"w"_k] * V(0.9)));
                V v_th = (v_c[L"h"_k] - (v_cap * (v_list ? V(1.8) : V(2.8))));
                V v_fsz = minimum({root[L"fitSize"_k]({v_txt, v_c[L"font"_k], v_tw, (v_th * (v_list ? V(0.78) : V(0.7))), record({{L"track"_k, V(0.02)}})}), (v_c[L"main"_k] ? (v_H * V(0.3)) : (v_H * V(0.14)))});
                V v_it = record({{L"text"_k, v_txt}, {L"font"_k, v_c[L"font"_k]}, {L"size"_k, v_fsz}, {L"track"_k, V(0.02)}, {L"x"_k, (v_list ? v_c[L"x"_k] : (v_c[L"x"_k] + (v_c[L"w"_k] / V(2))))}, {L"y"_k, ((v_c[L"y"_k] + (v_cap * (v_list ? V(1.8) : V(2.2)))) + (v_th / V(2)))}, {L"align"_k, (v_list ? L"left"_v : L"center"_v)}, {L"color"_k, v_sc[L"fg"_k]}});
                if(([&](V t)->V{return bool(t) ? V(!v_c[L"main"_k]) : t;})(v_list)){
                    (v_it.at(L"x"_k) = (v_c[L"x"_k] + (v_c[L"w"_k] * V(0.2))));
                    (v_it.at(L"y"_k) = ((v_c[L"y"_k] + (v_c[L"h"_k] / V(2))) + (v_cap * V(0.3))));
                }
                if(v_c[L"main"_k]){
                    (v_bb = root[L"mainDraw"_k]({v_env, v_it}));
                }else{
                    v_env.invoke(L"draw"_k, {assign({v_it, record({{L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_e * V(0.9))}, {L"y"_k, (v_it[L"y"_k] + (((V(1) - v_e) * v_cap) * V(1.5)))}, {L"ghost"_k, V(false)}})})});
                }
                return {};
            })});
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"kanjiFocus"_v, record({
        {L"name"_k, L"一字強調"_v},
        {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"emph"_k, V(1.6)},
        {L"fits"_k, formula([=](Arguments args215) mutable -> V {
            V v_n = args215[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args216) mutable -> V {
            V v_rng = args216[0];
            V v_cut = args216[1];
            V v_st = args216[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fs"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v, L"body"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"dim"_v, L"outline"_v, L"tint"_v})})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({L"center"_v, L"side"_v, L"side"_v})})}, {L"low"_k, v_rng.invoke(L"chance"_k, {V(0.45)})}, {L"dots"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args217) mutable -> V {
            V v_env = args217[0];
            V item218 = v_env;
            V v_W = item218[L"W"_k];
            V v_H = item218[L"H"_k];
            V v_sc = item218[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_raw = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            V v_chs = flatten({v_raw});
            V v_fi = v_chs.invoke(L"findIndex"_k, {formula([&](Arguments args219) mutable -> V {
                V v_c = args219[0];
                return root[L"isKanji"_k]({v_c});
            })});
            if(V(v_fi < V(0))){
                (v_fi = v_chs.invoke(L"findIndex"_k, {formula([&](Arguments args220) mutable -> V {
                    V v_c = args220[0];
                    return ([&](V t)->V{return bool(t) ? V(!root[L"isSmallKana"_k]({v_c})) : t;})(([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(v_c.invoke(L"trim"_k)));
                })}));
            }
            if(V(v_fi < V(0))){
                (v_fi = V(0));
            }
            V v_fch = v_chs[v_fi];
            V v_big = (v_port ? (v_W * V(1.05)) : (v_H * V(1.02)));
            V v_side = ([&](V t)->V{return bool(t) ? V(v_Pm[L"pos"_k] == L"side"_v) : t;})(V(!v_port));
            V v_bx = (v_side ? ((v_W / V(2)) + ((v_Pm[L"dir"_k] * v_W) * V(0.2))) : (v_W / V(2)));
            V v_by = (v_H / V(2));
            V v_u = root[L"clamp"_k]({(v_lt / maximum({V(0.5), v_cut[L"dur"_k]}))});
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_lt / V(0.8))})});
            V v_out = v_outK({v_env});
            V v_sz = ((v_big * (V(1.08) - (V(0.08) * v_E[L"outCubic"_k]({v_u})))) * (V(1) + (V(0.04) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]}))));
            V v_bi = record({{L"text"_k, v_fch}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_sz}, {L"x"_k, v_bx}, {L"y"_k, v_by}, {L"ghost"_k, V(false)}, {L"alpha"_k, (v_e * v_out)}});
            if(V(v_Pm[L"mode"_k] == L"dim"_v)){
                (v_bi.at(L"color"_k) = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.13)}));
            }else{
                if(V(v_Pm[L"mode"_k] == L"tint"_v)){
                    (v_bi.at(L"color"_k) = root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], V(0.22)}));
                }else{
                    assign({v_bi, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.2), (v_sz * V(0.004))})}, {L"strokeColor"_k, v_sc[L"sub"_k]}, {L"alpha"_k, ((v_e * v_out) * V(0.7))}})});
                }
            }
            v_env.invoke(L"draw"_k, {v_bi});
            V v_mt = v_mainLines({v_raw, v_W, v_H, V(16), V(8)});
            V v_base = record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"fs"_k]}, {L"x"_k, (v_side ? ((v_W / V(2)) - ((v_Pm[L"dir"_k] * v_W) * V(0.12))) : (v_W / V(2)))}, {L"y"_k, (v_Pm[L"low"_k] ? (v_H * V(0.74)) : (v_H / V(2)))}, {L"track"_k, V(0.14)}, {L"lead"_k, V(1.5)}});
            (v_base.at(L"size"_k) = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"fs"_k], (v_side ? (v_W * V(0.44)) : (v_W * V(0.7))), (v_H * V(0.2)), v_base}), (v_M * V(0.075))}));
            V v_gl = v_glyphPts({v_base});
            V v_bb = V(nullptr);
            V v_k = V(0);
            v_gl.invoke(L"forEach"_k, {formula([&](Arguments args221) mutable -> V {
                V v_g = args221[0];
                V v_i = args221[1];
                V v_isF = V(v_i == (v_fi - flatten({v_raw.invoke(L"slice"_k, {V(0), v_fi})}).invoke(L"filter"_k, {formula([&](Arguments args222) mutable -> V {
                    V v_c = args222[0];
                    return ([&](V t)->V{return bool(t) ? t : V(v_c == L"　"_v);})(V(v_c == L" "_v));
                })})[L"length"_k]));
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_g[L"ch"_k]}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_base[L"size"_k]}, {L"x"_k, v_g[L"x"_k]}, {L"y"_k, v_g[L"y"_k]}, {L"color"_k, (v_isF ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"mi"_k, (v_i * V(0.6))}})})}));
                if(([&](V t)->V{return bool(t) ? v_Pm[L"dots"_k] : t;})(v_isF)){
                    V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_lt - V(0.35)) / V(0.25))}), V(2)}) * v_out);
                    v_env.invoke(L"circle"_k, {v_g[L"x"_k], (v_g[L"y"_k] - (v_base[L"size"_k] * V(0.78))), ((v_base[L"size"_k] * V(0.075)) * v_q), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(true)});
                }
                (v_k++);
                return {};
            })});
            if(v_bb){
                V v_le = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_lt - V(0.2)) / V(0.6))})}) * v_out);
                V v_y = (v_bb[L"y1"_k] + (v_base[L"size"_k] * V(0.7)));
                V v_x0 = v_bb[L"x0"_k];
                V v_x1 = v_bb[L"x1"_k];
                v_env.invoke(L"line"_k, {list({list({v_x0, v_y}), list({root[L"lerp"_k]({v_x0, v_x1, v_le}), v_y})}), v_sc[L"sub"_k], maximum({V(1), (v_M * V(0.0013))}), V(0.6), V(false)});
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"halfVertical"_v, record({
        {L"name"_k, L"縦横混植"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"fits"_k, formula([=](Arguments args223) mutable -> V {
            V v_n = args223[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(3)));
        })},
        {L"plan"_k, formula([=](Arguments args224) mutable -> V {
            V v_rng = args224[0];
            V v_cut = args224[1];
            V v_st = args224[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"rowCol"_v, L"rowCol"_v, L"colRow"_v})})}, {L"guide"_k, v_rng.invoke(L"pick"_k, {list({L"bracket"_v, L"tick"_v, L"bracket"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args225) mutable -> V {
            V v_env = args225[0];
            V item226 = v_env;
            V v_W = item226[L"W"_k];
            V v_H = item226[L"H"_k];
            V v_sc = item226[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s\\u3000]+", L"g"), L" "_v});
            V v_arr = flatten({v_txt});
            V v_n = v_arr[L"length"_k];
            V v_rowCol = V(v_Pm[L"shape"_k] == L"rowCol"_v);
            V v_port = V(v_W < v_H);
            V v_tgt = (v_n * (v_port ? (v_rowCol ? V(0.38) : V(0.62)) : (v_rowCol ? V(0.6) : V(0.4))));
            V v_segB = collection(V{});
            V v_acc = V(0);
            V sourceentry227 = ([&](V t)->V{return bool(t) ? t : list({});})(root[L"segments"_k]({v_txt}));
            for(V entry227 : sourceentry227.each()){
                verifyBudget();
                V v_g = entry227;
                (v_acc += flatten({v_g})[L"length"_k]);
                v_segB.invoke(L"add"_k, {v_acc});
            }
            V v_cutAt = maximum({V(1), round(v_tgt)});
            V v_bs = (-V(1000000000));
            for(V v_k = V(1); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_pa = v_arr[(v_k - V(1))];
                V v_pb = v_arr[v_k];
                V v_sc0 = ((-V(std::abs(((v_k - v_tgt)).number()))) * V(1.2));
                if(v_segB.invoke(L"has"_k, {v_k})){
                    (v_sc0 += V(2));
                }
                if(([&](V t)->V{return bool(t) ? t : V(v_pb == L" "_v);})(V(v_pa == L" "_v))){
                    (v_sc0 += V(3));
                }
                if(([&](V t)->V{return bool(t) ? t : V(v_pb == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : root[L"isPunct"_k]({v_pb});})(root[L"isSmallKana"_k]({v_pb})))){
                    (v_sc0 -= V(8));
                }
                if(root[L"isSmallKana"_k]({v_pa})){
                    (v_sc0 -= V(3));
                }
                if(([&](V t)->V{return bool(t) ? V(!root[L"isHira"_k]({v_pb})) : t;})(root[L"isHira"_k]({v_pa}))){
                    (v_sc0 += V(1.5));
                }
                if(V(v_sc0 > v_bs)){
                    (v_bs = v_sc0);
                    (v_cutAt = v_k);
                }
            }
            V v_A = ([&](V t)->V{return bool(t) ? t : v_arr[V(0)];})(v_arr.invoke(L"slice"_k, {V(0), v_cutAt}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k));
            V v_B = ([&](V t)->V{return bool(t) ? t : L""_v;})(v_arr.invoke(L"slice"_k, {v_cutAt}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k));
            V v_tr = V(0.06);
            V v_mA = root[L"measure"_k]({record({{L"text"_k, v_A}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, v_tr}, {L"vertical"_k, V(!v_rowCol)}})});
            V v_mB = root[L"measure"_k]({record({{L"text"_k, v_B}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, v_tr}, {L"vertical"_k, v_rowCol}})});
            V v_wU = (v_rowCol ? (v_mA[L"w"_k] / V(100)) : (V(1.25) + (v_mB[L"w"_k] / V(100))));
            V v_hU = (v_rowCol ? (V(1.25) + (v_mB[L"h"_k] / V(100))) : (v_mA[L"h"_k] / V(100)));
            V v_size = minimum({((v_W * V(0.82)) / v_wU), ((v_H * V(0.8)) / v_hU), (v_M * V(0.26))});
            V v_x0 = ((v_W / V(2)) - ((v_wU * v_size) / V(2)));
            V v_y0 = ((v_H / V(2)) - ((v_hU * v_size) / V(2)));
            V v_bb = V(nullptr);
            V v_out = v_outK({v_env});
            V v_corner;
            if(v_rowCol){
                V v_itA = record({{L"text"_k, v_A}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x0}, {L"y"_k, (v_y0 + (v_size / V(2)))}, {L"align"_k, L"left"_v}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(0)}});
                V v_gA = v_glyphPts({v_itA});
                V v_last = ([&](V t)->V{return bool(t) ? t : record({{L"x"_k, (v_x0 + (v_size / V(2)))}});})(v_gA[(v_gA[L"length"_k] - V(1))]);
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_itA})}));
                if(v_B){
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_B}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_last[L"x"_k]}, {L"y"_k, (v_y0 + (v_size * V(1.25)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(3)}})})}));
                }
                (v_corner = list({v_last[L"x"_k], (v_y0 + (v_size / V(2)))}));
            }else{
                V v_itA = record({{L"text"_k, v_A}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_x0 + (v_size / V(2)))}, {L"y"_k, v_y0}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(0)}});
                V v_gA = v_glyphPts({v_itA});
                V v_last = ([&](V t)->V{return bool(t) ? t : record({{L"y"_k, (v_y0 + (v_size / V(2)))}});})(v_gA[(v_gA[L"length"_k] - V(1))]);
                (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, v_itA})}));
                if(v_B){
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_B}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_x0 + (v_size * V(1.25)))}, {L"y"_k, v_last[L"y"_k]}, {L"align"_k, L"left"_v}, {L"track"_k, v_tr}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(3)}})})}));
                }
                (v_corner = list({(v_x0 + (v_size / V(2))), v_last[L"y"_k]}));
            }
            V v_g = (v_size * V(0.42));
            V v_lw = maximum({V(1.2), (v_M * V(0.0016))});
            V v_le = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - V(0.15)) / V(0.7))})}) * v_out);
            if(([&](V t)->V{return bool(t) ? V(v_le > V(0)) : t;})(V(v_Pm[L"guide"_k] == L"bracket"_v))){
                V v_pts = (v_rowCol ? list({list({(v_x0 - (v_g * V(0.3))), (v_y0 - (v_g * V(0.55)))}), list({((v_corner[V(0)] + (v_size / V(2))) + (v_g * V(0.55))), (v_y0 - (v_g * V(0.55)))}), list({((v_corner[V(0)] + (v_size / V(2))) + (v_g * V(0.55))), ((v_y0 + (v_hU * v_size)) + (v_g * V(0.3)))})}) : list({list({(v_x0 - (v_g * V(0.55))), (v_y0 - (v_g * V(0.3)))}), list({(v_x0 - (v_g * V(0.55))), ((v_corner[V(1)] + (v_size / V(2))) + (v_g * V(0.55)))}), list({((v_x0 + (v_wU * v_size)) + (v_g * V(0.3))), ((v_corner[V(1)] + (v_size / V(2))) + (v_g * V(0.55)))})}));
                v_env.invoke(L"polyPartial"_k, {v_pts, v_le, v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
            }
            V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_lt - V(0.3)) / V(0.25))}), V(2)}) * v_out);
            if(V(v_q > V(0))){
                V v_cs = (v_size * V(0.12));
                V v_px = (v_rowCol ? ((v_corner[V(0)] + (v_size / V(2))) + (v_g * V(0.55))) : (v_x0 - (v_g * V(0.55))));
                V v_py = (v_rowCol ? (v_y0 - (v_g * V(0.55))) : ((v_corner[V(1)] + (v_size / V(2))) + (v_g * V(0.55))));
                v_env.invoke(L"rect"_k, {(v_px - ((v_cs / V(2)) * v_q)), (v_py - ((v_cs / V(2)) * v_q)), (v_cs * v_q), (v_cs * v_q), v_sc[L"accent"_k], V(1), V(true)});
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"curtain"_v, record({
        {L"name"_k, L"幕"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"emph"_k, V(1.4)},
        {L"fits"_k, formula([=](Arguments args228) mutable -> V {
            V v_n = args228[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args229) mutable -> V {
            V v_rng = args229[0];
            V v_cut = args229[1];
            V v_st = args229[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"side"_v, L"side"_v, L"shutter"_v, L"rise"_v})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"velvet"_v, L"velvet"_v, L"accent"_v, L"ink"_v})})}, {L"drape"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"pleats"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args230) mutable -> V {
            V v_env = args230[0];
            V item231 = v_env;
            V v_W = item231[L"W"_k];
            V v_H = item231[L"H"_k];
            V v_sc = item231[L"sc"_k];
            V v_ctx = item231[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_mt = v_mainLines({v_cut[L"text"_k], v_W, v_H, V(10), V(5)});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * (([&](V t)->V{return bool(t) ? V(v_Pm[L"variant"_k] == L"side"_v) : t;})(v_Pm[L"drape"_k]) ? V(0.7) : V(0.8))), (v_H * (V(v_Pm[L"variant"_k] == L"shutter"_v) ? V(0.34) : V(0.44))), record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.15)}})}), (v_H * V(0.2))});
            V v_t0 = V(0.02);
            V v_T = root[L"clamp"_k]({(v_cut[L"dur"_k] * V(0.16)), V(0.22), V(0.48)});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.05)}, {L"lead"_k, V(1.15)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miAt({v_env, (v_t0 + (v_T * V(0.25)))})}})});
            V v_open = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_lt - v_t0) / v_T)})}) * (V(1) - v_E[L"inOutCubic"_k]({v_env[L"pOut"_k]})));
            V v_dark = V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.45));
            V v_panel = (V(v_Pm[L"col"_k] == L"velvet"_v) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], (v_dark ? V(0.38) : V(0.6))}) : v_plateCol({v_sc, (V(v_Pm[L"col"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k]}))}));
            V v_shade = root[L"mix"_k]({v_panel, v_sc[L"bg"_k], V(0.22)});
            V v_lite = root[L"mix"_k]({v_panel, v_onCol({v_sc, v_panel}), V(0.12)});
            V v_moving = V(false);
            V v_lw = maximum({V(1), (v_M * V(0.002))});
            V v_pleat = formula([=](Arguments args232) mutable -> V {
                V v_x0 = args232[0];
                V v_x1 = args232[1];
                V v_y0 = args232[2];
                V v_y1 = args232[3];
                V v_k = args232[4];
                if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(V(!v_Pm[L"pleats"_k]))){
                    return V{};
                }
                V v_m = V(7);
                V v_w = (v_x1 - v_x0);
                if(V(v_w < V(4))){
                    return V{};
                }
                for(V v_i = V(1); V(v_i < v_m); (v_i++)){
                    verifyBudget();
                    V v_x = (v_x0 + ((v_w * v_i) / v_m));
                    v_env.invoke(L"rect"_k, {(v_x - (v_lw * V(1.5))), v_y0, (v_lw * V(3)), (v_y1 - v_y0), ((v_i % V(2)) ? v_shade : v_lite), (V(0.55) * v_k), V(false)});
                }
                return {};
            });
            if(V(v_Pm[L"variant"_k] == L"side"_v)){
                V v_rest = (v_Pm[L"drape"_k] ? (v_W * V(0.075)) : ((-v_W) * V(0.02)));
                V v_xl = root[L"lerp"_k]({(v_W / V(2)), v_rest, v_open});
                V v_xr = root[L"lerp"_k]({(v_W / V(2)), (v_W - v_rest), v_open});
                V v_bulge = ((V(std::sin(((V(3.141592653589793) * root[L"clamp"_k]({v_open}))).number())) * v_W) * V(0.02));
                V v_L = list({list({(-V(5)), (-V(5))}), list({v_xl, (-V(5))}), list({(v_xl + v_bulge), (v_H * V(0.5))}), list({v_xl, (v_H + V(5))}), list({(-V(5)), (v_H + V(5))})});
                V v_R = list({list({(v_W + V(5)), (-V(5))}), list({v_xr, (-V(5))}), list({(v_xr - v_bulge), (v_H * V(0.5))}), list({v_xr, (v_H + V(5))}), list({(v_W + V(5)), (v_H + V(5))})});
                v_env.invoke(L"poly"_k, {v_L, v_panel, V(1), v_moving});
                v_env.invoke(L"poly"_k, {v_R, v_panel, V(1), v_moving});
                v_pleat({V(0), v_xl, V(0), v_H, V(1)});
                v_pleat({v_xr, v_W, V(0), v_H, V(1)});
                if(([&](V t)->V{return bool(t) ? V(v_open > V(0.5)) : t;})(v_Pm[L"drape"_k])){
                    V v_q = root[L"clamp"_k]({((v_open - V(0.5)) * V(2))});
                    v_env.invoke(L"rect"_k, {(v_xl - (v_W * V(0.012))), (v_H * V(0.62)), ((v_W * V(0.012)) + V(2)), (v_H * V(0.018)), (V(v_sc[L"accent"_k] == v_panel) ? v_sc[L"fg"_k] : v_sc[L"accent"_k]), v_q, V(false)});
                    v_env.invoke(L"rect"_k, {(v_xr - V(2)), (v_H * V(0.62)), ((v_W * V(0.012)) + V(2)), (v_H * V(0.018)), (V(v_sc[L"accent"_k] == v_panel) ? v_sc[L"fg"_k] : v_sc[L"accent"_k]), v_q, V(false)});
                }
            }else{
                if(V(v_Pm[L"variant"_k] == L"shutter"_v)){
                    V v_rest = (v_Pm[L"drape"_k] ? (v_H * V(0.12)) : ((-v_H) * V(0.02)));
                    V v_yt = root[L"lerp"_k]({(v_H / V(2)), v_rest, v_open});
                    V v_yb = root[L"lerp"_k]({(v_H / V(2)), (v_H - v_rest), v_open});
                    v_env.invoke(L"rect"_k, {(-V(5)), (-V(5)), (v_W + V(10)), (v_yt + V(5)), v_panel, V(1), v_moving});
                    v_env.invoke(L"rect"_k, {(-V(5)), v_yb, (v_W + V(10)), ((v_H - v_yb) + V(5)), v_panel, V(1), v_moving});
                    if(([&](V t)->V{return bool(t) ? V(v_open > V(0.9)) : t;})(v_Pm[L"drape"_k])){
                        V v_fs = root[L"clamp"_k]({(v_H * V(0.018)), V(11), V(22)});
                        V v_a = root[L"clamp"_k]({((v_open - V(0.9)) * V(10))});
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, (L""_v + string(string(((v_cut[L"line"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v})) + L" ／ "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]})))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_fs}, {L"track"_k, V(0.3)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_W * V(0.05))}, {L"y"_k, (v_yt / V(2))}, {L"color"_k, v_onCol({v_sc, v_panel})}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    }
                }else{
                    V v_rest = (v_Pm[L"drape"_k] ? (v_H * V(0.1)) : ((-v_H) * V(0.05)));
                    V v_yb = root[L"lerp"_k]({(v_H + V(5)), v_rest, v_open});
                    V v_m = V(9);
                    V v_sw = (v_W / v_m);
                    V v_dip = minimum({(v_H * V(0.035)), (maximum({V(0), v_yb}) * V(0.5))});
                    V v_pts = list({list({(-V(5)), (-V(5))}), list({(v_W + V(5)), (-V(5))}), list({(v_W + V(5)), v_yb})});
                    for(V v_i = v_m; V(v_i >= V(0)); (v_i--)){
                        verifyBudget();
                        v_pts.invoke(L"push"_k, {list({(v_i * v_sw), v_yb})});
                        if(V(v_i > V(0))){
                            v_pts.invoke(L"push"_k, {list({((v_i * v_sw) - (v_sw / V(2))), (v_yb + v_dip)})});
                        }
                    }
                    (v_env[L"blob"_k] ? v_env.invoke(L"poly"_k, {v_pts, v_panel, V(1), v_moving}) : V(nullptr));
                    v_pleat({V(0), v_W, V(0), maximum({V(0), v_yb}), V(1)});
                }
            }
            return v_bb;
        })}
    }), v_P});
    root[L"register"_k]({L"layout"_v, L"equalizer"_v, record({
        {L"name"_k, L"イコライザー"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"portrait"_k, V(0.9)},
        {L"fits"_k, formula([=](Arguments args233) mutable -> V {
            V v_n = args233[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.5)}, {L"pop"_k, V(1.3)}, {L"drop"_k, V(1.2)}, {L"slice"_k, V(0.4)}, {L"wipe"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args234) mutable -> V {
            V v_rng = args234[0];
            V v_cut = args234[1];
            V v_st = args234[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"bars"_v, L"blocks"_v, L"blocks"_v, L"mirror"_v})})}, {L"thin"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(2), V(3)})})}, {L"peaks"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"duo"_v, L"fg"_v})})}, {L"tempo"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.55)})}});
        })},
        {L"render"_k, formula([=](Arguments args235) mutable -> V {
            V v_env = args235[0];
            V item236 = v_env;
            V v_W = item236[L"W"_k];
            V v_H = item236[L"H"_k];
            V v_sc = item236[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_chs = v_slotsOf({v_cut[L"text"_k]});
            V v_n = v_chs[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_port = V(v_W < v_H);
            V v_rows = (([&](V t)->V{return bool(t) ? V(v_n > V(6)) : t;})(v_port) ? V(2) : V(1));
            V v_per = V(std::ceil(((v_n / v_rows)).number()));
            V v_sw = ((v_W * V(0.86)) / v_per);
            V v_size = minimum({(v_sw * V(0.78)), (v_H * (V(v_rows > V(1)) ? V(0.1) : V(0.14)))});
            V v_bw = minimum({(v_sw * V(0.6)), (v_size * V(1.15))});
            V v_e = v_inE({v_env, V(0.45)});
            V v_out = v_outK({v_env});
            V v_colA = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"fg"_k]})});
            V v_colB = v_plateCol({v_sc, list({v_sc[L"accent2"_k], v_sc[L"sub"_k], v_sc[L"fg"_k]})});
            V v_level = formula([=](Arguments args237) mutable -> V {
                V v_x = args237[0];
                V v_t = args237[1];
                V v_v = (V(0.5) + (V(0.5) * root[L"noise1"_k]({((v_t * V(3.1)) + (v_x * V(0.83))), v_s})));
                (v_v = (V(0.25) + (V(0.6) * v_v)));
                V v_pulse;
                if(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.2)) : t;})(v_env[L"beat"_k])){
                    (v_pulse = (V(std::exp((((-v_env[L"beat"_k][L"since"_k]) * V(7))).number())) * (V(0.4) + (V(0.6) * root[L"r"_k]({v_s, v_env[L"beat"_k][L"index"_k], round((v_x * V(3)))})))));
                }else{
                    V v_k = V(std::floor(((v_t / v_Pm[L"tempo"_k])).number()));
                    V v_ph = (v_t - (v_k * v_Pm[L"tempo"_k]));
                    (v_pulse = (V(std::exp((((-v_ph) * V(7))).number())) * (V(0.3) + (V(0.7) * root[L"r"_k]({v_s, v_k, round((v_x * V(3)))})))));
                }
                (v_v = ((v_v * V(0.75)) + (v_pulse * V(0.45))));
                if(V((v_env[L"energy"_k]).present())){
                    (v_v = (v_v * (V(0.45) + (V(0.75) * v_env[L"energy"_k]))));
                }
                return root[L"clamp"_k]({v_v, V(0.06), V(1)});
            });
            V v_lw = maximum({V(1), (v_M * V(0.0016))});
            V v_bb = V(nullptr);
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                V v_cnt = minimum({v_per, (v_n - (v_r * v_per))});
                V v_yb = (V(v_rows > V(1)) ? (v_r ? (v_H * V(0.84)) : (v_H * V(0.47))) : (v_H * V(0.74)));
                V v_hmax = ((V(v_rows > V(1)) ? (v_H * V(0.26)) : (v_H * V(0.44))) - (v_size * V(0.4)));
                V v_x0 = ((v_W / V(2)) - ((v_cnt * v_sw) / V(2)));
                v_env.invoke(L"line"_k, {list({list({(v_x0 - (v_sw * V(0.2))), v_yb}), list({((v_x0 - (v_sw * V(0.2))) + (((v_cnt * v_sw) + (v_sw * V(0.4))) * v_e)), v_yb})}), v_sc[L"sub"_k], v_lw, (V(0.7) * v_out), V(false)});
                V v_drawBar = formula([=](Arguments args238) mutable -> V {
                    V v_x = args238[0];
                    V v_w = args238[1];
                    V v_h = args238[2];
                    V v_col = args238[3];
                    V v_a = args238[4];
                    if(V(v_h <= V(0.5))){
                        return V{};
                    }
                    if(V(v_Pm[L"style"_k] == L"blocks"_v)){
                        V v_seg = maximum({V(4), (v_sw * V(0.14))});
                        V v_gap = (v_seg * V(0.28));
                        V v_m = V(std::floor(((v_h / v_seg)).number()));
                        for(V v_k = V(0); V(v_k < v_m); (v_k++)){
                            verifyBudget();
                            v_env.invoke(L"rect"_k, {(v_x - (v_w / V(2))), ((v_yb - ((v_k + V(1)) * v_seg)) + (v_gap / V(2))), v_w, (v_seg - v_gap), (V(v_k > ((v_hmax / v_seg) * V(0.72))) ? v_colB : v_col), v_a, V(false)});
                        }
                    }else{
                        v_env.invoke(L"rect"_k, {(v_x - (v_w / V(2))), (v_yb - v_h), v_w, v_h, v_col, v_a, V(false)});
                    }
                    if(V(v_Pm[L"style"_k] == L"mirror"_v)){
                        v_env.invoke(L"rect"_k, {(v_x - (v_w / V(2))), (v_yb + (v_lw * V(2))), v_w, (v_h * V(0.35)), v_col, (v_a * V(0.22)), V(false)});
                    }
                    return {};
                });
                if(v_Pm[L"thin"_k]){
                    for(V v_j = V(0); V(v_j <= v_cnt); (v_j++)){
                        verifyBudget();
                        for(V v_q = V(1); V(v_q <= v_Pm[L"thin"_k]); (v_q++)){
                            verifyBudget();
                            if(([&](V t)->V{return bool(t) ? V(v_q > V(0)) : t;})(V(v_j == v_cnt))){
                                break;
                            }
                            V v_xi = (v_j + (v_q / (v_Pm[L"thin"_k] + V(1))));
                            V v_x = (v_x0 + (v_xi * v_sw));
                            v_drawBar({v_x, (v_sw * V(0.06)), ((((v_hmax * V(0.8)) * v_level({((v_xi + (v_r * V(7))) + V(0.5)), v_env[L"ltb"_k]})) * v_e) * v_out), v_sc[L"sub"_k], V(0.55)});
                        }
                    }
                }
                for(V v_j = V(0); V(v_j < v_cnt); (v_j++)){
                    verifyBudget();
                    V v_i = ((v_r * v_per) + v_j);
                    if(V(v_chs[v_i] == L" "_v)){
                        continue;
                    }
                    V v_x = (v_x0 + ((v_j + V(0.5)) * v_sw));
                    V v_lv = v_level({((v_j + V(0.5)) + (v_r * V(7))), v_env[L"ltb"_k]});
                    V v_h = (((v_hmax * v_lv) * v_e) * v_out);
                    V v_col = (V(v_Pm[L"col"_k] == L"duo"_v) ? ((v_j % V(2)) ? v_colB : v_colA) : (V(v_Pm[L"col"_k] == L"fg"_v) ? v_sc[L"fg"_k] : v_colA));
                    v_drawBar({v_x, v_bw, v_h, v_col, (V(v_Pm[L"col"_k] == L"fg"_v) ? V(0.35) : V(0.9))});
                    if(v_Pm[L"peaks"_k]){
                        V v_pk = V(0);
                        for(V v_k = V(0); V(v_k < V(6)); (v_k++)){
                            verifyBudget();
                            V v_tau = (v_k * V(0.1));
                            (v_pk = maximum({v_pk, (v_level({((v_j + V(0.5)) + (v_r * V(7))), (v_env[L"ltb"_k] - v_tau)}) - (v_tau * V(0.55)))}));
                        }
                        V v_ph = (((v_hmax * v_pk) * v_e) * v_out);
                        v_env.invoke(L"rect"_k, {(v_x - (v_bw / V(2))), (((v_yb - v_ph) - maximum({V(3), (v_sw * V(0.05))})) - (v_sw * V(0.04))), v_bw, maximum({V(3), (v_sw * V(0.05))}), v_sc[L"fg"_k], ((V(0.9) * v_out) * v_e), V(false)});
                    }
                    (v_bb = v_U({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_chs[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, (((v_yb - v_h) - (v_size * V(0.62))) - (v_Pm[L"peaks"_k] ? (v_sw * V(0.1)) : V(0)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_i}})})}));
                }
            }
            return v_bb;
        })}
    }), v_P});
    V v_tapePath = formula([=](Arguments args239) mutable -> V {
        V v_ctx = args239[0];
        V v_L = args239[1];
        V v_h = args239[2];
        V v_seed = args239[3];
        V v_k = args239[4];
        V v_m = V(7);
        V v_tooth = (v_h * V(0.09));
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"moveTo"_k, {V(0), ((-v_h) / V(2))});
        v_ctx.invoke(L"lineTo"_k, {v_L, ((-v_h) / V(2))});
        for(V v_i = V(1); V(v_i <= v_m); (v_i++)){
            verifyBudget();
            v_ctx.invoke(L"lineTo"_k, {(v_L + (((v_i % V(2)) ? v_tooth : ((-v_tooth) * V(0.3))) * (V(0.6) + (V(0.8) * root[L"r"_k]({v_seed, v_k, v_i, V(1)}))))), (((-v_h) / V(2)) + ((v_h * v_i) / v_m))});
        }
        v_ctx.invoke(L"lineTo"_k, {V(0), (v_h / V(2))});
        for(V v_i = (v_m - V(1)); V(v_i >= V(1)); (v_i--)){
            verifyBudget();
            v_ctx.invoke(L"lineTo"_k, {(((v_i % V(2)) ? (-v_tooth) : (v_tooth * V(0.3))) * (V(0.6) + (V(0.8) * root[L"r"_k]({v_seed, v_k, v_i, V(2)})))), (((-v_h) / V(2)) + ((v_h * v_i) / v_m))});
        }
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    root[L"register"_k]({L"layout"_v, L"tape"_v, record({
        {L"name"_k, L"テープ"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args240) mutable -> V {
            V v_n = args240[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args241) mutable -> V {
            V v_rng = args241[0];
            V v_cut = args241[1];
            V v_st = args241[2];
            V v_n = v_cut[L"n"_k];
            V v_port = V(v_cut[L"H"_k] > v_cut[L"W"_k]);
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"fs"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v})})})}, {L"variant"_k, (([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_n > V(5)) : t;})(v_port);})(V(v_n > V(9))) ? v_rng.invoke(L"pick"_k, {list({L"stack"_v, L"stack"_v, L"single"_v})}) : v_rng.invoke(L"pick"_k, {list({L"single"_v, L"cross"_v, L"stack"_v})}))}, {L"ang"_k, ([&]()->V{V before110955=v_rng.invoke(L"range"_k, {V(4), V(11)});return before110955 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"accent"_v})})}, {L"piece"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"lines"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args242) mutable -> V {
            V v_env = args242[0];
            V item243 = v_env;
            V v_W = item243[L"W"_k];
            V v_H = item243[L"H"_k];
            V v_sc = item243[L"sc"_k];
            V v_ctx = item243[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_Pm = v_cut[L"params"_k];
            V v_s = v_cut[L"seed"_k];
            V v_M = minimum({v_W, v_H});
            V v_lt = v_env[L"lt"_k];
            V v_port = V(v_W < v_H);
            V v_out = v_outK({v_env});
            V v_dark = V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.45));
            V v_tapeC = v_plateCol({v_sc, (V(v_Pm[L"col"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k]}))});
            V v_tapeC2 = (V(v_Pm[L"col"_k] == L"accent"_v) ? v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})}) : v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"fg"_k]})}));
            V v_txtC = v_onCol({v_sc, v_tapeC});
            V v_strip = formula([=](Arguments args244) mutable -> V {
                V v_x = args244[0];
                V v_y = args244[1];
                V v_ang = args244[2];
                V v_L = args244[3];
                V v_h = args244[4];
                V v_col = args244[5];
                V v_k = args244[6];
                V v_t0 = args244[7];
                V v_dur = args244[8];
                V v_content = args244[9];
                V v_u = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_lt - v_t0) / v_dur)})});
                if(V(v_u <= V(0))){
                    return V(nullptr);
                }
                V v_vis = (v_L * v_u);
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_y});
                v_ctx.invoke(L"rotate"_k, {(v_ang * root[L"DEG"_k])});
                v_ctx.invoke(L"translate"_k, {((-v_L) / V(2)), V(0)});
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(-v_h), (-v_h), (v_vis + (v_h * (V(v_u >= V(1)) ? V(2) : V(0)))), (v_h * V(2))});
                    v_ctx.invoke(L"clip"_k);
                    v_tapePath({v_ctx, v_L, v_h, v_s, v_k});
                    (v_ctx.at(L"globalAlpha"_k) = (V(0.9) * v_out));
                    (v_ctx.at(L"fillStyle"_k) = v_col);
                    v_ctx.invoke(L"fill"_k);
                    if(v_Pm[L"lines"_k]){
                        (v_ctx.at(L"globalAlpha"_k) = (V(0.07) * v_out));
                        (v_ctx.at(L"fillStyle"_k) = v_onCol({v_sc, v_col}));
                        for(V v_j = V(1); V(v_j < V(6)); (v_j++)){
                            verifyBudget();
                            v_ctx.invoke(L"fillRect"_k, {V(0), (((-v_h) / V(2)) + ((v_h * v_j) / V(6))), v_L, maximum({V(1), (v_h * V(0.012))})});
                        }
                    }
                    (v_ctx.at(L"globalAlpha"_k) = (V(0.12) * v_out));
                    (v_ctx.at(L"fillStyle"_k) = (v_dark ? L"#000000"_v : L"#FFFFFF"_v));
                    v_ctx.invoke(L"fillRect"_k, {V(0), ((-v_h) / V(2)), v_L, (v_h * V(0.08))});
                    v_ctx.invoke(L"fillRect"_k, {V(0), ((v_h / V(2)) - (v_h * V(0.08))), v_L, (v_h * V(0.08))});
                    v_ctx.invoke(L"restore"_k);
                }
                V v_r = V(nullptr);
                if(v_content){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {(-v_h), ((-v_h) * V(2)), (v_vis + (v_h * (V(v_u >= V(1)) ? V(2) : V(0)))), (v_h * V(4))});
                    v_ctx.invoke(L"clip"_k);
                    (v_r = v_content({(v_L / V(2)), V(0)}));
                    v_ctx.invoke(L"restore"_k);
                }
                v_ctx.invoke(L"restore"_k);
                return v_r;
            });
            V v_bb = V(nullptr);
            V v_txt = string(v_cut[L"text"_k]).invoke(L"trim"_k);
            if(V(v_Pm[L"variant"_k] == L"stack"_v)){
                V v_parts = (([&](V t)->V{return bool(t) ? V(v_cut[L"words"_k][L"length"_k] > V(1)) : t;})(v_cut[L"words"_k]) ? v_cut[L"words"_k] : list({v_txt})).invoke(L"map"_k, {formula([&](Arguments args245) mutable -> V {
                    V v_p = args245[0];
                    return v_p.invoke(L"trim"_k);
                })}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
                if(V(v_parts[L"length"_k] > V(4))){
                    V v_k = V(std::ceil(((v_parts[L"length"_k] / V(4))).number()));
                    V v_q = list({});
                    for(V v_i = V(0); V(v_i < v_parts[L"length"_k]); (v_i += v_k)){
                        verifyBudget();
                        v_q.invoke(L"push"_k, {v_parts.invoke(L"slice"_k, {v_i, (v_i + v_k)}).invoke(L"join"_k, {L""_v})});
                    }
                    (v_parts = v_q);
                }
                if(([&](V t)->V{return bool(t) ? V(root[L"glyphCount"_k]({v_txt}) > (v_port ? V(5) : V(9))) : t;})(V(v_parts[L"length"_k] == V(1)))){
                    (v_parts = root[L"splitLines"_k]({v_txt, V(std::ceil(((root[L"glyphCount"_k]({v_txt}) / V(2))).number()))}).invoke(L"split"_k, {L"\n"_v}));
                }
                V v_np = v_parts[L"length"_k];
                V v_longest = v_parts.invoke(L"reduce"_k, {formula([&](Arguments args246) mutable -> V {
                    V v_a = args246[0];
                    V v_p = args246[1];
                    return maximum({v_a, (root[L"measure"_k]({record({{L"text"_k, v_p}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, V(100)}, {L"track"_k, V(0.05)}})})[L"w"_k] / V(100))});
                }), V(1)});
                V v_size = minimum({((v_W * V(0.72)) / v_longest), ((v_H * V(0.62)) / (v_np * V(1.75))), (v_M * V(0.17))});
                V v_h = (v_size * V(1.5));
                v_parts.invoke(L"forEach"_k, {formula([&](Arguments args247) mutable -> V {
                    V v_p = args247[0];
                    V v_i = args247[1];
                    V v_m = root[L"measure"_k]({record({{L"text"_k, v_p}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.05)}})});
                    V v_L = (v_m[L"w"_k] + (v_size * V(1.2)));
                    V v_y = ((v_H / V(2)) + (((v_i - ((v_np - V(1)) / V(2))) * v_h) * V(1.12)));
                    V v_x = ((v_W / V(2)) + ((root[L"rs"_k]({v_s, v_i, V(3)}) * v_W) * V(0.05)));
                    V v_ang = (((((v_i % V(2)) ? (-V(1)) : V(1)) * V(std::abs((v_Pm[L"ang"_k]).number()))) * V(0.45)) + (root[L"rs"_k]({v_s, v_i, V(4)}) * V(1.5)));
                    V v_r = v_strip({v_x, v_y, v_ang, v_L, v_h, (V((v_i % V(3)) == V(1)) ? v_tapeC2 : v_tapeC), v_i, (V(0.03) + (v_i * V(0.12))), V(0.3), formula([=](Arguments args248) mutable -> V {
                        V v_cx2 = args248[0];
                        V v_cy2 = args248[1];
                        return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_p}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx2}, {L"y"_k, v_cy2}, {L"track"_k, V(0.05)}, {L"color"_k, v_onCol({v_sc, (V((v_i % V(3)) == V(1)) ? v_tapeC2 : v_tapeC)})}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (V(0.05) + (v_i * V(0.12)))})}})});
                    })});
                    if(v_r){
                        (v_bb = v_U({v_bb, v_bbRect({(v_x - (v_L / V(2))), (v_y - (v_h / V(2))), (v_x + (v_L / V(2))), (v_y + (v_h / V(2)))})}));
                    }
                    return {};
                })});
                return v_bb;
            }
            V v_mt = v_mainLines({v_txt, v_W, v_H, V(11), V(6)});
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_Pm[L"font"_k], (v_W * V(0.7)), (v_H * V(0.3)), record({{L"track"_k, V(0.05)}, {L"lead"_k, V(1.15)}})}), (v_H * V(0.17))});
            V v_mm = root[L"measure"_k]({record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.05)}, {L"lead"_k, V(1.15)}})});
            V v_L = (v_mm[L"w"_k] + (v_size * V(1.6)));
            V v_h = (v_mm[L"h"_k] + (v_size * V(0.75)));
            if(V(v_Pm[L"variant"_k] == L"cross"_v)){
                V v_unit = string(([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k);
                V v_fs = (v_h * V(0.26));
                V v_L2 = minimum({(V(std::hypot((v_W).number(), (v_H).number())) * V(0.9)), ((root[L"measure"_k]({record({{L"text"_k, v_unit}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_fs}, {L"track"_k, V(0.1)}})})[L"w"_k] * V(1.3)) + (v_fs * V(6)))});
                v_strip({((v_W / V(2)) + (v_L * V(0.15))), ((v_H / V(2)) + (v_h * V(0.1))), ((-v_Pm[L"ang"_k]) * V(2.4)), v_L2, (v_h * V(0.5)), v_tapeC2, V(9), V(0), V(0.4), formula([=](Arguments args249) mutable -> V {
                    V v_cx2 = args249[0];
                    V v_cy2 = args249[1];
                    return v_env.invoke(L"draw"_k, {record({{L"text"_k, v_unit}, {L"font"_k, v_Pm[L"fs"_k]}, {L"size"_k, v_fs}, {L"track"_k, V(0.1)}, {L"x"_k, v_cx2}, {L"y"_k, v_cy2}, {L"color"_k, v_onCol({v_sc, v_tapeC2})}, {L"alpha"_k, v_out}, {L"ghost"_k, V(false)}})});
                })});
            }
            V v_r = v_strip({(v_W / V(2)), (v_H / V(2)), v_Pm[L"ang"_k], v_L, v_h, v_tapeC, V(0), V(0.06), V(0.34), formula([=](Arguments args250) mutable -> V {
                V v_cx2 = args250[0];
                V v_cy2 = args250[1];
                return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_mt}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx2}, {L"y"_k, v_cy2}, {L"track"_k, V(0.05)}, {L"lead"_k, V(1.15)}, {L"color"_k, v_txtC}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.1)})}})});
            })});
            if(v_Pm[L"piece"_k]){
                V v_ph = (v_h * V(0.42));
                V v_pl = (v_ph * V(2.6));
                V v_ex = ((v_W / V(2)) + ((V(std::cos(((v_Pm[L"ang"_k] * root[L"DEG"_k])).number())) * v_L) * V(0.5)));
                V v_ey = ((v_H / V(2)) + ((V(std::sin(((v_Pm[L"ang"_k] * root[L"DEG"_k])).number())) * v_L) * V(0.5)));
                V v_rom = v_romaOf({v_txt});
                V v_lab = (v_rom ? v_rom.invoke(L"slice"_k, {V(0), V(12)}) : (L"No."_v + string(((v_cut[L"line"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v})));
                v_strip({(v_ex - (v_ph * V(0.3))), (v_ey - (v_ph * V(0.4))), (v_Pm[L"ang"_k] - (V(38) * sign(([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"ang"_k])))), v_pl, v_ph, v_tapeC2, V(5), V(0.32), V(0.18), formula([=](Arguments args251) mutable -> V {
                    V v_cx2 = args251[0];
                    V v_cy2 = args251[1];
                    return v_env.invoke(L"draw"_k, {record({{L"text"_k, v_lab}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, minimum({(v_ph * V(0.34)), (((v_pl * V(0.7)) / maximum({V(3), v_lab[L"length"_k]})) * V(1.6))})}, {L"track"_k, V(0.12)}, {L"x"_k, v_cx2}, {L"y"_k, v_cy2}, {L"color"_k, v_onCol({v_sc, v_tapeC2})}, {L"alpha"_k, v_out}, {L"ghost"_k, V(false)}})});
                })});
            }
            return (v_r ? v_bbRect({((v_W / V(2)) - (v_L / V(2))), ((v_H / V(2)) - (v_h / V(2))), ((v_W / V(2)) + (v_L / V(2))), ((v_H / V(2)) + (v_h / V(2)))}) : V(nullptr));
        })}
    }), v_P});
}
}
