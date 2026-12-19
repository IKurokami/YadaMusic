// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_typo2
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_typo2(V root){
    V v_addPost=deferred();
    V v_orders=deferred();
    V v_keyOf=deferred();
    V v_lineInfo=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"typo"_v;
    V v_SET = L"typo"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_key = args1[1];
        V v_def = args1[2];
        return root[L"register"_k]({v_g, v_key, assign({record({{L"set"_k, v_SET}}), v_def}), v_P});
    });
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_DEG = root[L"DEG"_k];
    V v_isSp = formula([=](Arguments args2) mutable -> V {
        V v_c = args2[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L"　"_v);})(V(v_c == L" "_v));
    });
    V v_layOf = formula([=](Arguments args3) mutable -> V {
        V v_it = args3[0];
        return ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k])[L"lay"_k];
    });
    V v_motionK = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return root[L"clamp"_k]({((([&](V t)->V{return bool(t) ? V((v_env[L"fx"_k][L"motion"_k]).present()) : t;})(v_env[L"fx"_k]) ? v_env[L"fx"_k][L"motion"_k] : V(0.7)) / V(0.7)), V(0), V(1.6)});
    });
    V v_cutN = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return maximum({V(1), root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k])))})});
    });
    V v_accentOf = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        V v_sc = v_env[L"sc"_k];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.8)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
    });
    V v_subOf = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        V v_sc = v_env[L"sc"_k];
        return (V(root[L"contrast"_k]({v_sc[L"sub"_k], v_sc[L"bg"_k]}) >= V(1.5)) ? v_sc[L"sub"_k] : v_sc[L"fg"_k]);
    });
    bindFormula(v_addPost, [=](Arguments args8) mutable -> V {
        V v_it = args8[0];
        V v_fn = args8[1];
        V v_prev = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_prev ? formula([=](Arguments args9) mutable -> V {
            V v_env = args9[0];
            V v_x = args9[1];
            V v_bb = args9[2];
            v_prev({v_env, v_x, v_bb});
            v_fn({v_env, v_x, v_bb});
            return {};
        }) : v_fn));
        return {};
    });
    bindFormula(v_orders, [=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        V v_it = args10[1];
        V v_lay = v_layOf({v_it});
        V v_out = array(v_lay[L"N"_k]).invoke(L"fill"_k, {V(0)});
        V v_idx = list({});
        V sourceentry11 = v_lay;
        for(V entry11 : sourceentry11.each()){
            verifyBudget();
            V v_g = entry11;
            if(V(!v_isSp({v_g[L"ch"_k]}))){
                v_idx.invoke(L"push"_k, {v_g[L"i"_k]});
            }
        }
        V v_n = v_idx[L"length"_k];
        if(V(v_n <= V(1))){
            V v_N = v_cutN({v_env});
            V v_o = (V(v_N > V(1)) ? v_clamp({(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])) / (v_N - V(1)))}) : V(0));
            v_idx.invoke(L"forEach"_k, {formula([&](Arguments args12) mutable -> V {
                V v_i = args12[0];
                (v_out.at(v_i) = v_o);
                return {};
            })});
            return v_out;
        }
        v_idx.invoke(L"forEach"_k, {formula([&](Arguments args13) mutable -> V {
            V v_i = args13[0];
            V v_k = args13[1];
            (v_out.at(v_i) = (v_k / (v_n - V(1))));
            return {};
        })});
        return v_out;
    });
    bindFormula(v_keyOf, [=](Arguments args14) mutable -> V {
        V v_lay = args14[0];
        V v_best = (-V(1));
        V v_bl = V(0);
        for(V v_i = V(0); V(v_i < v_lay[L"length"_k]); (v_i++)){
            verifyBudget();
            if(V(!root[L"isKanji"_k]({v_lay[v_i][L"ch"_k]}))){
                continue;
            }
            V v_j = v_i;
            while(([&](V t)->V{return bool(t) ? root[L"isKanji"_k]({v_lay[v_j][L"ch"_k]}) : t;})(V(v_j < v_lay[L"length"_k]))){
                verifyBudget();
                (v_j++);
            }
            if(V((v_j - v_i) > v_bl)){
                (v_bl = (v_j - v_i));
                (v_best = v_i);
            }
            (v_i = v_j);
        }
        if(V(v_best >= V(0))){
            return v_lay[v_best][L"i"_k];
        }
        V v_wb = (-V(1));
        V v_wl = V(0);
        for(V v_i = V(0); V(v_i < v_lay[L"length"_k]); (v_i++)){
            verifyBudget();
            if(V(!regex(L"[A-Za-z0-9]", L"").invoke(L"test"_k, {v_lay[v_i][L"ch"_k]}))){
                continue;
            }
            V v_j = v_i;
            while(([&](V t)->V{return bool(t) ? regex(L"[A-Za-z0-9'’]", L"").invoke(L"test"_k, {v_lay[v_j][L"ch"_k]}) : t;})(V(v_j < v_lay[L"length"_k]))){
                verifyBudget();
                (v_j++);
            }
            if(V((v_j - v_i) > v_wl)){
                (v_wl = (v_j - v_i));
                (v_wb = v_i);
            }
            (v_i = v_j);
        }
        if(V(v_wb >= V(0))){
            return v_lay[v_wb][L"i"_k];
        }
        V sourceentry15 = v_lay;
        for(V entry15 : sourceentry15.each()){
            verifyBudget();
            V v_g = entry15;
            if(([&](V t)->V{return bool(t) ? V(!root[L"isSmallKana"_k]({v_g[L"ch"_k]})) : t;})(([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_g[L"ch"_k]})) : t;})(V(!v_isSp({v_g[L"ch"_k]}))))){
                return v_g[L"i"_k];
            }
        }
        return (v_lay[L"length"_k] ? v_lay[V(0)][L"i"_k] : V(0));
    });
    bindFormula(v_lineInfo, [=](Arguments args16) mutable -> V {
        V v_it = args16[0];
        V v_lay = v_layOf({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_map = cache();
        V sourceentry17 = v_lay;
        for(V entry17 : sourceentry17.each()){
            verifyBudget();
            V v_g = entry17;
            if(v_isSp({v_g[L"ch"_k]})){
                continue;
            }
            V v_a0 = (v_it[L"vertical"_k] ? ((v_g[L"y"_k] - (v_g[L"h"_k] / V(2))) * v_sy) : ((v_g[L"x"_k] - (v_g[L"w"_k] / V(2))) * v_sx));
            V v_a1 = (v_it[L"vertical"_k] ? ((v_g[L"y"_k] + (v_g[L"h"_k] / V(2))) * v_sy) : ((v_g[L"x"_k] + (v_g[L"w"_k] / V(2))) * v_sx));
            V v_L = v_map.invoke(L"get"_k, {v_g[L"li"_k]});
            if(V(!v_L)){
                v_map.invoke(L"set"_k, {v_g[L"li"_k], record({{L"li"_k, v_g[L"li"_k]}, {L"a0"_k, v_a0}, {L"a1"_k, v_a1}, {L"c"_k, (v_it[L"vertical"_k] ? (v_g[L"x"_k] * v_sx) : (v_g[L"y"_k] * v_sy))}})});
            }else{
                (v_L.at(L"a0"_k) = minimum({v_L[L"a0"_k], v_a0}));
                (v_L.at(L"a1"_k) = maximum({v_L[L"a1"_k], v_a1}));
            }
        }
        return flatten({v_map.invoke(L"values"_k)}).invoke(L"sort"_k, {formula([&](Arguments args18) mutable -> V {
            V v_a = args18[0];
            V v_b = args18[1];
            return (v_a[L"li"_k] - v_b[L"li"_k]);
        })});
    });
    V v_inItem = formula([=](Arguments args19) mutable -> V {
        V v_env = args19[0];
        V v_it = args19[1];
        V v_fn = args19[2];
        if(V(v_env[L"pass"_k] != L"main"_v)){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        {OnExit cleanup20{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({});
        }}
        return {};
    });
    V v_boxOf = formula([=](Arguments args21) mutable -> V {
        V v_it = args21[0];
        (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));
        return root[L"itemBox"_k]({v_it});
    });
    v_reg({L"enter"_v, L"tyKeyFirst"_v, record({
        {L"name"_k, L"キー字先行"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v, L"emotional"_v})},
        {L"ae"_k, L"pop"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args22) mutable -> V {
            V v_env = args22[0];
            V v_it = args22[1];
            V v_p = args22[2];
            V v_lay = v_layOf({v_it});
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_plain = v_lay.invoke(L"filter"_k, {formula([&](Arguments args23) mutable -> V {
                V v_g = args23[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            if(V(v_plain[L"length"_k] <= V(1))){
                V v_q = v_clamp({(v_p / V(0.7))});
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    return (V(v_q <= V(0)) ? v_HIDE : record({{L"s"_k, v_lerp({V(1.9), V(1), v_E[L"outExpo"_k]({v_q})})}, {L"a"_k, v_clamp({(v_q * V(4))})}}));
                })});
                return V{};
            }
            V v_ki = v_keyOf({v_lay});
            V v_gk = ([&](V t)->V{return bool(t) ? t : v_plain[V(0)];})(v_lay.invoke(L"find"_k, {formula([&](Arguments args25) mutable -> V {
                V v_g = args25[0];
                return V(v_g[L"i"_k] == v_ki);
            })}));
            V v_md = V(1);
            V sourceentry26 = v_plain;
            for(V entry26 : sourceentry26.each()){
                verifyBudget();
                V v_g = entry26;
                (v_md = maximum({v_md, V(std::abs(((v_g[L"i"_k] - v_ki)).number()))}));
            }
            V v_kq = v_clamp({(v_p / V(0.42))});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args27) mutable -> V {
                V v_i = args27[0];
                V v_g = args27[1];
                if(V(v_i == v_ki)){
                    return (V(v_kq <= V(0)) ? v_HIDE : record({{L"s"_k, v_lerp({V(2.1), V(1), v_E[L"outExpo"_k]({v_kq})})}, {L"a"_k, v_clamp({(v_kq * V(4))})}}));
                }
                V v_d = (V(std::abs(((v_i - v_ki)).number())) / v_md);
                V v_q = v_clamp({(((v_p - V(0.3)) - (v_d * V(0.35))) / V(0.35))});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                V v_e = v_E[L"outExpo"_k]({v_q});
                return record({{L"dx"_k, (((v_gk[L"x"_k] - v_g[L"x"_k]) * v_sx) * (V(1) - v_e))}, {L"dy"_k, (((v_gk[L"y"_k] - v_g[L"y"_k]) * v_sy) * (V(1) - v_e))}, {L"s"_k, v_lerp({V(0.4), V(1), v_e})}, {L"a"_k, v_clamp({(v_q * V(2.5))})}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tyLineWipe"_v, record({
        {L"name"_k, L"行送りワイプ"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"wipe"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args28) mutable -> V {
            V v_env = args28[0];
            V v_it = args28[1];
            V v_p = args28[2];
            V v_lines = v_lineInfo({v_it});
            V v_nL = maximum({V(1), v_lines[L"length"_k]});
            V v_st = minimum({V(0.28), (V(0.6) / v_nL)});
            V v_qOf = formula([=](Arguments args29) mutable -> V {
                V v_li = args29[0];
                V v_k = v_lines.invoke(L"findIndex"_k, {formula([&](Arguments args30) mutable -> V {
                    V v_L = args30[0];
                    return V(v_L[L"li"_k] == v_li);
                })});
                return v_E[L"inOutCubic"_k]({v_clamp({((v_p - (maximum({V(0), v_k}) * v_st)) / (V(1) - ((v_nL - V(1)) * v_st)))})});
            });
            V v_qs = mapOf(v_lines.invoke(L"map"_k, {formula([&](Arguments args31) mutable -> V {
                V v_L = args31[0];
                return list({v_L[L"li"_k], v_qOf({v_L[L"li"_k]})});
            })}));
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_V = V(!V(!v_it[L"vertical"_k]));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args32) mutable -> V {
                V v_i = args32[0];
                V v_g = args32[1];
                V v_q = ([&](V t)->V{return t.present() ? t : V(1);})(v_qs.invoke(L"get"_k, {v_g[L"li"_k]}));
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_L = v_lines.invoke(L"find"_k, {formula([&](Arguments args33) mutable -> V {
                    V v_l = args33[0];
                    return V(v_l[L"li"_k] == v_g[L"li"_k]);
                })});
                if(V(!v_L)){
                    return V(nullptr);
                }
                V v_edge = v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_q});
                V v_start = (v_V ? ((v_g[L"y"_k] - (v_g[L"h"_k] / V(2))) * v_sy) : ((v_g[L"x"_k] - (v_g[L"w"_k] / V(2))) * v_sx));
                V v_len = (v_V ? (v_g[L"h"_k] * v_sy) : (v_g[L"w"_k] * v_sx));
                V v_f = ((v_edge - v_start) / maximum({V(1), v_len}));
                if(V(v_f <= V(0))){
                    return v_HIDE;
                }
                if(V(v_f >= V(1))){
                    return V(nullptr);
                }
                V v_lim = ((-V(0.6)) + (V(1.2) * v_f));
                return (v_V ? record({{L"clipY"_k, list({(-V(0.7)), v_lim})}}) : record({{L"clipX"_k, list({(-V(0.7)), v_lim})}}));
            })});
            V v_ac = v_accentOf({v_env});
            V v_lw = maximum({V(2), (v_it[L"size"_k] * V(0.05))});
            v_addPost({v_it, formula([=](Arguments args34) mutable -> V {
                V v_e = args34[0];
                V v_i = args34[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V sourceentry36 = v_lines;
                    for(V entry36 : sourceentry36.each()){
                        verifyBudget();
                        V v_L = entry36;
                        V v_q = v_qs.invoke(L"get"_k, {v_L[L"li"_k]});
                        if(V(v_q >= V(1))){
                            continue;
                        }
                        V v_a = v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_E[L"inCubic"_k]({v_clamp({((v_q * V(1.4)) - V(0.4))})})});
                        V v_b = v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_q});
                        if(V((v_b - v_a) < V(1))){
                            continue;
                        }
                        V v_off = (v_L[L"c"_k] + ((v_i[L"size"_k] * (v_V ? v_sx : v_sy)) * V(0.64)));
                        v_e.invoke(L"line"_k, {(v_V ? list({list({v_off, v_a}), list({v_off, v_b})}) : list({list({v_a, v_off}), list({v_b, v_off})})), v_ac, v_lw, ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]), V(false)});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tyZoomOne"_v, record({
        {L"name"_k, L"一字ずつ拡大"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"ae"_k, L"zoom"_v},
        {L"w"_k, V(0.8)},
        {L"minDur"_k, V(1)},
        {L"inDur"_k, formula([=](Arguments args37) mutable -> V {
            V v_dur = args37[0];
            V v_n = args37[1];
            return root[L"clamp"_k]({((V(0.14) * v_n) + V(0.2)), V(0.4), minimum({V(1.5), (v_dur * V(0.55))})});
        })},
        {L"apply"_k, formula([=](Arguments args38) mutable -> V {
            V v_env = args38[0];
            V v_it = args38[1];
            V v_p = args38[2];
            V v_lay = v_layOf({v_it});
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_plain = v_lay.invoke(L"filter"_k, {formula([&](Arguments args39) mutable -> V {
                V v_g = args39[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            V v_nn = v_plain[L"length"_k];
            if(V(!v_nn)){
                return V{};
            }
            V v_x0 = V(1000000000);
            V v_x1 = (-V(1000000000));
            V v_y0 = V(1000000000);
            V v_y1 = (-V(1000000000));
            V sourceentry40 = v_plain;
            for(V entry40 : sourceentry40.each()){
                verifyBudget();
                V v_g = entry40;
                (v_x0 = minimum({v_x0, (v_g[L"x"_k] - (v_g[L"w"_k] / V(2)))}));
                (v_x1 = maximum({v_x1, (v_g[L"x"_k] + (v_g[L"w"_k] / V(2)))}));
                (v_y0 = minimum({v_y0, (v_g[L"y"_k] - (v_g[L"h"_k] / V(2)))}));
                (v_y1 = maximum({v_y1, (v_g[L"y"_k] + (v_g[L"h"_k] / V(2)))}));
            }
            V v_mx = ((v_x0 + v_x1) / V(2));
            V v_my = ((v_y0 + v_y1) / V(2));
            V v_big = v_clamp({((minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.5)) / maximum({V(1), (v_it[L"size"_k] * maximum({v_sx, v_sy}))})), V(1.15), V(2.6)});
            V v_L = (V(v_nn > V(1)) ? minimum({V(0.55), (V(2.2) / (v_nn + V(1)))}) : V(1));
            V v_rank = mapOf(v_plain.invoke(L"map"_k, {formula([&](Arguments args41) mutable -> V {
                V v_g = args41[0];
                V v_k = args41[1];
                return list({v_g[L"i"_k], v_k});
            })}));
            V v_single = ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_nn == V(1)));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args42) mutable -> V {
                V v_i = args42[0];
                V v_g = args42[1];
                V v_k = v_rank.invoke(L"get"_k, {v_i});
                if(V(!(v_k).present())){
                    return V(nullptr);
                }
                V v_s0 = (V(v_nn > V(1)) ? ((v_k / (v_nn - V(1))) * (V(1) - v_L)) : V(0));
                V v_q = v_clamp({((v_p - v_s0) / v_L)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(v_single){
                    return record({{L"s"_k, v_lerp({v_big, V(1), v_E[L"outExpo"_k]({v_q})})}, {L"a"_k, v_clamp({(v_q * V(5))})}});
                }
                V v_cx = ((v_mx - v_g[L"x"_k]) * v_sx);
                V v_cy = ((v_my - v_g[L"y"_k]) * v_sy);
                if(V(v_q < V(0.38))){
                    V v_u = v_E[L"outCubic"_k]({(v_q / V(0.38))});
                    return record({{L"dx"_k, v_cx}, {L"dy"_k, v_cy}, {L"s"_k, v_lerp({(v_big * V(1.25)), v_big, v_u})}, {L"a"_k, v_clamp({(v_q / V(0.1))})}});
                }
                V v_e = v_E[L"inOutCubic"_k]({((v_q - V(0.38)) / V(0.62))});
                return record({{L"dx"_k, (v_cx * (V(1) - v_e))}, {L"dy"_k, (v_cy * (V(1) - v_e))}, {L"s"_k, v_lerp({v_big, V(1), v_e})}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tyUnderLift"_v, record({
        {L"name"_k, L"下線から立つ"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"stretch"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args43) mutable -> V {
            V v_env = args43[0];
            V v_it = args43[1];
            V v_p = args43[2];
            V v_lines = v_lineInfo({v_it});
            V v_ord = v_orders({v_env, v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_multi = V(v_layOf({v_it}).invoke(L"filter"_k, {formula([&](Arguments args44) mutable -> V {
                V v_g = args44[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })})[L"length"_k] > V(1));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args45) mutable -> V {
                V v_i = args45[0];
                V v_g = args45[1];
                V v_o = (v_multi ? v_ord[v_i] : V(0));
                V v_q = v_clamp({(((v_p - V(0.22)) - (v_o * V(0.38))) / V(0.4))});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_e = maximum({V(0.02), v_E[L"outBack"_k]({v_q, V(1.5)})});
                return (v_V ? record({{L"sx"_k, v_e}, {L"dx"_k, ((((-(V(1) - v_e)) * v_g[L"w"_k]) * v_sx) * V(0.45))}}) : record({{L"sy"_k, v_e}, {L"dy"_k, ((((V(1) - v_e) * v_g[L"h"_k]) * v_sy) * V(0.45))}}));
            })});
            V v_qb = v_E[L"outExpo"_k]({v_clamp({(v_p / V(0.32))})});
            V v_qr = v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.72)) / V(0.28))})});
            V v_ac = v_accentOf({v_env});
            v_addPost({v_it, formula([=](Arguments args46) mutable -> V {
                V v_e = args46[0];
                V v_i = args46[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(2.5), (v_i[L"size"_k] * V(0.055))});
                    V sourceentry48 = v_lines;
                    for(V entry48 : sourceentry48.each()){
                        verifyBudget();
                        V v_L = entry48;
                        V v_a = v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_qr});
                        V v_b = v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_qb});
                        if(V((v_b - v_a) < V(1))){
                            continue;
                        }
                        V v_off = (v_V ? (v_L[L"c"_k] - ((v_i[L"size"_k] * v_sx) * V(0.56))) : (v_L[L"c"_k] + ((v_i[L"size"_k] * v_sy) * V(0.56))));
                        v_e.invoke(L"line"_k, {(v_V ? list({list({v_off, v_a}), list({v_off, v_b})}) : list({list({v_a, v_off}), list({v_b, v_off})})), v_ac, v_lw, ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]), V(false)});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tyDotGrow"_v, record({
        {L"name"_k, L"点から字"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"pop"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args49) mutable -> V {
            V v_env = args49[0];
            V v_it = args49[1];
            V v_p = args49[2];
            V v_ord = v_orders({v_env, v_it});
            V v_ac = v_accentOf({v_env});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args50) mutable -> V {
                V v_i = args50[0];
                V v_t0 = (v_ord[v_i] * V(0.5));
                V v_q1 = v_clamp({((v_p - v_t0) / V(0.18))});
                V v_q2 = v_clamp({(((v_p - v_t0) - V(0.2)) / V(0.3))});
                if(V(v_q1 <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q2 <= V(0))){
                    return record({{L"ch"_k, L"・"_v}, {L"s"_k, (V(1.25) * v_E[L"outBack"_k]({v_q1, V(2.6)}))}, {L"color"_k, v_ac}});
                }
                if(V(v_q2 >= V(1))){
                    return V(nullptr);
                }
                return record({{L"s"_k, v_lerp({V(0.3), V(1), v_E[L"outBack"_k]({v_q2, V(1.8)})})}, {L"a"_k, v_clamp({(v_q2 * V(3))})}});
            })});
            return {};
        })}
    })});
    V v_drawBrackets = formula([=](Arguments args51) mutable -> V {
        V v_e = args51[0];
        V v_V = args51[1];
        V v_cx = args51[2];
        V v_cy = args51[3];
        V v_half = args51[4];
        V v_w = args51[5];
        V v_h = args51[6];
        V v_size = args51[7];
        V v_col = args51[8];
        V v_a = args51[9];
        if(V(v_a <= V(0.01))){
            return V{};
        }
        V v_g = (v_size * V(0.18));
        V v_L = maximum({(v_size * V(0.28)), ((v_V ? v_w : v_h) * V(0.3))});
        V v_lw = maximum({V(2), (v_size * V(0.055))});
        if(V(!v_V)){
            V v_xl = ((v_cx - v_half) - v_g);
            V v_xr = ((v_cx + v_half) + v_g);
            V v_yt = ((v_cy - (v_h / V(2))) - (v_g * V(0.5)));
            V v_yb = ((v_cy + (v_h / V(2))) + (v_g * V(0.5)));
            v_e.invoke(L"line"_k, {list({list({v_xl, (v_yt + v_L)}), list({v_xl, v_yt}), list({(v_xl + v_L), v_yt})}), v_col, v_lw, v_a, V(false)});
            v_e.invoke(L"line"_k, {list({list({v_xr, (v_yb - v_L)}), list({v_xr, v_yb}), list({(v_xr - v_L), v_yb})}), v_col, v_lw, v_a, V(false)});
        }else{
            V v_yt = ((v_cy - v_half) - v_g);
            V v_yb = ((v_cy + v_half) + v_g);
            V v_xr = ((v_cx + (v_w / V(2))) + (v_g * V(0.5)));
            V v_xl = ((v_cx - (v_w / V(2))) - (v_g * V(0.5)));
            v_e.invoke(L"line"_k, {list({list({(v_xr - v_L), v_yt}), list({v_xr, v_yt}), list({v_xr, (v_yt + v_L)})}), v_col, v_lw, v_a, V(false)});
            v_e.invoke(L"line"_k, {list({list({(v_xl + v_L), v_yb}), list({v_xl, v_yb}), list({v_xl, (v_yb - v_L)})}), v_col, v_lw, v_a, V(false)});
        }
        return {};
    });
    v_reg({L"enter"_v, L"tyBracketOpen"_v, record({
        {L"name"_k, L"括弧が開く"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"wipe"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args52) mutable -> V {
            V v_env = args52[0];
            V v_it = args52[1];
            V v_p = args52[2];
            V v_b = v_boxOf({v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_pad = (v_it[L"size"_k] * V(0.12));
            V v_e = v_E[L"inOutCubic"_k]({v_clamp({((v_p - V(0.08)) / V(0.62))})});
            V v_half = ((((v_V ? v_b[L"h"_k] : v_b[L"w"_k]) / V(2)) + v_pad) * v_e);
            if(v_V){
                (v_it.at(L"clipY"_k) = list({(v_b[L"cy"_k] - v_half), (v_b[L"cy"_k] + v_half)}));
            }else{
                (v_it.at(L"clip"_k) = list({(v_b[L"cx"_k] - v_half), (v_b[L"cx"_k] + v_half)}));
            }
            V v_solo = ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_layOf({v_it}).invoke(L"filter"_k, {formula([&](Arguments args53) mutable -> V {
                V v_g = args53[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })})[L"length"_k] <= V(1)));
            V v_a = (v_solo ? V(0) : (v_clamp({(v_p / V(0.08))}) * (V(1) - v_clamp({((v_p - V(0.78)) / V(0.22))}))));
            V v_col = v_accentOf({v_env});
            v_addPost({v_it, formula([=](Arguments args54) mutable -> V {
                V v_en = args54[0];
                if(V(v_en[L"pass"_k] == L"main"_v)){
                    v_drawBrackets({v_en, v_V, v_b[L"cx"_k], v_b[L"cy"_k], v_half, v_b[L"w"_k], v_b[L"h"_k], v_it[L"size"_k], v_col, v_a});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tyRetype"_v, record({
        {L"name"_k, L"打ち直し"_v},
        {L"tags"_k, list({L"editorial"_v, L"glitch"_v, L"emotional"_v})},
        {L"ae"_k, L"type"_v},
        {L"w"_k, V(0.8)},
        {L"minDur"_k, V(1)},
        {L"cursor"_k, V(true)},
        {L"inDur"_k, formula([=](Arguments args55) mutable -> V {
            V v_dur = args55[0];
            V v_n = args55[1];
            return root[L"clamp"_k]({((V(0.1) * v_n) + V(0.4)), V(0.45), minimum({V(1.5), (v_dur * V(0.55))})});
        })},
        {L"apply"_k, formula([=](Arguments args56) mutable -> V {
            V v_env = args56[0];
            V v_it = args56[1];
            V v_p = args56[2];
            V v_lay = v_layOf({v_it});
            V v_N = v_lay[L"N"_k];
            V v_plain = v_lay.invoke(L"filter"_k, {formula([&](Arguments args57) mutable -> V {
                V v_g = args57[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            V v_seed = (v_it[L"seed"_k] | V(0));
            if(V(v_plain[L"length"_k] <= V(1))){
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    return (V(v_p < V(0.35)) ? v_HIDE : V(nullptr));
                })});
                return V{};
            }
            V v_wi = (-V(1));
            if(V(v_plain[L"length"_k] >= V(3))){
                (v_wi = v_plain[(V(1) + (root[L"h"_k]({v_seed, V(31)}) % (v_plain[L"length"_k] - V(1))))][L"i"_k]);
            }
            V v_S = (v_N + (V(v_wi >= V(0)) ? V(2) : V(0)));
            V v_k = V(std::floor(((v_clamp({v_p}) * (v_S + V(0.999)))).number()));
            V v_shown;
            V v_wrong = V(false);
            if(([&](V t)->V{return bool(t) ? t : V(v_k <= v_wi);})(V(v_wi < V(0)))){
                (v_shown = minimum({v_N, v_k}));
            }else{
                if(V(v_k == (v_wi + V(1)))){
                    (v_shown = (v_wi + V(1)));
                    (v_wrong = V(true));
                }else{
                    if(V(v_k == (v_wi + V(2)))){
                        (v_shown = v_wi);
                    }else{
                        (v_shown = minimum({v_N, (v_k - V(2))}));
                    }
                }
            }
            V v_pool = ([&](V t)->V{return bool(t) ? t : L"あいうえお"_v;})(root[L"pool"_k]({L"kana"_v}));
            V v_wch = flatten({v_pool})[(root[L"h"_k]({v_seed, V(32)}) % flatten({v_pool})[L"length"_k])];
            V v_ac = v_accentOf({v_env});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args59) mutable -> V {
                V v_i = args59[0];
                if(V(v_i >= v_shown)){
                    return v_HIDE;
                }
                if(([&](V t)->V{return bool(t) ? V(v_i == v_wi) : t;})(v_wrong)){
                    return record({{L"ch"_k, (V(v_wch == v_lay[v_wi][L"ch"_k]) ? L"＊"_v : v_wch)}, {L"color"_k, v_ac}});
                }
                return V(nullptr);
            })});
            (v_it.at(L"cursorAt"_k) = (([&](V t)->V{return bool(t) ? V(!v_it[L"rot"_k]) : t;})(([&](V t)->V{return bool(t) ? V(!v_it[L"vertical"_k]) : t;})(V(v_p < V(1)))) ? v_shown : (-V(1))));
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"tyRubyDrop"_v, record({
        {L"name"_k, L"ルビから"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"ae"_k, L"drop"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V v_it = args60[1];
            V v_p = args60[2];
            V v_ord = v_orders({v_env, v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_sub = v_subOf({v_env});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args61) mutable -> V {
                V v_i = args61[0];
                V v_g = args61[1];
                V v_q = v_clamp({((v_p - (v_ord[v_i] * V(0.45))) / V(0.55))});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_off = (v_V ? ((v_g[L"w"_k] * v_sx) * V(0.8)) : (((-v_g[L"h"_k]) * v_sy) * V(0.8)));
                if(V(v_q < V(0.4))){
                    V v_a = v_clamp({((v_q / V(0.4)) * V(1.6))});
                    return (v_V ? record({{L"dx"_k, v_off}, {L"s"_k, V(0.32)}, {L"a"_k, v_a}, {L"color"_k, v_sub}}) : record({{L"dy"_k, v_off}, {L"s"_k, V(0.32)}, {L"a"_k, v_a}, {L"color"_k, v_sub}}));
                }
                V v_e = v_E[L"outCubic"_k]({((v_q - V(0.4)) / V(0.6))});
                V v_o = record({{L"s"_k, v_lerp({V(0.32), V(1), v_e})}});
                if(v_V){
                    (v_o.at(L"dx"_k) = (v_off * (V(1) - v_e)));
                }else{
                    (v_o.at(L"dy"_k) = (v_off * (V(1) - v_e)));
                }
                if(V(v_e < V(0.55))){
                    (v_o.at(L"color"_k) = v_sub);
                }
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tyStrike"_v, record({
        {L"name"_k, L"線で消す"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"emotional"_v})},
        {L"ae"_k, L"wipe"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_it = args62[1];
            V v_p = args62[2];
            V v_lines = v_lineInfo({v_it});
            V v_ord = v_orders({v_env, v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args63) mutable -> V {
                V v_i = args63[0];
                V v_q = v_clamp({(((v_p - V(0.3)) - (v_ord[v_i] * V(0.3))) / V(0.4))});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_e = v_E[L"inCubic"_k]({v_q});
                return (v_V ? record({{L"sx"_k, (V(1) - (v_e * V(0.95)))}, {L"a"_k, (V(1) - (v_e * v_e))}}) : record({{L"sy"_k, (V(1) - (v_e * V(0.95)))}, {L"a"_k, (V(1) - (v_e * v_e))}}));
            })});
            V v_ql = v_E[L"outExpo"_k]({v_clamp({(v_p / V(0.38))})});
            V v_qr = v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.74)) / V(0.26))})});
            V v_ac = v_accentOf({v_env});
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_addPost({v_it, formula([=](Arguments args64) mutable -> V {
                V v_e = args64[0];
                V v_i = args64[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(2.5), (v_i[L"size"_k] * V(0.07))});
                    V sourceentry66 = v_lines;
                    for(V entry66 : sourceentry66.each()){
                        verifyBudget();
                        V v_L = entry66;
                        V v_pad = (v_i[L"size"_k] * V(0.1));
                        V v_a0 = (v_L[L"a0"_k] - v_pad);
                        V v_a1 = (v_L[L"a1"_k] + v_pad);
                        V v_a = v_lerp({v_a0, v_a1, v_qr});
                        V v_b = v_lerp({v_a0, v_a1, v_ql});
                        if(V((v_b - v_a) < V(1))){
                            continue;
                        }
                        V v_off = (v_L[L"c"_k] + ((v_i[L"size"_k] * (v_V ? v_sx : v_sy)) * V(0.04)));
                        v_e.invoke(L"line"_k, {(v_V ? list({list({v_off, v_a}), list({v_off, v_b})}) : list({list({v_a, v_off}), list({v_b, v_off})})), v_ac, v_lw, V(1), V(false)});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tyToDot"_v, record({
        {L"name"_k, L"点に戻る"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v, L"graphic"_v})},
        {L"ae"_k, L"shrink"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args67) mutable -> V {
            V v_env = args67[0];
            V v_it = args67[1];
            V v_p = args67[2];
            V v_ord = v_orders({v_env, v_it});
            V v_ac = v_accentOf({v_env});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args68) mutable -> V {
                V v_i = args68[0];
                V v_q = v_clamp({((v_p - (v_ord[v_i] * V(0.4))) / V(0.6))});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                if(V(v_q < V(0.5))){
                    return record({{L"s"_k, v_lerp({V(1), V(0.3), v_E[L"inCubic"_k]({(v_q / V(0.5))})})}});
                }
                V v_u = ((v_q - V(0.5)) / V(0.5));
                return record({{L"ch"_k, L"・"_v}, {L"color"_k, v_ac}, {L"s"_k, (V(1.5) * (V(1) - v_E[L"inCubic"_k]({v_u})))}, {L"a"_k, (V(1) - (v_u * v_u))}});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tyLineFeed"_v, record({
        {L"name"_k, L"改行送り"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"wipe"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args69) mutable -> V {
            V v_env = args69[0];
            V v_it = args69[1];
            V v_p = args69[2];
            V v_b = v_boxOf({v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_pad = (v_it[L"size"_k] * V(0.12));
            V v_k = (v_clamp({v_p}) * V(3));
            V v_st = minimum({V(3), V(std::floor((v_k).number()))});
            V v_f = (v_k - v_st);
            V v_step = minimum({V(1), ((v_st + v_E[L"outCubic"_k]({v_clamp({(v_f * V(2.6))})})) / V(3))});
            V v_dist = ((v_V ? v_b[L"w"_k] : v_b[L"h"_k]) + (v_it[L"size"_k] * V(0.3)));
            if(v_V){
                (v_it.at(L"clip"_k) = list({(v_b[L"x0"_k] - v_pad), (v_b[L"x1"_k] + v_pad)}));
                (v_it.at(L"x"_k) += (v_dist * v_step));
            }else{
                (v_it.at(L"clipY"_k) = list({(v_b[L"y0"_k] - v_pad), (v_b[L"y1"_k] + v_pad)}));
                (v_it.at(L"y"_k) -= (v_dist * v_step));
            }
            if(V(v_p >= V(0.999))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tyBracketClose"_v, record({
        {L"name"_k, L"括弧閉じ"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"wipe"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args70) mutable -> V {
            V v_env = args70[0];
            V v_it = args70[1];
            V v_p = args70[2];
            V v_b = v_boxOf({v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_pad = (v_it[L"size"_k] * V(0.12));
            V v_e = v_E[L"inOutCubic"_k]({v_clamp({((v_p - V(0.12)) / V(0.7))})});
            V v_half = ((((v_V ? v_b[L"h"_k] : v_b[L"w"_k]) / V(2)) + v_pad) * (V(1) - v_e));
            if(v_V){
                (v_it.at(L"clipY"_k) = list({(v_b[L"cy"_k] - v_half), (v_b[L"cy"_k] + v_half)}));
            }else{
                (v_it.at(L"clip"_k) = list({(v_b[L"cx"_k] - v_half), (v_b[L"cx"_k] + v_half)}));
            }
            if(V(v_e >= V(1))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            V v_solo = ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_layOf({v_it}).invoke(L"filter"_k, {formula([&](Arguments args71) mutable -> V {
                V v_g = args71[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })})[L"length"_k] <= V(1)));
            V v_a = (v_solo ? V(0) : (v_clamp({(v_p / V(0.12))}) * (V(1) - v_clamp({((v_p - V(0.84)) / V(0.16))}))));
            V v_col = v_accentOf({v_env});
            v_addPost({v_it, formula([=](Arguments args72) mutable -> V {
                V v_en = args72[0];
                if(V(v_en[L"pass"_k] == L"main"_v)){
                    v_drawBrackets({v_en, v_V, v_b[L"cx"_k], v_b[L"cy"_k], v_half, v_b[L"w"_k], v_b[L"h"_k], v_it[L"size"_k], v_col, v_a});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tyToIndex"_v, record({
        {L"name"_k, L"番号に変わる"_v},
        {L"tags"_k, list({L"editorial"_v, L"glitch"_v, L"graphic"_v})},
        {L"ae"_k, L"scatter"_v},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V v_it = args73[1];
            V v_p = args73[2];
            V v_lay = v_layOf({v_it});
            V v_ord = v_orders({v_env, v_it});
            V v_sub = v_subOf({v_env});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_num = cache();
            V v_k = V(0);
            V v_plain = v_lay.invoke(L"filter"_k, {formula([&](Arguments args74) mutable -> V {
                V v_g = args74[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            V v_base = (V(v_plain[L"length"_k] <= V(1)) ? round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) : V(0));
            V sourceentry75 = v_plain;
            for(V entry75 : sourceentry75.each()){
                verifyBudget();
                V v_g = entry75;
                v_num.invoke(L"set"_k, {v_g[L"i"_k], string((v_base + (++v_k))).invoke(L"padStart"_k, {V(2), L"0"_v})});
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args76) mutable -> V {
                V v_i = args76[0];
                V v_g = args76[1];
                V v_q = v_clamp({((v_p - (v_ord[v_i] * V(0.4))) / V(0.6))});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                if(V(v_q < V(0.3))){
                    return record({{L"s"_k, v_lerp({V(1), V(0.55), v_E[L"inCubic"_k]({(v_q / V(0.3))})})}});
                }
                V v_u = ((v_q - V(0.3)) / V(0.7));
                V v_o = record({{L"ch"_k, ([&](V t)->V{return bool(t) ? t : L"00"_v;})(v_num.invoke(L"get"_k, {v_i}))}, {L"s"_k, V(0.42)}, {L"color"_k, v_sub}, {L"a"_k, (V(1) - v_E[L"inCubic"_k]({v_u}))}});
                if(v_V){
                    (v_o.at(L"dx"_k) = (((-v_g[L"w"_k]) * V(0.2)) * v_u));
                }else{
                    (v_o.at(L"dy"_k) = (((-v_g[L"h"_k]) * V(0.2)) * v_u));
                }
                return v_o;
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tyKeyLast"_v, record({
        {L"name"_k, L"一字残し"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"graphic"_v})},
        {L"ae"_k, L"shrink"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args77) mutable -> V {
            V v_env = args77[0];
            V v_it = args77[1];
            V v_p = args77[2];
            V v_lay = v_layOf({v_it});
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_plain = v_lay.invoke(L"filter"_k, {formula([&](Arguments args78) mutable -> V {
                V v_g = args78[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            V v_ki = (V(v_plain[L"length"_k] > V(1)) ? v_keyOf({v_lay}) : (v_plain[V(0)] ? v_plain[V(0)][L"i"_k] : V(0)));
            V v_gk = ([&](V t)->V{return bool(t) ? t : v_plain[V(0)];})(v_lay.invoke(L"find"_k, {formula([&](Arguments args79) mutable -> V {
                V v_g = args79[0];
                return V(v_g[L"i"_k] == v_ki);
            })}));
            V v_md = V(1);
            V sourceentry80 = v_plain;
            for(V entry80 : sourceentry80.each()){
                verifyBudget();
                V v_g = entry80;
                (v_md = maximum({v_md, V(std::abs(((v_g[L"i"_k] - v_ki)).number()))}));
            }
            if(([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_plain[L"length"_k] <= V(1)))){
                V v_keep = ([&](V t)->V{return bool(t) ? V((root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))), V(5)}) % V(2)) == V(0)) : t;})(root[L"isKanji"_k]({([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : record();})(v_plain[V(0)])[L"ch"_k])}));
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    if(V(!v_keep)){
                        V v_q = v_clamp({(v_p / V(0.5))});
                        return (V(v_q >= V(1)) ? v_HIDE : record({{L"s"_k, (V(1) - (V(0.6) * v_E[L"inCubic"_k]({v_q})))}, {L"a"_k, (V(1) - v_q)}}));
                    }
                    V v_q = v_clamp({((v_p - V(0.4)) / V(0.6))});
                    return (V(v_q >= V(1)) ? v_HIDE : record({{L"s"_k, (V(1) + (v_E[L"inCubic"_k]({v_q}) * V(1.4)))}, {L"a"_k, (V(1) - v_E[L"inCubic"_k]({v_q}))}}));
                })});
                return V{};
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args82) mutable -> V {
                V v_i = args82[0];
                V v_g = args82[1];
                if(V(v_i == v_ki)){
                    V v_q = v_clamp({((v_p - V(0.45)) / V(0.55))});
                    return (V(v_q >= V(1)) ? v_HIDE : record({{L"s"_k, (V(1) + (v_E[L"inCubic"_k]({v_q}) * V(1.8)))}, {L"a"_k, (V(1) - v_E[L"inCubic"_k]({v_q}))}}));
                }
                V v_d = (V(std::abs(((v_i - v_ki)).number())) / v_md);
                V v_q = v_clamp({((v_p - ((V(1) - v_d) * V(0.2))) / V(0.45))});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_e = v_E[L"inCubic"_k]({v_q});
                return record({{L"dx"_k, (((v_gk[L"x"_k] - v_g[L"x"_k]) * v_sx) * v_e)}, {L"dy"_k, (((v_gk[L"y"_k] - v_g[L"y"_k]) * v_sy) * v_e)}, {L"s"_k, (V(1) - (V(0.6) * v_e))}, {L"a"_k, (V(1) - v_e)}});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tyUnderSink"_v, record({
        {L"name"_k, L"下線へ沈む"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"fall"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args83) mutable -> V {
            V v_env = args83[0];
            V v_it = args83[1];
            V v_p = args83[2];
            V v_lines = v_lineInfo({v_it});
            V v_ord = v_orders({v_env, v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args84) mutable -> V {
                V v_i = args84[0];
                V v_g = args84[1];
                V v_q = v_clamp({(((v_p - V(0.2)) - (v_ord[v_i] * V(0.4))) / V(0.35))});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_e = v_E[L"inCubic"_k]({v_q});
                V v_d = (v_e * V(1.25));
                return (v_V ? record({{L"dx"_k, (((-v_g[L"w"_k]) * v_sx) * v_d)}, {L"clipX"_k, list({((-V(0.55)) + v_d), V(0.7)})}}) : record({{L"dy"_k, ((v_g[L"h"_k] * v_sy) * v_d)}, {L"clipY"_k, list({(-V(0.7)), (V(0.55) - v_d)})}}));
            })});
            V v_qb = v_E[L"outExpo"_k]({v_clamp({(v_p / V(0.28))})});
            V v_qr = v_E[L"inCubic"_k]({v_clamp({((v_p - V(0.78)) / V(0.22))})});
            V v_ac = v_accentOf({v_env});
            v_addPost({v_it, formula([=](Arguments args85) mutable -> V {
                V v_e = args85[0];
                V v_i = args85[1];
                return v_inItem({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lw = maximum({V(2.5), (v_i[L"size"_k] * V(0.05))});
                    V sourceentry87 = v_lines;
                    for(V entry87 : sourceentry87.each()){
                        verifyBudget();
                        V v_L = entry87;
                        V v_a = v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_qr});
                        V v_b = v_lerp({v_L[L"a0"_k], v_L[L"a1"_k], v_qb});
                        if(V((v_b - v_a) < V(1))){
                            continue;
                        }
                        V v_off = (v_V ? (v_L[L"c"_k] - ((v_i[L"size"_k] * v_sx) * V(0.56))) : (v_L[L"c"_k] + ((v_i[L"size"_k] * v_sy) * V(0.56))));
                        v_e.invoke(L"line"_k, {(v_V ? list({list({v_off, v_a}), list({v_off, v_b})}) : list({list({v_a, v_off}), list({v_b, v_off})})), v_ac, v_lw, V(1), V(false)});
                    }
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"tyFoldVert"_v, record({
        {L"name"_k, L"縦組に折れる"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"fall"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args88) mutable -> V {
            V v_env = args88[0];
            V v_it = args88[1];
            V v_p = args88[2];
            V v_lay = v_layOf({v_it});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_ln = cache();
            V sourceentry89 = v_lay;
            for(V entry89 : sourceentry89.each()){
                verifyBudget();
                V v_g = entry89;
                if(v_isSp({v_g[L"ch"_k]})){
                    continue;
                }
                V v_L = ([&](V t)->V{return bool(t) ? t : record({{L"gs"_k, list({})}, {L"c0"_k, V(1000000000)}, {L"c1"_k, (-V(1000000000))}});})(v_ln.invoke(L"get"_k, {v_g[L"li"_k]}));
                v_L[L"gs"_k].invoke(L"push"_k, {v_g});
                (v_L.at(L"c0"_k) = minimum({v_L[L"c0"_k], (v_V ? v_g[L"y"_k] : v_g[L"x"_k])}));
                (v_L.at(L"c1"_k) = maximum({v_L[L"c1"_k], (v_V ? v_g[L"y"_k] : v_g[L"x"_k])}));
                v_ln.invoke(L"set"_k, {v_g[L"li"_k], v_L});
            }
            V v_e = v_E[L"inOutCubic"_k]({v_clamp({(v_p / V(0.5))})});
            V v_f = v_clamp({((v_p - V(0.36)) / V(0.5))});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args90) mutable -> V {
                V v_i = args90[0];
                V v_g = args90[1];
                if(V(v_f >= V(1))){
                    return v_HIDE;
                }
                V v_L = v_ln.invoke(L"get"_k, {v_g[L"li"_k]});
                if(V(!v_L)){
                    return V(nullptr);
                }
                V v_k = maximum({V(0), v_L[L"gs"_k].invoke(L"findIndex"_k, {formula([&](Arguments args91) mutable -> V {
                    V v_q = args91[0];
                    return V(v_q[L"i"_k] == v_g[L"i"_k]);
                })})});
                V v_n = v_L[L"gs"_k][L"length"_k];
                V v_mid = ((v_L[L"c0"_k] + v_L[L"c1"_k]) / V(2));
                V v_pitch = minimum({V(1.02), (((v_V ? v_env[L"W"_k] : v_env[L"H"_k]) * V(0.82)) / maximum({V(1), (v_n * (v_V ? (v_g[L"w"_k] * v_sx) : (v_g[L"h"_k] * v_sy)))}))});
                V v_off = ((v_k - ((v_n - V(1)) / V(2))) * v_pitch);
                V v_dx;
                V v_dy;
                if(V(!v_V)){
                    (v_dx = ((v_mid - v_g[L"x"_k]) * v_sx));
                    (v_dy = ((v_off * v_g[L"h"_k]) * v_sy));
                }else{
                    (v_dy = ((v_mid - v_g[L"y"_k]) * v_sy));
                    (v_dx = ((v_off * v_g[L"w"_k]) * v_sx));
                }
                V v_drift = ((v_E[L"inQuad"_k]({v_f}) * v_it[L"size"_k]) * V(0.25));
                return record({{L"dx"_k, ((v_dx * v_e) - (v_V ? v_drift : V(0)))}, {L"dy"_k, ((v_dy * v_e) + (v_V ? V(0) : v_drift))}, {L"a"_k, (V(1) - v_E[L"inQuad"_k]({v_f}))}});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"tyKeyPulse"_v, record({
        {L"name"_k, L"一字の鼓動"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"ae"_k, L"breathe"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args92) mutable -> V {
            V v_env = args92[0];
            V v_it = args92[1];
            V v_amt = args92[2];
            V v_lay = v_layOf({v_it});
            V v_plain = v_lay.invoke(L"filter"_k, {formula([&](Arguments args93) mutable -> V {
                V v_g = args93[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            if(V(!v_plain[L"length"_k])){
                return V{};
            }
            V v_b = v_env[L"beat"_k];
            V v_pulse = (v_b ? V(std::exp((((-v_b[L"since"_k]) / maximum({V(0.12), (v_b[L"len"_k] * V(0.35))}))).number())) : V(std::pow(((V(0.5) + (V(0.5) * V(std::sin((((v_env[L"ltb"_k] * root[L"TAU"_k]) * V(0.95))).number()))))).number(), (V(4)).number())));
            V v_k = (((V(0.1) * v_amt) * v_motionK({v_env})) * v_pulse);
            if(V(v_k < V(0.002))){
                return V{};
            }
            if(V(v_plain[L"length"_k] == V(1))){
                if(V(!root[L"isKanji"_k]({v_plain[V(0)][L"ch"_k]}))){
                    return V{};
                }
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    return record({{L"s"_k, (V(1) + (v_k * V(0.7)))}});
                })});
                return V{};
            }
            V v_ki = v_keyOf({v_lay});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args95) mutable -> V {
                V v_i = args95[0];
                return (V(v_i == v_ki) ? record({{L"s"_k, (V(1) + v_k)}}) : V(nullptr));
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"tyReadCursor"_v, record({
        {L"name"_k, L"読み送り"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"wave"_v},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args96) mutable -> V {
            V v_env = args96[0];
            V v_it = args96[1];
            V v_amt = args96[2];
            if(V(v_amt < V(0.3))){
                return V{};
            }
            V v_lay = v_layOf({v_it});
            V v_plain = v_lay.invoke(L"filter"_k, {formula([&](Arguments args97) mutable -> V {
                V v_g = args97[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            V v_n = v_plain[L"length"_k];
            if(V(!v_n)){
                return V{};
            }
            V v_ac = v_accentOf({v_env});
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_lift = ((v_it[L"size"_k] * V(0.07)) * minimum({V(1), v_motionK({v_env})}));
            V v_rate = (v_env[L"beat"_k] ? (V(1) / maximum({V(0.2), v_env[L"beat"_k][L"len"_k]})) : V(4));
            V v_tot = (V(v_n <= V(1)) ? v_cutN({v_env}) : v_n);
            V v_pos = (V(std::floor(((v_env[L"ltb"_k] * v_rate)).number())) % (v_tot + V(2)));
            V v_frac = ((v_env[L"ltb"_k] * v_rate) % V(1));
            V v_up = (v_E[L"outCubic"_k]({v_clamp({(v_frac * V(4))})}) * (V(1) - v_E[L"inCubic"_k]({v_clamp({((v_frac - V(0.6)) / V(0.4))})})));
            if(V(v_n <= V(1))){
                if(V((round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) % (v_tot + V(2))) != v_pos)){
                    return V{};
                }
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                    return (v_V ? record({{L"dx"_k, (v_lift * v_up)}, {L"color"_k, v_ac}}) : record({{L"dy"_k, ((-v_lift) * v_up)}, {L"color"_k, v_ac}}));
                })});
                return V{};
            }
            V v_gi = (V(v_pos < v_n) ? v_plain[v_pos][L"i"_k] : (-V(1)));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args99) mutable -> V {
                V v_i = args99[0];
                return (V(v_i == v_gi) ? (v_V ? record({{L"dx"_k, (v_lift * v_up)}, {L"color"_k, v_ac}}) : record({{L"dy"_k, ((-v_lift) * v_up)}, {L"color"_k, v_ac}})) : V(nullptr));
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"tyOutlineBlink"_v, record({
        {L"name"_k, L"白抜き明滅"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"pop"_v})},
        {L"ae"_k, L"glitchtick"_v},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args100) mutable -> V {
            V v_env = args100[0];
            V v_it = args100[1];
            V v_amt = args100[2];
            V v_lay = v_layOf({v_it});
            V v_plain = v_lay.invoke(L"filter"_k, {formula([&](Arguments args101) mutable -> V {
                V v_g = args101[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            if(V(!v_plain[L"length"_k])){
                return V{};
            }
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_st = (v_env[L"step"_k] >> V(1));
            if(V(root[L"r"_k]({v_seed, v_st, V(41)}) > (((V(0.28) * v_amt) * (V(0.5) + (V(0.5) * v_motionK({v_env})))) / (V(v_plain[L"length"_k] == V(1)) ? maximum({V(1), (v_cutN({v_env}) * V(0.5))}) : V(1))))){
                return V{};
            }
            V v_pick = v_plain[(root[L"h"_k]({v_seed, v_st, V(42)}) % v_plain[L"length"_k])][L"i"_k];
            V v_two = (([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_seed, v_st, V(43)}) < V(0.3)) : t;})(V(v_plain[L"length"_k] > V(3))) ? v_plain[(root[L"h"_k]({v_seed, v_st, V(44)}) % v_plain[L"length"_k])][L"i"_k] : (-V(1)));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args102) mutable -> V {
                V v_i = args102[0];
                return (([&](V t)->V{return bool(t) ? t : V(v_i == v_two);})(V(v_i == v_pick)) ? record({{L"outline"_k, V(true)}}) : V(nullptr));
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"tyTrackStep"_v, record({
        {L"name"_k, L"字間ステップ"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"breathe"_v},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args103) mutable -> V {
            V v_env = args103[0];
            V v_it = args103[1];
            V v_amt = args103[2];
            if(V(v_layOf({v_it}).invoke(L"filter"_k, {formula([&](Arguments args104) mutable -> V {
                V v_g = args104[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })})[L"length"_k] < V(2))){
                return V{};
            }
            V v_len = (v_env[L"beat"_k] ? maximum({V(0.25), v_env[L"beat"_k][L"len"_k]}) : V(0.55));
            V v_t = (v_env[L"ltb"_k] / v_len);
            V v_k = V(std::floor((v_t).number()));
            V v_f = (v_t - v_k);
            V v_lv = list({V(0), V(1), V(2), V(1)});
            V v_a = v_lv[(v_k % V(4))];
            V v_b = v_lv[((v_k + V(1)) % V(4))];
            V v_v = v_lerp({v_a, v_b, v_E[L"outExpo"_k]({v_clamp({((v_f - V(0.85)) / V(0.15))})})});
            (v_it.at(L"track"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) + (((v_v * V(0.05)) * v_amt) * minimum({V(1.2), v_motionK({v_env})}))));
            (v_it.at(L"_m"_k) = V(nullptr));
            (v_it.at(L"_lay"_k) = V(nullptr));
            return {};
        })}
    })});
}
}
