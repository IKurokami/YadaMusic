// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_kinetic3
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_kinetic3(V root){
    V v_wordTimes=deferred();
    V v_treatGeo=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"kinetic"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_key = args1[1];
        V v_def = args1[2];
        return root[L"register"_k]({v_g, v_key, assign({v_def, record({{L"set"_k, L"kinetic"_v}})}), v_P});
    });
    V v_strip = formula([=](Arguments args2) mutable -> V {
        V v_t = args2[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_isBlank = formula([=](Arguments args3) mutable -> V {
        V v_ch = args3[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_bellK = formula([=](Arguments args4) mutable -> V {
        V v_k = args4[0];
        return V(std::sin(((V(3.141592653589793) * v_clamp({v_k}))).number()));
    });
    V v_KM = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return v_clamp({(([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]) * V(1.25)), V(0), V(1.25)});
    });
    V v_addPre = formula([=](Arguments args6) mutable -> V {
        V v_it = args6[0];
        V v_f = args6[1];
        V v_p = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_p ? formula([=](Arguments args7) mutable -> V {
            V v_e = args7[0];
            V v_i = args7[1];
            v_p({v_e, v_i});
            v_f({v_e, v_i});
            return {};
        }) : v_f));
        return {};
    });
    V v_clockCache = cache();
    bindFormula(v_wordTimes, [=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        V v_nMax = fallback(args8[1], V(6));
        V v_c = v_env[L"cut"_k];
        V v_v = v_clockCache.invoke(L"get"_k, {v_c});
        if(([&](V t)->V{return bool(t) ? V(v_v[L"nMax"_k] == v_nMax) : t;})(v_v)){
            return v_v[L"t"_k];
        }
        V v_n = maximum({V(1), minimum({v_nMax, ([&](V t)->V{return bool(t) ? t : V(1);})(([&](V t)->V{return bool(t) ? t : list({});})(v_c[L"words"_k])[L"length"_k])})});
        if(([&](V t)->V{return bool(t) ? V(v_c[L"dur"_k] > V(1.2)) : t;})(V(v_n < V(2)))){
            (v_n = V(2));
        }
        V v_dur = v_c[L"dur"_k];
        V v_last = maximum({V(0), minimum({(v_dur * V(0.5)), ((v_n - V(1)) * V(0.38))})});
        V v_t = list({});
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            v_t.invoke(L"push"_k, {(V(v_n > V(1)) ? ((v_last * v_i) / (v_n - V(1))) : V(0))});
        }
        V v_beats = ([&](V t)->V{return bool(t) ? t : list({});})(([&](V t)->V{return bool(t) ? v_env[L"plan"_k][L"beats"_k] : t;})(v_env[L"plan"_k]));
        if(([&](V t)->V{return bool(t) ? V(v_n > V(1)) : t;})(v_beats[L"length"_k])){
            V v_pick = list({});
            V v_prev = V(0);
            V sourceentry9 = v_beats;
            for(V entry9 : sourceentry9.each()){
                verifyBudget();
                V v_b = entry9;
                V v_r = (v_b - v_c[L"start"_k]);
                if(V(v_r <= V(0.12))){
                    continue;
                }
                if(V(v_r > (v_dur * V(0.72)))){
                    break;
                }
                if(V((v_r - v_prev) >= V(0.2))){
                    v_pick.invoke(L"push"_k, {v_r});
                    (v_prev = v_r);
                }
                if(V(v_pick[L"length"_k] >= (v_n - V(1)))){
                    break;
                }
            }
            if(([&](V t)->V{return bool(t) ? V(v_pick[(v_n - V(2))] <= maximum({(v_last * V(1.35)), (v_dur * V(0.55))})) : t;})(V(v_pick[L"length"_k] >= (v_n - V(1))))){
                (v_t = list({V(0)}).invoke(L"concat"_k, {v_pick}));
            }
        }
        v_clockCache.invoke(L"set"_k, {v_c, record({{L"nMax"_k, v_nMax}, {L"t"_k, v_t}})});
        return v_t;
    });
    V v_curIdx = formula([=](Arguments args10) mutable -> V {
        V v_ts = args10[0];
        V v_t = args10[1];
        V v_k = (-V(1));
        for(V v_i = V(0); V(v_i < v_ts[L"length"_k]); (v_i++)){
            verifyBudget();
            if(V(v_t >= v_ts[v_i])){
                (v_k = v_i);
            }
        }
        return v_k;
    });
    v_reg({L"cam"_v, L"knReadPan"_v, record({
        {L"name"_k, L"読み追い"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"snapPan"_v},
        {L"plan"_k, formula([=](Arguments args11) mutable -> V {
            V v_rng = args11[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.026), V(0.036)})}});
        })},
        {L"get"_k, formula([=](Arguments args12) mutable -> V {
            V v_env = args12[0];
            V v_P = args12[1];
            V v_ts = v_wordTimes({v_env});
            V v_n = v_ts[L"length"_k];
            V v_K = v_KM({v_env});
            V v_A = ((v_env[L"W"_k] * ([&](V t)->V{return bool(t) ? t : V(0.03);})(v_P[L"a"_k])) * v_K);
            V v_lt = v_env[L"lt"_k];
            if(V(v_n < V(2))){
                return record({{L"s"_k, V(1.03)}, {L"x"_k, ((v_A * (V(1) - (V(2) * v_E[L"inOutSine"_k]({v_clamp({(v_lt / maximum({V(0.4), v_env[L"cut"_k][L"dur"_k]}))})})))) * V(0.5))}});
            }
            V v_pos = formula([=](Arguments args13) mutable -> V {
                V v_k = args13[0];
                return (v_A * (V(1) - ((V(2) * v_k) / (v_n - V(1)))));
            });
            V v_k = maximum({V(0), v_curIdx({v_ts, v_lt})});
            V v_e = (V(v_k > V(0)) ? v_E[L"outBack"_k]({v_clamp({((v_lt - v_ts[v_k]) / V(0.2))}), V(1.8)}) : V(1));
            V v_x = (V(v_k > V(0)) ? v_lerp({v_pos({(v_k - V(1))}), v_pos({v_k}), v_e}) : v_pos({V(0)}));
            V v_tb = (v_ts[(v_n - V(1))] + V(0.55));
            V v_rb = v_E[L"inOutCubic"_k]({v_clamp({((v_lt - v_tb) / V(0.5))})});
            (v_x *= (V(1) - v_rb));
            V v_whip = (V(v_k > V(0)) ? v_bellK({v_clamp({((v_lt - v_ts[v_k]) / V(0.14))})}) : V(0));
            return record({{L"x"_k, v_x}, {L"s"_k, V(1.035)}, {L"skx"_k, ((((-sign(v_A)) * V(2.5)) * v_whip) * v_K)}, {L"blur"_k, ((V(3) * v_whip) * v_K)}});
        })}
    })});
    v_reg({L"cam"_v, L"knTiltKick"_v, record({
        {L"name"_k, L"語で傾く"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"dutch"_v},
        {L"plan"_k, formula([=](Arguments args14) mutable -> V {
            V v_rng = args14[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(2.4), V(3.4)})}});
        })},
        {L"get"_k, formula([=](Arguments args15) mutable -> V {
            V v_env = args15[0];
            V v_P = args15[1];
            V v_ts = v_wordTimes({v_env});
            V v_n = v_ts[L"length"_k];
            V v_K = minimum({V(1), v_KM({v_env})});
            V v_lt = v_env[L"lt"_k];
            V v_A = ((([&](V t)->V{return bool(t) ? t : V(3);})(v_P[L"a"_k]) * v_K) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]));
            V v_ang = formula([=](Arguments args16) mutable -> V {
                V v_k = args16[0];
                return (V(v_k >= (v_n - V(1))) ? V(0) : ((v_k % V(2)) ? (-v_A) : v_A));
            });
            V v_k = maximum({V(0), v_curIdx({v_ts, v_lt})});
            V v_d = (v_lt - v_ts[v_k]);
            V v_from = (V(v_k > V(0)) ? v_ang({(v_k - V(1))}) : V(0));
            V v_to = v_ang({v_k});
            V v_sp = (V(std::exp((((-v_d) * V(7))).number())) * V(std::cos(((v_d * V(17))).number())));
            V v_r = (v_to + ((v_from - v_to) * v_sp));
            return record({{L"rot"_k, v_clamp({v_r, (-V(5)), V(5)})}, {L"s"_k, (V(1.03) + ((V(0.012) * V(std::abs((v_r).number()))) / V(3)))}});
        })}
    })});
    v_reg({L"cam"_v, L"knCardFlip"_v, record({
        {L"name"_k, L"カード返し"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"barrelRoll"_v},
        {L"strong"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args17) mutable -> V {
            V v_rng = args17[0];
            return record({{L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"get"_k, formula([=](Arguments args18) mutable -> V {
            V v_env = args18[0];
            V v_P = args18[1];
            V v_ts = v_wordTimes({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_K = minimum({V(1), v_KM({v_env})});
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"dir"_k]);
            V v_q = v_clamp({(v_lt / V(0.42))});
            V v_th = (V(90) * (V(1) - v_E[L"outBack"_k]({v_q, V(1.7)})));
            V v_f = maximum({V(0.04), V(std::abs((V(std::cos(((v_th * v_DEG)).number()))).number()))});
            for(V v_i = V(1); V(v_i < v_ts[L"length"_k]); (v_i++)){
                verifyBudget();
                V v_dd = (v_lt - v_ts[v_i]);
                if(([&](V t)->V{return bool(t) ? V(v_dd < V(0.24)) : t;})(V(v_dd > V(0)))){
                    (v_f *= (V(1) - ((V(0.1) * v_K) * v_bellK({(v_dd / V(0.24))}))));
                }
            }
            V v_sk = (((V(7) * V(std::sin(((v_th * v_DEG)).number()))) * v_d) * v_K);
            return (v_P[L"vert"_k] ? record({{L"sy"_k, v_f}, {L"s"_k, V(1.01)}, {L"y"_k, (((-v_env[L"H"_k]) * V(0.02)) * V(std::sin(((v_th * v_DEG)).number())))}}) : record({{L"sx"_k, v_f}, {L"s"_k, V(1.01)}, {L"skx"_k, (v_sk * V(0.4))}, {L"x"_k, (((v_env[L"W"_k] * V(0.02)) * V(std::sin(((v_th * v_DEG)).number()))) * v_d)}}));
        })}
    })});
    v_reg({L"cam"_v, L"knShearKick"_v, record({
        {L"name"_k, L"シアーキック"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"jelly"_v},
        {L"plan"_k, formula([=](Arguments args19) mutable -> V {
            V v_rng = args19[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(5), V(8)})}});
        })},
        {L"get"_k, formula([=](Arguments args20) mutable -> V {
            V v_env = args20[0];
            V v_P = args20[1];
            V v_ts = v_wordTimes({v_env});
            V v_lt = v_env[L"lt"_k];
            V v_K = minimum({V(1.1), v_KM({v_env})});
            V v_since;
            V v_idx;
            if(([&](V t)->V{return bool(t) ? V(v_lt > (v_ts[(v_ts[L"length"_k] - V(1))] + V(0.3))) : t;})(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.2)) : t;})(v_env[L"beat"_k]))){
                (v_since = v_env[L"beat"_k][L"since"_k]);
                (v_idx = v_env[L"beat"_k][L"index"_k]);
            }else{
                (v_idx = maximum({V(0), v_curIdx({v_ts, v_lt})}));
                (v_since = (v_lt - v_ts[v_idx]));
            }
            V v_w = (V(std::exp((((-v_since) * V(8))).number())) * V(std::cos(((v_since * V(22))).number())));
            V v_sg = ((v_idx % V(2)) ? V(1) : (-V(1)));
            return record({{L"skx"_k, (((([&](V t)->V{return bool(t) ? t : V(6.5);})(v_P[L"a"_k]) * v_K) * v_w) * v_sg)}, {L"x"_k, ((((v_env[L"W"_k] * V(0.006)) * v_K) * v_w) * v_sg)}, {L"s"_k, V(1.02)}});
        })}
    })});
    v_reg({L"cam"_v, L"knJumpCut"_v, record({
        {L"name"_k, L"ジャンプカット"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"stepZoom"_v},
        {L"plan"_k, formula([=](Arguments args21) mutable -> V {
            V v_rng = args21[0];
            return record({{L"s0"_k, v_rng.invoke(L"int"_k, {V(0), V(99)})}});
        })},
        {L"get"_k, formula([=](Arguments args22) mutable -> V {
            V v_env = args22[0];
            V v_P = args22[1];
            V v_ts = v_wordTimes({v_env});
            V v_n = v_ts[L"length"_k];
            V v_lt = v_env[L"lt"_k];
            V v_K = minimum({V(1), v_KM({v_env})});
            V v_k = maximum({V(0), v_curIdx({v_ts, v_lt})});
            if(([&](V t)->V{return bool(t) ? t : V(v_n < V(2));})(V(v_lt > (v_ts[(v_n - V(1))] + V(0.5))))){
                return record({{L"s"_k, V(1.02)}});
            }
            V v_sd = ((v_env[L"cut"_k][L"seed"_k] | V(0)) + (v_P[L"s0"_k] | V(0)));
            V v_S = list({V(1), V(1.12), V(1.05), V(1.14), V(1.08), V(1.13)})[((v_k + (v_sd % V(3))) % V(6))];
            V v_sg = ((v_k % V(2)) ? V(1) : (-V(1)));
            return record({{L"s"_k, (V(1) + ((v_S - V(1)) * v_K))}, {L"x"_k, (((((v_sg * (V(0.5) + (V(0.5) * root[L"r"_k]({v_sd, v_k, V(1)})))) * v_env[L"W"_k]) * V(0.04)) * v_K) * (v_k ? V(1) : V(0)))}, {L"y"_k, (((root[L"rs"_k]({v_sd, v_k, V(2)}) * v_env[L"H"_k]) * V(0.035)) * v_K)}});
        })}
    })});
    v_reg({L"cam"_v, L"knRushIn"_v, record({
        {L"name"_k, L"奥から突進"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"crashZoom"_v},
        {L"strong"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args23) mutable -> V {
            V v_rng = args23[0];
            return record({{L"z"_k, v_rng.invoke(L"range"_k, {V(0.66), V(0.76)})}, {L"r"_k, v_rng.invoke(L"range"_k, {(-V(4)), V(4)})}});
        })},
        {L"get"_k, formula([=](Arguments args24) mutable -> V {
            V v_env = args24[0];
            V v_P = args24[1];
            V v_K = minimum({V(1), v_KM({v_env})});
            V v_q = v_clamp({(v_env[L"lt"_k] / V(0.34))});
            if(V(v_q >= V(1))){
                return record({{L"s"_k, (V(1) + (V(0.01) * v_clamp({((v_env[L"lt"_k] - V(0.34)) / maximum({V(0.3), v_env[L"cut"_k][L"dur"_k]}))})))}});
            }
            V v_e = v_E[L"outBack"_k]({v_q, V(1.9)});
            V v_s = v_lerp({(V(1) - ((V(1) - ([&](V t)->V{return bool(t) ? t : V(0.7);})(v_P[L"z"_k])) * v_K)), V(1), v_e});
            return record({{L"s"_k, v_s}, {L"rot"_k, ((([&](V t)->V{return bool(t) ? t : V(0);})(v_P[L"r"_k]) * (V(1) - v_E[L"outCubic"_k]({v_q}))) * v_K)}, {L"blur"_k, ((V(9) * v_K) * (V(1) - v_E[L"outCubic"_k]({v_q})))}});
        })}
    })});
    V v_minD = formula([=](Arguments args25) mutable -> V {
        V v_I = args25[0];
        return minimum({v_I[L"cw"_k], v_I[L"ch"_k]});
    });
    V v_tAcc = formula([=](Arguments args26) mutable -> V {
        V v_I = args26[0];
        V v_sc = v_I[L"sc"_k];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.6)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
    });
    V v_trReg = formula([=](Arguments args27) mutable -> V {
        V v_k = args27[0];
        V v_d = args27[1];
        return v_reg({L"trans"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args28) mutable -> V {
                V v_ctx = args28[0];
                V v_A = args28[1];
                V v_B = args28[2];
                V v_p = args28[3];
                V v_I = args28[4];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup29{[&](){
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
    v_trReg({L"knCornerSwing"_v, record({
        {L"name"_k, L"コーナースイング"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"spinOut"_v},
        {L"dur"_k, V(0.42)},
        {L"plan"_k, formula([=](Arguments args30) mutable -> V {
            V v_rng = args30[0];
            return record({{L"c"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args31) mutable -> V {
            V v_ctx = args31[0];
            V v_A = args31[1];
            V v_B = args31[2];
            V v_p = args31[3];
            V v_I = args31[4];
            V v_P = args31[5];
            V item32 = v_I;
            V v_cw = item32[L"cw"_k];
            V v_ch = item32[L"ch"_k];
            V v_c = (v_P[L"c"_k] | V(0));
            V v_px = (([&](V t)->V{return bool(t) ? t : V(v_c == V(2));})(V(v_c == V(1))) ? v_cw : V(0));
            V v_py = (V(v_c >= V(2)) ? V(0) : v_ch);
            V v_sg = (([&](V t)->V{return bool(t) ? t : V(v_c == V(2));})(V(v_c == V(0))) ? V(1) : (-V(1)));
            V v_e = v_E[L"inOutCubic"_k]({v_p});
            (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            V v_put = formula([=](Arguments args33) mutable -> V {
                V v_C = args33[0];
                V v_ang = args33[1];
                V v_dark = args33[2];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_px, v_py});
                v_ctx.invoke(L"rotate"_k, {(v_ang * v_DEG)});
                v_ctx.invoke(L"translate"_k, {(-v_px), (-v_py)});
                v_ctx.invoke(L"drawImage"_k, {v_C, V(0), V(0)});
                v_ctx.invoke(L"restore"_k);
                return {};
            });
            v_put({v_B, (((-V(90)) * v_sg) * (V(1) - v_e)), (V(0.35) * (V(1) - v_e))});
            v_put({v_A, ((V(90) * v_sg) * v_e), (V(0.25) * v_e)});
            V v_lw = maximum({V(2), (v_minD({v_I}) * V(0.006))});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_px, v_py});
            v_ctx.invoke(L"rotate"_k, {(((V(90) * v_sg) * v_e) * v_DEG)});
            (v_ctx.at(L"globalAlpha"_k) = v_bellK({v_p}));
            (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
            if(([&](V t)->V{return bool(t) ? t : V(v_c == V(3));})(V(v_c == V(0)))){
                v_ctx.invoke(L"fillRect"_k, {(-v_lw), ((-(v_py ? v_ch : V(0))) * V(1)), v_lw, (v_ch * V(2))});
            }else{
                v_ctx.invoke(L"fillRect"_k, {V(0), (-(v_py ? v_ch : V(0))), v_lw, (v_ch * V(2))});
            }
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
    v_trReg({L"knStutterCut"_v, record({
        {L"name"_k, L"刻みカット"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"flashCross"_v},
        {L"dur"_k, V(0.36)},
        {L"plan"_k, formula([=](Arguments args34) mutable -> V {
            V v_rng = args34[0];
            return record({{L"z"_k, v_rng.invoke(L"range"_k, {V(1.05), V(1.1)})}, {L"o"_k, ([&]()->V{V before8605=v_rng.invoke(L"range"_k, {V(0.02), V(0.035)});return before8605 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}});
        })},
        {L"draw"_k, formula([=](Arguments args35) mutable -> V {
            V v_ctx = args35[0];
            V v_A = args35[1];
            V v_B = args35[2];
            V v_p = args35[3];
            V v_I = args35[4];
            V v_P = args35[5];
            V item36 = v_I;
            V v_cw = item36[L"cw"_k];
            V v_ch = item36[L"ch"_k];
            V v_z = ([&](V t)->V{return bool(t) ? t : V(1.07);})(v_P[L"z"_k]);
            V v_o = (([&](V t)->V{return bool(t) ? t : V(0.03);})(v_P[L"o"_k]) * v_cw);
            V v_seq = list({list({v_A, V(1), V(0)}), list({v_B, v_z, v_o}), list({v_A, (V(1) / v_z), ((-v_o) * V(0.6))}), list({v_B, (v_z * V(1.03)), (-v_o)}), list({v_B, V(1), V(0)})});
            V v_cuts = list({V(0.18), V(0.36), V(0.52), V(0.7)});
            V v_k = V(0);
            while(([&](V t)->V{return bool(t) ? V(v_p >= v_cuts[v_k]) : t;})(V(v_k < v_cuts[L"length"_k]))){
                verifyBudget();
                (v_k++);
            }
            V item37 = v_seq[v_k];
            V v_C = item37[0u];
            V v_s = item37[1u];
            V v_dx = item37[2u];
            (v_ctx.at(L"fillStyle"_k) = (V(v_C == v_A) ? ([&](V t)->V{return bool(t) ? t : v_I[L"sc"_k];})(v_I[L"scPrev"_k]) : v_I[L"sc"_k])[L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"drawImage"_k, {v_C, (((v_cw / V(2)) - ((v_cw * v_s) / V(2))) + v_dx), ((v_ch / V(2)) - ((v_ch * v_s) / V(2))), (v_cw * v_s), (v_ch * v_s)});
            V v_since = (V(v_k > V(0)) ? (v_p - v_cuts[(v_k - V(1))]) : V(1));
            if(V(v_since < V(0.06))){
                V v_h = maximum({V(3), (v_ch * V(0.012))});
                (v_ctx.at(L"globalAlpha"_k) = V(0.9));
                (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
                v_ctx.invoke(L"fillRect"_k, {V(0), (((v_k % V(2)) ? V(0.3) : V(0.68)) * v_ch), v_cw, v_h});
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            return {};
        })}
    })});
    v_trReg({L"knStripSlam"_v, record({
        {L"name"_k, L"短冊スラム"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"sliceShift"_v},
        {L"dur"_k, V(0.45)},
        {L"plan"_k, formula([=](Arguments args38) mutable -> V {
            V v_rng = args38[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(5)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"up"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"draw"_k, formula([=](Arguments args39) mutable -> V {
            V v_ctx = args39[0];
            V v_A = args39[1];
            V v_B = args39[2];
            V v_p = args39[3];
            V v_I = args39[4];
            V v_P = args39[5];
            V item40 = v_I;
            V v_cw = item40[L"cw"_k];
            V v_ch = item40[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(4);})(v_P[L"n"_k]);
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            (v_ctx.at(L"globalAlpha"_k) = (V(0.3) * v_p));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_k = (v_P[L"rev"_k] ? ((v_n - V(1)) - v_i) : v_i);
                V v_d = ((v_k / v_n) * V(0.45));
                V v_q = v_clamp({((v_p - v_d) / V(0.55))});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_tl = V(0.62);
                V v_y;
                if(V(v_q < v_tl)){
                    V v_f = (v_q / v_tl);
                    (v_y = ((-v_ch) * (V(1) - (v_f * v_f))));
                }else{
                    V v_t = ((v_q - v_tl) / (V(1) - v_tl));
                    (v_y = ((((-v_ch) * V(0.06)) * V(std::abs((V(std::sin((((v_t * V(3.141592653589793)) * V(2))).number()))).number()))) * (V(1) - v_t)));
                }
                if(v_P[L"up"_k]){
                    (v_y = (-v_y));
                }
                V v_x0 = round(((v_i * v_cw) / v_n));
                V v_x1 = round((((v_i + V(1)) * v_cw) / v_n));
                v_ctx.invoke(L"drawImage"_k, {v_B, v_x0, V(0), (v_x1 - v_x0), v_ch, v_x0, round(v_y), (v_x1 - v_x0), v_ch});
                if(V(v_q < V(1))){
                    (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
                    (v_ctx.at(L"globalAlpha"_k) = (V(0.8) * (V(1) - v_q)));
                    v_ctx.invoke(L"fillRect"_k, {v_x0, (v_P[L"up"_k] ? (round(v_y) - V(3)) : ((round(v_y) + v_ch) - V(3))), (v_x1 - v_x0), maximum({V(3), (v_ch * V(0.008))})});
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                }
            }
            return {};
        })}
    })});
    V v_alive = formula([=](Arguments args41) mutable -> V {
        V v_it = args41[0];
        V v_amin = fallback(args41[1], V(0.9));
        return ([&](V t)->V{return bool(t) ? V(v_it[L"size"_k] > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(!V(!v_it[L"text"_k])) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= v_amin) : t;})(V(v_it[L"fill"_k] != V(false)))));
    });
    V v_tmCache = cache();
    bindFormula(v_treatGeo, [=](Arguments args42) mutable -> V {
        V v_env = args42[0];
        V v_it = args42[1];
        V v_text = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k]));
        V v_key = list({v_text, v_it[L"font"_k], ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]), ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"lead"_k]), (v_it[L"vertical"_k] ? V(1) : V(0)), ([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"align"_k]), (root[L"TYPESET"_k] ? V(1) : V(0)), ([&](V t)->V{return bool(t) ? t : list({});})(v_env[L"cut"_k][L"words"_k]).invoke(L"join"_k, {L"\u0001"_v})}).invoke(L"join"_k, {L"\u0002"_v});
        V v_G = v_tmCache.invoke(L"get"_k, {v_key});
        if(v_G){
            return v_G;
        }
        V v_L1 = root[L"layoutText"_k]({assign({record(), v_it, record({{L"size"_k, V(1)}, {L"sx"_k, V(1)}, {L"sy"_k, V(1)}, {L"_lay"_k, V(nullptr)}, {L"_m"_k, V(nullptr)}})})});
        V v_ws = ([&](V t)->V{return bool(t) ? t : list({});})(v_env[L"cut"_k][L"words"_k]).invoke(L"map"_k, {v_strip}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
        V v_off = (v_ws[L"length"_k] ? v_ws.invoke(L"join"_k, {L""_v}).invoke(L"indexOf"_k, {v_strip({v_text})}) : (-V(1)));
        if(V(v_off < V(0))){
            (v_ws = (regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_text}) ? v_text.invoke(L"split"_k, {regex(L"\\s+", L"")}) : (root[L"chunkText"_k] ? root[L"chunkText"_k]({v_text.invoke(L"replace"_k, {regex(L"\\n", L"g"), L""_v})}) : list({v_text}))).invoke(L"map"_k, {v_strip}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}));
            (v_off = V(0));
        }
        V v_bnd = list({});
        V v_acc = V(0);
        v_ws.invoke(L"forEach"_k, {formula([&](Arguments args43) mutable -> V {
            V v_w = args43[0];
            (v_acc += flatten({v_w})[L"length"_k]);
            v_bnd.invoke(L"push"_k, {v_acc});
            return {};
        })});
        V v_map = array(v_L1[L"length"_k]).invoke(L"fill"_k, {(-V(1))});
        V v_k = V(0);
        V v_jmin = V(1000000000);
        V sourceentry44 = v_L1;
        for(V entry44 : sourceentry44.each()){
            verifyBudget();
            V v_g = entry44;
            if(v_isBlank({v_g[L"ch"_k]})){
                continue;
            }
            V v_j = v_bnd.invoke(L"findIndex"_k, {formula([&](Arguments args45) mutable -> V {
                V v_b = args45[0];
                return V((v_off + v_k) < v_b);
            })});
            if(V(v_j < V(0))){
                (v_j = (v_bnd[L"length"_k] - V(1)));
            }
            (v_map.at(v_g[L"i"_k]) = v_j);
            (v_jmin = minimum({v_jmin, v_j}));
            (v_k++);
        }
        for(V v_i = V(0); V(v_i < v_map[L"length"_k]); (v_i++)){
            verifyBudget();
            if(V(v_map[v_i] >= V(0))){
                (v_map.at(v_i) -= v_jmin);
            }
        }
        V v_nW = (maximum(flatten({list({V(0)}), v_map}).items()) + V(1));
        (v_G = record({{L"L1"_k, v_L1}, {L"map"_k, v_map}, {L"nW"_k, v_nW}}));
        if(V(v_tmCache[L"size"_k] > V(300))){
            v_tmCache.invoke(L"clear"_k);
        }
        v_tmCache.invoke(L"set"_k, {v_key, v_G});
        return v_G;
    });
    v_reg({L"treat"_v, L"knWordScale"_v, record({
        {L"name"_k, L"大小語"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"sizeWave"_v},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args46) mutable -> V {
            V v_rng = args46[0];
            return record({{L"big"_k, v_rng.invoke(L"range"_k, {V(1.28), V(1.42)})}, {L"small"_k, v_rng.invoke(L"range"_k, {V(0.78), V(0.86)})}, {L"pick"_k, v_rng.invoke(L"pick"_k, {list({L"long"_v, L"long"_v, L"last"_v, L"first"_v})})}});
        })},
        {L"apply"_k, formula([=](Arguments args47) mutable -> V {
            V v_env = args47[0];
            V v_it = args47[1];
            V v_P = args47[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_G = v_treatGeo({v_env, v_it});
            if(V(v_G[L"nW"_k] < V(2))){
                return V{};
            }
            V v_key = list({v_it[L"text"_k], v_it[L"font"_k], ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]), v_P[L"big"_k], v_P[L"small"_k], v_P[L"pick"_k], v_G[L"nW"_k]}).invoke(L"join"_k, {L"|"_v});
            V v_R = (([&](V t)->V{return bool(t) ? V(v_it[L"_knws"_k][L"key"_k] == v_key) : t;})(v_it[L"_knws"_k]) ? v_it[L"_knws"_k] : V(nullptr));
            if(V(!v_R)){
                V v_cnt = array(v_G[L"nW"_k]).invoke(L"fill"_k, {V(0)});
                V v_kan = array(v_G[L"nW"_k]).invoke(L"fill"_k, {V(0)});
                v_G[L"L1"_k].invoke(L"forEach"_k, {formula([&](Arguments args48) mutable -> V {
                    V v_g = args48[0];
                    V v_j = v_G[L"map"_k][v_g[L"i"_k]];
                    if(V(v_j >= V(0))){
                        (v_cnt.at(v_j)++);
                        if(root[L"isKanji"_k]({v_g[L"ch"_k]})){
                            (v_kan.at(v_j)++);
                        }
                    }
                    return {};
                })});
                V v_kw = (V(v_P[L"pick"_k] == L"last"_v) ? (v_G[L"nW"_k] - V(1)) : (V(v_P[L"pick"_k] == L"first"_v) ? V(0) : v_cnt.invoke(L"reduce"_k, {formula([&](Arguments args49) mutable -> V {
                    V v_b = args49[0];
                    V v_v = args49[1];
                    V v_j = args49[2];
                    return (V((v_v + (v_kan[v_j] * V(0.5))) > (v_cnt[v_b] + (v_kan[v_b] * V(0.5)))) ? v_j : v_b);
                }), V(0)})));
                V v_tb = V(0);
                V v_ts2 = V(0);
                v_G[L"L1"_k].invoke(L"forEach"_k, {formula([&](Arguments args50) mutable -> V {
                    V v_g = args50[0];
                    V v_j = v_G[L"map"_k][v_g[L"i"_k]];
                    if(V(v_j < V(0))){
                        return V{};
                    }
                    V v_a = (v_it[L"vertical"_k] ? v_g[L"h"_k] : v_g[L"w"_k]);
                    if(V(v_j == v_kw)){
                        (v_tb += v_a);
                    }else{
                        (v_ts2 += v_a);
                    }
                    return {};
                })});
                V v_norm = minimum({V(1), ((v_tb + v_ts2) / maximum({V(0.000001), ((v_tb * v_P[L"big"_k]) + (v_ts2 * v_P[L"small"_k]))}))});
                V v_f = formula([=](Arguments args51) mutable -> V {
                    V v_j = args51[0];
                    return ((V(v_j == v_kw) ? v_P[L"big"_k] : v_P[L"small"_k]) * v_norm);
                });
                V v_vert = V(!V(!v_it[L"vertical"_k]));
                V v_lines = cache();
                v_G[L"L1"_k].invoke(L"forEach"_k, {formula([&](Arguments args52) mutable -> V {
                    V v_g = args52[0];
                    V v_L = ([&](V t)->V{return bool(t) ? t : list({});})(v_lines.invoke(L"get"_k, {v_g[L"li"_k]}));
                    v_L.invoke(L"push"_k, {v_g});
                    v_lines.invoke(L"set"_k, {v_g[L"li"_k], v_L});
                    return {};
                })});
                V v_out = array(v_G[L"L1"_k][L"length"_k]).invoke(L"fill"_k, {V(nullptr)});
                V sourceentry53 = v_lines.invoke(L"values"_k);
                for(V entry53 : sourceentry53.each()){
                    verifyBudget();
                    V v_L = entry53;
                    V v_a0 = (v_vert ? (v_L[V(0)][L"y"_k] - (v_L[V(0)][L"h"_k] / V(2))) : (v_L[V(0)][L"x"_k] - (v_L[V(0)][L"w"_k] / V(2))));
                    V v_last = v_L[(v_L[L"length"_k] - V(1))];
                    V v_a1 = (v_vert ? (v_last[L"y"_k] + (v_last[L"h"_k] / V(2))) : (v_last[L"x"_k] + (v_last[L"w"_k] / V(2))));
                    V v_pos = V(0);
                    V v_np = list({});
                    v_L.invoke(L"forEach"_k, {formula([&](Arguments args54) mutable -> V {
                        V v_g = args54[0];
                        V v_j = v_G[L"map"_k][v_g[L"i"_k]];
                        V v_k = (V(v_j >= V(0)) ? v_f({v_j}) : v_P[L"small"_k]);
                        V v_adv = ((v_vert ? v_g[L"h"_k] : v_g[L"w"_k]) * v_k);
                        v_np.invoke(L"push"_k, {(v_pos + (v_adv / V(2)))});
                        (v_pos += (v_adv + ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k])));
                        return {};
                    })});
                    V v_len = (v_pos - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]));
                    V v_old = (v_a1 - v_a0);
                    V v_start = (V(v_it[L"align"_k] == L"left"_v) ? v_a0 : (V(v_it[L"align"_k] == L"right"_v) ? (v_a1 - v_len) : (v_a0 + ((v_old - v_len) / V(2)))));
                    v_L.invoke(L"forEach"_k, {formula([&](Arguments args55) mutable -> V {
                        V v_g = args55[0];
                        V v_q = args55[1];
                        V v_j = v_G[L"map"_k][v_g[L"i"_k]];
                        V v_k = (V(v_j >= V(0)) ? v_f({v_j}) : v_P[L"small"_k]);
                        V v_na = (v_start + v_np[v_q]);
                        V v_oa = (v_vert ? v_g[L"y"_k] : v_g[L"x"_k]);
                        (v_out.at(v_g[L"i"_k]) = (v_vert ? record({{L"dx"_k, V(0)}, {L"dy"_k, (v_na - v_oa)}, {L"s"_k, v_k}}) : record({{L"dx"_k, (v_na - v_oa)}, {L"dy"_k, ((V(1) - v_k) * V(0.36))}, {L"s"_k, v_k}})));
                        return {};
                    })});
                }
                (v_R = (v_it.at(L"_knws"_k) = record({{L"key"_k, v_key}, {L"out"_k, v_out}})));
            }
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_L1 = v_G[L"L1"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args56) mutable -> V {
                V v_i = args56[0];
                V v_g = args56[1];
                V v_o = v_R[L"out"_k][v_i];
                if(V(!v_o)){
                    return V(nullptr);
                }
                V v_r = v_L1[v_i];
                V v_k = (([&](V t)->V{return bool(t) ? V(v_r[L"w"_k] > V(0.000001)) : t;})(v_r) ? (v_g[L"w"_k] / v_r[L"w"_k]) : v_it[L"size"_k]);
                return record({{L"dx"_k, ((v_o[L"dx"_k] * v_k) * v_sx)}, {L"dy"_k, ((v_o[L"dy"_k] * v_k) * v_sy)}, {L"s"_k, v_o[L"s"_k]}});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"knWordPlate"_v, record({
        {L"name"_k, L"語ごと反転"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"boxed"_v},
        {L"plan"_k, formula([=](Arguments args57) mutable -> V {
            V v_rng = args57[0];
            return record({{L"first"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}, {L"pad"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.14)})}, {L"tilt"_k, (v_rng.invoke(L"chance"_k, {V(0.4)}) ? v_rng.invoke(L"range"_k, {V(1.5), V(3)}) : V(0))}});
        })},
        {L"apply"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_it = args58[1];
            V v_P = args58[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_G = v_treatGeo({v_env, v_it});
            if(V(v_G[L"nW"_k] < V(2))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_plate = (V(root[L"contrast"_k]({v_sc[L"ink"_k], v_sc[L"bg"_k]}) >= V(2)) ? v_sc[L"ink"_k] : v_sc[L"fg"_k]);
            V v_tc = V(nullptr);
            V v_bv = V(0);
            V sourceentry59 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"accent"_k]});
            for(V entry59 : sourceentry59.each()){
                verifyBudget();
                V v_c = entry59;
                if(([&](V t)->V{return bool(t) ? t : V(v_c == v_plate);})(V(!v_c))){
                    continue;
                }
                V v_k = root[L"contrast"_k]({v_c, v_plate});
                if(V(v_k > v_bv)){
                    (v_bv = v_k);
                    (v_tc = v_c);
                }
            }
            if(V(v_bv < V(2.6))){
                (v_tc = (V(root[L"lum"_k]({v_plate}) > V(0.5)) ? L"#111111"_v : L"#FFFFFF"_v));
            }
            V v_on = formula([=](Arguments args60) mutable -> V {
                V v_j = args60[0];
                return V(V((v_j % V(2)) == V(0)) == V(!V(!v_P[L"first"_k])));
            });
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args61) mutable -> V {
                V v_i = args61[0];
                V v_j = v_G[L"map"_k][v_i];
                return (([&](V t)->V{return bool(t) ? v_on({v_j}) : t;})(V(v_j >= V(0))) ? record({{L"color"_k, v_tc}}) : V(nullptr));
            })});
            v_addPre({v_it, formula([=](Arguments args62) mutable -> V {
                V v_e = args62[0];
                V v_x = args62[1];
                V v_lay = root[L"layoutText"_k]({v_x});
                V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sx"_k]);
                V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_x[L"sy"_k]);
                V v_boxes = cache();
                V sourceentry63 = v_lay;
                for(V entry63 : sourceentry63.each()){
                    verifyBudget();
                    V v_g = entry63;
                    V v_j = v_G[L"map"_k][v_g[L"i"_k]];
                    if(([&](V t)->V{return bool(t) ? t : V(!v_on({v_j}));})(V(v_j < V(0)))){
                        continue;
                    }
                    V v_c = (v_x[L"charFn"_k] ? v_x.invoke(L"charFn"_k, {v_g[L"i"_k], v_g, v_lay[L"N"_k]}) : V(nullptr));
                    if(([&](V t)->V{return bool(t) ? v_c[L"hide"_k] : t;})(v_c)){
                        continue;
                    }
                    V v_s = (([&](V t)->V{return bool(t) ? V((v_c[L"s"_k]).present()) : t;})(v_c) ? v_c[L"s"_k] : V(1));
                    V v_a = (([&](V t)->V{return bool(t) ? V((v_c[L"a"_k]).present()) : t;})(v_c) ? v_c[L"a"_k] : V(1));
                    V v_gx = (((v_g[L"x"_k] + v_g[L"vx"_k]) * v_sx) + ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"dx"_k] : t;})(v_c)));
                    V v_gy = (((v_g[L"y"_k] + v_g[L"vy"_k]) * v_sy) + ([&](V t)->V{return bool(t) ? t : V(0);})(([&](V t)->V{return bool(t) ? v_c[L"dy"_k] : t;})(v_c)));
                    V v_hw = (((v_g[L"w"_k] * v_sx) * v_s) / V(2));
                    V v_hh = (((v_g[L"h"_k] * v_sy) * v_s) / V(2));
                    V v_key = ((v_j * V(100)) + v_g[L"li"_k]);
                    V v_B = ([&](V t)->V{return bool(t) ? t : record({{L"x0"_k, V(1000000000)}, {L"y0"_k, V(1000000000)}, {L"x1"_k, (-V(1000000000))}, {L"y1"_k, (-V(1000000000))}, {L"a"_k, V(1)}});})(v_boxes.invoke(L"get"_k, {v_key}));
                    (v_B.at(L"x0"_k) = minimum({v_B[L"x0"_k], (v_gx - v_hw)}));
                    (v_B.at(L"x1"_k) = maximum({v_B[L"x1"_k], (v_gx + v_hw)}));
                    (v_B.at(L"y0"_k) = minimum({v_B[L"y0"_k], (v_gy - v_hh)}));
                    (v_B.at(L"y1"_k) = maximum({v_B[L"y1"_k], (v_gy + v_hh)}));
                    (v_B.at(L"a"_k) = minimum({v_B[L"a"_k], v_a}));
                    v_boxes.invoke(L"set"_k, {v_key, v_B});
                }
                if(V(!v_boxes[L"size"_k])){
                    return V{};
                }
                V v_ctx = v_e[L"ctx"_k];
                V v_pd = (v_x[L"size"_k] * v_P[L"pad"_k]);
                V v_A = ([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k]);
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x[L"x"_k], v_x[L"y"_k]});
                if(v_x[L"rot"_k]){
                    v_ctx.invoke(L"rotate"_k, {(v_x[L"rot"_k] * v_DEG)});
                }
                if(v_x[L"skew"_k]){
                    v_ctx.invoke(L"transform"_k, {V(1), V(0), V(std::tan(((v_x[L"skew"_k] * v_DEG)).number())), V(1), V(0), V(0)});
                }
                V v_q = V(0);
                V sourceentry64 = v_boxes.invoke(L"values"_k);
                for(V entry64 : sourceentry64.each()){
                    verifyBudget();
                    V v_B = entry64;
                    V v_t = (v_P[L"tilt"_k] ? (([&]()->V{V before17213=(v_q++);return before17213 % V(2);}()) ? v_P[L"tilt"_k] : (-v_P[L"tilt"_k])) : V(0));
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {((v_B[L"x0"_k] + v_B[L"x1"_k]) / V(2)), ((v_B[L"y0"_k] + v_B[L"y1"_k]) / V(2))});
                    if(v_t){
                        v_ctx.invoke(L"rotate"_k, {(v_t * v_DEG)});
                    }
                    V v_w = ((v_B[L"x1"_k] - v_B[L"x0"_k]) + (v_pd * V(2)));
                    V v_h = ((v_B[L"y1"_k] - v_B[L"y0"_k]) + (v_pd * V(1.4)));
                    v_e.invoke(L"rect"_k, {((-v_w) / V(2)), ((-v_h) / V(2)), v_w, v_h, v_plate, (v_A * v_B[L"a"_k]), V(true)});
                    v_ctx.invoke(L"restore"_k);
                }
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return {};
        })}
    })});
    V v_getBB = formula([=](Arguments args65) mutable -> V {
        V v_env = args65[0];
        V v_bb = args65[1];
        return root[L"centerBB"_k]({v_env, v_bb});
    });
    v_reg({L"decor"_v, L"knSpeedTrail"_v, record({
        {L"name"_k, L"追従スピード線"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"slash"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V v_bb0 = args66[1];
            V v_P = args66[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item67 = v_env;
            V v_W = item67[L"W"_k];
            V v_H = item67[L"H"_k];
            V v_sc = item67[L"sc"_k];
            V v_u = minimum({v_W, v_H});
            V v_o = (v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / V(0.3))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_vert = V((v_bb[L"y1"_k] - v_bb[L"y0"_k]) > ((v_bb[L"x1"_k] - v_bb[L"x0"_k]) * V(1.3)));
            V v_roomA = (v_vert ? v_bb[L"y0"_k] : v_bb[L"x0"_k]);
            V v_roomB = (v_vert ? (v_H - v_bb[L"y1"_k]) : (v_W - v_bb[L"x1"_k]));
            V v_side = (V(V(std::abs(((v_roomA - v_roomB)).number())) < (v_u * V(0.05))) ? (v_P[L"right"_k] ? V(1) : (-V(1))) : (V(v_roomB > v_roomA) ? V(1) : (-V(1))));
            V v_N = (V(8) + ((v_P[L"n"_k] | V(0)) * V(3)));
            V v_t = v_env[L"ltb"_k];
            V v_col = (V(root[L"contrast"_k]({v_sc[L"sub"_k], v_sc[L"bg"_k]}) >= V(1.4)) ? v_sc[L"sub"_k] : v_sc[L"fg"_k]);
            V v_span = (v_vert ? (v_bb[L"x1"_k] - v_bb[L"x0"_k]) : (v_bb[L"y1"_k] - v_bb[L"y0"_k]));
            V v_len = (v_vert ? (v_bb[L"y1"_k] - v_bb[L"y0"_k]) : (v_bb[L"x1"_k] - v_bb[L"x0"_k]));
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_r = formula([=](Arguments args68) mutable -> V {
                    V v_k = args68[0];
                    return root[L"r"_k]({v_P[L"seed"_k], v_i, v_k});
                });
                V v_f = ((v_i + V(0.5)) / v_N);
                V v_lw = maximum({V(1.5), (v_u * (V(0.003) + (v_r({V(1)}) * V(0.006))))});
                V v_L = ((v_u * (V(0.18) + (v_r({V(2)}) * V(0.3)))) * v_o);
                V v_tight = V(maximum({v_roomA, v_roomB}) < (v_u * V(0.14)));
                V v_st = (v_tight ? (v_len * (V(0.2) + (v_r({V(3)}) * V(0.3)))) : ((-v_u) * (V(0.015) + (V(0.02) * v_r({V(3)})))));
                V v_ph = (((v_t * (V(1.3) + (v_r({V(4)}) * V(1.5)))) + v_r({V(5)})) % V(1));
                V v_s0 = ((v_st * (-V(1))) + ((v_ph * v_L) * V(0.6)));
                V v_s1 = (v_s0 + (v_L * (V(0.35) + (V(0.65) * (V(1) - v_ph)))));
                V v_a = (((V(0.35) + (V(0.35) * v_r({V(6)}))) * v_o) * (V(1) - (v_ph * V(0.5))));
                V v_c = (v_tight ? ((v_i % V(2)) ? ((v_vert ? v_bb[L"x1"_k] : v_bb[L"y1"_k]) + (v_span * (V(0.05) + (V(0.3) * v_f)))) : ((v_vert ? v_bb[L"x0"_k] : v_bb[L"y0"_k]) - (v_span * (V(0.05) + (V(0.3) * v_f))))) : (v_lerp({(v_vert ? v_bb[L"x0"_k] : v_bb[L"y0"_k]), (v_vert ? v_bb[L"x1"_k] : v_bb[L"y1"_k]), (V(0.08) + (V(0.84) * v_f))}) + (((v_r({V(7)}) - V(0.5)) * v_span) * V(0.04))));
                V v_e0 = (V(v_side < V(0)) ? (v_vert ? v_bb[L"y0"_k] : v_bb[L"x0"_k]) : (v_vert ? v_bb[L"y1"_k] : v_bb[L"x1"_k]));
                V v_p0 = (v_e0 + (v_side * v_s0));
                V v_p1 = (v_e0 + (v_side * v_s1));
                v_env.invoke(L"line"_k, {(v_vert ? list({list({v_c, v_p0}), list({v_c, v_p1})}) : list({list({v_p0, v_c}), list({v_p1, v_c})})), v_col, v_lw, v_a, V(false)});
            }
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"knWordTicks"_v, record({
        {L"name"_k, L"語カウンター"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"counter"_v},
        {L"layer"_k, L"front"_v},
        {L"subtle"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args69) mutable -> V {
            V v_env = args69[0];
            V v_bb0 = args69[1];
            V v_P = args69[2];
            V v_bb = v_getBB({v_env, v_bb0});
            V item70 = v_env;
            V v_W = item70[L"W"_k];
            V v_H = item70[L"H"_k];
            V v_sc = item70[L"sc"_k];
            V v_u = minimum({v_W, v_H});
            V v_o = (v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / V(0.35))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_o <= V(0.01))){
                return V{};
            }
            V v_ts = v_wordTimes({v_env});
            V v_n = v_ts[L"length"_k];
            V v_k = v_curIdx({v_ts, v_env[L"lt"_k]});
            V v_segW = (v_u * V(0.06));
            V v_segH = maximum({V(4), (v_u * V(0.011))});
            V v_g = (v_u * V(0.014));
            V v_tot = ((v_n * v_segW) + ((v_n - V(1)) * v_g));
            V v_below = V((v_bb[L"y1"_k] + (v_u * V(0.08))) < (v_H * V(0.93)));
            V v_y = (v_below ? (v_bb[L"y1"_k] + (v_u * V(0.06))) : (v_bb[L"y0"_k] - (v_u * V(0.06))));
            V v_cx = v_clamp({((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2)), ((v_tot / V(2)) + (v_W * V(0.06))), ((v_W * V(0.94)) - (v_tot / V(2)))});
            V v_x0 = (v_cx - (v_tot / V(2)));
            V v_acc = (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.6)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_x = (v_x0 + (v_i * (v_segW + v_g)));
                V v_on = V(v_i <= v_k);
                V v_f = (v_on ? v_E[L"outExpo"_k]({v_clamp({((v_env[L"lt"_k] - v_ts[v_i]) / V(0.18))})}) : V(0));
                v_env.invoke(L"rect"_k, {v_x, (v_y - (v_segH / V(2))), v_segW, v_segH, v_sc[L"sub"_k], (V(0.35) * v_o), V(false)});
                if(V(v_f > V(0))){
                    v_env.invoke(L"rect"_k, {v_x, ((v_y - (v_segH / V(2))) - (V(v_i == v_k) ? ((v_segH * V(0.6)) * (V(1) - v_f)) : V(0))), (v_segW * v_f), (v_segH * (V(v_i == v_k) ? (V(1) + (V(1.2) * (V(1) - v_f))) : V(1))), v_acc, v_o, V(false)});
                }
            }
            V v_fs = root[L"clamp"_k]({(v_u * V(0.028)), V(14), V(32)});
            V v_mono = ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ((string(maximum({V(1), (v_k + V(1))})).invoke(L"padStart"_k, {V(2), L"0"_v}) + L" / "_v) + string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v}))}, {L"font"_k, v_mono}, {L"size"_k, v_fs}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_x0 + v_tot) + (v_u * V(0.02)))}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_o}, {L"ghost"_k, V(false)}, {L"plain"_k, V(true)}})});
            return {};
        })}
    })});
}
}
