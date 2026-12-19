// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_horror2
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_horror2(V root){
    V v_E = root[L"E"_k];
    V v_P = L"horror"_v;
    V v_TAGS = list({L"horror"_v});
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_key = args1[1];
        V v_def = args1[2];
        return root[L"register"_k]({v_g, v_key, assign({record({{L"set"_k, L"horror"_v}}), v_def}), v_P});
    });
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_isHex = formula([=](Arguments args2) mutable -> V {
        V v_c = args2[0];
        return ([&](V t)->V{return bool(t) ? regex(L"^#([0-9a-f]{3}|[0-9a-f]{6})$", L"i").invoke(L"test"_k, {v_c}) : t;})(V(kindOf(v_c) == L"string"_v));
    });
    V v_colOf = formula([=](Arguments args3) mutable -> V {
        V v_it = args3[0];
        return (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : L"#ffffff"_v);
    });
    V v_mixC = formula([=](Arguments args4) mutable -> V {
        V v_a = args4[0];
        V v_b = args4[1];
        V v_t = args4[2];
        return (([&](V t)->V{return bool(t) ? v_isHex({v_b}) : t;})(v_isHex({v_a})) ? root[L"mix"_k]({v_a, v_b, root[L"clamp"_k]({v_t})}) : (V(v_t < V(0.5)) ? v_a : v_b));
    });
    V v_motionK = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return root[L"clamp"_k]({((([&](V t)->V{return bool(t) ? V((v_env[L"fx"_k][L"motion"_k]).present()) : t;})(v_env[L"fx"_k]) ? v_env[L"fx"_k][L"motion"_k] : V(0.7)) / V(0.7)), V(0), V(1.6)});
    });
    V v_layOf = formula([=](Arguments args6) mutable -> V {
        V v_it = args6[0];
        return ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k])[L"lay"_k];
    });
    V v_cutN = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        return maximum({V(1), root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k])))})});
    });
    V v_cseed = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return (([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"seed"_k] : t;})(v_env[L"cut"_k]) | V(0));
    });
    V v_orderOf = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        V v_it = args9[1];
        V v_N = v_cutN({v_env});
        V v_mi = ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]));
        return formula([=](Arguments args10) mutable -> V {
            V v_i = args10[0];
            V v_n = args10[1];
            return (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : (V(v_N > V(1)) ? root[L"clamp"_k]({(v_mi / (v_N - V(1)))}) : V(0)));
        });
    });
    V v_indexOf = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_it = args11[1];
        V v_N = v_cutN({v_env});
        V v_mi = round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])));
        return formula([=](Arguments args12) mutable -> V {
            V v_i = args12[0];
            V v_n = args12[1];
            return (V(v_n > V(1)) ? v_i : (V(v_N > V(1)) ? minimum({(v_N - V(1)), v_mi}) : V(0)));
        });
    });
    V v_isDarkBg = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        return V(root[L"lum"_k]({v_env[L"sc"_k][L"bg"_k]}) < V(0.45));
    });
    V v_nightC = formula([=](Arguments args14) mutable -> V {
        V v_sc = args14[0];
        return root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.45)) ? V(0.72) : V(0.9))});
    });
    V v_layCenter = formula([=](Arguments args15) mutable -> V {
        V v_it = args15[0];
        V v_lay = v_layOf({v_it});
        V v_x0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y0 = V(1000000000);
        V v_y1 = (-V(1000000000));
        V sourceentry16 = v_lay;
        for(V entry16 : sourceentry16.each()){
            verifyBudget();
            V v_g = entry16;
            (v_x0 = minimum({v_x0, (v_g[L"x"_k] - (v_g[L"w"_k] / V(2)))}));
            (v_x1 = maximum({v_x1, (v_g[L"x"_k] + (v_g[L"w"_k] / V(2)))}));
            (v_y0 = minimum({v_y0, (v_g[L"y"_k] - (v_g[L"h"_k] / V(2)))}));
            (v_y1 = maximum({v_y1, (v_g[L"y"_k] + (v_g[L"h"_k] / V(2)))}));
        }
        return (v_lay[L"length"_k] ? list({((v_x0 + v_x1) / V(2)), ((v_y0 + v_y1) / V(2)), (v_x1 - v_x0), (v_y1 - v_y0)}) : list({V(0), V(0), V(0), V(0)}));
    });
    V v_uneasyTimes = formula([=](Arguments args17) mutable -> V {
        V v_seed = args17[0];
        V v_N = args17[1];
        V v_span = args17[2];
        V v_gaps = list({});
        V v_tot = V(0);
        for(V v_k = V(0); V(v_k < v_N); (v_k++)){
            verifyBudget();
            V v_r = root[L"r"_k]({v_seed, v_k, V(901)});
            V v_g = (V(0.25) + (V(v_r < V(0.25)) ? V(2.2) : (v_r * V(1.1))));
            v_gaps.invoke(L"push"_k, {v_g});
            (v_tot += v_g);
        }
        V v_out = list({});
        V v_acc = V(0);
        for(V v_k = V(0); V(v_k < v_N); (v_k++)){
            verifyBudget();
            v_out.invoke(L"push"_k, {((v_acc / v_tot) * v_span)});
            (v_acc += v_gaps[v_k]);
        }
        return v_out;
    });
    V v_addPre = formula([=](Arguments args18) mutable -> V {
        V v_it = args18[0];
        V v_f = args18[1];
        V v_p = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_p ? formula([=](Arguments args19) mutable -> V {
            V v_e = args19[0];
            V v_i = args19[1];
            v_p({v_e, v_i});
            v_f({v_e, v_i});
            return {};
        }) : v_f));
        return {};
    });
    V v_addPost = formula([=](Arguments args20) mutable -> V {
        V v_it = args20[0];
        V v_f = args20[1];
        V v_p = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_p ? formula([=](Arguments args21) mutable -> V {
            V v_e = args21[0];
            V v_i = args21[1];
            V v_b = args21[2];
            v_p({v_e, v_i, v_b});
            v_f({v_e, v_i, v_b});
            return {};
        }) : v_f));
        return {};
    });
    V v_bare = formula([=](Arguments args22) mutable -> V {
        V v_i = args22[0];
        V v_extra = args22[1];
        return assign({record(), v_i, record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"patternBg"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}, {L"strokeDash"_k, V(nullptr)}, {L"strokeUnder"_k, V(false)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"clip"_k, V(nullptr)}, {L"clipY"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"blend"_k, V(nullptr)}, {L"_lay"_k, V(nullptr)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)});
    });
    V v_glyphList = formula([=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry24 = v_lay;
        for(V entry24 : sourceentry24.each()){
            verifyBudget();
            V v_g = entry24;
            if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
                continue;
            }
            V v_c = (v_it[L"charFn"_k] ? v_it.invoke(L"charFn"_k, {v_g[L"i"_k], v_g, v_lay[L"N"_k]}) : V(nullptr));
            if(([&](V t)->V{return bool(t) ? v_c[L"hide"_k] : t;})(v_c)){
                continue;
            }
            V v_s = (([&](V t)->V{return bool(t) ? V((v_c[L"s"_k]).present()) : t;})(v_c) ? v_c[L"s"_k] : V(1));
            v_out.invoke(L"push"_k, {record({{L"g"_k, v_g}, {L"x"_k, (((v_g[L"x"_k] * v_sx) + (v_g[L"vx"_k] * v_sx)) + ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"dx"_k] : t;})(v_c)))}, {L"y"_k, (((v_g[L"y"_k] * v_sy) + (v_g[L"vy"_k] * v_sy)) + ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"dy"_k] : t;})(v_c)))}, {L"w"_k, ((v_g[L"w"_k] * v_sx) * v_s)}, {L"h"_k, ((v_g[L"h"_k] * v_sy) * v_s)}, {L"a"_k, (([&](V t)->V{return bool(t) ? V((v_c[L"a"_k]).present()) : t;})(v_c) ? v_c[L"a"_k] : V(1))}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"rot"_k] : t;})(v_c))}})});
        }
        return v_out;
    });
    V v_inItem = formula([=](Arguments args25) mutable -> V {
        V v_env = args25[0];
        V v_it = args25[1];
        V v_fn = args25[2];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * root[L"DEG"_k])});
        }
        if(v_it[L"skew"_k]){
            v_ctx.invoke(L"transform"_k, {V(1), V(0), V(std::tan(((v_it[L"skew"_k] * root[L"DEG"_k])).number())), V(1), V(0), V(0)});
        }
        {OnExit cleanup26{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({});
        }}
        return {};
    });
    V v_alive = formula([=](Arguments args27) mutable -> V {
        V v_it = args27[0];
        V v_amin = fallback(args27[1], V(0.9));
        return ([&](V t)->V{return bool(t) ? V(v_it[L"size"_k] > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(!V(!v_it[L"text"_k])) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= v_amin) : t;})(V(v_it[L"fill"_k] != V(false)))));
    });
    v_reg({L"enter"_v, L"hrBlinkCreep"_v, record({
        {L"name"_k, L"瞬きの間に"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"flicker"_v},
        {L"minDur"_k, V(1)},
        {L"inDur"_k, formula([=](Arguments args28) mutable -> V {
            V v_dur = args28[0];
            return root[L"clamp"_k]({(v_dur * V(0.5)), V(0.6), V(1.3)});
        })},
        {L"apply"_k, formula([=](Arguments args29) mutable -> V {
            V v_env = args29[0];
            V v_it = args29[1];
            V v_p = args29[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_cs = v_cseed({v_env});
            V v_ord = v_orderOf({v_env, v_it});
            V v_B = list({V(0.26), V(0.52), V(0.78)});
            V v_bw = V(0.05);
            V sourceentry30 = v_B;
            for(V entry30 : sourceentry30.each()){
                verifyBudget();
                V v_b = entry30;
                if(([&](V t)->V{return bool(t) ? V(v_p < (v_b + v_bw)) : t;})(V(v_p >= v_b))){
                    v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                        return v_HIDE;
                    })});
                    return V{};
                }
            }
            V v_stage = v_B.invoke(L"filter"_k, {formula([&](Arguments args32) mutable -> V {
                V v_b = args32[0];
                return V(v_p >= (v_b + v_bw));
            })})[L"length"_k];
            V v_f = (v_stage / v_B[L"length"_k]);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args33) mutable -> V {
                V v_i = args33[0];
                V v_g = args33[1];
                V v_n = args33[2];
                V v_k = root[L"h"_k]({v_cs, round((v_ord({v_i, v_n}) * V(97))), V(11)});
                V v_ang = (root[L"r"_k]({v_k, V(1)}) * root[L"TAU"_k]);
                V v_dist = (v_sz * (V(0.9) + (root[L"r"_k]({v_k, V(2)}) * V(1.1))));
                V v_r = (V(1) - v_f);
                if(V(v_r <= V(0))){
                    return V(nullptr);
                }
                return record({{L"dx"_k, ((V(std::cos((v_ang).number())) * v_dist) * v_r)}, {L"dy"_k, (((V(std::sin((v_ang).number())) * v_dist) * v_r) * V(0.6))}, {L"s"_k, (V(1) - (V(0.45) * v_r))}, {L"rot"_k, ((root[L"rs"_k]({v_k, V(3)}) * V(25)) * v_r)}, {L"a"_k, (V(0.3) + (V(0.7) * (V(1) - v_r)))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hrJumpScare"_v, record({
        {L"name"_k, L"飛び出し"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"pop"_v})})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"zoom"_v},
        {L"minDur"_k, V(0.9)},
        {L"inDur"_k, formula([=](Arguments args34) mutable -> V {
            V v_dur = args34[0];
            return root[L"clamp"_k]({(v_dur * V(0.42)), V(0.45), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args35) mutable -> V {
            V v_env = args35[0];
            V v_it = args35[1];
            V v_p = args35[2];
            V v_at = V(0.62);
            V v_seed = (v_it[L"seed"_k] | V(0));
            if(V(v_p < v_at)){
                V v_q = (v_p / v_at);
                (v_it.at(L"size"_k) *= (V(0.42) + (V(0.08) * v_q)));
                (v_it.at(L"alpha"_k) = ((([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(0.1) + (V(0.12) * v_q))) * (V(root[L"r"_k]({v_seed, v_env[L"step"_k], V(3)}) < V(0.15)) ? V(0.3) : V(1))));
                (v_it.at(L"x"_k) += ((root[L"rs"_k]({v_seed, v_env[L"step"_k], V(1)}) * v_it[L"size"_k]) * V(0.02)));
                (v_it.at(L"y"_k) += ((root[L"rs"_k]({v_seed, v_env[L"step"_k], V(2)}) * v_it[L"size"_k]) * V(0.02)));
                return V{};
            }
            V v_q = ((v_p - v_at) / (V(1) - v_at));
            V v_e = v_E[L"outExpo"_k]({v_q});
            V v_k = (V(1) - v_e);
            (v_it.at(L"size"_k) *= (V(1) + (V(0.95) * v_k)));
            (v_it.at(L"x"_k) += (((root[L"rs"_k]({v_seed, v_env[L"step"_k], V(4)}) * v_it[L"size"_k]) * V(0.12)) * v_k));
            (v_it.at(L"y"_k) += (((root[L"rs"_k]({v_seed, v_env[L"step"_k], V(5)}) * v_it[L"size"_k]) * V(0.12)) * v_k));
            (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + ((root[L"rs"_k]({v_seed, v_env[L"step"_k], V(6)}) * V(7)) * v_k)));
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hrUneasy"_v, record({
        {L"name"_k, L"間の悪い出現"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"editorial"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"type"_v},
        {L"minDur"_k, V(0.9)},
        {L"inDur"_k, formula([=](Arguments args36) mutable -> V {
            V v_dur = args36[0];
            V v_n = args36[1];
            return root[L"clamp"_k]({(v_dur * V(0.55)), V(0.5), V(1.6)});
        })},
        {L"apply"_k, formula([=](Arguments args37) mutable -> V {
            V v_env = args37[0];
            V v_it = args37[1];
            V v_p = args37[2];
            V v_cs = v_cseed({v_env});
            V v_N = v_cutN({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_times = v_uneasyTimes({v_cs, v_N, V(0.86)});
            V v_sz = v_it[L"size"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args38) mutable -> V {
                V v_i = args38[0];
                V v_g = args38[1];
                V v_n = args38[2];
                V v_t0 = ([&](V t)->V{return bool(t) ? t : V(0);})(v_times[minimum({(v_N - V(1)), v_idx({v_i, v_n})})]);
                V v_q = ((v_p - v_t0) / V(0.1));
                if(V(v_q < V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_k = root[L"h"_k]({v_cs, v_idx({v_i, v_n}), V(21)});
                return record({{L"dx"_k, (((root[L"rs"_k]({v_k, V(1)}) * v_sz) * V(0.18)) * (V(1) - v_q))}, {L"dy"_k, (((root[L"rs"_k]({v_k, V(2)}) * v_sz) * V(0.1)) * (V(1) - v_q))}, {L"rot"_k, ((root[L"rs"_k]({v_k, V(3)}) * V(18)) * (V(1) - v_q))}, {L"color"_k, (V(v_q < V(0.5)) ? v_acc : V(nullptr))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hrVhold"_v, record({
        {L"name"_k, L"垂直同期"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"slice"_v},
        {L"inDur"_k, formula([=](Arguments args39) mutable -> V {
            V v_dur = args39[0];
            return root[L"clamp"_k]({(v_dur * V(0.4)), V(0.35), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args40) mutable -> V {
            V v_env = args40[0];
            V v_it = args40[1];
            V v_p = args40[2];
            V v_bx = root[L"itemBox"_k]({v_it});
            V v_pad = (v_it[L"size"_k] * V(0.25));
            V v_y0 = (v_bx[L"y0"_k] - v_pad);
            V v_y1 = (v_bx[L"y1"_k] + v_pad);
            V v_Hh = (v_y1 - v_y0);
            if(V(v_Hh <= V(1))){
                return V{};
            }
            V v_e = v_E[L"outCubic"_k]({v_p});
            V v_rolls = V(2.6);
            V v_m = ((((((V(1) - v_e) * v_rolls) * v_Hh) % v_Hh) + v_Hh) % v_Hh);
            (v_it.at(L"clipY"_k) = list({v_y0, v_y1}));
            (v_it.at(L"y"_k) += v_m);
            (v_it.at(L"echo"_k) = record({{L"n"_k, V(1)}, {L"dx"_k, V(0)}, {L"dy"_k, (-v_Hh)}, {L"a"_k, V(1)}, {L"decay"_k, V(1)}}));
            (v_it.at(L"x"_k) += (((root[L"rs"_k]({(v_it[L"seed"_k] | V(0)), v_env[L"step"_k], V(1)}) * v_it[L"size"_k]) * V(0.05)) * (V(1) - v_e)));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * minimum({V(1), (V(0.4) + (v_p * V(2)))})));
            V v_bar = root[L"mix"_k]({v_env[L"sc"_k][L"bg"_k], L"#000000"_v, V(0.6)});
            V v_single = ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_layOf({v_it})[L"N"_k] == V(1)));
            v_addPost({v_it, formula([=](Arguments args41) mutable -> V {
                V v_en = args41[0];
                if(([&](V t)->V{return bool(t) ? t : v_single;})(([&](V t)->V{return bool(t) ? t : V(v_m < V(1));})(V(v_en[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_yb = (v_y0 + v_m);
                V v_fa = (V(1) - root[L"smooth"_k]({V(0.75), V(1), v_p}));
                v_en.invoke(L"rect"_k, {(v_bx[L"x0"_k] - (v_pad * V(2))), (v_yb - (v_Hh * V(0.05))), ((v_bx[L"x1"_k] - v_bx[L"x0"_k]) + (v_pad * V(4))), (v_Hh * V(0.07)), v_bar, (V(0.85) * v_fa), V(false)});
                v_en.invoke(L"rect"_k, {(v_bx[L"x0"_k] - (v_pad * V(2))), (v_yb + (v_Hh * V(0.03))), ((v_bx[L"x1"_k] - v_bx[L"x0"_k]) + (v_pad * V(4))), maximum({V(1), (v_Hh * V(0.008))}), v_en[L"sc"_k][L"fg"_k], (V(0.35) * v_fa), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hrMirrorSnap"_v, record({
        {L"name"_k, L"鏡文字"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"flicker"_v},
        {L"minDur"_k, V(0.8)},
        {L"inDur"_k, formula([=](Arguments args42) mutable -> V {
            V v_dur = args42[0];
            return root[L"clamp"_k]({(v_dur * V(0.45)), V(0.5), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args43) mutable -> V {
            V v_env = args43[0];
            V v_it = args43[1];
            V v_p = args43[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V item44 = v_layCenter({v_it});
            V v_cx = item44[0u];
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_st = v_env[L"step"_k];
            V v_s = (-V(1));
            if(([&](V t)->V{return bool(t) ? V(v_p < V(0.72)) : t;})(V(v_p >= V(0.55)))){
                (v_s = (V(root[L"r"_k]({v_seed, v_st, V(7)}) < V(0.5)) ? (-V(1)) : V(0.25)));
            }else{
                if(V(v_p >= V(0.72))){
                    (v_s = root[L"lerp"_k]({(-V(0.2)), V(1), v_E[L"outBack"_k]({((v_p - V(0.72)) / V(0.28)), V(2.2)})}));
                }
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * minimum({V(1), (v_p / V(0.18))})));
            if(V(v_p < V(0.55))){
                (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + (V(std::sin(((v_p * V(30))).number())) * V(1.5))));
            }
            if(V(v_s == V(1))){
                return V{};
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args45) mutable -> V {
                V v_i = args45[0];
                V v_g = args45[1];
                return record({{L"sx"_k, (V(V(std::abs((v_s).number())) < V(0.04)) ? V(0.04) : v_s)}, {L"dx"_k, (((v_cx - v_g[L"x"_k]) * v_sx) * (V(1) - v_s))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hrManifest"_v, record({
        {L"name"_k, L"浮かび上がる"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"blur"_v},
        {L"minDur"_k, V(0.8)},
        {L"inDur"_k, formula([=](Arguments args46) mutable -> V {
            V v_dur = args46[0];
            return root[L"clamp"_k]({(v_dur * V(0.5)), V(0.5), V(1.4)});
        })},
        {L"apply"_k, formula([=](Arguments args47) mutable -> V {
            V v_env = args47[0];
            V v_it = args47[1];
            V v_p = args47[2];
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_N = v_cutN({v_env});
            V v_fin = root[L"smooth"_k]({V(0.72), V(1), v_p});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args48) mutable -> V {
                V v_i = args48[0];
                V v_g = args48[1];
                V v_n = args48[2];
                V v_k = root[L"h"_k]({v_cs, v_idx({v_i, v_n}), V(31)});
                V v_ph = (root[L"r"_k]({v_k, V(1)}) * root[L"TAU"_k]);
                V v_f = (V(7) + (root[L"r"_k]({v_k, V(2)}) * V(6)));
                V v_wav = (root[L"clamp"_k]({(v_p * V(1.3))}) * (V(0.45) + (V(0.55) * maximum({V(0), V(std::sin((((v_p * v_f) + v_ph)).number()))}))));
                V v_a = root[L"lerp"_k]({v_wav, V(1), v_fin});
                if(V(v_a >= V(0.999))){
                    return V(nullptr);
                }
                return record({{L"a"_k, v_a}, {L"dx"_k, (((root[L"noise1"_k]({((v_p * V(4)) + v_ph), v_k}) * v_sz) * V(0.12)) * (V(1) - v_fin))}, {L"dy"_k, (((root[L"noise1"_k]({((v_p * V(3)) + v_ph), (v_k + V(1))}) * v_sz) * V(0.08)) * (V(1) - v_fin))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hrClawReveal"_v, record({
        {L"name"_k, L"爪痕から"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args49) mutable -> V {
            V v_dur = args49[0];
            return root[L"clamp"_k]({(v_dur * V(0.36)), V(0.3), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_it = args50[1];
            V v_p = args50[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_bx = root[L"itemBox"_k]({v_it});
            V v_pad = (v_it[L"size"_k] * V(0.3));
            V v_x0 = (v_bx[L"x0"_k] - v_pad);
            V v_x1 = (v_bx[L"x1"_k] + v_pad);
            V v_y0 = (v_bx[L"y0"_k] - v_pad);
            V v_y1 = (v_bx[L"y1"_k] + v_pad);
            V v_W = (v_x1 - v_x0);
            V v_Hh = (v_y1 - v_y0);
            V v_n = V(4);
            V v_sp = (v_W / v_n);
            V v_slope = minimum({(V(0.55) * v_Hh), (v_sp * V(1.4))});
            V v_dir = ((root[L"h"_k]({v_seed, V(3)}) & V(1)) ? V(1) : (-V(1)));
            if(V(v_p > V(0.97))){
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args51) mutable -> V {
                V v_ctx = args51[0];
                for(V v_k = (-V(2)); V(v_k < (v_n + V(2))); (v_k++)){
                    verifyBudget();
                    V v_q = (root[L"clamp"_k]({((v_p - (root[L"clamp"_k]({v_k, V(0), (v_n - V(1))}) * V(0.08))) / V(0.7))}) * (([&](V t)->V{return bool(t) ? t : V(v_k >= v_n);})(V(v_k < V(0))) ? root[L"smooth"_k]({V(0.5), V(0.9), v_p}) : V(1)));
                    if(V(v_q <= V(0))){
                        continue;
                    }
                    V v_e = v_E[L"inOutCubic"_k]({v_q});
                    V v_cx = (v_x0 + ((v_k + V(0.5)) * v_sp));
                    V v_w = ((v_sp * V(0.08)) + (((v_sp * V(1.1)) * v_e) * v_e));
                    V v_reach = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_q * V(3))})});
                    V v_ya = (V(v_dir > V(0)) ? v_y0 : v_y1);
                    V v_yb = root[L"lerp"_k]({v_ya, (V(v_dir > V(0)) ? v_y1 : v_y0), v_reach});
                    V v_off = formula([=](Arguments args52) mutable -> V {
                        V v_y = args52[0];
                        return ((((v_y - v_y0) / v_Hh) * v_slope) - (v_slope / V(2)));
                    });
                    V v_j = formula([=](Arguments args53) mutable -> V {
                        V v_a = args53[0];
                        V v_b = args53[1];
                        return ((root[L"rs"_k]({v_seed, v_k, v_a, v_b}) * v_sp) * V(0.06));
                    });
                    v_ctx.invoke(L"moveTo"_k, {(((v_cx - (v_w / V(2))) + v_off({v_ya})) + v_j({V(1), V(1)})), v_ya});
                    v_ctx.invoke(L"lineTo"_k, {(((v_cx + (v_w / V(2))) + v_off({v_ya})) + v_j({V(1), V(2)})), v_ya});
                    v_ctx.invoke(L"lineTo"_k, {(((v_cx + (v_w / V(2))) + v_off({((v_ya + v_yb) / V(2))})) + v_j({V(2), V(1)})), ((v_ya + v_yb) / V(2))});
                    v_ctx.invoke(L"lineTo"_k, {((v_cx + ((v_w / V(2)) * V(0.3))) + v_off({v_yb})), v_yb});
                    v_ctx.invoke(L"lineTo"_k, {((v_cx - ((v_w / V(2)) * V(0.3))) + v_off({v_yb})), v_yb});
                    v_ctx.invoke(L"lineTo"_k, {(((v_cx - (v_w / V(2))) + v_off({((v_ya + v_yb) / V(2))})) + v_j({V(2), V(2)})), ((v_ya + v_yb) / V(2))});
                    v_ctx.invoke(L"closePath"_k);
                }
                return {};
            }));
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hrPulledDown"_v, record({
        {L"name"_k, L"引きずり込み"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"emotional"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"fall"_v},
        {L"outDur"_k, formula([=](Arguments args54) mutable -> V {
            V v_dur = args54[0];
            return root[L"clamp"_k]({(v_dur * V(0.4)), V(0.4), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V v_it = args55[1];
            V v_p = args55[2];
            V v_cs = v_cseed({v_env});
            V v_N = v_cutN({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_H = v_env[L"H"_k];
            V v_sz = v_it[L"size"_k];
            V v_st = v_env[L"step"_k];
            V v_last = (root[L"h"_k]({v_cs, V(41)}) % v_N);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args56) mutable -> V {
                V v_i = args56[0];
                V v_g = args56[1];
                V v_n = args56[2];
                V v_ix = v_idx({v_i, v_n});
                V v_t0 = (V(v_ix == v_last) ? V(0.7) : (root[L"r"_k]({v_cs, v_ix, V(42)}) * V(0.5)));
                V v_q = ((v_p - v_t0) / V(0.28));
                if(V(v_q < V(0))){
                    V v_tr = (root[L"clamp"_k]({(V(1) + (v_q * V(1.5)))}) * (V(v_ix == v_last) ? V(1.6) : V(0.6)));
                    return (V(v_tr > V(0)) ? record({{L"dx"_k, (((root[L"rs"_k]({v_cs, v_ix, v_st, V(43)}) * v_sz) * V(0.03)) * v_tr)}, {L"dy"_k, (((root[L"rs"_k]({v_cs, v_ix, v_st, V(44)}) * v_sz) * V(0.02)) * v_tr)}, {L"rot"_k, ((root[L"rs"_k]({v_cs, v_ix, v_st, V(45)}) * V(6)) * v_tr)}}) : V(nullptr));
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_e = (v_q * v_q);
                return record({{L"dy"_k, ((v_e * v_H) * V(1.1))}, {L"sy"_k, (V(1) + (v_q * V(1.8)))}, {L"sx"_k, (V(1) - (v_q * V(0.3)))}, {L"rot"_k, ((root[L"rs"_k]({v_cs, v_ix, V(46)}) * V(12)) * v_q)}, {L"a"_k, (V(1) - v_E[L"inCubic"_k]({v_q}))}});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hrLookBack"_v, record({
        {L"name"_k, L"一字残る"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"cut"_v},
        {L"minDur"_k, V(1)},
        {L"outDur"_k, formula([=](Arguments args57) mutable -> V {
            V v_dur = args57[0];
            return root[L"clamp"_k]({(v_dur * V(0.45)), V(0.55), V(1.2)});
        })},
        {L"apply"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_it = args58[1];
            V v_p = args58[2];
            V v_cs = v_cseed({v_env});
            V v_N = v_cutN({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_st = v_env[L"step"_k];
            V v_txt = flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})});
            V v_pick = (root[L"h"_k]({v_cs, V(51)}) % v_N);
            for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                verifyBudget();
                V v_j = ((v_pick + v_k) % v_N);
                if(([&](V t)->V{return bool(t) ? t : regex(L"[A-Za-z]", L"").invoke(L"test"_k, {([&](V t)->V{return bool(t) ? t : L""_v;})(v_txt[v_j])});})(root[L"isKanji"_k]({([&](V t)->V{return bool(t) ? t : L""_v;})(v_txt[v_j])}))){
                    (v_pick = v_j);
                    break;
                }
            }
            V v_dir = ((root[L"h"_k]({v_cs, V(52)}) & V(1)) ? V(1) : (-V(1)));
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args59) mutable -> V {
                V v_i = args59[0];
                V v_g = args59[1];
                V v_n = args59[2];
                if(V(v_idx({v_i, v_n}) != v_pick)){
                    return (V(v_p < V(0.06)) ? record({{L"a"_k, V(0.4)}}) : v_HIDE);
                }
                if(V(v_p >= V(0.86))){
                    return v_HIDE;
                }
                V v_q = v_E[L"inOutSine"_k]({root[L"clamp"_k]({((v_p - V(0.12)) / V(0.55))})});
                V v_tw = (V(root[L"r"_k]({v_cs, v_st, V(53)}) < V(0.12)) ? (root[L"rs"_k]({v_cs, v_st, V(54)}) * V(6)) : V(0));
                return record({{L"rot"_k, (((v_dir * V(24)) * v_q) + v_tw)}, {L"s"_k, (V(1) + (V(0.16) * v_q))}, {L"dx"_k, (((root[L"rs"_k]({v_cs, v_st, V(55)}) * v_sz) * V(0.01)) * v_q)}, {L"color"_k, (V(v_q > V(0.3)) ? v_acc : V(nullptr))}});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hrTurnAway"_v, record({
        {L"name"_k, L"背を向ける"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stretch"_v},
        {L"outDur"_k, formula([=](Arguments args60) mutable -> V {
            V v_dur = args60[0];
            return root[L"clamp"_k]({(v_dur * V(0.4)), V(0.4), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args61) mutable -> V {
            V v_env = args61[0];
            V v_it = args61[1];
            V v_p = args61[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_c0 = v_colOf({v_it});
            V v_dk = v_nightC({v_env[L"sc"_k]});
            V v_sz = v_it[L"size"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args62) mutable -> V {
                V v_i = args62[0];
                V v_g = args62[1];
                V v_n = args62[2];
                V v_q = root[L"clamp"_k]({((v_p - (v_ord({v_i, v_n}) * V(0.4))) / V(0.6))});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_sx = V(std::cos((((v_q * V(3.141592653589793)) * V(0.95))).number()));
                return record({{L"sx"_k, (V(V(std::abs((v_sx).number())) < V(0.04)) ? V(0.04) : v_sx)}, {L"color"_k, (V(v_q > V(0.5)) ? v_mixC({v_c0, v_dk, (V(0.35) + (v_q * V(0.5)))}) : V(nullptr))}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.6), V(1), v_q}))}, {L"dy"_k, ((v_q * v_sz) * V(0.08))}});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hrShiver"_v, record({
        {L"name"_k, L"震えて消える"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"glitch"_v},
        {L"outDur"_k, formula([=](Arguments args63) mutable -> V {
            V v_dur = args63[0];
            return root[L"clamp"_k]({(v_dur * V(0.35)), V(0.35), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args64) mutable -> V {
            V v_env = args64[0];
            V v_it = args64[1];
            V v_p = args64[2];
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_st = v_env[L"step"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args65) mutable -> V {
                V v_i = args65[0];
                V v_g = args65[1];
                V v_n = args65[2];
                V v_ix = v_idx({v_i, v_n});
                V v_t0 = (V(0.3) + (root[L"r"_k]({v_cs, v_ix, V(61)}) * V(0.62)));
                if(V(v_p >= v_t0)){
                    return v_HIDE;
                }
                V v_a = (v_sz * (V(0.025) + (V(0.13) * v_p)));
                return record({{L"dx"_k, (root[L"rs"_k]({v_cs, v_ix, v_st, V(62)}) * v_a)}, {L"dy"_k, (root[L"rs"_k]({v_cs, v_ix, v_st, V(63)}) * v_a)}, {L"rot"_k, ((root[L"rs"_k]({v_cs, v_ix, v_st, V(64)}) * V(14)) * v_p)}});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hrSwallow"_v, record({
        {L"name"_k, L"闇に呑まれる"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args66) mutable -> V {
            V v_dur = args66[0];
            return root[L"clamp"_k]({(v_dur * V(0.4)), V(0.4), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args67) mutable -> V {
            V v_env = args67[0];
            V v_it = args67[1];
            V v_p = args67[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_bx = root[L"itemBox"_k]({v_it});
            V v_sz = v_it[L"size"_k];
            V v_cx = root[L"lerp"_k]({v_bx[L"x0"_k], v_bx[L"x1"_k], root[L"rr"_k]({V(0.15), V(0.85), v_seed, V(71)})});
            V v_cy = root[L"lerp"_k]({v_bx[L"y0"_k], v_bx[L"y1"_k], root[L"rr"_k]({V(0.3), V(0.7), v_seed, V(72)})});
            V v_Rmax = (V(std::hypot((maximum({(v_cx - v_bx[L"x0"_k]), (v_bx[L"x1"_k] - v_cx)})).number(), (maximum({(v_cy - v_bx[L"y0"_k]), (v_bx[L"y1"_k] - v_cy)})).number())) + (v_sz * V(0.2)));
            V v_R = ((v_Rmax * v_E[L"inCubic"_k]({root[L"clamp"_k]({(v_p / V(0.75))})})) * V(1.08));
            V v_pts = list({});
            V v_m = V(22);
            for(V v_k = V(0); V(v_k < v_m); (v_k++)){
                verifyBudget();
                V v_a = ((v_k / v_m) * root[L"TAU"_k]);
                V v_r = (v_R * ((V(0.72) + (V(0.4) * root[L"r"_k]({v_seed, v_k, V(73)}))) + (V(0.08) * V(std::sin((((v_p * V(9)) + v_k)).number())))));
                v_pts.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r))})});
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args68) mutable -> V {
                V v_ctx = args68[0];
                V v_en = args68[1];
                v_ctx.invoke(L"rect"_k, {((-v_en[L"W"_k]) * V(2)), ((-v_en[L"H"_k]) * V(2)), (v_en[L"W"_k] * V(5)), (v_en[L"H"_k] * V(5))});
                if(V(v_R > V(0.5))){
                    v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
                    for(V v_k = (v_m - V(1)); V(v_k >= V(0)); (v_k--)){
                        verifyBudget();
                        v_ctx.invoke(L"lineTo"_k, {v_pts[v_k][V(0)], v_pts[v_k][V(1)]});
                    }
                    v_ctx.invoke(L"closePath"_k);
                }
                return {};
            }));
            V v_dk = v_nightC({v_env[L"sc"_k]});
            V v_fade = (V(1) - root[L"smooth"_k]({V(0.62), V(0.95), v_p}));
            v_addPost({v_it, formula([=](Arguments args69) mutable -> V {
                V v_en = args69[0];
                if(([&](V t)->V{return bool(t) ? V(v_R > V(0.5)) : t;})(V(v_en[L"pass"_k] == L"main"_v))){
                    v_en.invoke(L"blob"_k, {v_pts, v_dk, (V(0.85) * v_fade), V(false)});
                }
                return {};
            })});
            if(V(v_p > V(0.97))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hrFlickerDie"_v, record({
        {L"name"_k, L"明滅して消える"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"glitch"_v},
        {L"outDur"_k, formula([=](Arguments args70) mutable -> V {
            V v_dur = args70[0];
            return root[L"clamp"_k]({(v_dur * V(0.38)), V(0.35), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args71) mutable -> V {
            V v_env = args71[0];
            V v_it = args71[1];
            V v_p = args71[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_st = v_env[L"step"_k];
            V v_r = root[L"r"_k]({v_seed, v_st, V(81)});
            if(([&](V t)->V{return bool(t) ? t : V(v_r > (V(std::pow(((V(1) - v_p)).number(), (V(1.3)).number())) * V(0.95)));})(V(v_p > V(0.92)))){
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    return v_HIDE;
                })});
                return V{};
            }
            if(([&](V t)->V{return bool(t) ? V(v_p > V(0.15)) : t;})(V(root[L"r"_k]({v_seed, v_st, V(82)}) < V(0.22)))){
                V item73 = v_layCenter({v_it});
                V v_cx = item73[0u];
                V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_acc = v_env[L"sc"_k][L"accent"_k];
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args74) mutable -> V {
                    V v_i = args74[0];
                    V v_g = args74[1];
                    return record({{L"sx"_k, (-V(1))}, {L"dx"_k, (((v_cx - v_g[L"x"_k]) * v_sx) * V(2))}, {L"color"_k, v_acc}});
                })});
                (v_it.at(L"y"_k) += ((root[L"rs"_k]({v_seed, v_st, V(83)}) * v_it[L"size"_k]) * V(0.1)));
            }else{
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(0.55) + (V(0.45) * root[L"r"_k]({v_seed, v_st, V(84)})))));
            }
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hrDrain"_v, record({
        {L"name"_k, L"滴り落ちる"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args75) mutable -> V {
            V v_dur = args75[0];
            return root[L"clamp"_k]({(v_dur * V(0.45)), V(0.5), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args76) mutable -> V {
            V v_env = args76[0];
            V v_it = args76[1];
            V v_p = args76[2];
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_ord = v_orderOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_lev = formula([=](Arguments args77) mutable -> V {
                V v_i = args77[0];
                V v_n = args77[1];
                return v_E[L"inOutSine"_k]({root[L"clamp"_k]({((v_p - (v_ord({v_i, v_n}) * V(0.25))) / V(0.72))})});
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args78) mutable -> V {
                V v_i = args78[0];
                V v_g = args78[1];
                V v_n = args78[2];
                V v_q = v_lev({v_i, v_n});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(0.995))){
                    return v_HIDE;
                }
                return record({{L"clipY"_k, list({((-V(0.7)) + (v_q * V(1.4))), V(0.7)})}});
            })});
            V v_c = v_colOf({v_it});
            v_addPost({v_it, formula([=](Arguments args79) mutable -> V {
                V v_en = args79[0];
                if(V(v_en[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_inItem({v_en, v_it, formula([=](Arguments ) mutable -> V {
                    V v_lay = v_layOf({v_it});
                    V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                    V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                    V sourceentry81 = v_lay;
                    for(V entry81 : sourceentry81.each()){
                        verifyBudget();
                        V v_g = entry81;
                        if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
                            continue;
                        }
                        V v_q = v_lev({v_g[L"i"_k], v_lay[L"N"_k]});
                        if(V(v_q <= V(0.02))){
                            continue;
                        }
                        V v_k = root[L"h"_k]({v_cs, v_idx({v_g[L"i"_k], v_lay[L"N"_k]}), V(91)});
                        V v_nd = (V(1) + (v_k % V(2)));
                        for(V v_d = V(0); V(v_d < v_nd); (v_d++)){
                            verifyBudget();
                            V v_x = ((v_g[L"x"_k] + ((root[L"rs"_k]({v_k, v_d, V(1)}) * v_g[L"w"_k]) * V(0.3))) * v_sx);
                            V v_yb = ((v_g[L"y"_k] + (v_g[L"h"_k] * V(0.4))) * v_sy);
                            V v_L = ((v_sz * (V(0.3) + (V(1.4) * root[L"r"_k]({v_k, v_d, V(2)})))) * v_E[L"outCubic"_k]({v_q}));
                            V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.75), V(1), v_q})));
                            v_en.invoke(L"line"_k, {list({list({v_x, (v_yb - (v_sz * V(0.05)))}), list({v_x, (v_yb + v_L)})}), v_c, maximum({V(1), (v_sz * V(0.035))}), v_a, V(false)});
                            v_en.invoke(L"circle"_k, {v_x, (v_yb + v_L), (v_sz * V(0.03)), v_c, V(nullptr), V(0), v_a, V(false)});
                        }
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"hrTwitch"_v, record({
        {L"name"_k, L"痙攣"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"glitchtick"_v},
        {L"apply"_k, formula([=](Arguments args82) mutable -> V {
            V v_env = args82[0];
            V v_it = args82[1];
            V v_amt = args82[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.02))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_st = v_env[L"step"_k];
            V v_idx = v_indexOf({v_env, v_it});
            V v_N = v_cutN({v_env});
            V v_sz = v_it[L"size"_k];
            if(V(root[L"r"_k]({v_cs, v_st, V(101)}) > (V(0.07) * v_k))){
                return V{};
            }
            V v_whole = V(root[L"r"_k]({v_cs, v_st, V(102)}) < V(0.25));
            V v_target = (root[L"h"_k]({v_cs, v_st, V(103)}) % v_N);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args83) mutable -> V {
                V v_i = args83[0];
                V v_g = args83[1];
                V v_n = args83[2];
                if(([&](V t)->V{return bool(t) ? V(v_idx({v_i, v_n}) != v_target) : t;})(V(!v_whole))){
                    return V(nullptr);
                }
                return record({{L"dx"_k, (((root[L"rs"_k]({v_cs, v_st, V(104)}) * v_sz) * V(0.22)) * v_k)}, {L"dy"_k, (((root[L"rs"_k]({v_cs, v_st, V(105)}) * v_sz) * V(0.14)) * v_k)}, {L"rot"_k, ((root[L"rs"_k]({v_cs, v_st, V(106)}) * V(28)) * v_k)}, {L"s"_k, (V(1) + ((root[L"r"_k]({v_cs, v_st, V(107)}) * V(0.12)) * v_k))}});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"hrStare"_v, record({
        {L"name"_k, L"見つめる字"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V v_it = args84[1];
            V v_amt = args84[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.02))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_N = v_cutN({v_env});
            V v_per = V(2);
            V v_t = (v_env[L"ltb"_k] - V(0.3));
            if(V(v_t <= V(0))){
                return V{};
            }
            V v_cyc = V(std::floor(((v_t / v_per)).number()));
            V v_u = ((v_t - (v_cyc * v_per)) / v_per);
            V v_target = (root[L"h"_k]({v_cs, v_cyc, V(111)}) % v_N);
            V v_q = (V(v_u < V(0.6)) ? v_E[L"inOutSine"_k]({(v_u / V(0.6))}) : (V(v_u < V(0.85)) ? V(1) : (V(1) - v_E[L"outExpo"_k]({((v_u - V(0.85)) / V(0.15))}))));
            V v_dir = ((root[L"h"_k]({v_cs, v_cyc, V(112)}) & V(1)) ? V(1) : (-V(1)));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args85) mutable -> V {
                V v_i = args85[0];
                V v_g = args85[1];
                V v_n = args85[2];
                return (V(v_idx({v_i, v_n}) == v_target) ? record({{L"rot"_k, (((v_dir * V(22)) * v_q) * v_k)}, {L"s"_k, (V(1) + ((V(0.12) * v_q) * v_k))}, {L"dy"_k, ((((-v_g[L"h"_k]) * V(0.04)) * v_q) * v_k)}}) : V(nullptr));
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"hrLagOne"_v, record({
        {L"name"_k, L"遅れる一字"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args86) mutable -> V {
            V v_env = args86[0];
            V v_it = args86[1];
            V v_amt = args86[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.02))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_N = v_cutN({v_env});
            V v_sz = v_it[L"size"_k];
            V v_t = v_env[L"ltb"_k];
            V v_late = (root[L"h"_k]({v_cs, V(121)}) % v_N);
            V v_sw = formula([=](Arguments args87) mutable -> V {
                V v_tt = args87[0];
                return list({(((root[L"noise1"_k]({(v_tt * V(0.9)), v_cs}) * v_sz) * V(0.1)) * v_k), (((root[L"noise1"_k]({((v_tt * V(0.7)) + V(5)), (v_cs + V(1))}) * v_sz) * V(0.06)) * v_k), ((root[L"noise1"_k]({((v_tt * V(0.5)) + V(9)), (v_cs + V(2))}) * V(4)) * v_k)});
            });
            V v_a = v_sw({v_t});
            V v_b = v_sw({(v_t - V(0.75))});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args88) mutable -> V {
                V v_i = args88[0];
                V v_g = args88[1];
                V v_n = args88[2];
                V v_v = (V(v_idx({v_i, v_n}) == v_late) ? v_b : v_a);
                return record({{L"dx"_k, v_v[V(0)]}, {L"dy"_k, v_v[V(1)]}, {L"rot"_k, v_v[V(2)]}});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"hrFlickerLight"_v, record({
        {L"name"_k, L"切れかけの灯"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"glitchtick"_v},
        {L"apply"_k, formula([=](Arguments args89) mutable -> V {
            V v_env = args89[0];
            V v_it = args89[1];
            V v_amt = args89[2];
            V v_k = (v_amt * root[L"clamp"_k]({v_motionK({v_env}), V(0.4), V(1.3)}));
            if(V(v_k < V(0.02))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_st = v_env[L"step"_k];
            V v_run = (v_st >> V(1));
            V v_lvl = (V(0.9) + (V(0.1) * root[L"r"_k]({v_cs, v_st, V(131)})));
            if(V(root[L"r"_k]({v_cs, v_run, V(132)}) < (V(0.09) * v_k))){
                (v_lvl = (V(root[L"r"_k]({v_cs, v_st, V(133)}) < V(0.5)) ? V(0.08) : V(0.35)));
            }else{
                if(V(root[L"r"_k]({v_cs, v_st, V(134)}) < (V(0.05) * v_k))){
                    (v_lvl = V(0.5));
                }
            }
            V v_a = (V(1) - ((V(1) - v_lvl) * minimum({V(1), v_k})));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_a));
            if(V(v_a < V(0.6))){
                (v_it.at(L"color"_k) = v_mixC({v_colOf({v_it}), v_env[L"sc"_k][L"bg"_k], V(0.3)}));
            }
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"hrInkBleed"_v, record({
        {L"name"_k, L"滲み垂れ"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"softShadow"_v},
        {L"plan"_k, formula([=](Arguments args90) mutable -> V {
            V v_rng = args90[0];
            return record({{L"drips"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.45)})}, {L"red"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}});
        })},
        {L"apply"_k, formula([=](Arguments args91) mutable -> V {
            V v_env = args91[0];
            V v_it = args91[1];
            V v_P = args91[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_c = v_colOf({v_it});
            V v_halo = (v_P[L"red"_k] ? v_sc[L"accent"_k] : (v_isDarkBg({v_env}) ? v_mixC({v_c, v_sc[L"bg"_k], V(0.5)}) : v_mixC({v_c, v_sc[L"bg"_k], V(0.3)})));
            V v_sz = v_it[L"size"_k];
            V v_single = ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(4)) : t;})(V(v_layOf({v_it})[L"N"_k] == V(1)));
            if(([&](V t)->V{return bool(t) ? V(!v_single) : t;})(V(!v_it[L"shadow"_k]))){
                (v_it.at(L"shadow"_k) = record({{L"color"_k, root[L"rgba"_k]({(v_isHex({v_halo}) ? v_halo : L"#000000"_v), V(0.8)})}, {L"blur"_k, (v_sz * V(0.07))}, {L"dx"_k, V(0)}, {L"dy"_k, (v_sz * V(0.02))}}));
            }
            V v_cs = v_cseed({v_env});
            V v_rate = ([&](V t)->V{return bool(t) ? t : V(0.35);})(v_P[L"drips"_k]);
            v_addPost({v_it, formula([=](Arguments args92) mutable -> V {
                V v_en = args92[0];
                V v_i = args92[1];
                if(V(v_en[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_cut = v_en[L"cut"_k];
                V v_d0 = (v_cut[L"inDur"_k] * V(1.1));
                V v_grow = root[L"clamp"_k]({((v_en[L"lt"_k] - v_d0) / maximum({V(0.8), (v_cut[L"dur"_k] * V(0.7))}))});
                if(V(v_grow <= V(0))){
                    return V{};
                }
                V v_a = (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * (V(1) - v_en[L"pOut"_k]));
                if(V(v_a < V(0.05))){
                    return V{};
                }
                V v_dc = (v_P[L"red"_k] ? v_sc[L"accent"_k] : v_c);
                v_inItem({v_en, v_i, formula([=](Arguments ) mutable -> V {
                    V sourceentry94 = v_glyphList({v_i});
                    for(V entry94 : sourceentry94.each()){
                        verifyBudget();
                        V v_q = entry94;
                        V v_k = root[L"h"_k]({v_cs, v_q[L"g"_k][L"i"_k], round(v_i[L"x"_k]), V(141)});
                        if(([&](V t)->V{return bool(t) ? t : root[L"isPunct"_k]({v_q[L"g"_k][L"ch"_k]});})(V(root[L"r"_k]({v_k, V(1)}) > v_rate))){
                            continue;
                        }
                        V v_x = (v_q[L"x"_k] + ((root[L"rs"_k]({v_k, V(2)}) * v_q[L"w"_k]) * V(0.25)));
                        V v_y = (v_q[L"y"_k] + (v_q[L"h"_k] * V(0.36)));
                        V v_L = ((v_sz * (V(0.2) + (V(0.9) * root[L"r"_k]({v_k, V(3)})))) * v_E[L"outCubic"_k]({v_grow}));
                        V v_lw = maximum({V(1), (v_sz * (V(0.018) + (V(0.02) * root[L"r"_k]({v_k, V(4)}))))});
                        v_en.invoke(L"line"_k, {list({list({v_x, v_y}), list({(v_x + ((root[L"rs"_k]({v_k, V(5)}) * v_sz) * V(0.02))), (v_y + v_L)})}), v_dc, v_lw, ((v_a * v_q[L"a"_k]) * V(0.9)), V(false)});
                        v_en.invoke(L"circle"_k, {(v_x + ((root[L"rs"_k]({v_k, V(5)}) * v_sz) * V(0.02))), (v_y + v_L), (v_lw * V(0.9)), v_dc, V(nullptr), V(0), ((v_a * v_q[L"a"_k]) * V(0.9)), V(false)});
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"hrEroded"_v, record({
        {L"name"_k, L"風化"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"editorial"_v, L"graphic"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"halftone"_v},
        {L"plan"_k, formula([=](Arguments args95) mutable -> V {
            V v_rng = args95[0];
            return record({{L"dens"_k, v_rng.invoke(L"range"_k, {V(0.7), V(1.2)})}, {L"scr"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"apply"_k, formula([=](Arguments args96) mutable -> V {
            V v_env = args96[0];
            V v_it = args96[1];
            V v_P = args96[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_sz = v_it[L"size"_k];
            V v_dens = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dens"_k]);
            v_addPost({v_it, formula([=](Arguments args97) mutable -> V {
                V v_en = args97[0];
                V v_i = args97[1];
                if(([&](V t)->V{return bool(t) ? t : V(([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) < V(0.3));})(V(v_en[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                v_inItem({v_en, v_i, formula([=](Arguments ) mutable -> V {
                    V v_budget = V(420);
                    V sourceentry99 = v_glyphList({v_i});
                    for(V entry99 : sourceentry99.each()){
                        verifyBudget();
                        V v_q = entry99;
                        if(V(v_q[L"a"_k] < V(0.3))){
                            continue;
                        }
                        V v_k = root[L"h"_k]({v_cs, v_q[L"g"_k][L"i"_k], V(151)});
                        V v_n = round(((V(16) + (root[L"r"_k]({v_k, V(1)}) * V(14))) * v_dens));
                        for(V v_j = V(0); ([&](V t)->V{return bool(t) ? V((v_budget--) > V(0)) : t;})(V(v_j < v_n)); (v_j++)){
                            verifyBudget();
                            V v_r = (v_sz * (V(0.01) + (V(0.045) * V(std::pow((root[L"r"_k]({v_k, v_j, V(2)})).number(), (V(2)).number())))));
                            v_en.invoke(L"circle"_k, {(v_q[L"x"_k] + ((root[L"rs"_k]({v_k, v_j, V(3)}) * v_q[L"w"_k]) * V(0.45))), (v_q[L"y"_k] + ((root[L"rs"_k]({v_k, v_j, V(4)}) * v_q[L"h"_k]) * V(0.45))), v_r, v_bg, V(nullptr), V(0), V(1), V(false)});
                        }
                        if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_k, V(5)}) < V(0.45)) : t;})(v_P[L"scr"_k])){
                            V v_a = (root[L"r"_k]({v_k, V(6)}) * V(3.141592653589793));
                            V v_L = (v_q[L"w"_k] * V(0.6));
                            v_en.invoke(L"line"_k, {list({list({(v_q[L"x"_k] - ((V(std::cos((v_a).number())) * v_L) / V(2))), (v_q[L"y"_k] - ((V(std::sin((v_a).number())) * v_L) / V(2)))}), list({(v_q[L"x"_k] + ((V(std::cos((v_a).number())) * v_L) / V(2))), (v_q[L"y"_k] + ((V(std::sin((v_a).number())) * v_L) / V(2)))})}), v_bg, maximum({V(1.5), (v_sz * V(0.022))}), V(1), V(false)});
                        }
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"hrRedact"_v, record({
        {L"name"_k, L"黒塗り"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"editorial"_v, L"graphic"_v})})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"boxed"_v},
        {L"plan"_k, formula([=](Arguments args100) mutable -> V {
            V v_rng = args100[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {V(0.25), V(0.5)})}, {L"frac"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.6)})}, {L"from"_k, v_rng.invoke(L"range"_k, {V(0), V(1)})}});
        })},
        {L"apply"_k, formula([=](Arguments args101) mutable -> V {
            V v_env = args101[0];
            V v_it = args101[1];
            V v_P = args101[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_lay = v_layOf({v_it});
            V v_N = v_lay[L"N"_k];
            V v_cs = v_cseed({v_env});
            V v_ord = v_orderOf({v_env, v_it});
            if(([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_N == V(1)))){
                V v_o = v_ord({V(0), V(1)});
                V v_a = (v_P[L"from"_k] * (V(1) - v_P[L"frac"_k]));
                if(([&](V t)->V{return bool(t) ? t : V(v_o > (v_a + v_P[L"frac"_k]));})(V(v_o < v_a))){
                    return V{};
                }
            }
            V v_c = v_colOf({v_it});
            V v_sc = v_env[L"sc"_k];
            v_addPost({v_it, formula([=](Arguments args102) mutable -> V {
                V v_en = args102[0];
                V v_i = args102[1];
                if(V(v_en[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_cut = v_en[L"cut"_k];
                V v_t0 = (v_cut[L"inDur"_k] + (((v_cut[L"dur"_k] - v_cut[L"inDur"_k]) - v_cut[L"outDur"_k]) * v_P[L"at"_k]));
                V v_k = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_en[L"lt"_k] - v_t0) / V(0.35))})});
                V v_gl = v_glyphList({v_i});
                if(V(!v_gl[L"length"_k])){
                    return V{};
                }
                V v_s0 = V(0);
                V v_s1 = (v_gl[L"length"_k] - V(1));
                if(V(v_gl[L"length"_k] > V(2))){
                    V v_m = maximum({V(1), round((v_gl[L"length"_k] * v_P[L"frac"_k]))});
                    (v_s0 = minimum({(v_gl[L"length"_k] - v_m), V(std::floor(((v_P[L"from"_k] * ((v_gl[L"length"_k] - v_m) + V(1)))).number()))}));
                    (v_s1 = ((v_s0 + v_m) - V(1)));
                }
                V v_x0 = V(1000000000);
                V v_x1 = (-V(1000000000));
                V v_y0 = V(1000000000);
                V v_y1 = (-V(1000000000));
                for(V v_j = v_s0; V(v_j <= v_s1); (v_j++)){
                    verifyBudget();
                    V v_q = v_gl[v_j];
                    (v_x0 = minimum({v_x0, (v_q[L"x"_k] - (v_q[L"w"_k] / V(2)))}));
                    (v_x1 = maximum({v_x1, (v_q[L"x"_k] + (v_q[L"w"_k] / V(2)))}));
                    (v_y0 = minimum({v_y0, (v_q[L"y"_k] - (v_q[L"h"_k] / V(2)))}));
                    (v_y1 = maximum({v_y1, (v_q[L"y"_k] + (v_q[L"h"_k] / V(2)))}));
                }
                V v_pd = (v_i[L"size"_k] * V(0.06));
                V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                v_inItem({v_en, v_i, formula([=](Arguments ) mutable -> V {
                    V v_w = ((v_x1 - v_x0) + (v_pd * V(2)));
                    if(V(v_k < V(1))){
                        v_en.invoke(L"rect"_k, {((v_x0 - v_pd) + (v_w * v_k)), (v_y0 - (v_pd * V(0.5))), (v_w * (V(1) - v_k)), ((v_y1 - v_y0) + v_pd), v_c, v_a, V(false)});
                    }
                    if(V(v_k > V(0))){
                        v_en.invoke(L"line"_k, {list({list({(v_x0 - v_pd), (v_y0 - (v_pd * V(0.5)))}), list({(v_x1 + v_pd), (v_y0 - (v_pd * V(0.5)))}), list({(v_x1 + v_pd), (v_y1 + (v_pd * V(0.5)))}), list({(v_x0 - v_pd), (v_y1 + (v_pd * V(0.5)))}), list({(v_x0 - v_pd), (v_y0 - (v_pd * V(0.5)))})}), v_sc[L"sub"_k], maximum({V(1), (v_i[L"size"_k] * V(0.01))}), ((v_a * V(0.5)) * v_k), V(false)});
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"hrDoubleExp"_v, record({
        {L"name"_k, L"二重露光"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"glitch"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"echoOutline"_v},
        {L"plan"_k, formula([=](Arguments args104) mutable -> V {
            V v_rng = args104[0];
            return record({{L"amp"_k, v_rng.invoke(L"range"_k, {V(0.18), V(0.28)})}, {L"k"_k, v_rng.invoke(L"range"_k, {V(1.03), V(1.08)})}});
        })},
        {L"apply"_k, formula([=](Arguments args105) mutable -> V {
            V v_env = args105[0];
            V v_it = args105[1];
            V v_P = args105[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_sc = v_env[L"sc"_k];
            V v_col = ([&](V t)->V{return bool(t) ? t : v_sc[L"sub"_k];})(list({v_sc[L"sub"_k], v_sc[L"ghostA"_k], v_sc[L"fg"_k]}).invoke(L"find"_k, {formula([&](Arguments args106) mutable -> V {
                V v_c = args106[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) > V(1.3)) : t;})(([&](V t)->V{return bool(t) ? V(v_c != v_it[L"color"_k]) : t;})(v_c));
            })}));
            v_addPre({v_it, formula([=](Arguments args107) mutable -> V {
                V v_en = args107[0];
                V v_i = args107[1];
                if(([&](V t)->V{return bool(t) ? t : V(([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) < V(0.05));})(V(v_en[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_t = v_en[L"ltb"_k];
                V v_sz = v_i[L"size"_k];
                V v_amp = ([&](V t)->V{return bool(t) ? t : V(0.12);})(v_P[L"amp"_k]);
                V v_c = v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + ((root[L"noise1"_k]({(v_t * V(0.6)), (v_cs + V(3))}) * v_sz) * v_amp))}, {L"y"_k, (v_i[L"y"_k] + (((root[L"noise1"_k]({(v_t * V(0.5)), (v_cs + V(4))}) * v_sz) * v_amp) * V(0.7)))}, {L"size"_k, (v_sz * ([&](V t)->V{return bool(t) ? t : V(1.05);})(v_P[L"k"_k]))}, {L"color"_k, v_col}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * V(0.4))}, {L"ghost"_k, V(false)}})});
                root[L"drawItem"_k]({v_en, v_c});
                return {};
            })});
            return {};
        })}
    })});
}
}
