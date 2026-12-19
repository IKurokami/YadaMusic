// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_horrorB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_horrorB(V root){
    V v_E = root[L"E"_k];
    V v_P = L"x2horrorB"_v;
    V v_TAGS = list({L"horror"_v});
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_TAU = root[L"TAU"_k];
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_key = args1[1];
        V v_def = args1[2];
        return root[L"register"_k]({v_g, v_key, v_def, v_P});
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
        return (([&](V t)->V{return bool(t) ? v_isHex({v_b}) : t;})(v_isHex({v_a})) ? root[L"mix"_k]({v_a, v_b, v_clamp({v_t})}) : (V(v_t < V(0.5)) ? v_a : v_b));
    });
    V v_motionK = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return v_clamp({((([&](V t)->V{return bool(t) ? V((v_env[L"fx"_k][L"motion"_k]).present()) : t;})(v_env[L"fx"_k]) ? v_env[L"fx"_k][L"motion"_k] : V(0.7)) / V(0.7)), V(0), V(1.6)});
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
    V v_isDark = formula([=](Arguments args9) mutable -> V {
        V v_c = args9[0];
        return V(root[L"lum"_k]({v_c}) < V(0.45));
    });
    V v_nightC = formula([=](Arguments args10) mutable -> V {
        V v_sc = args10[0];
        return root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, (v_isDark({v_sc[L"bg"_k]}) ? V(0.72) : V(0.9))});
    });
    V v_orderOf = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_it = args11[1];
        V v_N = v_cutN({v_env});
        V v_mi = ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]));
        return formula([=](Arguments args12) mutable -> V {
            V v_i = args12[0];
            V v_n = args12[1];
            return (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : (V(v_N > V(1)) ? v_clamp({(v_mi / (v_N - V(1)))}) : V(0)));
        });
    });
    V v_indexOf = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        V v_it = args13[1];
        V v_N = v_cutN({v_env});
        V v_mi = round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])));
        return formula([=](Arguments args14) mutable -> V {
            V v_i = args14[0];
            V v_n = args14[1];
            return (V(v_n > V(1)) ? v_i : (V(v_N > V(1)) ? minimum({(v_N - V(1)), maximum({V(0), v_mi})}) : V(0)));
        });
    });
    V v_addPre = formula([=](Arguments args15) mutable -> V {
        V v_it = args15[0];
        V v_f = args15[1];
        V v_p = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_p ? formula([=](Arguments args16) mutable -> V {
            V v_e = args16[0];
            V v_i = args16[1];
            v_p({v_e, v_i});
            v_f({v_e, v_i});
            return {};
        }) : v_f));
        return {};
    });
    V v_addPost = formula([=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_f = args17[1];
        V v_p = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_p ? formula([=](Arguments args18) mutable -> V {
            V v_e = args18[0];
            V v_i = args18[1];
            V v_b = args18[2];
            v_p({v_e, v_i, v_b});
            v_f({v_e, v_i, v_b});
            return {};
        }) : v_f));
        return {};
    });
    V v_bare = formula([=](Arguments args19) mutable -> V {
        V v_i = args19[0];
        V v_extra = args19[1];
        return assign({record(), v_i, record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"patternBg"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}, {L"strokeDash"_k, V(nullptr)}, {L"strokeUnder"_k, V(false)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"clip"_k, V(nullptr)}, {L"clipY"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"blend"_k, V(nullptr)}, {L"_lay"_k, V(nullptr)}}), ([&](V t)->V{return bool(t) ? t : record();})(v_extra)});
    });
    V v_inItem = formula([=](Arguments args20) mutable -> V {
        V v_env = args20[0];
        V v_it = args20[1];
        V v_fn = args20[2];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * root[L"DEG"_k])});
        }
        if(v_it[L"skew"_k]){
            v_ctx.invoke(L"transform"_k, {V(1), V(0), V(std::tan(((v_it[L"skew"_k] * root[L"DEG"_k])).number())), V(1), V(0), V(0)});
        }
        {OnExit cleanup21{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({});
        }}
        return {};
    });
    V v_alive = formula([=](Arguments args22) mutable -> V {
        V v_it = args22[0];
        V v_amin = fallback(args22[1], V(0.9));
        return ([&](V t)->V{return bool(t) ? V(v_it[L"size"_k] > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(!V(!v_it[L"text"_k])) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= v_amin) : t;})(V(v_it[L"fill"_k] != V(false)))));
    });
    V v_scaleAbout = formula([=](Arguments args23) mutable -> V {
        V v_env = args23[0];
        V v_it = args23[1];
        V v_s = args23[2];
        V v_cx = (v_env[L"W"_k] / V(2));
        V v_cy = (v_env[L"H"_k] / V(2));
        (v_it.at(L"x"_k) = (v_cx + ((v_it[L"x"_k] - v_cx) * v_s)));
        (v_it.at(L"y"_k) = (v_cy + ((v_it[L"y"_k] - v_cy) * v_s)));
        (v_it.at(L"size"_k) *= v_s);
        return {};
    });
    V v_uneasyTimes = formula([=](Arguments args24) mutable -> V {
        V v_seed = args24[0];
        V v_N = args24[1];
        V v_span = args24[2];
        V v_gaps = list({});
        V v_tot = V(0);
        for(V v_k = V(0); V(v_k < v_N); (v_k++)){
            verifyBudget();
            V v_r = root[L"r"_k]({v_seed, v_k, V(917)});
            V v_g = (V(0.3) + (V(v_r < V(0.25)) ? V(2) : v_r));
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
    V v_ranks = formula([=](Arguments args25) mutable -> V {
        V v_seed = args25[0];
        V v_N = args25[1];
        V v_salt = args25[2];
        V v_a = list({});
        for(V v_k = V(0); V(v_k < v_N); (v_k++)){
            verifyBudget();
            v_a.invoke(L"push"_k, {v_k});
        }
        v_a.invoke(L"sort"_k, {formula([&](Arguments args26) mutable -> V {
            V v_x = args26[0];
            V v_y = args26[1];
            return ([&](V t)->V{return bool(t) ? t : (v_x - v_y);})((root[L"r"_k]({v_seed, v_x, v_salt}) - root[L"r"_k]({v_seed, v_y, v_salt})));
        })});
        V v_rk = array(v_N);
        for(V v_k = V(0); V(v_k < v_N); (v_k++)){
            verifyBudget();
            (v_rk.at(v_a[v_k]) = v_k);
        }
        return v_rk;
    });
    auto* state_v_gcd_1 = pool->make(V{});
    (*state_v_gcd_1) = formula([=](Arguments args27) mutable -> V {
        V v_a = args27[0];
        V v_b = args27[1];
        return (v_b ? (*state_v_gcd_1)({v_b, (v_a % v_b)}) : v_a);
    });
    V v_ahr = formula([=](Arguments args28) mutable -> V {
        V v_k = args28[0];
        V v_a = args28[1];
        V v_b = args28[2];
        return (V(v_k < v_a) ? v_E[L"outCubic"_k]({(v_k / v_a)}) : (V(v_k > v_b) ? (V(1) - v_E[L"inOutCubic"_k]({((v_k - v_b) / maximum({V(0.001), (V(1) - v_b)}))})) : V(1)));
    });
    v_reg({L"enter"_v, L"hzAlreadyThere"_v, record({
        {L"name"_k, L"闇に居た"_v},
        {L"en"_k, L"Already There"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(1.3)},
        {L"ae"_k, L"blur"_v},
        {L"minDur"_k, V(0.9)},
        {L"inDur"_k, formula([=](Arguments args29) mutable -> V {
            V v_dur = args29[0];
            return v_clamp({(v_dur * V(0.5)), V(0.6), V(1.4)});
        })},
        {L"apply"_k, formula([=](Arguments args30) mutable -> V {
            V v_env = args30[0];
            V v_it = args30[1];
            V v_p = args30[2];
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_c0 = v_colOf({v_it});
            V v_dk = v_mixC({v_c0, v_env[L"sc"_k][L"bg"_k], V(0.78)});
            V v_on = minimum({V(1), (v_p / V(0.1))});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args31) mutable -> V {
                V v_i = args31[0];
                V v_g = args31[1];
                V v_n = args31[2];
                V v_k = root[L"h"_k]({v_cs, v_idx({v_i, v_n}), V(211)});
                V v_t0 = (root[L"r"_k]({v_k, V(1)}) * V(0.5));
                V v_len = (V(0.22) + (root[L"r"_k]({v_k, V(2)}) * V(0.28)));
                V v_q = v_clamp({((v_p - v_t0) / v_len)});
                V v_lv = v_clamp({(v_E[L"inOutSine"_k]({v_q}) - ((V(std::sin(((v_q * V(3.141592653589793))).number())) * V(0.3)) * root[L"r"_k]({v_k, V(3)})))});
                if(V(v_lv >= V(0.999))){
                    return V(nullptr);
                }
                return record({{L"a"_k, (v_lerp({V(0.1), V(1), v_lv}) * v_on)}, {L"color"_k, v_mixC({v_dk, v_c0, v_lv})}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hzUnwatched"_v, record({
        {L"name"_k, L"目を離した隙"_v},
        {L"en"_k, L"While Unwatched"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"editorial"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"type"_v},
        {L"minDur"_k, V(0.9)},
        {L"inDur"_k, formula([=](Arguments args32) mutable -> V {
            V v_dur = args32[0];
            return v_clamp({(v_dur * V(0.55)), V(0.55), V(1.5)});
        })},
        {L"apply"_k, formula([=](Arguments args33) mutable -> V {
            V v_env = args33[0];
            V v_it = args33[1];
            V v_p = args33[2];
            V v_cs = v_cseed({v_env});
            V v_N = v_cutN({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_hop = maximum({V(1), round((v_N * V(0.38)))});
            while(V((*state_v_gcd_1)({v_hop, v_N}) != V(1))){
                verifyBudget();
                (v_hop++);
            }
            V v_start = (root[L"h"_k]({v_cs, V(221)}) % v_N);
            V v_slot = array(v_N);
            for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                verifyBudget();
                (v_slot.at(((v_start + (v_k * v_hop)) % v_N)) = v_k);
            }
            V v_gap = (V(0.86) / v_N);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args34) mutable -> V {
                V v_i = args34[0];
                V v_g = args34[1];
                V v_n = args34[2];
                V v_ix = v_idx({v_i, v_n});
                V v_q = (v_p - (v_slot[v_ix] * v_gap));
                if(V(v_q < V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= v_gap)){
                    return V(nullptr);
                }
                return record({{L"a"_k, V(0.3)}, {L"dy"_k, ((v_sz * V(0.05)) * (V(root[L"r"_k]({v_cs, v_ix, V(222)}) < V(0.5)) ? (-V(1)) : V(1)))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hzShakyHand"_v, record({
        {L"name"_k, L"震える筆跡"_v},
        {L"en"_k, L"Unsteady Hand"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"editorial"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(1)},
        {L"inDur"_k, formula([=](Arguments args35) mutable -> V {
            V v_dur = args35[0];
            return v_clamp({(v_dur * V(0.55)), V(0.7), V(1.5)});
        })},
        {L"apply"_k, formula([=](Arguments args36) mutable -> V {
            V v_env = args36[0];
            V v_it = args36[1];
            V v_p = args36[2];
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_u = (v_p / V(0.8));
            if(V(v_u < V(1))){
                V v_seg = V(std::floor(((v_u * V(4))).number()));
                V v_f = ((v_u * V(4)) - v_seg);
                (v_it.at(L"dash"_k) = ((v_seg + v_E[L"inOutCubic"_k]({v_clamp({(v_f * V(1.7))})})) / V(4)));
            }
            (v_it.at(L"fillAlpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"fillAlpha"_k]) * root[L"smooth"_k]({V(0.78), V(1), v_p})));
            if(V(!V(v_it[L"stroke"_k] > V(0)))){
                (v_it.at(L"stroke"_k) = maximum({V(0.6), ((v_sz * V(0.03)) * (V(1) - root[L"smooth"_k]({V(0.82), V(1), v_p})))}));
            }
            V v_tr = (V(1) - root[L"smooth"_k]({V(0.7), V(1), v_p}));
            if(V(v_tr > V(0.01))){
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args37) mutable -> V {
                    V v_i = args37[0];
                    V v_g = args37[1];
                    V v_n = args37[2];
                    V v_k = root[L"h"_k]({v_cs, v_idx({v_i, v_n}), V(231)});
                    return record({{L"dx"_k, (((root[L"noise1"_k]({(v_p * V(38)), v_k}) * v_sz) * V(0.028)) * v_tr)}, {L"dy"_k, (((root[L"noise1"_k]({((v_p * V(31)) + V(7)), (v_k + V(1))}) * v_sz) * V(0.035)) * v_tr)}, {L"rot"_k, ((root[L"noise1"_k]({((v_p * V(17)) + V(3)), (v_k + V(2))}) * V(3.5)) * v_tr)}});
                })});
            }
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hzFloorSeep"_v, record({
        {L"name"_k, L"床下から滲む"_v},
        {L"en"_k, L"Seeping Up"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.8)},
        {L"inDur"_k, formula([=](Arguments args38) mutable -> V {
            V v_dur = args38[0];
            return v_clamp({(v_dur * V(0.5)), V(0.55), V(1.3)});
        })},
        {L"apply"_k, formula([=](Arguments args39) mutable -> V {
            V v_env = args39[0];
            V v_it = args39[1];
            V v_p = args39[2];
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_c0 = v_colOf({v_it});
            V v_dk = v_mixC({v_c0, v_env[L"sc"_k][L"bg"_k], V(0.6)});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args40) mutable -> V {
                V v_i = args40[0];
                V v_g = args40[1];
                V v_n = args40[2];
                V v_k = root[L"h"_k]({v_cs, v_idx({v_i, v_n}), V(241)});
                V v_t0 = (root[L"r"_k]({v_k, V(1)}) * V(0.38));
                V v_len = (V(0.4) + (root[L"r"_k]({v_k, V(2)}) * V(0.22)));
                V v_q = v_clamp({((v_p - v_t0) / v_len)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_st = (V(0.3) + (root[L"r"_k]({v_k, V(3)}) * V(0.2)));
                V v_e = (V(v_q < V(0.4)) ? (v_st * v_E[L"outCubic"_k]({(v_q / V(0.4))})) : (V(v_q < V(0.58)) ? v_st : v_lerp({v_st, V(1), v_E[L"inOutCubic"_k]({((v_q - V(0.58)) / V(0.42))})})));
                return record({{L"clipY"_k, list({(V(0.7) - (v_e * V(1.4))), V(0.75)})}, {L"dy"_k, (((V(1) - v_e) * v_sz) * V(0.16))}, {L"color"_k, (V(v_e < V(0.98)) ? v_mixC({v_dk, v_c0, v_e}) : V(nullptr))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hzTooClose"_v, record({
        {L"name"_k, L"近すぎる"_v},
        {L"en"_k, L"Too Close"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"zoom"_v},
        {L"minDur"_k, V(0.9)},
        {L"inDur"_k, formula([=](Arguments args41) mutable -> V {
            V v_dur = args41[0];
            return v_clamp({(v_dur * V(0.45)), V(0.55), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args42) mutable -> V {
            V v_env = args42[0];
            V v_it = args42[1];
            V v_p = args42[2];
            V v_lv = list({V(1.12), V(1.07), V(1.03), V(1)});
            V v_at = list({V(0.5), V(0.68), V(0.86)});
            V v_s = (v_lv[V(0)] + (V(0.015) * minimum({V(1), (v_p / V(0.5))})));
            for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                verifyBudget();
                if(V(v_p >= v_at[v_k])){
                    (v_s = v_lerp({(V(v_k == V(0)) ? (v_lv[V(0)] + V(0.015)) : v_lv[v_k]), v_lv[(v_k + V(1))], v_E[L"outExpo"_k]({v_clamp({((v_p - v_at[v_k]) / V(0.07))})})}));
                }
            }
            v_scaleAbout({v_env, v_it, v_s});
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * minimum({V(1), (v_p / V(0.06))})));
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hzWrongGlyph"_v, record({
        {L"name"_k, L"逆さの一字"_v},
        {L"en"_k, L"One Upside Down"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"editorial"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"flicker"_v},
        {L"minDur"_k, V(0.9)},
        {L"inDur"_k, formula([=](Arguments args43) mutable -> V {
            V v_dur = args43[0];
            return v_clamp({(v_dur * V(0.5)), V(0.6), V(1.2)});
        })},
        {L"apply"_k, formula([=](Arguments args44) mutable -> V {
            V v_env = args44[0];
            V v_it = args44[1];
            V v_p = args44[2];
            V v_cs = v_cseed({v_env});
            V v_N = v_cutN({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_ord = v_orderOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_st = v_env[L"step"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_pick = (root[L"h"_k]({v_cs, V(251)}) % v_N);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args45) mutable -> V {
                V v_i = args45[0];
                V v_g = args45[1];
                V v_n = args45[2];
                V v_a = root[L"smooth"_k]({V(0), V(0.3), (v_p - (v_ord({v_i, v_n}) * V(0.12)))});
                if(V(v_idx({v_i, v_n}) != v_pick)){
                    return (V(v_a >= V(0.999)) ? V(nullptr) : (V(v_a <= V(0)) ? v_HIDE : record({{L"a"_k, v_a}})));
                }
                if(V(v_a <= V(0))){
                    return v_HIDE;
                }
                if(V(v_p < V(0.58))){
                    return record({{L"a"_k, v_a}, {L"rot"_k, V(180)}, {L"color"_k, v_acc}});
                }
                if(V(v_p < V(0.7))){
                    return record({{L"rot"_k, (V(180) + (root[L"rs"_k]({v_cs, v_st, V(252)}) * V(9)))}, {L"dx"_k, ((root[L"rs"_k]({v_cs, v_st, V(253)}) * v_sz) * V(0.03))}, {L"color"_k, v_acc}});
                }
                V v_q = v_clamp({((v_p - V(0.7)) / V(0.24))});
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                return record({{L"rot"_k, (V(180) * (V(1) - v_E[L"outBack"_k]({v_q, V(1.5)})))}, {L"color"_k, (V(v_q < V(0.5)) ? v_acc : V(nullptr))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hzFromScratch"_v, record({
        {L"name"_k, L"掻き傷から"_v},
        {L"en"_k, L"From Scratches"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v, L"glitch"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"inDur"_k, formula([=](Arguments args46) mutable -> V {
            V v_dur = args46[0];
            return v_clamp({(v_dur * V(0.42)), V(0.4), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args47) mutable -> V {
            V v_env = args47[0];
            V v_it = args47[1];
            V v_p = args47[2];
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args48) mutable -> V {
                V v_i = args48[0];
                V v_g = args48[1];
                V v_n = args48[2];
                V v_k = root[L"h"_k]({v_cs, v_idx({v_i, v_n}), V(261)});
                V v_q = v_clamp({((v_p - (root[L"r"_k]({v_k, V(1)}) * V(0.45))) / V(0.52))});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_R = ((V(root[L"r"_k]({v_k, V(2)}) < V(0.5)) ? (-V(1)) : V(1)) * (V(28) + (root[L"r"_k]({v_k, V(3)}) * V(30))));
                if(V(v_q < V(0.38))){
                    return record({{L"sx"_k, V(0.05)}, {L"sy"_k, v_lerp({V(0.12), V(1.35), v_E[L"outCubic"_k]({(v_q / V(0.38))})})}, {L"rot"_k, v_R}});
                }
                V v_e = v_E[L"inOutCubic"_k]({((v_q - V(0.38)) / V(0.62))});
                return record({{L"sx"_k, v_lerp({V(0.05), V(1), v_e})}, {L"sy"_k, v_lerp({V(1.35), V(1), v_e})}, {L"rot"_k, (v_R * (V(1) - v_e))}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hzLateSnap"_v, record({
        {L"name"_k, L"ずれて昇る"_v},
        {L"en"_k, L"Crooked Rise"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"pop"_v},
        {L"minDur"_k, V(0.8)},
        {L"inDur"_k, formula([=](Arguments args49) mutable -> V {
            V v_dur = args49[0];
            return v_clamp({(v_dur * V(0.5)), V(0.55), V(1.3)});
        })},
        {L"apply"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_it = args50[1];
            V v_p = args50[2];
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_at = V(0.86);
            V v_u = minimum({V(1), (v_p / v_at)});
            V v_e = (V(v_p < v_at) ? V(0) : v_E[L"outExpo"_k]({((v_p - v_at) / (V(1) - v_at))}));
            V v_w = (V(1) - v_e);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args51) mutable -> V {
                V v_i = args51[0];
                V v_g = args51[1];
                V v_n = args51[2];
                V v_k = root[L"h"_k]({v_cs, v_idx({v_i, v_n}), V(271)});
                return record({{L"dx"_k, (((root[L"rs"_k]({v_k, V(1)}) * v_sz) * V(0.1)) * v_w)}, {L"dy"_k, ((((root[L"rs"_k]({v_k, V(2)}) * v_sz) * V(0.09)) + (((V(1) - v_u) * v_sz) * V(0.55))) * v_w)}, {L"rot"_k, ((root[L"rs"_k]({v_k, V(3)}) * V(11)) * v_w)}, {L"a"_k, v_lerp({(v_lerp({V(0.12), V(0.62), v_u}) * minimum({V(1), (v_p / V(0.1))})), V(1), v_e})}});
            })});
            return {};
        })}
    })});
    v_reg({L"enter"_v, L"hzLampSweep"_v, record({
        {L"name"_k, L"灯りが二度"_v},
        {L"en"_k, L"Second Pass"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(1.1)},
        {L"inDur"_k, formula([=](Arguments args52) mutable -> V {
            V v_dur = args52[0];
            return v_clamp({(v_dur * V(0.55)), V(0.8), V(1.6)});
        })},
        {L"apply"_k, formula([=](Arguments args53) mutable -> V {
            V v_env = args53[0];
            V v_it = args53[1];
            V v_p = args53[2];
            V v_W = v_env[L"W"_k];
            V v_H = v_env[L"H"_k];
            V v_xa = ((-V(0.14)) * v_W);
            V v_xb = (V(1.14) * v_W);
            V v_bw = (v_W * V(0.13));
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_dir = V((root[L"h"_k]({v_cseed({v_env}), V(281)}) & V(1)) == V(1));
            V v_at = formula([=](Arguments args54) mutable -> V {
                V v_g = args54[0];
                V v_u = ((v_it[L"x"_k] + (v_g[L"x"_k] * v_sx)) + (((v_it[L"y"_k] + (v_g[L"y"_k] * v_sy)) - (v_H / V(2))) * V(0.3)));
                return (v_dir ? (v_W - v_u) : v_u);
            });
            if(V(v_p < V(0.42))){
                V v_X = v_lerp({v_xa, v_xb, (v_p / V(0.42))});
                v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args55) mutable -> V {
                    V v_i = args55[0];
                    V v_g = args55[1];
                    V v_a = (V(1) - (V(std::abs(((v_at({v_g}) - v_X)).number())) / v_bw));
                    return (V(v_a <= V(0)) ? v_HIDE : record({{L"a"_k, (V(0.85) * v_E[L"outQuad"_k]({v_a}))}}));
                })});
            }else{
                if(V(v_p < V(0.48))){
                    v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                        return v_HIDE;
                    })});
                }else{
                    if(V(v_p < V(0.94))){
                        V v_X = v_lerp({v_xa, v_xb, ((v_p - V(0.48)) / V(0.46))});
                        v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args57) mutable -> V {
                            V v_i = args57[0];
                            V v_g = args57[1];
                            V v_d = (v_at({v_g}) - v_X);
                            if(V(v_d <= V(0))){
                                return V(nullptr);
                            }
                            V v_a = (V(1) - (v_d / v_bw));
                            return (V(v_a <= V(0)) ? v_HIDE : record({{L"a"_k, (V(0.85) * v_E[L"outQuad"_k]({v_a}))}}));
                        })});
                    }
                }
            }
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hzOutOfLight"_v, record({
        {L"name"_k, L"灯りの外へ"_v},
        {L"en"_k, L"Out Of Light"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args58) mutable -> V {
            V v_dur = args58[0];
            return v_clamp({(v_dur * V(0.45)), V(0.5), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args59) mutable -> V {
            V v_env = args59[0];
            V v_it = args59[1];
            V v_p = args59[2];
            V v_bx = root[L"itemBox"_k]({v_it});
            V v_sz = v_it[L"size"_k];
            V v_c0 = v_colOf({v_it});
            V v_dk = v_nightC({v_env[L"sc"_k]});
            V v_edge = v_lerp({(v_bx[L"y0"_k] - (v_sz * V(0.4))), (v_bx[L"y1"_k] + (v_sz * V(0.75))), v_E[L"inOutSine"_k]({v_clamp({(v_p / V(0.92))})})});
            (v_it.at(L"y"_k) += ((v_E[L"inQuad"_k]({v_p}) * v_sz) * V(0.45)));
            (v_it.at(L"clipY"_k) = list({v_edge, (v_edge + (v_env[L"H"_k] * V(3)))}));
            V v_d = root[L"smooth"_k]({V(0), V(0.75), v_p});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                return record({{L"color"_k, v_mixC({v_c0, v_dk, (v_d * V(0.7))})}});
            })});
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.8), V(1), v_p}))));
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hzTaken"_v, record({
        {L"name"_k, L"攫われる"_v},
        {L"en"_k, L"Taken"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"emotional"_v})})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"scatter"_v},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args61) mutable -> V {
            V v_dur = args61[0];
            return v_clamp({(v_dur * V(0.48)), V(0.5), V(1.2)});
        })},
        {L"apply"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_it = args62[1];
            V v_p = args62[2];
            V v_cs = v_cseed({v_env});
            V v_N = v_cutN({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_st = v_env[L"step"_k];
            V v_W = v_env[L"W"_k];
            V v_rk = v_ranks({v_cs, v_N, V(311)});
            V v_times = v_uneasyTimes({v_cs, v_N, V(0.8)});
            V v_side = ((root[L"h"_k]({v_cs, V(312)}) & V(1)) ? V(1) : (-V(1)));
            V v_len = V(0.1);
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args63) mutable -> V {
                V v_i = args63[0];
                V v_g = args63[1];
                V v_n = args63[2];
                V v_ix = v_idx({v_i, v_n});
                V v_q = ((v_p - v_times[v_rk[v_ix]]) / v_len);
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                if(V(v_q < V(0))){
                    V v_tr = v_clamp({(V(1) + (v_q / V(2.5)))});
                    return (V(v_tr > V(0)) ? record({{L"dx"_k, (((((-v_side) * v_sz) * V(0.05)) * v_tr) + (((root[L"rs"_k]({v_cs, v_ix, v_st, V(313)}) * v_sz) * V(0.02)) * v_tr))}, {L"rot"_k, ((root[L"rs"_k]({v_cs, v_ix, v_st, V(314)}) * V(5)) * v_tr)}}) : V(nullptr));
                }
                V v_e = v_E[L"inCubic"_k]({v_q});
                return record({{L"dx"_k, (((v_side * v_e) * v_W) * V(0.85))}, {L"sx"_k, (V(1) + (v_q * V(3.5)))}, {L"sy"_k, (V(1) - (v_q * V(0.35)))}, {L"a"_k, (V(1) - (V(0.6) * v_q))}});
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hzThumbSmear"_v, record({
        {L"name"_k, L"指で擦る"_v},
        {L"en"_k, L"Thumb Smear"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"editorial"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"blur"_v},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args64) mutable -> V {
            V v_dur = args64[0];
            return v_clamp({(v_dur * V(0.5)), V(0.6), V(1.2)});
        })},
        {L"apply"_k, formula([=](Arguments args65) mutable -> V {
            V v_env = args65[0];
            V v_it = args65[1];
            V v_p = args65[2];
            if(V(v_p >= V(0.9))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_sz = v_it[L"size"_k];
            V v_k = minimum({V(2), V(std::floor(((v_p / V(0.3))).number()))});
            V v_v = ((v_p / V(0.3)) - v_k);
            V v_L = list({V(1), V(0.62), V(0.3), V(0)});
            V v_dir = (((root[L"h"_k]({v_cseed({v_env}), V(321)}) + v_k) & V(1)) ? V(1) : (-V(1)));
            V v_sw = V(std::sin(((v_v * V(3.141592653589793))).number()));
            (v_it.at(L"x"_k) += (((v_dir * v_sw) * v_sz) * V(0.1)));
            (v_it.at(L"y"_k) += (((v_sw * v_sz) * V(0.015)) * (v_k - V(1))));
            (v_it.at(L"streak"_k) = record({{L"n"_k, V(4)}, {L"dx"_k, ((((-v_dir) * v_sz) * V(0.13)) * v_sw)}, {L"a"_k, (V(0.5) * v_sw)}}));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_lerp({v_L[v_k], v_L[(v_k + V(1))], root[L"smooth"_k]({V(0.15), V(0.85), v_v})})));
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hzRetinal"_v, record({
        {L"name"_k, L"目に焼きつく"_v},
        {L"en"_k, L"Retinal Burn"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"graphic"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"blur"_v},
        {L"outDur"_k, formula([=](Arguments args66) mutable -> V {
            V v_dur = args66[0];
            return v_clamp({(v_dur * V(0.45)), V(0.5), V(1.1)});
        })},
        {L"apply"_k, formula([=](Arguments args67) mutable -> V {
            V v_env = args67[0];
            V v_it = args67[1];
            V v_p = args67[2];
            if(V(v_p < V(0.06))){
                return V{};
            }
            V v_q = ((v_p - V(0.06)) / V(0.94));
            V v_sz = v_it[L"size"_k];
            V v_col = v_mixC({v_colOf({v_it}), v_env[L"sc"_k][L"bg"_k], V(0.3)});
            V v_a = (V(0.85) * (V(1) - v_E[L"outQuad"_k]({v_q})));
            (v_it.at(L"shadow"_k) = V(nullptr));
            (v_it.at(L"extrude"_k) = V(nullptr));
            if(V(!V(v_it[L"stroke"_k] > V(0)))){
                (v_it.at(L"stroke"_k) = maximum({V(1), (v_sz * V(0.018))}));
            }
            (v_it.at(L"strokeColor"_k) = v_col);
            v_scaleAbout({v_env, v_it, (V(1) + (V(0.05) * v_q))});
            (v_it.at(L"y"_k) -= ((v_sz * V(0.04)) * v_q));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                return (V(v_a <= V(0.004)) ? v_HIDE : record({{L"outline"_k, V(true)}, {L"color"_k, v_col}, {L"a"_k, v_a}}));
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hzDragCorner"_v, record({
        {L"name"_k, L"隅へ引きずる"_v},
        {L"en"_k, L"Dragged Off"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(1)},
        {L"outDur"_k, formula([=](Arguments args69) mutable -> V {
            V v_dur = args69[0];
            return v_clamp({(v_dur * V(0.5)), V(0.6), V(1.2)});
        })},
        {L"apply"_k, formula([=](Arguments args70) mutable -> V {
            V v_env = args70[0];
            V v_it = args70[1];
            V v_p = args70[2];
            V v_cs = v_cseed({v_env});
            V v_W = v_env[L"W"_k];
            V v_H = v_env[L"H"_k];
            V v_st = v_env[L"step"_k];
            V v_sxn = ((root[L"h"_k]({v_cs, V(331)}) & V(1)) ? V(1) : (-V(1)));
            V v_syn = (V(root[L"r"_k]({v_cs, V(332)}) < V(0.75)) ? V(1) : (-V(1)));
            V v_g = (V(v_p < V(0.3)) ? (V(0.07) * v_E[L"outCubic"_k]({v_clamp({((v_p - V(0.04)) / V(0.14))})})) : (V(v_p < V(0.58)) ? v_lerp({V(0.07), V(0.24), v_E[L"outCubic"_k]({v_clamp({((v_p - V(0.3)) / V(0.14))})})}) : v_lerp({V(0.24), V(1), v_E[L"inCubic"_k]({((v_p - V(0.58)) / V(0.42))})})));
            V v_rest = (([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_p < V(0.58)) : t;})(V(v_p > V(0.46)));})(([&](V t)->V{return bool(t) ? V(v_p < V(0.3)) : t;})(V(v_p > V(0.2)))) ? V(1) : V(0));
            V v_s = (V(1) - (V(0.45) * v_g));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_ang = ((((v_sxn * v_syn) * (-V(16))) * v_g) * root[L"DEG"_k]);
            V v_dx = (v_it[L"x"_k] - v_cx);
            V v_dy = (v_it[L"y"_k] - v_cy);
            (v_it.at(L"x"_k) = (((v_cx + (((v_dx * V(std::cos((v_ang).number()))) - (v_dy * V(std::sin((v_ang).number())))) * v_s)) + (((v_sxn * v_W) * V(0.62)) * v_g)) + (((v_rest * root[L"rs"_k]({v_cs, v_st, V(333)})) * v_it[L"size"_k]) * V(0.012))));
            (v_it.at(L"y"_k) = ((v_cy + (((v_dx * V(std::sin((v_ang).number()))) + (v_dy * V(std::cos((v_ang).number())))) * v_s)) + (((v_syn * v_H) * V(0.62)) * v_g)));
            (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + (v_ang / root[L"DEG"_k])));
            (v_it.at(L"size"_k) *= v_s);
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.7), V(0.97), v_p}))));
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hzFlatline"_v, record({
        {L"name"_k, L"心停止"_v},
        {L"en"_k, L"Flatline"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(1)},
        {L"outDur"_k, formula([=](Arguments args71) mutable -> V {
            V v_dur = args71[0];
            return v_clamp({(v_dur * V(0.5)), V(0.6), V(1.2)});
        })},
        {L"apply"_k, formula([=](Arguments args72) mutable -> V {
            V v_env = args72[0];
            V v_it = args72[1];
            V v_p = args72[2];
            V v_bump = formula([=](Arguments args73) mutable -> V {
                V v_c = args73[0];
                V v_w = args73[1];
                return V(std::exp(((-V(std::pow((((v_p - v_c) / v_w)).number(), (V(2)).number())))).number()));
            });
            if(V(v_p < V(0.46))){
                (v_it.at(L"size"_k) *= ((V(1) + (V(0.08) * v_bump({V(0.08), V(0.035)}))) + (V(0.045) * v_bump({V(0.27), V(0.04)}))));
                return V{};
            }
            V v_flat = v_lerp({V(1), V(0.035), v_E[L"outExpo"_k]({v_clamp({((v_p - V(0.46)) / V(0.14))})})});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            if(v_vert){
                (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * v_flat));
            }else{
                (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * v_flat));
            }
            (v_it.at(L"shadow"_k) = V(nullptr));
            (v_it.at(L"extrude"_k) = V(nullptr));
            if(V(v_p > V(0.8))){
                V v_q = ((v_p - V(0.8)) / V(0.2));
                V v_k = maximum({V(0.02), (V(1) - v_E[L"inOutCubic"_k]({v_q}))});
                if(v_vert){
                    (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * v_k));
                }else{
                    (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * v_k));
                }
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.6), V(1), v_q}))));
            }
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hzShadowOff"_v, record({
        {L"name"_k, L"影だけ去る"_v},
        {L"en"_k, L"Shadow Leaves"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(1)},
        {L"outDur"_k, formula([=](Arguments args74) mutable -> V {
            V v_dur = args74[0];
            return v_clamp({(v_dur * V(0.5)), V(0.6), V(1.3)});
        })},
        {L"apply"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V v_it = args75[1];
            V v_p = args75[2];
            V v_cs = v_cseed({v_env});
            V v_sz = v_it[L"size"_k];
            V v_a0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_c0 = v_colOf({v_it});
            V v_dir = ((root[L"h"_k]({v_cs, V(341)}) & V(1)) ? V(1) : (-V(1)));
            V v_shc = (v_isDark({v_env[L"sc"_k][L"bg"_k]}) ? v_mixC({v_c0, v_env[L"sc"_k][L"bg"_k], V(0.62)}) : v_mixC({v_c0, v_env[L"sc"_k][L"bg"_k], V(0.45)}));
            (v_it.at(L"alpha"_k) = (v_a0 * (V(1) - root[L"smooth"_k]({V(0.08), V(0.5), v_p}))));
            V v_slip = v_E[L"outCubic"_k]({v_clamp({(v_p / V(0.3))})});
            V v_walk = v_E[L"inQuad"_k]({v_clamp({((v_p - V(0.3)) / V(0.7))})});
            V v_sa = (((v_a0 * V(0.75)) * root[L"smooth"_k]({V(0), V(0.2), v_p})) * (V(1) - root[L"smooth"_k]({V(0.72), V(1), v_p})));
            if(V(v_sa < V(0.01))){
                return V{};
            }
            V v_X = (v_it[L"x"_k] + (v_dir * (((v_sz * V(0.22)) * v_slip) + ((v_env[L"W"_k] * V(0.55)) * v_walk))));
            V v_Y = ((v_it[L"y"_k] + ((v_sz * V(0.1)) * v_slip)) + (((V(std::abs((V(std::sin(((v_walk * V(14))).number()))).number())) * v_sz) * V(0.04)) * (V(v_walk > V(0)) ? V(1) : V(0))));
            V v_sk = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) - ((v_dir * V(14)) * v_walk));
            v_addPre({v_it, formula([=](Arguments args76) mutable -> V {
                V v_en = args76[0];
                V v_i = args76[1];
                if(V(v_en[L"pass"_k] == L"main"_v)){
                    root[L"drawItem"_k]({v_en, v_bare({v_i, record({{L"x"_k, v_X}, {L"y"_k, v_Y}, {L"skew"_k, v_sk}, {L"color"_k, v_shc}, {L"alpha"_k, v_sa}, {L"ghost"_k, V(false)}, {L"stroke"_k, V(0)}, {L"fill"_k, V(true)}, {L"fillAlpha"_k, V(1)}})})});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"exit"_v, L"hzBackAway"_v, record({
        {L"name"_k, L"後ずさり"_v},
        {L"en"_k, L"Backing Away"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args77) mutable -> V {
            V v_dur = args77[0];
            return v_clamp({(v_dur * V(0.5)), V(0.55), V(1.2)});
        })},
        {L"apply"_k, formula([=](Arguments args78) mutable -> V {
            V v_env = args78[0];
            V v_it = args78[1];
            V v_p = args78[2];
            if(V(v_p >= V(0.92))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_at = list({V(0.06), V(0.28), V(0.5), V(0.72)});
            V v_L = V(0);
            V v_sh = V(0);
            for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                verifyBudget();
                V v_e = v_E[L"outExpo"_k]({v_clamp({((v_p - v_at[v_k]) / V(0.08))})});
                (v_L += v_e);
                (v_sh += (v_e * root[L"rs"_k]({v_cs, v_k, V(351)})));
            }
            v_scaleAbout({v_env, v_it, V(std::pow((V(0.88)).number(), (v_L).number()))});
            (v_it.at(L"x"_k) += ((v_sh * v_env[L"W"_k]) * V(0.012)));
            (v_it.at(L"y"_k) -= ((v_L * v_env[L"H"_k]) * V(0.008)));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * V(std::pow((V(0.7)).number(), (v_L).number()))));
            V v_c0 = v_colOf({v_it});
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                return record({{L"color"_k, v_mixC({v_c0, v_bg, (V(0.12) * v_L)})}});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"hzSlowBreath"_v, record({
        {L"name"_k, L"遅すぎる呼吸"_v},
        {L"en"_k, L"Slow Breath"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args80) mutable -> V {
            V v_env = args80[0];
            V v_it = args80[1];
            V v_amt = args80[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.02))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_per = V(6.2);
            V v_u = (((((v_env[L"ltb"_k] / v_per) + (root[L"r"_k]({v_cs, V(411)}) * V(0.25))) % V(1)) + V(1)) % V(1));
            V v_v = (V(v_u < V(0.55)) ? v_E[L"inOutSine"_k]({(v_u / V(0.55))}) : (V(v_u < V(0.8)) ? V(1) : (V(v_u < V(0.86)) ? (V(1) - v_E[L"outExpo"_k]({((v_u - V(0.8)) / V(0.06))})) : V(0))));
            v_scaleAbout({v_env, v_it, (V(1) + ((V(0.05) * v_v) * v_k))});
            if(([&](V t)->V{return bool(t) ? V(v_u < V(0.8)) : t;})(V(v_u >= V(0.55)))){
                (v_it.at(L"x"_k) += (((root[L"rs"_k]({v_cs, v_env[L"step"_k], V(412)}) * v_it[L"size"_k]) * V(0.006)) * v_k));
                (v_it.at(L"y"_k) += (((root[L"rs"_k]({v_cs, v_env[L"step"_k], V(413)}) * v_it[L"size"_k]) * V(0.004)) * v_k));
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - ((V(0.14) * v_v) * minimum({V(1), v_k})))));
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"hzLoneTremor"_v, record({
        {L"name"_k, L"一字の震え"_v},
        {L"en"_k, L"Lone Tremor"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"emotional"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"jitter"_v},
        {L"apply"_k, formula([=](Arguments args81) mutable -> V {
            V v_env = args81[0];
            V v_it = args81[1];
            V v_amt = args81[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.02))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_N = v_cutN({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_st = v_env[L"step"_k];
            V v_target = (root[L"h"_k]({v_cs, V(421)}) % v_N);
            V v_sw = V(std::pow(((V(0.5) - (V(0.5) * V(std::cos(((((v_env[L"ltb"_k] * v_TAU) / V(3.4)) + (root[L"r"_k]({v_cs, V(422)}) * v_TAU))).number()))))).number(), (V(1.6)).number()));
            if(V(v_sw < V(0.02))){
                return V{};
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args82) mutable -> V {
                V v_i = args82[0];
                V v_g = args82[1];
                V v_n = args82[2];
                return (V(v_idx({v_i, v_n}) == v_target) ? record({{L"dx"_k, ((((root[L"rs"_k]({v_cs, v_st, V(423)}) * v_sz) * V(0.04)) * v_sw) * v_k)}, {L"dy"_k, ((((root[L"rs"_k]({v_cs, v_st, V(424)}) * v_sz) * V(0.03)) * v_sw) * v_k)}, {L"rot"_k, (((root[L"rs"_k]({v_cs, v_st, V(425)}) * V(6)) * v_sw) * v_k)}}) : V(nullptr));
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"hzPassing"_v, record({
        {L"name"_k, L"何かが通る"_v},
        {L"en"_k, L"Something Passes"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args83) mutable -> V {
            V v_env = args83[0];
            V v_it = args83[1];
            V v_amt = args83[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.02))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_W = v_env[L"W"_k];
            V v_per = V(3.6);
            V v_T = ((v_env[L"ltb"_k] / v_per) + (root[L"r"_k]({v_cs, V(431)}) * V(0.4)));
            V v_cyc = V(std::floor((v_T).number()));
            V v_u = ((v_T - v_cyc) / V(0.62));
            if(V(v_u >= V(1))){
                return V{};
            }
            V v_back = V(((root[L"h"_k]({v_cs, V(432)}) + v_cyc) & V(1)) == V(1));
            V v_X = (v_back ? v_lerp({(V(1.2) * v_W), ((-V(0.2)) * v_W), v_u}) : v_lerp({((-V(0.2)) * v_W), (V(1.2) * v_W), v_u}));
            V v_R = (v_W * V(0.15));
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sz = v_it[L"size"_k];
            V v_kk = minimum({V(1), v_k});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args84) mutable -> V {
                V v_i = args84[0];
                V v_g = args84[1];
                V v_d = (((v_it[L"x"_k] + (v_g[L"x"_k] * v_sx)) - v_X) / v_R);
                if(([&](V t)->V{return bool(t) ? t : V(v_d >= V(1));})(V(v_d <= (-V(1))))){
                    return V(nullptr);
                }
                V v_f = V(std::pow(((V(1) - (v_d * v_d))).number(), (V(2)).number()));
                V v_sg = (V(v_d < V(0)) ? (-V(1)) : V(1));
                return record({{L"a"_k, (V(1) - ((V(0.6) * v_f) * v_kk))}, {L"dx"_k, ((((v_sg * v_f) * v_sz) * V(0.07)) * v_k)}, {L"rot"_k, (((v_sg * V(8)) * v_f) * v_k)}, {L"dy"_k, (((v_f * v_sz) * V(0.02)) * v_k)}});
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"hzPresence"_v, record({
        {L"name"_k, L"薄れる気配"_v},
        {L"en"_k, L"Fading Presence"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V v_it = args85[1];
            V v_amt = args85[2];
            V v_k = (v_amt * v_clamp({v_motionK({v_env}), V(0.5), V(1.2)}));
            if(V(v_k < V(0.02))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_t = (v_env[L"ltb"_k] * V(0.42));
            V v_kk = minimum({V(1), v_k});
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args86) mutable -> V {
                V v_i = args86[0];
                V v_g = args86[1];
                V v_n = args86[2];
                V v_d = root[L"smooth"_k]({V(0.05), V(0.75), root[L"noise1"_k]({(v_t + (v_idx({v_i, v_n}) * V(7.31))), (v_cs + V(441))})});
                return (V(v_d <= V(0)) ? V(nullptr) : record({{L"a"_k, (V(1) - ((V(0.62) * v_d) * v_kk))}, {L"dy"_k, (((v_d * v_sz) * V(0.035)) * v_k)}}));
            })});
            return {};
        })}
    })});
    v_reg({L"hold"_v, L"hzLoom"_v, record({
        {L"name"_k, L"背後の影"_v},
        {L"en"_k, L"Looming Shadow"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args87) mutable -> V {
            V v_env = args87[0];
            V v_it = args87[1];
            V v_amt = args87[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(([&](V t)->V{return bool(t) ? t : V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) < V(0.5));})(([&](V t)->V{return bool(t) ? t : V(v_it[L"fill"_k] == V(false));})(V(v_k < V(0.02))))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_per = V(4.8);
            V v_u = (((((v_env[L"ltb"_k] / v_per) + (root[L"r"_k]({v_cs, V(451)}) * V(0.3))) % V(1)) + V(1)) % V(1));
            V v_v = (V(v_u < V(0.8)) ? v_E[L"inOutSine"_k]({(v_u / V(0.8))}) : (V(1) - v_E[L"outExpo"_k]({((v_u - V(0.8)) / V(0.2))})));
            if(V(v_v < V(0.02))){
                return V{};
            }
            V v_sz = v_it[L"size"_k];
            V v_s = (V(1) + ((V(0.17) * v_v) * minimum({V(1.2), v_k})));
            V v_bx = root[L"itemBox"_k]({v_it});
            V v_c0 = v_colOf({v_it});
            V v_col = v_mixC({v_c0, v_env[L"sc"_k][L"bg"_k], (v_isDark({v_env[L"sc"_k][L"bg"_k]}) ? V(0.5) : V(0.35))});
            V v_dx = V(0);
            V v_dy = ((((-v_sz) * V(0.1)) * v_v) * v_k);
            if(V(!v_it[L"vertical"_k])){
                if(V(v_it[L"align"_k] == L"left"_v)){
                    (v_dx = (((-v_bx[L"w"_k]) * (v_s - V(1))) / V(2)));
                }else{
                    if(V(v_it[L"align"_k] == L"right"_v)){
                        (v_dx = ((v_bx[L"w"_k] * (v_s - V(1))) / V(2)));
                    }
                }
            }else{
                if(V(v_it[L"align"_k] == L"left"_v)){
                    (v_dy -= ((v_bx[L"h"_k] * (v_s - V(1))) / V(2)));
                }
            }
            V v_a = (((([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * V(0.34)) * minimum({V(1), v_k})) * V(std::sqrt((v_v).number())));
            v_addPre({v_it, formula([=](Arguments args88) mutable -> V {
                V v_en = args88[0];
                V v_i = args88[1];
                if(V(v_en[L"pass"_k] == L"main"_v)){
                    root[L"drawItem"_k]({v_en, v_bare({v_i, record({{L"x"_k, (v_i[L"x"_k] + v_dx)}, {L"y"_k, (v_i[L"y"_k] + v_dy)}, {L"size"_k, (v_i[L"size"_k] * v_s)}, {L"color"_k, v_col}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}, {L"stroke"_k, V(0)}, {L"fill"_k, V(true)}, {L"_m"_k, V(nullptr)}})})});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"hzUneven"_v, record({
        {L"name"_k, L"むらのある字"_v},
        {L"en"_k, L"Uneven Ink"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"editorial"_v})})},
        {L"w"_k, V(1)},
        {L"safe"_k, V(true)},
        {L"ae"_k, L"fadeChars"_v},
        {L"plan"_k, formula([=](Arguments args89) mutable -> V {
            V v_rng = args89[0];
            return record({{L"lo"_k, v_rng.invoke(L"range"_k, {V(0.36), V(0.48)})}, {L"rate"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.34)})}});
        })},
        {L"apply"_k, formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V v_it = args90[1];
            V v_Pm = args90[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_idx = v_indexOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_lo = ([&](V t)->V{return bool(t) ? t : V(0.42);})(v_Pm[L"lo"_k]);
            V v_rate = ([&](V t)->V{return bool(t) ? t : V(0.26);})(v_Pm[L"rate"_k]);
            V v_N = v_cutN({v_env});
            V v_sure = (V(v_N > V(1)) ? (root[L"h"_k]({v_cs, V(512)}) % v_N) : (-V(1)));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args91) mutable -> V {
                V v_i = args91[0];
                V v_g = args91[1];
                V v_n = args91[2];
                V v_ix = v_idx({v_i, v_n});
                V v_k = root[L"h"_k]({v_cs, v_ix, V(511)});
                V v_weak = ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(!([&](V t)->V{return bool(t) ? (v_ix & V(1)) : t;})(V(root[L"r"_k]({root[L"h"_k]({v_cs, (v_ix - V(1)), V(511)}), V(1)}) < v_rate))) : t;})(([&](V t)->V{return bool(t) ? V(v_ix != (v_sure + V(1))) : t;})(V(root[L"r"_k]({v_k, V(1)}) < v_rate)));})(V(v_ix == v_sure));
                return (v_weak ? record({{L"a"_k, v_lo}, {L"dy"_k, (v_sz * V(0.025))}}) : record({{L"a"_k, (V(0.72) + (V(0.28) * root[L"r"_k]({v_k, V(2)})))}}));
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"hzHairlines"_v, record({
        {L"name"_k, L"細い傷"_v},
        {L"en"_k, L"Hairline Scratches"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v, L"glitch"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"strike"_v},
        {L"plan"_k, formula([=](Arguments args92) mutable -> V {
            V v_rng = args92[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(5)})}, {L"slant"_k, v_rng.invoke(L"range"_k, {(-V(0.22)), V(0.22)})}});
        })},
        {L"apply"_k, formula([=](Arguments args93) mutable -> V {
            V v_env = args93[0];
            V v_it = args93[1];
            V v_Pm = args93[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_sub = v_env[L"sc"_k][L"sub"_k];
            v_addPost({v_it, formula([=](Arguments args94) mutable -> V {
                V v_en = args94[0];
                V v_i = args94[1];
                V v_bb = args94[2];
                if(([&](V t)->V{return bool(t) ? t : V(([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) < V(0.25));})(([&](V t)->V{return bool(t) ? t : V(!v_bb);})(V(v_en[L"pass"_k] != L"main"_v)))){
                    return V{};
                }
                V v_w = (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
                V v_h = (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
                if(([&](V t)->V{return bool(t) ? t : V(v_h < V(2));})(V(v_w < V(2)))){
                    return V{};
                }
                V v_sz = v_i[L"size"_k];
                V v_one = ([&](V t)->V{return bool(t) ? V(v_bb[L"boxes"_k][L"length"_k] <= V(1)) : t;})(v_bb[L"boxes"_k]);
                V v_n = (v_one ? (V(1) + (v_seed & V(1))) : ([&](V t)->V{return bool(t) ? t : V(4);})(v_Pm[L"n"_k]));
                V v_lw = maximum({V(1.2), (v_sz * V(0.014))});
                V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                V v_ox = (-v_i[L"x"_k]);
                V v_oy = (-v_i[L"y"_k]);
                v_inItem({v_en, v_i, formula([=](Arguments ) mutable -> V {
                    for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                        verifyBudget();
                        V v_f = (((v_j + V(0.5)) + (root[L"rs"_k]({v_seed, v_j, V(521)}) * V(0.32))) / v_n);
                        V v_long = ([&](V t)->V{return bool(t) ? t : V(v_w >= v_h);})(v_one);
                        V v_sl = ((([&](V t)->V{return bool(t) ? t : V(0);})(v_Pm[L"slant"_k]) + (root[L"rs"_k]({v_seed, v_j, V(522)}) * V(0.12))) * (v_long ? v_h : v_w));
                        V v_a0;
                        V v_a1;
                        if(v_long){
                            V v_y = v_lerp({v_bb[L"y0"_k], v_bb[L"y1"_k], (V(0.12) + (V(0.76) * v_f))});
                            (v_a0 = list({(v_bb[L"x0"_k] - (v_sz * V(0.12))), (v_y - v_sl)}));
                            (v_a1 = list({(v_bb[L"x1"_k] + (v_sz * V(0.12))), (v_y + v_sl)}));
                        }else{
                            V v_x = v_lerp({v_bb[L"x0"_k], v_bb[L"x1"_k], (V(0.12) + (V(0.76) * v_f))});
                            (v_a0 = list({(v_x - v_sl), (v_bb[L"y0"_k] - (v_sz * V(0.12)))}));
                            (v_a1 = list({(v_x + v_sl), (v_bb[L"y1"_k] + (v_sz * V(0.12)))}));
                        }
                        v_en.invoke(L"line"_k, {list({list({(v_a0[V(0)] + v_ox), (v_a0[V(1)] + v_oy)}), list({(v_a1[V(0)] + v_ox), (v_a1[V(1)] + v_oy)})}), v_bg, (v_lw * (V(1) + root[L"r"_k]({v_seed, v_j, V(523)}))), v_a, V(false)});
                        V v_ex = (v_sz * (V(0.25) + (V(0.5) * root[L"r"_k]({v_seed, v_j, V(524)}))));
                        V v_ux = (v_a1[V(0)] - v_a0[V(0)]);
                        V v_uy = (v_a1[V(1)] - v_a0[V(1)]);
                        V v_ul = ([&](V t)->V{return bool(t) ? t : V(1);})(V(std::hypot((v_ux).number(), (v_uy).number())));
                        V v_e0 = (V(root[L"r"_k]({v_seed, v_j, V(525)}) < V(0.5)) ? v_a0 : v_a1);
                        V v_sg = (V(v_e0 == v_a0) ? (-V(1)) : V(1));
                        v_en.invoke(L"line"_k, {list({list({(v_e0[V(0)] + v_ox), (v_e0[V(1)] + v_oy)}), list({((v_e0[V(0)] + v_ox) + (((v_sg * v_ux) / v_ul) * v_ex)), ((v_e0[V(1)] + v_oy) + (((v_sg * v_uy) / v_ul) * v_ex))})}), v_sub, (v_lw * V(0.8)), (v_a * V(0.4)), V(false)});
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"hzColdRim"_v, record({
        {L"name"_k, L"冷たい縁"_v},
        {L"en"_k, L"Cold Rim"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"hardShadow"_v},
        {L"plan"_k, formula([=](Arguments args96) mutable -> V {
            V v_rng = args96[0];
            return record({{L"side"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}, {L"d"_k, v_rng.invoke(L"range"_k, {V(0.022), V(0.032)})}});
        })},
        {L"apply"_k, formula([=](Arguments args97) mutable -> V {
            V v_env = args97[0];
            V v_it = args97[1];
            V v_Pm = args97[2];
            if(([&](V t)->V{return bool(t) ? t : v_it[L"pattern"_k];})(([&](V t)->V{return bool(t) ? t : v_it[L"gradient"_k];})(([&](V t)->V{return bool(t) ? t : v_it[L"extrude"_k];})(([&](V t)->V{return bool(t) ? t : v_it[L"shadow"_k];})(V(!v_alive({v_it}))))))){
                return V{};
            }
            V v_c0 = v_colOf({v_it});
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_sz = v_it[L"size"_k];
            V v_d = maximum({V(1.5), (v_sz * ([&](V t)->V{return bool(t) ? t : V(0.026);})(v_Pm[L"d"_k]))});
            V v_shade = v_mixC({v_c0, v_bg, (V(root[L"contrast"_k]({v_c0, v_bg}) > V(6)) ? V(0.6) : V(0.48))});
            (v_it.at(L"shadow"_k) = record({{L"color"_k, v_c0}, {L"blur"_k, (v_sz * V(0.012))}, {L"dx"_k, (([&](V t)->V{return bool(t) ? t : (-V(1));})(v_Pm[L"side"_k]) * v_d)}, {L"dy"_k, ((-v_d) * V(0.8))}}));
            (v_it.at(L"color"_k) = v_shade);
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"hzHusk"_v, record({
        {L"name"_k, L"抜け殻"_v},
        {L"en"_k, L"Husk"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"graphic"_v, L"editorial"_v})})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"dotted"_v},
        {L"plan"_k, formula([=](Arguments args98) mutable -> V {
            V v_rng = args98[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.85), V(1.25)})}, {L"fill"_k, v_rng.invoke(L"range"_k, {V(0.12), V(0.2)})}});
        })},
        {L"apply"_k, formula([=](Arguments args99) mutable -> V {
            V v_env = args99[0];
            V v_it = args99[1];
            V v_Pm = args99[2];
            if(([&](V t)->V{return bool(t) ? t : v_it[L"pattern"_k];})(([&](V t)->V{return bool(t) ? t : v_it[L"gradient"_k];})(([&](V t)->V{return bool(t) ? t : V(v_it[L"stroke"_k] > V(0));})(V(!v_alive({v_it})))))){
                return V{};
            }
            V v_sz = v_it[L"size"_k];
            V v_k = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"k"_k]);
            (v_it.at(L"fillAlpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"fillAlpha"_k]) * ([&](V t)->V{return bool(t) ? t : V(0.15);})(v_Pm[L"fill"_k])));
            (v_it.at(L"stroke"_k) = maximum({V(1.3), (v_sz * V(0.024))}));
            (v_it.at(L"strokeColor"_k) = v_colOf({v_it}));
            (v_it.at(L"strokeDash"_k) = list({V(0.2), V(0.05), V(0.05), V(0.07), V(0.34), V(0.06), V(0.1), V(0.11)}).invoke(L"map"_k, {formula([&](Arguments args100) mutable -> V {
                V v_v = args100[0];
                return maximum({V(1), ((v_v * v_sz) * v_k)});
            })}));
            (v_it.at(L"shadow"_k) = V(nullptr));
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"hzDragMarks"_v, record({
        {L"name"_k, L"引きずり跡"_v},
        {L"en"_k, L"Drag Marks"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"longShadow"_v},
        {L"plan"_k, formula([=](Arguments args101) mutable -> V {
            V v_rng = args101[0];
            return record({{L"len"_k, v_rng.invoke(L"range"_k, {V(0.26), V(0.42)})}, {L"lean"_k, v_rng.invoke(L"range"_k, {(-V(0.06)), V(0.06)})}});
        })},
        {L"apply"_k, formula([=](Arguments args102) mutable -> V {
            V v_env = args102[0];
            V v_it = args102[1];
            V v_Pm = args102[2];
            if(([&](V t)->V{return bool(t) ? t : v_it[L"shadow"_k];})(([&](V t)->V{return bool(t) ? t : v_it[L"extrude"_k];})(V(!v_alive({v_it}))))){
                return V{};
            }
            V v_sz = v_it[L"size"_k];
            V v_c0 = v_colOf({v_it});
            (v_it.at(L"extrude"_k) = record({{L"n"_k, V(9)}, {L"dx"_k, (v_sz * ([&](V t)->V{return bool(t) ? t : V(0);})(v_Pm[L"lean"_k]))}, {L"dy"_k, (v_sz * ([&](V t)->V{return bool(t) ? t : V(0.4);})(v_Pm[L"len"_k]))}, {L"color"_k, v_mixC({v_c0, v_env[L"sc"_k][L"bg"_k], V(0.45)})}, {L"fade"_k, V(true)}, {L"a"_k, V(0.42)}}));
            return {};
        })}
    })});
    V v_KM = formula([=](Arguments args103) mutable -> V {
        V v_env = args103[0];
        return v_clamp({(([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]) * V(1.25)), V(0), V(1.25)});
    });
    v_reg({L"cam"_v, L"hzCreepFreeze"_v, record({
        {L"name"_k, L"寄って固まる"_v},
        {L"en"_k, L"Creep And Freeze"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"push"_v},
        {L"plan"_k, formula([=](Arguments args104) mutable -> V {
            V v_rng = args104[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {V(0.5), V(0.68)})}, {L"r"_k, v_rng.invoke(L"range"_k, {(-V(0.6)), V(0.6)})}});
        })},
        {L"get"_k, formula([=](Arguments args105) mutable -> V {
            V v_env = args105[0];
            V v_Pm = args105[1];
            V v_K = v_KM({v_env});
            V v_d = maximum({V(0.4), v_env[L"cut"_k][L"dur"_k]});
            V v_t0 = (v_d * ([&](V t)->V{return bool(t) ? t : V(0.6);})(v_Pm[L"at"_k]));
            V v_u = minimum({V(1), (v_env[L"lt"_k] / v_t0)});
            V v_back = (V(v_env[L"lt"_k] > v_t0) ? v_E[L"outExpo"_k]({v_clamp({((v_env[L"lt"_k] - v_t0) / V(0.14))})}) : V(0));
            return record({{L"s"_k, ((V(1) + ((V(0.085) * v_K) * v_u)) - ((V(0.012) * v_K) * v_back))}, {L"y"_k, ((((-v_env[L"H"_k]) * V(0.01)) * v_K) * v_u)}, {L"rot"_k, ((([&](V t)->V{return bool(t) ? t : V(0);})(v_Pm[L"r"_k]) * v_K) * v_u)}});
        })}
    })});
    v_reg({L"cam"_v, L"hzGlanceBack"_v, record({
        {L"name"_k, L"振り返り"_v},
        {L"en"_k, L"Glance Back"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"editorial"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"panL"_v},
        {L"plan"_k, formula([=](Arguments args106) mutable -> V {
            V v_rng = args106[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {V(0.32), V(0.5)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), V(1)})})}});
        })},
        {L"get"_k, formula([=](Arguments args107) mutable -> V {
            V v_env = args107[0];
            V v_Pm = args107[1];
            V v_K = v_KM({v_env});
            V v_d = maximum({V(0.6), v_env[L"cut"_k][L"dur"_k]});
            V v_dir = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Pm[L"dir"_k]);
            V v_t = v_env[L"lt"_k];
            V v_t0 = (v_d * ([&](V t)->V{return bool(t) ? t : V(0.4);})(v_Pm[L"at"_k]));
            V v_drift = ((((v_dir * v_env[L"W"_k]) * V(0.02)) * v_K) * v_E[L"inOutSine"_k]({v_clamp({(v_t / v_d)})}));
            V v_hold = minimum({V(0.55), (v_d * V(0.2))});
            V v_q = (v_t - v_t0);
            V v_gl = (V(v_q <= V(0)) ? V(0) : (V(v_q < V(0.13)) ? v_E[L"outExpo"_k]({(v_q / V(0.13))}) : (V(v_q < (V(0.13) + v_hold)) ? V(1) : (V(1) - v_E[L"inOutSine"_k]({v_clamp({(((v_q - V(0.13)) - v_hold) / V(0.9))})})))));
            return record({{L"x"_k, (v_drift - ((((v_dir * v_env[L"W"_k]) * V(0.045)) * v_K) * v_gl))}, {L"rot"_k, ((((-v_dir) * V(1.3)) * v_K) * v_gl)}, {L"s"_k, (V(1.035) + ((V(0.012) * v_K) * v_gl))}, {L"y"_k, (((v_env[L"H"_k] * V(0.004)) * v_K) * v_gl)}});
        })}
    })});
    v_reg({L"cam"_v, L"hzHeldBreath"_v, record({
        {L"name"_k, L"息を殺す"_v},
        {L"en"_k, L"Held Breath"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"emotional"_v})})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"floatNoise"_v},
        {L"plan"_k, formula([=](Arguments args108) mutable -> V {
            V v_rng = args108[0];
            return record({{L"at"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.5)})}, {L"len"_k, v_rng.invoke(L"range"_k, {V(0.9), V(1.5)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(2.8), V(3.6)})}});
        })},
        {L"get"_k, formula([=](Arguments args109) mutable -> V {
            V v_env = args109[0];
            V v_Pm = args109[1];
            V v_K = v_KM({v_env});
            V v_d = maximum({V(0.6), v_env[L"cut"_k][L"dur"_k]});
            V v_t = v_env[L"lt"_k];
            V v_hs = (v_d * ([&](V t)->V{return bool(t) ? t : V(0.4);})(v_Pm[L"at"_k]));
            V v_len = minimum({([&](V t)->V{return bool(t) ? t : V(1.2);})(v_Pm[L"len"_k]), (v_d * V(0.4))});
            V v_held = ([&](V t)->V{return bool(t) ? V(v_t < (v_hs + v_len)) : t;})(V(v_t >= v_hs));
            V v_te = (V(v_t < v_hs) ? v_t : (v_held ? v_hs : (v_t - v_len)));
            V v_ph = ((v_te * v_TAU) / ([&](V t)->V{return bool(t) ? t : V(3.2);})(v_Pm[L"per"_k]));
            V v_br = V(std::sin((v_ph).number()));
            V v_sd = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_tr = (v_held ? minimum({V(1), ((v_t - v_hs) / V(0.3))}) : V(0));
            return record({{L"s"_k, (V(1.03) + ((V(0.014) * v_K) * v_br))}, {L"y"_k, (((((-v_env[L"H"_k]) * V(0.009)) * v_K) * v_br) + ((((root[L"noise1"_k]({(v_t * V(13)), v_sd}) * v_env[L"H"_k]) * V(0.0016)) * v_K) * v_tr))}, {L"x"_k, ((((V(std::sin(((v_ph * V(0.5))).number())) * v_env[L"W"_k]) * V(0.004)) * v_K) + ((((root[L"noise1"_k]({(v_t * V(15)), (v_sd + V(1))}) * v_env[L"W"_k]) * V(0.0014)) * v_K) * v_tr))}, {L"rot"_k, ((V(0.35) * v_K) * V(std::sin((((v_ph * V(0.5)) + V(1))).number())))}});
        })}
    })});
    v_reg({L"cam"_v, L"hzColdShiver"_v, record({
        {L"name"_k, L"悪寒"_v},
        {L"en"_k, L"Cold Shiver"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"emotional"_v})})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"handheld"_v},
        {L"plan"_k, formula([=](Arguments args110) mutable -> V {
            V v_rng = args110[0];
            return record({{L"per"_k, v_rng.invoke(L"range"_k, {V(1.9), V(2.6)})}, {L"rate"_k, v_rng.invoke(L"range"_k, {V(0.6), V(0.85)})}});
        })},
        {L"get"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V v_Pm = args111[1];
            V v_K = v_KM({v_env});
            V v_t = v_env[L"lt"_k];
            V v_sd = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_per = ([&](V t)->V{return bool(t) ? t : V(2.2);})(v_Pm[L"per"_k]);
            V v_x = V(0);
            V v_y = V(0);
            V v_rot = V(0);
            V v_s = (V(1.03) + ((V(0.012) * v_K) * v_clamp({(v_t / maximum({V(0.5), v_env[L"cut"_k][L"dur"_k]}))})));
            V v_cyc = V(std::floor(((v_t / v_per)).number()));
            V v_since = ((v_t - (v_cyc * v_per)) - ((V(0.15) + (root[L"r"_k]({v_sd, v_cyc, V(611)}) * V(0.45))) * v_per));
            if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_sd, v_cyc, V(612)}) < ([&](V t)->V{return bool(t) ? t : V(0.75);})(v_Pm[L"rate"_k])) : t;})(V(v_since > V(0)))){
                V v_en = ((V(std::exp((((-v_since) * V(5.5))).number())) * (V(1) - V(std::exp((((-v_since) * V(45))).number())))) * v_K);
                (v_x = (((V(std::sin((((v_since * v_TAU) * V(13))).number())) * v_env[L"W"_k]) * V(0.0065)) * v_en));
                (v_y = (((V(std::sin(((((v_since * v_TAU) * V(17)) + V(1))).number())) * v_env[L"H"_k]) * V(0.004)) * v_en));
                (v_rot = ((V(std::sin(((((v_since * v_TAU) * V(11)) + V(2))).number())) * V(0.8)) * v_en));
                (v_s -= (V(0.014) * v_en));
            }
            return record({{L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_rot}, {L"s"_k, v_s}});
        })}
    })});
    V v_evS = formula([=](Arguments args112) mutable -> V {
        V v_ev = args112[0];
        return root[L"h"_k]({round((v_ev[L"t"_k] * V(1000))), V(7741)});
    });
    V v_ampOf = formula([=](Arguments args113) mutable -> V {
        V v_ev = args113[0];
        return v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_ev[L"amp"_k]), V(0.5), V(1.3)});
    });
    V v_fx = formula([=](Arguments args114) mutable -> V {
        V v_k = args114[0];
        V v_d = args114[1];
        return v_reg({L"fx"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args115) mutable -> V {
                V v_ctx = args115[0];
                V v_ev = args115[1];
                V v_k2 = args115[2];
                V v_I = args115[3];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup116{[&](){
                    v_ctx.invoke(L"restore"_k);
                }}; {
                    v_d.invoke(L"draw"_k, {v_ctx, v_ev, v_clamp({(V(std::isfinite((v_k2).number())) ? v_k2 : V(1))}), v_I});
                }}
                return {};
            })}
        })})});
    });
    v_fx({L"hzTear"_v, record({
        {L"name"_k, L"縦の裂け目"_v},
        {L"en"_k, L"Closing Tear"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"graphic"_v})})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(8)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"slice"_v},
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
            V v_M = minimum({v_cw, v_ch});
            V v_open = (V(v_k < V(0.18)) ? v_E[L"outExpo"_k]({(v_k / V(0.18))}) : (V(1) - v_E[L"inOutCubic"_k]({((v_k - V(0.18)) / V(0.82))})));
            V v_gap = (((v_M * V(0.075)) * v_ampOf({v_ev})) * v_open);
            if(V(v_gap < V(0.6))){
                return V{};
            }
            V v_x0 = (v_cw * root[L"rr"_k]({V(0.28), V(0.72), v_s, V(1)}));
            V v_n = V(14);
            V v_slip = (((v_M * V(0.014)) * v_open) * (V(root[L"r"_k]({v_s, V(2)}) < V(0.5)) ? V(1) : (-V(1))));
            V v_lean = ((root[L"rs"_k]({v_s, V(3)}) * v_cw) * V(0.05));
            V v_pts = list({});
            for(V v_j = V(0); V(v_j <= v_n); (v_j++)){
                verifyBudget();
                v_pts.invoke(L"push"_k, {list({((v_x0 + (v_lean * ((v_j / v_n) - V(0.5)))) + ((root[L"rs"_k]({v_s, v_j, V(4)}) * v_M) * V(0.022))), ((v_ch * v_j) / v_n)})});
            }
            (v_ctx.at(L"fillStyle"_k) = v_nightC({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            V sourceentry119 = list({(-V(1)), V(1)});
            for(V entry119 : sourceentry119.each()){
                verifyBudget();
                V v_side = entry119;
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {(V(v_side < V(0)) ? (-V(2)) : (v_cw + V(2))), (-V(2))});
                for(V v_j = V(0); V(v_j <= v_n); (v_j++)){
                    verifyBudget();
                    v_ctx.invoke(L"lineTo"_k, {(v_pts[v_j][V(0)] + ((v_side * v_gap) / V(2))), (V(v_j == V(0)) ? (-V(2)) : (V(v_j == v_n) ? (v_ch + V(2)) : v_pts[v_j][V(1)]))});
                }
                v_ctx.invoke(L"lineTo"_k, {(V(v_side < V(0)) ? (-V(2)) : (v_cw + V(2))), (v_ch + V(2))});
                v_ctx.invoke(L"closePath"_k);
                v_ctx.invoke(L"clip"_k);
                v_ctx.invoke(L"drawImage"_k, {v_S, ((v_side * v_gap) / V(2)), (v_side * v_slip)});
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    })});
    v_fx({L"hzDrain"_v, record({
        {L"name"_k, L"色を失う"_v},
        {L"en"_k, L"Colour Drain"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(10)},
        {L"pre"_k, V(2)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args120) mutable -> V {
            V v_ctx = args120[0];
            V v_ev = args120[1];
            V v_k = args120[2];
            V v_I = args120[3];
            V item121 = v_I;
            V v_cw = item121[L"cw"_k];
            V v_ch = item121[L"ch"_k];
            V v_sc = item121[L"sc"_k];
            V v_e = (v_ahr({v_k, V(0.15), V(0.55)}) * v_clamp({v_ampOf({v_ev}), V(0.6), V(1.1)}));
            if(V(v_e < V(0.004))){
                return V{};
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = L"saturation"_v);
            (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), v_e}));
            (v_ctx.at(L"fillStyle"_k) = L"#808080"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.3) * v_e));
            (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], V(0.5)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"hzClosingDark"_v, record({
        {L"name"_k, L"迫る闇"_v},
        {L"en"_k, L"Closing Dark"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v})})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(13)},
        {L"pre"_k, V(4)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"ae"_k, L"flash"_v},
        {L"draw"_k, formula([=](Arguments args122) mutable -> V {
            V v_ctx = args122[0];
            V v_ev = args122[1];
            V v_k = args122[2];
            V v_I = args122[3];
            V item123 = v_I;
            V v_cw = item123[L"cw"_k];
            V v_ch = item123[L"ch"_k];
            V v_s = v_evS({v_ev});
            V v_e = (v_ahr({v_k, V(0.4), V(0.5)}) * v_clamp({v_ampOf({v_ev}), V(0.7), V(1.1)}));
            if(V(v_e < V(0.004))){
                return V{};
            }
            V v_R = (V(std::hypot((v_cw).number(), (v_ch).number())) / V(2));
            V v_cx = (v_cw * (V(0.5) + (root[L"rs"_k]({v_s, V(1)}) * V(0.05))));
            V v_cy = (v_ch * (V(0.5) + (root[L"rs"_k]({v_s, V(2)}) * V(0.05))));
            V v_wob = (V(1) + (V(0.04) * V(std::sin((((v_k * V(23)) + (v_s % V(7)))).number()))));
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, ((v_R * v_lerp({V(0.8), V(0.26), v_e})) * v_wob), v_cx, v_cy, ((v_R * v_lerp({V(1.25), V(0.78), v_e})) * v_wob)});
            v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0)"_v});
            v_g.invoke(L"addColorStop"_k, {V(0.6), (L"rgba(0,0,0,"_v + string((V(0.7) * v_e).invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
            v_g.invoke(L"addColorStop"_k, {V(1), (L"rgba(0,0,0,"_v + string((V(0.96) * v_e).invoke(L"toFixed"_k, {V(3)})) + L")"_v)});
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"hzColdBreath"_v, record({
        {L"name"_k, L"白い息"_v},
        {L"en"_k, L"Cold Breath"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"calm"_v, L"emotional"_v})})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(16)},
        {L"pre"_k, V(2)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args124) mutable -> V {
            V v_ctx = args124[0];
            V v_ev = args124[1];
            V v_k = args124[2];
            V v_I = args124[3];
            V item125 = v_I;
            V v_cw = item125[L"cw"_k];
            V v_ch = item125[L"ch"_k];
            V v_sc = item125[L"sc"_k];
            V v_s = v_evS({v_ev});
            V v_M = minimum({v_cw, v_ch});
            V v_dk = v_isDark({v_sc[L"bg"_k]});
            V v_col = root[L"mix"_k]({v_sc[L"fg"_k], v_sc[L"bg"_k], (v_dk ? V(0.25) : V(0.72))});
            V v_x0 = (v_cw * root[L"rr"_k]({V(0.3), V(0.7), v_s, V(1)}));
            V v_lean = ((root[L"rs"_k]({v_s, V(2)}) * v_cw) * V(0.16));
            V v_amp = v_clamp({v_ampOf({v_ev}), V(0.7), V(1.1)});
            for(V v_j = V(0); V(v_j < V(9)); (v_j++)){
                verifyBudget();
                V v_d = (v_j * V(0.055));
                V v_q = v_clamp({((v_k - v_d) / (V(1) - v_d))});
                if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                    continue;
                }
                V v_e = v_E[L"outCubic"_k]({v_q});
                V v_r = ((v_M * (V(0.07) + (V(0.24) * v_e))) * (V(0.6) + (V(0.8) * root[L"r"_k]({v_s, v_j, V(3)}))));
                V v_x = ((v_x0 + ((v_lean * v_e) * (V(0.4) + (v_j * V(0.15))))) + (((root[L"rs"_k]({v_s, v_j, V(4)}) * v_M) * V(0.34)) * v_e));
                V v_y = ((v_ch * V(1.03)) - ((v_ch * (V(0.16) + (V(0.34) * root[L"r"_k]({v_s, v_j, V(5)})))) * v_e));
                V v_a = (((v_dk ? V(0.13) : V(0.2)) * v_amp) * V(std::sin(((V(3.141592653589793) * V(std::pow((v_q).number(), (V(0.7)).number())))).number())));
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_x, v_y, V(0), v_x, v_y, v_r});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_col, v_a})});
                v_g.invoke(L"addColorStop"_k, {V(0.55), root[L"rgba"_k]({v_col, (v_a * V(0.5))})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_col, V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {(v_x - v_r), (v_y - v_r), (v_r * V(2)), (v_r * V(2))});
            }
            return {};
        })}
    })});
    v_fx({L"hzFaint"_v, record({
        {L"name"_k, L"気が遠のく"_v},
        {L"en"_k, L"Faint"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(13)},
        {L"pre"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"zoom"_v},
        {L"draw"_k, formula([=](Arguments args126) mutable -> V {
            V v_ctx = args126[0];
            V v_ev = args126[1];
            V v_k = args126[2];
            V v_I = args126[3];
            V item127 = v_I;
            V v_cw = item127[L"cw"_k];
            V v_ch = item127[L"ch"_k];
            V v_S = item127[L"S"_k];
            V v_sc = item127[L"sc"_k];
            if(V(!v_S)){
                return V{};
            }
            V v_s = v_evS({v_ev});
            V v_e = (v_ahr({v_k, V(0.38), V(0.52)}) * v_clamp({v_ampOf({v_ev}), V(0.7), V(1.1)}));
            if(V(v_e < V(0.004))){
                return V{};
            }
            V v_z = (V(1) - (V(0.11) * v_e));
            V v_cx = ((v_cw / V(2)) + (((root[L"rs"_k]({v_s, V(1)}) * v_cw) * V(0.02)) * v_e));
            V v_cy = ((v_ch / V(2)) + ((v_ch * V(0.025)) * v_e));
            (v_ctx.at(L"fillStyle"_k) = v_nightC({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"save"_k);
            if(([&](V t)->V{return bool(t) ? V(v_e > V(0.1)) : t;})(V(v_I[L"allowFilter"_k] != V(false)))){
                (v_ctx.at(L"filter"_k) = (L"blur("_v + string(((v_e * V(3.2)) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_I[L"scale"_k])).invoke(L"toFixed"_k, {V(1)})) + L"px)"_v));
            }
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {((root[L"rs"_k]({v_s, V(2)}) * V(0.02)) * v_e)});
            v_ctx.invoke(L"scale"_k, {v_z, v_z});
            v_ctx.invoke(L"drawImage"_k, {v_S, ((-v_cw) / V(2)), ((-v_ch) / V(2))});
            v_ctx.invoke(L"restore"_k);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_e));
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_fx({L"hzUpside"_v, record({
        {L"name"_k, L"逆さの一コマ"_v},
        {L"en"_k, L"Upside Glimpse"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v})})},
        {L"w"_k, V(0.5)},
        {L"dur"_k, V(3)},
        {L"amp"_k, V(1)},
        {L"glitchy"_k, V(true)},
        {L"mid"_k, V(true)},
        {L"scratch"_k, V(true)},
        {L"ae"_k, L"invert"_v},
        {L"draw"_k, formula([=](Arguments args128) mutable -> V {
            V v_ctx = args128[0];
            V v_ev = args128[1];
            V v_k = args128[2];
            V v_I = args128[3];
            V item129 = v_I;
            V v_cw = item129[L"cw"_k];
            V v_ch = item129[L"ch"_k];
            V v_S = item129[L"S"_k];
            V v_sc = item129[L"sc"_k];
            if(([&](V t)->V{return bool(t) ? t : V(v_k > V(0.7));})(V(!v_S))){
                return V{};
            }
            V v_z = V(1.06);
            (v_ctx.at(L"fillStyle"_k) = v_nightC({v_sc}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_cw / V(2)), (v_ch / V(2))});
            v_ctx.invoke(L"scale"_k, {v_z, (-v_z)});
            v_ctx.invoke(L"drawImage"_k, {v_S, ((-v_cw) / V(2)), ((-v_ch) / V(2))});
            v_ctx.invoke(L"restore"_k);
            (v_ctx.at(L"globalAlpha"_k) = V(0.42));
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    V v_trReg = formula([=](Arguments args130) mutable -> V {
        V v_k = args130[0];
        V v_d = args130[1];
        return v_reg({L"trans"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args131) mutable -> V {
                V v_ctx = args131[0];
                V v_A = args131[1];
                V v_B = args131[2];
                V v_p = args131[3];
                V v_I = args131[4];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup132{[&](){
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
    v_trReg({L"hzBlackout"_v, record({
        {L"name"_k, L"停電"_v},
        {L"en"_k, L"Blackout"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"glitch"_v, L"emotional"_v})})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.55)},
        {L"ae"_k, L"flashCross"_v},
        {L"plan"_k, formula([=](Arguments args133) mutable -> V {
            V v_rng = args133[0];
            return record({{L"gap"_k, v_rng.invoke(L"range"_k, {V(0.1), V(0.18)})}});
        })},
        {L"draw"_k, formula([=](Arguments args134) mutable -> V {
            V v_ctx = args134[0];
            V v_A = args134[1];
            V v_B = args134[2];
            V v_p = args134[3];
            V v_I = args134[4];
            V v_Pm = args134[5];
            V item135 = v_I;
            V v_cw = item135[L"cw"_k];
            V v_ch = item135[L"ch"_k];
            V v_st = v_I[L"step"_k];
            V v_sd = (v_I[L"seed"_k] | V(0));
            V v_g = ([&](V t)->V{return bool(t) ? t : V(0.14);})(v_Pm[L"gap"_k]);
            V v_a1 = (V(0.5) - (v_g / V(2)));
            V v_b0 = (V(0.5) + (v_g / V(2)));
            V v_lv = V(0);
            V v_src = V(nullptr);
            if(V(v_p < v_a1)){
                V v_q = (v_p / v_a1);
                (v_src = v_A);
                (v_lv = (V(1) - v_E[L"inQuad"_k]({v_q})));
                if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_sd, v_st, V(711)}) < V(0.4)) : t;})(V(v_q > V(0.2)))){
                    (v_lv *= V(0.25));
                }
            }else{
                if(V(v_p > v_b0)){
                    V v_q = ((v_p - v_b0) / (V(1) - v_b0));
                    (v_src = v_B);
                    (v_lv = v_E[L"outQuad"_k]({v_q}));
                    if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_sd, v_st, V(712)}) < V(0.4)) : t;})(V(v_q < V(0.6)))){
                        (v_lv *= V(0.3));
                    }
                }
            }
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            if(([&](V t)->V{return bool(t) ? t : V(v_lv <= V(0.003));})(V(!v_src))){
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
                return V{};
            }
            v_ctx.invoke(L"drawImage"_k, {v_src, V(0), V(0)});
            if(V(v_lv < V(0.997))){
                (v_ctx.at(L"globalAlpha"_k) = (V(1) - v_lv));
                v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            }
            return {};
        })}
    })});
    v_trReg({L"hzSlideDown"_v, record({
        {L"name"_k, L"ずり落ちる"_v},
        {L"en"_k, L"Sliding Down"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"graphic"_v})})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.6)},
        {L"ae"_k, L"sliceShift"_v},
        {L"plan"_k, formula([=](Arguments args136) mutable -> V {
            V v_rng = args136[0];
            return record({{L"n"_k, v_rng.invoke(L"pick"_k, {list({V(18), V(28), V(40)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args137) mutable -> V {
            V v_ctx = args137[0];
            V v_A = args137[1];
            V v_B = args137[2];
            V v_p = args137[3];
            V v_I = args137[4];
            V v_Pm = args137[5];
            V item138 = v_I;
            V v_cw = item138[L"cw"_k];
            V v_ch = item138[L"ch"_k];
            V v_sd = (v_I[L"seed"_k] | V(0));
            V v_n = ([&](V t)->V{return bool(t) ? t : V(28);})(v_Pm[L"n"_k]);
            V v_w = V(std::ceil(((v_cw / v_n)).number()));
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                V v_d = v_clamp({((V(0.2) + (root[L"noise1"_k]({(v_j * V(0.37)), v_sd}) * V(0.2))) + (root[L"rs"_k]({v_sd, v_j, V(721)}) * V(0.05))), V(0), V(0.4)});
                V v_q = v_clamp({((v_p - v_d) / V(0.6))});
                V v_x = V(std::floor((((v_cw * v_j) / v_n)).number()));
                V v_ww = minimum({v_w, (v_cw - v_x)});
                if(V(v_ww <= V(0))){
                    continue;
                }
                if(V(v_q <= V(0))){
                    v_ctx.invoke(L"drawImage"_k, {v_A, v_x, V(0), v_ww, v_ch, v_x, V(0), v_ww, v_ch});
                    continue;
                }
                if(V(v_q >= V(1))){
                    continue;
                }
                V v_off = ((v_E[L"inCubic"_k]({v_q}) * v_ch) * V(1.03));
                v_ctx.invoke(L"drawImage"_k, {v_A, v_x, V(0), v_ww, v_ch, v_x, v_off, v_ww, (v_ch * (V(1) + (V(0.45) * v_q)))});
            }
            return {};
        })}
    })});
    v_trReg({L"hzLinger"_v, record({
        {L"name"_k, L"居残る影"_v},
        {L"en"_k, L"Lingering Ghost"_v},
        {L"tags"_k, v_TAGS.invoke(L"concat"_k, {list({L"emotional"_v, L"calm"_v})})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.75)},
        {L"ae"_k, L"zoomThrough"_v},
        {L"plan"_k, formula([=](Arguments args139) mutable -> V {
            V v_rng = args139[0];
            return record({{L"up"_k, v_rng.invoke(L"pick"_k, {list({(-V(1)), (-V(1)), V(1)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args140) mutable -> V {
            V v_ctx = args140[0];
            V v_A = args140[1];
            V v_B = args140[2];
            V v_p = args140[3];
            V v_I = args140[4];
            V v_Pm = args140[5];
            V item141 = v_I;
            V v_cw = item141[L"cw"_k];
            V v_ch = item141[L"ch"_k];
            V v_sc = item141[L"sc"_k];
            V v_st = v_I[L"step"_k];
            V v_sd = (v_I[L"seed"_k] | V(0));
            V v_t0 = V(0.14);
            if(V(v_p < v_t0)){
                v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
                (v_ctx.at(L"globalAlpha"_k) = (v_p / v_t0));
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            }else{
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            }
            V v_dA = v_isDark({([&](V t)->V{return bool(t) ? t : v_sc;})(v_I[L"scPrev"_k])[L"bg"_k]});
            V v_dB = v_isDark({v_sc[L"bg"_k]});
            V v_a = (V(0.6) * (V(1) - v_E[L"inOutSine"_k]({v_p})));
            if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_sd, v_st, V(731)}) < V(0.22)) : t;})(V(v_p > V(0.3)))){
                (v_a *= V(0.35));
            }
            if(V(v_a <= V(0.004))){
                return V{};
            }
            V v_z = (V(1) + (V(0.07) * v_p));
            V v_dy = (((([&](V t)->V{return bool(t) ? t : (-V(1));})(v_Pm[L"up"_k]) * v_ch) * V(0.035)) * v_E[L"outCubic"_k]({v_p}));
            (v_ctx.at(L"globalAlpha"_k) = (V(v_dA == v_dB) ? v_a : (v_a * V(0.6))));
            (v_ctx.at(L"globalCompositeOperation"_k) = (V(v_dA != v_dB) ? L"source-over"_v : (v_dB ? L"lighten"_v : L"darken"_v)));
            v_ctx.invoke(L"drawImage"_k, {v_A, ((v_cw / V(2)) - ((v_cw / V(2)) * v_z)), (((v_ch / V(2)) - ((v_ch / V(2)) * v_z)) + v_dy), (v_cw * v_z), (v_ch * v_z)});
            return {};
        })}
    })});
}
}
