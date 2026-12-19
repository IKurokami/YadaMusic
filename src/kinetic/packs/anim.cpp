// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 05_anim
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_anim(V root){
    V v_bounce=deferred();
    V v_E = root[L"E"_k];
    (root.at(L"itemBands"_k) = formula([=](Arguments args1) mutable -> V {
        V v_env = args1[0];
        V v_it = args1[1];
        V v_n = args1[2];
        V v_dxFn = args1[3];
        V v_m = ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k]);
        V v_h = ((maximum({v_m[L"h"_k], v_it[L"size"_k]}) * V(1.25)) + V(20));
        V v_y0 = (v_it[L"y"_k] - (v_h / V(2)));
        V v_cuts = list({V(0)});
        for(V v_i = V(1); V(v_i < v_n); (v_i++)){
            verifyBudget();
            v_cuts.invoke(L"push"_k, {root[L"r"_k]({(v_it[L"seed"_k] | V(0)), v_n, v_i, V(3)})});
        }
        v_cuts.invoke(L"push"_k, {V(1)});
        v_cuts.invoke(L"sort"_k, {formula([&](Arguments args2) mutable -> V {
            V v_a = args2[0];
            V v_b = args2[1];
            return (v_a - v_b);
        })});
        V v_out = list({});
        for(V v_i = V(0); V(v_i < (v_cuts[L"length"_k] - V(1))); (v_i++)){
            verifyBudget();
            v_out.invoke(L"push"_k, {list({(v_y0 + (v_cuts[v_i] * v_h)), (v_y0 + (v_cuts[(v_i + V(1))] * v_h)), v_dxFn({v_i, (v_cuts[L"length"_k] - V(1))})})});
        }
        return v_out;
    }));
    (root.at(L"itemVBands"_k) = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        V v_it = args3[1];
        V v_n = args3[2];
        V v_dyFn = args3[3];
        V v_m = ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k]);
        V v_w = ((maximum({v_m[L"w"_k], v_it[L"size"_k]}) * V(1.1)) + V(20));
        V v_x0 = (V(v_it[L"align"_k] == L"left"_v) ? (v_it[L"x"_k] - V(10)) : (V(v_it[L"align"_k] == L"right"_v) ? ((v_it[L"x"_k] - v_w) + V(10)) : (v_it[L"x"_k] - (v_w / V(2)))));
        V v_out = list({});
        for(V v_i = V(0); V(v_i < v_n); (v_i++)){
            verifyBudget();
            v_out.invoke(L"push"_k, {list({(v_x0 + ((v_i * v_w) / v_n)), ((v_x0 + (((v_i + V(1)) * v_w) / v_n)) + V(0.5)), v_dyFn({v_i, v_n})})});
        }
        return v_out;
    }));
    (root.at(L"itemBox"_k) = formula([=](Arguments args4) mutable -> V {
        V v_it = args4[0];
        V v_m = ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k]);
        V v_x0 = (v_it[L"vertical"_k] ? (v_it[L"x"_k] - (v_m[L"w"_k] / V(2))) : (V(v_it[L"align"_k] == L"left"_v) ? v_it[L"x"_k] : (V(v_it[L"align"_k] == L"right"_v) ? (v_it[L"x"_k] - v_m[L"w"_k]) : (v_it[L"x"_k] - (v_m[L"w"_k] / V(2))))));
        V v_y0 = (([&](V t)->V{return bool(t) ? V(v_it[L"align"_k] == L"left"_v) : t;})(v_it[L"vertical"_k]) ? v_it[L"y"_k] : (v_it[L"y"_k] - (v_m[L"h"_k] / V(2))));
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, (v_x0 + v_m[L"w"_k])}, {L"y1"_k, (v_y0 + v_m[L"h"_k])}, {L"w"_k, v_m[L"w"_k]}, {L"h"_k, v_m[L"h"_k]}, {L"cx"_k, (v_x0 + (v_m[L"w"_k] / V(2)))}, {L"cy"_k, (v_y0 + (v_m[L"h"_k] / V(2)))}});
    }));
    (root.at(L"ENTER"_k) = record({{L"cut"_k, record({
        {L"name"_k, L"カット"_v},
        {L"apply"_k, formula([=](Arguments ) mutable -> V {
            return {};
        })}
    })}, {L"assemble"_k, record({
        {L"name"_k, L"分解→集合"_v},
        {L"pieces"_k, V(true)},
        {L"apply"_k, formula([=](Arguments args6) mutable -> V {
            V v_env = args6[0];
            V v_it = args6[1];
            V v_p = args6[2];
            V v_ctx = args6[3];
            V v_dur = v_ctx[L"inDur"_k];
            V v_lt = (v_env[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"delay"_k]));
            V v_spread = ((v_it[L"size"_k] * V(3.2)) * (V(0.6) + (v_env[L"fx"_k][L"motion"_k] * V(0.7))));
            V v_seed = (v_it[L"seed"_k] | V(0));
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args7) mutable -> V {
                V v_ci = args7[0];
                V v_pj = args7[1];
                V v_pc = args7[2];
                V v_ox = args7[3];
                V v_oy = args7[4];
                V v_d = ((root[L"r"_k]({v_seed, v_ci, v_pj, V(1)}) * v_dur) * V(0.45));
                V v_x = ((v_lt - v_d) / (v_dur * V(0.62)));
                if(V(v_x < V(0))){
                    return V(nullptr);
                }
                V v_e = v_E[L"outExpo"_k]({v_x});
                V v_k = (V(1) - v_e);
                if(V(v_k <= V(0.0005))){
                    return root[L"PID"_k];
                }
                V v_ang = (root[L"r"_k]({v_seed, v_ci, v_pj, V(2)}) * root[L"TAU"_k]);
                V v_dist = (v_spread * (V(0.35) + (V(0.65) * root[L"r"_k]({v_seed, v_ci, v_pj, V(3)}))));
                V v_sp = ((v_e - v_E[L"outExpo"_k]({(v_x - (V(1) / ((v_env[L"fps"_k] * v_dur) * V(0.62))))})) * v_dist);
                return root[L"PT"_k]({((V(std::cos((v_ang).number())) * v_dist) * v_k), ((V(std::sin((v_ang).number())) * v_dist) * v_k), ((root[L"rs"_k]({v_seed, v_ci, v_pj, V(4)}) * V(190)) * v_k), (V(1) + ((root[L"lerp"_k]({V(0.4), V(2.1), root[L"r"_k]({v_seed, v_ci, v_pj, V(5)})}) - V(1)) * v_k)), (V(1) + minimum({V(2), (v_sp * V(0.02))})), (v_ang / root[L"DEG"_k]), V(1)});
            })});
            return {};
        })}
    })}, {L"slice"_k, record({
        {L"name"_k, L"スライス"_v},
        {L"apply"_k, formula([=](Arguments args8) mutable -> V {
            V v_env = args8[0];
            V v_it = args8[1];
            V v_p = args8[2];
            V v_W = v_env[L"W"_k];
            (v_it.at(L"bands"_k) = root[L"itemBands"_k]({v_env, v_it, V(7), formula([=](Arguments args9) mutable -> V {
                V v_i = args9[0];
                return ((((V(1) - v_E[L"outExpo"_k]({((v_p * V(1.2)) - (V(0.05) * v_i))})) * ((v_i % V(2)) ? V(1) : (-V(1)))) * v_W) * V(0.9));
            })}));
            return {};
        })}
    })}, {L"type"_k, record({
        {L"name"_k, L"タイプ"_v},
        {L"cursor"_k, V(true)},
        {L"apply"_k, formula([=](Arguments args10) mutable -> V {
            V v_env = args10[0];
            V v_it = args10[1];
            V v_p = args10[2];
            V v_ctx = args10[3];
            V v_n = ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k])[L"lay"_k][L"N"_k];
            V v_k = V(std::floor(((v_p * (v_n + V(0.999)))).number()));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args11) mutable -> V {
                V v_i = args11[0];
                return (V(v_i >= v_k) ? record({{L"hide"_k, V(true)}}) : V(nullptr));
            })});
            (v_it.at(L"cursorAt"_k) = (V(v_p < V(1)) ? v_k : (-V(1))));
            return {};
        })}
    })}, {L"pop"_k, record({
        {L"name"_k, L"ポップ"_v},
        {L"apply"_k, formula([=](Arguments args12) mutable -> V {
            V v_env = args12[0];
            V v_it = args12[1];
            V v_p = args12[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args13) mutable -> V {
                V v_i = args13[0];
                V v_g = args13[1];
                V v_n = args13[2];
                V v_d = (V(v_n > V(1)) ? ((v_i / (v_n - V(1))) * V(0.45)) : V(0));
                V v_q = root[L"clamp"_k]({((v_p - v_d) / V(0.55))});
                if(V(v_q <= V(0))){
                    return record({{L"hide"_k, V(true)}});
                }
                return record({{L"s"_k, v_E[L"outBack"_k]({v_q, V(2.6)})}, {L"rot"_k, (((V(1) - v_E[L"outCubic"_k]({v_q})) * root[L"rs"_k]({v_seed, v_i, V(9)})) * V(28))}});
            })});
            return {};
        })}
    })}, {L"drop"_k, record({
        {L"name"_k, L"落下"_v},
        {L"apply"_k, formula([=](Arguments args14) mutable -> V {
            V v_env = args14[0];
            V v_it = args14[1];
            V v_p = args14[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args15) mutable -> V {
                V v_i = args15[0];
                V v_g = args15[1];
                V v_n = args15[2];
                V v_d = (V(v_n > V(1)) ? (root[L"r"_k]({v_seed, v_i, V(4)}) * V(0.5)) : V(0));
                V v_q = root[L"clamp"_k]({((v_p - v_d) / V(0.5))});
                if(V(v_q <= V(0))){
                    return record({{L"hide"_k, V(true)}});
                }
                V v_b = v_bounce({v_q});
                return record({{L"dy"_k, (((-(V(1) - v_b)) * v_size) * V(2.4))}, {L"sy"_k, (V(1) + ((V(1) - v_q) * V(0.5)))}, {L"sx"_k, (V(1) - ((V(1) - v_q) * V(0.2)))}});
            })});
            return {};
        })}
    })}, {L"stretch"_k, record({
        {L"name"_k, L"伸縮"_v},
        {L"apply"_k, formula([=](Arguments args16) mutable -> V {
            V v_env = args16[0];
            V v_it = args16[1];
            V v_p = args16[2];
            V v_e = v_E[L"outExpo"_k]({v_p});
            (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * root[L"lerp"_k]({V(4.2), V(1), v_e})));
            (v_it.at(L"streak"_k) = record({{L"n"_k, V(4)}, {L"dx"_k, ((v_it[L"size"_k] * V(0.55)) * (V(1) - v_e))}, {L"a"_k, (V(0.3) * (V(1) - v_e))}}));
            return {};
        })}
    })}, {L"wipe"_k, record({
        {L"name"_k, L"ワイプ"_v},
        {L"bar"_k, V(true)},
        {L"apply"_k, formula([=](Arguments args17) mutable -> V {
            V v_env = args17[0];
            V v_it = args17[1];
            V v_p = args17[2];
            V v_e = v_E[L"inOutExpo"_k]({v_p});
            V v_m = ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k]);
            V v_x0 = ((v_it[L"x"_k] - (v_m[L"w"_k] / V(2))) - (v_it[L"size"_k] * V(0.2)));
            V v_x1 = ((v_it[L"x"_k] + (v_m[L"w"_k] / V(2))) + (v_it[L"size"_k] * V(0.2)));
            V v_dir = (((v_it[L"seed"_k] | V(0)) % V(2)) ? V(1) : (-V(1)));
            V v_edge = (V(v_dir > V(0)) ? root[L"lerp"_k]({v_x0, v_x1, v_e}) : root[L"lerp"_k]({v_x1, v_x0, v_e}));
            (v_it.at(L"clip"_k) = (V(v_dir > V(0)) ? list({(v_x0 - V(4000)), v_edge}) : list({v_edge, (v_x1 + V(4000))})));
            (v_it.at(L"wipeBar"_k) = (V(v_p < V(1)) ? record({{L"x"_k, v_edge}, {L"h"_k, ((v_m[L"h"_k] * V(1.3)) + (v_it[L"size"_k] * V(0.2)))}}) : V(nullptr)));
            return {};
        })}
    })}, {L"blur"_k, record({
        {L"name"_k, L"ブラー"_v},
        {L"apply"_k, formula([=](Arguments args18) mutable -> V {
            V v_env = args18[0];
            V v_it = args18[1];
            V v_p = args18[2];
            V v_e = v_E[L"outCubic"_k]({v_p});
            (v_it.at(L"blur"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"blur"_k]) + ((V(1) - v_e) * V(26))));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * V(std::pow((v_e).number(), (V(0.7)).number()))));
            (v_it.at(L"size"_k) *= (V(1) + (V(0.18) * (V(1) - v_e))));
            (v_it.at(L"spacing"_k) = (V(1) - v_e));
            V v_tr = ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]);
            (v_it.at(L"track"_k) = (v_tr + ((V(1) - v_e) * V(0.5))));
            return {};
        })}
    })}, {L"spin"_k, record({
        {L"name"_k, L"回転"_v},
        {L"apply"_k, formula([=](Arguments args19) mutable -> V {
            V v_env = args19[0];
            V v_it = args19[1];
            V v_p = args19[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args20) mutable -> V {
                V v_i = args20[0];
                V v_g = args20[1];
                V v_n = args20[2];
                V v_d = (V(v_n > V(1)) ? ((v_i / (v_n - V(1))) * V(0.4)) : V(0));
                V v_q = root[L"clamp"_k]({((v_p - v_d) / V(0.6))});
                if(V(v_q <= V(0))){
                    return record({{L"hide"_k, V(true)}});
                }
                V v_e = v_E[L"outExpo"_k]({v_q});
                return record({{L"rot"_k, (((V(1) - v_e) * (V(root[L"r"_k]({v_seed, v_i}) > V(0.5)) ? V(1) : (-V(1)))) * V(200))}, {L"s"_k, root[L"lerp"_k]({V(0.15), V(1), v_e})}, {L"a"_k, minimum({V(1), (v_q * V(3))})}});
            })});
            return {};
        })}
    })}, {L"flicker"_k, record({
        {L"name"_k, L"点滅"_v},
        {L"apply"_k, formula([=](Arguments args21) mutable -> V {
            V v_env = args21[0];
            V v_it = args21[1];
            V v_p = args21[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args22) mutable -> V {
                V v_i = args22[0];
                return (V(v_p >= V(1)) ? V(nullptr) : (V(root[L"r"_k]({v_seed, v_step, v_i}) < (v_p * V(1.25))) ? V(nullptr) : record({{L"hide"_k, V(true)}})));
            })});
            return {};
        })}
    })}, {L"scramble"_k, record({
        {L"name"_k, L"スクランブル"_v},
        {L"apply"_k, formula([=](Arguments args23) mutable -> V {
            V v_env = args23[0];
            V v_it = args23[1];
            V v_p = args23[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args24) mutable -> V {
                V v_i = args24[0];
                V v_g = args24[1];
                V v_n = args24[2];
                V v_settle = (V(0.25) + (V(0.75) * (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : V(1))));
                if(V(v_p >= v_settle)){
                    return V(nullptr);
                }
                if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_seed, v_i, v_step, V(2)}) < V(0.5)) : t;})(V(v_p < (v_settle * V(0.25))))){
                    return record({{L"hide"_k, V(true)}});
                }
                V v_ch = root[L"pool"_k]({L"scramble"_v})[V(std::floor(((root[L"r"_k]({v_seed, v_i, v_step}) * root[L"pool"_k]({L"scramble"_v})[L"length"_k])).number()))];
                return record({{L"ch"_k, v_ch}, {L"a"_k, V(0.85)}});
            })});
            return {};
        })}
    })}, {L"zoom"_k, record({
        {L"name"_k, L"ズーム"_v},
        {L"apply"_k, formula([=](Arguments args25) mutable -> V {
            V v_env = args25[0];
            V v_it = args25[1];
            V v_p = args25[2];
            V v_e = v_E[L"outExpo"_k]({v_p});
            (v_it.at(L"size"_k) *= root[L"lerp"_k]({V(1.7), V(1), v_e}));
            (v_it.at(L"blur"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"blur"_k]) + ((V(1) - v_e) * V(14))));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * minimum({V(1), (v_p * V(4))})));
            return {};
        })}
    })}}));
    bindFormula(v_bounce, [=](Arguments args26) mutable -> V {
        V v_x = args26[0];
        V v_n1 = V(7.5625);
        V v_d1 = V(2.75);
        if(V(v_x < (V(1) / v_d1))){
            return ((v_n1 * v_x) * v_x);
        }
        if(V(v_x < (V(2) / v_d1))){
            return ([&]()->V{V before6766=([&]()->V{V before6766=(v_n1 * (v_x -= (V(1.5) / v_d1)));return before6766 * v_x;}());return before6766 + V(0.75);}());
        }
        if(V(v_x < (V(2.5) / v_d1))){
            return ([&]()->V{V before6827=([&]()->V{V before6827=(v_n1 * (v_x -= (V(2.25) / v_d1)));return before6827 * v_x;}());return before6827 + V(0.9375);}());
        }
        return ([&]()->V{V before6873=([&]()->V{V before6873=(v_n1 * (v_x -= (V(2.625) / v_d1)));return before6873 * v_x;}());return before6873 + V(0.984375);}());
    });
    (root.at(L"HOLD"_k) = record({{L"still"_k, record({
        {L"name"_k, L"静止"_v},
        {L"apply"_k, formula([=](Arguments ) mutable -> V {
            return {};
        })}
    })}, {L"jitter"_k, record({
        {L"name"_k, L"ジッター"_v},
        {L"apply"_k, formula([=](Arguments args28) mutable -> V {
            V v_env = args28[0];
            V v_it = args28[1];
            V v_amt = args28[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_a = (((v_it[L"size"_k] * V(0.025)) * v_amt) * v_env[L"fx"_k][L"motion"_k]);
            if(V(v_a < V(0.2))){
                return V{};
            }
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args29) mutable -> V {
                V v_i = args29[0];
                return record({{L"dx"_k, (root[L"rs"_k]({v_seed, v_step, v_i, V(1)}) * v_a)}, {L"dy"_k, (root[L"rs"_k]({v_seed, v_step, v_i, V(2)}) * v_a)}, {L"rot"_k, ((root[L"rs"_k]({v_seed, v_step, v_i, V(3)}) * V(4)) * v_amt)}});
            })});
            return {};
        })}
    })}, {L"drift"_k, record({
        {L"name"_k, L"ドリフト"_v},
        {L"apply"_k, formula([=](Arguments args30) mutable -> V {
            V v_env = args30[0];
            V v_it = args30[1];
            V v_amt = args30[2];
            V v_ctx = args30[3];
            V v_u = (v_env[L"lt"_k] / maximum({V(0.3), v_ctx[L"dur"_k]}));
            V v_dir = (((v_it[L"seed"_k] | V(0)) % V(2)) ? V(1) : (-V(1)));
            (v_it.at(L"x"_k) += ((((v_dir * (v_u - V(0.5))) * v_env[L"W"_k]) * V(0.035)) * v_env[L"fx"_k][L"motion"_k]));
            (v_it.at(L"size"_k) *= (V(1) + ((V(0.05) * v_u) * v_env[L"fx"_k][L"motion"_k])));
            return {};
        })}
    })}, {L"breathe"_k, record({
        {L"name"_k, L"呼吸"_v},
        {L"apply"_k, formula([=](Arguments args31) mutable -> V {
            V v_env = args31[0];
            V v_it = args31[1];
            V v_amt = args31[2];
            (v_it.at(L"size"_k) *= (V(1) + ((V(0.035) * V(std::sin((((v_env[L"lt"_k] * root[L"TAU"_k]) * V(0.9))).number()))) * v_amt)));
            (v_it.at(L"track"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) + ((V(0.03) * V(std::sin((((v_env[L"lt"_k] * root[L"TAU"_k]) * V(0.6))).number()))) * v_amt)));
            return {};
        })}
    })}, {L"wave"_k, record({
        {L"name"_k, L"ウェーブ"_v},
        {L"apply"_k, formula([=](Arguments args32) mutable -> V {
            V v_env = args32[0];
            V v_it = args32[1];
            V v_amt = args32[2];
            V v_size = v_it[L"size"_k];
            V v_t = v_env[L"lt"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args33) mutable -> V {
                V v_i = args33[0];
                return record({{L"dy"_k, (((V(std::sin((((v_t * V(7)) + (v_i * V(0.75)))).number())) * v_size) * V(0.07)) * v_amt)}, {L"rot"_k, ((V(std::cos((((v_t * V(7)) + (v_i * V(0.75)))).number())) * V(5)) * v_amt)}});
            })});
            return {};
        })}
    })}, {L"glitchtick"_k, record({
        {L"name"_k, L"グリッチ"_v},
        {L"apply"_k, formula([=](Arguments args34) mutable -> V {
            V v_env = args34[0];
            V v_it = args34[1];
            V v_amt = args34[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            if(V(root[L"r"_k]({v_seed, v_step, V(77)}) < (((V(0.22) * v_env[L"fx"_k][L"glitch"_k]) * v_amt) + V(0.02)))){
                (v_it.at(L"bands"_k) = root[L"itemBands"_k]({v_env, v_it, V(6), formula([=](Arguments args35) mutable -> V {
                    V v_i = args35[0];
                    return (V(root[L"r"_k]({v_seed, v_step, v_i, V(5)}) < V(0.6)) ? ((root[L"rs"_k]({v_seed, v_step, v_i, V(6)}) * v_it[L"size"_k]) * V(0.35)) : V(0));
                })}));
            }
            return {};
        })}
    })}}));
    (root.at(L"EXIT"_k) = record({{L"cut"_k, record({
        {L"name"_k, L"カット"_v},
        {L"apply"_k, formula([=](Arguments ) mutable -> V {
            return {};
        })}
    })}, {L"explode"_k, record({
        {L"name"_k, L"爆散"_v},
        {L"pieces"_k, V(true)},
        {L"shatter"_k, V(true)},
        {L"apply"_k, formula([=](Arguments args37) mutable -> V {
            V v_env = args37[0];
            V v_it = args37[1];
            V v_p = args37[2];
            V v_ctx = args37[3];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_dur = v_ctx[L"outDur"_k];
            V v_lt = (v_env[L"lt"_k] - (v_ctx[L"dur"_k] - v_ctx[L"outDur"_k]));
            V v_spread = ((maximum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.9)) * (V(0.5) + (v_env[L"fx"_k][L"motion"_k] * V(0.6))));
            (v_it.at(L"shatter"_k) = V(true));
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args38) mutable -> V {
                V v_ci = args38[0];
                V v_pj = args38[1];
                V v_pc = args38[2];
                V v_ox = args38[3];
                V v_oy = args38[4];
                V v_d = ((root[L"r"_k]({v_seed, v_ci, v_pj, V(11)}) * v_dur) * V(0.3));
                V v_x = ((v_lt - v_d) / (v_dur * V(0.7)));
                if(V(v_x <= V(0))){
                    return root[L"PID"_k];
                }
                if(V(v_x >= V(1))){
                    return V(nullptr);
                }
                V v_e = v_E[L"inCubic"_k]({v_x});
                V v_ang = (V(std::atan2(((v_oy + V(0.01))).number(), ((v_ox + V(0.01))).number())) + (root[L"rs"_k]({v_seed, v_ci, v_pj, V(12)}) * V(1.1)));
                V v_dist = (v_spread * (V(0.35) + (V(0.65) * root[L"r"_k]({v_seed, v_ci, v_pj, V(13)}))));
                V v_sp = ((v_e - v_E[L"inCubic"_k]({(v_x - (V(1) / ((v_env[L"fps"_k] * v_dur) * V(0.7))))})) * v_dist);
                return root[L"PT"_k]({((V(std::cos((v_ang).number())) * v_dist) * v_e), ((V(std::sin((v_ang).number())) * v_dist) * v_e), ((root[L"rs"_k]({v_seed, v_ci, v_pj, V(14)}) * V(260)) * v_e), (V(1) + ((root[L"rs"_k]({v_seed, v_ci, v_pj, V(15)}) * V(0.6)) * v_e)), (V(1) + minimum({V(2.4), (v_sp * V(0.012))})), (v_ang / root[L"DEG"_k]), (V(1) - ((v_x * v_x) * v_x))});
            })});
            return {};
        })}
    })}, {L"fall"_k, record({
        {L"name"_k, L"崩落"_v},
        {L"pieces"_k, V(true)},
        {L"shatter"_k, V(true)},
        {L"apply"_k, formula([=](Arguments args39) mutable -> V {
            V v_env = args39[0];
            V v_it = args39[1];
            V v_p = args39[2];
            V v_ctx = args39[3];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_lt = (v_env[L"lt"_k] - (v_ctx[L"dur"_k] - v_ctx[L"outDur"_k]));
            V v_g = (v_env[L"H"_k] * V(5.5));
            (v_it.at(L"shatter"_k) = V(true));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                return V(nullptr);
            })});
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args41) mutable -> V {
                V v_ci = args41[0];
                V v_pj = args41[1];
                V v_x = (v_lt - ((root[L"r"_k]({v_seed, v_ci, v_pj, V(21)}) * v_ctx[L"outDur"_k]) * V(0.4)));
                if(V(v_x <= V(0))){
                    V v_tr = (V(v_lt > (-V(0.25))) ? V(1) : V(0));
                    return (v_tr ? root[L"PT"_k]({((root[L"rs"_k]({v_seed, v_env[L"step"_k], v_ci, v_pj}) * v_it[L"size"_k]) * V(0.012)), V(0)}) : root[L"PID"_k]);
                }
                V v_v = (v_g * v_x);
                return root[L"PT"_k]({(((root[L"rs"_k]({v_seed, v_ci, v_pj, V(22)}) * v_env[L"W"_k]) * V(0.03)) * v_x), (((V(0.5) * v_g) * v_x) * v_x), ((root[L"rs"_k]({v_seed, v_ci, v_pj, V(23)}) * V(200)) * v_x), V(1), (V(1) + minimum({V(2.2), (v_v * V(0.0012))})), V(90), V(1)});
            })});
            return {};
        })}
    })}, {L"drift"_k, record({
        {L"name"_k, L"霧散"_v},
        {L"pieces"_k, V(true)},
        {L"shatter"_k, V(true)},
        {L"apply"_k, formula([=](Arguments args42) mutable -> V {
            V v_env = args42[0];
            V v_it = args42[1];
            V v_p = args42[2];
            V v_ctx = args42[3];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_dur = v_ctx[L"outDur"_k];
            V v_lt = (v_env[L"lt"_k] - (v_ctx[L"dur"_k] - v_ctx[L"outDur"_k]));
            V v_dist0 = (v_it[L"size"_k] * V(1.6));
            (v_it.at(L"shatter"_k) = V(true));
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args43) mutable -> V {
                V v_ci = args43[0];
                V v_pj = args43[1];
                V v_x = ((v_lt - ((root[L"r"_k]({v_seed, v_ci, v_pj, V(31)}) * v_dur) * V(0.3))) / (v_dur * V(0.7)));
                if(V(v_x <= V(0))){
                    return root[L"PID"_k];
                }
                if(V(v_x >= V(1))){
                    return V(nullptr);
                }
                V v_e = v_E[L"inQuad"_k]({v_x});
                V v_ang = (root[L"r"_k]({v_seed, v_ci, v_pj, V(32)}) * root[L"TAU"_k]);
                V v_dd = (v_dist0 * (V(0.3) + (V(0.7) * root[L"r"_k]({v_seed, v_ci, v_pj, V(33)}))));
                return root[L"PT"_k]({((V(std::cos((v_ang).number())) * v_dd) * v_e), (((V(std::sin((v_ang).number())) * v_dd) * v_e) - ((v_it[L"size"_k] * V(0.3)) * v_e)), ((root[L"rs"_k]({v_seed, v_ci, v_pj, V(34)}) * V(80)) * v_e), (V(1) - (V(0.35) * v_e)), (V(1) + (v_e * V(0.8))), (v_ang / root[L"DEG"_k]), (V(1) - (v_e * v_e))});
            })});
            return {};
        })}
    })}, {L"slice"_k, record({
        {L"name"_k, L"スライス退場"_v},
        {L"apply"_k, formula([=](Arguments args44) mutable -> V {
            V v_env = args44[0];
            V v_it = args44[1];
            V v_p = args44[2];
            V v_e = v_E[L"inExpo"_k]({v_p});
            (v_it.at(L"bands"_k) = root[L"itemBands"_k]({v_env, v_it, V(7), formula([=](Arguments args45) mutable -> V {
                V v_i = args45[0];
                return ((((v_e * ((v_i % V(2)) ? (-V(1)) : V(1))) * v_env[L"W"_k]) * V(1.1)) * (V(0.6) + (V(0.4) * root[L"r"_k]({(v_it[L"seed"_k] | V(0)), v_i, V(41)}))));
            })}));
            return {};
        })}
    })}, {L"wipe"_k, record({
        {L"name"_k, L"ワイプ退場"_v},
        {L"bar"_k, V(true)},
        {L"apply"_k, formula([=](Arguments args46) mutable -> V {
            V v_env = args46[0];
            V v_it = args46[1];
            V v_p = args46[2];
            V v_e = v_E[L"inOutExpo"_k]({v_p});
            V v_m = ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k]);
            V v_x0 = ((v_it[L"x"_k] - (v_m[L"w"_k] / V(2))) - (v_it[L"size"_k] * V(0.2)));
            V v_x1 = ((v_it[L"x"_k] + (v_m[L"w"_k] / V(2))) + (v_it[L"size"_k] * V(0.2)));
            V v_edge = root[L"lerp"_k]({v_x0, v_x1, v_e});
            (v_it.at(L"clip"_k) = list({v_edge, (v_x1 + V(4000))}));
            (v_it.at(L"wipeBar"_k) = (([&](V t)->V{return bool(t) ? V(v_p < V(1)) : t;})(V(v_p > V(0))) ? record({{L"x"_k, v_edge}, {L"h"_k, ((v_m[L"h"_k] * V(1.3)) + (v_it[L"size"_k] * V(0.2)))}}) : V(nullptr)));
            return {};
        })}
    })}, {L"shrink"_k, record({
        {L"name"_k, L"収縮"_v},
        {L"apply"_k, formula([=](Arguments args47) mutable -> V {
            V v_env = args47[0];
            V v_it = args47[1];
            V v_p = args47[2];
            V v_e = v_E[L"inCubic"_k]({v_p});
            (v_it.at(L"size"_k) *= (V(1) - (v_e * V(0.96))));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - (v_e * v_e))));
            (v_it.at(L"track"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) - (v_e * V(0.2))));
            return {};
        })}
    })}, {L"blur"_k, record({
        {L"name"_k, L"ブラー退場"_v},
        {L"apply"_k, formula([=](Arguments args48) mutable -> V {
            V v_env = args48[0];
            V v_it = args48[1];
            V v_p = args48[2];
            V v_e = v_E[L"inQuad"_k]({v_p});
            (v_it.at(L"blur"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"blur"_k]) + (v_e * V(30))));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - v_e)));
            (v_it.at(L"size"_k) *= (V(1) + (v_e * V(0.2))));
            return {};
        })}
    })}, {L"stretch"_k, record({
        {L"name"_k, L"伸縮退場"_v},
        {L"apply"_k, formula([=](Arguments args49) mutable -> V {
            V v_env = args49[0];
            V v_it = args49[1];
            V v_p = args49[2];
            V v_e = v_E[L"inExpo"_k]({v_p});
            (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * root[L"lerp"_k]({V(1), V(6), v_e})));
            (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * root[L"lerp"_k]({V(1), V(0.6), v_e})));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.7), V(1), v_p}))));
            (v_it.at(L"streak"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, (((-v_it[L"size"_k]) * V(0.8)) * v_e)}, {L"a"_k, (V(0.25) * v_e)}}));
            return {};
        })}
    })}, {L"scatter"_k, record({
        {L"name"_k, L"飛散"_v},
        {L"apply"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_it = args50[1];
            V v_p = args50[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_W = v_env[L"W"_k];
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args51) mutable -> V {
                V v_i = args51[0];
                V v_g = args51[1];
                V v_n = args51[2];
                V v_d = (root[L"r"_k]({v_seed, v_i, V(51)}) * V(0.35));
                V v_q = root[L"clamp"_k]({((v_p - v_d) / V(0.65))});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                V v_e = v_E[L"inCubic"_k]({v_q});
                V v_ang = (root[L"r"_k]({v_seed, v_i, V(52)}) * root[L"TAU"_k]);
                return record({{L"dx"_k, (((V(std::cos((v_ang).number())) * v_W) * V(0.7)) * v_e)}, {L"dy"_k, (((V(std::sin((v_ang).number())) * v_W) * V(0.45)) * v_e)}, {L"rot"_k, ((root[L"rs"_k]({v_seed, v_i, V(53)}) * V(540)) * v_e)}, {L"s"_k, (V(1) + (v_e * V(0.8)))}, {L"a"_k, (V(1) - (v_q * v_q))}});
            })});
            return {};
        })}
    })}, {L"glitch"_k, record({
        {L"name"_k, L"グリッチ退場"_v},
        {L"apply"_k, formula([=](Arguments args52) mutable -> V {
            V v_env = args52[0];
            V v_it = args52[1];
            V v_p = args52[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_amp = (v_it[L"size"_k] * (V(0.3) + (v_p * V(2.2))));
            (v_it.at(L"bands"_k) = root[L"itemBands"_k]({v_env, v_it, V(9), formula([=](Arguments args53) mutable -> V {
                V v_i = args53[0];
                return (V(root[L"r"_k]({v_seed, v_step, v_i, V(61)}) < V(0.75)) ? (root[L"rs"_k]({v_seed, v_step, v_i, V(62)}) * v_amp) : V(0));
            })}));
            if(V(v_p > V(0.55))){
                (v_it.at(L"alpha"_k) = ((([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(root[L"r"_k]({v_seed, v_step, V(63)}) < V(0.5)) ? V(0.15) : V(1))) * (V(1) - root[L"smooth"_k]({V(0.8), V(1), v_p}))));
            }
            return {};
        })}
    })}}));
    (root.at(L"combineChar"_k) = formula([=](Arguments args54) mutable -> V {
        V v_fns = args54[0];
        if(V(!v_fns[L"length"_k])){
            return V(nullptr);
        }
        if(V(v_fns[L"length"_k] == V(1))){
            return v_fns[V(0)];
        }
        return formula([=](Arguments args55) mutable -> V {
            V v_i = args55[0];
            V v_g = args55[1];
            V v_n = args55[2];
            V v_o = V(nullptr);
            V sourceentry56 = v_fns;
            for(V entry56 : sourceentry56.each()){
                verifyBudget();
                V v_f = entry56;
                V v_r = v_f({v_i, v_g, v_n});
                if(V(!v_r)){
                    continue;
                }
                if(v_r[L"hide"_k]){
                    return v_r;
                }
                if(V(!v_o)){
                    (v_o = record({{L"dx"_k, V(0)}, {L"dy"_k, V(0)}, {L"rot"_k, V(0)}, {L"s"_k, V(1)}, {L"a"_k, V(1)}}));
                }
                (v_o.at(L"dx"_k) += ([&](V t)->V{return bool(t) ? t : V(0);})(v_r[L"dx"_k]));
                (v_o.at(L"dy"_k) += ([&](V t)->V{return bool(t) ? t : V(0);})(v_r[L"dy"_k]));
                (v_o.at(L"rot"_k) += ([&](V t)->V{return bool(t) ? t : V(0);})(v_r[L"rot"_k]));
                if(V((v_r[L"s"_k]).present())){
                    (v_o.at(L"s"_k) *= v_r[L"s"_k]);
                }
                if(V((v_r[L"a"_k]).present())){
                    (v_o.at(L"a"_k) *= v_r[L"a"_k]);
                }
                if(v_r[L"sx"_k]){
                    (v_o.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_o[L"sx"_k]) * v_r[L"sx"_k]));
                }
                if(v_r[L"sy"_k]){
                    (v_o.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_o[L"sy"_k]) * v_r[L"sy"_k]));
                }
                if(v_r[L"ch"_k]){
                    (v_o.at(L"ch"_k) = v_r[L"ch"_k]);
                }
                if(v_r[L"color"_k]){
                    (v_o.at(L"color"_k) = v_r[L"color"_k]);
                }
                if(v_r[L"skew"_k]){
                    (v_o.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"skew"_k]) + v_r[L"skew"_k]));
                }
                if(v_r[L"blur"_k]){
                    (v_o.at(L"blur"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"blur"_k]) + v_r[L"blur"_k]));
                }
                if(v_r[L"outline"_k]){
                    (v_o.at(L"outline"_k) = V(true));
                }
                if(v_r[L"clipX"_k]){
                    (v_o.at(L"clipX"_k) = (v_o[L"clipX"_k] ? list({maximum({v_o[L"clipX"_k][V(0)], v_r[L"clipX"_k][V(0)]}), minimum({v_o[L"clipX"_k][V(1)], v_r[L"clipX"_k][V(1)]})}) : v_r[L"clipX"_k]));
                }
                if(v_r[L"clipY"_k]){
                    (v_o.at(L"clipY"_k) = (v_o[L"clipY"_k] ? list({maximum({v_o[L"clipY"_k][V(0)], v_r[L"clipY"_k][V(0)]}), minimum({v_o[L"clipY"_k][V(1)], v_r[L"clipY"_k][V(1)]})}) : v_r[L"clipY"_k]));
                }
            }
            return v_o;
        });
    }));
    (root.at(L"combinePiece"_k) = formula([=](Arguments args57) mutable -> V {
        V v_fns = args57[0];
        if(V(!v_fns[L"length"_k])){
            return V(nullptr);
        }
        if(V(v_fns[L"length"_k] == V(1))){
            return v_fns[V(0)];
        }
        return formula([=](Arguments args58) mutable -> V {
            V v_ci = args58[0];
            V v_pj = args58[1];
            V v_pc = args58[2];
            V v_ox = args58[3];
            V v_oy = args58[4];
            V v_g = args58[5];
            V v_o = V(nullptr);
            V sourceentry59 = v_fns;
            for(V entry59 : sourceentry59.each()){
                verifyBudget();
                V v_f = entry59;
                V v_r = v_f({v_ci, v_pj, v_pc, v_ox, v_oy, v_g});
                if(V(v_r == V(nullptr))){
                    return V(nullptr);
                }
                if(V(v_r == root[L"PID"_k])){
                    continue;
                }
                if(V(!v_o)){
                    (v_o = root[L"PT"_k]({}));
                }
                (v_o.at(L"dx"_k) += v_r[L"dx"_k]);
                (v_o.at(L"dy"_k) += v_r[L"dy"_k]);
                (v_o.at(L"rot"_k) += v_r[L"rot"_k]);
                (v_o.at(L"s"_k) *= v_r[L"s"_k]);
                (v_o.at(L"a"_k) *= v_r[L"a"_k]);
                if(V(v_r[L"st"_k] > v_o[L"st"_k])){
                    (v_o.at(L"st"_k) = v_r[L"st"_k]);
                    (v_o.at(L"sdir"_k) = v_r[L"sdir"_k]);
                }
            }
            return ([&](V t)->V{return bool(t) ? t : root[L"PID"_k];})(v_o);
        });
    }));
}
}
