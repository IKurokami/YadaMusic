// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_entA
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_entA(V root){
    V v_lineInfo=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2entA"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_PI = V(3.141592653589793);
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"enter"_v, v_key, v_def, v_P});
    });
    V v_oCubic = formula([=](Arguments args2) mutable -> V {
        V v_x = args2[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(3)).number())));
    });
    V v_oQuart = formula([=](Arguments args3) mutable -> V {
        V v_x = args3[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(4)).number())));
    });
    V v_iQuad = formula([=](Arguments args4) mutable -> V {
        V v_x = args4[0];
        (v_x = v_clamp({v_x}));
        return (v_x * v_x);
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
    V v_spring = formula([=](Arguments args7) mutable -> V {
        V v_t = args7[0];
        V v_k = args7[1];
        V v_f = args7[2];
        (v_t = v_clamp({v_t}));
        return ((V(std::exp((((-v_k) * v_t)).number())) * V(std::cos((((v_f * v_PI) * v_t)).number()))) * (V(1) - ((v_t * v_t) * v_t)));
    });
    V v_tri = formula([=](Arguments args8) mutable -> V {
        V v_x = args8[0];
        return ((V(2) * V(std::abs(((V(2) * (v_x - V(std::floor(((v_x + V(0.5))).number()))))).number()))) - V(1));
    });
    V v_stg = formula([=](Arguments args9) mutable -> V {
        V v_p = args9[0];
        V v_k = args9[1];
        V v_spread = args9[2];
        return v_clamp({((v_p - (v_spread * v_k)) / (V(1) - v_spread))});
    });
    V v_ordLR = formula([=](Arguments args10) mutable -> V {
        V v_i = args10[0];
        V v_n = args10[1];
        return (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : V(0));
    });
    V v_ctr = formula([=](Arguments args11) mutable -> V {
        V v_g = args11[0];
        return (V(v_g[L"n"_k] > V(1)) ? (V(std::abs(((v_g[L"ci"_k] - ((v_g[L"n"_k] - V(1)) / V(2)))).number())) / ((v_g[L"n"_k] - V(1)) / V(2))) : V(0));
    });
    V v_sideOf = formula([=](Arguments args12) mutable -> V {
        V v_g = args12[0];
        return (V(v_g[L"n"_k] > V(1)) ? sign((v_g[L"ci"_k] - ((v_g[L"n"_k] - V(1)) / V(2)))) : V(0));
    });
    V v_isHex = formula([=](Arguments args13) mutable -> V {
        V v_c = args13[0];
        return ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c[L"length"_k] == V(4));})(V(v_c[L"length"_k] == V(7))) : t;})(([&](V t)->V{return bool(t) ? V(v_c[V(0)] == L"#"_v) : t;})(V(kindOf(v_c) == L"string"_v)));
    });
    V v_pick = formula([=](Arguments args14) mutable -> V {
        V v_cs = argsList(args14, 0);
        return ([&](V t)->V{return bool(t) ? t : L"#ffffff"_v;})(v_cs.invoke(L"find"_k, {v_isHex}));
    });
    V v_isBlank = formula([=](Arguments args15) mutable -> V {
        V v_ch = args15[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_layOf = formula([=](Arguments args16) mutable -> V {
        V v_it = args16[0];
        return ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k])[L"lay"_k];
    });
    V v_gpos = formula([=](Arguments args17) mutable -> V {
        V v_g = args17[0];
        V v_it = args17[1];
        return list({((v_g[L"x"_k] + ([&](V t)->V{return bool(t) ? t : V(0);})(v_g[L"vx"_k])) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])), ((v_g[L"y"_k] + ([&](V t)->V{return bool(t) ? t : V(0);})(v_g[L"vy"_k])) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]))});
    });
    V v_glyphs = formula([=](Arguments args18) mutable -> V {
        V v_it = args18[0];
        V v_fn = args18[1];
        v_it[L"charFns"_k].invoke(L"push"_k, {v_fn});
        return {};
    });
    V v_dirOf = formula([=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_salt = args19[1];
        return (V(root[L"r"_k]({(v_it[L"seed"_k] | V(0)), v_salt, V(5)}) < V(0.5)) ? (-V(1)) : V(1));
    });
    V v_mv = formula([=](Arguments args20) mutable -> V {
        V v_it = args20[0];
        V v_al = args20[1];
        V v_cr = args20[2];
        return (v_it[L"vertical"_k] ? record({{L"dx"_k, (-v_cr)}, {L"dy"_k, v_al}}) : record({{L"dx"_k, v_al}, {L"dy"_k, v_cr}}));
    });
    V v_alongW = formula([=](Arguments args21) mutable -> V {
        V v_g = args21[0];
        V v_it = args21[1];
        return (v_it[L"vertical"_k] ? (v_g[L"h"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k])) : (v_g[L"w"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k])));
    });
    V v_hotOf = formula([=](Arguments args22) mutable -> V {
        V v_env = args22[0];
        V v_it = args22[1];
        return (V(v_it[L"color"_k] == v_env[L"sc"_k][L"accent"_k]) ? v_pick({v_env[L"sc"_k][L"accent2"_k], v_env[L"sc"_k][L"fg"_k]}) : v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]}));
    });
    V v_noPieces = formula([=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        return ([&](V t)->V{return bool(t) ? t : V((v_it[L"dash"_k]).present());})(([&](V t)->V{return bool(t) ? t : V(!V(!v_it[L"pattern"_k]));})(([&](V t)->V{return bool(t) ? t : V(!V(!v_it[L"gradient"_k]));})(V(v_it[L"fill"_k] == V(false)))));
    });
    V v_inkW = formula([=](Arguments args24) mutable -> V {
        V v_g = args24[0];
        return (v_g[L"r90"_k] ? v_g[L"h"_k] : v_g[L"w"_k]);
    });
    V v_slotK = formula([=](Arguments args25) mutable -> V {
        V v_g = args25[0];
        V v_it = args25[1];
        return v_clamp({(v_inkW({v_g}) / maximum({V(1), (v_it[L"size"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_g[L"fs"_k]))})), V(0.3), V(1)});
    });
    bindFormula(v_lineInfo, [=](Arguments args26) mutable -> V {
        V v_it = args26[0];
        V v_lay = v_layOf({v_it});
        V v_L = list({});
        V sourceentry27 = v_lay;
        for(V entry27 : sourceentry27.each()){
            verifyBudget();
            V v_g = entry27;
            V item28 = v_gpos({v_g, v_it});
            V v_x = item28[0u];
            V v_y = item28[1u];
            V v_l = ([&](V t)->V{return bool(t) ? t : (v_L.at(v_g[L"li"_k]) = record({{L"x0"_k, v_x}, {L"y0"_k, v_y}, {L"x1"_k, v_x}, {L"y1"_k, v_y}}));})(v_L[v_g[L"li"_k]]);
            if(V(v_g[L"ci"_k] == V(0))){
                (v_l.at(L"x0"_k) = v_x);
                (v_l.at(L"y0"_k) = v_y);
            }
            (v_l.at(L"x1"_k) = v_x);
            (v_l.at(L"y1"_k) = v_y);
        }
        V sourceentry29 = v_L;
        for(V entry29 : sourceentry29.each()){
            verifyBudget();
            V v_l = entry29;
            if(v_l){
                (v_l.at(L"cx"_k) = ((v_l[L"x0"_k] + v_l[L"x1"_k]) / V(2)));
                (v_l.at(L"cy"_k) = ((v_l[L"y0"_k] + v_l[L"y1"_k]) / V(2)));
            }
        }
        return v_L;
    });
    v_reg({L"xeCenterDeal"_v, record({
        {L"name"_k, L"中央から配る"_v},
        {L"en"_k, L"Centre Deal"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"assemble"_v},
        {L"inDur"_k, formula([=](Arguments args30) mutable -> V {
            V v_dur = args30[0];
            return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args31) mutable -> V {
            V v_env = args31[0];
            V v_it = args31[1];
            V v_p = args31[2];
            V v_L = v_lineInfo({v_it});
            v_glyphs({v_it, formula([=](Arguments args32) mutable -> V {
                V v_i = args32[0];
                V v_g = args32[1];
                V v_q = v_stg({v_p, v_ctr({v_g}), V(0.45)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_l = v_L[v_g[L"li"_k]];
                V item33 = v_gpos({v_g, v_it});
                V v_gx = item33[0u];
                V v_gy = item33[1u];
                V v_e = v_oBack({v_q, V(1.25)});
                V v_k = (V(1) - v_e);
                return record({{L"dx"_k, ((v_l[L"cx"_k] - v_gx) * v_k)}, {L"dy"_k, ((v_l[L"cy"_k] - v_gy) * v_k)}, {L"rot"_k, ((v_sideOf({v_g}) * (V(1) - v_oCubic({v_q}))) * V(22))}, {L"s"_k, v_lerp({V(0.72), V(1), v_oCubic({v_q})})}, {L"a"_k, v_clamp({(v_q * V(5))})}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeEndsInward"_v, record({
        {L"name"_k, L"両端から"_v},
        {L"en"_k, L"Ends Inward"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"slice"_v},
        {L"inDur"_k, formula([=](Arguments args34) mutable -> V {
            V v_dur = args34[0];
            return v_clamp({(v_dur * V(0.42)), V(0.18), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args35) mutable -> V {
            V v_env = args35[0];
            V v_it = args35[1];
            V v_p = args35[2];
            V v_size = v_it[L"size"_k];
            v_glyphs({v_it, formula([=](Arguments args36) mutable -> V {
                V v_i = args36[0];
                V v_g = args36[1];
                V v_q = v_stg({v_p, (V(1) - v_ctr({v_g})), V(0.5)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_sd = v_sideOf({v_g});
                if(V(!v_sd)){
                    return record({{L"s"_k, v_lerp({V(1.9), V(1), v_oBack({v_q, V(1.4)})})}, {L"a"_k, v_clamp({(v_q * V(4))})}});
                }
                V v_k = (V(1) - v_oQuart({v_q}));
                V v_st = (V(1) + (v_k * V(0.7)));
                V v_o = v_mv({v_it, (((v_sd * v_k) * v_size) * V(1.7)), V(0)});
                (v_o.at(L"a"_k) = v_clamp({(v_q * V(4))}));
                if(v_it[L"vertical"_k]){
                    (v_o.at(L"sy"_k) = v_st);
                }else{
                    (v_o.at(L"sx"_k) = v_st);
                }
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"xeFillGaps"_v, record({
        {L"name"_k, L"隙間埋め"_v},
        {L"en"_k, L"Fill The Gaps"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args37) mutable -> V {
            V v_dur = args37[0];
            return v_clamp({(v_dur * V(0.46)), V(0.22), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args38) mutable -> V {
            V v_env = args38[0];
            V v_it = args38[1];
            V v_p = args38[2];
            V v_size = v_it[L"size"_k];
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_lay = v_layOf({v_it});
            V v_N = v_lay[L"N"_k];
            V v_t0 = formula([=](Arguments args39) mutable -> V {
                V v_i = args39[0];
                return (V(0.36) + (v_ordLR({v_i, v_N}) * V(0.34)));
            });
            V v_LAND = V(0.26);
            V v_fallen = formula([=](Arguments args40) mutable -> V {
                V v_j = args40[0];
                return (([&](V t)->V{return bool(t) ? V((v_lay[v_j][L"ci"_k] % V(2)) == V(1)) : t;})(([&](V t)->V{return bool(t) ? v_lay[v_j] : t;})(([&](V t)->V{return bool(t) ? V(v_j < v_N) : t;})(V(v_j >= V(0))))) ? (((v_p - v_t0({v_j})) - v_LAND) / V(0.2)) : (-V(1)));
            });
            v_glyphs({v_it, formula([=](Arguments args41) mutable -> V {
                V v_i = args41[0];
                V v_g = args41[1];
                V v_n = args41[2];
                if(V((v_g[L"ci"_k] % V(2)) == V(0))){
                    V v_q = v_clamp({((v_p - (v_ordLR({v_i, v_n}) * V(0.18))) / V(0.28))});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    V v_jolt = V(0);
                    V sourceentry42 = list({(v_i - V(1)), (v_i + V(1))});
                    for(V entry42 : sourceentry42.each()){
                        verifyBudget();
                        V v_j = entry42;
                        V v_v = v_fallen({v_j});
                        if(([&](V t)->V{return bool(t) ? V(v_v < V(1)) : t;})(V(v_v > V(0)))){
                            (v_jolt += (V(std::sin(((v_v * v_PI)).number())) * (V(1) - v_v)));
                        }
                    }
                    if(([&](V t)->V{return bool(t) ? V(!v_jolt) : t;})(V(v_q >= V(1)))){
                        return V(nullptr);
                    }
                    return record({{L"s"_k, v_lerp({V(0.82), V(1), v_oCubic({v_q})})}, {L"a"_k, v_E[L"inOutSine"_k]({v_q})}, {L"dy"_k, ((v_jolt * v_size) * V(0.09))}, {L"rot"_k, (v_jolt * ((v_g[L"ci"_k] % V(4)) ? V(3) : (-V(3))))}});
                }
                V v_u = ((v_p - v_t0({v_i})) / v_LAND);
                if(V(v_u <= V(0))){
                    return v_HIDE;
                }
                if(V(v_u < V(1))){
                    return record({{L"dy"_k, (((-(V(1) - v_iQuad({v_u}))) * v_size) * V(1.5))}, {L"a"_k, v_clamp({(v_u * V(5))})}});
                }
                V v_v = v_clamp({(((v_u - V(1)) * v_LAND) / V(0.14))});
                if(V(v_v >= V(1))){
                    return V(nullptr);
                }
                V v_sq = (V(1) - (V(0.2) * V(std::sin(((v_v * v_PI)).number()))));
                return record({{L"sy"_k, v_sq}, {L"sx"_k, (V(1) + ((V(1) - v_sq) * V(0.6)))}, {L"dy"_k, ((((V(1) - v_sq) * v_g[L"h"_k]) * v_isy) * V(0.5))}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeKanjiFirst"_v, record({
        {L"name"_k, L"漢字が先"_v},
        {L"en"_k, L"Kanji First"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"drop"_v},
        {L"inDur"_k, formula([=](Arguments args43) mutable -> V {
            V v_dur = args43[0];
            return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args44) mutable -> V {
            V v_env = args44[0];
            V v_it = args44[1];
            V v_p = args44[2];
            V v_size = v_it[L"size"_k];
            V v_lay = v_layOf({v_it});
            V v_chs = v_lay.invoke(L"map"_k, {formula([&](Arguments args45) mutable -> V {
                V v_g = args45[0];
                return v_g[L"ch"_k];
            })});
            V v_vis = v_chs.invoke(L"filter"_k, {formula([&](Arguments args46) mutable -> V {
                V v_c = args46[0];
                return V(!v_isBlank({v_c}));
            })})[L"length"_k];
            V v_heavy = v_chs.invoke(L"map"_k, {formula([&](Arguments args47) mutable -> V {
                V v_c = args47[0];
                return root[L"isKanji"_k]({v_c});
            })});
            V v_cnt = v_heavy.invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})})[L"length"_k];
            if(([&](V t)->V{return bool(t) ? t : V(v_cnt == v_vis);})(V(!v_cnt))){
                (v_heavy = v_chs.invoke(L"map"_k, {formula([&](Arguments args48) mutable -> V {
                    V v_c = args48[0];
                    V v_i = args48[1];
                    return ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : v_isBlank({v_chs[(v_i - V(1))]});})(V(v_lay[v_i][L"ci"_k] == V(0))) : t;})(V(!v_isBlank({v_c})));
                })}));
                (v_cnt = v_heavy.invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})})[L"length"_k]);
            }
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_cnt == v_vis);})(V(v_cnt <= V(1))) : t;})(V(v_vis > V(3)))){
                (v_heavy = v_chs.invoke(L"map"_k, {formula([&](Arguments args49) mutable -> V {
                    V v_c = args49[0];
                    V v_i = args49[1];
                    return V((v_lay[v_i][L"ci"_k] % V(3)) == V(0));
                })}));
            }
            v_glyphs({v_it, formula([=](Arguments args50) mutable -> V {
                V v_i = args50[0];
                V v_g = args50[1];
                V v_n = args50[2];
                if(v_heavy[v_i]){
                    V v_q = v_clamp({((v_p - (v_ordLR({v_i, v_n}) * V(0.22))) / V(0.42))});
                    if(V(v_q <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_q >= V(1))){
                        return V(nullptr);
                    }
                    V v_f = v_iQuad({v_clamp({(v_q / V(0.55))})});
                    V v_v = v_clamp({((v_q - V(0.55)) / V(0.45))});
                    return record({{L"dy"_k, ((((-(V(1) - v_f)) * v_size) * V(1.1)) - (((V(std::sin(((v_v * v_PI)).number())) * (V(1) - v_v)) * v_size) * V(0.1)))}, {L"s"_k, (v_lerp({V(1.55), V(1), v_f}) * (V(1) + ((V(0.08) * V(std::sin(((v_v * v_PI)).number()))) * (V(1) - v_v))))}, {L"a"_k, v_clamp({(v_q * V(6))})}});
                }
                V v_q = v_clamp({(((v_p - V(0.36)) - (v_ordLR({v_i, v_n}) * V(0.26))) / V(0.38))});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                return record({{L"dy"_k, (((V(1) - v_oCubic({v_q})) * v_size) * V(0.42))}, {L"a"_k, v_E[L"inOutSine"_k]({v_q})}, {L"s"_k, v_lerp({V(0.9), V(1), v_oCubic({v_q})})}});
            })});
            return {};
        })}
    })});
    V v_PERM3 = list({list({V(0), V(1), V(2)}), list({V(0), V(2), V(1)}), list({V(1), V(0), V(2)}), list({V(1), V(2), V(0)}), list({V(2), V(0), V(1)}), list({V(2), V(1), V(0)})});
    v_reg({L"xeTripleBeat"_v, record({
        {L"name"_k, L"三拍子"_v},
        {L"en"_k, L"Three Beats"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"flicker"_v},
        {L"minDur"_k, V(0.45)},
        {L"inDur"_k, formula([=](Arguments args51) mutable -> V {
            V v_dur = args51[0];
            return v_clamp({(v_dur * V(0.45)), V(0.24), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args52) mutable -> V {
            V v_env = args52[0];
            V v_it = args52[1];
            V v_p = args52[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_hot = v_hotOf({v_env, v_it});
            v_glyphs({v_it, formula([=](Arguments args53) mutable -> V {
                V v_i = args53[0];
                V v_g = args53[1];
                V v_n = args53[2];
                V v_grp = (V(v_n < V(3)) ? (v_i % V(3)) : v_PERM3[(root[L"h"_k]({v_seed, ((v_i / V(3)) | V(0)), V(41)}) % V(6))][(v_i % V(3))]);
                V v_u = (((v_p - V(0.03)) - (v_grp * V(0.31))) / V(0.3));
                if(V(v_u <= V(0))){
                    return v_HIDE;
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_k = V(std::pow(((V(1) - v_u)).number(), (V(3)).number()));
                V v_o = record({{L"s"_k, (V(1) + (V(0.5) * v_k))}, {L"dy"_k, (((-v_k) * v_it[L"size"_k]) * V(0.06))}});
                if(V(v_u < V(0.3))){
                    (v_o.at(L"color"_k) = v_hot);
                }
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"xeMarch"_v, record({
        {L"name"_k, L"行進"_v},
        {L"en"_k, L"March In"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args54) mutable -> V {
            V v_dur = args54[0];
            return v_clamp({(v_dur * V(0.5)), V(0.3), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V v_it = args55[1];
            V v_p = args55[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_it, V(11)});
            V v_STEPS = V(5);
            v_glyphs({v_it, formula([=](Arguments args56) mutable -> V {
                V v_i = args56[0];
                V v_g = args56[1];
                V v_n = args56[2];
                V v_lead = (V(v_dir > V(0)) ? (V(1) - v_ordLR({v_i, v_n})) : v_ordLR({v_i, v_n}));
                V v_q = v_clamp({((v_p * V(1.14)) - (v_lead * V(0.14)))});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_k = (v_q * v_STEPS);
                V v_fl = V(std::floor((v_k).number()));
                V v_fr = v_clamp({((v_k - v_fl) / V(0.62))});
                V v_prog = ((v_fl + v_ioCubic({v_fr})) / v_STEPS);
                V v_hop = V(std::sin(((v_fr * v_PI)).number()));
                V v_o = v_mv({v_it, (((v_dir * (V(1) - v_prog)) * v_size) * V(2.4)), V(0)});
                (v_o.at(L"dy"_k) -= ((v_hop * v_size) * V(0.13)));
                (v_o.at(L"rot"_k) = (((((v_fl + v_i) % V(2)) ? V(1) : (-V(1))) * v_hop) * V(10)));
                (v_o.at(L"a"_k) = v_clamp({(v_q * V(5))}));
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"xeBlockDrop"_v, record({
        {L"name"_k, L"落ちゲー"_v},
        {L"en"_k, L"Block Drop"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args57) mutable -> V {
            V v_dur = args57[0];
            return v_clamp({(v_dur * V(0.52)), V(0.3), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_it = args58[1];
            V v_p = args58[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = (v_it[L"size"_k] * V(0.44));
            V v_T = V(6);
            v_glyphs({v_it, formula([=](Arguments args59) mutable -> V {
                V v_i = args59[0];
                V v_g = args59[1];
                V v_n = args59[2];
                V v_d = (V(v_n > V(1)) ? (root[L"r"_k]({v_seed, v_i, V(51)}) * V(0.52)) : V(0));
                V v_u = ((v_p - v_d) / V(0.46));
                if(V(v_u <= V(0))){
                    return v_HIDE;
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_k = V(std::floor(((v_u * v_T)).number()));
                V v_sgn = (V(root[L"r"_k]({v_seed, v_i, V(52)}) < V(0.5)) ? (-V(1)) : V(1));
                return record({{L"dy"_k, ((-(v_T - v_k)) * v_step)}, {L"dx"_k, (V(v_k < V(2)) ? (v_sgn * v_step) : V(0))}, {L"rot"_k, (V(v_k < V(4)) ? (v_sgn * V(90)) : V(0))}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeArcToss"_v, record({
        {L"name"_k, L"放り投げ"_v},
        {L"en"_k, L"Arc Toss"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args60) mutable -> V {
            V v_dur = args60[0];
            return v_clamp({(v_dur * V(0.48)), V(0.24), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args61) mutable -> V {
            V v_env = args61[0];
            V v_it = args61[1];
            V v_p = args61[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_it, V(13)});
            V v_b = root[L"itemBox"_k]({v_it});
            V v_ox = (((V(v_dir > V(0)) ? v_b[L"x0"_k] : v_b[L"x1"_k]) - v_it[L"x"_k]) - ((v_dir * v_size) * V(0.8)));
            V v_oy = ((v_b[L"y1"_k] - v_it[L"y"_k]) + (v_size * V(1.6)));
            v_glyphs({v_it, formula([=](Arguments args62) mutable -> V {
                V v_i = args62[0];
                V v_g = args62[1];
                V v_n = args62[2];
                V v_q = v_stg({v_p, (V(v_dir > V(0)) ? v_ordLR({v_i, v_n}) : (V(1) - v_ordLR({v_i, v_n}))), V(0.5)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V item63 = v_gpos({v_g, v_it});
                V v_gx = item63[0u];
                V v_gy = item63[1u];
                V v_t = v_oCubic({v_q});
                V v_h = ((v_size * V(1.7)) + (V(std::abs(((v_gx - v_ox)).number())) * V(0.18)));
                return record({{L"dx"_k, ((v_ox - v_gx) * (V(1) - v_t))}, {L"dy"_k, (((v_oy - v_gy) * (V(1) - v_t)) - (((V(4) * v_h) * v_t) * (V(1) - v_t)))}, {L"rot"_k, (((-v_dir) * (V(1) - v_t)) * V(210))}, {L"s"_k, v_lerp({V(0.45), V(1), v_t})}, {L"a"_k, v_clamp({(v_q * V(5))})}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeOrbitIn"_v, record({
        {L"name"_k, L"小回り"_v},
        {L"en"_k, L"Small Orbit"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"spin"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args64) mutable -> V {
            V v_dur = args64[0];
            return v_clamp({(v_dur * V(0.48)), V(0.24), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args65) mutable -> V {
            V v_env = args65[0];
            V v_it = args65[1];
            V v_p = args65[2];
            V v_size = v_it[L"size"_k];
            v_glyphs({v_it, formula([=](Arguments args66) mutable -> V {
                V v_i = args66[0];
                V v_g = args66[1];
                V v_n = args66[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.4)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_k = (V(1) - v_oCubic({v_q}));
                V v_ang = (((-v_PI) / V(2)) + (((((v_i % V(2)) ? V(1) : (-V(1))) * v_k) * v_TAU) * V(1.2)));
                V v_r = ((v_size * V(0.95)) * v_k);
                return record({{L"dx"_k, (V(std::cos((v_ang).number())) * v_r)}, {L"dy"_k, (V(std::sin((v_ang).number())) * v_r)}, {L"s"_k, v_lerp({V(0.6), V(1), v_oCubic({v_q})})}, {L"a"_k, v_clamp({(v_q * V(4))})}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeRicochet"_v, record({
        {L"name"_k, L"跳ね返り"_v},
        {L"en"_k, L"Ricochet"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args67) mutable -> V {
            V v_dur = args67[0];
            return v_clamp({(v_dur * V(0.48)), V(0.24), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args68) mutable -> V {
            V v_env = args68[0];
            V v_it = args68[1];
            V v_p = args68[2];
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_it, V(17)});
            v_glyphs({v_it, formula([=](Arguments args69) mutable -> V {
                V v_i = args69[0];
                V v_g = args69[1];
                V v_n = args69[2];
                V v_q = v_stg({v_p, (V(v_dir > V(0)) ? (V(1) - v_ordLR({v_i, v_n})) : v_ordLR({v_i, v_n})), V(0.45)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_k = V(std::pow(((V(1) - v_q)).number(), (V(1.5)).number()));
                V v_w = v_tri({((v_q * V(2.5)) + ((v_i % V(2)) * V(0.5)))});
                V v_o = v_mv({v_it, (((v_dir * v_k) * v_size) * V(3.2)), (((v_w * v_size) * V(0.95)) * (V(1) - v_q))});
                (v_o.at(L"rot"_k) = ((v_w * V(14)) * (V(1) - v_q)));
                (v_o.at(L"a"_k) = v_clamp({(v_q * V(6))}));
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"xeLeapfrog"_v, record({
        {L"name"_k, L"馬跳び"_v},
        {L"en"_k, L"Leapfrog"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.55)},
        {L"maxChars"_k, V(14)},
        {L"inDur"_k, formula([=](Arguments args70) mutable -> V {
            V v_dur = args70[0];
            V v_n = args70[1];
            return v_clamp({(V(0.25) + (v_n * V(0.05))), V(0.3), maximum({V(0.3), minimum({V(1), (v_dur * V(0.55))})})});
        })},
        {L"apply"_k, formula([=](Arguments args71) mutable -> V {
            V v_env = args71[0];
            V v_it = args71[1];
            V v_p = args71[2];
            V v_size = v_it[L"size"_k];
            V v_lay = v_layOf({v_it});
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_glyphs({v_it, formula([=](Arguments args72) mutable -> V {
                V v_i = args72[0];
                V v_g = args72[1];
                V v_n = args72[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.72)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V item73 = v_gpos({v_g, v_it});
                V v_gx = item73[0u];
                V v_gy = item73[1u];
                V v_pg = (V(v_g[L"ci"_k] > V(0)) ? v_lay[(v_i - V(1))] : V(nullptr));
                V item74 = (v_pg ? v_gpos({v_pg, v_it}) : (v_it[L"vertical"_k] ? list({v_gx, (v_gy - v_alongW({v_g, v_it}))}) : list({(v_gx - v_alongW({v_g, v_it})), v_gy})));
                V v_px = item74[0u];
                V v_py = item74[1u];
                V v_t = v_ioCubic({v_clamp({(v_q / V(0.8))})});
                V v_hop = ((V(std::sin(((v_t * v_PI)).number())) * v_size) * V(0.85));
                V v_v = v_clamp({((v_q - V(0.8)) / V(0.2))});
                V v_sq = (V(1) - (V(0.16) * V(std::sin(((v_v * v_PI)).number()))));
                V v_o = record({{L"dx"_k, ((v_px - v_gx) * (V(1) - v_t))}, {L"dy"_k, ((v_py - v_gy) * (V(1) - v_t))}, {L"a"_k, v_clamp({(v_q * V(8))})}, {L"sy"_k, v_sq}, {L"sx"_k, (V(1) + ((V(1) - v_sq) * V(0.5)))}});
                if(v_it[L"vertical"_k]){
                    (v_o.at(L"dx"_k) += v_hop);
                }else{
                    (v_o.at(L"dy"_k) += ((-v_hop) + ((((V(1) - v_sq) * v_g[L"h"_k]) * v_isy) * V(0.5))));
                }
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"xeCeilingFall"_v, record({
        {L"name"_k, L"天井から"_v},
        {L"en"_k, L"Off The Ceiling"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"drop"_v},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args75) mutable -> V {
            V v_dur = args75[0];
            return v_clamp({(v_dur * V(0.52)), V(0.3), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args76) mutable -> V {
            V v_env = args76[0];
            V v_it = args76[1];
            V v_p = args76[2];
            V v_size = v_it[L"size"_k];
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_up = ((v_size * V(1.2)) * v_isy);
            v_glyphs({v_it, formula([=](Arguments args77) mutable -> V {
                V v_i = args77[0];
                V v_g = args77[1];
                V v_n = args77[2];
                V v_qa = v_clamp({((v_p - (v_ordLR({v_i, v_n}) * V(0.14))) / V(0.14))});
                if(V(v_qa <= V(0))){
                    return v_HIDE;
                }
                V v_u = v_clamp({(((v_p - V(0.3)) - (v_ordLR({v_i, v_n}) * V(0.38))) / V(0.32))});
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_f = v_iQuad({v_clamp({(v_u / V(0.72))})});
                V v_v = v_clamp({((v_u - V(0.72)) / V(0.28))});
                V v_sq = (V(1) - (V(0.18) * V(std::sin(((v_v * v_PI)).number()))));
                return record({{L"dy"_k, (((-(V(1) - v_f)) * v_up) + ((((V(1) - v_sq) * v_g[L"h"_k]) * v_isy) * V(0.5)))}, {L"rot"_k, (V(180) * (V(1) - v_ioCubic({v_clamp({(v_u / V(0.72))})})))}, {L"a"_k, (v_qa * v_lerp({V(0.6), V(1), v_clamp({(v_u * V(4))})}))}, {L"sy"_k, v_sq}, {L"sx"_k, (V(1) + ((V(1) - v_sq) * V(0.5)))}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeChainBump"_v, record({
        {L"name"_k, L"玉突き"_v},
        {L"en"_k, L"Chain Bump"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"pop"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args78) mutable -> V {
            V v_dur = args78[0];
            return v_clamp({(v_dur * V(0.46)), V(0.24), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args79) mutable -> V {
            V v_env = args79[0];
            V v_it = args79[1];
            V v_p = args79[2];
            V v_size = v_it[L"size"_k];
            V v_HIT = V(0.26);
            v_glyphs({v_it, formula([=](Arguments args80) mutable -> V {
                V v_i = args80[0];
                V v_g = args80[1];
                V v_last = ([&](V t)->V{return bool(t) ? V(v_g[L"n"_k] > V(1)) : t;})(V(v_g[L"ci"_k] == (v_g[L"n"_k] - V(1))));
                if(V(v_g[L"ci"_k] == V(0))){
                    if(V(v_p < v_HIT)){
                        V v_o = v_mv({v_it, (((-(V(1) - v_iQuad({(v_p / v_HIT)}))) * v_size) * V(3)), V(0)});
                        (v_o.at(L"a"_k) = v_clamp({(v_p * V(9))}));
                        return v_o;
                    }
                    V v_v = v_clamp({((v_p - v_HIT) / V(0.3))});
                    return v_mv({v_it, ((((-V(std::sin(((v_v * v_PI)).number()))) * (V(1) - v_v)) * v_size) * V(0.22)), V(0)});
                }
                V v_t = (v_HIT + ((V(v_g[L"n"_k] > V(1)) ? ((v_g[L"ci"_k] - V(1)) / maximum({V(1), (v_g[L"n"_k] - V(1))})) : V(0)) * V(0.42)));
                V v_v = ((v_p - v_t) / (V(1) - v_t));
                if(V(v_v <= V(0))){
                    return v_HIDE;
                }
                if(V(v_v >= V(1))){
                    return V(nullptr);
                }
                V v_o = v_mv({v_it, (((V(std::sin(((minimum({V(1), (v_v * V(1.6))}) * v_PI)).number())) * (V(1) - v_v)) * v_size) * (v_last ? V(0.9) : V(0.34))), V(0)});
                (v_o.at(L"a"_k) = v_clamp({(v_v * V(9))}));
                (v_o.at(L"s"_k) = (V(1) + (V(0.22) * V(std::pow(((V(1) - v_v)).number(), (V(4)).number())))));
                if(v_last){
                    (v_o.at(L"rot"_k) = ((V(std::sin(((minimum({V(1), (v_v * V(1.6))}) * v_PI)).number())) * (V(1) - v_v)) * V(16)));
                }
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"xeVanishPoint"_v, record({
        {L"name"_k, L"消失点から"_v},
        {L"en"_k, L"Vanishing Point"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"zoom"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args81) mutable -> V {
            V v_dur = args81[0];
            return v_clamp({(v_dur * V(0.48)), V(0.24), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args82) mutable -> V {
            V v_env = args82[0];
            V v_it = args82[1];
            V v_p = args82[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_b = root[L"itemBox"_k]({v_it});
            V v_vx = ((v_b[L"cx"_k] - v_it[L"x"_k]) + (v_dirOf({v_it, V(19)}) * minimum({(v_env[L"W"_k] * V(0.12)), (v_b[L"w"_k] * V(0.3))})));
            V v_vy = ((v_b[L"cy"_k] - v_it[L"y"_k]) - minimum({(v_env[L"H"_k] * V(0.3)), maximum({(v_it[L"size"_k] * V(2.2)), (v_b[L"h"_k] * V(1.4))})}));
            v_glyphs({v_it, formula([=](Arguments args83) mutable -> V {
                V v_i = args83[0];
                V v_g = args83[1];
                V v_n = args83[2];
                V v_q = v_stg({v_p, (V(v_n > V(1)) ? root[L"r"_k]({v_seed, v_i, V(23)}) : V(0)), V(0.42)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V item84 = v_gpos({v_g, v_it});
                V v_gx = item84[0u];
                V v_gy = item84[1u];
                V v_k = maximum({V(0.03), (V(std::pow((v_q).number(), (V(2.2)).number())) * (V(1) + (V(0.12) * V(std::sin(((v_q * v_PI)).number())))))});
                return record({{L"dx"_k, ((v_vx - v_gx) * (V(1) - v_k))}, {L"dy"_k, ((v_vy - v_gy) * (V(1) - v_k))}, {L"s"_k, v_k}, {L"a"_k, v_clamp({(v_q * V(3))})}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeInchworm"_v, record({
        {L"name"_k, L"尺取り"_v},
        {L"en"_k, L"Inchworm"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args85) mutable -> V {
            V v_dur = args85[0];
            return v_clamp({(v_dur * V(0.48)), V(0.24), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args86) mutable -> V {
            V v_env = args86[0];
            V v_it = args86[1];
            V v_p = args86[2];
            V v_lay = v_layOf({v_it});
            v_glyphs({v_it, formula([=](Arguments args87) mutable -> V {
                V v_i = args87[0];
                V v_g = args87[1];
                V v_n = args87[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.66)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V item88 = v_gpos({v_g, v_it});
                V v_gx = item88[0u];
                V v_gy = item88[1u];
                V v_aw = maximum({V(1), v_alongW({v_g, v_it})});
                V v_pg = (V(v_g[L"ci"_k] > V(0)) ? v_lay[(v_i - V(1))] : V(nullptr));
                V v_dist = v_aw;
                if(v_pg){
                    V item89 = v_gpos({v_pg, v_it});
                    V v_px = item89[0u];
                    V v_py = item89[1u];
                    (v_dist = (v_it[L"vertical"_k] ? (v_gy - v_py) : (v_gx - v_px)));
                }
                (v_dist = v_clamp({v_dist, (v_aw * V(0.4)), (v_aw * V(2.2))}));
                V v_e1 = v_oCubic({v_clamp({(v_q / V(0.5))})});
                V v_e2 = v_ioCubic({v_clamp({((v_q - V(0.5)) / V(0.5))})});
                V v_len = (V(v_q < V(0.5)) ? (v_dist * v_e1) : (v_dist * (V(1) - v_e2)));
                V v_mid = (V(v_q < V(0.5)) ? ((-v_dist) + (v_len / V(2))) : ((-v_len) / V(2)));
                V v_o = v_mv({v_it, v_mid, V(0)});
                V v_st = (V(1) + (v_len / v_aw));
                if(v_it[L"vertical"_k]){
                    (v_o.at(L"sy"_k) = v_st);
                    (v_o.at(L"sx"_k) = (V(1) / V(std::pow((v_st).number(), (V(0.25)).number()))));
                }else{
                    (v_o.at(L"sx"_k) = v_st);
                    (v_o.at(L"sy"_k) = (V(1) / V(std::pow((v_st).number(), (V(0.25)).number()))));
                }
                (v_o.at(L"a"_k) = v_clamp({(v_q * V(8))}));
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"xeSwingDoor"_v, record({
        {L"name"_k, L"ドア開き"_v},
        {L"en"_k, L"Swing Doors"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"spin"_v},
        {L"inDur"_k, formula([=](Arguments args90) mutable -> V {
            V v_dur = args90[0];
            return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args91) mutable -> V {
            V v_env = args91[0];
            V v_it = args91[1];
            V v_p = args91[2];
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_glyphs({v_it, formula([=](Arguments args92) mutable -> V {
                V v_i = args92[0];
                V v_g = args92[1];
                V v_n = args92[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_th = ((V(88) * v_DEG) * v_spring({v_q, V(3.2), V(2.5)}));
                V v_c = maximum({V(0.03), V(std::cos((v_th).number()))});
                V v_far = (V(1) + (V(0.16) * V(std::abs((V(std::sin((v_th).number()))).number()))));
                V v_hinge = ((v_i % V(2)) ? V(1) : (-V(1)));
                V v_a = v_clamp({(v_q * V(6))});
                return (v_it[L"vertical"_k] ? record({{L"sy"_k, v_c}, {L"sx"_k, v_far}, {L"dy"_k, ((((v_hinge * (V(1) - v_c)) * v_g[L"h"_k]) * v_isy) / V(2))}, {L"a"_k, v_a}}) : record({{L"sx"_k, v_c}, {L"sy"_k, v_far}, {L"dx"_k, ((((v_hinge * (V(1) - v_c)) * v_g[L"w"_k]) * v_isx) / V(2))}, {L"a"_k, v_a}}));
            })});
            return {};
        })}
    })});
    v_reg({L"xeSkewFlap"_v, record({
        {L"name"_k, L"はためき"_v},
        {L"en"_k, L"Flutter"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"inDur"_k, formula([=](Arguments args93) mutable -> V {
            V v_dur = args93[0];
            return v_clamp({(v_dur * V(0.46)), V(0.2), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args94) mutable -> V {
            V v_env = args94[0];
            V v_it = args94[1];
            V v_p = args94[2];
            v_glyphs({v_it, formula([=](Arguments args95) mutable -> V {
                V v_i = args95[0];
                V v_g = args95[1];
                V v_n = args95[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.42)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_s = (v_spring({v_q, V(2.6), V(3.4)}) * ((v_i % V(2)) ? V(1) : (-V(1))));
                return record({{L"skew"_k, (v_s * V(46))}, {L"sx"_k, (V(1) - (V(0.45) * V(std::abs((v_s).number()))))}, {L"a"_k, v_clamp({(v_q * V(5))})}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeGlyphCurtain"_v, record({
        {L"name"_k, L"字ごと開帳"_v},
        {L"en"_k, L"Glyph Curtains"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args96) mutable -> V {
            V v_dur = args96[0];
            return v_clamp({(v_dur * V(0.44)), V(0.18), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args97) mutable -> V {
            V v_env = args97[0];
            V v_it = args97[1];
            V v_p = args97[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            v_glyphs({v_it, formula([=](Arguments args98) mutable -> V {
                V v_i = args98[0];
                V v_g = args98[1];
                V v_n = args98[2];
                V v_q = v_stg({v_p, (V(v_n > V(1)) ? ((v_ordLR({v_i, v_n}) * V(0.6)) + (root[L"r"_k]({v_seed, v_i, V(29)}) * V(0.4))) : V(0)), V(0.5)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_k = (V(0.02) + (V(0.8) * v_ioCubic({v_q})));
                V v_st = v_lerp({V(1.3), V(1), v_oCubic({v_q})});
                return (v_it[L"vertical"_k] ? record({{L"clipY"_k, list({(-v_k), v_k})}, {L"clipX"_k, list({(-V(2)), V(2)})}, {L"sy"_k, v_st}}) : record({{L"clipX"_k, list({(-v_k), v_k})}, {L"clipY"_k, list({(-V(2)), V(2)})}, {L"sx"_k, v_st}}));
            })});
            return {};
        })}
    })});
    v_reg({L"xeCellSlide"_v, record({
        {L"name"_k, L"互い違い窓"_v},
        {L"en"_k, L"Alternating Windows"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"wipe"_v},
        {L"inDur"_k, formula([=](Arguments args99) mutable -> V {
            V v_dur = args99[0];
            return v_clamp({(v_dur * V(0.44)), V(0.18), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args100) mutable -> V {
            V v_env = args100[0];
            V v_it = args100[1];
            V v_p = args100[2];
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_glyphs({v_it, formula([=](Arguments args101) mutable -> V {
                V v_i = args101[0];
                V v_g = args101[1];
                V v_n = args101[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.5)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_off = ((((v_i % V(2)) ? V(1) : (-V(1))) * (V(1) - v_oQuart({v_q}))) * V(1.15));
                return (v_it[L"vertical"_k] ? record({{L"dx"_k, ((v_off * v_g[L"w"_k]) * v_isx)}, {L"clipX"_k, list({((-V(0.62)) - v_off), (V(0.62) - v_off)})}, {L"clipY"_k, list({(-V(2)), V(2)})}}) : record({{L"dy"_k, ((v_off * v_g[L"h"_k]) * v_isy)}, {L"clipY"_k, list({((-V(0.62)) - v_off), (V(0.62) - v_off)})}, {L"clipX"_k, list({(-V(2)), V(2)})}}));
            })});
            return {};
        })}
    })});
    v_reg({L"xeGearTick"_v, record({
        {L"name"_k, L"歯車"_v},
        {L"en"_k, L"Gear Tick"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"spin"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args102) mutable -> V {
            V v_dur = args102[0];
            return v_clamp({(v_dur * V(0.5)), V(0.28), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args103) mutable -> V {
            V v_env = args103[0];
            V v_it = args103[1];
            V v_p = args103[2];
            V v_T = V(5);
            v_glyphs({v_it, formula([=](Arguments args104) mutable -> V {
                V v_i = args104[0];
                V v_g = args104[1];
                V v_n = args104[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.12)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_k = (v_q * v_T);
                V v_fl = V(std::floor((v_k).number()));
                V v_e = ((v_fl + v_oBack({((v_k - v_fl) / V(0.45)), V(2.2)})) / v_T);
                return record({{L"rot"_k, ((((v_i % V(2)) ? V(1) : (-V(1))) * V(150)) * (V(1) - v_e))}, {L"s"_k, v_lerp({V(0.5), V(1), v_e})}, {L"a"_k, v_clamp({(v_q * V(6))})}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeCoinToss"_v, record({
        {L"name"_k, L"コイントス"_v},
        {L"en"_k, L"Coin Toss"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"spin"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args105) mutable -> V {
            V v_dur = args105[0];
            return v_clamp({(v_dur * V(0.5)), V(0.26), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args106) mutable -> V {
            V v_env = args106[0];
            V v_it = args106[1];
            V v_p = args106[2];
            V v_size = v_it[L"size"_k];
            v_glyphs({v_it, formula([=](Arguments args107) mutable -> V {
                V v_i = args107[0];
                V v_g = args107[1];
                V v_n = args107[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.5)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_c = V(std::cos(((((V(1) - v_q) * v_TAU) * V(1.5))).number()));
                return record({{L"dy"_k, (((((-V(4)) * v_size) * V(1.15)) * v_q) * (V(1) - v_q))}, {L"sy"_k, ((V(v_c < V(0)) ? (-V(1)) : V(1)) * maximum({V(0.04), V(std::abs((v_c).number()))}))}, {L"a"_k, v_clamp({(v_q * V(7))})}, {L"s"_k, v_lerp({V(0.8), V(1), v_q})}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeBellows"_v, record({
        {L"name"_k, L"蛇腹のばし"_v},
        {L"en"_k, L"Bellows"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stretch"_v},
        {L"inDur"_k, formula([=](Arguments args108) mutable -> V {
            V v_dur = args108[0];
            return v_clamp({(v_dur * V(0.45)), V(0.2), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args109) mutable -> V {
            V v_env = args109[0];
            V v_it = args109[1];
            V v_p = args109[2];
            V v_L = v_lineInfo({v_it});
            V v_a = v_clamp({(v_p * V(6))});
            v_glyphs({v_it, formula([=](Arguments args110) mutable -> V {
                V v_i = args110[0];
                V v_g = args110[1];
                V v_q = v_stg({v_p, (V(v_g[L"n"_k] > V(1)) ? (v_g[L"ci"_k] / (v_g[L"n"_k] - V(1))) : V(0)), V(0.28)});
                if(V(v_q >= V(1))){
                    return (V(v_a < V(1)) ? record({{L"a"_k, v_a}}) : V(nullptr));
                }
                V v_e = v_oBack({v_q, V(1.3)});
                V v_k = (V(1) - v_e);
                V v_l = v_L[v_g[L"li"_k]];
                V item111 = v_gpos({v_g, v_it});
                V v_gx = item111[0u];
                V v_gy = item111[1u];
                V v_thin = maximum({V(0.12), v_lerp({V(0.12), V(1), v_e})});
                V v_o = record({{L"dx"_k, (((v_l[L"x0"_k] - v_gx) * v_k) * V(0.9))}, {L"dy"_k, (((v_l[L"y0"_k] - v_gy) * v_k) * V(0.9))}, {L"a"_k, v_a}});
                if(v_it[L"vertical"_k]){
                    (v_o.at(L"sy"_k) = v_thin);
                    (v_o.at(L"rot"_k) = ((((v_g[L"ci"_k] % V(2)) ? V(1) : (-V(1))) * V(22)) * v_k));
                }else{
                    (v_o.at(L"sx"_k) = v_thin);
                    (v_o.at(L"skew"_k) = ((((v_g[L"ci"_k] % V(2)) ? V(1) : (-V(1))) * V(38)) * v_k));
                }
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"xeUnevenScale"_v, record({
        {L"name"_k, L"背くらべ"_v},
        {L"en"_k, L"Size Sort"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"pop"_v},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args112) mutable -> V {
            V v_dur = args112[0];
            return v_clamp({(v_dur * V(0.48)), V(0.24), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args113) mutable -> V {
            V v_env = args113[0];
            V v_it = args113[1];
            V v_p = args113[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_a = v_clamp({(v_p * V(5))});
            v_glyphs({v_it, formula([=](Arguments args114) mutable -> V {
                V v_i = args114[0];
                V v_g = args114[1];
                V v_n = args114[2];
                V v_v = v_clamp({(((v_p - V(0.2)) - (v_ordLR({v_i, v_n}) * V(0.4))) / V(0.4))});
                if(V(v_v >= V(1))){
                    return V(nullptr);
                }
                V v_r = root[L"r"_k]({v_seed, v_i, V(33)});
                V v_s0 = (((v_i + (v_seed & V(1))) % V(2)) ? v_lerp({V(0.35), V(0.65), v_r}) : v_lerp({V(1.3), V(1.6), v_r}));
                V v_s = (V(1) + ((v_s0 - V(1)) * v_spring({v_v, V(3), V(2.5)})));
                return (v_it[L"vertical"_k] ? record({{L"s"_k, v_s}, {L"a"_k, v_a}}) : record({{L"s"_k, v_s}, {L"a"_k, v_a}, {L"dy"_k, ((((V(1) - v_s) * v_g[L"h"_k]) * v_isy) * V(0.36))}}));
            })});
            return {};
        })}
    })});
    v_reg({L"xeRedact"_v, record({
        {L"name"_k, L"伏せ字めくり"_v},
        {L"en"_k, L"Redacted"_v},
        {L"tags"_k, list({L"glitch"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"scramble"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, formula([=](Arguments args115) mutable -> V {
            V v_dur = args115[0];
            return v_clamp({(v_dur * V(0.5)), V(0.28), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args116) mutable -> V {
            V v_env = args116[0];
            V v_it = args116[1];
            V v_p = args116[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            v_glyphs({v_it, formula([=](Arguments args117) mutable -> V {
                V v_i = args117[0];
                V v_g = args117[1];
                V v_n = args117[2];
                V v_qa = v_clamp({((v_p - (v_ordLR({v_i, v_n}) * V(0.16))) / V(0.1))});
                if(V(v_qa <= V(0))){
                    return v_HIDE;
                }
                V v_u = (((v_p - V(0.3)) - ((V(v_n > V(1)) ? root[L"r"_k]({v_seed, v_i, V(37)}) : V(0)) * V(0.5))) / V(0.2));
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_k = v_slotK({v_g, v_it});
                if(V(v_u < V(0.5))){
                    V v_c = (V(v_u <= V(0)) ? V(1) : maximum({V(0.05), V(std::cos(((v_u * v_PI)).number()))}));
                    return (([&](V t)->V{return bool(t) ? V(!v_g[L"r90"_k]) : t;})(v_it[L"vertical"_k]) ? record({{L"ch"_k, L"■"_v}, {L"sx"_k, v_k}, {L"sy"_k, (v_c * v_oBack({v_qa, V(2)}))}}) : record({{L"ch"_k, L"■"_v}, {L"sx"_k, (v_k * v_c)}, {L"s"_k, v_oBack({v_qa, V(2)})}}));
                }
                V v_c = maximum({V(0.05), V(std::sin((((v_u - V(0.5)) * v_PI)).number()))});
                return (([&](V t)->V{return bool(t) ? V(!v_g[L"r90"_k]) : t;})(v_it[L"vertical"_k]) ? record({{L"sy"_k, v_c}}) : record({{L"sx"_k, v_c}}));
            })});
            return {};
        })}
    })});
    v_reg({L"xeBlanks"_v, record({
        {L"name"_k, L"空欄埋め"_v},
        {L"en"_k, L"Fill Blanks"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"type"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, formula([=](Arguments args118) mutable -> V {
            V v_dur = args118[0];
            return v_clamp({(v_dur * V(0.5)), V(0.28), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args119) mutable -> V {
            V v_env = args119[0];
            V v_it = args119[1];
            V v_p = args119[2];
            V v_sub = v_pick({v_env[L"sc"_k][L"sub"_k], v_env[L"sc"_k][L"fg"_k]});
            v_glyphs({v_it, formula([=](Arguments args120) mutable -> V {
                V v_i = args120[0];
                V v_g = args120[1];
                V v_n = args120[2];
                V v_qa = v_clamp({(v_p / V(0.16))});
                if(V(v_qa <= V(0))){
                    return v_HIDE;
                }
                V v_u = (((v_p - V(0.24)) - (v_ordLR({v_i, v_n}) * V(0.5))) / V(0.26));
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                if(V(v_u <= V(0))){
                    return record({{L"ch"_k, L"□"_v}, {L"sx"_k, v_slotK({v_g, v_it})}, {L"a"_k, (V(0.75) * v_qa)}, {L"s"_k, v_lerp({V(0.8), V(0.94), v_oCubic({v_qa})})}, {L"color"_k, v_sub}});
                }
                return record({{L"s"_k, v_lerp({V(0.45), V(1), v_oBack({v_u, V(2.4)})})}, {L"a"_k, v_clamp({(V(0.4) + (v_u * V(3)))})}, {L"dy"_k, (((-(V(1) - v_oCubic({v_u}))) * v_it[L"size"_k]) * V(0.12))}});
            })});
            return {};
        })}
    })});
    v_reg({L"xeCloneMorph"_v, record({
        {L"name"_k, L"分身から"_v},
        {L"en"_k, L"Clones"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"scramble"_v},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, formula([=](Arguments args121) mutable -> V {
            V v_dur = args121[0];
            return v_clamp({(v_dur * V(0.5)), V(0.28), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args122) mutable -> V {
            V v_env = args122[0];
            V v_it = args122[1];
            V v_p = args122[2];
            V v_lay = v_layOf({v_it});
            V v_first = v_lay.invoke(L"find"_k, {formula([&](Arguments args123) mutable -> V {
                V v_g = args123[0];
                return V(!v_isBlank({v_g[L"ch"_k]}));
            })});
            if(V(!v_first)){
                return V{};
            }
            V item124 = v_gpos({v_first, v_it});
            V v_fx = item124[0u];
            V v_fy = item124[1u];
            V v_fw = maximum({V(1), v_inkW({v_first})});
            v_glyphs({v_it, formula([=](Arguments args125) mutable -> V {
                V v_i = args125[0];
                V v_g = args125[1];
                V v_n = args125[2];
                if(v_isBlank({v_g[L"ch"_k]})){
                    return V(nullptr);
                }
                V v_lead = V(v_g[L"i"_k] == v_first[L"i"_k]);
                V v_qa = (v_lead ? v_clamp({(v_p / V(0.12))}) : v_stg({v_clamp({(v_p / V(0.34))}), v_ordLR({v_i, v_n}), V(0.55)}));
                if(V(v_qa <= V(0))){
                    return v_HIDE;
                }
                if(v_lead){
                    return (V(v_qa < V(1)) ? record({{L"s"_k, v_oBack({v_qa, V(2.2)})}, {L"a"_k, v_clamp({(v_qa * V(3))})}}) : V(nullptr));
                }
                V v_u = (((v_p - V(0.4)) - (v_ordLR({v_i, v_n}) * V(0.4))) / V(0.2));
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_sq = (V(v_u > V(0)) ? (V(1) - (V(0.55) * V(std::sin(((v_u * v_PI)).number())))) : V(1));
                if(V(v_u < V(0.5))){
                    V item126 = v_gpos({v_g, v_it});
                    V v_gx = item126[0u];
                    V v_gy = item126[1u];
                    V v_k = (V(1) - v_oCubic({v_qa}));
                    return record({{L"ch"_k, v_first[L"ch"_k]}, {L"dx"_k, ((v_fx - v_gx) * v_k)}, {L"dy"_k, ((v_fy - v_gy) * v_k)}, {L"sx"_k, v_clamp({(v_inkW({v_g}) / v_fw), V(0.35), V(1)})}, {L"sy"_k, v_sq}, {L"a"_k, V(0.5)}});
                }
                return record({{L"sy"_k, v_sq}, {L"a"_k, v_lerp({V(0.5), V(1), v_clamp({((v_u - V(0.5)) * V(4))})})}});
            })});
            return {};
        })}
    })});
    V v_softIn = formula([=](Arguments args127) mutable -> V {
        V v_it = args127[0];
        V v_p = args127[1];
        V v_spread = args127[2];
        V v_fn = args127[3];
        return v_glyphs({v_it, formula([=](Arguments args128) mutable -> V {
            V v_i = args128[0];
            V v_g = args128[1];
            V v_n = args128[2];
            V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), v_spread});
            if(V(v_q <= V(0))){
                return v_HIDE;
            }
            if(V(v_q >= V(1))){
                return V(nullptr);
            }
            return v_fn({v_q, v_i, v_g});
        })});
    });
    v_reg({L"xePieceRain"_v, record({
        {L"name"_k, L"画の雨"_v},
        {L"en"_k, L"Stroke Rain"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"assemble"_v},
        {L"pieces"_k, V(true)},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, formula([=](Arguments args129) mutable -> V {
            V v_dur = args129[0];
            return v_clamp({(v_dur * V(0.5)), V(0.28), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args130) mutable -> V {
            V v_env = args130[0];
            V v_it = args130[1];
            V v_p = args130[2];
            if(V(v_p >= V(1))){
                return V{};
            }
            V v_size = v_it[L"size"_k];
            V v_N = maximum({V(1), v_layOf({v_it})[L"N"_k]});
            if(v_noPieces({v_it})){
                v_softIn({v_it, v_p, V(0.5), formula([=](Arguments args131) mutable -> V {
                    V v_q = args131[0];
                    return record({{L"dy"_k, (((-(V(1) - v_iQuad({v_q}))) * v_size) * V(1.3))}, {L"a"_k, v_clamp({(v_q * V(4))})}, {L"sy"_k, (V(1) + ((V(1) - v_q) * V(0.4)))}});
                })});
                return V{};
            }
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args132) mutable -> V {
                V v_ci = args132[0];
                V v_pj = args132[1];
                V v_pc = args132[2];
                V v_gq = v_stg({v_p, v_ordLR({v_ci, v_N}), V(0.5)});
                V v_u = v_clamp({((v_gq - (v_clamp({(V(0.5) - v_pc[L"cy"_k])}) * V(0.55))) / V(0.45))});
                if(V(v_u <= V(0))){
                    return V(nullptr);
                }
                if(V(v_u >= V(1))){
                    return root[L"PID"_k];
                }
                V v_k = (V(1) - (v_u * v_u));
                return root[L"PT"_k]({V(0), (((-v_k) * v_size) * V(1.7)), V(0), V(1), (V(1) + (v_k * V(0.7))), V(90), v_clamp({(v_u * V(5))})});
            })});
            return {};
        })}
    })});
    v_reg({L"xePieceVortex"_v, record({
        {L"name"_k, L"渦巻き組み"_v},
        {L"en"_k, L"Stroke Vortex"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"assemble"_v},
        {L"pieces"_k, V(true)},
        {L"minDur"_k, V(0.55)},
        {L"inDur"_k, formula([=](Arguments args133) mutable -> V {
            V v_dur = args133[0];
            return v_clamp({(v_dur * V(0.5)), V(0.28), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args134) mutable -> V {
            V v_env = args134[0];
            V v_it = args134[1];
            V v_p = args134[2];
            if(V(v_p >= V(1))){
                return V{};
            }
            V v_size = v_it[L"size"_k];
            V v_N = maximum({V(1), v_layOf({v_it})[L"N"_k]});
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_seed = (v_it[L"seed"_k] | V(0));
            if(v_noPieces({v_it})){
                v_softIn({v_it, v_p, V(0.45), formula([=](Arguments args135) mutable -> V {
                    V v_q = args135[0];
                    V v_i = args135[1];
                    return record({{L"rot"_k, ((((v_i % V(2)) ? V(1) : (-V(1))) * (V(1) - v_oCubic({v_q}))) * V(160))}, {L"s"_k, v_lerp({V(1.6), V(1), v_oCubic({v_q})})}, {L"a"_k, v_clamp({(v_q * V(3))})}});
                })});
                return V{};
            }
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args136) mutable -> V {
                V v_ci = args136[0];
                V v_pj = args136[1];
                V v_pc = args136[2];
                V v_gq = v_stg({v_p, v_ordLR({v_ci, v_N}), V(0.45)});
                V v_u = v_clamp({((v_gq - (root[L"r"_k]({v_seed, v_ci, v_pj, V(43)}) * V(0.25))) / V(0.75))});
                if(V(v_u <= V(0))){
                    return V(nullptr);
                }
                if(V(v_u >= V(1))){
                    return root[L"PID"_k];
                }
                V v_k = (V(1) - v_oCubic({v_u}));
                V v_dir = ((v_ci % V(2)) ? V(1) : (-V(1)));
                V v_th = (((v_dir * v_k) * V(230)) * v_DEG);
                V v_c = V(std::cos((v_th).number()));
                V v_s = V(std::sin((v_th).number()));
                V v_ex = ((v_pc[L"cx"_k] * v_size) * v_isx);
                V v_ey = ((v_pc[L"cy"_k] * v_size) * v_isy);
                V v_r0 = V(std::hypot((v_ex).number(), (v_ey).number()));
                V v_lift = (V(v_r0 < (v_size * V(0.16))) ? (v_size * V(0.3)) : V(0));
                V v_a0 = (V(v_r0 > V(1)) ? V(std::atan2((v_ey).number(), (v_ex).number())) : (root[L"r"_k]({v_seed, v_ci, v_pj, V(44)}) * v_TAU));
                V v_bx = (v_ex + ((V(std::cos((v_a0).number())) * v_lift) * v_k));
                V v_by = (v_ey + ((V(std::sin((v_a0).number())) * v_lift) * v_k));
                V v_m = (V(1) + (V(1.3) * v_k));
                return root[L"PT"_k]({((((v_c * v_bx) - (v_s * v_by)) * v_m) - v_ex), ((((v_s * v_bx) + (v_c * v_by)) * v_m) - v_ey), (v_th / v_DEG), v_lerp({V(0.45), V(1), v_oCubic({v_u})}), V(1), V(0), v_clamp({(v_u * V(4))})});
            })});
            return {};
        })}
    })});
    v_reg({L"xePieceStrata"_v, record({
        {L"name"_k, L"段すべり"_v},
        {L"en"_k, L"Sliding Strata"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"slice"_v},
        {L"pieces"_k, V(true)},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args137) mutable -> V {
            V v_dur = args137[0];
            return v_clamp({(v_dur * V(0.46)), V(0.24), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args138) mutable -> V {
            V v_env = args138[0];
            V v_it = args138[1];
            V v_p = args138[2];
            if(V(v_p >= V(1))){
                return V{};
            }
            V v_size = v_it[L"size"_k];
            V v_N = maximum({V(1), v_layOf({v_it})[L"N"_k]});
            if(v_noPieces({v_it})){
                v_softIn({v_it, v_p, V(0.4), formula([=](Arguments args139) mutable -> V {
                    V v_q = args139[0];
                    V v_i = args139[1];
                    return record({{L"dx"_k, (((((v_i % V(2)) ? V(1) : (-V(1))) * (V(1) - v_oQuart({v_q}))) * v_size) * V(0.9))}, {L"a"_k, v_clamp({(v_q * V(4))})}});
                })});
                return V{};
            }
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args140) mutable -> V {
                V v_ci = args140[0];
                V v_pj = args140[1];
                V v_pc = args140[2];
                V v_row = v_clamp({V(std::floor((((v_pc[L"cy"_k] + V(0.5)) * V(5))).number())), V(0), V(4)});
                V v_u = v_clamp({((v_stg({v_p, v_ordLR({v_ci, v_N}), V(0.35)}) - ((v_row / V(4)) * V(0.42))) / V(0.58))});
                if(V(v_u <= V(0))){
                    return V(nullptr);
                }
                if(V(v_u >= V(1))){
                    return root[L"PID"_k];
                }
                V v_k = (V(1) - v_oQuart({v_u}));
                return root[L"PT"_k]({((((((v_row + v_ci) % V(2)) ? V(1) : (-V(1))) * v_k) * v_size) * V(1.25)), V(0), V(0), V(1), (V(1) + (v_k * V(1.1))), V(0), v_clamp({(v_u * V(4))})});
            })});
            return {};
        })}
    })});
    v_reg({L"xePiecePile"_v, record({
        {L"name"_k, L"積み木起こし"_v},
        {L"en"_k, L"From The Pile"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"assemble"_v},
        {L"pieces"_k, V(true)},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args141) mutable -> V {
            V v_dur = args141[0];
            return v_clamp({(v_dur * V(0.52)), V(0.3), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args142) mutable -> V {
            V v_env = args142[0];
            V v_it = args142[1];
            V v_p = args142[2];
            if(V(v_p >= V(1))){
                return V{};
            }
            V v_size = v_it[L"size"_k];
            V v_N = maximum({V(1), v_layOf({v_it})[L"N"_k]});
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_seed = (v_it[L"seed"_k] | V(0));
            if(v_noPieces({v_it})){
                v_softIn({v_it, v_p, V(0.4), formula([=](Arguments args143) mutable -> V {
                    V v_q = args143[0];
                    V v_i = args143[1];
                    V v_g = args143[2];
                    V v_sy = maximum({V(0.06), v_oBack({v_q, V(1.8)})});
                    return record({{L"sy"_k, v_sy}, {L"dy"_k, ((((V(1) - v_sy) * v_g[L"h"_k]) * v_isy) * V(0.5))}, {L"a"_k, v_clamp({(v_q * V(5))})}});
                })});
                return V{};
            }
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args144) mutable -> V {
                V v_ci = args144[0];
                V v_pj = args144[1];
                V v_pc = args144[2];
                V v_gq = v_stg({v_p, v_ordLR({v_ci, v_N}), V(0.4)});
                if(V(v_gq <= V(0))){
                    return V(nullptr);
                }
                V v_u = v_clamp({(((v_gq - V(0.2)) - (v_clamp({(V(0.5) - v_pc[L"cy"_k])}) * V(0.36))) / V(0.44))});
                if(V(v_u >= V(1))){
                    return root[L"PID"_k];
                }
                V v_e = v_ioCubic({v_u});
                V v_k = (V(1) - v_e);
                V v_dy0 = ((((V(0.44) - v_pc[L"cy"_k]) * v_size) * v_isy) - ((root[L"r"_k]({v_seed, v_ci, v_pj, V(47)}) * v_size) * V(0.1)));
                V v_dx0 = (((((-v_pc[L"cx"_k]) * v_size) * v_isx) * V(0.55)) + ((root[L"rs"_k]({v_seed, v_ci, v_pj, V(48)}) * v_size) * V(0.14)));
                return root[L"PT"_k]({(v_dx0 * v_k), ((v_dy0 * v_k) - ((V(std::sin(((v_u * v_PI)).number())) * v_size) * V(0.4))), ((root[L"rs"_k]({v_seed, v_ci, v_pj, V(49)}) * V(85)) * v_k), V(1), V(1), V(0), v_clamp({(v_gq / V(0.14))})});
            })});
            return {};
        })}
    })});
}
}
