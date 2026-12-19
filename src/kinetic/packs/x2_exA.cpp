// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_exA
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_exA(V root){
    V v_orders=deferred();
    V v_linePos=deferred();
    V v_posAt=deferred();
    V v_pieceSetup=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2exA"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_PI = V(3.141592653589793);
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_X = record();
    V v_oCubic = formula([=](Arguments args1) mutable -> V {
        V v_x = args1[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(3)).number())));
    });
    V v_oQuart = formula([=](Arguments args2) mutable -> V {
        V v_x = args2[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(4)).number())));
    });
    V v_iQuad = formula([=](Arguments args3) mutable -> V {
        V v_x = args3[0];
        (v_x = v_clamp({v_x}));
        return (v_x * v_x);
    });
    V v_iCubic = formula([=](Arguments args4) mutable -> V {
        V v_x = args4[0];
        (v_x = v_clamp({v_x}));
        return ((v_x * v_x) * v_x);
    });
    V v_ioCubic = formula([=](Arguments args5) mutable -> V {
        V v_x = args5[0];
        (v_x = v_clamp({v_x}));
        return (V(v_x < V(0.5)) ? (((V(4) * v_x) * v_x) * v_x) : (V(1) - (V(std::pow(((((-V(2)) * v_x) + V(2))).number(), (V(3)).number())) / V(2))));
    });
    V v_oBack = formula([=](Arguments args6) mutable -> V {
        V v_x = args6[0];
        V v_s = args6[1];
        return v_E[L"outBack"_k]({v_clamp({v_x}), v_s});
    });
    V v_seg = formula([=](Arguments args7) mutable -> V {
        V v_x = args7[0];
        V v_a = args7[1];
        V v_b = args7[2];
        return v_clamp({((v_x - v_a) / (v_b - v_a))});
    });
    V v_stg = formula([=](Arguments args8) mutable -> V {
        V v_p = args8[0];
        V v_k = args8[1];
        V v_spread = args8[2];
        return v_clamp({((v_p - (v_spread * v_k)) / (V(1) - v_spread))});
    });
    V v_isHex = formula([=](Arguments args9) mutable -> V {
        V v_c = args9[0];
        return ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c[L"length"_k] == V(4));})(V(v_c[L"length"_k] == V(7))) : t;})(([&](V t)->V{return bool(t) ? V(v_c[V(0)] == L"#"_v) : t;})(V(kindOf(v_c) == L"string"_v)));
    });
    V v_pick = formula([=](Arguments args10) mutable -> V {
        V v_cs = argsList(args10, 0);
        return ([&](V t)->V{return bool(t) ? t : L"#ffffff"_v;})(v_cs.invoke(L"find"_k, {v_isHex}));
    });
    V v_isBlank = formula([=](Arguments args11) mutable -> V {
        V v_ch = args11[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_layOf = formula([=](Arguments args12) mutable -> V {
        V v_it = args12[0];
        return ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k])[L"lay"_k];
    });
    V v_gpos = formula([=](Arguments args13) mutable -> V {
        V v_g = args13[0];
        V v_it = args13[1];
        return list({((v_g[L"x"_k] + ([&](V t)->V{return bool(t) ? t : V(0);})(v_g[L"vx"_k])) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])), ((v_g[L"y"_k] + ([&](V t)->V{return bool(t) ? t : V(0);})(v_g[L"vy"_k])) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]))});
    });
    V v_glyphs = formula([=](Arguments args14) mutable -> V {
        V v_it = args14[0];
        V v_fn = args14[1];
        v_it[L"charFns"_k].invoke(L"push"_k, {v_fn});
        return {};
    });
    V v_dirOf = formula([=](Arguments args15) mutable -> V {
        V v_it = args15[0];
        V v_salt = args15[1];
        return (V(root[L"r"_k]({(v_it[L"seed"_k] | V(0)), v_salt, V(5)}) < V(0.5)) ? (-V(1)) : V(1));
    });
    V v_cutN = formula([=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        return maximum({V(1), root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k])))})});
    });
    V v_mv = formula([=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_al = args17[1];
        V v_cr = args17[2];
        return (v_it[L"vertical"_k] ? record({{L"dx"_k, (-v_cr)}, {L"dy"_k, v_al}}) : record({{L"dx"_k, v_al}, {L"dy"_k, v_cr}}));
    });
    V v_hotOf = formula([=](Arguments args18) mutable -> V {
        V v_env = args18[0];
        V v_it = args18[1];
        return (V(v_it[L"color"_k] == v_env[L"sc"_k][L"accent"_k]) ? v_pick({v_env[L"sc"_k][L"accent2"_k], v_env[L"sc"_k][L"fg"_k]}) : v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]}));
    });
    V v_noPieces = formula([=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        return ([&](V t)->V{return bool(t) ? t : V((v_it[L"dash"_k]).present());})(([&](V t)->V{return bool(t) ? t : V(!V(!v_it[L"pattern"_k]));})(([&](V t)->V{return bool(t) ? t : V(!V(!v_it[L"gradient"_k]));})(V(v_it[L"fill"_k] == V(false)))));
    });
    V v_motionK = formula([=](Arguments args20) mutable -> V {
        V v_env = args20[0];
        return v_clamp({(V(0.55) + ((([&](V t)->V{return bool(t) ? V((v_env[L"fx"_k][L"motion"_k]).present()) : t;})(v_env[L"fx"_k]) ? v_env[L"fx"_k][L"motion"_k] : V(0.7)) * V(0.65))), V(0.5), V(1.3)});
    });
    bindFormula(v_orders, [=](Arguments args21) mutable -> V {
        V v_env = args21[0];
        V v_it = args21[1];
        V v_lay = v_layOf({v_it});
        V v_N = v_cutN({v_env});
        V v_mi = v_clamp({([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])), V(0), (v_N - V(1))});
        V v_single = ([&](V t)->V{return bool(t) ? V(v_N > V(1)) : t;})(V(v_lay[L"N"_k] == V(1)));
        V v_half = ((v_N - V(1)) / V(2));
        return record({
            {L"single"_k, v_single},
            {L"N"_k, (v_single ? v_N : v_lay[L"N"_k])},
            {L"idx"_k, formula([=](Arguments args22) mutable -> V {
                V v_i = args22[0];
                return (v_single ? v_mi : v_i);
            })},
            {L"ci"_k, formula([=](Arguments args23) mutable -> V {
                V v_g = args23[0];
                return (v_single ? v_mi : v_g[L"ci"_k]);
            })},
            {L"lr"_k, formula([=](Arguments args24) mutable -> V {
                V v_i = args24[0];
                V v_n = args24[1];
                return (v_single ? (v_mi / (v_N - V(1))) : (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : V(0)));
            })},
            {L"ctr"_k, formula([=](Arguments args25) mutable -> V {
                V v_g = args25[0];
                return (v_single ? (V(std::abs(((v_mi - v_half)).number())) / v_half) : (V(v_g[L"n"_k] > V(1)) ? (V(std::abs(((v_g[L"ci"_k] - ((v_g[L"n"_k] - V(1)) / V(2)))).number())) / ((v_g[L"n"_k] - V(1)) / V(2))) : V(0)));
            })},
            {L"side"_k, formula([=](Arguments args26) mutable -> V {
                V v_g = args26[0];
                return (v_single ? sign((v_mi - v_half)) : (V(v_g[L"n"_k] > V(1)) ? sign((v_g[L"ci"_k] - ((v_g[L"n"_k] - V(1)) / V(2)))) : V(0)));
            })}
        });
    });
    bindFormula(v_linePos, [=](Arguments args27) mutable -> V {
        V v_it = args27[0];
        V v_lay = v_layOf({v_it});
        V v_L = list({});
        V sourceentry28 = v_lay;
        for(V entry28 : sourceentry28.each()){
            verifyBudget();
            V v_g = entry28;
            (([&](V t)->V{return bool(t) ? t : (v_L.at(v_g[L"li"_k]) = list({}));})(v_L[v_g[L"li"_k]]).at(v_g[L"ci"_k]) = v_gpos({v_g, v_it}));
        }
        return v_L;
    });
    bindFormula(v_posAt, [=](Arguments args29) mutable -> V {
        V v_row = args29[0];
        V v_f = args29[1];
        V v_n = v_row[L"length"_k];
        if(V(v_n == V(1))){
            return v_row[V(0)];
        }
        V v_a = v_clamp({V(std::floor((v_f).number())), V(0), (v_n - V(2))});
        V v_t = (v_f - v_a);
        V v_A = v_row[v_a];
        V v_B = v_row[(v_a + V(1))];
        return list({(v_A[V(0)] + ((v_B[V(0)] - v_A[V(0)]) * v_t)), (v_A[V(1)] + ((v_B[V(1)] - v_A[V(1)]) * v_t))});
    });
    V v_toItem = formula([=](Arguments args30) mutable -> V {
        V v_it = args30[0];
        V v_X0 = args30[1];
        V v_Y0 = args30[2];
        V v_r = ((-([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k])) * v_DEG);
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        return list({((v_X0 * v_c) - (v_Y0 * v_s)), ((v_X0 * v_s) + (v_Y0 * v_c))});
    });
    (v_X.at(L"xhCentreThin"_k) = record({
        {L"name"_k, L"中央から細る"_v},
        {L"en"_k, L"Centre Thins"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"stretch"_v},
        {L"outDur"_k, formula([=](Arguments args31) mutable -> V {
            V v_dur = args31[0];
            return v_clamp({(v_dur * V(0.4)), V(0.3), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args32) mutable -> V {
            V v_env = args32[0];
            V v_it = args32[1];
            V v_p = args32[2];
            V v_O = v_orders({v_env, v_it});
            v_glyphs({v_it, formula([=](Arguments args33) mutable -> V {
                V v_i = args33[0];
                V v_g = args33[1];
                V v_q = v_stg({v_p, v_O.invoke(L"ctr"_k, {v_g}), V(0.5)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_a = v_ioCubic({v_seg({v_q, V(0), V(0.6)})});
                V v_b = v_iQuad({v_seg({v_q, V(0.5), V(1)})});
                return (v_it[L"vertical"_k] ? record({{L"sy"_k, maximum({V(0.03), v_lerp({V(1), V(0.05), v_a})})}, {L"sx"_k, maximum({V(0.02), (V(1) - v_b)})}}) : record({{L"sx"_k, maximum({V(0.03), v_lerp({V(1), V(0.05), v_a})})}, {L"sy"_k, maximum({V(0.02), (V(1) - v_b)})}}));
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhKanaFirst"_k) = record({
        {L"name"_k, L"かなが先に"_v},
        {L"en"_k, L"Kana First"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args34) mutable -> V {
            V v_dur = args34[0];
            return v_clamp({(v_dur * V(0.46)), V(0.36), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args35) mutable -> V {
            V v_env = args35[0];
            V v_it = args35[1];
            V v_p = args35[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            V v_heavyCh = formula([=](Arguments args36) mutable -> V {
                V v_ch = args36[0];
                return ([&](V t)->V{return bool(t) ? t : regex(L"[A-Z0-9]", L"").invoke(L"test"_k, {v_ch});})(root[L"isKanji"_k]({v_ch}));
            });
            V v_all = flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : v_it[L"text"_k];})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k]))))}).invoke(L"filter"_k, {formula([&](Arguments args37) mutable -> V {
                V v_c = args37[0];
                return ([&](V t)->V{return bool(t) ? V(v_c != L"\n"_v) : t;})(V(!v_isBlank({v_c})));
            })});
            V v_nh = v_all.invoke(L"filter"_k, {v_heavyCh})[L"length"_k];
            V v_natural = ([&](V t)->V{return bool(t) ? V(v_nh < v_all[L"length"_k]) : t;})(V(v_nh > V(0)));
            v_glyphs({v_it, formula([=](Arguments args38) mutable -> V {
                V v_i = args38[0];
                V v_g = args38[1];
                V v_n = args38[2];
                V v_heavy = (v_natural ? v_heavyCh({v_g[L"ch"_k]}) : V((v_O.invoke(L"idx"_k, {v_i}) % V(3)) == V(1)));
                if(V(!v_heavy)){
                    V v_q = v_stg({v_seg({v_p, V(0), V(0.55)}), v_O.invoke(L"lr"_k, {v_i, v_n}), V(0.45)});
                    if(V(v_q <= V(0))){
                        return V(nullptr);
                    }
                    if(V(v_q >= V(1))){
                        return v_HIDE;
                    }
                    return record({{L"dy"_k, ((v_iQuad({v_q}) * v_size) * V(0.3))}, {L"s"_k, (V(1) - (V(0.2) * v_q))}, {L"a"_k, (V(1) - v_iQuad({v_q}))}});
                }
                V v_q = v_stg({v_seg({v_p, V(0.5), V(1)}), v_O.invoke(L"lr"_k, {v_i, v_n}), V(0.4)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_up = (V(std::sin((((v_seg({v_q, V(0), V(0.35)}) * v_PI) / V(2))).number())) * V(0.16));
                V v_dn = v_iCubic({v_seg({v_q, V(0.3), V(1)})});
                return record({{L"s"_k, maximum({V(0.01), ((V(1) + v_up) * (V(1) - v_dn))})}, {L"a"_k, (V(1) - v_iCubic({v_seg({v_q, V(0.6), V(1)})}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhCombOut"_k) = record({
        {L"name"_k, L"櫛抜け"_v},
        {L"en"_k, L"Comb Apart"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"slice"_v},
        {L"outDur"_k, formula([=](Arguments args39) mutable -> V {
            V v_dur = args39[0];
            return v_clamp({(v_dur * V(0.42)), V(0.32), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args40) mutable -> V {
            V v_env = args40[0];
            V v_it = args40[1];
            V v_p = args40[2];
            V v_O = v_orders({v_env, v_it});
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_glyphs({v_it, formula([=](Arguments args41) mutable -> V {
                V v_i = args41[0];
                V v_g = args41[1];
                V v_n = args41[2];
                V v_odd = V((v_O.invoke(L"ci"_k, {v_g}) % V(2)) == V(1));
                V v_q = v_stg({(v_odd ? v_seg({v_p, V(0.38), V(1)}) : v_seg({v_p, V(0), V(0.62)})), v_O.invoke(L"lr"_k, {v_i, v_n}), V(0.3)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_d = (v_ioCubic({v_q}) * V(1.3));
                V v_sg = (v_odd ? V(1) : (-V(1)));
                if(([&](V t)->V{return bool(t) ? V(!v_g[L"r90"_k]) : t;})(v_it[L"vertical"_k])){
                    return record({{L"dx"_k, ((((-v_sg) * v_d) * v_g[L"w"_k]) * v_isx)}, {L"clipX"_k, (V(v_sg > V(0)) ? list({((-V(0.65)) + v_d), V(0.65)}) : list({(-V(0.65)), (V(0.65) - v_d)}))}});
                }
                if(v_g[L"r90"_k]){
                    return record({{L"dx"_k, ((((-v_sg) * v_d) * v_g[L"w"_k]) * v_isx)}, {L"a"_k, (V(1) - v_iQuad({v_q}))}});
                }
                return record({{L"dy"_k, (((v_sg * v_d) * v_g[L"h"_k]) * v_isy)}, {L"clipY"_k, (V(v_sg > V(0)) ? list({(-V(0.65)), (V(0.65) - v_d)}) : list({((-V(0.65)) + v_d), V(0.65)}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhEndsOut"_k) = record({
        {L"name"_k, L"両端から抜ける"_v},
        {L"en"_k, L"Ends Leave First"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"outDur"_k, formula([=](Arguments args42) mutable -> V {
            V v_dur = args42[0];
            return v_clamp({(v_dur * V(0.42)), V(0.32), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args43) mutable -> V {
            V v_env = args43[0];
            V v_it = args43[1];
            V v_p = args43[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            V v_mk = v_motionK({v_env});
            v_glyphs({v_it, formula([=](Arguments args44) mutable -> V {
                V v_i = args44[0];
                V v_g = args44[1];
                V v_q = v_stg({v_p, (V(1) - v_O.invoke(L"ctr"_k, {v_g})), V(0.62)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_sd = v_O.invoke(L"side"_k, {v_g});
                if(V(!v_sd)){
                    return record({{L"s"_k, maximum({V(0.01), ((V(1) + (V(std::sin(((v_seg({v_q, V(0), V(0.4)}) * v_PI)).number())) * V(0.12))) - v_iCubic({v_seg({v_q, V(0.3), V(1)})}))})}, {L"a"_k, (V(1) - v_iCubic({v_q}))}});
                }
                V v_e = v_iCubic({v_q});
                V v_o = v_mv({v_it, ((((v_sd * v_e) * v_size) * V(2.6)) * v_mk), V(0)});
                V v_st = (V(1) + (v_e * V(1.3)));
                (v_o.at(L"a"_k) = (V(1) - v_iQuad({v_seg({v_q, V(0.35), V(1)})})));
                if(v_it[L"vertical"_k]){
                    (v_o.at(L"sy"_k) = v_st);
                }else{
                    (v_o.at(L"sx"_k) = v_st);
                }
                return v_o;
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhRollCall"_k) = record({
        {L"name"_k, L"指名されて消える"_v},
        {L"en"_k, L"Roll Call"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"cut"_v},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, formula([=](Arguments args45) mutable -> V {
            V v_dur = args45[0];
            V v_n = args45[1];
            return v_clamp({(v_dur * V(0.44)), V(0.34), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args46) mutable -> V {
            V v_env = args46[0];
            V v_it = args46[1];
            V v_p = args46[2];
            V v_O = v_orders({v_env, v_it});
            V v_seed = (v_O[L"single"_k] ? (v_env[L"cut"_k][L"seed"_k] | V(0)) : (v_it[L"seed"_k] | V(0)));
            V v_hot = v_hotOf({v_env, v_it});
            V v_N = maximum({V(1), v_O[L"N"_k]});
            V v_rank = formula([=](Arguments args47) mutable -> V {
                V v_k = args47[0];
                V v_r = V(0);
                V v_v = root[L"r"_k]({v_seed, v_k, V(71)});
                for(V v_j = V(0); V(v_j < v_N); (v_j++)){
                    verifyBudget();
                    if(V(root[L"r"_k]({v_seed, v_j, V(71)}) < v_v)){
                        (v_r++);
                    }
                }
                return (V(v_N > V(1)) ? (v_r / (v_N - V(1))) : V(0));
            });
            v_glyphs({v_it, formula([=](Arguments args48) mutable -> V {
                V v_i = args48[0];
                V v_q = v_stg({v_p, v_rank({v_O.invoke(L"idx"_k, {v_i})}), V(0.72)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_up = v_oBack({v_seg({v_q, V(0), V(0.45)}), V(2.4)});
                V v_dn = v_iCubic({v_seg({v_q, V(0.55), V(1)})});
                return record({{L"s"_k, (V(1) + (v_up * V(0.24)))}, {L"sy"_k, maximum({V(0.02), (V(1) - v_dn)})}, {L"color"_k, v_hot}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhCeiling"_k) = record({
        {L"name"_k, L"天井に貼り付く"_v},
        {L"en"_k, L"Stick To Ceiling"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args49) mutable -> V {
            V v_dur = args49[0];
            return v_clamp({(v_dur * V(0.48)), V(0.4), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_it = args50[1];
            V v_p = args50[2];
            V v_O = v_orders({v_env, v_it});
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
            V v_cr = V(std::cos((v_r).number()));
            V v_sr = V(std::sin((v_r).number()));
            v_glyphs({v_it, formula([=](Arguments args51) mutable -> V {
                V v_i = args51[0];
                V v_g = args51[1];
                V v_n = args51[2];
                V v_q = v_stg({v_p, v_O.invoke(L"lr"_k, {v_i, v_n}), V(0.5)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V item52 = v_gpos({v_g, v_it});
                V v_gx = item52[0u];
                V v_gy = item52[1u];
                V v_gh = (v_g[L"h"_k] * v_isy);
                V v_Y = ((v_it[L"y"_k] + (v_gx * v_sr)) + (v_gy * v_cr));
                V v_flat = V(0.2);
                V v_rise = maximum({V(0), ((v_Y - ((v_gh * v_flat) * V(0.5))) - V(2))});
                V v_sq = v_seg({v_q, V(0), V(0.14)});
                V v_fl = v_iQuad({v_seg({v_q, V(0.14), V(0.4)})});
                V v_hit = v_seg({v_q, V(0.4), V(0.52)});
                V v_out = v_iQuad({v_seg({v_q, V(0.62), V(1)})});
                V v_sy;
                V v_sx;
                if(V(v_q < V(0.14))){
                    (v_sy = (V(1) - (V(0.22) * V(std::sin((((v_sq * v_PI) / V(2))).number())))));
                    (v_sx = (V(1) + (V(0.1) * v_sq)));
                }else{
                    if(V(v_q < V(0.4))){
                        (v_sy = v_lerp({V(0.78), V(1.5), v_oCubic({v_seg({v_q, V(0.14), V(0.24)})})}));
                        (v_sx = V(0.86));
                    }else{
                        (v_sy = (v_lerp({V(1.5), v_flat, v_oCubic({(v_hit * V(2.5))})}) + (V(std::sin(((v_hit * v_PI)).number())) * V(0.06))));
                        (v_sx = v_lerp({V(0.86), V(1.4), v_oBack({v_hit, V(2)})}));
                    }
                }
                V v_d = ((V(v_q < V(0.14)) ? (((V(1) - v_sy) * v_gh) * V(0.5)) : ((-v_rise) * v_fl)) - ((v_out * v_gh) * V(0.45)));
                V item53 = v_toItem({v_it, V(0), v_d});
                V v_dx = item53[0u];
                V v_dy = item53[1u];
                return record({{L"dx"_k, v_dx}, {L"dy"_k, v_dy}, {L"sx"_k, v_sx}, {L"sy"_k, v_sy}, {L"a"_k, (V(1) - v_iCubic({v_seg({v_q, V(0.7), V(1)})}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhFlick"_k) = record({
        {L"name"_k, L"指で弾く"_v},
        {L"en"_k, L"Flicked Away"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"scatter"_v},
        {L"outDur"_k, formula([=](Arguments args54) mutable -> V {
            V v_dur = args54[0];
            return v_clamp({(v_dur * V(0.44)), V(0.34), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V v_it = args55[1];
            V v_p = args55[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_it, V(81)});
            V v_mk = v_motionK({v_env});
            V v_dist = ((maximum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.42)) * v_mk);
            V v_seed = (v_it[L"seed"_k] | V(0));
            v_glyphs({v_it, formula([=](Arguments args56) mutable -> V {
                V v_i = args56[0];
                V v_g = args56[1];
                V v_n = args56[2];
                V v_k = (V(v_dir > V(0)) ? (V(1) - v_O.invoke(L"lr"_k, {v_i, v_n})) : v_O.invoke(L"lr"_k, {v_i, v_n}));
                V v_q = v_stg({v_p, v_k, V(0.6)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                if(V(v_q < V(0.2))){
                    V v_a = V(std::sin((((v_seg({v_q, V(0), V(0.2)}) * v_PI) / V(2))).number()));
                    return record({{L"dx"_k, ((((-v_dir) * v_a) * v_size) * V(0.07))}, {L"rot"_k, (((-v_dir) * v_a) * V(9))}, {L"sx"_k, (V(1) - (v_a * V(0.08)))}});
                }
                V v_u = v_seg({v_q, V(0.2), V(1)});
                V v_e = v_oQuart({v_u});
                V v_lift = (V(0.6) + (root[L"r"_k]({v_seed, v_i, V(82)}) * V(0.9)));
                return record({{L"dx"_k, (v_dir * ((v_e * v_dist) - ((((V(1) - v_u) * v_size) * V(0.07)) * (V(v_u < V(0.1)) ? V(1) : V(0)))))}, {L"dy"_k, (((((-v_lift) * v_u) + ((V(0.9) * v_u) * v_u)) * v_size) * V(1.6))}, {L"rot"_k, (v_dir * ((v_e * V(620)) - (V(9) * (V(1) - v_u))))}, {L"s"_k, (V(1) - (V(0.72) * v_e))}, {L"a"_k, (V(1) - v_iQuad({v_seg({v_u, V(0.45), V(1)})}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhHopFar"_k) = record({
        {L"name"_k, L"遠くへ跳ねる"_v},
        {L"en"_k, L"Hop Into Distance"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args57) mutable -> V {
            V v_dur = args57[0];
            return v_clamp({(v_dur * V(0.5)), V(0.42), V(1.05)});
        })},
        {L"apply"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_it = args58[1];
            V v_p = args58[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_S = list({V(1), V(0.6), V(0.3), V(0.04)});
            v_glyphs({v_it, formula([=](Arguments args59) mutable -> V {
                V v_i = args59[0];
                V v_g = args59[1];
                V v_n = args59[2];
                V v_q = v_stg({v_p, v_O.invoke(L"lr"_k, {v_i, v_n}), V(0.3)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_h = minimum({V(2), V(std::floor(((v_q * V(3))).number()))});
                V v_f = ((v_q * V(3)) - v_h);
                V v_s = v_lerp({v_S[v_h], v_S[(v_h + V(1))], v_ioCubic({v_f})});
                V item60 = v_gpos({v_g, v_it});
                V v_gx = item60[0u];
                V v_gy = item60[1u];
                V v_far = (V(1) - v_s);
                V v_land = (maximum({V(0), (V(1) - (v_f / V(0.14)))}) + maximum({V(0), ((v_f - V(0.86)) / V(0.14))}));
                V v_sy = ((V(1) + (V(std::sin(((v_f * v_PI)).number())) * V(0.16))) - (v_land * V(0.2)));
                return record({{L"s"_k, v_s}, {L"sy"_k, v_sy}, {L"sx"_k, (V(1) + (v_land * V(0.12)))}, {L"dx"_k, (((-v_gx) * v_far) * V(0.32))}, {L"dy"_k, ((((((-v_gy) * v_far) * V(0.32)) - (((V(std::sin(((v_f * v_PI)).number())) * v_size) * v_S[v_h]) * V(0.85))) - ((v_far * v_size) * V(0.18))) + (((((V(1) - v_sy) * v_g[L"h"_k]) * v_isy) * v_s) * V(0.5)))}, {L"a"_k, (V(v_h < V(2)) ? V(1) : (V(1) - v_iQuad({v_seg({v_f, V(0.3), V(1)})})))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhConveyor"_k) = record({
        {L"name"_k, L"コンベア送り"_v},
        {L"en"_k, L"Conveyor"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args61) mutable -> V {
            V v_dur = args61[0];
            return v_clamp({(v_dur * V(0.5)), V(0.42), V(1.05)});
        })},
        {L"apply"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_it = args62[1];
            V v_p = args62[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            V v_L = v_linePos({v_it});
            V v_per = maximum({V(1), V(std::ceil(((v_O[L"N"_k] / V(7))).number()))});
            V v_steps = (V(std::ceil(((v_O[L"N"_k] / v_per)).number())) + V(1.4));
            V v_x = (v_p * v_steps);
            V v_k = V(std::floor((v_x).number()));
            V v_f = (v_x - v_k);
            V v_s = ((v_k + v_oCubic({v_seg({v_f, V(0), V(0.55)})})) * v_per);
            V v_drop = formula([=](Arguments args63) mutable -> V {
                V v_t = args63[0];
                V v_ax = args63[1];
                V v_ay = args63[2];
                V v_u = (v_t / v_per);
                V v_v = (v_it[L"vertical"_k] ? list({((minimum({V(1.1), (v_u * V(1.6))}) * v_size) * V(0.95)), ((((-minimum({v_u, V(0.5)})) * v_size) * V(0.5)) + (((v_u * v_u) * v_size) * V(2.4)))}) : list({(((-v_u) * v_size) * V(0.5)), (((v_u * v_u) * v_size) * V(2.4))}));
                return record({{L"dx"_k, (v_ax + v_v[V(0)])}, {L"dy"_k, (v_ay + v_v[V(1)])}, {L"rot"_k, (((v_it[L"vertical"_k] ? V(1) : (-V(1))) * minimum({V(1.4), v_u})) * V(80))}, {L"a"_k, (V(1) - v_iQuad({v_seg({v_u, V(0.35), V(1.3)})}))}});
            });
            v_glyphs({v_it, formula([=](Arguments args64) mutable -> V {
                V v_i = args64[0];
                V v_g = args64[1];
                if(v_O[L"single"_k]){
                    V v_t = (v_s - v_O.invoke(L"idx"_k, {v_i}));
                    if(V(v_t <= V(0))){
                        return (([&](V t)->V{return bool(t) ? V(v_k > V(0)) : t;})(V(v_f < V(0.55))) ? record({{L"dx"_k, (((-V(std::sin(((v_seg({v_f, V(0), V(0.55)}) * v_PI)).number()))) * v_size) * V(0.05))}}) : V(nullptr));
                    }
                    return (V(v_t >= (v_per * V(1.3))) ? v_HIDE : v_drop({v_t, V(0), V(0)}));
                }
                V v_row = v_L[v_g[L"li"_k]];
                V item65 = v_row[v_g[L"ci"_k]];
                V v_gx = item65[0u];
                V v_gy = item65[1u];
                V v_t = (v_s - v_g[L"ci"_k]);
                if(V(v_t <= V(0))){
                    V v_q = v_posAt({v_row, v_s});
                    return record({{L"dx"_k, (v_row[V(0)][V(0)] - v_q[V(0)])}, {L"dy"_k, (v_row[V(0)][V(1)] - v_q[V(1)])}});
                }
                if(V(v_t >= (v_per * V(1.3)))){
                    return v_HIDE;
                }
                return v_drop({v_t, (v_row[V(0)][V(0)] - v_gx), (v_row[V(0)][V(1)] - v_gy)});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhGather"_k) = record({
        {L"name"_k, L"カード集め"_v},
        {L"en"_k, L"Gather The Cards"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args66) mutable -> V {
            V v_dur = args66[0];
            return v_clamp({(v_dur * V(0.48)), V(0.4), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args67) mutable -> V {
            V v_env = args67[0];
            V v_it = args67[1];
            V v_p = args67[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            V v_L = v_linePos({v_it});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_fl = v_iCubic({v_seg({v_p, V(0.72), V(1)})});
            v_glyphs({v_it, formula([=](Arguments args68) mutable -> V {
                V v_i = args68[0];
                V v_g = args68[1];
                V v_n = args68[2];
                if(V(v_p >= V(1))){
                    return v_HIDE;
                }
                V v_flip = record({{L"sx"_k, maximum({V(0.02), (V(1) - v_fl)})}, {L"a"_k, (V(1) - v_iCubic({v_seg({v_p, V(0.86), V(1)})}))}});
                if(v_O[L"single"_k]){
                    V v_q = v_stg({v_p, v_O.invoke(L"lr"_k, {v_i, v_n}), V(0.6)});
                    return (V(v_q <= V(0)) ? V(nullptr) : (V(v_q >= V(1)) ? v_HIDE : record({{L"sx"_k, maximum({V(0.02), (V(1) - v_iCubic({v_q}))})}, {L"rot"_k, (v_q * V(14))}})));
                }
                V v_row = v_L[v_g[L"li"_k]];
                V item69 = v_row[v_g[L"ci"_k]];
                V v_gx = item69[0u];
                V v_gy = item69[1u];
                V v_k = (V(v_g[L"n"_k] > V(1)) ? (v_g[L"ci"_k] / (v_g[L"n"_k] - V(1))) : V(0));
                V v_q = (V(v_g[L"ci"_k] == V(0)) ? V(0) : v_stg({v_seg({v_p, V(0), V(0.72)}), v_k, V(0.62)}));
                if(([&](V t)->V{return bool(t) ? V(v_fl <= V(0)) : t;})(V(v_q <= V(0)))){
                    return V(nullptr);
                }
                V v_e = v_ioCubic({v_q});
                V v_arc = ((V(std::sin(((v_e * v_PI)).number())) * v_size) * V(0.22));
                V v_tx = ((v_row[V(0)][V(0)] + ((root[L"rs"_k]({v_seed, v_i, V(91)}) * v_size) * V(0.05))) - v_gx);
                V v_ty = ((v_row[V(0)][V(1)] + ((root[L"rs"_k]({v_seed, v_i, V(92)}) * v_size) * V(0.05))) - v_gy);
                V v_o = v_mv({v_it, V(0), (-v_arc)});
                return record({{L"dx"_k, ((v_tx * v_e) + v_o[L"dx"_k])}, {L"dy"_k, (((v_ty * v_e) + v_o[L"dy"_k]) - ((v_fl * v_size) * V(0.25)))}, {L"rot"_k, ((root[L"rs"_k]({v_seed, v_i, V(93)}) * V(9)) * v_e)}, {L"sx"_k, v_flip[L"sx"_k]}, {L"a"_k, v_flip[L"a"_k]}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhStairs"_k) = record({
        {L"name"_k, L"階段落ち"_v},
        {L"en"_k, L"Down The Stairs"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args70) mutable -> V {
            V v_dur = args70[0];
            return v_clamp({(v_dur * V(0.48)), V(0.4), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args71) mutable -> V {
            V v_env = args71[0];
            V v_it = args71[1];
            V v_p = args71[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            V v_mk = v_motionK({v_env});
            V v_nn = maximum({V(2), v_O[L"N"_k]});
            V v_stepH = minimum({(v_size * V(0.24)), ((v_size * V(2.2)) / v_nn)});
            V v_x = (v_seg({v_p, V(0), V(0.42)}) * (v_nn - V(1)));
            V v_fk = V(std::floor((v_x).number()));
            V v_m = (v_fk + v_oBack({v_seg({(v_x - v_fk), V(0), V(0.7)}), V(2.2)}));
            v_glyphs({v_it, formula([=](Arguments args72) mutable -> V {
                V v_i = args72[0];
                V v_g = args72[1];
                V v_n = args72[2];
                V v_ci = (v_O[L"single"_k] ? v_O.invoke(L"idx"_k, {v_i}) : (V(v_n > V(1)) ? (v_O.invoke(L"lr"_k, {v_i, v_n}) * (v_nn - V(1))) : V(0)));
                V v_down = (v_stepH * minimum({v_ci, v_m}));
                V v_q = v_stg({v_seg({v_p, V(0.36), V(1)}), (V(1) - (v_ci / (v_nn - V(1)))), V(0.4)});
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                if(([&](V t)->V{return bool(t) ? V(v_q <= V(0)) : t;})(V(v_down <= V(0)))){
                    return V(nullptr);
                }
                V v_e = (((v_iQuad({v_q}) * v_size) * V(4.2)) * v_mk);
                V v_o = (v_it[L"vertical"_k] ? record({{L"dx"_k, ((-v_down) - (v_e * V(0.5)))}, {L"dy"_k, v_e}}) : record({{L"dx"_k, v_e}, {L"dy"_k, (v_down + (v_e * V(0.5)))}}));
                (v_o.at(L"rot"_k) = (V(v_q > V(0)) ? (minimum({V(1), (v_q * V(4))}) * (v_it[L"vertical"_k] ? (-V(10)) : V(10))) : V(0)));
                (v_o.at(L"a"_k) = (V(1) - v_iQuad({v_seg({v_q, V(0.4), V(1)})})));
                return v_o;
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhEatAlong"_k) = record({
        {L"name"_k, L"隣を呑み込む"_v},
        {L"en"_k, L"Swallow Along"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args73) mutable -> V {
            V v_dur = args73[0];
            return v_clamp({(v_dur * V(0.48)), V(0.4), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args74) mutable -> V {
            V v_env = args74[0];
            V v_it = args74[1];
            V v_p = args74[2];
            V v_O = v_orders({v_env, v_it});
            V v_L = v_linePos({v_it});
            V v_gulp = formula([=](Arguments args75) mutable -> V {
                V v_q = args75[0];
                return record({{L"s"_k, maximum({V(0.01), ((V(1) + (V(std::sin((((v_seg({v_q, V(0), V(0.45)}) * v_PI) / V(2))).number())) * V(0.3))) * (V(1) - v_iCubic({v_seg({v_q, V(0.35), V(1)})})))})}});
            });
            v_glyphs({v_it, formula([=](Arguments args76) mutable -> V {
                V v_i = args76[0];
                V v_g = args76[1];
                V v_n = args76[2];
                if(v_O[L"single"_k]){
                    V v_q = v_stg({v_p, v_O.invoke(L"lr"_k, {v_i, v_n}), V(0.6)});
                    return (V(v_q <= V(0)) ? V(nullptr) : (V(v_q >= V(1)) ? v_HIDE : v_gulp({v_q})));
                }
                V v_row = v_L[v_g[L"li"_k]];
                V v_nn = v_g[L"n"_k];
                V v_f = (v_seg({v_p, V(0), V(0.78)}) * (v_nn - V(1)));
                V v_bulge = (V(v_g[L"ci"_k] > V(0)) ? (V(std::sin(((v_seg({(v_f - (v_g[L"ci"_k] - V(1))), V(0.35), V(1.25)}) * v_PI)).number())) * V(0.26)) : V(0));
                if(V(v_g[L"ci"_k] == (v_nn - V(1)))){
                    V v_q = v_seg({v_p, V(0.74), V(1)});
                    if(V(v_q >= V(1))){
                        return v_HIDE;
                    }
                    V v_grow = (V(v_nn > V(1)) ? (v_seg({(v_f / (v_nn - V(1))), V(0), V(1)}) * V(0.14)) : V(0));
                    if(V(v_q <= V(0))){
                        return (([&](V t)->V{return bool(t) ? t : v_grow;})(v_bulge) ? record({{L"s"_k, ((V(1) + v_bulge) + v_grow)}}) : V(nullptr));
                    }
                    V v_o = v_gulp({v_q});
                    (v_o.at(L"s"_k) *= (V(1) + v_grow));
                    return v_o;
                }
                V v_t = (v_f - v_g[L"ci"_k]);
                if(V(v_t >= V(1))){
                    return v_HIDE;
                }
                if(V(v_t <= V(0))){
                    return (v_bulge ? record({{L"s"_k, (V(1) + v_bulge)}}) : V(nullptr));
                }
                V v_e = v_iQuad({v_t});
                V item77 = v_row[v_g[L"ci"_k]];
                V v_gx = item77[0u];
                V v_gy = item77[1u];
                V v_T = v_row[(v_g[L"ci"_k] + V(1))];
                return record({{L"dx"_k, ((v_T[V(0)] - v_gx) * v_e)}, {L"dy"_k, ((v_T[V(1)] - v_gy) * v_e)}, {L"s"_k, ((V(1) + v_bulge) * (V(1) - (V(0.6) * v_e)))}, {L"a"_k, (V(1) - v_iCubic({v_t}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhShuffle"_k) = record({
        {L"name"_k, L"席替え"_v},
        {L"en"_k, L"Trade Places"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"scatter"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args78) mutable -> V {
            V v_dur = args78[0];
            return v_clamp({(v_dur * V(0.48)), V(0.4), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args79) mutable -> V {
            V v_env = args79[0];
            V v_it = args79[1];
            V v_p = args79[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            V v_L = v_linePos({v_it});
            V v_e1 = v_ioCubic({v_seg({v_p, V(0), V(0.42)})});
            V v_e2 = v_ioCubic({v_seg({v_p, V(0.4), V(0.8)})});
            V v_end = v_iCubic({v_seg({v_p, V(0.62), V(1)})});
            v_glyphs({v_it, formula([=](Arguments args80) mutable -> V {
                V v_i = args80[0];
                V v_g = args80[1];
                if(V(v_p >= V(1))){
                    return v_HIDE;
                }
                V v_sg = ((v_O.invoke(L"ci"_k, {v_g}) % V(2)) ? V(1) : (-V(1)));
                V v_arc = ((((V(std::sin(((v_e1 * v_PI)).number())) + (V(std::sin(((v_e2 * v_PI)).number())) * V(0.8))) * v_size) * V(0.5)) * v_sg);
                V v_tail = record({{L"s"_k, maximum({V(0.01), (V(1) - (v_end * V(0.7)))})}, {L"a"_k, ((V(1) - (V(0.3) * v_e1)) * (V(1) - v_end))}});
                if(([&](V t)->V{return bool(t) ? t : V(v_g[L"n"_k] < V(2));})(v_O[L"single"_k])){
                    V v_o = v_mv({v_it, V(0), v_arc});
                    return assign({v_o, v_tail, record({{L"rot"_k, ((v_sg * (v_e1 + v_e2)) * V(25))}})});
                }
                V v_row = v_L[v_g[L"li"_k]];
                V v_n = v_g[L"n"_k];
                V v_s0 = v_g[L"ci"_k];
                V v_s1 = (v_s0 ^ V(1));
                if(V(v_s1 >= v_n)){
                    (v_s1 = v_s0);
                }
                V v_s2 = ((v_s1 % V(2)) ? (v_s1 + V(1)) : (v_s1 - V(1)));
                if(([&](V t)->V{return bool(t) ? t : V(v_s2 >= v_n);})(V(v_s2 < V(0)))){
                    (v_s2 = v_s1);
                }
                V v_A = v_row[v_s0];
                V v_B = v_row[v_s1];
                V v_C = v_row[v_s2];
                V v_x = v_lerp({v_lerp({v_A[V(0)], v_B[V(0)], v_e1}), v_C[V(0)], v_e2});
                V v_y = v_lerp({v_lerp({v_A[V(1)], v_B[V(1)], v_e1}), v_C[V(1)], v_e2});
                V v_o = v_mv({v_it, V(0), v_arc});
                return assign({v_tail, record({{L"dx"_k, ((v_x - v_A[V(0)]) + v_o[L"dx"_k])}, {L"dy"_k, ((v_y - v_A[V(1)]) + v_o[L"dy"_k])}})});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhShutters"_k) = record({
        {L"name"_k, L"字ごとシャッター"_v},
        {L"en"_k, L"Glyph Shutters"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args81) mutable -> V {
            V v_dur = args81[0];
            return v_clamp({(v_dur * V(0.4)), V(0.3), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args82) mutable -> V {
            V v_env = args82[0];
            V v_it = args82[1];
            V v_p = args82[2];
            V v_O = v_orders({v_env, v_it});
            V v_seed = (v_O[L"single"_k] ? (v_env[L"cut"_k][L"seed"_k] | V(0)) : (v_it[L"seed"_k] | V(0)));
            v_glyphs({v_it, formula([=](Arguments args83) mutable -> V {
                V v_i = args83[0];
                V v_k = v_O.invoke(L"idx"_k, {v_i});
                V v_q = v_stg({v_p, root[L"r"_k]({v_seed, v_k, V(101)}), V(0.55)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_w = ((V(0.62) * (V(1) - (v_ioCubic({v_seg({v_q, V(0), V(0.8)})}) * V(0.94)))) * (V(1) - v_iQuad({v_seg({v_q, V(0.8), V(1)})})));
                if(V(v_w <= V(0.004))){
                    return v_HIDE;
                }
                return ((v_k % V(2)) ? record({{L"clipY"_k, list({(-v_w), v_w})}}) : record({{L"clipX"_k, list({(-v_w), v_w})}}));
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhStomp"_k) = record({
        {L"name"_k, L"踏み潰し"_v},
        {L"en"_k, L"Stomped Flat"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"shrink"_v},
        {L"outDur"_k, formula([=](Arguments args84) mutable -> V {
            V v_dur = args84[0];
            return v_clamp({(v_dur * V(0.46)), V(0.36), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V v_it = args85[1];
            V v_p = args85[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_SP = V(0.55);
            V v_HIT = V(0.26);
            V v_qOf = formula([=](Arguments args86) mutable -> V {
                V v_k = args86[0];
                return v_stg({v_p, v_k, v_SP});
            });
            v_glyphs({v_it, formula([=](Arguments args87) mutable -> V {
                V v_i = args87[0];
                V v_g = args87[1];
                V v_n = args87[2];
                V v_k = v_O.invoke(L"lr"_k, {v_i, v_n});
                V v_q = v_qOf({v_k});
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_dk = (V(1) / maximum({V(1), (v_O[L"N"_k] - V(1))}));
                V v_qp = v_qOf({(v_k - v_dk)});
                V v_jt = (V((v_k - v_dk) >= (-V(0.000001))) ? v_seg({v_qp, v_HIT, (v_HIT + V(0.3))}) : V(0));
                V v_jolt = (([&](V t)->V{return bool(t) ? V(v_q < v_HIT) : t;})(([&](V t)->V{return bool(t) ? V(v_jt < V(1)) : t;})(V(v_jt > V(0)))) ? (((V(std::sin(((v_jt * v_PI)).number())) * (V(1) - v_jt)) * v_size) * V(0.12)) : V(0));
                if(V(v_q <= V(0))){
                    return (v_jolt ? record({{L"dy"_k, (-v_jolt)}}) : V(nullptr));
                }
                V v_hit = v_iCubic({v_seg({v_q, V(0), v_HIT})});
                V v_wob = v_seg({v_q, v_HIT, V(0.5)});
                V v_back = v_iQuad({v_seg({v_q, V(0.5), V(1)})});
                V v_sy = maximum({V(0.035), v_lerp({V(1), V(0.07), v_hit})});
                V v_sx = (((V(1) + (v_hit * V(0.5))) - ((V(std::sin(((v_wob * v_PI)).number())) * V(0.08)) * (V(v_q > v_HIT) ? V(1) : V(0)))) * (V(1) - v_back));
                if(V(v_sx <= V(0.01))){
                    return v_HIDE;
                }
                return record({{L"sx"_k, v_sx}, {L"sy"_k, v_sy}, {L"dy"_k, (((((V(1) - v_sy) * v_g[L"h"_k]) * v_isy) * V(0.5)) - v_jolt)}, {L"a"_k, (V(1) - v_iCubic({v_seg({v_q, V(0.8), V(1)})}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhCoinSpin"_k) = record({
        {L"name"_k, L"コイン回転"_v},
        {L"en"_k, L"Coin Spin"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"shrink"_v},
        {L"outDur"_k, formula([=](Arguments args88) mutable -> V {
            V v_dur = args88[0];
            return v_clamp({(v_dur * V(0.46)), V(0.36), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args89) mutable -> V {
            V v_env = args89[0];
            V v_it = args89[1];
            V v_p = args89[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            v_glyphs({v_it, formula([=](Arguments args90) mutable -> V {
                V v_i = args90[0];
                V v_g = args90[1];
                V v_n = args90[2];
                V v_q = v_stg({v_p, v_O.invoke(L"lr"_k, {v_i, v_n}), V(0.4)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_c = V(std::cos(((((v_q * v_q) * v_TAU) * V(2.25))).number()));
                V v_sp = ((V(v_c < V(0)) ? (-V(1)) : V(1)) * maximum({V(0.03), V(std::abs((v_c).number()))}));
                V v_o = record({{L"s"_k, maximum({V(0.01), (V(1) - v_iCubic({v_q}))})}, {L"dy"_k, (((-((V(1.5) * v_q) - ((V(0.5) * v_q) * v_q))) * v_size) * V(0.9))}, {L"a"_k, (V(1) - v_iCubic({v_seg({v_q, V(0.6), V(1)})}))}});
                if(([&](V t)->V{return bool(t) ? V(!v_g[L"r90"_k]) : t;})(v_it[L"vertical"_k])){
                    (v_o.at(L"sy"_k) = v_sp);
                }else{
                    (v_o.at(L"sx"_k) = v_sp);
                }
                return v_o;
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhPageTurn"_k) = record({
        {L"name"_k, L"一字ずつめくる"_v},
        {L"en"_k, L"Page By Page"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args91) mutable -> V {
            V v_dur = args91[0];
            return v_clamp({(v_dur * V(0.46)), V(0.36), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args92) mutable -> V {
            V v_env = args92[0];
            V v_it = args92[1];
            V v_p = args92[2];
            V v_O = v_orders({v_env, v_it});
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_glyphs({v_it, formula([=](Arguments args93) mutable -> V {
                V v_i = args93[0];
                V v_g = args93[1];
                V v_n = args93[2];
                V v_q = v_stg({v_p, v_O.invoke(L"lr"_k, {v_i, v_n}), V(0.62)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_th = (v_ioCubic({v_q}) * v_PI);
                V v_c = V(std::cos((v_th).number()));
                V v_sc = ((V(v_c < V(0)) ? (-V(1)) : V(1)) * maximum({V(0.03), V(std::abs((v_c).number()))}));
                V v_a = (V(v_th < (v_PI / V(2))) ? V(1) : (V(1) - v_seg({v_th, (v_PI * V(0.5)), (v_PI * V(0.92))})));
                if(V(v_a <= V(0.003))){
                    return v_HIDE;
                }
                if(([&](V t)->V{return bool(t) ? V(!v_g[L"r90"_k]) : t;})(v_it[L"vertical"_k])){
                    return record({{L"sy"_k, v_sc}, {L"dy"_k, ((((-(V(1) - v_c)) * v_g[L"h"_k]) * v_isy) * V(0.5))}, {L"a"_k, v_a}});
                }
                return record({{L"sx"_k, v_sc}, {L"dx"_k, ((((-(V(1) - v_c)) * v_g[L"w"_k]) * v_isx) * V(0.5))}, {L"sy"_k, (V(1) + (V(std::sin((v_th).number())) * V(0.08)))}, {L"a"_k, v_a}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhTiltSlide"_k) = record({
        {L"name"_k, L"傾いて滑る"_v},
        {L"en"_k, L"Tilt And Slide"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"drift"_v},
        {L"outDur"_k, formula([=](Arguments args94) mutable -> V {
            V v_dur = args94[0];
            return v_clamp({(v_dur * V(0.46)), V(0.36), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args95) mutable -> V {
            V v_env = args95[0];
            V v_it = args95[1];
            V v_p = args95[2];
            V v_O = v_orders({v_env, v_it});
            V v_dir = v_dirOf({v_it, V(111)});
            V v_ANG = V(22);
            V v_mk = v_motionK({v_env});
            V v_dist = ((maximum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.55)) * v_mk);
            V v_ca = V(std::cos(((v_ANG * v_DEG)).number()));
            V v_sa = V(std::sin(((v_ANG * v_DEG)).number()));
            v_glyphs({v_it, formula([=](Arguments args96) mutable -> V {
                V v_i = args96[0];
                V v_g = args96[1];
                V v_n = args96[2];
                V v_k = (V(v_dir > V(0)) ? v_O.invoke(L"lr"_k, {v_i, v_n}) : (V(1) - v_O.invoke(L"lr"_k, {v_i, v_n})));
                V v_t = v_stg({v_seg({v_p, V(0), V(0.5)}), (V(1) - v_k), V(0.55)});
                V v_q = v_stg({v_seg({v_p, V(0.3), V(1)}), (V(1) - v_k), V(0.45)});
                if(V(v_t <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_e = (v_iQuad({v_q}) * v_dist);
                return record({{L"rot"_k, ((v_dir * v_ANG) * v_oBack({v_t, V(2.6)}))}, {L"dx"_k, ((v_dir * v_ca) * v_e)}, {L"dy"_k, (v_sa * v_e)}, {L"a"_k, (V(1) - v_iQuad({v_seg({v_q, V(0.45), V(1)})}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhConcertina"_k) = record({
        {L"name"_k, L"蛇腹畳み"_v},
        {L"en"_k, L"Concertina"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"shrink"_v},
        {L"outDur"_k, formula([=](Arguments args97) mutable -> V {
            V v_dur = args97[0];
            return v_clamp({(v_dur * V(0.44)), V(0.34), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args98) mutable -> V {
            V v_env = args98[0];
            V v_it = args98[1];
            V v_p = args98[2];
            V v_O = v_orders({v_env, v_it});
            V v_L = v_linePos({v_it});
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_shut = v_iQuad({v_seg({v_p, V(0.5), V(0.94)})});
            v_glyphs({v_it, formula([=](Arguments args99) mutable -> V {
                V v_i = args99[0];
                V v_g = args99[1];
                V v_n = args99[2];
                if(V(v_p >= V(1))){
                    return v_HIDE;
                }
                V v_e = v_ioCubic({v_stg({v_seg({v_p, V(0), V(0.6)}), (V(1) - v_O.invoke(L"lr"_k, {v_i, v_n})), V(0.25)})});
                V v_sg = ((v_O.invoke(L"ci"_k, {v_g}) % V(2)) ? V(1) : (-V(1)));
                V v_thin = maximum({V(0.03), (V(1) - (v_e * V(0.88)))});
                V v_o = record({{L"a"_k, (V(1) - v_iCubic({v_seg({v_p, V(0.85), V(1)})}))}});
                if(V(!v_O[L"single"_k])){
                    V v_row = v_L[v_g[L"li"_k]];
                    V item100 = v_row[v_g[L"ci"_k]];
                    V v_gx = item100[0u];
                    V v_gy = item100[1u];
                    V v_H = v_row[V(0)];
                    V v_half = (((v_it[L"vertical"_k] ? (v_g[L"h"_k] * v_isy) : (v_g[L"w"_k] * v_isx)) * V(0.5)) * (V(1) - v_thin));
                    (v_o.at(L"dx"_k) = ((((v_H[V(0)] - v_gx) * v_e) * V(0.9)) - (v_it[L"vertical"_k] ? V(0) : (V(v_g[L"ci"_k] == V(0)) ? v_half : V(0)))));
                    (v_o.at(L"dy"_k) = ((((v_H[V(1)] - v_gy) * v_e) * V(0.9)) - (v_it[L"vertical"_k] ? (V(v_g[L"ci"_k] == V(0)) ? v_half : V(0)) : V(0))));
                }
                if(([&](V t)->V{return bool(t) ? V(!v_g[L"r90"_k]) : t;})(v_it[L"vertical"_k])){
                    (v_o.at(L"sy"_k) = v_thin);
                    (v_o.at(L"rot"_k) = ((v_sg * v_e) * V(10)));
                    (v_o.at(L"sx"_k) = maximum({V(0.02), (V(1) - v_shut)}));
                }else{
                    (v_o.at(L"sx"_k) = v_thin);
                    (v_o.at(L"skew"_k) = ((v_sg * v_e) * V(30)));
                    (v_o.at(L"sy"_k) = maximum({V(0.02), (V(1) - v_shut)}));
                }
                return v_o;
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhBarcode"_k) = record({
        {L"name"_k, L"バーコード化"_v},
        {L"en"_k, L"Into Barcode"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"glitch"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, formula([=](Arguments args101) mutable -> V {
            V v_dur = args101[0];
            return v_clamp({(v_dur * V(0.48)), V(0.4), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args102) mutable -> V {
            V v_env = args102[0];
            V v_it = args102[1];
            V v_p = args102[2];
            V v_O = v_orders({v_env, v_it});
            V v_seed = (v_O[L"single"_k] ? (v_env[L"cut"_k][L"seed"_k] | V(0)) : (v_it[L"seed"_k] | V(0)));
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_vert = v_it[L"vertical"_k];
            v_glyphs({v_it, formula([=](Arguments args103) mutable -> V {
                V v_i = args103[0];
                V v_g = args103[1];
                V v_n = args103[2];
                V v_k = v_O.invoke(L"lr"_k, {v_i, v_n});
                V v_id = v_O.invoke(L"idx"_k, {v_i});
                V v_a = v_stg({v_seg({v_p, V(0), V(0.55)}), v_k, V(0.5)});
                V v_b = v_stg({v_seg({v_p, V(0.5), V(1)}), v_k, V(0.55)});
                if(V(v_a <= V(0))){
                    return V(nullptr);
                }
                if(V(v_b >= V(1))){
                    return v_HIDE;
                }
                V v_wk = ((V(0.07) + ((V(0.2) * root[L"r"_k]({v_seed, v_id, V(121)})) * root[L"r"_k]({v_seed, v_id, V(122)}))) + (V(root[L"r"_k]({v_seed, v_id, V(123)}) < V(0.3)) ? V(0.14) : V(0)));
                V v_bar = V(v_a >= V(0.5));
                V v_thin = (v_bar ? v_lerp({V(0.34), v_wk, v_oCubic({v_seg({v_a, V(0.5), V(1)})})}) : v_lerp({V(1), V(0.3), v_iQuad({v_seg({v_a, V(0), V(0.5)})})}));
                V v_long = ((v_bar ? v_lerp({V(0.9), V(1.12), v_oCubic({v_seg({v_a, V(0.5), V(1)})})}) : V(1)) * maximum({V(0.02), (V(1) - v_ioCubic({v_b}))}));
                V v_cell = (v_vert ? (v_g[L"w"_k] * v_isx) : (v_g[L"h"_k] * v_isy));
                V v_off = ((((v_bar ? V(1.12) : V(1)) * v_ioCubic({v_b})) * v_cell) * V(0.5));
                V v_o = (v_vert ? record({{L"sy"_k, v_thin}, {L"sx"_k, v_long}, {L"dx"_k, (-v_off)}}) : record({{L"sx"_k, v_thin}, {L"sy"_k, v_long}, {L"dy"_k, v_off}}));
                if(v_bar){
                    (v_o.at(L"ch"_k) = L"■"_v);
                    (v_o.at(L"s"_k) = (V(1) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_g[L"fs"_k])));
                    if(v_g[L"r90"_k]){
                        (v_o.at(L"rot"_k) = (-V(90)));
                    }
                }
                return v_o;
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhMorse"_k) = record({
        {L"name"_k, L"信号になる"_v},
        {L"en"_k, L"Into Morse"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"glitch"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args104) mutable -> V {
            V v_dur = args104[0];
            return v_clamp({(v_dur * V(0.5)), V(0.42), V(1.05)});
        })},
        {L"apply"_k, formula([=](Arguments args105) mutable -> V {
            V v_env = args105[0];
            V v_it = args105[1];
            V v_p = args105[2];
            V v_O = v_orders({v_env, v_it});
            V v_seed = (v_O[L"single"_k] ? (v_env[L"cut"_k][L"seed"_k] | V(0)) : (v_it[L"seed"_k] | V(0)));
            V v_hot = v_hotOf({v_env, v_it});
            V v_vert = v_it[L"vertical"_k];
            v_glyphs({v_it, formula([=](Arguments args106) mutable -> V {
                V v_i = args106[0];
                V v_g = args106[1];
                V v_n = args106[2];
                V v_k = v_O.invoke(L"lr"_k, {v_i, v_n});
                V v_id = v_O.invoke(L"idx"_k, {v_i});
                V v_a = v_stg({v_seg({v_p, V(0), V(0.5)}), v_k, V(0.5)});
                V v_b = v_stg({v_seg({v_p, V(0.5), V(1)}), v_k, V(0.6)});
                if(V(v_a <= V(0))){
                    return V(nullptr);
                }
                if(V(v_b >= V(1))){
                    return v_HIDE;
                }
                if(V(v_a < V(0.5))){
                    return record({{L"s"_k, maximum({V(0.05), (V(1) - (v_iQuad({(v_a * V(2))}) * V(0.9)))})}, {L"a"_k, (V(1) - (v_iQuad({(v_a * V(2))}) * V(0.5)))}});
                }
                if(([&](V t)->V{return bool(t) ? V(v_b < V(0.72)) : t;})(V(v_b > V(0.45)))){
                    return v_HIDE;
                }
                V v_dash = V(root[L"r"_k]({v_seed, v_id, V(131)}) < V(0.42));
                V v_u = v_oBack({v_seg({v_a, V(0.5), V(1)}), V(2.2)});
                V v_fs = (V(1) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_g[L"fs"_k]));
                V v_o = record({{L"ch"_k, L"●"_v}, {L"color"_k, v_hot}, {L"s"_k, (((V(0.24) * v_u) * v_fs) * (V(v_b >= V(0.72)) ? V(0.8) : V(1)))}, {L"rot"_k, (v_g[L"r90"_k] ? (-V(90)) : V(0))}});
                if(v_dash){
                    if(v_vert){
                        (v_o.at(L"sy"_k) = V(3.1));
                    }else{
                        (v_o.at(L"sx"_k) = V(3.1));
                    }
                }
                return v_o;
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhFullStop"_k) = record({
        {L"name"_k, L"句点で終わる"_v},
        {L"en"_k, L"Full Stop"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.65)},
        {L"outDur"_k, formula([=](Arguments args107) mutable -> V {
            V v_dur = args107[0];
            return v_clamp({(v_dur * V(0.5)), V(0.45), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V v_it = args108[1];
            V v_p = args108[2];
            V v_O = v_orders({v_env, v_it});
            V v_size = v_it[L"size"_k];
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_lay = v_layOf({v_it});
            V v_last = (-V(1));
            V sourceentry109 = v_lay;
            for(V entry109 : sourceentry109.each()){
                verifyBudget();
                V v_g = entry109;
                if(V(!v_isBlank({v_g[L"ch"_k]}))){
                    (v_last = v_g[L"i"_k]);
                }
            }
            V v_isLast = formula([=](Arguments args110) mutable -> V {
                V v_i = args110[0];
                return (v_O[L"single"_k] ? V(v_O.invoke(L"idx"_k, {v_i}) >= (v_O[L"N"_k] - V(1))) : V(v_i == v_last));
            });
            v_glyphs({v_it, formula([=](Arguments args111) mutable -> V {
                V v_i = args111[0];
                V v_g = args111[1];
                V v_n = args111[2];
                if(V(!v_isLast({v_i}))){
                    V v_q = v_stg({v_seg({v_p, V(0), V(0.62)}), v_O.invoke(L"lr"_k, {v_i, v_n}), V(0.55)});
                    if(V(v_q <= V(0))){
                        return V(nullptr);
                    }
                    if(V(v_q >= V(1))){
                        return v_HIDE;
                    }
                    V v_e = v_iQuad({v_q});
                    return record({{L"s"_k, maximum({V(0.01), (V(1) - v_e)})}, {L"dy"_k, (((v_e * v_g[L"h"_k]) * v_isy) * V(0.42))}, {L"a"_k, (V(1) - v_iCubic({v_q}))}});
                }
                if(V(v_p >= V(1))){
                    return v_HIDE;
                }
                V v_fall = v_iQuad({v_seg({v_p, V(0.84), V(1)})});
                V v_end = record({{L"dy"_k, ((v_fall * v_size) * V(0.55))}, {L"a"_k, (V(1) - v_fall)}});
                if(L"。．."_v.invoke(L"includes"_k, {v_g[L"ch"_k]})){
                    return (V(v_p > V(0.84)) ? v_end : V(nullptr));
                }
                V v_a = v_seg({v_p, V(0.42), V(0.6)});
                if(V(v_a <= V(0))){
                    return V(nullptr);
                }
                if(V(v_a < V(1))){
                    V v_e = v_iQuad({v_a});
                    return record({{L"s"_k, maximum({V(0.01), (V(1) - v_e)})}, {L"dy"_k, (((v_e * v_g[L"h"_k]) * v_isy) * V(0.42))}});
                }
                V v_latin = ([&](V t)->V{return bool(t) ? t : regex(L"[0-9]", L"").invoke(L"test"_k, {v_g[L"ch"_k]});})(root[L"isLatin"_k]({v_g[L"ch"_k]}));
                V v_u = v_oBack({v_seg({v_p, V(0.6), V(0.72)}), V(2.6)});
                V v_o = record({{L"ch"_k, (v_latin ? L"."_v : L"。"_v)}, {L"s"_k, (maximum({V(0.01), v_u}) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_g[L"fs"_k]))}, {L"dx"_k, V(0)}, {L"dy"_k, v_end[L"dy"_k]}, {L"a"_k, v_end[L"a"_k]}});
                if(([&](V t)->V{return bool(t) ? V(!v_latin) : t;})(v_it[L"vertical"_k])){
                    (v_o.at(L"dx"_k) += (v_size * V(0.3)));
                    (v_o.at(L"dy"_k) -= (v_size * V(0.3)));
                }
                if(v_g[L"r90"_k]){
                    (v_o.at(L"rot"_k) = (-V(90)));
                }
                return v_o;
            })});
            return {};
        })}
    }));
    V v_softOut = formula([=](Arguments args112) mutable -> V {
        V v_env = args112[0];
        V v_it = args112[1];
        V v_p = args112[2];
        V v_spread = args112[3];
        V v_fn = args112[4];
        V v_O = v_orders({v_env, v_it});
        v_glyphs({v_it, formula([=](Arguments args113) mutable -> V {
            V v_i = args113[0];
            V v_g = args113[1];
            V v_n = args113[2];
            V v_q = v_stg({v_p, v_O.invoke(L"lr"_k, {v_i, v_n}), v_spread});
            if(V(v_q <= V(0))){
                return V(nullptr);
            }
            if(V(v_q >= V(1))){
                return v_HIDE;
            }
            return v_fn({v_q, v_i, v_g});
        })});
        return {};
    });
    bindFormula(v_pieceSetup, [=](Arguments args114) mutable -> V {
        V v_env = args114[0];
        V v_it = args114[1];
        V v_p = args114[2];
        V v_spread = args114[3];
        V v_O = v_orders({v_env, v_it});
        V v_lay = v_layOf({v_it});
        v_glyphs({v_it, formula([=](Arguments ) mutable -> V {
            return (V(v_p >= V(1)) ? v_HIDE : (V(v_p > V(0.84)) ? record({{L"a"_k, (V(1) - v_iQuad({v_seg({v_p, V(0.84), V(1)})}))}}) : V(nullptr)));
        })});
        return formula([=](Arguments args116) mutable -> V {
            V v_ci = args116[0];
            return v_stg({v_p, v_O.invoke(L"lr"_k, {v_ci, v_lay[L"N"_k]}), v_spread});
        });
    });
    (v_X.at(L"xhPieceStrata"_k) = record({
        {L"name"_k, L"段ずれ抜け"_v},
        {L"en"_k, L"Strata Slide Out"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"slice"_v},
        {L"pieces"_k, V(true)},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, formula([=](Arguments args117) mutable -> V {
            V v_dur = args117[0];
            return v_clamp({(v_dur * V(0.46)), V(0.36), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args118) mutable -> V {
            V v_env = args118[0];
            V v_it = args118[1];
            V v_p = args118[2];
            V v_size = v_it[L"size"_k];
            V v_mk = v_motionK({v_env});
            if(v_noPieces({v_it})){
                v_softOut({v_env, v_it, v_p, V(0.4), formula([=](Arguments args119) mutable -> V {
                    V v_q = args119[0];
                    V v_i = args119[1];
                    return record({{L"dx"_k, (((((v_i % V(2)) ? V(1) : (-V(1))) * v_iCubic({v_q})) * v_size) * V(1.2))}, {L"a"_k, (V(1) - v_iQuad({v_q}))}});
                })});
                return V{};
            }
            V v_gq = v_pieceSetup({v_env, v_it, v_p, V(0.35)});
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args120) mutable -> V {
                V v_ci = args120[0];
                V v_pj = args120[1];
                V v_pc = args120[2];
                V v_row = v_clamp({V(std::floor((((v_pc[L"cy"_k] + V(0.5)) * V(5))).number())), V(0), V(4)});
                V v_u = v_seg({v_gq({v_ci}), ((v_row / V(4)) * V(0.42)), (((v_row / V(4)) * V(0.42)) + V(0.58))});
                if(V(v_u <= V(0))){
                    return root[L"PID"_k];
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_e = v_iCubic({v_u});
                return root[L"PT"_k]({(((((((v_row + v_ci) % V(2)) ? V(1) : (-V(1))) * v_e) * v_size) * V(1.7)) * v_mk), V(0), V(0), V(1), (V(1) + (v_e * V(1.3))), V(0), (V(1) - v_iQuad({v_seg({v_u, V(0.35), V(1)})}))});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhPieceThin"_k) = record({
        {L"name"_k, L"画が痩せる"_v},
        {L"en"_k, L"Strokes Wither"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"shrink"_v},
        {L"pieces"_k, V(true)},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, formula([=](Arguments args121) mutable -> V {
            V v_dur = args121[0];
            return v_clamp({(v_dur * V(0.48)), V(0.38), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args122) mutable -> V {
            V v_env = args122[0];
            V v_it = args122[1];
            V v_p = args122[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            if(v_noPieces({v_it})){
                v_softOut({v_env, v_it, v_p, V(0.4), formula([=](Arguments args123) mutable -> V {
                    V v_q = args123[0];
                    return record({{L"s"_k, maximum({V(0.01), (V(1) - v_iQuad({v_q}))})}, {L"a"_k, (V(1) - v_iCubic({v_q}))}});
                })});
                return V{};
            }
            V v_gq = v_pieceSetup({v_env, v_it, v_p, V(0.3)});
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args124) mutable -> V {
                V v_ci = args124[0];
                V v_pj = args124[1];
                V v_pc = args124[2];
                V v_big = ((v_clamp({(V(std::sqrt((([&](V t)->V{return bool(t) ? t : V(0.02);})(v_pc[L"area"_k])).number())) / V(0.5))}) * V(0.45)) + (root[L"r"_k]({v_seed, v_ci, v_pj, V(141)}) * V(0.12)));
                V v_u = v_seg({v_gq({v_ci}), v_big, (v_big + V(0.42))});
                if(V(v_u <= V(0))){
                    return root[L"PID"_k];
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_s = (V(1) - v_ioCubic({v_u}));
                return (V(v_s <= V(0.02)) ? V(nullptr) : root[L"PT"_k]({V(0), V(0), V(0), v_s, V(1), V(0), V(1)}));
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhPieceSpin"_k) = record({
        {L"name"_k, L"画が回る"_v},
        {L"en"_k, L"Stroke Propellers"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"scatter"_v},
        {L"pieces"_k, V(true)},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, formula([=](Arguments args125) mutable -> V {
            V v_dur = args125[0];
            return v_clamp({(v_dur * V(0.48)), V(0.38), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args126) mutable -> V {
            V v_env = args126[0];
            V v_it = args126[1];
            V v_p = args126[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            if(v_noPieces({v_it})){
                v_softOut({v_env, v_it, v_p, V(0.4), formula([=](Arguments args127) mutable -> V {
                    V v_q = args127[0];
                    V v_i = args127[1];
                    return record({{L"rot"_k, (((((v_i % V(2)) ? V(1) : (-V(1))) * v_q) * v_q) * V(300))}, {L"s"_k, maximum({V(0.01), (V(1) - v_iCubic({v_q}))})}, {L"a"_k, (V(1) - v_iCubic({v_q}))}});
                })});
                return V{};
            }
            V v_gq = v_pieceSetup({v_env, v_it, v_p, V(0.35)});
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args128) mutable -> V {
                V v_ci = args128[0];
                V v_pj = args128[1];
                V v_pc = args128[2];
                V v_d = (root[L"r"_k]({v_seed, v_ci, v_pj, V(151)}) * V(0.22));
                V v_u = v_seg({v_gq({v_ci}), v_d, (v_d + V(0.78))});
                if(V(v_u <= V(0))){
                    return root[L"PID"_k];
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_dir = (((v_ci + v_pj) % V(2)) ? V(1) : (-V(1)));
                V v_out = ((v_iQuad({v_u}) * v_size) * V(0.22));
                V v_r = V(std::hypot((v_pc[L"cx"_k]).number(), (v_pc[L"cy"_k]).number()));
                V v_ax = (V(v_r > V(0.02)) ? (v_pc[L"cx"_k] / v_r) : V(0));
                V v_ay = (V(v_r > V(0.02)) ? (v_pc[L"cy"_k] / v_r) : V(0));
                return root[L"PT"_k]({(v_ax * v_out), (v_ay * v_out), (((v_dir * v_u) * v_u) * V(760)), maximum({V(0.02), (V(1) - v_iCubic({v_seg({v_u, V(0.35), V(1)})}))}), V(1), V(0), (V(1) - v_iCubic({v_seg({v_u, V(0.6), V(1)})}))});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhPieceHeap"_k) = record({
        {L"name"_k, L"画が積もる"_v},
        {L"en"_k, L"Stroke Heaps"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"fall"_v},
        {L"pieces"_k, V(true)},
        {L"shatter"_k, V(true)},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, formula([=](Arguments args129) mutable -> V {
            V v_dur = args129[0];
            return v_clamp({(v_dur * V(0.52)), V(0.44), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args130) mutable -> V {
            V v_env = args130[0];
            V v_it = args130[1];
            V v_p = args130[2];
            V v_size = v_it[L"size"_k];
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_seed = (v_it[L"seed"_k] | V(0));
            if(v_noPieces({v_it})){
                v_softOut({v_env, v_it, v_p, V(0.4), formula([=](Arguments args131) mutable -> V {
                    V v_q = args131[0];
                    V v_i = args131[1];
                    V v_g = args131[2];
                    V v_sy = maximum({V(0.05), (V(1) - (v_iQuad({v_seg({v_q, V(0), V(0.6)})}) * V(0.9)))});
                    return record({{L"sy"_k, v_sy}, {L"dy"_k, ((((V(1) - v_sy) * v_g[L"h"_k]) * v_isy) * V(0.5))}, {L"a"_k, (V(1) - v_iQuad({v_seg({v_q, V(0.6), V(1)})}))}});
                })});
                return V{};
            }
            V v_gq = v_pieceSetup({v_env, v_it, v_p, V(0.3)});
            (v_it.at(L"shatter"_k) = V(true));
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args132) mutable -> V {
                V v_ci = args132[0];
                V v_pj = args132[1];
                V v_pc = args132[2];
                V v_q = v_gq({v_ci});
                if(V(v_q <= V(0))){
                    return root[L"PID"_k];
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_t0 = (v_clamp({(V(0.5) - v_pc[L"cy"_k])}) * V(0.3));
                V v_u = v_seg({v_q, v_t0, (v_t0 + V(0.3))});
                V v_sink = v_iQuad({v_seg({v_q, V(0.68), V(1)})});
                if(V(v_u <= V(0))){
                    return root[L"PID"_k];
                }
                V v_e = v_iQuad({v_u});
                V v_land = v_seg({v_q, (v_t0 + V(0.3)), (v_t0 + V(0.42))});
                V v_dy0 = ((((V(0.44) - v_pc[L"cy"_k]) * v_size) * v_isy) - ((root[L"r"_k]({v_seed, v_ci, v_pj, V(161)}) * v_size) * V(0.1)));
                V v_dx0 = (((((-v_pc[L"cx"_k]) * v_size) * v_isx) * V(0.5)) + ((root[L"rs"_k]({v_seed, v_ci, v_pj, V(162)}) * v_size) * V(0.16)));
                V v_hop = (([&](V t)->V{return bool(t) ? V(v_land < V(1)) : t;})(V(v_u >= V(1))) ? ((V(std::sin(((v_land * v_PI)).number())) * v_size) * V(0.05)) : V(0));
                return root[L"PT"_k]({(v_dx0 * v_e), (((v_dy0 * v_e) - v_hop) + ((v_sink * v_size) * V(0.3))), ((root[L"rs"_k]({v_seed, v_ci, v_pj, V(163)}) * V(120)) * v_e), (V(1) - (v_sink * V(0.4))), (V(1) + (V(v_u < V(1)) ? (v_e * V(0.5)) : V(0))), V(90), (V(1) - v_sink)});
            })});
            return {};
        })}
    }));
    (v_X.at(L"xhPieceParts"_k) = record({
        {L"name"_k, L"偏と旁が別れる"_v},
        {L"en"_k, L"Radicals Part"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"slice"_v},
        {L"pieces"_k, V(true)},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, formula([=](Arguments args133) mutable -> V {
            V v_dur = args133[0];
            return v_clamp({(v_dur * V(0.48)), V(0.38), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args134) mutable -> V {
            V v_env = args134[0];
            V v_it = args134[1];
            V v_p = args134[2];
            V v_size = v_it[L"size"_k];
            V v_mk = v_motionK({v_env});
            V v_far = ((maximum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.4)) * v_mk);
            if(v_noPieces({v_it})){
                v_softOut({v_env, v_it, v_p, V(0.3), formula([=](Arguments args135) mutable -> V {
                    V v_q = args135[0];
                    V v_i = args135[1];
                    V v_o = v_mv({v_it, (((v_i % V(2)) ? V(1) : (-V(1))) * (((v_oCubic({v_seg({v_q, V(0), V(0.35)})}) * v_size) * V(0.12)) + (v_iCubic({v_seg({v_q, V(0.4), V(1)})}) * v_far))), V(0)});
                    (v_o.at(L"a"_k) = (V(1) - v_iQuad({v_seg({v_q, V(0.5), V(1)})})));
                    return v_o;
                })});
                return V{};
            }
            V v_gq = v_pieceSetup({v_env, v_it, v_p, V(0.3)});
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args136) mutable -> V {
                V v_ci = args136[0];
                V v_pj = args136[1];
                V v_pc = args136[2];
                V v_q = v_gq({v_ci});
                if(V(v_q <= V(0))){
                    return root[L"PID"_k];
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_d = (((v_oCubic({v_seg({v_q, V(0), V(0.32)})}) * v_size) * V(0.13)) + (v_iCubic({v_seg({v_q, V(0.42), V(1)})}) * v_far));
                V v_a = (V(1) - v_iQuad({v_seg({v_q, V(0.55), V(1)})}));
                V v_st = (V(1) + (v_iCubic({v_seg({v_q, V(0.42), V(1)})}) * V(1.2)));
                if(V(V(std::abs((v_pc[L"cx"_k]).number())) < V(0.05))){
                    V v_sg = (V(V(std::abs((v_pc[L"cy"_k]).number())) < V(0.05)) ? ((v_ci % V(2)) ? V(1) : (-V(1))) : (V(v_pc[L"cy"_k] < V(0)) ? (-V(1)) : V(1)));
                    return root[L"PT"_k]({V(0), ((v_sg * v_d) * V(0.8)), V(0), V(1), v_st, V(90), v_a});
                }
                return root[L"PT"_k]({((V(v_pc[L"cx"_k] < V(0)) ? (-V(1)) : V(1)) * v_d), V(0), V(0), V(1), v_st, V(0), v_a});
            })});
            return {};
        })}
    }));
    V sourceentry137 = keys(v_X);
    for(V entry137 : sourceentry137.each()){
        verifyBudget();
        V v_k = entry137;
        V v_f = v_X[v_k][L"apply"_k];
        (v_X[v_k].at(L"apply"_k) = formula([=](Arguments args138) mutable -> V {
            V v_env = args138[0];
            V v_it = args138[1];
            V v_p = args138[2];
            V v_ctx = args138[3];
            if(V(v_p >= V(0.998))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            v_f({v_env, v_it, v_p, v_ctx});
            return {};
        }));
        root[L"register"_k]({L"exit"_v, v_k, v_X[v_k], v_P});
    }
}
}
