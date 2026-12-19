// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_waA
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_waA(V root){
    V v_getBB=deferred();
    V v_spot=deferred();
    V v_spotFit=deferred();
    V v_D=deferred();
    V v_cornerBox=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2waA"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_cl = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, assign({record({{L"wa"_k, V(true)}}), v_def}), v_P});
    });
    V v_fontsOf = formula([=](Arguments args2) mutable -> V {
        V v_st = args2[0];
        V v_roles = args2[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_fontPick = formula([=](Arguments args3) mutable -> V {
        V v_rng = args3[0];
        V v_st = args3[1];
        V v_heavy = args3[2];
        return (v_rng.invoke(L"chance"_k, {(v_heavy ? V(0.25) : V(0.4))}) ? L"brush"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, (v_heavy ? list({L"display"_v}) : list({L"serif"_v, L"display"_v}))})}));
    });
    V v_serifF = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return ([&](V t)->V{return bool(t) ? t : L"mincho"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"serif"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"serif"_k]));
    });
    V v_inE = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        V v_d = fallback(args5[1], V(0.4));
        V v_delay = fallback(args5[2], V(0));
        return v_E[L"outExpo"_k]({v_cl({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_inC = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        V v_d = fallback(args6[1], V(0.35));
        V v_delay = fallback(args6[2], V(0));
        return v_E[L"outCubic"_k]({v_cl({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_inB = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        V v_d = fallback(args7[1], V(0.4));
        V v_delay = fallback(args7[2], V(0));
        V v_s = fallback(args7[3], V(1.4));
        V v_k = v_cl({((v_env[L"lt"_k] - v_delay) / v_d)});
        return (V(v_k <= V(0)) ? V(0) : (V(v_k >= V(1)) ? V(1) : v_E[L"outBack"_k]({v_k, v_s})));
    });
    V v_outK = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_hasLatin = formula([=](Arguments args9) mutable -> V {
        V v_t = args9[0];
        return regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_t});
    });
    V v_strip = formula([=](Arguments args10) mutable -> V {
        V v_t = args10[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_flat = formula([=](Arguments args11) mutable -> V {
        V v_t = args11[0];
        return (v_hasLatin({v_t}) ? string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}) : v_strip({v_t}));
    });
    V v_miAt = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        V v_t = args12[1];
        return (maximum({V(0), v_t}) / maximum({V(0.005), ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_env[L"cut"_k][L"stagger"_k])}));
    });
    V v_KNUM = L"〇一二三四五六七八九"_v;
    V v_kanjiNum = formula([=](Arguments args13) mutable -> V {
        V v_n = args13[0];
        (v_n = maximum({V(0), (v_n | V(0))}));
        if(V(v_n < V(10))){
            return v_KNUM[v_n];
        }
        if(V(v_n < V(20))){
            return (L"十"_v + ((v_n % V(10)) ? v_KNUM[(v_n % V(10))] : L""_v));
        }
        if(V(v_n < V(100))){
            return ((v_KNUM[V(std::floor(((v_n / V(10))).number()))] + L"十"_v) + ((v_n % V(10)) ? v_KNUM[(v_n % V(10))] : L""_v));
        }
        return string(v_n);
    });
    V v_splitL = formula([=](Arguments args14) mutable -> V {
        V v_t = args14[0];
        V v_per = args14[1];
        V v_ls = root[L"splitLines"_k]({string(v_t), maximum({V(1), v_per})}).invoke(L"split"_k, {L"\n"_v});
        V v_out = list({});
        V sourceentry15 = v_ls;
        for(V entry15 : sourceentry15.each()){
            verifyBudget();
            V v_l = entry15;
            if(([&](V t)->V{return bool(t) ? flatten({v_l}).invoke(L"every"_k, {formula([&](Arguments args16) mutable -> V {
                V v_c = args16[0];
                return ([&](V t)->V{return bool(t) ? t : V(v_c == L" "_v);})(root[L"isPunct"_k]({v_c}));
            })}) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_l);
            }else{
                v_out.invoke(L"push"_k, {v_l});
            }
        }
        return v_out.invoke(L"join"_k, {L"\n"_v});
    });
    V v_linesOf = formula([=](Arguments args17) mutable -> V {
        V v_t = args17[0];
        V v_L = args17[1];
        V v_s = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k);
        V v_n = flatten({v_s})[L"length"_k];
        return (V(v_L <= V(1)) ? v_s : v_splitL({v_s, V(std::ceil(((v_n / v_L)).number()))}));
    });
    V v_toLines = formula([=](Arguments args18) mutable -> V {
        V v_t = args18[0];
        V v_L = args18[1];
        return v_linesOf({v_t, v_L}).invoke(L"split"_k, {L"\n"_v}).invoke(L"filter"_k, {formula([&](Arguments args19) mutable -> V {
            V v_s = args19[0];
            return v_s.invoke(L"trim"_k)[L"length"_k];
        })});
    });
    V v_fitBox = formula([=](Arguments args20) mutable -> V {
        V v_text = args20[0];
        V v_font = args20[1];
        V v_bw = args20[2];
        V v_bh = args20[3];
        V v_o = fallback(args20[4], record());
        V v_maxL = fallback(args20[5], V(4));
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        V v_n = flatten({v_t})[L"length"_k];
        V v_best = V(nullptr);
        for(V v_L = V(1); V(v_L <= minimum({v_maxL, maximum({V(1), v_n})})); (v_L++)){
            verifyBudget();
            V v_tt = v_linesOf({v_t, v_L});
            if(([&](V t)->V{return bool(t) ? v_best : t;})(V(v_tt.invoke(L"split"_k, {L"\n"_v})[L"length"_k] < v_L))){
                continue;
            }
            V v_s = root[L"fitSize"_k]({v_tt, v_font, v_bw, v_bh, v_o});
            if(([&](V t)->V{return bool(t) ? t : V(v_s > (v_best[L"size"_k] * V(1.04)));})(V(!v_best))){
                (v_best = record({{L"text"_k, v_tt}, {L"size"_k, v_s}}));
            }
        }
        return ([&](V t)->V{return bool(t) ? t : record({{L"text"_k, v_t}, {L"size"_k, V(10)}});})(v_best);
    });
    V v_fitMain = formula([=](Arguments args21) mutable -> V {
        V v_env = args21[0];
        V v_text = args21[1];
        V v_font = args21[2];
        V v_x = args21[3];
        V v_y = args21[4];
        V v_bw = args21[5];
        V v_bh = args21[6];
        V v_color = args21[7];
        V v_o = args21[8];
        V v_maxL = fallback(args21[9], V(3));
        V v_cap = fallback(args21[10], V(1000000000));
        V v_extra = args21[11];
        V v_oo = assign({record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_o)});
        V v_f = v_fitBox({v_text, v_font, v_bw, v_bh, v_oo, v_maxL});
        return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_font}, {L"size"_k, minimum({v_f[L"size"_k], v_cap})}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_color}}), v_oo, ([&](V t)->V{return bool(t) ? t : record();})(v_extra)})});
    });
    V v_VO = record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.35)}, {L"track"_k, V(0.06)}});
    V v_fitMainV = formula([=](Arguments args22) mutable -> V {
        V v_env = args22[0];
        V v_text = args22[1];
        V v_font = args22[2];
        V v_x = args22[3];
        V v_y = args22[4];
        V v_bw = args22[5];
        V v_bh = args22[6];
        V v_color = args22[7];
        V v_maxC = fallback(args22[8], V(2));
        V v_cap = fallback(args22[9], V(1000000000));
        V v_extra = args22[10];
        V v_f = v_fitBox({v_flat({v_text}), v_font, v_bw, v_bh, v_VO, v_maxC});
        return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_font}, {L"size"_k, minimum({v_f[L"size"_k], v_cap})}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_color}}), v_VO, ([&](V t)->V{return bool(t) ? t : record();})(v_extra)})});
    });
    V v_PAL = formula([=](Arguments args23) mutable -> V {
        V v_sc = args23[0];
        return list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"sub"_k], v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"dim"_k]}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
    });
    V v_lightest = formula([=](Arguments args24) mutable -> V {
        V v_sc = args24[0];
        return v_PAL({v_sc}).invoke(L"reduce"_k, {formula([&](Arguments args25) mutable -> V {
            V v_a = args25[0];
            V v_c = args25[1];
            return (V(root[L"lum"_k]({v_c}) > root[L"lum"_k]({v_a})) ? v_c : v_a);
        })});
    });
    V v_darkest = formula([=](Arguments args26) mutable -> V {
        V v_sc = args26[0];
        return v_PAL({v_sc}).invoke(L"reduce"_k, {formula([&](Arguments args27) mutable -> V {
            V v_a = args27[0];
            V v_c = args27[1];
            return (V(root[L"lum"_k]({v_c}) < root[L"lum"_k]({v_a})) ? v_c : v_a);
        })});
    });
    V v_onCol = formula([=](Arguments args28) mutable -> V {
        V v_sc = args28[0];
        V v_fill = args28[1];
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry29 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"sub"_k]});
        for(V entry29 : sourceentry29.each()){
            verifyBudget();
            V v_c = entry29;
            if(([&](V t)->V{return bool(t) ? t : V(v_c == v_fill);})(V(!v_c))){
                continue;
            }
            V v_k = root[L"contrast"_k]({v_c, v_fill});
            if(V(v_k > v_bv)){
                (v_bv = v_k);
                (v_best = v_c);
            }
        }
        return (V(v_bv >= V(3)) ? v_best : (V(root[L"lum"_k]({v_fill}) > V(0.45)) ? L"#000"_v : L"#fff"_v));
    });
    V v_plateCol = formula([=](Arguments args30) mutable -> V {
        V v_sc = args30[0];
        V v_pref = args30[1];
        V v_against = args30[2];
        V v_min = fallback(args30[3], V(1.6));
        V v_b = ([&](V t)->V{return bool(t) ? t : v_sc[L"bg"_k];})(v_against);
        V sourceentry31 = v_pref;
        for(V entry31 : sourceentry31.each()){
            verifyBudget();
            V v_c = entry31;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_b}) >= v_min) : t;})(v_c)){
                return v_c;
            }
        }
        return (V(root[L"contrast"_k]({v_sc[L"fg"_k], v_b}) >= root[L"contrast"_k]({v_sc[L"bg"_k], v_b})) ? v_sc[L"fg"_k] : v_sc[L"bg"_k]);
    });
    V v_card = formula([=](Arguments args32) mutable -> V {
        V v_sc = args32[0];
        V v_fill = v_lightest({v_sc});
        V v_text = v_onCol({v_sc, v_fill});
        return record({{L"fill"_k, v_fill}, {L"text"_k, v_text}, {L"acc"_k, v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k]}), v_fill, V(2)})}, {L"faint"_k, root[L"mix"_k]({v_fill, v_text, V(0.2)})}, {L"line"_k, root[L"mix"_k]({v_fill, v_text, V(0.4)})}});
    });
    V v_woodOf = formula([=](Arguments args33) mutable -> V {
        V v_sc = args33[0];
        V v_w = root[L"mix"_k]({v_darkest({v_sc}), v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"sub"_k]})}), V(0.35)});
        return (V(root[L"contrast"_k]({v_w, v_sc[L"bg"_k]}) >= V(1.35)) ? v_w : root[L"mix"_k]({v_w, v_sc[L"fg"_k], V(0.4)}));
    });
    V v_G = formula([=](Arguments args34) mutable -> V {
        V v_env = args34[0];
        V v_a = args34[1];
        return record({
            {L"a"_k, v_a},
            {L"r"_k, formula([=](Arguments args35) mutable -> V {
                V v_x = args35[0];
                V v_y = args35[1];
                V v_w = args35[2];
                V v_h = args35[3];
                V v_c = args35[4];
                V v_k = fallback(args35[5], V(1));
                if(([&](V t)->V{return bool(t) ? V(v_h > V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_w > V(0)) : t;})(V((v_a * v_k) > V(0.003))))){
                    v_env.invoke(L"rect"_k, {v_x, v_y, v_w, v_h, v_c, (v_a * v_k), V(false)});
                }
                return {};
            })},
            {L"rr"_k, formula([=](Arguments args36) mutable -> V {
                V v_x = args36[0];
                V v_y = args36[1];
                V v_w = args36[2];
                V v_h = args36[3];
                V v_rad = args36[4];
                V v_c = args36[5];
                V v_k = fallback(args36[6], V(1));
                if(([&](V t)->V{return bool(t) ? V(v_h > V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_w > V(0)) : t;})(V((v_a * v_k) > V(0.003))))){
                    v_env.invoke(L"rrect"_k, {v_x, v_y, v_w, v_h, v_rad, v_c, (v_a * v_k), V(false)});
                }
                return {};
            })},
            {L"rs"_k, formula([=](Arguments args37) mutable -> V {
                V v_x = args37[0];
                V v_y = args37[1];
                V v_w = args37[2];
                V v_h = args37[3];
                V v_rad = args37[4];
                V v_c = args37[5];
                V v_lw = args37[6];
                V v_k = fallback(args37[7], V(1));
                if(([&](V t)->V{return bool(t) ? V(v_h > V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_w > V(0)) : t;})(V((v_a * v_k) > V(0.003))))){
                    v_env.invoke(L"rrect"_k, {v_x, v_y, v_w, v_h, v_rad, V(nullptr), (v_a * v_k), V(false), v_c, v_lw});
                }
                return {};
            })},
            {L"c"_k, formula([=](Arguments args38) mutable -> V {
                V v_x = args38[0];
                V v_y = args38[1];
                V v_r = args38[2];
                V v_c = args38[3];
                V v_k = fallback(args38[4], V(1));
                if(([&](V t)->V{return bool(t) ? V(v_r > V(0)) : t;})(V((v_a * v_k) > V(0.003)))){
                    v_env.invoke(L"circle"_k, {v_x, v_y, v_r, v_c, V(nullptr), V(1), (v_a * v_k), V(false)});
                }
                return {};
            })},
            {L"cs"_k, formula([=](Arguments args39) mutable -> V {
                V v_x = args39[0];
                V v_y = args39[1];
                V v_r = args39[2];
                V v_c = args39[3];
                V v_lw = args39[4];
                V v_k = fallback(args39[5], V(1));
                if(([&](V t)->V{return bool(t) ? V(v_r > V(0)) : t;})(V((v_a * v_k) > V(0.003)))){
                    v_env.invoke(L"circle"_k, {v_x, v_y, v_r, V(nullptr), v_c, v_lw, (v_a * v_k), V(false)});
                }
                return {};
            })},
            {L"l"_k, formula([=](Arguments args40) mutable -> V {
                V v_x0 = args40[0];
                V v_y0 = args40[1];
                V v_x1 = args40[2];
                V v_y1 = args40[3];
                V v_c = args40[4];
                V v_lw = args40[5];
                V v_k = fallback(args40[6], V(1));
                if(V((v_a * v_k) > V(0.003))){
                    v_env.invoke(L"line"_k, {list({list({v_x0, v_y0}), list({v_x1, v_y1})}), v_c, v_lw, (v_a * v_k), V(false)});
                }
                return {};
            })},
            {L"pl"_k, formula([=](Arguments args41) mutable -> V {
                V v_pts = args41[0];
                V v_c = args41[1];
                V v_lw = args41[2];
                V v_k = fallback(args41[3], V(1));
                if(([&](V t)->V{return bool(t) ? V(v_pts[L"length"_k] > V(1)) : t;})(V((v_a * v_k) > V(0.003)))){
                    v_env.invoke(L"line"_k, {v_pts, v_c, v_lw, (v_a * v_k), V(false)});
                }
                return {};
            })},
            {L"p"_k, formula([=](Arguments args42) mutable -> V {
                V v_pts = args42[0];
                V v_c = args42[1];
                V v_k = fallback(args42[2], V(1));
                if(([&](V t)->V{return bool(t) ? V(v_pts[L"length"_k] > V(2)) : t;})(V((v_a * v_k) > V(0.003)))){
                    v_env.invoke(L"poly"_k, {v_pts, v_c, (v_a * v_k), V(false)});
                }
                return {};
            })},
            {L"t"_k, formula([=](Arguments args43) mutable -> V {
                V v_text = args43[0];
                V v_x = args43[1];
                V v_y = args43[2];
                V v_o = fallback(args43[3], record());
                V v_al = (v_a * ([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k]));
                if(V(v_al > V(0.003))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_serifF({v_env});})(v_o[L"font"_k])}, {L"size"_k, ([&](V t)->V{return bool(t) ? t : V(20);})(v_o[L"size"_k])}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"center"_v;})(v_o[L"align"_k])}, {L"track"_k, ([&](V t)->V{return t.present() ? t : V(0.08);})(v_o[L"track"_k])}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"sub"_k];})(v_o[L"color"_k])}, {L"alpha"_k, v_al}, {L"vertical"_k, V(!V(!v_o[L"vertical"_k]))}, {L"ghost"_k, V(false)}, {L"plain"_k, V(true)}})});
                }
                return {};
            })}
        });
    });
    V v_MP = formula([=](Arguments args44) mutable -> V {
        V v_env = args44[0];
        V v_a = args44[1];
        V v_fn = args44[2];
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.003));})(V(v_env[L"pass"_k] != L"main"_v))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_a}));
        {OnExit cleanup45{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({v_ctx});
        }}
        return {};
    });
    V v_pose = formula([=](Arguments args46) mutable -> V {
        V v_env = args46[0];
        V v_cx = args46[1];
        V v_cy = args46[2];
        V v_t = args46[3];
        V v_fn = args46[4];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {(v_cx + ([&](V t)->V{return bool(t) ? t : V(0);})(v_t[L"dx"_k])), (v_cy + ([&](V t)->V{return bool(t) ? t : V(0);})(v_t[L"dy"_k]))});
        if(v_t[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_t[L"rot"_k] * v_DEG)});
        }
        if(V((v_t[L"s"_k]).present())){
            v_ctx.invoke(L"scale"_k, {maximum({V(0.001), v_t[L"s"_k]}), maximum({V(0.001), v_t[L"s"_k]})});
        }
        v_ctx.invoke(L"translate"_k, {(-v_cx), (-v_cy)});
        V v_r;
        {OnExit cleanup47{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            (v_r = v_fn({}));
        }}
        return v_r;
    });
    V v_base = formula([=](Arguments args48) mutable -> V {
        V v_env = args48[0];
        V v_cut = v_env[L"cut"_k];
        V v_W = v_env[L"W"_k];
        V v_H = v_env[L"H"_k];
        return record({{L"W"_k, v_W}, {L"H"_k, v_H}, {L"sc"_k, v_env[L"sc"_k]}, {L"cut"_k, v_cut}, {L"Pm"_k, ([&](V t)->V{return bool(t) ? t : record();})(v_cut[L"params"_k])}, {L"lt"_k, v_env[L"lt"_k]}, {L"M"_k, minimum({v_W, v_H})}, {L"port"_k, V(v_H > (v_W * V(1.08)))}, {L"txt"_k, string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k])).invoke(L"trim"_k)}, {L"out"_k, v_outK({v_env})}, {L"lw"_k, maximum({V(1), (minimum({v_W, v_H}) * V(0.0016))})}, {L"no"_k, ((v_cut[L"line"_k] | V(0)) + V(1))}, {L"mo"_k, (v_env[L"fx"_k] ? v_env[L"fx"_k][L"motion"_k] : V(0.6))}});
    });
    V v_FIT = formula([=](Arguments args49) mutable -> V {
        V v_n = args49[0];
        return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
    });
    V v_UB = formula([=](Arguments args50) mutable -> V {
        V v_a = args50[0];
        V v_b = args50[1];
        return root[L"unionBB"_k]({v_a, v_b});
    });
    V v_arcP = formula([=](Arguments args51) mutable -> V {
        V v_cx = args51[0];
        V v_cy = args51[1];
        V v_rx = args51[2];
        V v_ry = args51[3];
        V v_a0 = args51[4];
        V v_a1 = args51[5];
        V v_n = fallback(args51[6], V(20));
        V v_o = list({});
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_a = (v_lerp({v_a0, v_a1, (v_i / v_n)}) * v_DEG);
            v_o.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_rx)), (v_cy + (V(std::sin((v_a).number())) * v_ry))})});
        }
        return v_o;
    });
    v_reg({L"wzByobu"_v, record({
        {L"name"_k, L"屏風"_v},
        {L"en"_k, L"Folding Screen"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args52) mutable -> V {
            V v_rng = args52[0];
            V v_cut = args52[1];
            V v_st = args52[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(4), V(6), V(6)})})}, {L"look"_k, v_rng.invoke(L"pick"_k, {list({L"gold"_v, L"plain"_v, L"hills"_v})})}, {L"sun"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args53) mutable -> V {
            V v_env = args53[0];
            V item54 = v_base({v_env});
            V v_W = item54[L"W"_k];
            V v_H = item54[L"H"_k];
            V v_sc = item54[L"sc"_k];
            V v_cut = item54[L"cut"_k];
            V v_Pm = item54[L"Pm"_k];
            V v_M = item54[L"M"_k];
            V v_port = item54[L"port"_k];
            V v_txt = item54[L"txt"_k];
            V v_lw = item54[L"lw"_k];
            V v_n = (v_port ? V(4) : ([&](V t)->V{return bool(t) ? t : V(6);})(v_Pm[L"n"_k]));
            V v_sw = (v_W * (v_port ? V(0.92) : V(0.86)));
            V v_sh = (v_port ? (v_H * V(0.44)) : (v_H * V(0.6)));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_C = v_card({v_sc});
            V v_gold = V(v_Pm[L"look"_k] == L"gold"_v);
            V v_fill = (v_gold ? root[L"mix"_k]({v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}), v_sc[L"bg"_k], V(1.3)}), v_C[L"fill"_k], V(0.35)}) : v_C[L"fill"_k]);
            V v_ink = v_onCol({v_sc, v_fill});
            V v_shade = root[L"mix"_k]({v_fill, v_ink, V(0.13)});
            V v_rim = root[L"mix"_k]({v_fill, v_ink, V(0.82)});
            V v_faint = root[L"mix"_k]({v_fill, v_ink, V(0.17)});
            V v_open = (v_E[L"inOutCubic"_k]({v_cl({(v_env[L"lt"_k] / V(0.55))})}) * (V(1) - v_E[L"inOutCubic"_k]({v_cl({(v_env[L"pOut"_k] / V(0.9))})})));
            V v_a = (v_inC({v_env, V(0.15)}) * (V(1) - v_cl({((v_env[L"pOut"_k] - V(0.75)) / V(0.25))})));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_g = v_G({v_env, v_a});
            V v_ww = (v_sw * v_lerp({V(0.1), V(1), v_open}));
            V v_fold = ((v_M * V(0.02)) * v_lerp({V(3.2), V(1), v_open}));
            V v_X = list({});
            V v_T = list({});
            V v_B = list({});
            for(V v_j = V(0); V(v_j <= v_n); (v_j++)){
                verifyBudget();
                V v_k = (((v_j % V(2)) ? V(1) : (-V(1))) * v_fold);
                v_X.invoke(L"push"_k, {((v_cx - (v_ww / V(2))) + ((v_ww * v_j) / v_n))});
                v_T.invoke(L"push"_k, {((v_cy - (v_sh / V(2))) - v_k)});
                v_B.invoke(L"push"_k, {((v_cy + (v_sh / V(2))) + v_k)});
            }
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_g.invoke(L"p"_k, {list({list({v_X[v_i], v_T[v_i]}), list({v_X[(v_i + V(1))], v_T[(v_i + V(1))]}), list({v_X[(v_i + V(1))], v_B[(v_i + V(1))]}), list({v_X[v_i], v_B[v_i]})}), ((v_i % V(2)) ? v_shade : v_fill)});
                if(v_gold){
                    V sourceentry55 = list({(V(1) / V(3)), (V(2) / V(3))});
                    for(V entry55 : sourceentry55.each()){
                        verifyBudget();
                        V v_f = entry55;
                        v_g.invoke(L"l"_k, {v_X[v_i], v_lerp({v_T[v_i], v_B[v_i], v_f}), v_X[(v_i + V(1))], v_lerp({v_T[(v_i + V(1))], v_B[(v_i + V(1))], v_f}), v_faint, (v_lw * V(1.5))});
                    }
                    v_g.invoke(L"l"_k, {((v_X[v_i] + v_X[(v_i + V(1))]) / V(2)), ((v_T[v_i] + v_T[(v_i + V(1))]) / V(2)), ((v_X[v_i] + v_X[(v_i + V(1))]) / V(2)), ((v_B[v_i] + v_B[(v_i + V(1))]) / V(2)), v_faint, (v_lw * V(1.5))});
                }
                if(V(v_Pm[L"look"_k] == L"hills"_v)){
                    V v_h0 = (v_B[v_i] - (v_sh * (V(0.08) + (V(0.2) * root[L"r"_k]({v_cut[L"seed"_k], v_i, V(7)})))));
                    V v_h1 = (v_B[(v_i + V(1))] - (v_sh * (V(0.08) + (V(0.2) * root[L"r"_k]({v_cut[L"seed"_k], (v_i + V(1)), V(7)})))));
                    V v_hm = (minimum({v_h0, v_h1}) - ((v_sh * V(0.07)) * root[L"r"_k]({v_cut[L"seed"_k], v_i, V(9)})));
                    v_g.invoke(L"p"_k, {list({list({v_X[v_i], v_h0}), list({((v_X[v_i] + v_X[(v_i + V(1))]) / V(2)), v_hm}), list({v_X[(v_i + V(1))], v_h1}), list({v_X[(v_i + V(1))], v_B[(v_i + V(1))]}), list({v_X[v_i], v_B[v_i]})}), v_faint, V(1.2)});
                }
            }
            if(([&](V t)->V{return bool(t) ? V(v_Pm[L"look"_k] != L"gold"_v) : t;})(v_Pm[L"sun"_k])){
                v_g.invoke(L"c"_k, {v_lerp({v_X[V(0)], v_X[v_n], V(0.82)}), (v_cy - (v_sh * V(0.33))), ((v_sh * V(0.065)) * v_open), v_C[L"acc"_k], V(0.85)});
            }
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_g.invoke(L"pl"_k, {list({list({v_X[v_i], v_T[v_i]}), list({v_X[(v_i + V(1))], v_T[(v_i + V(1))]}), list({v_X[(v_i + V(1))], v_B[(v_i + V(1))]}), list({v_X[v_i], v_B[v_i]}), list({v_X[v_i], v_T[v_i]})}), v_rim, (v_M * V(0.007))});
            }
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, v_cy, (v_sw * V(0.84)), (v_sh * V(0.5)), v_ink, V(nullptr), (v_port ? V(3) : V(2)), (v_sh * V(0.4)), record({{L"mi"_k, v_miAt({v_env, V(0.3)})}})});
        })}
    })});
    v_reg({L"wzNobori"_v, record({
        {L"name"_k, L"のぼり旗"_v},
        {L"en"_k, L"Banner Flags"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"ae"_k, L"vcols"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"portrait"_k, V(1.2)},
        {L"plan"_k, formula([=](Arguments args56) mutable -> V {
            V v_rng = args56[0];
            V v_cut = args56[1];
            V v_st = args56[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st, V(true)})}, {L"multi"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"paper"_v})})}, {L"sway"_k, v_rng.invoke(L"range"_k, {V(0.7), V(1.3)})}, {L"band"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args57) mutable -> V {
            V v_env = args57[0];
            V item58 = v_base({v_env});
            V v_W = item58[L"W"_k];
            V v_H = item58[L"H"_k];
            V v_sc = item58[L"sc"_k];
            V v_cut = item58[L"cut"_k];
            V v_Pm = item58[L"Pm"_k];
            V v_M = item58[L"M"_k];
            V v_port = item58[L"port"_k];
            V v_txt = item58[L"txt"_k];
            V v_lw = item58[L"lw"_k];
            V v_out = item58[L"out"_k];
            V v_mo = item58[L"mo"_k];
            V v_t0 = v_flat({v_txt});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_want = (v_port ? (([&](V t)->V{return bool(t) ? v_Pm[L"multi"_k] : t;})(V(v_n > V(10))) ? V(2) : V(1)) : (V(!v_Pm[L"multi"_k]) ? V(1) : (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(9)) ? V(2) : V(3)))));
            V v_parts = (V(v_want == V(1)) ? list({v_t0}) : v_toLines({v_t0, v_want}));
            V v_nb = v_parts[L"length"_k];
            V v_ltr = v_hasLatin({v_t0});
            V v_bh = (v_H * V(0.78));
            V v_y0 = (v_H * V(0.1));
            V v_gap = (v_M * V(0.07));
            V v_tk = (v_M * V(0.012));
            V v_bw = (V(v_nb == V(1)) ? minimum({(v_W * V(0.44)), (v_bh * V(0.36))}) : minimum({(((v_W * V(0.86)) - (v_gap * (v_nb - V(1)))) / v_nb), (v_bh * V(0.27))}));
            V v_tot = ((v_nb * v_bw) + ((v_nb - V(1)) * v_gap));
            V v_C = v_card({v_sc});
            V v_pap = (V(root[L"contrast"_k]({v_C[L"fill"_k], v_sc[L"bg"_k]}) >= V(1.3)) ? v_C[L"fill"_k] : v_plateCol({v_sc, list({v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"sub"_k]}), v_sc[L"bg"_k], V(1.3)}));
            V v_cA = (V(v_Pm[L"col"_k] == L"paper"_v) ? v_pap : v_plateCol({v_sc, (V(v_Pm[L"col"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"fg"_k]}))}));
            V v_cB = (V(v_Pm[L"col"_k] == L"paper"_v) ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}).invoke(L"filter"_k, {formula([&](Arguments args59) mutable -> V {
                V v_c = args59[0];
                return V(v_c != v_pap);
            })})}) : (V(v_pap == v_cA) ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"sub"_k]}).invoke(L"filter"_k, {formula([&](Arguments args60) mutable -> V {
                V v_c = args60[0];
                return V(v_c != v_cA);
            })})}) : v_pap));
            V v_pole = v_woodOf({v_sc});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.15)}) * v_out)});
            V v_bb = V(nullptr);
            for(V v_k = V(0); V(v_k < v_nb); (v_k++)){
                verifyBudget();
                V v_i = (v_ltr ? v_k : ((v_nb - V(1)) - v_k));
                V v_xl = ((((v_W - v_tot) / V(2)) + (v_i * (v_bw + v_gap))) + v_tk);
                V v_xr = ((v_xl + v_bw) - v_tk);
                V v_e = v_inE({v_env, V(0.55), (v_k * V(0.09))});
                V v_fill = ((v_k % V(2)) ? v_cB : v_cA);
                V v_on = v_onCol({v_sc, v_fill});
                V v_hh = (v_bh * v_e);
                V v_pts = list({list({v_xl, v_y0})});
                for(V v_s = V(0); V(v_s <= V(10)); (v_s++)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({(v_xr + ((((V(std::sin((((((v_env[L"ltb"_k] * V(1.7)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"sway"_k])) + (v_s * V(0.75))) + (v_k * V(1.3)))).number())) * v_bw) * V(0.035)) * v_mo) * (v_s / V(10)))), (v_y0 + ((v_hh * v_s) / V(10)))})});
                }
                v_pts.invoke(L"push"_k, {list({v_xl, (v_y0 + v_hh)})});
                v_g.invoke(L"r"_k, {(v_xl - (v_tk * V(2.2))), v_lerp({(v_H * V(0.99)), (v_y0 - (v_M * V(0.045))), v_inE({v_env, V(0.45), (v_k * V(0.07))})}), v_tk, v_H, v_pole});
                v_g.invoke(L"r"_k, {(v_xl - (v_tk * V(2.2))), (v_y0 - (v_tk * V(1.6))), ((v_bw + (v_tk * V(1.2))) * v_e), (v_tk * V(0.8)), v_pole});
                v_g.invoke(L"c"_k, {(v_xl - (v_tk * V(1.7))), (v_y0 - (v_M * V(0.045))), ((v_tk * V(1.1)) * v_e), v_pole});
                v_g.invoke(L"p"_k, {v_pts, v_fill});
                for(V v_s = V(0); V(v_s < V(6)); (v_s++)){
                    verifyBudget();
                    v_g.invoke(L"r"_k, {(v_xl - (v_tk * V(2.6))), ((v_y0 + ((v_hh * (v_s + V(0.5))) / V(6))) - (v_tk * V(0.9))), (v_tk * V(2.8)), (v_tk * V(1.8)), v_fill});
                }
                for(V v_s = V(0); V(v_s < V(3)); (v_s++)){
                    verifyBudget();
                    v_g.invoke(L"r"_k, {((v_xl + ((((v_bw - v_tk) * v_e) * (v_s + V(0.5))) / V(3))) - (v_tk * V(0.9))), (v_y0 - (v_tk * V(2.2))), (v_tk * V(1.8)), (v_tk * V(2.6)), v_fill});
                }
                if(v_Pm[L"band"_k]){
                    v_g.invoke(L"r"_k, {v_xl, (v_y0 + (v_hh * V(0.045))), (v_bw - (v_tk * V(1.6))), (v_hh * V(0.012)), v_on, V(0.85)});
                    v_g.invoke(L"r"_k, {v_xl, (v_y0 + (v_hh * V(0.925))), (v_bw - (v_tk * V(1.6))), (v_hh * V(0.03)), v_on, V(0.85)});
                }
                (v_bb = v_UB({v_bb, v_fitMainV({v_env, v_parts[v_k], v_Pm[L"font"_k], (((v_xl + v_xr) / V(2)) - (v_tk * V(0.3))), (v_y0 + (v_bh * V(0.49))), (v_bw * V(0.66)), (v_bh * V(0.76)), v_on, (([&](V t)->V{return bool(t) ? t : V(root[L"glyphCount"_k]({v_parts[v_k]}) > V(6));})(V(v_nb == V(1))) ? V(2) : V(1)), (v_bw * V(0.6)), record({{L"mi"_k, (v_miAt({v_env, (V(0.18) + (v_k * V(0.1)))}) + v_k)}})})}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"wzSenjafuda"_v, record({
        {L"name"_k, L"千社札"_v},
        {L"en"_k, L"Votive Stickers"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"enterBias"_k, record({{L"pop"_k, V(1.5)}, {L"cut"_k, V(1.4)}, {L"blur"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args61) mutable -> V {
            V v_rng = args61[0];
            V v_cut = args61[1];
            V v_st = args61[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st, V(true)})}, {L"inv"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"tilt"_k, list({v_rng.invoke(L"range"_k, {(-V(4)), V(4)}), v_rng.invoke(L"range"_k, {(-V(4)), V(4)}), v_rng.invoke(L"range"_k, {(-V(4)), V(4)})})}, {L"dy"_k, list({v_rng.invoke(L"range"_k, {(-V(1)), V(1)}), v_rng.invoke(L"range"_k, {(-V(1)), V(1)}), v_rng.invoke(L"range"_k, {(-V(1)), V(1)})})}, {L"head"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V item63 = v_base({v_env});
            V v_W = item63[L"W"_k];
            V v_H = item63[L"H"_k];
            V v_sc = item63[L"sc"_k];
            V v_Pm = item63[L"Pm"_k];
            V v_M = item63[L"M"_k];
            V v_port = item63[L"port"_k];
            V v_txt = item63[L"txt"_k];
            V v_out = item63[L"out"_k];
            V v_no = item63[L"no"_k];
            V v_t0 = v_flat({v_txt});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_want = (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(8)) ? V(2) : (v_port ? V(2) : V(3))));
            V v_parts = v_toLines({v_t0, v_want});
            V v_k = v_parts[L"length"_k];
            V v_ltr = v_hasLatin({v_t0});
            V v_sh = (v_H * (v_port ? V(0.6) : V(0.74)));
            V v_gap = (v_M * V(0.03));
            V v_sw = minimum({(v_sh * V(0.36)), (((v_W * V(0.86)) - (v_gap * (v_k - V(1)))) / v_k)});
            V v_tot = ((v_k * v_sw) + ((v_k - V(1)) * v_gap));
            V v_C = v_card({v_sc});
            V v_tilt = ([&](V t)->V{return bool(t) ? t : list({V(0), V(0), V(0)});})(v_Pm[L"tilt"_k]);
            V v_dys = ([&](V t)->V{return bool(t) ? t : list({V(0), V(0), V(0)});})(v_Pm[L"dy"_k]);
            V v_bb = V(nullptr);
            for(V v_j = V(0); V(v_j < v_k); (v_j++)){
                verifyBudget();
                V v_i = (v_ltr ? v_j : ((v_k - V(1)) - v_j));
                V v_cx = ((((v_W - v_tot) / V(2)) + (v_i * (v_sw + v_gap))) + (v_sw / V(2)));
                V v_cy = ((v_H / V(2)) + ((v_dys[(v_j % V(3))] * v_H) * V(0.025)));
                V v_e = v_inB({v_env, V(0.38), (v_j * V(0.14)), V(1.6)});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_inv = ([&](V t)->V{return bool(t) ? V((v_j % V(2)) == V(1)) : t;})(v_Pm[L"inv"_k]);
                V v_fill = (v_inv ? v_C[L"text"_k] : v_C[L"fill"_k]);
                V v_ink = (v_inv ? v_C[L"fill"_k] : v_C[L"text"_k]);
                V v_acc = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), v_fill, V(1.8)});
                V v_g = v_G({v_env, (v_cl({(v_e * V(2.5))}) * v_out)});
                V v_x0 = (v_cx - (v_sw / V(2)));
                V v_y0 = (v_cy - (v_sh / V(2)));
                V v_bd = (v_sw * V(0.05));
                V v_hd = (v_Pm[L"head"_k] ? (v_sw * V(0.5)) : V(0));
                V v_r = v_pose({v_env, v_cx, v_cy, record({{L"rot"_k, v_tilt[(v_j % V(3))]}, {L"s"_k, v_lerp({V(1.35), V(1), v_e})}}), formula([=](Arguments ) mutable -> V {
                    v_g.invoke(L"r"_k, {(v_x0 + (v_M * V(0.008))), (v_y0 + (v_M * V(0.01))), v_sw, v_sh, v_darkest({v_sc}), V(0.3)});
                    v_g.invoke(L"r"_k, {v_x0, v_y0, v_sw, v_sh, v_fill});
                    v_g.invoke(L"rs"_k, {(v_x0 + v_bd), (v_y0 + v_bd), (v_sw - (v_bd * V(2))), (v_sh - (v_bd * V(2))), V(0), v_ink, (v_bd * V(0.7))});
                    v_g.invoke(L"rs"_k, {(v_x0 + (v_bd * V(2.1))), (v_y0 + (v_bd * V(2.1))), (v_sw - (v_bd * V(4.2))), (v_sh - (v_bd * V(4.2))), V(0), v_ink, maximum({V(1), (v_bd * V(0.16))})});
                    if(v_hd){
                        v_g.invoke(L"r"_k, {(v_x0 + (v_bd * V(2.1))), (v_y0 + (v_bd * V(2.1))), (v_sw - (v_bd * V(4.2))), v_hd, (V(v_j == V(0)) ? v_acc : v_ink)});
                        v_g.invoke(L"t"_k, {(V(v_j == V(0)) ? v_kanjiNum({v_no}) : L"・"_v), v_cx, ((v_y0 + (v_bd * V(2.1))) + (v_hd / V(2))), record({{L"size"_k, (v_hd * V(0.52))}, {L"color"_k, v_onCol({v_sc, (V(v_j == V(0)) ? v_acc : v_ink)})}, {L"track"_k, V(0)}})});
                    }
                    V v_ty = ((v_y0 + (v_bd * V(2.1))) + v_hd);
                    V v_th = ((v_sh - (v_bd * V(4.2))) - v_hd);
                    return v_fitMainV({v_env, v_parts[v_j], v_Pm[L"font"_k], v_cx, (v_ty + (v_th / V(2))), (v_sw * V(0.6)), (v_th * V(0.88)), v_ink, V(1), (v_sw * V(0.62)), record({{L"mi"_k, (v_miAt({v_env, ((v_j * V(0.14)) + V(0.08))}) + v_j)}, {L"noHold"_k, V(true)}})});
                })});
                (v_bb = v_UB({v_bb, v_r}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"wzAndon"_v, record({
        {L"name"_k, L"行灯"_v},
        {L"en"_k, L"Paper Floor Lamp"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"enterBias"_k, record({{L"blur"_k, V(1.5)}, {L"flicker"_k, V(1.6)}, {L"cut"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args65) mutable -> V {
            V v_rng = args65[0];
            V v_cut = args65[1];
            V v_st = args65[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"kind"_k, v_rng.invoke(L"pick"_k, {list({L"floor"_v, L"floor"_v, L"hang"_v})})}, {L"bars"_k, v_rng.invoke(L"int"_k, {V(5), V(8)})}});
        })},
        {L"render"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V item67 = v_base({v_env});
            V v_W = item67[L"W"_k];
            V v_H = item67[L"H"_k];
            V v_sc = item67[L"sc"_k];
            V v_cut = item67[L"cut"_k];
            V v_Pm = item67[L"Pm"_k];
            V v_M = item67[L"M"_k];
            V v_port = item67[L"port"_k];
            V v_txt = item67[L"txt"_k];
            V v_out = item67[L"out"_k];
            V v_lw = item67[L"lw"_k];
            V v_ww = (v_port ? (v_W * V(0.72)) : minimum({(v_W * V(0.62)), (v_H * V(1.15))}));
            V v_hh = (v_H * (v_port ? V(0.46) : V(0.5)));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H * (V(v_Pm[L"kind"_k] == L"hang"_v) ? V(0.53) : V(0.47)));
            V v_x0 = (v_cx - (v_ww / V(2)));
            V v_y0 = (v_cy - (v_hh / V(2)));
            V v_C = v_card({v_sc});
            V v_wood = v_woodOf({v_sc});
            V v_k = v_cl({(v_env[L"lt"_k] / V(0.6))});
            V v_lit = (((v_E[L"outCubic"_k]({v_k}) * (([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_cut[L"seed"_k], v_env[L"step"_k], V(3)}) < V(0.3)) : t;})(V(v_k < V(0.75))) ? V(0.45) : V(1))) * (V(0.94) + (V(0.06) * root[L"noise1"_k]({(v_env[L"ltb"_k] * V(3)), v_cut[L"seed"_k]})))) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            V v_paperC = root[L"mix"_k]({root[L"mix"_k]({v_C[L"fill"_k], v_sc[L"bg"_k], V(0.55)}), v_C[L"fill"_k], v_lit});
            V v_ink = v_onCol({v_sc, v_C[L"fill"_k]});
            V v_e = v_inE({v_env, V(0.45)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * (V(1) - v_cl({((v_env[L"pOut"_k] - V(0.6)) / V(0.4))})))});
            V v_fw = (v_M * V(0.016));
            return v_pose({v_env, v_cx, v_cy, record({{L"s"_k, (V(0.95) + (V(0.05) * v_e))}, {L"dy"_k, (((V(1) - v_e) * v_M) * V(0.025))}}), formula([=](Arguments ) mutable -> V {
                v_MP({v_env, ((v_g[L"a"_k] * v_lit) * V(0.9)), formula([=](Arguments args69) mutable -> V {
                    V v_ctx = args69[0];
                    V v_R = (maximum({v_ww, v_hh}) * V(0.95));
                    V v_gr = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, (v_hh * V(0.2)), v_cx, v_cy, v_R});
                    v_gr.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_C[L"acc"_k], V(0.3)})});
                    v_gr.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_C[L"acc"_k], V(0)})});
                    (v_ctx.at(L"fillStyle"_k) = v_gr);
                    v_ctx.invoke(L"fillRect"_k, {(v_cx - v_R), (v_cy - v_R), (v_R * V(2)), (v_R * V(2))});
                    return {};
                })});
                v_g.invoke(L"r"_k, {v_x0, v_y0, v_ww, v_hh, v_paperC});
                v_MP({v_env, (v_g[L"a"_k] * v_lit), formula([=](Arguments args70) mutable -> V {
                    V v_ctx = args70[0];
                    V v_gr = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, (v_y0 + (v_hh * V(0.8))), V(0), v_cx, (v_y0 + (v_hh * V(0.8))), (v_ww * V(0.6))});
                    v_gr.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_C[L"acc"_k], V(0.2)})});
                    v_gr.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_C[L"acc"_k], V(0)})});
                    (v_ctx.at(L"fillStyle"_k) = v_gr);
                    v_ctx.invoke(L"fillRect"_k, {v_x0, v_y0, v_ww, v_hh});
                    return {};
                })});
                V v_rl = (v_hh * V(0.1));
                V v_nb = (([&](V t)->V{return bool(t) ? t : V(6);})(v_Pm[L"bars"_k]) * (v_port ? V(1) : V(2)));
                V sourceentry71 = list({(v_y0 + v_rl), ((v_y0 + v_hh) - v_rl)});
                for(V entry71 : sourceentry71.each()){
                    verifyBudget();
                    V v_yy = entry71;
                    v_g.invoke(L"r"_k, {v_x0, (v_yy - (v_fw * V(0.25))), v_ww, (v_fw * V(0.5)), v_wood});
                }
                for(V v_i = V(1); V(v_i < v_nb); (v_i++)){
                    verifyBudget();
                    V v_xx = ((v_x0 + ((v_ww * v_i) / v_nb)) - (v_fw * V(0.2)));
                    v_g.invoke(L"r"_k, {v_xx, v_y0, (v_fw * V(0.4)), v_rl, v_wood});
                    v_g.invoke(L"r"_k, {v_xx, ((v_y0 + v_hh) - v_rl), (v_fw * V(0.4)), v_rl, v_wood});
                }
                v_g.invoke(L"r"_k, {(v_x0 - v_fw), (v_y0 - v_fw), v_fw, (v_hh + (v_fw * V(2))), v_wood});
                v_g.invoke(L"r"_k, {(v_x0 + v_ww), (v_y0 - v_fw), v_fw, (v_hh + (v_fw * V(2))), v_wood});
                v_g.invoke(L"r"_k, {(v_x0 - (v_fw * V(2.6))), (v_y0 - (v_fw * V(2.4))), (v_ww + (v_fw * V(5.2))), (v_fw * V(1.8)), v_wood});
                v_g.invoke(L"r"_k, {(v_x0 - (v_fw * V(2))), ((v_y0 + v_hh) + (v_fw * V(0.4))), (v_ww + (v_fw * V(4))), (v_fw * V(1.6)), v_wood});
                if(V(v_Pm[L"kind"_k] == L"hang"_v)){
                    v_g.invoke(L"pl"_k, {list({list({(v_x0 + (v_ww * V(0.12))), (v_y0 - (v_fw * V(2.4)))}), list({v_cx, ((v_y0 - (v_fw * V(2.4))) - (v_hh * V(0.2)))}), list({(v_x0 + (v_ww * V(0.88))), (v_y0 - (v_fw * V(2.4)))})}), v_wood, (v_fw * V(0.45))});
                    v_g.invoke(L"l"_k, {v_cx, ((v_y0 - (v_fw * V(2.4))) - (v_hh * V(0.2))), v_cx, V(0), v_wood, (v_fw * V(0.3))});
                }else{
                    V sourceentry72 = list({(-V(1)), V(1)});
                    for(V entry72 : sourceentry72.each()){
                        verifyBudget();
                        V v_s = entry72;
                        V v_lx = (v_cx + ((v_s * v_ww) * V(0.4)));
                        v_g.invoke(L"p"_k, {list({list({(v_lx - (v_fw * V(0.8))), ((v_y0 + v_hh) + (v_fw * V(2)))}), list({(v_lx + (v_fw * V(0.8))), ((v_y0 + v_hh) + (v_fw * V(2)))}), list({((v_lx + ((v_s * v_fw) * V(1.6))) + (v_fw * V(0.7))), ((v_y0 + v_hh) + (v_hh * V(0.2)))}), list({((v_lx + ((v_s * v_fw) * V(1.6))) - (v_fw * V(0.7))), ((v_y0 + v_hh) + (v_hh * V(0.2)))})}), v_wood});
                    }
                }
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, v_cy, (v_ww * V(0.86)), (v_hh * V(0.6)), v_ink, V(nullptr), (v_port ? V(4) : V(2)), (v_hh * V(0.42)), record({{L"mi"_k, v_miAt({v_env, V(0.25)})}})});
            })});
        })}
    })});
    v_reg({L"wzShikishi"_v, record({
        {L"name"_k, L"色紙"_v},
        {L"en"_k, L"Poem Card"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"ae"_k, L"vcols"_v},
        {L"w"_k, V(1.2)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args73) mutable -> V {
            V v_rng = args73[0];
            V v_cut = args73[1];
            V v_st = args73[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"flow"_k, v_rng.invoke(L"pick"_k, {list({L"down"_v, L"up"_v, L"wave"_v})})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(2)), V(2)})}, {L"deco"_k, v_rng.invoke(L"pick"_k, {list({L"flecks"_v, L"band"_v, L"flecks"_v})})}, {L"seal"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args74) mutable -> V {
            V v_env = args74[0];
            V item75 = v_base({v_env});
            V v_W = item75[L"W"_k];
            V v_H = item75[L"H"_k];
            V v_sc = item75[L"sc"_k];
            V v_cut = item75[L"cut"_k];
            V v_Pm = item75[L"Pm"_k];
            V v_M = item75[L"M"_k];
            V v_port = item75[L"port"_k];
            V v_txt = item75[L"txt"_k];
            V v_out = item75[L"out"_k];
            V v_lw = item75[L"lw"_k];
            V v_S = minimum({(v_W * V(0.88)), (v_H * V(0.84))});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_x0 = (v_cx - (v_S / V(2)));
            V v_y0 = (v_cy - (v_S / V(2)));
            V v_C = v_card({v_sc});
            V v_t0 = v_flat({v_txt});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_L = (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(6)) ? V(2) : (V(v_n <= V(11)) ? V(3) : V(4))));
            V v_cols = v_toLines({v_t0, v_L});
            V v_k = v_cols[L"length"_k];
            V v_o = record({{L"vertical"_k, V(true)}, {L"track"_k, V(0.06)}});
            V v_size = (v_S * (V(v_k == V(1)) ? V(0.27) : V(0.2)));
            V sourceentry76 = v_cols;
            for(V entry76 : sourceentry76.each()){
                verifyBudget();
                V v_c = entry76;
                (v_size = minimum({v_size, root[L"fitSize"_k]({v_c, v_Pm[L"font"_k], (((v_S * V(0.72)) / v_k) * V(0.82)), (v_S * V(0.6)), v_o})}));
            }
            V v_pitch = minimum({((v_S * V(0.74)) / v_k), (v_size * V(1.55))});
            V v_offs = ([&](V t)->V{return bool(t) ? t : list({V(0), V(0.5), V(1), V(0.5)});})(record({{L"down"_k, list({V(0), V(0.5), V(1), V(0.55)})}, {L"up"_k, list({V(1), V(0.5), V(0), V(0.45)})}, {L"wave"_k, list({V(0.1), V(1), V(0.3), V(0.8)})}})[v_Pm[L"flow"_k]]);
            V v_e = v_inE({v_env, V(0.5)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            return v_pose({v_env, v_cx, v_cy, record({{L"rot"_k, v_lerp({(-V(5)), ([&](V t)->V{return bool(t) ? t : V(0);})(v_Pm[L"tilt"_k]), v_e})}, {L"dy"_k, (((V(1) - v_e) * v_M) * V(0.05))}, {L"s"_k, (V(0.94) + (V(0.06) * v_e))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"r"_k, {(v_x0 + (v_M * V(0.01))), (v_y0 + (v_M * V(0.014))), v_S, v_S, v_darkest({v_sc}), V(0.32)});
                v_g.invoke(L"r"_k, {v_x0, v_y0, v_S, v_S, v_C[L"fill"_k]});
                if(V(v_Pm[L"deco"_k] == L"band"_v)){
                    v_g.invoke(L"p"_k, {list({list({v_x0, (v_y0 + (v_S * V(0.62)))}), list({(v_x0 + v_S), (v_y0 + (v_S * V(0.38)))}), list({(v_x0 + v_S), (v_y0 + (v_S * V(0.58)))}), list({v_x0, (v_y0 + (v_S * V(0.82)))})}), v_C[L"acc"_k], (V(0.13) * v_e)});
                }
                for(V v_i = V(0); V(v_i < V(16)); (v_i++)){
                    verifyBudget();
                    V v_q = root[L"r"_k]({v_cut[L"seed"_k], v_i, V(1)});
                    V v_fx = ((v_i % V(2)) ? (v_x0 + (v_S * (V(0.06) + ((V(0.4) * v_q) * v_q)))) : (v_x0 + (v_S * (V(0.94) - ((V(0.4) * v_q) * v_q)))));
                    V v_fy = ((v_i % V(2)) ? (v_y0 + (v_S * (V(0.05) + (V(0.3) * root[L"r"_k]({v_cut[L"seed"_k], v_i, V(2)}))))) : (v_y0 + (v_S * (V(0.95) - (V(0.3) * root[L"r"_k]({v_cut[L"seed"_k], v_i, V(2)}))))));
                    V v_fs = (v_S * (V(0.006) + (V(0.012) * root[L"r"_k]({v_cut[L"seed"_k], v_i, V(3)}))));
                    v_g.invoke(L"r"_k, {(v_fx - (v_fs / V(2))), (v_fy - (v_fs / V(2))), v_fs, v_fs, v_C[L"acc"_k], (V(0.55) * v_inC({v_env, V(0.3), (V(0.2) + (v_i * V(0.02)))}))});
                }
                v_g.invoke(L"rs"_k, {(v_x0 + (v_S * V(0.022))), (v_y0 + (v_S * V(0.022))), (v_S * V(0.956)), (v_S * V(0.956)), V(0), v_C[L"acc"_k], maximum({V(1.5), (v_S * V(0.004))}), V(0.8)});
                V v_bb = V(nullptr);
                V v_lastX = v_cx;
                V v_lastB = v_cy;
                for(V v_i = V(0); V(v_i < v_k); (v_i++)){
                    verifyBudget();
                    V v_x = (v_cx + ((((v_k - V(1)) / V(2)) - v_i) * v_pitch));
                    V v_mh = root[L"measure"_k]({assign({record({{L"text"_k, v_cols[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})})[L"h"_k];
                    V v_top = (V(v_k == V(1)) ? (v_cy - (v_mh / V(2))) : ((v_y0 + (v_S * V(0.12))) + ((v_offs[(v_i % V(4))] * maximum({V(0), ((v_S * V(0.7)) - v_mh)})) * V(0.75))));
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_cols[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_top}, {L"align"_k, L"left"_v}, {L"color"_k, v_C[L"text"_k]}, {L"mi"_k, (v_i * V(3))}}), v_o})})}));
                    (v_lastX = v_x);
                    (v_lastB = (v_top + v_mh));
                }
                if(v_Pm[L"seal"_k]){
                    V v_ss = minimum({(v_S * V(0.07)), (v_size * V(0.6))});
                    V v_sx = maximum({(v_x0 + (v_S * V(0.07))), ((v_lastX - (v_pitch * V(0.5))) - (v_ss * V(1.2)))});
                    V v_sy = minimum({((v_y0 + (v_S * V(0.9))) - v_ss), (v_lastB - v_ss)});
                    V v_sa = v_cl({((v_env[L"lt"_k] - V(0.6)) * V(5))});
                    v_g.invoke(L"r"_k, {v_sx, v_sy, v_ss, v_ss, v_C[L"acc"_k], v_sa});
                    v_g.invoke(L"rs"_k, {(v_sx + (v_ss * V(0.2))), (v_sy + (v_ss * V(0.2))), (v_ss * V(0.6)), (v_ss * V(0.6)), V(0), v_C[L"fill"_k], (v_ss * V(0.08)), (v_sa * V(0.8))});
                }
                return v_bb;
            })});
        })}
    })});
    v_reg({L"wzFurin"_v, record({
        {L"name"_k, L"風鈴"_v},
        {L"en"_k, L"Wind Chime"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"ae"_k, L"vcols"_v},
        {L"w"_k, V(0.8)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"portrait"_k, V(1.2)},
        {L"plan"_k, formula([=](Arguments args78) mutable -> V {
            V v_rng = args78[0];
            V v_cut = args78[1];
            V v_st = args78[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"multi"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"pat"_k, v_rng.invoke(L"pick"_k, {list({L"dots"_v, L"wave"_v, L"ring"_v})})}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}, {L"amp"_k, v_rng.invoke(L"range"_k, {V(3.5), V(6)})}});
        })},
        {L"render"_k, formula([=](Arguments args79) mutable -> V {
            V v_env = args79[0];
            V item80 = v_base({v_env});
            V v_W = item80[L"W"_k];
            V v_H = item80[L"H"_k];
            V v_sc = item80[L"sc"_k];
            V v_cut = item80[L"cut"_k];
            V v_Pm = item80[L"Pm"_k];
            V v_M = item80[L"M"_k];
            V v_port = item80[L"port"_k];
            V v_txt = item80[L"txt"_k];
            V v_out = item80[L"out"_k];
            V v_lw = item80[L"lw"_k];
            V v_mo = item80[L"mo"_k];
            V v_t0 = v_flat({v_txt});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_want = (v_port ? V(1) : (V(!v_Pm[L"multi"_k]) ? V(1) : (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(9)) ? V(2) : V(3)))));
            V v_parts = (V(v_want == V(1)) ? list({v_t0}) : v_toLines({v_t0, v_want}));
            V v_nb = v_parts[L"length"_k];
            V v_ltr = v_hasLatin({v_t0});
            V v_C = v_card({v_sc});
            V v_r = (v_M * V(0.055));
            V v_gap = (v_M * V(0.1));
            V v_shh = (v_H * (v_port ? V(0.6) : V(0.6)));
            V v_bwMax = (V(v_nb == V(1)) ? minimum({(v_W * V(0.44)), (v_shh * V(0.42))}) : minimum({(((v_W * V(0.84)) - (v_gap * (v_nb - V(1)))) / v_nb), (v_shh * V(0.3))}));
            V v_tot = ((v_nb * v_bwMax) + ((v_nb - V(1)) * v_gap));
            V v_glass = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]})});
            V v_line = v_plateCol({v_sc, list({v_sc[L"fg"_k], v_sc[L"sub"_k]})});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.25)}) * v_out)});
            if(V(!v_port)){
                v_g.invoke(L"r"_k, {V(0), (v_H * V(0.03)), v_W, (v_M * V(0.014)), v_woodOf({v_sc})});
            }
            V v_bb = V(nullptr);
            for(V v_k = V(0); V(v_k < v_nb); (v_k++)){
                verifyBudget();
                V v_i = (v_ltr ? v_k : ((v_nb - V(1)) - v_k));
                V v_cx = ((((v_W - v_tot) / V(2)) + (v_i * (v_bwMax + v_gap))) + (v_bwMax / V(2)));
                V v_yb = ((v_H * (v_port ? V(0.07) : V(0.1))) + (((v_k % V(2)) * v_H) * V(0.035)));
                V v_e = v_inE({v_env, V(0.5), (v_k * V(0.1))});
                V v_f = v_fitBox({v_parts[v_k], v_Pm[L"font"_k], (v_bwMax * V(0.74)), (v_shh * V(0.84)), v_VO, (([&](V t)->V{return bool(t) ? t : V(root[L"glyphCount"_k]({v_parts[v_k]}) > V(6));})(V(v_nb == V(1))) ? V(2) : V(1))});
                V v_size = minimum({v_f[L"size"_k], (v_bwMax * V(0.6))});
                V v_nc = v_f[L"text"_k].invoke(L"split"_k, {L"\n"_v})[L"length"_k];
                V v_sw = minimum({v_bwMax, (v_size * (V(1.5) + ((v_nc - V(1)) * V(1.35))))});
                V v_ph = (([&](V t)->V{return bool(t) ? t : V(0);})(v_Pm[L"ph"_k]) + (v_k * V(1.9)));
                V v_th = ((((V(std::sin((((v_env[L"ltb"_k] * V(1.35)) + v_ph)).number())) * ([&](V t)->V{return bool(t) ? t : V(4);})(v_Pm[L"amp"_k])) * v_mo) + ((V(13) * V(std::exp((((-v_env[L"lt"_k]) * V(1.4))).number()))) * V(std::cos((((v_env[L"lt"_k] * V(5.2)) + v_ph)).number())))) * (V(0.4) + (V(0.6) * v_mo)));
                V v_by = (v_yb + (v_r * V(2.05)));
                V v_sy = (v_by + (v_r * V(1.3)));
                v_g.invoke(L"l"_k, {v_cx, V(0), v_cx, v_yb, v_line, (v_lw * V(1.5))});
                v_pose({v_env, v_cx, v_yb, record({{L"rot"_k, (v_th * V(0.25))}, {L"s"_k, (V(0.6) + (V(0.4) * v_e))}}), formula([=](Arguments ) mutable -> V {
                    V v_pts = v_arcP({v_cx, (v_yb + v_r), v_r, v_r, V(180), V(360), V(16)}).invoke(L"concat"_k, {list({list({(v_cx + (v_r * V(1.08))), v_by}), list({(v_cx - (v_r * V(1.08))), v_by})})});
                    v_g.invoke(L"p"_k, {v_pts, v_glass, V(0.3)});
                    v_g.invoke(L"pl"_k, {v_pts.invoke(L"concat"_k, {list({v_pts[V(0)]})}), v_glass, (v_lw * V(2.4))});
                    if(V(v_Pm[L"pat"_k] == L"dots"_v)){
                        for(V v_d = (-V(1)); V(v_d <= V(1)); (v_d++)){
                            verifyBudget();
                            v_g.invoke(L"c"_k, {(v_cx + ((v_d * v_r) * V(0.5))), (v_yb + (v_r * V(1.25))), (v_r * V(0.11)), v_glass});
                        }
                    }else{
                        if(V(v_Pm[L"pat"_k] == L"wave"_v)){
                            v_g.invoke(L"pl"_k, {from(record({{L"length"_k, V(13)}}), formula([=](Arguments args82) mutable -> V {
                                V v__ = args82[0];
                                V v_q = args82[1];
                                return list({((v_cx - (v_r * V(0.85))) + ((v_q * v_r) * V(0.142))), ((v_yb + (v_r * V(1.3))) + ((V(std::sin(((v_q * V(1.05))).number())) * v_r) * V(0.13)))});
                            })), v_glass, (v_lw * V(2.4))});
                        }else{
                            v_g.invoke(L"cs"_k, {v_cx, (v_yb + (v_r * V(1.05))), (v_r * V(0.36)), v_glass, (v_lw * V(2.4))});
                        }
                    }
                    return {};
                })});
                V v_res = v_pose({v_env, v_cx, v_by, record({{L"rot"_k, v_th}}), formula([=](Arguments ) mutable -> V {
                    v_g.invoke(L"l"_k, {v_cx, (v_by - (v_r * V(0.6))), v_cx, v_sy, v_line, (v_lw * V(1.5))});
                    v_g.invoke(L"c"_k, {v_cx, (v_by + (v_r * V(0.35))), (v_r * V(0.13)), v_line});
                    V v_hh = (v_shh * v_e);
                    v_g.invoke(L"r"_k, {(v_cx - (v_sw / V(2))), v_sy, v_sw, v_hh, v_C[L"fill"_k]});
                    if(V(root[L"contrast"_k]({v_C[L"fill"_k], v_sc[L"bg"_k]}) < V(1.35))){
                        v_g.invoke(L"rs"_k, {(v_cx - (v_sw / V(2))), v_sy, v_sw, v_hh, V(0), v_C[L"line"_k], (v_lw * V(1.5))});
                    }
                    v_g.invoke(L"r"_k, {(v_cx - (v_sw / V(2))), (v_sy + (v_hh * V(0.03))), v_sw, (v_hh * V(0.012)), v_C[L"acc"_k], V(0.8)});
                    v_g.invoke(L"r"_k, {(v_cx - (v_sw / V(2))), (v_sy + (v_hh * V(0.955))), v_sw, (v_hh * V(0.012)), v_C[L"acc"_k], V(0.8)});
                    return root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_f[L"text"_k]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, (v_sy + (v_shh * V(0.5)))}, {L"color"_k, v_C[L"text"_k]}, {L"mi"_k, (v_miAt({v_env, (V(0.2) + (v_k * V(0.1)))}) + v_k)}, {L"noHold"_k, V(true)}}), v_VO})});
                })});
                (v_bb = v_UB({v_bb, v_res}));
            }
            return v_bb;
        })}
    })});
    v_reg({L"wzBanzuke"_v, record({
        {L"name"_k, L"番付表"_v},
        {L"en"_k, L"Ranking Sheet"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"vcols"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args84) mutable -> V {
            V v_rng = args84[0];
            V v_cut = args84[1];
            V v_st = args84[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st, V(true)})}, {L"ratio"_k, v_rng.invoke(L"range"_k, {V(0.7), V(0.82)})}, {L"tiers"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}, {L"stamp"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V item86 = v_base({v_env});
            V v_W = item86[L"W"_k];
            V v_H = item86[L"H"_k];
            V v_sc = item86[L"sc"_k];
            V v_cut = item86[L"cut"_k];
            V v_Pm = item86[L"Pm"_k];
            V v_M = item86[L"M"_k];
            V v_port = item86[L"port"_k];
            V v_txt = item86[L"txt"_k];
            V v_out = item86[L"out"_k];
            V v_lw = item86[L"lw"_k];
            V v_no = item86[L"no"_k];
            V v_pw = (v_W * (v_port ? V(0.9) : V(0.8)));
            V v_ph = (v_H * (v_port ? V(0.7) : V(0.84)));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_x0 = (v_cx - (v_pw / V(2)));
            V v_y0 = (v_cy - (v_ph / V(2)));
            V v_C = v_card({v_sc});
            V v_t0 = v_flat({v_txt});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_L = (V(v_n <= V(2)) ? V(1) : (V(v_n <= V(5)) ? V(2) : (V(v_n <= V(9)) ? V(3) : V(4))));
            V v_cols = v_toLines({v_t0, v_L});
            V v_k = v_cols[L"length"_k];
            V v_T = (v_k + maximum({V(2), (V(6) - v_k)}));
            V v_ws = list({});
            V v_sum = V(0);
            for(V v_i = V(0); V(v_i < v_T); (v_i++)){
                verifyBudget();
                V v_w = V(std::pow((([&](V t)->V{return bool(t) ? t : V(0.76);})(v_Pm[L"ratio"_k])).number(), (v_i).number()));
                v_ws.invoke(L"push"_k, {v_w});
                (v_sum += v_w);
            }
            V v_hd = (v_ph * V(0.11));
            V v_bd = (v_M * V(0.014));
            V v_ux = (v_pw - (v_bd * V(4)));
            V v_by0 = ((v_y0 + (v_bd * V(2))) + v_hd);
            V v_bh = ((v_ph - (v_bd * V(4))) - v_hd);
            V v_e = v_inE({v_env, V(0.45)});
            V v_g = v_G({v_env, (v_inC({v_env, V(0.2)}) * v_out)});
            V v_o = record({{L"vertical"_k, V(true)}, {L"track"_k, V(0.04)}});
            return v_pose({v_env, v_cx, v_cy, record({{L"dy"_k, (((-(V(1) - v_e)) * v_M) * V(0.05))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"r"_k, {(v_x0 + (v_M * V(0.01))), (v_y0 + (v_M * V(0.012))), v_pw, v_ph, v_darkest({v_sc}), V(0.3)});
                v_g.invoke(L"r"_k, {v_x0, v_y0, v_pw, v_ph, v_C[L"fill"_k]});
                v_g.invoke(L"rs"_k, {(v_x0 + v_bd), (v_y0 + v_bd), (v_pw - (v_bd * V(2))), (v_ph - (v_bd * V(2))), V(0), v_C[L"text"_k], (v_bd * V(0.35))});
                v_g.invoke(L"r"_k, {(v_x0 + (v_bd * V(2))), (v_by0 - (v_lw * V(1.5))), (v_ux * v_inE({v_env, V(0.5), V(0.1)})), (v_lw * V(3)), v_C[L"text"_k]});
                v_g.invoke(L"t"_k, {((L"第"_v + v_kanjiNum({v_no})) + L"番"_v), v_cx, ((v_y0 + (v_bd * V(1.6))) + (v_hd / V(2))), record({{L"size"_k, (v_hd * V(0.5))}, {L"color"_k, v_C[L"text"_k]}, {L"track"_k, V(0.5)}, {L"font"_k, v_Pm[L"font"_k]}})});
                V v_bb = V(nullptr);
                V v_xr = ((v_x0 + v_pw) - (v_bd * V(2)));
                for(V v_i = V(0); V(v_i < v_T); (v_i++)){
                    verifyBudget();
                    V v_cw = ((v_ux * v_ws[v_i]) / v_sum);
                    V v_xc = (v_xr - (v_cw / V(2)));
                    V v_ei = v_inE({v_env, V(0.45), (V(0.1) + (v_i * V(0.05)))});
                    if(V(v_i > V(0))){
                        v_g.invoke(L"r"_k, {(v_xr - v_lw), v_by0, (v_lw * V(2)), (v_bh * v_ei), v_C[L"line"_k]});
                    }
                    V v_top = (v_by0 + (v_bh * V(0.04)));
                    if(V(v_i < v_k)){
                        V v_size = minimum({root[L"fitSize"_k]({v_cols[v_i], v_Pm[L"font"_k], (v_cw * V(0.76)), (v_bh * V(0.9)), v_o}), (v_cw * V(0.8))});
                        V v_mh = root[L"measure"_k]({assign({record({{L"text"_k, v_cols[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}}), v_o})})[L"h"_k];
                        (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_cols[v_i]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_xc}, {L"y"_k, v_top}, {L"align"_k, L"left"_v}, {L"color"_k, (V(v_i == V(0)) ? v_C[L"acc"_k] : v_C[L"text"_k])}, {L"mi"_k, (v_i * V(3))}, {L"noHold"_k, V(true)}}), v_o})})}));
                        (v_top += (v_mh + (v_bh * V(0.05))));
                    }
                    V v_rest = ((v_by0 + (v_bh * V(0.97))) - v_top);
                    V v_tiers = (V(v_i < v_k) ? V(1) : ([&](V t)->V{return bool(t) ? t : V(2);})(v_Pm[L"tiers"_k]));
                    V v_nbar = maximum({V(2), round((v_cw / (v_M * V(0.02))))});
                    if(V(v_rest > (v_bh * V(0.1)))){
                        for(V v_tr = V(0); V(v_tr < v_tiers); (v_tr++)){
                            verifyBudget();
                            V v_ty = (v_top + ((v_rest * v_tr) / v_tiers));
                            V v_th = ((v_rest / v_tiers) * V(0.86));
                            if(V(v_tr > V(0))){
                                v_g.invoke(L"r"_k, {((v_xr - v_cw) + (v_lw * V(2))), (v_ty - ((v_rest / v_tiers) * V(0.07))), ((v_cw - (v_lw * V(4))) * v_ei), (v_lw * V(1.4)), v_C[L"line"_k]});
                            }
                            for(V v_b = V(0); V(v_b < v_nbar); (v_b++)){
                                verifyBudget();
                                v_g.invoke(L"r"_k, {((v_xr - ((v_cw * (v_b + V(0.5))) / v_nbar)) - ((v_cw / v_nbar) * V(0.2))), v_ty, ((v_cw / v_nbar) * V(0.4)), ((v_th * (V(0.55) + (V(0.45) * root[L"r"_k]({v_cut[L"seed"_k], v_i, v_tr, v_b})))) * v_ei), v_C[L"faint"_k], V(1.5)});
                            }
                        }
                    }
                    (v_xr -= v_cw);
                }
                if(v_Pm[L"stamp"_k]){
                    V v_ss = (v_hd * V(0.6));
                    v_g.invoke(L"cs"_k, {((v_x0 + (v_bd * V(3))) + v_ss), ((v_y0 + (v_bd * V(1.6))) + (v_hd / V(2))), (v_ss * V(0.5)), v_C[L"acc"_k], (v_lw * V(2.5)), v_cl({((v_env[L"lt"_k] - V(0.5)) * V(5))})});
                    v_g.invoke(L"c"_k, {((v_x0 + (v_bd * V(3))) + v_ss), ((v_y0 + (v_bd * V(1.6))) + (v_hd / V(2))), (v_ss * V(0.22)), v_C[L"acc"_k], v_cl({((v_env[L"lt"_k] - V(0.5)) * V(5))})});
                }
                return v_bb;
            })});
        })}
    })});
    v_reg({L"wzTenugui"_v, record({
        {L"name"_k, L"手ぬぐい"_v},
        {L"en"_k, L"Printed Cotton Cloth"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"pill"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args88) mutable -> V {
            V v_rng = args88[0];
            V v_cut = args88[1];
            V v_st = args88[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"pat"_k, v_rng.invoke(L"pick"_k, {list({L"mame"_v, L"shima"_v, L"uroko"_v})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"paper"_v})})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(2.5)), V(2.5)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args89) mutable -> V {
            V v_env = args89[0];
            V item90 = v_base({v_env});
            V v_W = item90[L"W"_k];
            V v_H = item90[L"H"_k];
            V v_sc = item90[L"sc"_k];
            V v_cut = item90[L"cut"_k];
            V v_Pm = item90[L"Pm"_k];
            V v_M = item90[L"M"_k];
            V v_port = item90[L"port"_k];
            V v_txt = item90[L"txt"_k];
            V v_out = item90[L"out"_k];
            V v_lw = item90[L"lw"_k];
            V v_cw = (v_W * (v_port ? V(0.92) : V(0.88)));
            V v_ch = (v_H * (v_port ? V(0.36) : V(0.46)));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_x0 = (v_cx - (v_cw / V(2)));
            V v_y0 = (v_cy - (v_ch / V(2)));
            V v_C = v_card({v_sc});
            V v_fill = (V(v_Pm[L"col"_k] == L"paper"_v) ? v_C[L"fill"_k] : v_plateCol({v_sc, (V(v_Pm[L"col"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"fg"_k]}))}));
            V v_on = v_onCol({v_sc, v_fill});
            V v_pc = (V(v_Pm[L"col"_k] == L"paper"_v) ? v_C[L"acc"_k] : v_on);
            V v_e = v_E[L"inOutCubic"_k]({v_cl({(v_env[L"lt"_k] / V(0.6))})});
            V v_a = (v_inC({v_env, V(0.15)}) * v_out);
            V v_g = v_G({v_env, v_a});
            V v_vw = (v_cw * v_e);
            V v_rev = V(!V(!v_Pm[L"rev"_k]));
            V v_vx0 = (v_rev ? ((v_x0 + v_cw) - v_vw) : v_x0);
            V v_zone = (v_cw * V(0.17));
            V v_px0 = (v_x0 + v_zone);
            V v_pw = (v_cw - (v_zone * V(2)));
            return v_pose({v_env, v_cx, v_cy, record({{L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_Pm[L"tilt"_k])}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"r"_k, {(v_vx0 + (v_M * V(0.008))), (v_y0 + (v_M * V(0.012))), v_vw, v_ch, v_darkest({v_sc}), V(0.28)});
                v_g.invoke(L"r"_k, {v_vx0, v_y0, v_vw, v_ch, v_fill});
                v_MP({v_env, v_a, formula([=](Arguments args92) mutable -> V {
                    V v_ctx = args92[0];
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {v_vx0, v_y0, v_vw, v_ch});
                    v_ctx.invoke(L"clip"_k);
                    (v_ctx.at(L"fillStyle"_k) = v_pc);
                    (v_ctx.at(L"globalAlpha"_k) = (v_a * (V(v_Pm[L"pat"_k] == L"mame"_v) ? V(0.5) : V(0.75))));
                    v_ctx.invoke(L"beginPath"_k);
                    if(V(v_Pm[L"pat"_k] == L"mame"_v)){
                        V v_d = (v_ch * V(0.085));
                        V v_rr = (v_d * V(0.2));
                        for(V v_yy = (v_y0 + (v_d * V(0.6))), v_row = V(0); ([&](V t)->V{return bool(t) ? V(v_row < V(40)) : t;})(V(v_yy < (v_y0 + v_ch))); ((v_yy += v_d), (v_row++))){
                            verifyBudget();
                            for(V v_xx = (v_x0 + (v_d * ((v_row % V(2)) ? V(1.1) : V(0.6)))), v_c = V(0); ([&](V t)->V{return bool(t) ? V(v_c < V(120)) : t;})(V(v_xx < (v_x0 + v_cw))); ((v_xx += v_d), (v_c++))){
                                verifyBudget();
                                if(([&](V t)->V{return bool(t) ? V(v_yy < (v_y0 + (v_ch * V(0.87)))) : t;})(([&](V t)->V{return bool(t) ? V(v_yy > (v_y0 + (v_ch * V(0.13)))) : t;})(([&](V t)->V{return bool(t) ? V(v_xx < ((v_px0 + v_pw) + (v_d * V(0.3)))) : t;})(V(v_xx > (v_px0 - (v_d * V(0.3)))))))){
                                    continue;
                                }
                                v_ctx.invoke(L"moveTo"_k, {(v_xx + v_rr), v_yy});
                                v_ctx.invoke(L"arc"_k, {v_xx, v_yy, v_rr, V(0), v_TAU});
                            }
                        }
                    }else{
                        if(V(v_Pm[L"pat"_k] == L"shima"_v)){
                            V sourceentry93 = list({V(0), V(1)});
                            for(V entry93 : sourceentry93.each()){
                                verifyBudget();
                                V v_s = entry93;
                                for(V v_q = V(0); V(v_q < V(5)); (v_q++)){
                                    verifyBudget();
                                    V v_bx = ((v_s ? ((v_x0 + v_cw) - v_zone) : v_x0) + (v_zone * (V(0.12) + (v_q * V(0.17)))));
                                    V v_wq = (v_zone * ((v_q % V(2)) ? V(0.035) : V(0.09)));
                                    v_ctx.invoke(L"rect"_k, {v_bx, v_y0, v_wq, v_ch});
                                }
                            }
                        }else{
                            V v_d = (v_ch / V(8));
                            V v_hw = (v_d * V(0.58));
                            V sourceentry94 = list({V(0), V(1)});
                            for(V entry94 : sourceentry94.each()){
                                verifyBudget();
                                V v_s = entry94;
                                for(V v_c = V(0); V(v_c < V(4)); (v_c++)){
                                    verifyBudget();
                                    for(V v_rw = V(0); V(v_rw < V(9)); (v_rw++)){
                                        verifyBudget();
                                        V v_dir = (v_s ? (-V(1)) : V(1));
                                        V v_tx = ((v_s ? (v_x0 + v_cw) : v_x0) + (v_dir * ((((v_c * v_hw) * V(2)) * V(0.5)) + (v_hw * V(0.2)))));
                                        V v_ty = (((v_y0 + (v_rw * v_d)) + ((v_c % V(2)) ? (v_d / V(2)) : V(0))) - (v_d / V(2)));
                                        v_ctx.invoke(L"moveTo"_k, {v_tx, v_ty});
                                        v_ctx.invoke(L"lineTo"_k, {(v_tx + (v_dir * v_hw)), (v_ty + (v_d / V(2)))});
                                        v_ctx.invoke(L"lineTo"_k, {v_tx, (v_ty + v_d)});
                                        v_ctx.invoke(L"closePath"_k);
                                    }
                                }
                            }
                        }
                    }
                    v_ctx.invoke(L"fill"_k);
                    return {};
                })});
                if(V(v_Pm[L"pat"_k] == L"mame"_v)){
                    v_g.invoke(L"rs"_k, {v_px0, (v_y0 + (v_ch * V(0.13))), v_pw, (v_ch * V(0.74)), V(0), v_pc, (v_lw * V(2)), (V(0.6) * v_inC({v_env, V(0.3), V(0.35)}))});
                }else{
                    V sourceentry95 = list({V(0), V(1)});
                    for(V entry95 : sourceentry95.each()){
                        verifyBudget();
                        V v_s = entry95;
                        v_g.invoke(L"r"_k, {(v_s ? (v_px0 + v_pw) : (v_px0 - (v_lw * V(3)))), v_y0, (v_lw * V(3)), v_ch, v_pc, ((v_rev ? V(!v_s) : v_s) ? (V(0.7) * v_inC({v_env, V(0.2), V(0.45)})) : (V(0.7) * v_inC({v_env, V(0.2), V(0.1)})))});
                    }
                }
                for(V v_q = V(0); V(v_q < V(26)); (v_q++)){
                    verifyBudget();
                    V v_fy = (v_y0 + ((v_ch * (v_q + V(0.5))) / V(26)));
                    V v_fl = (v_M * (V(0.006) + (V(0.008) * root[L"r"_k]({v_cut[L"seed"_k], v_q}))));
                    v_g.invoke(L"r"_k, {(v_x0 - v_fl), v_fy, v_fl, (v_lw * V(1.6)), v_fill, (v_rev ? v_cl({((v_e * V(8)) - V(7))}) : V(1))});
                    v_g.invoke(L"r"_k, {(v_x0 + v_cw), v_fy, v_fl, (v_lw * V(1.6)), v_fill, (v_rev ? V(1) : v_cl({((v_e * V(8)) - V(7))}))});
                }
                if(V(v_e < V(0.995))){
                    v_g.invoke(L"rr"_k, {((v_rev ? v_vx0 : (v_vx0 + v_vw)) - (v_ch * V(0.035))), (v_y0 - (v_ch * V(0.03))), (v_ch * V(0.07)), (v_ch * V(1.06)), (v_ch * V(0.03)), root[L"mix"_k]({v_fill, v_on, V(0.25)})});
                }
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, v_cy, (v_pw * V(0.9)), (v_ch * (v_port ? V(0.7) : V(0.58))), v_on, V(nullptr), (v_port ? V(4) : V(2)), (v_ch * V(0.42)), record({{L"mi"_k, v_miAt({v_env, V(0.3)})}})});
            })});
        })}
    })});
    v_reg({L"wzChikkan"_v, record({
        {L"name"_k, L"竹簡"_v},
        {L"en"_k, L"Bamboo Slips"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"vcols"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args96) mutable -> V {
            V v_rng = args96[0];
            V v_cut = args96[1];
            V v_st = args96[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"extra"_k, v_rng.invoke(L"int"_k, {V(1), V(2)})}, {L"roll"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"cord"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args97) mutable -> V {
            V v_env = args97[0];
            V item98 = v_base({v_env});
            V v_W = item98[L"W"_k];
            V v_H = item98[L"H"_k];
            V v_sc = item98[L"sc"_k];
            V v_cut = item98[L"cut"_k];
            V v_Pm = item98[L"Pm"_k];
            V v_M = item98[L"M"_k];
            V v_port = item98[L"port"_k];
            V v_txt = item98[L"txt"_k];
            V v_out = item98[L"out"_k];
            V v_lw = item98[L"lw"_k];
            V v_t0 = v_flat({v_txt});
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_cols = list({v_t0});
            V v_k = V(1);
            V v_sh = (v_H * (v_port ? V(0.66) : V(0.74)));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_y0 = (v_cy - (v_sh / V(2)));
            V v_o = record({{L"vertical"_k, V(true)}, {L"track"_k, V(0.06)}});
            V v_C = v_card({v_sc});
            V v_ex = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"extra"_k]);
            V v_size = V(10);
            for(V v_q = V(1); V(v_q <= minimum({(v_port ? V(3) : V(5)), maximum({V(1), v_n})})); (v_q++)){
                verifyBudget();
                V v_cs = v_toLines({v_t0, v_q});
                V v_s = minimum({(v_sh * V(0.2)), (((v_W * V(0.86)) / (v_cs[L"length"_k] + V(2))) / V(1.64))});
                V sourceentry99 = v_cs;
                for(V entry99 : sourceentry99.each()){
                    verifyBudget();
                    V v_c = entry99;
                    (v_s = minimum({v_s, root[L"fitSize"_k]({v_c, v_Pm[L"font"_k], (v_s * V(1.2)), (v_sh * V(0.76)), v_o})}));
                }
                if(V(v_s > (v_size * V(1.04)))){
                    (v_size = v_s);
                    (v_cols = v_cs);
                    (v_k = v_cs[L"length"_k]);
                }
            }
            V v_sw = (v_size * V(1.5));
            V v_gp = (v_size * V(0.14));
            while(([&](V t)->V{return bool(t) ? V(((v_k + (v_ex * V(2))) * (v_sw + v_gp)) > (v_W * V(0.92))) : t;})(V(v_ex > V(0)))){
                verifyBudget();
                (v_ex--);
            }
            V v_T = (v_k + (v_ex * V(2)));
            V v_bam = root[L"mix"_k]({v_C[L"fill"_k], v_plateCol({v_sc, list({v_sc[L"sub"_k], v_sc[L"accent"_k]}), v_C[L"fill"_k], V(1.2)}), V(0.22)});
            V v_ink = v_onCol({v_sc, v_bam});
            V v_node = root[L"mix"_k]({v_bam, v_ink, V(0.3)});
            V v_cord = (V(v_Pm[L"cord"_k] == L"accent"_v) ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), v_bam, V(1.6)}) : root[L"mix"_k]({v_bam, v_ink, V(0.75)}));
            V v_a = (v_inC({v_env, V(0.15)}) * v_out);
            V v_bb = V(nullptr);
            V v_xl = V(1000000000);
            V v_xrr = (-V(1000000000));
            for(V v_q = V(0); V(v_q < v_T); (v_q++)){
                verifyBudget();
                V v_x = (v_cx + ((((v_T - V(1)) / V(2)) - v_q) * (v_sw + v_gp)));
                V v_e = v_inE({v_env, V(0.42), (v_q * V(0.055))});
                V v_g = v_G({v_env, (v_a * v_cl({(v_e * V(3))}))});
                V v_dx = (((V(1) - v_e) * v_size) * V(1.4));
                V v_tone = root[L"mix"_k]({v_bam, v_ink, (V(0.07) * root[L"r"_k]({v_cut[L"seed"_k], v_q, V(5)}))});
                v_g.invoke(L"r"_k, {(((v_x - (v_sw / V(2))) + v_dx) + (v_M * V(0.004))), (v_y0 + (v_M * V(0.008))), v_sw, v_sh, v_darkest({v_sc}), V(0.25)});
                v_g.invoke(L"r"_k, {((v_x - (v_sw / V(2))) + v_dx), v_y0, v_sw, v_sh, v_tone});
                V sourceentry100 = list({(V(0.1) + (V(0.06) * root[L"r"_k]({v_cut[L"seed"_k], v_q, V(1)}))), (V(0.62) + (V(0.2) * root[L"r"_k]({v_cut[L"seed"_k], v_q, V(2)})))});
                for(V entry100 : sourceentry100.each()){
                    verifyBudget();
                    V v_f = entry100;
                    v_g.invoke(L"r"_k, {((v_x - (v_sw / V(2))) + v_dx), (v_y0 + (v_sh * v_f)), v_sw, (v_lw * V(1.6)), v_node});
                    v_g.invoke(L"r"_k, {((v_x - (v_sw / V(2))) + v_dx), ((v_y0 + (v_sh * v_f)) + (v_lw * V(4))), v_sw, v_lw, v_node, V(0.6)});
                }
                V sourceentry101 = list({V(0.055), V(0.945)});
                for(V entry101 : sourceentry101.each()){
                    verifyBudget();
                    V v_f = entry101;
                    v_g.invoke(L"r"_k, {(((v_x - (v_sw / V(2))) + v_dx) - v_gp), ((v_y0 + (v_sh * v_f)) - (v_lw * V(2))), (v_sw + (v_gp * V(2))), (v_lw * V(4)), v_cord});
                    v_g.invoke(L"l"_k, {((v_x - (v_sw * V(0.16))) + v_dx), ((v_y0 + (v_sh * v_f)) - (v_sw * V(0.14))), ((v_x + (v_sw * V(0.16))) + v_dx), ((v_y0 + (v_sh * v_f)) + (v_sw * V(0.14))), v_cord, (v_lw * V(2.5))});
                    v_g.invoke(L"l"_k, {((v_x + (v_sw * V(0.16))) + v_dx), ((v_y0 + (v_sh * v_f)) - (v_sw * V(0.14))), ((v_x - (v_sw * V(0.16))) + v_dx), ((v_y0 + (v_sh * v_f)) + (v_sw * V(0.14))), v_cord, (v_lw * V(2.5))});
                }
                (v_xl = minimum({v_xl, (v_x - (v_sw / V(2)))}));
                (v_xrr = maximum({v_xrr, (v_x + (v_sw / V(2)))}));
                V v_ci = (v_q - v_ex);
                if(([&](V t)->V{return bool(t) ? V(v_ci < v_k) : t;})(V(v_ci >= V(0)))){
                    (v_bb = v_UB({v_bb, root[L"mainDraw"_k]({v_env, assign({record({{L"text"_k, v_cols[v_ci]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_cy}, {L"color"_k, v_ink}, {L"mi"_k, (v_miAt({v_env, (V(0.12) + (v_q * V(0.055)))}) + v_ci)}, {L"noHold"_k, V(true)}}), v_o})})}));
                }
            }
            if(([&](V t)->V{return bool(t) ? V((v_xl - (v_sw * V(0.9))) > (v_W * V(0.02))) : t;})(v_Pm[L"roll"_k])){
                V v_g = v_G({v_env, (v_a * v_inC({v_env, V(0.3), (v_T * V(0.055))}))});
                v_g.invoke(L"rr"_k, {((v_xl - v_gp) - (v_sw * V(0.8))), (v_y0 - (v_sh * V(0.012))), (v_sw * V(0.8)), (v_sh * V(1.024)), (v_sw * V(0.3)), root[L"mix"_k]({v_bam, v_ink, V(0.14)})});
                V sourceentry102 = list({V(0.055), V(0.945)});
                for(V entry102 : sourceentry102.each()){
                    verifyBudget();
                    V v_f = entry102;
                    v_g.invoke(L"r"_k, {((v_xl - v_gp) - (v_sw * V(0.8))), ((v_y0 + (v_sh * v_f)) - (v_lw * V(2))), (v_sw * V(0.8)), (v_lw * V(4)), v_cord});
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"wzShogi"_v, record({
        {L"name"_k, L"将棋の駒"_v},
        {L"en"_k, L"Shogi Pieces"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"ae"_k, L"labels"_v},
        {L"w"_k, V(0.9)},
        {L"treat"_k, V(false)},
        {L"fits"_k, formula([=](Arguments args103) mutable -> V {
            V v_n = args103[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"pop"_k, V(1.5)}, {L"drop"_k, V(1.5)}, {L"cut"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args104) mutable -> V {
            V v_rng = args104[0];
            V v_cut = args104[1];
            V v_st = args104[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st, V(true)})}, {L"red"_k, v_rng.invoke(L"int"_k, {V(0), V(11)})}, {L"hasRed"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"stars"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args105) mutable -> V {
            V v_env = args105[0];
            V item106 = v_base({v_env});
            V v_W = item106[L"W"_k];
            V v_H = item106[L"H"_k];
            V v_sc = item106[L"sc"_k];
            V v_cut = item106[L"cut"_k];
            V v_Pm = item106[L"Pm"_k];
            V v_M = item106[L"M"_k];
            V v_port = item106[L"port"_k];
            V v_txt = item106[L"txt"_k];
            V v_out = item106[L"out"_k];
            V v_lw = item106[L"lw"_k];
            V v_t0 = v_flat({v_txt});
            V v_cells = flatten({v_t0})[L"length"_k];
            V v_rows = (v_port ? V(std::ceil(((v_cells / (V(v_cells <= V(9)) ? V(3) : V(4)))).number())) : (V(v_cells <= V(7)) ? V(1) : V(2)));
            V v_lines = v_toLines({v_t0, v_rows}).invoke(L"map"_k, {formula([&](Arguments args107) mutable -> V {
                V v_s = args107[0];
                return flatten({v_s});
            })});
            V v_R = v_lines[L"length"_k];
            V v_maxc = maximum(flatten({list({V(1)}), v_lines.invoke(L"map"_k, {formula([&](Arguments args108) mutable -> V {
                V v_l = args108[0];
                return v_l[L"length"_k];
            })})}).items());
            V v_gc = (v_maxc + V(1));
            V v_gr = (v_R + V(1));
            V v_c = minimum({((v_W * V(0.9)) / v_gc), ((v_H * V(0.8)) / v_gr), (v_M * V(0.3))});
            V v_bx = ((v_W / V(2)) - ((v_gc * v_c) / V(2)));
            V v_by = ((v_H / V(2)) - ((v_gr * v_c) / V(2)));
            V v_C = v_card({v_sc});
            V v_board = root[L"mix"_k]({v_C[L"fill"_k], v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"sub"_k]}), v_C[L"fill"_k], V(1.2)}), V(0.3)});
            V v_bl = root[L"mix"_k]({v_board, v_onCol({v_sc, v_board}), V(0.55)});
            V v_ink = v_C[L"text"_k];
            V v_e = v_inE({v_env, V(0.4)});
            V v_a = (v_inC({v_env, V(0.2)}) * v_out);
            V v_g = v_G({v_env, v_a});
            v_g.invoke(L"r"_k, {((v_bx - (v_c * V(0.12))) + (v_M * V(0.008))), ((v_by - (v_c * V(0.12))) + (v_M * V(0.012))), ((v_gc * v_c) + (v_c * V(0.24))), ((v_gr * v_c) + (v_c * V(0.24))), v_darkest({v_sc}), (V(0.3) * v_e)});
            v_g.invoke(L"r"_k, {(v_bx - (v_c * V(0.12))), (v_by - (v_c * V(0.12))), ((v_gc * v_c) + (v_c * V(0.24))), ((v_gr * v_c) + (v_c * V(0.24))), v_board});
            for(V v_i = V(0); V(v_i <= v_gc); (v_i++)){
                verifyBudget();
                v_g.invoke(L"r"_k, {((v_bx + (v_i * v_c)) - v_lw), v_by, (v_lw * V(2)), ((v_gr * v_c) * v_inE({v_env, V(0.45), (v_i * V(0.02))})), v_bl});
            }
            for(V v_j = V(0); V(v_j <= v_gr); (v_j++)){
                verifyBudget();
                v_g.invoke(L"r"_k, {v_bx, ((v_by + (v_j * v_c)) - v_lw), ((v_gc * v_c) * v_inE({v_env, V(0.45), (v_j * V(0.03))})), (v_lw * V(2)), v_bl});
            }
            if(v_Pm[L"stars"_k]){
                V sourceentry109 = list({list({V(1), V(1)}), list({(v_gc - V(1)), (v_gr - V(1))})});
                for(V entry109 : sourceentry109.each()){
                    verifyBudget();
                    V item110 = entry109;
                    V v_i = item110[0u];
                    V v_j = item110[1u];
                    v_g.invoke(L"c"_k, {(v_bx + (v_i * v_c)), (v_by + (v_j * v_c)), (v_c * V(0.035)), v_bl});
                }
            }
            V v_bb = V(nullptr);
            V v_idx = V(0);
            V v_cnt = V(0);
            V sourceentry111 = v_lines;
            for(V entry111 : sourceentry111.each()){
                verifyBudget();
                V v_l = entry111;
                (v_cnt += v_l.invoke(L"filter"_k, {formula([&](Arguments args112) mutable -> V {
                    V v_ch = args112[0];
                    return V(v_ch != L" "_v);
                })})[L"length"_k]);
            }
            V v_redI = (([&](V t)->V{return bool(t) ? V(v_cnt > V(1)) : t;})(v_Pm[L"hasRed"_k]) ? (([&](V t)->V{return bool(t) ? t : V(0);})(v_Pm[L"red"_k]) % v_cnt) : (-V(1)));
            for(V v_r = V(0); V(v_r < v_R); (v_r++)){
                verifyBudget();
                V v_l = v_lines[v_r];
                V v_off = (V(std::floor((((v_gc - v_l[L"length"_k]) / V(2))).number())) + (((v_gc - v_l[L"length"_k]) % V(2)) ? V(0.5) : V(0)));
                for(V v_q = V(0); V(v_q < v_l[L"length"_k]); (v_q++)){
                    verifyBudget();
                    if(V(v_l[v_q] == L" "_v)){
                        continue;
                    }
                    V v_x = (v_bx + (((v_off + v_q) + V(0.5)) * v_c));
                    V v_y = (v_by + ((v_r + V(1)) * v_c));
                    V v_d = (V(0.05) + (v_idx * V(0.055)));
                    V v_ep = v_inB({v_env, V(0.32), v_d, V(1.8)});
                    V v_i = (v_idx++);
                    if(V(v_ep <= V(0))){
                        continue;
                    }
                    V v_gp = v_G({v_env, (v_cl({(v_ep * V(3))}) * v_out)});
                    V v_w2 = (v_c * V(0.39));
                    V v_h2 = (v_c * V(0.44));
                    V v_r0 = v_pose({v_env, v_x, v_y, record({{L"s"_k, v_lerp({V(1.7), V(1), v_ep})}, {L"rot"_k, (root[L"rs"_k]({v_cut[L"seed"_k], v_i, V(4)}) * V(3))}}), formula([=](Arguments ) mutable -> V {
                        V v_pts = list({list({v_x, (v_y - v_h2)}), list({(v_x + (v_w2 * V(0.74))), (v_y - (v_h2 * V(0.58)))}), list({(v_x + v_w2), (v_y + v_h2)}), list({(v_x - v_w2), (v_y + v_h2)}), list({(v_x - (v_w2 * V(0.74))), (v_y - (v_h2 * V(0.58)))})});
                        v_gp.invoke(L"p"_k, {v_pts.invoke(L"map"_k, {formula([&](Arguments args114) mutable -> V {
                            V v_p = args114[0];
                            return list({(v_p[V(0)] + (v_c * V(0.03))), (v_p[V(1)] + (v_c * V(0.045)))});
                        })}), v_darkest({v_sc}), V(0.35)});
                        v_gp.invoke(L"p"_k, {v_pts, v_C[L"fill"_k]});
                        v_gp.invoke(L"pl"_k, {v_pts.invoke(L"concat"_k, {list({v_pts[V(0)]})}), root[L"mix"_k]({v_C[L"fill"_k], v_ink, V(0.45)}), (v_lw * V(2))});
                        return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_l[v_q]}, {L"font"_k, v_Pm[L"font"_k]}, {L"size"_k, (v_c * V(0.5))}, {L"x"_k, v_x}, {L"y"_k, (v_y + (v_c * V(0.06)))}, {L"color"_k, (V(v_i == v_redI) ? v_C[L"acc"_k] : v_ink)}, {L"mi"_k, (v_miAt({v_env, (v_d + V(0.04))}) + (v_i * V(0.5)))}, {L"noHold"_k, V(true)}})});
                    })});
                    (v_bb = v_UB({v_bb, v_r0}));
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"wzNoshi"_v, record({
        {L"name"_k, L"のし紙"_v},
        {L"en"_k, L"Gift Wrap Cord"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"editorial"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args115) mutable -> V {
            V v_rng = args115[0];
            V v_cut = args115[1];
            V v_st = args115[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"knot"_k, v_rng.invoke(L"pick"_k, {list({L"cho"_v, L"cho"_v, L"kiri"_v})})}, {L"emblem"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}, {L"strands"_k, v_rng.invoke(L"int"_k, {V(3), V(5)})}});
        })},
        {L"render"_k, formula([=](Arguments args116) mutable -> V {
            V v_env = args116[0];
            V item117 = v_base({v_env});
            V v_W = item117[L"W"_k];
            V v_H = item117[L"H"_k];
            V v_sc = item117[L"sc"_k];
            V v_cut = item117[L"cut"_k];
            V v_Pm = item117[L"Pm"_k];
            V v_M = item117[L"M"_k];
            V v_port = item117[L"port"_k];
            V v_txt = item117[L"txt"_k];
            V v_out = item117[L"out"_k];
            V v_lw = item117[L"lw"_k];
            V v_pw = (v_W * (v_port ? V(0.9) : V(0.84)));
            V v_ph = (v_H * (v_port ? V(0.56) : V(0.76)));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_x0 = (v_cx - (v_pw / V(2)));
            V v_y0 = (v_cy - (v_ph / V(2)));
            V v_C = v_card({v_sc});
            V v_cA = v_C[L"acc"_k];
            V v_cB = v_plateCol({v_sc, list({v_sc[L"accent2"_k], v_sc[L"sub"_k], v_sc[L"ink"_k]}).invoke(L"filter"_k, {formula([&](Arguments args118) mutable -> V {
                V v_c = args118[0];
                return V(v_c != v_cA);
            })}), v_C[L"fill"_k], V(1.5)});
            V v_ky = (v_y0 + (v_ph * V(0.3)));
            V v_ns = ([&](V t)->V{return bool(t) ? t : V(4);})(v_Pm[L"strands"_k]);
            V v_sp = (v_ph * V(0.011));
            V v_e = v_inE({v_env, V(0.45)});
            V v_a = (v_inC({v_env, V(0.2)}) * v_out);
            V v_g = v_G({v_env, v_a});
            V v_e1 = v_E[L"inOutCubic"_k]({v_cl({((v_env[L"lt"_k] - V(0.1)) / V(0.45))})});
            V v_e2 = v_inB({v_env, V(0.5), V(0.42), V(1.5)});
            return v_pose({v_env, v_cx, v_cy, record({{L"s"_k, (V(0.95) + (V(0.05) * v_e))}, {L"dy"_k, (((V(1) - v_e) * v_M) * V(0.03))}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"r"_k, {(v_x0 + (v_M * V(0.01))), (v_y0 + (v_M * V(0.014))), v_pw, v_ph, v_darkest({v_sc}), V(0.3)});
                v_g.invoke(L"r"_k, {v_x0, v_y0, v_pw, v_ph, v_C[L"fill"_k]});
                for(V v_s = V(0); V(v_s < v_ns); (v_s++)){
                    verifyBudget();
                    V v_yy = (v_ky + (((v_s - ((v_ns - V(1)) / V(2))) * v_sp) * V(2)));
                    v_g.invoke(L"r"_k, {v_x0, (v_yy - (v_sp * V(0.5))), ((v_pw / V(2)) * v_e1), v_sp, v_cB});
                    v_g.invoke(L"r"_k, {((v_x0 + v_pw) - ((v_pw / V(2)) * v_e1)), (v_yy - (v_sp * V(0.5))), ((v_pw / V(2)) * v_e1), v_sp, v_cA});
                }
                if(V(v_e2 > V(0))){
                    v_MP({v_env, (v_a * v_cl({(v_e2 * V(3))})), formula([=](Arguments args120) mutable -> V {
                        V v_ctx = args120[0];
                        V v_u = ((v_ph * V(0.2)) * v_e2);
                        (v_ctx.at(L"lineCap"_k) = L"round"_v);
                        (v_ctx.at(L"lineWidth"_k) = v_sp);
                        for(V v_s = V(0); V(v_s < V(3)); (v_s++)){
                            verifyBudget();
                            V v_q = (V(1) - (v_s * V(0.16)));
                            if(V(v_Pm[L"knot"_k] == L"kiri"_v)){
                                V sourceentry121 = list({(-V(1)), V(1)});
                                for(V entry121 : sourceentry121.each()){
                                    verifyBudget();
                                    V v_d = entry121;
                                    (v_ctx.at(L"strokeStyle"_k) = (V(v_d < V(0)) ? v_cA : v_cB));
                                    v_ctx.invoke(L"beginPath"_k);
                                    v_ctx.invoke(L"moveTo"_k, {v_cx, v_ky});
                                    v_ctx.invoke(L"quadraticCurveTo"_k, {(v_cx + (((v_d * v_u) * V(0.5)) * v_q)), (v_ky - (v_u * V(0.2))), (v_cx + ((v_d * v_u) * (V(0.75) + (v_s * V(0.12))))), (v_ky - (v_u * (V(1) - (v_s * V(0.1)))))});
                                    v_ctx.invoke(L"stroke"_k);
                                }
                                (v_ctx.at(L"strokeStyle"_k) = ((v_s % V(2)) ? v_cA : v_cB));
                                v_ctx.invoke(L"beginPath"_k);
                                v_ctx.invoke(L"ellipse"_k, {v_cx, v_ky, ((v_u * V(0.42)) * v_q), ((v_u * V(0.3)) * v_q), V(0), V(0), v_TAU});
                                v_ctx.invoke(L"stroke"_k);
                            }else{
                                V sourceentry122 = list({(-V(1)), V(1)});
                                for(V entry122 : sourceentry122.each()){
                                    verifyBudget();
                                    V v_d = entry122;
                                    (v_ctx.at(L"strokeStyle"_k) = (V(v_d < V(0)) ? v_cA : v_cB));
                                    v_ctx.invoke(L"beginPath"_k);
                                    v_ctx.invoke(L"moveTo"_k, {v_cx, v_ky});
                                    v_ctx.invoke(L"bezierCurveTo"_k, {(v_cx + (((v_d * v_u) * V(0.5)) * v_q)), (v_ky - ((v_u * V(1.25)) * v_q)), (v_cx + (((v_d * v_u) * V(1.75)) * v_q)), (v_ky - ((v_u * V(0.75)) * v_q)), (v_cx + (((v_d * v_u) * V(1.3)) * v_q)), (v_ky - (v_u * V(0.05)))});
                                    v_ctx.invoke(L"bezierCurveTo"_k, {(v_cx + (((v_d * v_u) * V(0.95)) * v_q)), (v_ky + ((v_u * V(0.3)) * v_q)), (v_cx + ((v_d * v_u) * V(0.4))), (v_ky + (v_u * V(0.12))), v_cx, v_ky});
                                    v_ctx.invoke(L"stroke"_k);
                                    (v_ctx.at(L"strokeStyle"_k) = (V(v_d < V(0)) ? v_cB : v_cA));
                                    v_ctx.invoke(L"beginPath"_k);
                                    v_ctx.invoke(L"moveTo"_k, {v_cx, v_ky});
                                    v_ctx.invoke(L"quadraticCurveTo"_k, {(v_cx + ((v_d * v_u) * V(0.25))), (v_ky + (v_u * V(0.6))), (v_cx + ((v_d * v_u) * (V(0.75) + (v_s * V(0.14))))), (v_ky + (v_u * (V(0.95) - (v_s * V(0.05)))))});
                                    v_ctx.invoke(L"stroke"_k);
                                }
                            }
                        }
                        (v_ctx.at(L"fillStyle"_k) = v_cA);
                        v_ctx.invoke(L"fillRect"_k, {(v_cx - (v_u * V(0.11))), (v_ky - (v_u * V(0.2))), (v_u * V(0.22)), (v_u * V(0.4))});
                        return {};
                    })});
                }
                if(v_Pm[L"emblem"_k]){
                    V v_eh = ((v_ph * V(0.17)) * v_inB({v_env, V(0.4), V(0.5)}));
                    V v_ew = (v_eh * V(0.34));
                    V v_ex = (v_x0 + (v_pw * (v_port ? V(0.88) : V(0.91))));
                    V v_ey = (v_y0 + (v_ph * V(0.14)));
                    v_g.invoke(L"p"_k, {list({list({(v_ex - (v_ew / V(2))), (v_ey - (v_eh * V(0.36)))}), list({v_ex, (v_ey - (v_eh / V(2)))}), list({(v_ex + (v_ew / V(2))), (v_ey - (v_eh * V(0.36)))}), list({(v_ex + (v_ew * V(0.3))), (v_ey + (v_eh / V(2)))}), list({(v_ex - (v_ew * V(0.3))), (v_ey + (v_eh / V(2)))})}), v_cA});
                    v_g.invoke(L"r"_k, {(v_ex - (v_ew * V(0.09))), (v_ey - (v_eh * V(0.4))), (v_ew * V(0.18)), (v_eh * V(0.86)), (V(v_cB == v_cA) ? v_C[L"fill"_k] : v_cB)});
                }
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, (v_y0 + (v_ph * V(0.69))), (v_pw * V(0.84)), (v_ph * V(0.42)), v_C[L"text"_k], V(nullptr), (v_port ? V(3) : V(2)), (v_ph * V(0.3)), record({{L"mi"_k, v_miAt({v_env, V(0.3)})}})});
            })});
        })}
    })});
    v_reg({L"wzGenjiGumo"_v, record({
        {L"name"_k, L"源氏雲"_v},
        {L"en"_k, L"Cloud Bands"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1.1)},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args123) mutable -> V {
            V v_rng = args123[0];
            V v_cut = args123[1];
            V v_st = args123[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"fg"_v, L"accent"_v})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"diag"_v, L"anti"_v, L"both"_v})})}, {L"dust"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(1000000)})}});
        })},
        {L"render"_k, formula([=](Arguments args124) mutable -> V {
            V v_env = args124[0];
            V item125 = v_base({v_env});
            V v_W = item125[L"W"_k];
            V v_H = item125[L"H"_k];
            V v_sc = item125[L"sc"_k];
            V v_cut = item125[L"cut"_k];
            V v_Pm = item125[L"Pm"_k];
            V v_M = item125[L"M"_k];
            V v_port = item125[L"port"_k];
            V v_txt = item125[L"txt"_k];
            V v_out = item125[L"out"_k];
            V v_mo = item125[L"mo"_k];
            V v_gapH = (v_H * (v_port ? V(0.36) : V(0.4)));
            V v_bhh = (v_M * V(0.07));
            V v_sd = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"seed"_k]);
            V v_c1 = (V(v_Pm[L"col"_k] == L"fg"_v) ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.2)}) : root[L"mix"_k]({v_sc[L"bg"_k], v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}), v_sc[L"bg"_k], V(1.3)}), V(0.72)}));
            V v_c2 = root[L"mix"_k]({v_c1, v_sc[L"bg"_k], V(0.4)});
            V v_dust = root[L"mix"_k]({v_c1, v_sc[L"fg"_k], V(0.35)});
            V sourceentry126 = list({V(1), V(0)});
            for(V entry126 : sourceentry126.each()){
                verifyBudget();
                V v_top = entry126;
                V v_rows = minimum({V(14), (V(std::ceil(((((v_H - v_gapH) / V(2)) / v_bhh)).number())) + V(1))});
                for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                    verifyBudget();
                    V v_f = (v_r / maximum({V(1), (v_rows - V(1))}));
                    V v_fromL = (V(v_Pm[L"side"_k] == L"both"_v) ? V(root[L"r"_k]({v_sd, v_top, v_r, V(1)}) < V(0.5)) : V(V(v_Pm[L"side"_k] == L"diag"_v) == V(!V(!v_top))));
                    V v_len = (v_W * v_cl({((V(0.16) + (V(0.75) * V(std::pow((v_f).number(), (V(0.8)).number())))) + (V(0.22) * root[L"rs"_k]({v_sd, v_top, v_r, V(2)}))), V(0.1), V(1.05)}));
                    V v_e = (v_inE({v_env, V(0.7), (V(0.03) * (v_rows - v_r))}) * v_out);
                    V v_drift = (((V(std::sin(((((v_env[L"ltb"_k] * V(0.5)) + (v_r * V(1.3))) + (v_top * V(2)))).number())) * v_W) * V(0.012)) * v_mo);
                    V v_ll = ((v_len * v_e) + (v_drift * v_e));
                    if(V(v_ll <= V(2))){
                        continue;
                    }
                    V v_y = (v_top ? (((v_H / V(2)) - (v_gapH / V(2))) - ((v_r + V(1)) * v_bhh)) : (((v_H / V(2)) + (v_gapH / V(2))) + (v_r * v_bhh)));
                    V v_col = (V(((v_r + v_top) % V(3)) == V(2)) ? v_c2 : v_c1);
                    v_env.invoke(L"rrect"_k, {(v_fromL ? (-v_bhh) : (v_W - v_ll)), v_y, (v_ll + v_bhh), (v_bhh + V(1)), (v_bhh / V(2)), v_col, V(1), V(false)});
                    if(([&](V t)->V{return bool(t) ? V(v_r < V(4)) : t;})(v_Pm[L"dust"_k])){
                        for(V v_d = V(0); V(v_d < V(3)); (v_d++)){
                            verifyBudget();
                            V v_dx = ((v_fromL ? v_ll : (v_W - v_ll)) + (((v_fromL ? V(1) : (-V(1))) * v_bhh) * (V(0.4) + (V(1.6) * root[L"r"_k]({v_sd, v_r, v_d, v_top})))));
                            V v_ds = (v_M * (V(0.004) + (V(0.006) * root[L"r"_k]({v_sd, v_d, v_r, V(9)}))));
                            v_env.invoke(L"rect"_k, {v_dx, (v_y + (v_bhh * root[L"r"_k]({v_sd, v_d, v_r, V(5)}))), v_ds, v_ds, v_dust, (V(0.8) * v_e), V(false)});
                        }
                    }
                }
            }
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_H / V(2)), (v_W * V(0.84)), (v_gapH * V(0.72)), v_sc[L"fg"_k], V(nullptr), (v_port ? V(4) : V(2)), (v_gapH * V(0.5))});
        })}
    })});
    v_reg({L"wzTorii"_v, record({
        {L"name"_k, L"鳥居"_v},
        {L"en"_k, L"Torii Gate"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"calm"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(1)},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args127) mutable -> V {
            V v_rng = args127[0];
            V v_cut = args127[1];
            V v_st = args127[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({L"in"_v, L"in"_v, L"side"_v})})}, {L"sun"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"flip"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args128) mutable -> V {
            V v_env = args128[0];
            V item129 = v_base({v_env});
            V v_W = item129[L"W"_k];
            V v_H = item129[L"H"_k];
            V v_sc = item129[L"sc"_k];
            V v_cut = item129[L"cut"_k];
            V v_Pm = item129[L"Pm"_k];
            V v_M = item129[L"M"_k];
            V v_port = item129[L"port"_k];
            V v_txt = item129[L"txt"_k];
            V v_out = item129[L"out"_k];
            V v_lw = item129[L"lw"_k];
            V v_side = V(v_Pm[L"pos"_k] == L"side"_v);
            V v_gw;
            V v_gh;
            V v_cx;
            V v_y1;
            V v_tb;
            if(V(!v_side)){
                (v_gw = (v_port ? (v_W * V(0.9)) : minimum({(v_W * V(0.68)), (v_H * V(1.2))})));
                (v_gh = (v_port ? (v_H * V(0.6)) : (v_H * V(0.84))));
                (v_cx = (v_W / V(2)));
                (v_y1 = ((v_H / V(2)) + (v_gh / V(2))));
            }else{
                if(v_port){
                    (v_gw = (v_W * V(0.62)));
                    (v_gh = (v_H * V(0.36)));
                    (v_cx = (v_W / V(2)));
                    (v_y1 = (v_H * V(0.46)));
                }else{
                    (v_gw = minimum({(v_W * V(0.36)), (v_H * V(0.7))}));
                    (v_gh = (v_H * V(0.66)));
                    (v_cx = (v_Pm[L"flip"_k] ? (v_W * V(0.76)) : (v_W * V(0.24))));
                    (v_y1 = ((v_H / V(2)) + (v_gh / V(2))));
                }
            }
            V v_y0 = (v_y1 - v_gh);
            V v_red = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}), v_sc[L"bg"_k], V(1.5)});
            V v_cap = root[L"mix"_k]({v_darkest({v_sc}), v_red, V(0.15)});
            if(V(root[L"contrast"_k]({v_cap, v_sc[L"bg"_k]}) < V(1.4))){
                (v_cap = root[L"mix"_k]({v_red, v_sc[L"fg"_k], V(0.45)}));
            }
            V v_a = (v_inC({v_env, V(0.15)}) * v_out);
            V v_g = v_G({v_env, v_a});
            V v_pwd = (v_gw * V(0.058));
            V v_e1 = v_inE({v_env, V(0.5)});
            V v_e2 = v_inE({v_env, V(0.45), V(0.18)});
            V v_e3 = v_inB({v_env, V(0.45), V(0.3), V(1.3)});
            if(v_Pm[L"sun"_k]){
                v_g.invoke(L"c"_k, {v_cx, (v_y0 + (v_gh * V(0.42))), ((v_gw * V(0.3)) * v_inE({v_env, V(0.7)})), v_sc[L"dim"_k], V(0.8)});
            }
            v_g.invoke(L"r"_k, {(v_cx - ((v_gw * V(0.62)) * v_e1)), v_y1, ((v_gw * V(1.24)) * v_e1), (v_lw * V(2)), v_sc[L"sub"_k], V(0.7)});
            V sourceentry130 = list({(-V(1)), V(1)});
            for(V entry130 : sourceentry130.each()){
                verifyBudget();
                V v_s = entry130;
                V v_xb = (v_cx + ((v_s * v_gw) * V(0.36)));
                V v_xt = (v_cx + ((v_s * v_gw) * V(0.335)));
                V v_top = v_lerp({v_y1, (v_y0 + (v_gh * V(0.09))), v_e1});
                V v_xtt = v_lerp({v_xb, v_xt, v_e1});
                v_g.invoke(L"p"_k, {list({list({(v_xb - (v_pwd / V(2))), v_y1}), list({(v_xb + (v_pwd / V(2))), v_y1}), list({(v_xtt + (v_pwd * V(0.44))), v_top}), list({(v_xtt - (v_pwd * V(0.44))), v_top})}), v_red});
                v_g.invoke(L"r"_k, {(v_xb - (v_pwd * V(0.75))), (v_y1 - ((v_gh * V(0.045)) * v_e1)), (v_pwd * V(1.5)), ((v_gh * V(0.045)) * v_e1), v_cap});
            }
            V v_ny = (v_y0 + (v_gh * V(0.25)));
            V v_nh = (v_gh * V(0.05));
            v_g.invoke(L"r"_k, {(v_cx - ((v_gw * V(0.43)) * v_e2)), v_ny, ((v_gw * V(0.86)) * v_e2), v_nh, v_red});
            if(V(v_e3 > V(0))){
                V v_dy = (((-(V(1) - v_e3)) * v_gh) * V(0.22));
                V v_g3 = v_G({v_env, (v_a * v_cl({(v_e3 * V(3))}))});
                V v_th1 = (v_gh * V(0.04));
                V v_th2 = (v_gh * V(0.05));
                V v_curve = formula([=](Arguments args131) mutable -> V {
                    V v_hw = args131[0];
                    V v_yy = args131[1];
                    V v_up = args131[2];
                    return from(record({{L"length"_k, V(13)}}), formula([=](Arguments args132) mutable -> V {
                        V v__ = args132[0];
                        V v_i = args132[1];
                        V v_u = (((v_i / V(12)) * V(2)) - V(1));
                        return list({(v_cx + (v_u * v_hw)), ((v_yy - ((v_up * v_u) * v_u)) + v_dy)});
                    }));
                });
                V v_topE = v_curve({(v_gw * V(0.5)), (v_y0 + (v_gh * V(0.035))), (v_gh * V(0.035))});
                V v_botE = v_curve({(v_gw * V(0.485)), ((v_y0 + (v_gh * V(0.035))) + v_th1), (v_gh * V(0.03))}).invoke(L"reverse"_k);
                V v_top2 = v_curve({(v_gw * V(0.47)), ((v_y0 + (v_gh * V(0.035))) + v_th1), (v_gh * V(0.03))});
                V v_bot2 = v_curve({(v_gw * V(0.455)), (((v_y0 + (v_gh * V(0.035))) + v_th1) + v_th2), (v_gh * V(0.026))}).invoke(L"reverse"_k);
                v_g3.invoke(L"p"_k, {v_top2.invoke(L"concat"_k, {v_bot2}), v_red});
                v_g3.invoke(L"p"_k, {v_topE.invoke(L"concat"_k, {v_botE}), v_cap});
                v_g3.invoke(L"r"_k, {(v_cx - (v_gw * V(0.035))), ((((v_y0 + (v_gh * V(0.035))) + v_th1) + (v_th2 * V(0.8))) + v_dy), (v_gw * V(0.07)), (v_ny - (((v_y0 + (v_gh * V(0.035))) + v_th1) + (v_th2 * V(0.8)))), v_cap});
                v_g3.invoke(L"rs"_k, {(v_cx - (v_gw * V(0.035))), ((((v_y0 + (v_gh * V(0.035))) + v_th1) + (v_th2 * V(0.8))) + v_dy), (v_gw * V(0.07)), (v_ny - (((v_y0 + (v_gh * V(0.035))) + v_th1) + (v_th2 * V(0.8)))), V(0), v_red, (v_lw * V(2))});
            }
            if(V(!v_side)){
                (v_tb = ((v_ny + v_nh) + (v_gh * V(0.04))));
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, (((v_tb + v_y1) - (v_gh * V(0.07))) / V(2)), (v_gw * V(0.6)), (((v_y1 - (v_gh * V(0.07))) - v_tb) * V(0.9)), v_sc[L"fg"_k], V(nullptr), (v_port ? V(4) : V(3)), (v_gh * V(0.3)), record({{L"mi"_k, v_miAt({v_env, V(0.2)})}})});
            }
            if(v_port){
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), (v_H * V(0.71)), (v_W * V(0.86)), (v_H * V(0.34)), v_sc[L"fg"_k], V(nullptr), V(4), (v_H * V(0.14)), record({{L"mi"_k, v_miAt({v_env, V(0.2)})}})});
            }
            return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_Pm[L"flip"_k] ? (v_W * V(0.33)) : (v_W * V(0.67))), (v_H / V(2)), (v_W * V(0.52)), (v_H * V(0.6)), v_sc[L"fg"_k], V(nullptr), V(3), (v_H * V(0.26)), record({{L"mi"_k, v_miAt({v_env, V(0.2)})}})});
        })}
    })});
    v_reg({L"wzUchiwa"_v, record({
        {L"name"_k, L"団扇"_v},
        {L"en"_k, L"Round Fan"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"emotional"_v})},
        {L"ae"_k, L"circle"_v},
        {L"w"_k, V(1)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, v_FIT},
        {L"plan"_k, formula([=](Arguments args133) mutable -> V {
            V v_rng = args133[0];
            V v_cut = args133[1];
            V v_st = args133[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"pat"_k, v_rng.invoke(L"pick"_k, {list({L"nami"_v, L"maru"_v, L"plain"_v})})}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"paper"_v, L"paper"_v, L"accent"_v})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"ribs"_k, v_rng.invoke(L"int"_k, {V(13), V(19)})}});
        })},
        {L"render"_k, formula([=](Arguments args134) mutable -> V {
            V v_env = args134[0];
            V item135 = v_base({v_env});
            V v_W = item135[L"W"_k];
            V v_H = item135[L"H"_k];
            V v_sc = item135[L"sc"_k];
            V v_cut = item135[L"cut"_k];
            V v_Pm = item135[L"Pm"_k];
            V v_M = item135[L"M"_k];
            V v_port = item135[L"port"_k];
            V v_txt = item135[L"txt"_k];
            V v_out = item135[L"out"_k];
            V v_lw = item135[L"lw"_k];
            V v_mo = item135[L"mo"_k];
            V v_ry = (v_port ? minimum({(v_W * V(0.36)), (v_H * V(0.26))}) : (v_H * V(0.36)));
            V v_rx = minimum({(v_ry * V(1.3)), (v_W * V(0.45))});
            V v_cx = (v_W / V(2));
            V v_fy = ((v_H / V(2)) - (v_ry * V(0.24)));
            V v_C = v_card({v_sc});
            V v_fill = (V(v_Pm[L"col"_k] == L"accent"_v) ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k], v_sc[L"fg"_k]})}) : v_C[L"fill"_k]);
            V v_ink = v_onCol({v_sc, v_fill});
            V v_acc = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k]}).invoke(L"filter"_k, {formula([&](Arguments args136) mutable -> V {
                V v_c = args136[0];
                return V(v_c != v_fill);
            })}), v_fill, V(1.6)});
            V v_wood = v_woodOf({v_sc});
            V v_pvx = v_cx;
            V v_pvy = (v_fy + (v_ry * V(0.98)));
            V v_e = v_inB({v_env, V(0.6), V(0), V(1.2)});
            V v_a = (v_inC({v_env, V(0.2)}) * v_out);
            V v_g = v_G({v_env, v_a});
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"dir"_k]);
            V v_rot = ((((v_dir * (V(1) - v_e)) * V(55)) + (((V(std::sin(((v_env[L"ltb"_k] * V(2.1))).number())) * V(2.4)) * v_mo) * v_cl({(v_env[L"lt"_k] - V(0.4))}))) + ((v_dir * v_E[L"inCubic"_k]({v_env[L"pOut"_k]})) * V(30)));
            return v_pose({v_env, v_pvx, (v_pvy + (v_ry * V(0.55))), record({{L"rot"_k, v_rot}}), formula([=](Arguments ) mutable -> V {
                v_g.invoke(L"r"_k, {(v_pvx - (v_ry * V(0.045))), (v_pvy - (v_ry * V(0.1))), (v_ry * V(0.09)), (v_ry * V(0.72)), v_wood});
                V v_face = v_arcP({v_cx, v_fy, v_rx, v_ry, V(0), V(360), V(48)});
                v_g.invoke(L"p"_k, {v_face.invoke(L"map"_k, {formula([&](Arguments args138) mutable -> V {
                    V v_p = args138[0];
                    return list({(v_p[V(0)] + (v_M * V(0.008))), (v_p[V(1)] + (v_M * V(0.012)))});
                })}), v_darkest({v_sc}), V(0.28)});
                v_g.invoke(L"p"_k, {v_face, v_fill});
                v_MP({v_env, v_a, formula([=](Arguments args139) mutable -> V {
                    V v_ctx = args139[0];
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"ellipse"_k, {v_cx, v_fy, v_rx, v_ry, V(0), V(0), v_TAU});
                    v_ctx.invoke(L"clip"_k);
                    if(V(v_Pm[L"pat"_k] == L"nami"_v)){
                        (v_ctx.at(L"fillStyle"_k) = v_acc);
                        for(V v_b = V(0); V(v_b < V(2)); (v_b++)){
                            verifyBudget();
                            (v_ctx.at(L"globalAlpha"_k) = (v_a * (v_b ? V(0.55) : V(0.3))));
                            v_ctx.invoke(L"beginPath"_k);
                            v_ctx.invoke(L"moveTo"_k, {(v_cx - v_rx), (v_fy + v_ry)});
                            for(V v_i = V(0); V(v_i <= V(40)); (v_i++)){
                                verifyBudget();
                                V v_xx = ((v_cx - v_rx) + (((v_rx * V(2)) * v_i) / V(40)));
                                v_ctx.invoke(L"lineTo"_k, {v_xx, ((v_fy + (v_ry * (V(0.56) + (v_b * V(0.16))))) + ((V(std::sin(((((v_i * V(0.5)) + (v_b * V(2))) + ((v_env[L"ltb"_k] * V(0.8)) * v_mo))).number())) * v_ry) * V(0.05)))});
                            }
                            v_ctx.invoke(L"lineTo"_k, {(v_cx + v_rx), (v_fy + v_ry)});
                            v_ctx.invoke(L"closePath"_k);
                            v_ctx.invoke(L"fill"_k);
                        }
                    }else{
                        if(V(v_Pm[L"pat"_k] == L"maru"_v)){
                            (v_ctx.at(L"fillStyle"_k) = v_acc);
                            (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.3)));
                            v_ctx.invoke(L"beginPath"_k);
                            v_ctx.invoke(L"arc"_k, {(v_cx + ((v_rx * V(0.5)) * v_dir)), (v_fy - (v_ry * V(0.45))), (v_ry * V(0.42)), V(0), v_TAU});
                            v_ctx.invoke(L"fill"_k);
                        }
                    }
                    (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.5)));
                    (v_ctx.at(L"strokeStyle"_k) = root[L"mix"_k]({v_fill, v_ink, V(0.25)}));
                    (v_ctx.at(L"lineWidth"_k) = (v_lw * V(1.2)));
                    v_ctx.invoke(L"beginPath"_k);
                    V v_nr = ([&](V t)->V{return bool(t) ? t : V(15);})(v_Pm[L"ribs"_k]);
                    for(V v_i = V(0); V(v_i < v_nr); (v_i++)){
                        verifyBudget();
                        V v_th = (((-V(78)) + ((V(156) * v_i) / (v_nr - V(1)))) * v_DEG);
                        v_ctx.invoke(L"moveTo"_k, {v_pvx, v_pvy});
                        v_ctx.invoke(L"lineTo"_k, {(v_pvx + ((V(std::sin((v_th).number())) * v_rx) * V(2.2))), (v_pvy - ((V(std::cos((v_th).number())) * v_ry) * V(2.2)))});
                    }
                    v_ctx.invoke(L"stroke"_k);
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    (v_ctx.at(L"fillStyle"_k) = v_sc[L"bg"_k]);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"ellipse"_k, {v_pvx, v_pvy, (v_rx * V(0.26)), (v_ry * V(0.2)), V(0), V(0), v_TAU});
                    v_ctx.invoke(L"fill"_k);
                    (v_ctx.at(L"strokeStyle"_k) = v_wood);
                    (v_ctx.at(L"lineWidth"_k) = (v_lw * V(1.6)));
                    v_ctx.invoke(L"beginPath"_k);
                    for(V v_i = V(0); V(v_i < v_nr); (v_i++)){
                        verifyBudget();
                        V v_th = (((-V(78)) + ((V(156) * v_i) / (v_nr - V(1)))) * v_DEG);
                        v_ctx.invoke(L"moveTo"_k, {v_pvx, v_pvy});
                        v_ctx.invoke(L"lineTo"_k, {(v_pvx + ((V(std::sin((v_th).number())) * v_rx) * V(0.3))), (v_pvy - ((V(std::cos((v_th).number())) * v_ry) * V(0.3)))});
                    }
                    v_ctx.invoke(L"stroke"_k);
                    return {};
                })});
                v_g.invoke(L"pl"_k, {v_face, root[L"mix"_k]({v_fill, v_ink, V(0.5)}), (v_lw * V(2.5))});
                v_g.invoke(L"r"_k, {(v_pvx - (v_ry * V(0.045))), (v_pvy - (v_ry * V(0.02))), (v_ry * V(0.09)), (v_ry * V(0.1)), v_wood});
                return v_fitMain({v_env, v_txt, v_Pm[L"font"_k], v_cx, (v_fy - (v_ry * V(0.1))), (v_rx * V(1.36)), (v_ry * V(0.86)), v_ink, V(nullptr), V(3), (v_ry * V(0.56)), record({{L"mi"_k, v_miAt({v_env, V(0.25)})}, {L"noHold"_k, V(true)}})});
            })});
        })}
    })});
    v_reg({L"wzSudare"_v, record({
        {L"name"_k, L"すだれ"_v},
        {L"en"_k, L"Bamboo Blind"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"ae"_k, L"center"_v},
        {L"w"_k, V(0.9)},
        {L"fits"_k, v_FIT},
        {L"enterBias"_k, record({{L"cut"_k, V(1.6)}, {L"blur"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args140) mutable -> V {
            V v_rng = args140[0];
            V v_cut = args140[1];
            V v_st = args140[2];
            return record({{L"font"_k, v_fontPick({v_rng, v_st})}, {L"kind"_k, v_rng.invoke(L"pick"_k, {list({L"one"_v, L"one"_v, L"two"_v})})}, {L"lift"_k, v_rng.invoke(L"range"_k, {V(0.24), V(0.32)})}, {L"tassel"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args141) mutable -> V {
            V v_env = args141[0];
            V item142 = v_base({v_env});
            V v_W = item142[L"W"_k];
            V v_H = item142[L"H"_k];
            V v_sc = item142[L"sc"_k];
            V v_cut = item142[L"cut"_k];
            V v_Pm = item142[L"Pm"_k];
            V v_M = item142[L"M"_k];
            V v_port = item142[L"port"_k];
            V v_txt = item142[L"txt"_k];
            V v_out = item142[L"out"_k];
            V v_lw = item142[L"lw"_k];
            V v_two = V(v_Pm[L"kind"_k] == L"two"_v);
            V v_lift = (v_H * ([&](V t)->V{return bool(t) ? t : V(0.28);})(v_Pm[L"lift"_k]));
            V v_top = (v_H * V(0.045));
            V v_pitch = (v_M * V(0.02));
            V v_op = (v_E[L"inOutCubic"_k]({v_cl({((v_env[L"ltb"_k] - V(0.08)) / V(0.75))})}) * (V(1) - v_E[L"inOutCubic"_k]({(V(v_env[L"cut"_k][L"outDur"_k] > V(0)) ? v_cl({((v_env[L"ltb"_k] - (v_env[L"cut"_k][L"dur"_k] - v_env[L"cut"_k][L"outDur"_k])) / v_env[L"cut"_k][L"outDur"_k])}) : V(0))})));
            V v_yEnd = ((v_lift + (v_two ? (v_H * V(0.05)) : V(0))) + (v_pitch * V(4.5)));
            V v_bb = v_fitMain({v_env, v_txt, v_Pm[L"font"_k], (v_W / V(2)), ((v_yEnd + (v_H * V(0.95))) / V(2)), (v_W * V(0.84)), (((v_H * V(0.95)) - v_yEnd) * V(0.74)), v_sc[L"fg"_k], V(nullptr), (v_port ? V(4) : V(2)), (v_M * V(0.3)), record({{L"mi"_k, v_miAt({v_env, V(0.35)})}})});
            V v_slat = root[L"mix"_k]({v_sc[L"bg"_k], v_plateCol({v_sc, list({v_sc[L"sub"_k], v_sc[L"fg"_k]}), v_sc[L"bg"_k], V(1.3)}), V(0.6)});
            V v_back = root[L"mix"_k]({v_sc[L"bg"_k], v_slat, V(0.45)});
            V v_thr = root[L"mix"_k]({v_slat, v_darkest({v_sc}), V(0.45)});
            V v_acc = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]})});
            V v_a = (v_cl({(v_env[L"lt"_k] / V(0.1))}) * (V(1) - v_cl({((v_env[L"pOut"_k] - V(0.92)) / V(0.08))})));
            V v_blinds = (v_two ? list({list({(v_W * V(0.015)), (v_W * V(0.475)), V(0)}), list({(v_W * V(0.51)), (v_W * V(0.475)), (v_H * V(0.05))})}) : list({list({(v_W * V(0.015)), (v_W * V(0.97)), V(0)})}));
            v_MP({v_env, v_a, formula([=](Arguments args143) mutable -> V {
                V v_ctx = args143[0];
                V sourceentry144 = v_blinds;
                for(V entry144 : sourceentry144.each()){
                    verifyBudget();
                    V item145 = entry144;
                    V v_x = item145[0u];
                    V v_w = item145[1u];
                    V v_dl = item145[2u];
                    V v_yb = v_lerp({(v_H * V(0.985)), (v_lift + v_dl), v_op});
                    V v_n = minimum({V(120), V(std::floor((((v_yb - v_top) / v_pitch)).number()))});
                    (v_ctx.at(L"fillStyle"_k) = v_back);
                    v_ctx.invoke(L"fillRect"_k, {v_x, v_top, v_w, (v_yb - v_top)});
                    (v_ctx.at(L"fillStyle"_k) = v_slat);
                    v_ctx.invoke(L"beginPath"_k);
                    for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                        verifyBudget();
                        v_ctx.invoke(L"rect"_k, {v_x, ((v_top + (v_i * v_pitch)) + (v_pitch * V(0.2))), v_w, (v_pitch * V(0.6))});
                    }
                    v_ctx.invoke(L"fill"_k);
                    (v_ctx.at(L"fillStyle"_k) = v_thr);
                    V sourceentry146 = list({V(0.08), V(0.36), V(0.64), V(0.92)});
                    for(V entry146 : sourceentry146.each()){
                        verifyBudget();
                        V v_f = entry146;
                        v_ctx.invoke(L"fillRect"_k, {((v_x + (v_w * v_f)) - v_lw), v_top, (v_lw * V(2)), (v_yb - v_top)});
                    }
                    V v_rh = (v_pitch * v_lerp({V(1.4), V(3.6), v_op}));
                    (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_slat, v_darkest({v_sc}), V(0.25)}));
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"roundRect"_k, {(v_x - (v_pitch * V(0.3))), (v_yb - (v_rh * V(0.4))), (v_w + (v_pitch * V(0.6))), v_rh, (v_rh / V(2))});
                    v_ctx.invoke(L"fill"_k);
                    (v_ctx.at(L"fillStyle"_k) = v_acc);
                    v_ctx.invoke(L"fillRect"_k, {(v_x - (v_pitch * V(0.2))), (v_top - (v_pitch * V(1.3))), (v_w + (v_pitch * V(0.4))), (v_pitch * V(1.6))});
                    if(v_Pm[L"tassel"_k]){
                        V sourceentry147 = list({V(0.22), V(0.78)});
                        for(V entry147 : sourceentry147.each()){
                            verifyBudget();
                            V v_f = entry147;
                            V v_tx = (v_x + (v_w * v_f));
                            V v_ty = (v_yb + (v_rh * V(0.6)));
                            v_ctx.invoke(L"fillRect"_k, {(v_tx - (v_lw * V(1.5))), v_top, (v_lw * V(3)), ((v_ty - v_top) + v_pitch)});
                            v_ctx.invoke(L"beginPath"_k);
                            v_ctx.invoke(L"arc"_k, {v_tx, (v_ty + (v_pitch * V(1.4))), (v_pitch * V(0.55)), V(0), v_TAU});
                            v_ctx.invoke(L"fill"_k);
                            v_ctx.invoke(L"fillRect"_k, {(v_tx - (v_pitch * V(0.42))), (v_ty + (v_pitch * V(1.7))), (v_pitch * V(0.84)), ((v_pitch * V(2.2)) * (V(0.4) + (V(0.6) * v_op)))});
                        }
                    }
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    V v_DU = formula([=](Arguments args148) mutable -> V {
        V v_env = args148[0];
        return (minimum({v_env[L"W"_k], v_env[L"H"_k]}) / V(1080));
    });
    V v_MG = formula([=](Arguments args149) mutable -> V {
        V v_env = args149[0];
        return (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.05));
    });
    V v_visC = formula([=](Arguments args150) mutable -> V {
        V v_env = args150[0];
        V v_c = args150[1];
        return (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_env[L"sc"_k][L"bg"_k]}) >= V(1.6)) : t;})(v_c) ? v_c : v_env[L"sc"_k][L"fg"_k]);
    });
    V v_ACC = formula([=](Arguments args151) mutable -> V {
        V v_env = args151[0];
        return v_visC({v_env, v_env[L"sc"_k][L"accent"_k]});
    });
    V v_COL = formula([=](Arguments args152) mutable -> V {
        V v_env = args152[0];
        V v_p = args152[1];
        return (v_p[L"accent"_k] ? v_ACC({v_env}) : v_env[L"sc"_k][L"fg"_k]);
    });
    V v_ein = formula([=](Arguments args153) mutable -> V {
        V v_t = args153[0];
        V v_d = fallback(args153[1], V(0.4));
        V v_delay = fallback(args153[2], V(0));
        V v_ease = fallback(args153[3], v_E[L"outExpo"_k]);
        return v_ease({v_cl({((v_t - v_delay) / v_d)})});
    });
    V v_eback = formula([=](Arguments args154) mutable -> V {
        V v_t = args154[0];
        V v_d = fallback(args154[1], V(0.4));
        V v_delay = fallback(args154[2], V(0));
        V v_s = fallback(args154[3], V(1.6));
        V v_k = v_cl({((v_t - v_delay) / v_d)});
        return (V(v_k <= V(0)) ? V(0) : (V(v_k >= V(1)) ? V(1) : v_E[L"outBack"_k]({v_k, v_s})));
    });
    V v_wrap = formula([=](Arguments args155) mutable -> V {
        V v_v = args155[0];
        V v_m = args155[1];
        return (((v_v % v_m) + v_m) % v_m);
    });
    V v_bwOf = formula([=](Arguments args156) mutable -> V {
        V v_bb = args156[0];
        return (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
    });
    V v_bhOf = formula([=](Arguments args157) mutable -> V {
        V v_bb = args157[0];
        return (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
    });
    V v_hit = formula([=](Arguments args158) mutable -> V {
        V v_x0 = args158[0];
        V v_y0 = args158[1];
        V v_x1 = args158[2];
        V v_y1 = args158[3];
        V v_bb = args158[4];
        V v_pad = fallback(args158[5], V(0));
        return V(!([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_bb[L"y1"_k] + v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_y1 < (v_bb[L"y0"_k] - v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_x0 > (v_bb[L"x1"_k] + v_pad));})(V(v_x1 < (v_bb[L"x0"_k] - v_pad))))));
    });
    V v_BBC = cache();
    bindFormula(v_getBB, [=](Arguments args159) mutable -> V {
        V v_env = args159[0];
        V v_bb = args159[1];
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
            (v_b.at(L"cx"_k) = ((v_b[L"x0"_k] + v_b[L"x1"_k]) / V(2)));
            (v_b.at(L"cy"_k) = ((v_b[L"y0"_k] + v_b[L"y1"_k]) / V(2)));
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
        return record({{L"x0"_k, v_d[L"x0"_k]}, {L"x1"_k, v_d[L"x1"_k]}, {L"y0"_k, v_d[L"y0"_k]}, {L"y1"_k, v_d[L"y1"_k]}, {L"cx"_k, ((v_d[L"x0"_k] + v_d[L"x1"_k]) / V(2))}, {L"cy"_k, ((v_d[L"y0"_k] + v_d[L"y1"_k]) / V(2))}});
    });
    bindFormula(v_spot, [=](Arguments args160) mutable -> V {
        V v_env = args160[0];
        V v_bb = args160[1];
        V v_w = args160[2];
        V v_h = args160[3];
        V v_p = args160[4];
        V v_gap = args160[5];
        V item161 = v_env;
        V v_W = item161[L"W"_k];
        V v_H = item161[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.7));
        V v_sx = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_sy = (v_p[L"low"_k] ? V(1) : (-V(1)));
        V v_ord = list({list({v_sx, v_sy}), list({(-v_sx), v_sy}), list({v_sx, (-v_sy)}), list({(-v_sx), (-v_sy)})});
        V v_near = list({});
        V v_cor = list({});
        V sourceentry162 = v_ord;
        for(V entry162 : sourceentry162.each()){
            verifyBudget();
            V item163 = entry162;
            V v_a = item163[0u];
            V v_b = item163[1u];
            v_near.invoke(L"push"_k, {list({(V(v_a > V(0)) ? (v_bb[L"x1"_k] + v_gap) : ((v_bb[L"x0"_k] - v_gap) - v_w)), v_cl({(v_bb[L"cy"_k] - (v_h / V(2))), v_m, maximum({v_m, ((v_H - v_m) - v_h)})})})});
            v_near.invoke(L"push"_k, {list({v_cl({(V(v_a > V(0)) ? (v_bb[L"x1"_k] - v_w) : v_bb[L"x0"_k]), v_m, maximum({v_m, ((v_W - v_m) - v_w)})}), (V(v_b > V(0)) ? (v_bb[L"y1"_k] + v_gap) : ((v_bb[L"y0"_k] - v_gap) - v_h))})});
            v_cor.invoke(L"push"_k, {list({(V(v_a > V(0)) ? ((v_W - v_m) - v_w) : v_m), (V(v_b > V(0)) ? ((v_H - v_m) - v_h) : v_m)})});
        }
        V v_all = (v_p[L"corner"_k] ? v_cor.invoke(L"concat"_k, {v_near}) : v_near.invoke(L"concat"_k, {v_cor}));
        V sourceentry164 = v_all;
        for(V entry164 : sourceentry164.each()){
            verifyBudget();
            V item165 = entry164;
            V v_x = item165[0u];
            V v_y = item165[1u];
            if(([&](V t)->V{return bool(t) ? t : V((v_y + v_h) > ((v_H - v_m) + V(1)));})(([&](V t)->V{return bool(t) ? t : V((v_x + v_w) > ((v_W - v_m) + V(1)));})(([&](V t)->V{return bool(t) ? t : V(v_y < (v_m - V(1)));})(V(v_x < (v_m - V(1))))))){
                continue;
            }
            if(V(!v_hit({v_x, v_y, (v_x + v_w), (v_y + v_h), v_bb, (v_gap * V(0.4))}))){
                return record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"ok"_k, V(true)}});
            }
        }
        return record({{L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"ok"_k, V(false)}});
    });
    bindFormula(v_spotFit, [=](Arguments args166) mutable -> V {
        V v_env = args166[0];
        V v_bb = args166[1];
        V v_w = args166[2];
        V v_h = args166[3];
        V v_p = args166[4];
        V v_gap = args166[5];
        V sourceentry167 = list({V(1), V(0.78), V(0.6), V(0.46)});
        for(V entry167 : sourceentry167.each()){
            verifyBudget();
            V v_k = entry167;
            V v_s = v_spot({v_env, v_bb, (v_w * v_k), (v_h * v_k), v_p, (v_gap * v_k)});
            if(v_s[L"ok"_k]){
                return record({{L"x"_k, v_s[L"x"_k]}, {L"y"_k, v_s[L"y"_k]}, {L"k"_k, v_k}});
            }
        }
        return V(nullptr);
    });
    bindFormula(v_D, [=](Arguments args168) mutable -> V {
        V v_key = args168[0];
        V v_name = args168[1];
        V v_en = args168[2];
        V v_tags = args168[3];
        V v_w = args168[4];
        V v_ae = args168[5];
        V v_layer = args168[6];
        V v_fn = args168[7];
        V v_extra = args168[8];
        root[L"register"_k]({L"decor"_v, v_key, assign({record({
            {L"name"_k, v_name},
            {L"en"_k, v_en},
            {L"tags"_k, v_tags},
            {L"w"_k, v_w},
            {L"ae"_k, v_ae},
            {L"layer"_k, v_layer},
            {L"wa"_k, V(true)},
            {L"draw"_k, formula([=](Arguments args169) mutable -> V {
                V v_env = args169[0];
                V v_bb0 = args169[1];
                V v_p = args169[2];
                if(V(v_env[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_s = v_cl({(([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"inDur"_k] : t;})(v_env[L"cut"_k])) * V(0.5)), V(0), V(0.3)});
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
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup170{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_fn({v_env, v_ctx, v_getBB({v_env, v_bb0}), v_q, v_t, v_o, v_DU({v_env}), (v_env[L"fx"_k] ? v_env[L"fx"_k][L"motion"_k] : V(0.6))});
                }}
                return {};
            })}
        }), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)}), v_P});
        return {};
    });
    V v_polyFill = formula([=](Arguments args171) mutable -> V {
        V v_ctx = args171[0];
        V v_pts = args171[1];
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
        for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
            verifyBudget();
            v_ctx.invoke(L"lineTo"_k, {v_pts[v_i][V(0)], v_pts[v_i][V(1)]});
        }
        v_ctx.invoke(L"closePath"_k);
        v_ctx.invoke(L"fill"_k);
        return {};
    });
    V v_yukiwaPath = formula([=](Arguments args172) mutable -> V {
        V v_ctx = args172[0];
        V v_x = args172[1];
        V v_y = args172[2];
        V v_R = args172[3];
        V v_rot = args172[4];
        V v_N = V(84);
        for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
            verifyBudget();
            V v_th = ((v_i / v_N) * v_TAU);
            V v_u = ((v_th / (v_TAU / V(6))) % V(1));
            V v_d = (minimum({v_u, (V(1) - v_u)}) * (v_TAU / V(6)));
            V v_r = (v_R * (V(1) - (V(0.17) * V(std::exp((((-(v_d / V(0.075))) * (v_d / V(0.075)))).number())))));
            V v_px = (v_x + (V(std::cos(((v_th + v_rot)).number())) * v_r));
            V v_py = (v_y + (V(std::sin(((v_th + v_rot)).number())) * v_r));
            if(v_i){
                v_ctx.invoke(L"lineTo"_k, {v_px, v_py});
            }else{
                v_ctx.invoke(L"moveTo"_k, {v_px, v_py});
            }
        }
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    v_D({L"wzShippo"_v, L"七宝"_v, L"Interlocked Circles"_v, list({L"calm"_v, L"graphic"_v, L"editorial"_v}), V(1), L"grid"_v, L"front"_v, formula([=](Arguments args173) mutable -> V {
        V v_env = args173[0];
        V v_ctx = args173[1];
        V v_bb = args173[2];
        V v_p = args173[3];
        V v_t = args173[4];
        V v_o = args173[5];
        V v_u = args173[6];
        V v_mo = args173[7];
        V v_r = ((V(30) * v_u) * (v_p[L"big"_k] ? V(1.3) : V(1)));
        V v_shape = (v_p[L"v"_k] % V(3));
        V v_w0 = (V(v_shape == V(0)) ? (v_r * V(6.2)) : (V(v_shape == V(1)) ? v_cl({(v_bwOf({v_bb}) * V(0.8)), (v_r * V(8)), (v_env[L"W"_k] * V(0.7))}) : (v_r * V(8))));
        V v_h0 = (V(v_shape == V(0)) ? (v_r * V(6.2)) : (V(v_shape == V(1)) ? (v_r * V(3)) : (v_r * V(4.4))));
        V v_sp = v_spotFit({v_env, v_bb, v_w0, v_h0, v_p, (V(26) * v_u)});
        if(V(!v_sp)){
            return V{};
        }
        V v_w = (v_w0 * v_sp[L"k"_k]);
        V v_h = (v_h0 * v_sp[L"k"_k]);
        V v_x0 = v_sp[L"x"_k];
        V v_y0 = v_sp[L"y"_k];
        V v_e = v_ein({v_t, V(0.6), V(0), v_E[L"inOutCubic"_k]});
        V v_c = v_COL({v_env, v_p});
        V v_ac = (v_p[L"accent"_k] ? v_env[L"sc"_k][L"fg"_k] : v_ACC({v_env}));
        V v_outline = formula([=](Arguments ) mutable -> V {
            v_ctx.invoke(L"beginPath"_k);
            if(V(v_shape == V(0))){
                v_ctx.invoke(L"arc"_k, {(v_x0 + (v_w / V(2))), (v_y0 + (v_h / V(2))), ((v_w / V(2)) * v_e), V(0), v_TAU});
            }else{
                v_ctx.invoke(L"rect"_k, {(v_p[L"right"_k] ? (v_x0 + (v_w * (V(1) - v_e))) : v_x0), v_y0, (v_w * v_e), v_h});
            }
            return {};
        });
        v_outline({});
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"clip"_k);
        V v_ox = v_wrap({(((v_env[L"ltb"_k] * V(7)) * v_u) * v_mo), (V(2) * v_r)});
        V v_ni = minimum({V(60), (V(std::ceil(((v_w / v_r)).number())) + V(3))});
        V v_nj = minimum({V(40), (V(std::ceil(((v_h / v_r)).number())) + V(3))});
        (v_ctx.at(L"globalAlpha"_k) = (V(0.85) * v_o));
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = (V(2) * v_u));
        v_ctx.invoke(L"beginPath"_k);
        for(V v_j = (-V(1)); V(v_j < v_nj); (v_j++)){
            verifyBudget();
            for(V v_i = (-V(2)); V(v_i < v_ni); (v_i++)){
                verifyBudget();
                if(((v_i + v_j) & V(1))){
                    continue;
                }
                V v_x = ((v_x0 + (v_i * v_r)) + v_ox);
                V v_y = (v_y0 + (v_j * v_r));
                v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
                v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
            }
        }
        v_ctx.invoke(L"stroke"_k);
        (v_ctx.at(L"fillStyle"_k) = v_ac);
        v_ctx.invoke(L"beginPath"_k);
        for(V v_j = (-V(1)); V(v_j < v_nj); (v_j++)){
            verifyBudget();
            for(V v_i = (-V(2)); V(v_i < v_ni); (v_i++)){
                verifyBudget();
                if(((v_i + v_j) & V(1))){
                    continue;
                }
                V v_x = ((v_x0 + (v_i * v_r)) + v_ox);
                V v_y = (v_y0 + (v_j * v_r));
                V v_d = ((v_r * V(0.17)) * (V(1) + (V(0.35) * V(std::sin((((v_env[L"ltb"_k] * V(2.2)) + ((v_i + v_j) * V(0.7)))).number())))));
                v_ctx.invoke(L"moveTo"_k, {(v_x + v_d), v_y});
                v_ctx.invoke(L"arc"_k, {v_x, v_y, v_d, V(0), v_TAU});
            }
        }
        v_ctx.invoke(L"fill"_k);
        v_ctx.invoke(L"restore"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_o);
        (v_ctx.at(L"strokeStyle"_k) = v_c);
        (v_ctx.at(L"lineWidth"_k) = (V(3) * v_u));
        v_outline({});
        v_ctx.invoke(L"stroke"_k);
        return {};
    })});
    v_D({L"wzYagasuri"_v, L"矢絣"_v, L"Arrow Feather Strips"_v, list({L"graphic"_v, L"pop"_v, L"editorial"_v}), V(1), L"stripes"_v, L"front"_v, formula([=](Arguments args175) mutable -> V {
        V v_env = args175[0];
        V v_ctx = args175[1];
        V v_bb = args175[2];
        V v_p = args175[3];
        V v_t = args175[4];
        V v_o = args175[5];
        V v_u = args175[6];
        V v_mo = args175[7];
        V item176 = v_env;
        V v_W = item176[L"W"_k];
        V v_H = item176[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.7));
        V v_sw = ((V(46) * v_u) * (v_p[L"big"_k] ? V(1.3) : V(1)));
        V v_gap = (V(14) * v_u);
        V v_g0 = (V(30) * v_u);
        V v_horiz = V(false);
        V v_plus = V(!V(!v_p[L"right"_k]));
        V v_fr = list({(((v_W - v_m) - v_bb[L"x1"_k]) - v_g0), ((v_bb[L"x0"_k] - v_g0) - v_m), (((v_H - v_m) - v_bb[L"y1"_k]) - v_g0), ((v_bb[L"y0"_k] - v_g0) - v_m)});
        if(V((v_plus ? v_fr[V(0)] : v_fr[V(1)]) < v_sw)){
            (v_plus = V(!v_plus));
        }
        V v_free = (v_plus ? v_fr[V(0)] : v_fr[V(1)]);
        if(V(v_free < v_sw)){
            (v_horiz = V(true));
            (v_plus = V(!V(!v_p[L"low"_k])));
            if(V((v_plus ? v_fr[V(2)] : v_fr[V(3)]) < v_sw)){
                (v_plus = V(!v_plus));
            }
            (v_free = (v_plus ? v_fr[V(2)] : v_fr[V(3)]));
            if(V(v_free < v_sw)){
                return V{};
            }
        }
        V v_n = maximum({V(1), minimum({v_p[L"n"_k], V(std::floor((((v_free + v_gap) / (v_sw + v_gap))).number()))})});
        V v_AM = (v_horiz ? v_W : v_H);
        V v_h = (v_horiz ? v_cl({(v_bwOf({v_bb}) * V(1.02)), (V(280) * v_u), (v_W - (v_m * V(2)))}) : v_cl({(v_bhOf({v_bb}) * V(1.25)), (V(280) * v_u), (v_H * V(0.8))}));
        V v_mid = v_cl({(v_horiz ? v_bb[L"cx"_k] : v_bb[L"cy"_k]), ((v_h / V(2)) + v_m), maximum({((v_h / V(2)) + v_m), ((v_AM - (v_h / V(2))) - v_m)})});
        V v_c = v_COL({v_env, v_p});
        V v_ph = (v_sw * V(0.8));
        V v_e0 = (v_horiz ? (v_plus ? v_bb[L"y1"_k] : v_bb[L"y0"_k]) : (v_plus ? v_bb[L"x1"_k] : v_bb[L"x0"_k]));
        for(V v_k = V(0); V(v_k < v_n); (v_k++)){
            verifyBudget();
            V v_ec = (v_e0 + ((v_plus ? V(1) : (-V(1))) * ((v_g0 + (v_sw / V(2))) + (v_k * (v_sw + v_gap)))));
            V v_e = v_ein({v_t, V(0.55), (v_k * V(0.09))});
            V v_hh = (v_h * v_e);
            V v_dir = ((v_k % V(2)) ? (-V(1)) : V(1));
            V v_x0 = ((-v_sw) / V(2));
            if(V(v_hh < V(2))){
                continue;
            }
            v_ctx.invoke(L"save"_k);
            if(v_horiz){
                v_ctx.invoke(L"translate"_k, {v_mid, v_ec});
                v_ctx.invoke(L"rotate"_k, {((-V(3.141592653589793)) / V(2))});
            }else{
                v_ctx.invoke(L"translate"_k, {v_ec, v_mid});
            }
            (v_ctx.at(L"globalAlpha"_k) = v_o);
            (v_ctx.at(L"fillStyle"_k) = v_c);
            v_ctx.invoke(L"fillRect"_k, {(v_x0 - (V(3) * v_u)), ((-v_hh) / V(2)), (V(2) * v_u), v_hh});
            v_ctx.invoke(L"fillRect"_k, {((v_x0 + v_sw) + v_u), ((-v_hh) / V(2)), (V(2) * v_u), v_hh});
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {v_x0, ((-v_hh) / V(2)), v_sw, v_hh});
            v_ctx.invoke(L"clip"_k);
            V v_off = v_wrap({((((v_env[L"ltb"_k] * V(22)) * v_u) * v_mo) * v_dir), (v_ph * V(2))});
            V v_sl = ((v_dir * v_sw) * V(0.5));
            V v_gp = (V(1.5) * v_u);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.85) * v_o));
            (v_ctx.at(L"fillStyle"_k) = (([&](V t)->V{return bool(t) ? V(!v_p[L"accent"_k]) : t;})(V(v_k == V(1))) ? v_ACC({v_env}) : v_c));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_r = V(0), v_y = ((((-v_h) / V(2)) - (v_ph * V(6))) + v_off); ([&](V t)->V{return bool(t) ? V(v_y < ((v_h / V(2)) + (v_ph * V(2)))) : t;})(V(v_r < V(80))); ((v_r++), (v_y += (v_ph * V(2))))){
                verifyBudget();
                v_ctx.invoke(L"moveTo"_k, {v_x0, v_y});
                v_ctx.invoke(L"lineTo"_k, {(-v_gp), (v_y + v_sl)});
                v_ctx.invoke(L"lineTo"_k, {(-v_gp), ((v_y + v_sl) + v_ph)});
                v_ctx.invoke(L"lineTo"_k, {v_x0, (v_y + v_ph)});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"moveTo"_k, {(v_x0 + v_sw), v_y});
                v_ctx.invoke(L"lineTo"_k, {v_gp, (v_y + v_sl)});
                v_ctx.invoke(L"lineTo"_k, {v_gp, ((v_y + v_sl) + v_ph)});
                v_ctx.invoke(L"lineTo"_k, {(v_x0 + v_sw), (v_y + v_ph)});
                v_ctx.invoke(L"closePath"_k);
            }
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"restore"_k);
        }
        return {};
    })});
    v_D({L"wzUroko"_v, L"鱗文"_v, L"Scale Triangles"_v, list({L"graphic"_v, L"pop"_v, L"glitch"_v}), V(1), L"shapes"_v, L"front"_v, formula([=](Arguments args177) mutable -> V {
        V v_env = args177[0];
        V v_ctx = args177[1];
        V v_bb = args177[2];
        V v_p = args177[3];
        V v_t = args177[4];
        V v_o = args177[5];
        V v_u = args177[6];
        V v_mo = args177[7];
        V item178 = v_env;
        V v_W = item178[L"W"_k];
        V v_H = item178[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.7));
        V v_b = ((V(42) * v_u) * (v_p[L"big"_k] ? V(1.3) : V(1)));
        V v_th = (v_b * V(0.82));
        V v_g0 = (V(24) * v_u);
        V v_roomB = (((v_H - v_m) - v_bb[L"y1"_k]) - v_g0);
        V v_roomT = ((v_bb[L"y0"_k] - v_g0) - v_m);
        V v_low = V(!V(!v_p[L"low"_k]));
        if(V((v_low ? v_roomB : v_roomT) < v_th)){
            (v_low = V(!v_low));
        }
        V v_room = (v_low ? v_roomB : v_roomT);
        if(V(v_room < v_th)){
            return V{};
        }
        V v_rows = maximum({V(1), minimum({v_p[L"n"_k], V(std::floor(((v_room / v_th)).number()))})});
        V v_wd = v_cl({v_bwOf({v_bb}), (V(5) * v_b), (v_W - (v_m * V(2)))});
        V v_n = minimum({V(48), V(std::floor(((v_wd / v_b)).number()))});
        V v_x0 = v_cl({(v_bb[L"cx"_k] - ((v_n * v_b) / V(2))), v_m, maximum({v_m, ((v_W - v_m) - (v_n * v_b))})});
        V v_c = v_COL({v_env, v_p});
        V v_ac = (v_p[L"accent"_k] ? v_env[L"sc"_k][L"fg"_k] : v_ACC({v_env}));
        for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
            verifyBudget();
            V v_cnt = (v_n - (v_r % V(2)));
            V v_yb = (v_low ? ((v_bb[L"y1"_k] + v_g0) + ((v_r + V(1)) * v_th)) : ((v_bb[L"y0"_k] - v_g0) - (v_r * v_th)));
            (v_ctx.at(L"fillStyle"_k) = ((v_r % V(2)) ? v_ac : v_c));
            for(V v_i = V(0); V(v_i < v_cnt); (v_i++)){
                verifyBudget();
                V v_idx = (v_p[L"right"_k] ? ((v_cnt - V(1)) - v_i) : v_i);
                V v_e = (v_eback({v_t, V(0.3), ((v_idx * V(0.022)) + (v_r * V(0.1)))}) * v_o);
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_cx = (v_x0 + (((v_i + V(0.5)) + ((v_r % V(2)) * V(0.5))) * v_b));
                V v_cyy = (v_yb - (v_th / V(3)));
                V v_hw = ((v_b / V(2)) * v_e);
                (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), (v_o * (V(0.62) + (V(0.38) * V(std::sin((((((v_env[L"ltb"_k] * V(3)) * (V(0.4) + v_mo)) - (v_idx * V(0.5))) - v_r)).number())))))}));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {v_cx, (v_cyy - (((v_th * V(2)) / V(3)) * v_e))});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + v_hw), (v_cyy + ((v_th / V(3)) * v_e))});
                v_ctx.invoke(L"lineTo"_k, {(v_cx - v_hw), (v_cyy + ((v_th / V(3)) * v_e))});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"fill"_k);
            }
        }
        return {};
    })});
    v_D({L"wzMizuhiki"_v, L"水引"_v, L"Gift Cord Knot"_v, list({L"pop"_v, L"emotional"_v, L"calm"_v}), V(0.9), L"shapes"_v, L"front"_v, formula([=](Arguments args179) mutable -> V {
        V v_env = args179[0];
        V v_ctx = args179[1];
        V v_bb = args179[2];
        V v_p = args179[3];
        V v_t = args179[4];
        V v_o = args179[5];
        V v_u = args179[6];
        V v_mo = args179[7];
        V v_s0 = ((V(112) * v_u) * (v_p[L"big"_k] ? V(1.25) : V(1)));
        V v_sp = v_spotFit({v_env, v_bb, (v_s0 * V(3.1)), (v_s0 * V(2.1)), v_p, (V(26) * v_u)});
        if(V(!v_sp)){
            return V{};
        }
        V v_s = (v_s0 * v_sp[L"k"_k]);
        V v_cx = (v_sp[L"x"_k] + (v_s * V(1.55)));
        V v_cy = ((v_sp[L"y"_k] + (v_s * V(1.1))) + (((V(std::sin(((v_env[L"ltb"_k] * V(1.4))).number())) * V(3)) * v_u) * v_mo));
        V v_cA = v_ACC({v_env});
        V v_cB = (V(v_env[L"sc"_k][L"fg"_k] == v_cA) ? v_env[L"sc"_k][L"sub"_k] : v_env[L"sc"_k][L"fg"_k]);
        (v_ctx.at(L"lineCap"_k) = L"round"_v);
        (v_ctx.at(L"lineWidth"_k) = ((V(4.2) * v_u) * maximum({V(0.7), v_sp[L"k"_k]})));
        (v_ctx.at(L"globalAlpha"_k) = v_o);
        V v_e1 = v_ein({v_t, V(0.7), V(0), v_E[L"inOutCubic"_k]});
        V v_e2 = v_ein({v_t, V(0.5), V(0.35), v_E[L"outCubic"_k]});
        for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
            verifyBudget();
            V v_q = (V(1) - (v_k * V(0.17)));
            V sourceentry180 = list({(-V(1)), V(1)});
            for(V entry180 : sourceentry180.each()){
                verifyBudget();
                V v_d = entry180;
                (v_ctx.at(L"strokeStyle"_k) = (V(v_d < V(0)) ? v_cA : v_cB));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"ellipse"_k, {(v_cx + ((v_d * v_s) * V(0.47))), (v_cy + (v_s * V(0.1))), ((v_s * V(0.5)) * v_q), ((v_s * V(0.37)) * v_q), (v_d * V(0.42)), (V(v_d < V(0)) ? V(0) : V(3.141592653589793)), ((V(v_d < V(0)) ? V(0) : V(3.141592653589793)) + (v_TAU * v_e1))});
                v_ctx.invoke(L"stroke"_k);
                if(V(v_e2 > V(0))){
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {(v_cx + ((v_d * v_s) * V(0.2))), (v_cy + (v_s * V(0.42)))});
                    v_ctx.invoke(L"quadraticCurveTo"_k, {(v_cx + ((v_d * v_s) * (V(0.9) + (v_k * V(0.05))))), (v_cy + (v_s * (V(0.75) - (v_k * V(0.1))))), (v_cx + ((v_d * v_lerp({V(0.2), (V(1.4) + (v_k * V(0.05))), v_e2})) * v_s)), (v_cy + (v_lerp({V(0.42), ((-V(0.15)) - (v_k * V(0.14))), (v_e2 * v_e2)}) * v_s))});
                    v_ctx.invoke(L"stroke"_k);
                }
            }
            (v_ctx.at(L"strokeStyle"_k) = ((v_k % V(2)) ? v_cA : v_cB));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"ellipse"_k, {v_cx, (v_cy - (v_s * V(0.3))), ((v_s * V(0.52)) * v_q), ((v_s * V(0.42)) * v_q), V(0), (V(3.141592653589793) / V(2)), ((V(3.141592653589793) / V(2)) + (v_TAU * v_e1))});
            v_ctx.invoke(L"stroke"_k);
        }
        return {};
    })});
    v_D({L"wzRyusui"_v, L"流水"_v, L"Flowing Water"_v, list({L"calm"_v, L"emotional"_v, L"editorial"_v}), V(1), L"waveform"_v, L"back"_v, formula([=](Arguments args181) mutable -> V {
        V v_env = args181[0];
        V v_ctx = args181[1];
        V v_bb = args181[2];
        V v_p = args181[3];
        V v_t = args181[4];
        V v_o = args181[5];
        V v_u = args181[6];
        V v_mo = args181[7];
        V item182 = v_env;
        V v_W = item182[L"W"_k];
        V v_L = (V(3) + v_p[L"n"_k]);
        V v_xa = maximum({((-V(20)) * v_u), (v_bb[L"x0"_k] - (V(200) * v_u))});
        V v_xb = minimum({(v_W + (V(20) * v_u)), (v_bb[L"x1"_k] + (V(200) * v_u))});
        V v_len = (v_xb - v_xa);
        V v_sp = ((V(26) * v_u) * (v_p[L"big"_k] ? V(1.3) : V(1)));
        V v_sub = v_visC({v_env, v_env[L"sc"_k][L"sub"_k]});
        V v_y0 = ((v_p[L"low"_k] ? v_bb[L"y1"_k] : v_bb[L"y0"_k]) - (((v_L - V(1)) * v_sp) / V(2)));
        V v_lam = (V(150) * v_u);
        V v_A = (V(15) * v_u);
        V v_ph = (((v_env[L"ltb"_k] * V(0.9)) * (V(0.3) + v_mo)) * (v_p[L"right"_k] ? (-V(1)) : V(1)));
        (v_ctx.at(L"lineCap"_k) = L"round"_v);
        (v_ctx.at(L"lineJoin"_k) = L"round"_v);
        for(V v_i = V(0); V(v_i < v_L); (v_i++)){
            verifyBudget();
            V v_s0 = (v_xa + ((v_len * V(0.28)) * root[L"r"_k]({v_p[L"seed"_k], v_i, V(1)})));
            V v_s1 = (v_xb - ((v_len * V(0.28)) * root[L"r"_k]({v_p[L"seed"_k], v_i, V(2)})));
            V v_e = v_ein({v_t, V(0.8), (v_i * V(0.07)), v_E[L"inOutCubic"_k]});
            V v_xe = v_lerp({v_s0, v_s1, v_e});
            if(V((v_xe - v_s0) < V(4))){
                continue;
            }
            V v_yy = formula([=](Arguments args183) mutable -> V {
                V v_x = args183[0];
                return (((v_y0 + (v_i * v_sp)) + (v_A * V(std::sin(((((v_x / v_lam) + v_ph) + (v_i * V(0.25)))).number())))) + ((v_A * V(0.4)) * V(std::sin(((((v_x / v_lam) * V(2.3)) - (v_ph * V(0.7)))).number()))));
            });
            (v_ctx.at(L"globalAlpha"_k) = ((V(v_i == V(1)) ? V(0.8) : V(0.55)) * v_o));
            (v_ctx.at(L"strokeStyle"_k) = (V(v_i == V(1)) ? v_ACC({v_env}) : v_sub));
            (v_ctx.at(L"lineWidth"_k) = (((v_i % V(2)) ? V(2.6) : V(3.8)) * v_u));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_s0, v_yy({v_s0})});
            for(V v_x = (v_s0 + (V(14) * v_u)), v_g = V(0); ([&](V t)->V{return bool(t) ? V(v_g < V(400)) : t;})(V(v_x < v_xe)); ((v_x += (V(14) * v_u)), (v_g++))){
                verifyBudget();
                v_ctx.invoke(L"lineTo"_k, {v_x, v_yy({v_x})});
            }
            V v_ex = v_xe;
            V v_ey = v_yy({v_xe});
            v_ctx.invoke(L"lineTo"_k, {v_ex, v_ey});
            if(V((v_i % V(2)) == V(0))){
                V v_cr = ((V(16) * v_u) * v_e);
                for(V v_a = V(0); V(v_a <= V(16)); (v_a++)){
                    verifyBudget();
                    V v_an = ((v_a / V(16)) * V(4.6));
                    V v_rr = (v_cr * (V(1) - (v_a / V(22))));
                    v_ctx.invoke(L"lineTo"_k, {(v_ex + (V(std::sin((v_an).number())) * v_rr)), (((v_ey - v_cr) + (V(std::cos((v_an).number())) * v_rr)) + ((v_cr - v_rr) * V(0.4)))});
                }
            }
            v_ctx.invoke(L"stroke"_k);
        }
        return {};
    }), record({{L"subtle"_k, V(true)}})});
    v_D({L"wzYukiwa"_v, L"雪輪"_v, L"Snow Rings"_v, list({L"calm"_v, L"emotional"_v, L"pop"_v}), V(1), L"rings"_v, L"back"_v, formula([=](Arguments args184) mutable -> V {
        V v_env = args184[0];
        V v_ctx = args184[1];
        V v_bb = args184[2];
        V v_p = args184[3];
        V v_t = args184[4];
        V v_o = args184[5];
        V v_u = args184[6];
        V v_mo = args184[7];
        V item185 = v_env;
        V v_W = item185[L"W"_k];
        V v_H = item185[L"H"_k];
        V v_n = (V(2) + v_p[L"n"_k]);
        V v_m = v_MG({v_env});
        V v_c = v_COL({v_env, v_p});
        for(V v_k = V(0); V(v_k < v_n); (v_k++)){
            verifyBudget();
            V v_R = (((V(46) + (V(60) * root[L"r"_k]({v_p[L"seed"_k], v_k, V(1)}))) * v_u) * (v_p[L"big"_k] ? V(1.3) : V(1)));
            V v_a = ((((v_k / v_n) + v_p[L"r"_k]) * v_TAU) + (root[L"rs"_k]({v_p[L"seed"_k], v_k, V(2)}) * V(0.3)));
            V v_e = v_eback({v_t, V(0.5), (v_k * V(0.1)), V(1.3)});
            if(V(v_e <= V(0))){
                continue;
            }
            V v_x = v_cl({(v_bb[L"cx"_k] + (V(std::cos((v_a).number())) * ((v_bwOf({v_bb}) / V(2)) + (v_R * V(1.05))))), (v_m + v_R), ((v_W - v_m) - v_R)});
            V v_y = (v_cl({(v_bb[L"cy"_k] + (V(std::sin((v_a).number())) * ((v_bhOf({v_bb}) / V(2)) + (v_R * V(1.05))))), (v_m + v_R), ((v_H - v_m) - v_R)}) + (((V(std::sin((((v_env[L"ltb"_k] * V(0.9)) + (v_k * V(2)))).number())) * V(6)) * v_u) * v_mo));
            V v_rot = ((((((v_k % V(2)) ? (-V(1)) : V(1)) * v_env[L"ltb"_k]) * V(0.16)) * (V(0.3) + v_mo)) + v_k);
            v_ctx.invoke(L"beginPath"_k);
            v_yukiwaPath({v_ctx, v_x, v_y, (v_R * v_e), v_rot});
            (v_ctx.at(L"globalAlpha"_k) = (V(0.12) * v_o));
            (v_ctx.at(L"fillStyle"_k) = v_c);
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.6) * v_o));
            (v_ctx.at(L"strokeStyle"_k) = v_c);
            (v_ctx.at(L"lineWidth"_k) = (V(2.2) * v_u));
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_o));
            (v_ctx.at(L"strokeStyle"_k) = (V(v_k == V(0)) ? v_ACC({v_env}) : v_c));
            (v_ctx.at(L"lineWidth"_k) = (V(2) * v_u));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < V(6)); (v_i++)){
                verifyBudget();
                V v_an = (v_rot + ((v_i / V(6)) * v_TAU));
                v_ctx.invoke(L"moveTo"_k, {(v_x + (((V(std::cos((v_an).number())) * v_R) * V(0.2)) * v_e)), (v_y + (((V(std::sin((v_an).number())) * v_R) * V(0.2)) * v_e))});
                v_ctx.invoke(L"lineTo"_k, {(v_x + (((V(std::cos((v_an).number())) * v_R) * V(0.62)) * v_e)), (v_y + (((V(std::sin((v_an).number())) * v_R) * V(0.62)) * v_e))});
            }
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"fillStyle"_k) = (V(v_k == V(0)) ? v_ACC({v_env}) : v_c));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {v_x, v_y, ((v_R * V(0.1)) * v_e), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
        }
        return {};
    })});
    v_D({L"wzChidori"_v, L"千鳥"_v, L"Plovers"_v, list({L"pop"_v, L"calm"_v, L"emotional"_v}), V(1), L"sparks"_v, L"front"_v, formula([=](Arguments args186) mutable -> V {
        V v_env = args186[0];
        V v_ctx = args186[1];
        V v_bb = args186[2];
        V v_p = args186[3];
        V v_t = args186[4];
        V v_o = args186[5];
        V v_u = args186[6];
        V v_mo = args186[7];
        V item187 = v_env;
        V v_W = item187[L"W"_k];
        V v_H = item187[L"H"_k];
        V v_m = (v_MG({v_env}) * V(0.7));
        V v_n = (V(2) + v_p[L"n"_k]);
        V v_sz = ((V(44) * v_u) * (v_p[L"big"_k] ? V(1.25) : V(1)));
        V v_need = (v_sz * V(2.9));
        V v_up = V(!v_p[L"low"_k]);
        if(V((v_up ? (v_bb[L"y0"_k] - v_m) : ((v_H - v_m) - v_bb[L"y1"_k])) < v_need)){
            (v_up = V(!v_up));
        }
        if(V((v_up ? (v_bb[L"y0"_k] - v_m) : ((v_H - v_m) - v_bb[L"y1"_k])) < v_need)){
            return V{};
        }
        V v_yb = (v_up ? (v_bb[L"y0"_k] - (v_sz * V(1.1))) : (v_bb[L"y1"_k] + (v_sz * V(1.9))));
        V v_xa = maximum({(v_m + v_sz), (v_bb[L"x0"_k] - (V(60) * v_u))});
        V v_xb = minimum({((v_W - v_m) - v_sz), (v_bb[L"x1"_k] + (V(60) * v_u))});
        V v_dir = (v_p[L"right"_k] ? V(1) : (-V(1)));
        V v_c = v_COL({v_env, v_p});
        for(V v_k = V(0); V(v_k < v_n); (v_k++)){
            verifyBudget();
            V v_f = v_wrap({(((v_k + V(0.5)) / v_n) + ((v_env[L"ltb"_k] * V(0.03)) * (V(0.3) + v_mo))), V(1)});
            V v_e = ((v_eback({v_t, V(0.4), (v_k * V(0.08))}) * v_o) * v_cl({(V(std::sin(((v_f * V(3.141592653589793))).number())) * V(4))}));
            if(V(v_e <= V(0.01))){
                continue;
            }
            V v_x = (V(v_dir > V(0)) ? v_lerp({v_xa, v_xb, v_f}) : v_lerp({v_xb, v_xa, v_f}));
            V v_y = ((v_yb - (((V(std::sin(((v_f * V(3.141592653589793))).number())) * v_sz) * V(0.6)) * (v_up ? V(1) : (-V(0.5))))) + (((V(std::sin((((v_env[L"ltb"_k] * V(2.3)) + (v_k * V(1.7)))).number())) * V(5)) * v_u) * v_mo));
            V v_s = ((v_sz * (V(0.8) + (V(0.4) * root[L"r"_k]({v_p[L"seed"_k], v_k, V(1)})))) * v_e);
            V v_fl = (V(1) + (V(0.3) * V(std::sin(((((v_env[L"ltb"_k] * V(7)) * (V(0.4) + v_mo)) + (v_k * V(2.1)))).number()))));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_x, v_y});
            v_ctx.invoke(L"scale"_k, {(v_dir * v_s), v_s});
            v_ctx.invoke(L"rotate"_k, {((-V(0.15)) + (V(0.1) * V(std::sin((((v_env[L"ltb"_k] * V(1.6)) + v_k)).number()))))});
            (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_e}));
            (v_ctx.at(L"fillStyle"_k) = (V(v_k == V(1)) ? v_ACC({v_env}) : v_c));
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {V(0), V(0), V(0.5), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            v_polyFill({v_ctx, list({list({V(0.4), (-V(0.16))}), list({V(0.92), (-V(0.02))}), list({V(0.4), V(0.14)})})});
            v_polyFill({v_ctx, list({list({(-V(0.05)), (-V(0.3))}), list({(-V(0.5)), ((-V(1.15)) * v_fl)}), list({V(0.32), (-V(0.4))})})});
            v_polyFill({v_ctx, list({list({(-V(0.28)), (-V(0.25))}), list({(-V(1.2)), ((-V(0.62)) * v_fl)}), list({(-V(0.38)), V(0.12)})})});
            v_polyFill({v_ctx, list({list({(-V(0.36)), V(0.1)}), list({(-V(0.98)), V(0.42)}), list({(-V(0.25)), V(0.42)})})});
            (v_ctx.at(L"fillStyle"_k) = v_env[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {V(0.2), (-V(0.12)), V(0.08), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"restore"_k);
        }
        return {};
    })});
    bindFormula(v_cornerBox, [=](Arguments args188) mutable -> V {
        V v_env = args188[0];
        V v_bb = args188[1];
        V v_p = args188[2];
        V v_S = args188[3];
        V v_u = args188[4];
        V item189 = v_env;
        V v_W = item189[L"W"_k];
        V v_H = item189[L"H"_k];
        V v_best = V(nullptr);
        V sourceentry190 = list({list({v_p[L"right"_k], v_p[L"low"_k]}), list({V(!v_p[L"right"_k]), v_p[L"low"_k]}), list({v_p[L"right"_k], V(!v_p[L"low"_k])}), list({V(!v_p[L"right"_k]), V(!v_p[L"low"_k])})});
        for(V entry190 : sourceentry190.each()){
            verifyBudget();
            V item191 = entry190;
            V v_r = item191[0u];
            V v_l = item191[1u];
            V v_ax = ((v_r ? (v_W - v_bb[L"x1"_k]) : v_bb[L"x0"_k]) - (V(22) * v_u));
            V v_ay = ((v_l ? (v_H - v_bb[L"y1"_k]) : v_bb[L"y0"_k]) - (V(22) * v_u));
            V v_sc = maximum({v_ax, v_ay});
            if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_best[L"sc"_k] < (V(150) * v_u)) : t;})(V(v_sc > (v_best[L"sc"_k] * V(1.6))));})(V(!v_best))){
                (v_best = record({{L"sc"_k, v_sc}, {L"ax"_k, v_ax}, {L"ay"_k, v_ay}, {L"r"_k, v_r}, {L"l"_k, v_l}}));
            }
        }
        if(([&](V t)->V{return bool(t) ? t : V(v_best[L"sc"_k] < (V(90) * v_u));})(V(!v_best))){
            return V(nullptr);
        }
        V v_byX = V(v_best[L"ax"_k] >= v_best[L"ay"_k]);
        return record({{L"x"_k, (v_best[L"r"_k] ? v_W : V(0))}, {L"y"_k, (v_best[L"l"_k] ? v_H : V(0))}, {L"sx"_k, (v_best[L"r"_k] ? (-V(1)) : V(1))}, {L"sy"_k, (v_best[L"l"_k] ? (-V(1)) : V(1))}, {L"w"_k, (v_byX ? minimum({v_S, v_best[L"ax"_k]}) : minimum({v_S, (v_W * V(0.5))}))}, {L"h"_k, (v_byX ? minimum({v_S, (v_H * V(0.5))}) : minimum({v_S, v_best[L"ay"_k]}))}});
    });
    v_D({L"wzUme"_v, L"梅の枝"_v, L"Plum Branch"_v, list({L"emotional"_v, L"calm"_v, L"pop"_v}), V(1), L"leaders"_v, L"front"_v, formula([=](Arguments args192) mutable -> V {
        V v_env = args192[0];
        V v_ctx = args192[1];
        V v_bb = args192[2];
        V v_p = args192[3];
        V v_t = args192[4];
        V v_o = args192[5];
        V v_u = args192[6];
        V v_mo = args192[7];
        V v_cb = v_cornerBox({v_env, v_bb, v_p, ((V(400) * v_u) * (v_p[L"big"_k] ? V(1.25) : V(1))), v_u});
        if(V(!v_cb)){
            return V{};
        }
        V v_X = formula([=](Arguments args193) mutable -> V {
            V v_ux = args193[0];
            V v_uy = args193[1];
            return list({(v_cb[L"x"_k] + ((v_cb[L"sx"_k] * v_ux) * v_cb[L"w"_k])), (v_cb[L"y"_k] + ((v_cb[L"sy"_k] * v_uy) * v_cb[L"h"_k]))});
        });
        V v_k = (minimum({v_cb[L"w"_k], v_cb[L"h"_k]}) / (V(400) * v_u));
        V v_br = v_env[L"sc"_k][L"sub"_k];
        V v_c = v_ACC({v_env});
        V v_paths = list({list({list({V(0), V(0.1)}), list({V(0.3), V(0.2)}), list({V(0.5), V(0.42)}), list({V(0.78), V(0.5)}), list({V(0.93), V(0.74)})}), list({list({V(0.3), V(0.2)}), list({V(0.44), V(0.06)}), list({V(0.66), V(0.1)})}), list({list({V(0.5), V(0.42)}), list({V(0.42), V(0.66)}), list({V(0.52), V(0.88)})}), list({list({V(0.78), V(0.5)}), list({V(0.95), V(0.4)})})});
        (v_ctx.at(L"lineCap"_k) = L"round"_v);
        (v_ctx.at(L"lineJoin"_k) = L"round"_v);
        (v_ctx.at(L"strokeStyle"_k) = v_br);
        (v_ctx.at(L"globalAlpha"_k) = (V(0.95) * v_o));
        v_paths.invoke(L"forEach"_k, {formula([&](Arguments args194) mutable -> V {
            V v_pa = args194[0];
            V v_pi = args194[1];
            V v_e = (v_ein({v_t, V(0.7), (v_pi ? (V(0.25) + (v_pi * V(0.1))) : V(0)), v_E[L"inOutCubic"_k]}) * (v_pa[L"length"_k] - V(1)));
            if(V(v_e <= V(0))){
                return V{};
            }
            for(V v_i = V(0); V(v_i < (v_pa[L"length"_k] - V(1))); (v_i++)){
                verifyBudget();
                V v_f = v_cl({(v_e - v_i)});
                if(V(v_f <= V(0))){
                    break;
                }
                V v_a = v_X({v_pa[v_i][V(0)], v_pa[v_i][V(1)]});
                V v_b = v_X({v_pa[(v_i + V(1))][V(0)], v_pa[(v_i + V(1))][V(1)]});
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1.5), ((((v_pi ? V(7) : V(13)) * v_u) * maximum({V(0.5), v_k})) * (V(1) - (v_i * V(0.2))))}));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {v_a[V(0)], v_a[V(1)]});
                v_ctx.invoke(L"lineTo"_k, {v_lerp({v_a[V(0)], v_b[V(0)], v_f}), v_lerp({v_a[V(1)], v_b[V(1)], v_f})});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })});
        V v_fl = list({list({V(0.93), V(0.74), V(1)}), list({V(0.66), V(0.1), V(0.9)}), list({V(0.52), V(0.88), V(0.85)}), list({V(0.5), V(0.42), V(0.75)}), list({V(0.3), V(0.2), V(0.6)}), list({V(0.95), V(0.4), V(0.7)}), list({V(0.78), V(0.5), V(0.5)}), list({V(0.42), V(0.66), V(0.45)}), list({V(0.44), V(0.06), V(0.4)})});
        v_fl.invoke(L"forEach"_k, {formula([&](Arguments args195) mutable -> V {
            V v_f = args195[0];
            V v_i = args195[1];
            V v_e = (v_eback({v_t, V(0.4), (V(0.55) + (v_i * V(0.08)))}) * v_o);
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_q = v_X({v_f[V(0)], v_f[V(1)]});
            V v_R = ((((V(34) * v_u) * maximum({V(0.6), v_k})) * v_f[V(2)]) * v_e);
            V v_rot = ((v_i * V(1.3)) + ((V(std::sin((((v_env[L"ltb"_k] * V(1.2)) + v_i)).number())) * V(0.12)) * v_mo));
            (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_o}));
            (v_ctx.at(L"fillStyle"_k) = v_c);
            if(V(v_f[V(2)] < V(0.55))){
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_q[V(0)], v_q[V(1)], (v_R * V(0.75)), V(0), v_TAU});
                v_ctx.invoke(L"fill"_k);
                return V{};
            }
            v_ctx.invoke(L"beginPath"_k);
            for(V v_j = V(0); V(v_j < V(5)); (v_j++)){
                verifyBudget();
                V v_an = (v_rot + ((v_j / V(5)) * v_TAU));
                V v_px = (v_q[V(0)] + ((V(std::cos((v_an).number())) * v_R) * V(0.62)));
                V v_py = (v_q[V(1)] + ((V(std::sin((v_an).number())) * v_R) * V(0.62)));
                v_ctx.invoke(L"moveTo"_k, {(v_px + (v_R * V(0.56))), v_py});
                v_ctx.invoke(L"arc"_k, {v_px, v_py, (v_R * V(0.56)), V(0), v_TAU});
            }
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"fillStyle"_k) = v_env[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_j = V(0); V(v_j < V(5)); (v_j++)){
                verifyBudget();
                V v_an = (v_rot + (((v_j + V(0.5)) / V(5)) * v_TAU));
                v_ctx.invoke(L"moveTo"_k, {((v_q[V(0)] + ((V(std::cos((v_an).number())) * v_R) * V(0.34))) + (v_R * V(0.07))), (v_q[V(1)] + ((V(std::sin((v_an).number())) * v_R) * V(0.34)))});
                v_ctx.invoke(L"arc"_k, {(v_q[V(0)] + ((V(std::cos((v_an).number())) * v_R) * V(0.34))), (v_q[V(1)] + ((V(std::sin((v_an).number())) * v_R) * V(0.34))), (v_R * V(0.07)), V(0), v_TAU});
            }
            v_ctx.invoke(L"moveTo"_k, {(v_q[V(0)] + (v_R * V(0.13))), v_q[V(1)]});
            v_ctx.invoke(L"arc"_k, {v_q[V(0)], v_q[V(1)], (v_R * V(0.13)), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            return {};
        })});
        return {};
    })});
    v_D({L"wzTake"_v, L"若竹"_v, L"Bamboo Stalks"_v, list({L"calm"_v, L"graphic"_v, L"emotional"_v}), V(1), L"bars"_v, L"back"_v, formula([=](Arguments args196) mutable -> V {
        V v_env = args196[0];
        V v_ctx = args196[1];
        V v_bb = args196[2];
        V v_p = args196[3];
        V v_t = args196[4];
        V v_o = args196[5];
        V v_u = args196[6];
        V v_mo = args196[7];
        V item197 = v_env;
        V v_W = item197[L"W"_k];
        V v_H = item197[L"H"_k];
        V v_g0 = (V(26) * v_u);
        V v_freeR = ((v_W - v_bb[L"x1"_k]) - v_g0);
        V v_freeL = (v_bb[L"x0"_k] - v_g0);
        V v_right = V(!V(!v_p[L"right"_k]));
        if(([&](V t)->V{return bool(t) ? V((v_right ? v_freeL : v_freeR) >= (V(80) * v_u)) : t;})(V((v_right ? v_freeR : v_freeL) < (V(80) * v_u)))){
            (v_right = V(!v_right));
        }
        V v_free = (v_right ? v_freeR : v_freeL);
        V v_tight = V(v_free < (V(80) * v_u));
        V v_al = (v_tight ? V(0.26) : V(0.9));
        V v_n = (v_tight ? minimum({v_p[L"n"_k], V(2)}) : maximum({V(1), minimum({v_p[L"n"_k], V(std::floor((((v_free - (V(20) * v_u)) / (V(64) * v_u))).number()))})}));
        V v_c = v_COL({v_env, v_p});
        V v_lc = (v_p[L"accent"_k] ? v_env[L"sc"_k][L"fg"_k] : v_ACC({v_env}));
        V v_dir = (v_right ? (-V(1)) : V(1));
        for(V v_k = V(0); V(v_k < v_n); (v_k++)){
            verifyBudget();
            V v_x = ((v_right ? v_W : V(0)) + (v_dir * ((V(38) * v_u) + ((v_k * V(64)) * v_u))));
            V v_sw = (((V(28) - (v_k * V(5))) * v_u) * (v_p[L"big"_k] ? V(1.25) : V(1)));
            V v_top = (v_H * ((V(0.07) + (V(0.13) * v_k)) + (V(0.05) * root[L"r"_k]({v_p[L"seed"_k], v_k, V(1)}))));
            V v_seg = ((V(150) + (V(30) * root[L"r"_k]({v_p[L"seed"_k], v_k, V(2)}))) * v_u);
            V v_full = (v_H - v_top);
            V v_hh = (v_full * v_ein({v_t, V(0.9), (v_k * V(0.12)), v_E[L"outCubic"_k]}));
            V v_yTop = (v_H - v_hh);
            (v_ctx.at(L"globalAlpha"_k) = (v_al * v_o));
            (v_ctx.at(L"fillStyle"_k) = v_c);
            for(V v_j = V(0), v_y = (v_H + ((v_seg * V(0.3)) * root[L"r"_k]({v_p[L"seed"_k], v_k, V(3)}))); ([&](V t)->V{return bool(t) ? V(v_y > v_yTop) : t;})(V(v_j < V(20))); ((v_j++), (v_y -= v_seg))){
                verifyBudget();
                V v_y1 = maximum({v_yTop, ((v_y - v_seg) + (V(5) * v_u))});
                if(V((v_y - v_y1) > V(1))){
                    v_ctx.invoke(L"fillRect"_k, {(v_x - (v_sw / V(2))), v_y1, v_sw, (v_y - v_y1)});
                }
                if(V((v_y - v_seg) > v_yTop)){
                    v_ctx.invoke(L"fillRect"_k, {(v_x - (v_sw * V(0.62))), ((v_y - v_seg) - (V(1) * v_u)), (v_sw * V(1.24)), (V(5) * v_u)});
                }
                if(([&](V t)->V{return bool(t) ? V((v_y - v_seg) < (v_H - (V(40) * v_u))) : t;})(([&](V t)->V{return bool(t) ? V((v_y - v_seg) > (v_yTop + (V(10) * v_u))) : t;})(V((v_j % V(2)) == (v_k % V(2)))))){
                    V v_ly = ((v_y - v_seg) + (V(2) * v_u));
                    V v_le = v_cl({((v_hh - (v_H - v_ly)) / (V(60) * v_u))});
                    V v_ll = ((v_tight ? (V(90) * v_u) : minimum({(V(120) * v_u), (v_free - (((V(38) + (v_k * V(64))) + V(4)) * v_u))})) * v_le);
                    if(V(v_ll < (V(20) * v_u))){
                        continue;
                    }
                    (v_ctx.at(L"fillStyle"_k) = v_lc);
                    for(V v_q = V(0); V(v_q < V(3)); (v_q++)){
                        verifyBudget();
                        V v_an = (((V(v_dir > V(0)) ? V(0) : V(3.141592653589793)) + (v_dir * ((-V(0.3)) + (v_q * V(0.45))))) + ((V(std::sin((((((v_env[L"ltb"_k] * V(1.5)) + v_k) + v_q) + v_j)).number())) * V(0.07)) * v_mo));
                        V v_ca = V(std::cos((v_an).number()));
                        V v_sa = V(std::sin((v_an).number()));
                        V v_l2 = (v_ll * (V(1) - (v_q * V(0.14))));
                        V v_wv = (v_l2 * V(0.15));
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"moveTo"_k, {v_x, v_ly});
                        v_ctx.invoke(L"quadraticCurveTo"_k, {((v_x + ((v_ca * v_l2) * V(0.5))) - (v_sa * v_wv)), ((v_ly + ((v_sa * v_l2) * V(0.5))) + (v_ca * v_wv)), (v_x + (v_ca * v_l2)), (v_ly + (v_sa * v_l2))});
                        v_ctx.invoke(L"quadraticCurveTo"_k, {((v_x + ((v_ca * v_l2) * V(0.5))) + (v_sa * v_wv)), ((v_ly + ((v_sa * v_l2) * V(0.5))) - (v_ca * v_wv)), v_x, v_ly});
                        v_ctx.invoke(L"fill"_k);
                    }
                    (v_ctx.at(L"fillStyle"_k) = v_c);
                }
            }
        }
        return {};
    })});
    v_D({L"wzKazaguruma"_v, L"風車"_v, L"Pinwheels"_v, list({L"pop"_v, L"calm"_v, L"emotional"_v}), V(0.9), L"shapes"_v, L"front"_v, formula([=](Arguments args198) mutable -> V {
        V v_env = args198[0];
        V v_ctx = args198[1];
        V v_bb = args198[2];
        V v_p = args198[3];
        V v_t = args198[4];
        V v_o = args198[5];
        V v_u = args198[6];
        V v_mo = args198[7];
        V v_s0 = ((V(66) * v_u) * (v_p[L"big"_k] ? V(1.25) : V(1)));
        V v_n = v_p[L"n"_k];
        V v_sp = v_spotFit({v_env, v_bb, ((v_n * v_s0) * V(2.3)), (v_s0 * V(3.5)), v_p, (V(24) * v_u)});
        if(V(!v_sp)){
            return V{};
        }
        V v_s = (v_s0 * v_sp[L"k"_k]);
        V v_cA = v_ACC({v_env});
        V v_cB = (V(v_env[L"sc"_k][L"fg"_k] == v_cA) ? v_env[L"sc"_k][L"sub"_k] : v_env[L"sc"_k][L"fg"_k]);
        for(V v_k = V(0); V(v_k < v_n); (v_k++)){
            verifyBudget();
            V v_cx = ((v_sp[L"x"_k] + (v_s * V(1.15))) + ((v_k * v_s) * V(2.3)));
            V v_cy = (v_sp[L"y"_k] + (v_s * (V(1.1) + ((v_k % V(2)) * V(0.35)))));
            V v_e = v_eback({v_t, V(0.45), (v_k * V(0.12))});
            if(V(v_e <= V(0))){
                continue;
            }
            (v_ctx.at(L"globalAlpha"_k) = v_o);
            (v_ctx.at(L"strokeStyle"_k) = v_env[L"sc"_k][L"sub"_k]);
            (v_ctx.at(L"lineWidth"_k) = ((V(4) * v_u) * maximum({V(0.7), v_sp[L"k"_k]})));
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
            v_ctx.invoke(L"lineTo"_k, {v_cx, (v_cy + ((v_s * (V(2.3) - ((v_k % V(2)) * V(0.35)))) * v_ein({v_t, V(0.4), (v_k * V(0.12))})))});
            v_ctx.invoke(L"stroke"_k);
            V v_rot = ((((v_k % V(2)) ? (-V(1)) : V(1)) * (((v_env[L"ltb"_k] * V(3.4)) * (V(0.25) + v_mo)) + ((V(1) - v_ein({v_t, V(1.2), (v_k * V(0.12)), v_E[L"outCubic"_k]})) * V(5)))) + v_k);
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {v_rot});
            v_ctx.invoke(L"scale"_k, {v_e, v_e});
            for(V v_b = V(0); V(v_b < V(4)); (v_b++)){
                verifyBudget();
                v_ctx.invoke(L"rotate"_k, {(V(3.141592653589793) / V(2))});
                (v_ctx.at(L"fillStyle"_k) = (((v_b + v_k) % V(2)) ? v_cA : v_cB));
                v_polyFill({v_ctx, list({list({V(0), V(0)}), list({v_s, V(0)}), list({(v_s * V(0.5)), (v_s * V(0.5))})})});
                (v_ctx.at(L"globalAlpha"_k) = (v_o * V(0.55)));
                v_polyFill({v_ctx, list({list({V(0), V(0)}), list({(v_s * V(0.5)), (v_s * V(0.5))}), list({V(0), (v_s * V(0.5))})})});
                (v_ctx.at(L"globalAlpha"_k) = v_o);
            }
            (v_ctx.at(L"fillStyle"_k) = v_env[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {V(0), V(0), (v_s * V(0.13)), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            (v_ctx.at(L"fillStyle"_k) = v_cA);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"arc"_k, {V(0), V(0), (v_s * V(0.07)), V(0), v_TAU});
            v_ctx.invoke(L"fill"_k);
            v_ctx.invoke(L"restore"_k);
        }
        return {};
    })});
    V v_Umin = formula([=](Arguments args199) mutable -> V {
        V v_env = args199[0];
        return minimum({v_env[L"W"_k], v_env[L"H"_k]});
    });
    V v_bs = formula([=](Arguments args200) mutable -> V {
        V v_rng = args200[0];
        return v_rng.invoke(L"int"_k, {V(1), V(1000000000)});
    });
    V v_A = formula([=](Arguments args201) mutable -> V {
        V v_c = args201[0];
        V v_a = args201[1];
        return root[L"rgba"_k]({v_c, (round((v_cl({v_a}) * V(1000))) / V(1000))});
    });
    V v_bgRun = cache();
    V v_bgT = formula([=](Arguments args202) mutable -> V {
        V v_env = args202[0];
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
                V v_q = v_cs[v_i];
                if(([&](V t)->V{return bool(t) ? V(V(std::abs(((v_q[L"end"_k] - v_s)).number())) < V(0.06)) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return bool(t) ? t : record();})(v_q[L"bgP"_k])[L"seed"_k] == v_P0[L"seed"_k]) : t;})(V(v_q[L"bg"_k] == v_c[L"bg"_k])))){
                    (v_s = v_q[L"start"_k]);
                }else{
                    break;
                }
            }
            v_bgRun.invoke(L"set"_k, {v_c, v_s});
        }
        return (v_env[L"t"_k] - v_s);
    });
    V v_fadeIn = formula([=](Arguments args203) mutable -> V {
        V v_env = args203[0];
        V v_d = fallback(args203[1], V(0.7));
        return v_E[L"outCubic"_k]({v_cl({(v_bgT({v_env}) / v_d)})});
    });
    V v_bg = formula([=](Arguments args204) mutable -> V {
        V v_k = args204[0];
        V v_d = args204[1];
        return root[L"register"_k]({L"bg"_v, v_k, assign({record({{L"wa"_k, V(true)}}), v_d, record({
            {L"draw"_k, formula([=](Arguments args205) mutable -> V {
                V v_env = args205[0];
                V v_Q = args205[1];
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup206{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_env, ([&](V t)->V{return bool(t) ? t : record();})(v_Q), v_ctx});
                }}
                return {};
            })}
        })}), v_P});
    });
    v_bg({L"wzBgShippo"_v, record({
        {L"name"_k, L"七宝つなぎ"_v},
        {L"en"_k, L"Circle Chain Field"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args207) mutable -> V {
            V v_rng = args207[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"r"_k, v_rng.invoke(L"range"_k, {V(0.065), V(0.09)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.095)})}, {L"dx"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"draw"_k, formula([=](Arguments args208) mutable -> V {
            V v_env = args208[0];
            V v_Q = args208[1];
            V v_ctx = args208[2];
            V item209 = v_env;
            V v_W = item209[L"W"_k];
            V v_H = item209[L"H"_k];
            V v_sc = item209[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_r = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_Q[L"r"_k]));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_Q[L"k"_k]);
            V v_e = v_fadeIn({v_env});
            V v_ox = (v_wrap({(((v_t * v_r) * V(0.1)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dx"_k])), (V(2) * v_r)}) - (V(2) * v_r));
            V v_oy = (v_wrap({((v_t * v_r) * V(0.06)), (V(2) * v_r)}) - (V(2) * v_r));
            V v_ni = minimum({V(90), (V(std::ceil(((v_W / v_r)).number())) + V(5))});
            V v_nj = minimum({V(90), (V(std::ceil(((v_H / v_r)).number())) + V(5))});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], v_k}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1.2), (v_r * V(0.035))}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_j = V(0); V(v_j < v_nj); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_ni); (v_i++)){
                    verifyBudget();
                    if(((v_i + v_j) & V(1))){
                        continue;
                    }
                    V v_x = (v_ox + (v_i * v_r));
                    V v_y = (v_oy + (v_j * v_r));
                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
                }
            }
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"fillStyle"_k) = v_A({(v_Q[L"acc"_k] ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (v_k * V(1.2))}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_j = V(0); V(v_j < v_nj); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_ni); (v_i++)){
                    verifyBudget();
                    if(((v_i + v_j) & V(1))){
                        continue;
                    }
                    V v_x = (v_ox + (v_i * v_r));
                    V v_y = (v_oy + (v_j * v_r));
                    V v_d = ((v_r * (V(0.1) + (V(0.12) * (V(0.5) + (V(0.5) * V(std::sin((((v_t * V(0.9)) - ((v_x + (v_y * V(0.6))) / (v_r * V(5))))).number()))))))) * v_e);
                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_d), v_y});
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, v_d, V(0), v_TAU});
                }
            }
            v_ctx.invoke(L"fill"_k);
            return {};
        })}
    })});
    v_bg({L"wzBgSayagata"_v, record({
        {L"name"_k, L"紗綾形"_v},
        {L"en"_k, L"Key Fret Pattern"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args210) mutable -> V {
            V v_rng = args210[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"q"_k, v_rng.invoke(L"range"_k, {V(0.015), V(0.02)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.08)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"rot"_k, v_rng.invoke(L"pick"_k, {list({V(45), V(45), V(0)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args211) mutable -> V {
            V v_env = args211[0];
            V v_Q = args211[1];
            V v_ctx = args211[2];
            V item212 = v_env;
            V v_W = item212[L"W"_k];
            V v_H = item212[L"H"_k];
            V v_sc = item212[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_q = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.017);})(v_Q[L"q"_k]));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_Q[L"k"_k]);
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_ax = (V(6) * v_q);
            V v_ay = ((-V(4)) * v_q);
            V v_bx = (V(4) * v_q);
            V v_by = (V(6) * v_q);
            V v_f = v_wrap({((v_t * V(0.03)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k])), V(1)});
            V v_ox = (v_f * v_ax);
            V v_oy = (v_f * v_ay);
            V v_rad = ((V(std::hypot((v_W).number(), (v_H).number())) / V(2)) + (v_q * V(4)));
            V v_N = minimum({V(34), (V(std::ceil(((v_rad / (v_q * V(7.2)))).number())) + V(2))});
            V v_ra = ((V(!(v_Q[L"rot"_k]).present()) ? V(45) : v_Q[L"rot"_k]) * v_DEG);
            V v_cr = V(std::cos((v_ra).number()));
            V v_sr = V(std::sin((v_ra).number()));
            V v_pad = (v_q * V(5));
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {v_ra});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], v_k}));
            (v_ctx.at(L"lineWidth"_k) = (v_q * (V(0.3) + (V(0.07) * V(std::sin(((v_t * V(0.7))).number()))))));
            (v_ctx.at(L"lineCap"_k) = L"square"_v);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = (-v_N); V(v_i <= v_N); (v_i++)){
                verifyBudget();
                for(V v_j = (-v_N); V(v_j <= v_N); (v_j++)){
                    verifyBudget();
                    V v_cx = ((v_ox + (v_i * v_ax)) + (v_j * v_bx));
                    V v_cy = ((v_oy + (v_i * v_ay)) + (v_j * v_by));
                    if(([&](V t)->V{return bool(t) ? t : V(V(std::abs((((v_cx * v_sr) + (v_cy * v_cr))).number())) > ((v_H / V(2)) + v_pad));})(V(V(std::abs((((v_cx * v_cr) - (v_cy * v_sr))).number())) > ((v_W / V(2)) + v_pad)))){
                        continue;
                    }
                    for(V v_a = V(0), v_ux = V(0), v_uy = (-V(1)); V(v_a < V(4)); (v_a++)){
                        verifyBudget();
                        V v_vx = (-v_uy);
                        V v_vy = v_ux;
                        v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
                        v_ctx.invoke(L"lineTo"_k, {(v_cx + ((v_ux * V(2)) * v_q)), (v_cy + ((v_uy * V(2)) * v_q))});
                        v_ctx.invoke(L"lineTo"_k, {(v_cx + (((v_ux * V(2)) + (v_vx * V(3))) * v_q)), (v_cy + (((v_uy * V(2)) + (v_vy * V(3))) * v_q))});
                        (v_ux = v_vx);
                        (v_uy = v_vy);
                    }
                }
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_bg({L"wzBgTatewaku"_v, record({
        {L"name"_k, L"立涌"_v},
        {L"en"_k, L"Rising Steam Lines"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args213) mutable -> V {
            V v_rng = args213[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"d"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.14)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.09), V(0.115)})}, {L"dots"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"draw"_k, formula([=](Arguments args214) mutable -> V {
            V v_env = args214[0];
            V v_Q = args214[1];
            V v_ctx = args214[2];
            V item215 = v_env;
            V v_W = item215[L"W"_k];
            V v_H = item215[L"H"_k];
            V v_sc = item215[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_d = (v_Umin({v_env}) * ([&](V t)->V{return bool(t) ? t : V(0.12);})(v_Q[L"d"_k]));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.085);})(v_Q[L"k"_k]);
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_Am = (((v_d * V(0.25)) * (V(0.82) + (V(0.18) * V(std::sin(((v_t * V(0.6))).number()))))) * v_e);
            V v_kk = (v_TAU / (v_d * V(2.8)));
            V v_ph = ((v_t * V(0.4)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]));
            V v_n = minimum({V(60), (V(std::ceil(((v_W / v_d)).number())) + V(2))});
            V v_st = maximum({V(8), (v_H / V(48))});
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"strokeStyle"_k) = v_A({v_sc[L"fg"_k], v_k}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1.5), (v_d * V(0.03))}));
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_s = ((v_i % V(2)) ? (-V(1)) : V(1));
                V v_x0 = ((v_i - V(0.5)) * v_d);
                for(V v_y = (-v_st), v_g = V(0); ([&](V t)->V{return bool(t) ? V(v_g < V(80)) : t;})(V(v_y <= (v_H + v_st))); ((v_y += v_st), (v_g++))){
                    verifyBudget();
                    V v_x = (v_x0 + ((v_s * v_Am) * V(std::sin((((v_y * v_kk) + v_ph)).number()))));
                    if(v_g){
                        v_ctx.invoke(L"lineTo"_k, {v_x, v_y});
                    }else{
                        v_ctx.invoke(L"moveTo"_k, {v_x, v_y});
                    }
                }
            }
            v_ctx.invoke(L"stroke"_k);
            if(v_Q[L"dots"_k]){
                (v_ctx.at(L"fillStyle"_k) = v_A({v_sc[L"fg"_k], (v_k * V(0.7))}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_s = ((v_i % V(2)) ? (-V(1)) : V(1));
                    V v_x = (v_i * v_d);
                    V v_y0 = (((V(v_s > V(0)) ? ((-V(3.141592653589793)) / V(2)) : (V(3.141592653589793) / V(2))) - v_ph) / v_kk);
                    V v_per = (v_TAU / v_kk);
                    for(V v_y = (v_wrap({v_y0, v_per}) - v_per), v_g = V(0); ([&](V t)->V{return bool(t) ? V(v_g < V(30)) : t;})(V(v_y < (v_H + v_per))); ((v_y += v_per), (v_g++))){
                        verifyBudget();
                        V v_r = ((v_d * V(0.085)) * (V(0.8) + (V(0.2) * V(std::sin(((((v_t * V(0.9)) + v_i) + v_g)).number())))));
                        v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
                        v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
                    }
                }
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
    v_bg({L"wzBgRyusui"_v, record({
        {L"name"_k, L"流水紋"_v},
        {L"en"_k, L"Flowing Water Lines"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"subtle"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args216) mutable -> V {
            V v_rng = args216[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(6), V(9)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.085), V(0.11)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"draw"_k, formula([=](Arguments args217) mutable -> V {
            V v_env = args217[0];
            V v_Q = args217[1];
            V v_ctx = args217[2];
            V item218 = v_env;
            V v_W = item218[L"W"_k];
            V v_H = item218[L"H"_k];
            V v_sc = item218[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_U = v_Umin({v_env});
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_n = ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"n"_k]);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.085);})(v_Q[L"k"_k]);
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_dy = (v_U * V(0.02));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            for(V v_b = V(0); V(v_b < v_n); (v_b++)){
                verifyBudget();
                V v_m = (V(3) + (root[L"h"_k]({v_s, v_b, V(1)}) % V(3)));
                V v_base = ((((v_H * (v_b + V(0.5))) / v_n) + ((root[L"rs"_k]({v_s, v_b, V(2)}) * v_H) * V(0.04))) - (((v_m - V(1)) * v_dy) / V(2)));
                V v_lam = (v_U * (V(0.2) + (V(0.14) * root[L"r"_k]({v_s, v_b, V(3)}))));
                V v_Am = (v_U * (V(0.02) + (V(0.02) * root[L"r"_k]({v_s, v_b, V(4)}))));
                V v_len = (v_W * (V(0.55) + (V(0.4) * root[L"r"_k]({v_s, v_b, V(5)}))));
                V v_v = ((v_W * (V(0.012) + (V(0.018) * root[L"r"_k]({v_s, v_b, V(6)})))) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]));
                V v_span = ((v_W + v_len) + (v_U * V(0.3)));
                V v_x0 = ((v_wrap({((root[L"r"_k]({v_s, v_b, V(7)}) * v_span) + (v_t * v_v)), v_span}) - v_len) - (v_U * V(0.15)));
                (v_ctx.at(L"strokeStyle"_k) = v_A({(([&](V t)->V{return bool(t) ? V(v_b == V(1)) : t;})(v_Q[L"acc"_k]) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (v_k * (V(0.7) + (V(0.5) * root[L"r"_k]({v_s, v_b, V(8)}))))}));
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1.5), (v_U * (V(0.003) + (V(0.002) * root[L"r"_k]({v_s, v_b, V(9)}))))}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_j = V(0); V(v_j < v_m); (v_j++)){
                    verifyBudget();
                    V v_xs = (v_x0 + ((v_len * V(0.3)) * root[L"r"_k]({v_s, v_b, v_j, V(10)})));
                    V v_xe = (v_x0 + (v_len * (V(1) - (V(0.3) * root[L"r"_k]({v_s, v_b, v_j, V(11)})))));
                    V v_a = maximum({v_xs, (-V(20))});
                    V v_z = minimum({((v_xe * v_e) + (v_xs * (V(1) - v_e))), (v_W + V(20))});
                    if(V((v_z - v_a) < V(10))){
                        continue;
                    }
                    for(V v_x = v_a, v_g = V(0); V(v_g < V(140)); ((v_x += V(22)), (v_g++))){
                        verifyBudget();
                        V v_xx = minimum({v_x, v_z});
                        V v_y = (((v_base + (v_j * v_dy)) + (v_Am * V(std::sin(((((v_xx / v_lam) + (v_b * V(1.7))) + (v_t * V(0.35)))).number())))) + ((v_Am * V(0.35)) * V(std::sin(((((v_xx / v_lam) * V(2.1)) - (v_t * V(0.2)))).number()))));
                        if(v_g){
                            v_ctx.invoke(L"lineTo"_k, {v_xx, v_y});
                        }else{
                            v_ctx.invoke(L"moveTo"_k, {v_xx, v_y});
                        }
                        if(V(v_xx >= v_z)){
                            break;
                        }
                    }
                }
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_bg({L"wzBgYukiwa"_v, record({
        {L"name"_k, L"雪輪散らし"_v},
        {L"en"_k, L"Scattered Snow Rings"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args219) mutable -> V {
            V v_rng = args219[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(10), V(14)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.065), V(0.085)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"draw"_k, formula([=](Arguments args220) mutable -> V {
            V v_env = args220[0];
            V v_Q = args220[1];
            V v_ctx = args220[2];
            V item221 = v_env;
            V v_W = item221[L"W"_k];
            V v_H = item221[L"H"_k];
            V v_sc = item221[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_U = v_Umin({v_env});
            V v_s = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"seed"_k]);
            V v_n = minimum({V(16), ([&](V t)->V{return bool(t) ? t : V(10);})(v_Q[L"n"_k])});
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.07);})(v_Q[L"k"_k]);
            V v_e = v_fadeIn({v_env, V(0.9)});
            V v_bt = v_bgT({v_env});
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1.5), (v_U * V(0.0042))}));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_R = ((v_U * (V(0.06) + ((V(0.12) * root[L"r"_k]({v_s, v_i, V(1)})) * root[L"r"_k]({v_s, v_i, V(2)})))) * (V(0.8) + (V(0.2) * v_E[L"outCubic"_k]({v_cl({((v_bt / V(0.8)) - (v_i * V(0.03)))})}))));
                V v_span = (v_H + (v_R * V(2.4)));
                V v_x = ((v_W * (((v_i + V(0.5)) / v_n) + (V(0.3) * root[L"rs"_k]({v_s, v_i, V(3)})))) + ((V(std::sin((((v_t * V(0.25)) + (v_i * V(1.9)))).number())) * v_U) * V(0.02)));
                V v_xx = (v_wrap({v_x, (v_W + (v_R * V(2)))}) - v_R);
                V v_y = (v_wrap({((root[L"r"_k]({v_s, v_i, V(4)}) * v_span) + ((v_t * v_U) * (V(0.006) + (V(0.01) * root[L"r"_k]({v_s, v_i, V(5)}))))), v_span}) - (v_R * V(1.2)));
                V v_rot = (((((v_i % V(2)) ? (-V(1)) : V(1)) * v_t) * V(0.06)) + v_i);
                V v_col = (([&](V t)->V{return bool(t) ? V((v_i % V(4)) == V(1)) : t;})(v_Q[L"acc"_k]) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
                (v_ctx.at(L"globalAlpha"_k) = v_e);
                v_ctx.invoke(L"beginPath"_k);
                v_yukiwaPath({v_ctx, v_xx, v_y, v_R, v_rot});
                if(V((v_i % V(3)) == V(0))){
                    (v_ctx.at(L"fillStyle"_k) = v_A({v_col, (v_k * V(0.8))}));
                    v_ctx.invoke(L"fill"_k);
                }else{
                    (v_ctx.at(L"strokeStyle"_k) = v_A({v_col, (v_k * V(1.5))}));
                    v_ctx.invoke(L"stroke"_k);
                }
                if(V(v_R > (v_U * V(0.085)))){
                    (v_ctx.at(L"strokeStyle"_k) = v_A({v_col, (v_k * V(1.4))}));
                    v_ctx.invoke(L"beginPath"_k);
                    for(V v_j = V(0); V(v_j < V(6)); (v_j++)){
                        verifyBudget();
                        V v_an = (v_rot + ((v_j / V(6)) * v_TAU));
                        v_ctx.invoke(L"moveTo"_k, {(v_xx + ((V(std::cos((v_an).number())) * v_R) * V(0.18))), (v_y + ((V(std::sin((v_an).number())) * v_R) * V(0.18)))});
                        v_ctx.invoke(L"lineTo"_k, {(v_xx + ((V(std::cos((v_an).number())) * v_R) * V(0.6))), (v_y + ((V(std::sin((v_an).number())) * v_R) * V(0.6)))});
                    }
                    v_ctx.invoke(L"stroke"_k);
                }
            }
            return {};
        })}
    })});
    v_bg({L"wzBgYagasuri"_v, record({
        {L"name"_k, L"矢絣"_v},
        {L"en"_k, L"Arrow Feather Field"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args222) mutable -> V {
            V v_rng = args222[0];
            return record({{L"seed"_k, v_bs({v_rng})}, {L"d"_k, v_rng.invoke(L"range"_k, {V(0.085), V(0.12)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.06)})}, {L"spd"_k, v_rng.invoke(L"range"_k, {V(0.008), V(0.016)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}});
        })},
        {L"draw"_k, formula([=](Arguments args223) mutable -> V {
            V v_env = args223[0];
            V v_Q = args223[1];
            V v_ctx = args223[2];
            V item224 = v_env;
            V v_W = item224[L"W"_k];
            V v_H = item224[L"H"_k];
            V v_sc = item224[L"sc"_k];
            V v_t = v_env[L"t"_k];
            V v_U = v_Umin({v_env});
            V v_d = (v_U * ([&](V t)->V{return bool(t) ? t : V(0.1);})(v_Q[L"d"_k]));
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.05);})(v_Q[L"k"_k]);
            V v_e = v_fadeIn({v_env, V(0.8)});
            V v_ph = (v_d * V(0.85));
            V v_nc = minimum({V(40), (V(std::ceil(((v_W / v_d)).number())) + V(1))});
            V v_x00 = ((v_W - (v_nc * v_d)) / V(2));
            (v_ctx.at(L"globalAlpha"_k) = v_e);
            for(V v_pass = V(0); V(v_pass < V(2)); (v_pass++)){
                verifyBudget();
                (v_ctx.at(L"fillStyle"_k) = v_A({(([&](V t)->V{return bool(t) ? v_Q[L"acc"_k] : t;})(v_pass) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (v_pass ? (v_k * V(0.9)) : v_k)}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_c = v_pass; V(v_c < v_nc); (v_c += V(2))){
                    verifyBudget();
                    V v_dir = ((v_c % V(2)) ? (-V(1)) : V(1));
                    V v_x0 = (v_x00 + (v_c * v_d));
                    V v_xc = (v_x0 + (v_d / V(2)));
                    V v_sl = ((v_dir * v_d) * V(0.5));
                    V v_off = (v_wrap({(((v_dir * v_t) * v_U) * ([&](V t)->V{return bool(t) ? t : V(0.012);})(v_Q[L"spd"_k])), (v_ph * V(2))}) + (((V(1) - v_e) * v_dir) * v_ph));
                    for(V v_y = (((-v_ph) * V(4)) + v_off), v_g = V(0); ([&](V t)->V{return bool(t) ? V(v_g < V(60)) : t;})(V(v_y < (v_H + (v_ph * V(2))))); ((v_y += (v_ph * V(2))), (v_g++))){
                        verifyBudget();
                        v_ctx.invoke(L"moveTo"_k, {(v_x0 + V(1)), v_y});
                        v_ctx.invoke(L"lineTo"_k, {(v_xc - V(1)), (v_y + v_sl)});
                        v_ctx.invoke(L"lineTo"_k, {(v_xc - V(1)), ((v_y + v_sl) + v_ph)});
                        v_ctx.invoke(L"lineTo"_k, {(v_x0 + V(1)), (v_y + v_ph)});
                        v_ctx.invoke(L"closePath"_k);
                        v_ctx.invoke(L"moveTo"_k, {((v_x0 + v_d) - V(1)), v_y});
                        v_ctx.invoke(L"lineTo"_k, {(v_xc + V(1)), (v_y + v_sl)});
                        v_ctx.invoke(L"lineTo"_k, {(v_xc + V(1)), ((v_y + v_sl) + v_ph)});
                        v_ctx.invoke(L"lineTo"_k, {((v_x0 + v_d) - V(1)), (v_y + v_ph)});
                        v_ctx.invoke(L"closePath"_k);
                    }
                }
                v_ctx.invoke(L"fill"_k);
            }
            return {};
        })}
    })});
}
}
