// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_camtr
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_camtr(V root){
    V v_E = root[L"E"_k];
    V v_P = L"x2camtr"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_k = args1[1];
        V v_d = args1[2];
        return root[L"register"_k]({v_g, v_k, v_d, v_P});
    });
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_wrap = formula([=](Arguments args2) mutable -> V {
        V v_x = args2[0];
        V v_m = args2[1];
        return (((v_x % v_m) + v_m) % v_m);
    });
    V v_ioc = v_E[L"inOutCubic"_k];
    V v_KM = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return v_clamp({(([&](V t)->V{return t.present() ? t : V(0.7);})(v_env[L"fx"_k][L"motion"_k]) * V(1.25)), V(0), V(1.25)});
    });
    V v_K1 = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return minimum({V(1), v_KM({v_env})});
    });
    V v_cuOf = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return v_clamp({(v_env[L"lt"_k] / maximum({V(0.3), v_env[L"cut"_k][L"dur"_k]}))});
    });
    V v_lagOf = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        return maximum({V(0), (([&](V t)->V{return t.present() ? t : v_env[L"lt"_k];})(v_env[L"ltb"_k]) - v_env[L"lt"_k])});
    });
    V v_seedOf = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        return (v_env[L"cut"_k][L"seed"_k] | V(0));
    });
    V v_beat2 = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        V v_per = args8[1];
        if(([&](V t)->V{return bool(t) ? V(v_env[L"beat"_k][L"len"_k] > V(0.15)) : t;})(v_env[L"beat"_k])){
            V v_s = (v_env[L"beat"_k][L"since"_k] - v_lagOf({v_env}));
            V v_i = (v_env[L"beat"_k][L"index"_k] | V(0));
            if(V(v_s < V(0))){
                (v_s += v_env[L"beat"_k][L"len"_k]);
                (v_i -= V(1));
            }
            return record({{L"ph"_k, v_clamp({(((((v_i % V(2)) + V(2)) % V(2)) + (v_s / v_env[L"beat"_k][L"len"_k])) / V(2))})}, {L"T"_k, (v_env[L"beat"_k][L"len"_k] * V(2))}});
        }
        return record({{L"ph"_k, (v_wrap({v_env[L"lt"_k], v_per}) / v_per)}, {L"T"_k, v_per}});
    });
    v_reg({L"cam"_v, L"xqArcSweep"_v, record({
        {L"name"_k, L"弧を描く"_v},
        {L"en"_k, L"Arc Sweep"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"driftDiag"_v},
        {L"plan"_k, formula([=](Arguments args9) mutable -> V {
            V v_rng = args9[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"v"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.02), V(0.026)})}});
        })},
        {L"get"_k, formula([=](Arguments args10) mutable -> V {
            V v_env = args10[0];
            V v_Q = args10[1];
            V v_K = v_KM({v_env});
            V v_u = v_cuOf({v_env});
            V v_e = ((((v_u * V(0.5)) + (v_E[L"inOutSine"_k]({v_u}) * V(0.5))) * V(2)) - V(1));
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]);
            V v_v = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"v"_k]);
            return record({{L"x"_k, ((((v_d * v_e) * v_env[L"W"_k]) * ([&](V t)->V{return bool(t) ? t : V(0.023);})(v_Q[L"a"_k])) * v_K)}, {L"y"_k, (((((-v_v) * v_env[L"H"_k]) * V(0.026)) * v_K) * ((V(1) - (v_e * v_e)) - V(0.45)))}, {L"rot"_k, ((((v_d * v_v) * v_e) * V(1.5)) * v_K)}, {L"s"_k, V(1.03)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqWindUp"_v, record({
        {L"name"_k, L"溜めて寄る"_v},
        {L"en"_k, L"Wind-Up Dolly"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"dollyIn"_v},
        {L"plan"_k, formula([=](Arguments args11) mutable -> V {
            V v_rng = args11[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.055), V(0.075)})}, {L"b"_k, v_rng.invoke(L"range"_k, {V(0.018), V(0.026)})}});
        })},
        {L"get"_k, formula([=](Arguments args12) mutable -> V {
            V v_env = args12[0];
            V v_Q = args12[1];
            V v_K = v_KM({v_env});
            V v_dur = v_env[L"cut"_k][L"dur"_k];
            V v_t1 = minimum({V(0.45), (v_dur * V(0.25))});
            V v_t2 = maximum({V(0.3), (v_dur * V(0.5))});
            V v_back = v_E[L"inOutSine"_k]({v_clamp({(v_env[L"lt"_k] / v_t1)})});
            V v_push = v_ioc({v_clamp({((v_env[L"lt"_k] - v_t1) / v_t2)})});
            V v_b = (([&](V t)->V{return bool(t) ? t : V(0.022);})(v_Q[L"b"_k]) * v_K);
            V v_a = (([&](V t)->V{return bool(t) ? t : V(0.065);})(v_Q[L"a"_k]) * v_K);
            return record({{L"s"_k, (((V(1) - (v_b * v_back)) + ((v_b + v_a) * v_push)) + ((V(0.006) * v_K) * v_cuOf({v_env})))}, {L"y"_k, ((((-v_env[L"H"_k]) * V(0.006)) * v_K) * v_push)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqFocusHunt"_v, record({
        {L"name"_k, L"ピント迷い"_v},
        {L"en"_k, L"Focus Hunt"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"focusIn"_v},
        {L"plan"_k, formula([=](Arguments args13) mutable -> V {
            V v_rng = args13[0];
            return record({{L"d"_k, v_rng.invoke(L"range"_k, {V(0.75), V(1)})}, {L"b"_k, v_rng.invoke(L"range"_k, {V(8), V(12)})}});
        })},
        {L"get"_k, formula([=](Arguments args14) mutable -> V {
            V v_env = args14[0];
            V v_Q = args14[1];
            V v_q = v_clamp({(v_env[L"lt"_k] / minimum({([&](V t)->V{return bool(t) ? t : V(0.9);})(v_Q[L"d"_k]), maximum({V(0.4), (v_env[L"cut"_k][L"dur"_k] * V(0.6))})}))});
            if(V(v_q >= V(1))){
                return record({{L"s"_k, (V(1) + ((V(0.01) * v_KM({v_env})) * v_cuOf({v_env})))}});
            }
            V v_c = V(std::cos((((v_q * V(3.141592653589793)) * V(1.5))).number()));
            V v_dk = V(std::pow(((V(1) - v_q)).number(), (V(1.2)).number()));
            return record({{L"blur"_k, (((([&](V t)->V{return bool(t) ? t : V(10);})(v_Q[L"b"_k]) * v_K1({v_env})) * V(std::abs((v_c).number()))) * v_dk)}, {L"s"_k, ((V(1) + (((V(0.02) * v_KM({v_env})) * v_c) * v_dk)) + ((V(0.01) * v_KM({v_env})) * v_cuOf({v_env})))}});
        })}
    })});
    v_reg({L"cam"_v, L"xqBeatBreath"_v, record({
        {L"name"_k, L"拍で呼吸"_v},
        {L"en"_k, L"Beat Breath"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"beatPunch"_v},
        {L"plan"_k, formula([=](Arguments args15) mutable -> V {
            V v_rng = args15[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.03), V(0.042)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(1.5), V(1.9)})}});
        })},
        {L"get"_k, formula([=](Arguments args16) mutable -> V {
            V v_env = args16[0];
            V v_Q = args16[1];
            V v_K = v_KM({v_env});
            V v_b = v_beat2({v_env, ([&](V t)->V{return bool(t) ? t : V(1.7);})(v_Q[L"per"_k])});
            V v_w = (V(0.5) - (V(0.5) * V(std::cos(((v_b[L"ph"_k] * v_TAU)).number()))));
            return record({{L"s"_k, (V(1.012) + ((([&](V t)->V{return bool(t) ? t : V(0.036);})(v_Q[L"a"_k]) * v_K) * v_w))}, {L"y"_k, ((((-v_env[L"H"_k]) * V(0.004)) * v_K) * v_w)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqWalkCam"_v, record({
        {L"name"_k, L"歩き撮り"_v},
        {L"en"_k, L"Walking Cam"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"handheld"_v},
        {L"plan"_k, formula([=](Arguments args17) mutable -> V {
            V v_rng = args17[0];
            return record({{L"f"_k, v_rng.invoke(L"range"_k, {V(1.5), V(1.9)})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"get"_k, formula([=](Arguments args18) mutable -> V {
            V v_env = args18[0];
            V v_Q = args18[1];
            V v_K = v_KM({v_env});
            V v_ph = ((v_env[L"lt"_k] * ([&](V t)->V{return bool(t) ? t : V(1.7);})(v_Q[L"f"_k])) * V(3.141592653589793));
            V v_sd = v_seedOf({v_env});
            V v_sg = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"side"_k]);
            return record({{L"x"_k, (((((v_sg * V(std::sin((v_ph).number()))) * v_env[L"W"_k]) * V(0.006)) * v_K) + (((root[L"noise1"_k]({(v_env[L"lt"_k] * V(0.7)), (v_sd + V(3))}) * v_env[L"W"_k]) * V(0.003)) * v_K))}, {L"y"_k, ((((V(0.5) - V(std::abs((V(std::sin((v_ph).number()))).number()))) * v_env[L"H"_k]) * V(0.011)) * v_K)}, {L"rot"_k, (((v_sg * V(std::sin(((v_ph + V(0.6))).number()))) * V(0.45)) * v_K)}, {L"s"_k, V(1.02)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqTripodNudge"_v, record({
        {L"name"_k, L"三脚の直し"_v},
        {L"en"_k, L"Tripod Nudge"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"snapPan"_v},
        {L"plan"_k, formula([=](Arguments args19) mutable -> V {
            V v_rng = args19[0];
            return record({{L"per"_k, v_rng.invoke(L"range"_k, {V(0.85), V(1.25)})}, {L"s0"_k, v_rng.invoke(L"int"_k, {V(0), V(99)})}});
        })},
        {L"get"_k, formula([=](Arguments args20) mutable -> V {
            V v_env = args20[0];
            V v_Q = args20[1];
            V v_K = v_KM({v_env});
            V v_per = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"per"_k]);
            V v_sd = (v_seedOf({v_env}) + (v_Q[L"s0"_k] | V(0)));
            V v_kz = maximum({V(1), V(std::floor((((v_env[L"cut"_k][L"dur"_k] - V(0.35)) / v_per)).number()))});
            V v_k = V(std::floor(((v_env[L"lt"_k] / v_per)).number()));
            V v_e = v_ioc({v_clamp({((v_env[L"lt"_k] - (v_k * v_per)) / V(0.3))})});
            V v_pos = formula([=](Arguments args21) mutable -> V {
                V v_i = args21[0];
                V v_c = args21[1];
                return (([&](V t)->V{return bool(t) ? t : V(v_i >= v_kz);})(V(v_i < V(0))) ? V(0) : (root[L"rs"_k]({v_sd, v_i, v_c}) / (V(1) + (V(0.5) * v_i))));
            });
            V v_x0 = (V(v_k > V(0)) ? v_pos({(v_k - V(1)), V(1)}) : v_pos({V(0), V(1)}));
            V v_y0 = (V(v_k > V(0)) ? v_pos({(v_k - V(1)), V(2)}) : v_pos({V(0), V(2)}));
            return record({{L"x"_k, (((v_lerp({v_x0, v_pos({v_k, V(1)}), v_e}) * v_env[L"W"_k]) * V(0.016)) * v_K)}, {L"y"_k, (((v_lerp({v_y0, v_pos({v_k, V(2)}), v_e}) * v_env[L"H"_k]) * V(0.013)) * v_K)}, {L"s"_k, V(1.02)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqLongLens"_v, record({
        {L"name"_k, L"望遠の震え"_v},
        {L"en"_k, L"Long Lens"_v},
        {L"tags"_k, list({L"emotional"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"handheld"_v},
        {L"plan"_k, formula([=](Arguments args22) mutable -> V {
            V v_rng = args22[0];
            return record({{L"f"_k, v_rng.invoke(L"range"_k, {V(0.9), V(1.2)})}});
        })},
        {L"get"_k, formula([=](Arguments args23) mutable -> V {
            V v_env = args23[0];
            V v_Q = args23[1];
            V v_K = v_KM({v_env});
            V v_t = (v_env[L"lt"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"f"_k]));
            V v_sd = (v_seedOf({v_env}) + V(21));
            return record({{L"x"_k, ((((((root[L"noise1"_k]({(v_t * V(11)), v_sd}) * V(0.6)) + (root[L"noise1"_k]({(v_t * V(17)), (v_sd + V(1))}) * V(0.4))) * v_env[L"W"_k]) * V(0.0026)) * v_K) + (((root[L"noise1"_k]({(v_t * V(0.35)), (v_sd + V(2))}) * v_env[L"W"_k]) * V(0.009)) * v_K))}, {L"y"_k, (((((root[L"noise1"_k]({(v_t * V(12)), (v_sd + V(3))}) * V(0.6)) + (root[L"noise1"_k]({(v_t * V(19)), (v_sd + V(4))}) * V(0.4))) * v_env[L"H"_k]) * V(0.0032)) * v_K)}, {L"s"_k, (V(1.045) + (V(0.006) * V(std::sin(((v_t * V(0.9))).number()))))}});
        })}
    })});
    v_reg({L"cam"_v, L"xqStopMotion"_v, record({
        {L"name"_k, L"コマ撮り寄り"_v},
        {L"en"_k, L"Stop-Motion Push"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"stepZoom"_v},
        {L"plan"_k, formula([=](Arguments args24) mutable -> V {
            V v_rng = args24[0];
            return record({{L"fps"_k, v_rng.invoke(L"pick"_k, {list({V(5), V(6), V(8)})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.065), V(0.085)})}});
        })},
        {L"get"_k, formula([=](Arguments args25) mutable -> V {
            V v_env = args25[0];
            V v_Q = args25[1];
            V v_K = v_KM({v_env});
            V v_fps = ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"fps"_k]);
            V v_f = V(std::floor((((v_env[L"lt"_k] * v_fps) + V(0.000001))).number()));
            V v_u = v_clamp({((v_f / v_fps) / maximum({V(0.3), v_env[L"cut"_k][L"dur"_k]}))});
            V v_sd = v_seedOf({v_env});
            return record({{L"s"_k, (V(1) + ((([&](V t)->V{return bool(t) ? t : V(0.075);})(v_Q[L"a"_k]) * v_K) * v_u))}, {L"x"_k, (((root[L"rs"_k]({v_sd, v_f, V(1)}) * v_env[L"W"_k]) * V(0.0022)) * v_K)}, {L"y"_k, (((root[L"rs"_k]({v_sd, v_f, V(2)}) * v_env[L"H"_k]) * V(0.0022)) * v_K)}, {L"rot"_k, ((root[L"rs"_k]({v_sd, v_f, V(3)}) * V(0.22)) * v_K)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqWhipSpring"_v, record({
        {L"name"_k, L"小ホイップ"_v},
        {L"en"_k, L"Spring Whip"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"strong"_k, V(true)},
        {L"ae"_k, L"whipIn"_v},
        {L"plan"_k, formula([=](Arguments args26) mutable -> V {
            V v_rng = args26[0];
            return record({{L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(180), V(25), V(155), (-V(25)), (-V(155)), V(90), (-V(90))})})}, {L"f"_k, v_rng.invoke(L"range"_k, {V(17), V(21)})}});
        })},
        {L"get"_k, formula([=](Arguments args27) mutable -> V {
            V v_env = args27[0];
            V v_Q = args27[1];
            V v_K = v_K1({v_env});
            V v_t = v_env[L"lt"_k];
            V v_d = V(std::exp((((-v_t) * V(7))).number()));
            if(V(v_d < V(0.004))){
                return record();
            }
            V v_w = (v_d * V(std::cos(((v_t * ([&](V t)->V{return bool(t) ? t : V(19);})(v_Q[L"f"_k]))).number())));
            V v_a = (([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"ang"_k]) * v_DEG);
            V v_cx = V(std::cos((v_a).number()));
            V v_cy = V(std::sin((v_a).number()));
            return record({{L"x"_k, ((((v_cx * v_env[L"W"_k]) * V(0.045)) * v_K) * v_w)}, {L"y"_k, ((((v_cy * v_env[L"H"_k]) * V(0.04)) * v_K) * v_w)}, {L"skx"_k, (((v_cx * V(3.5)) * v_K) * v_w)}, {L"rot"_k, (((v_cy * V(1.2)) * v_K) * v_w)}, {L"s"_k, (V(1) + ((V(0.02) * v_K) * v_d))}, {L"blur"_k, ((V(10) * v_K) * V(std::exp((((-v_t) * V(16))).number())))}});
        })}
    })});
    v_reg({L"cam"_v, L"xqLevelOut"_v, record({
        {L"name"_k, L"水平出し"_v},
        {L"en"_k, L"Level Out"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"dutch"_v},
        {L"plan"_k, formula([=](Arguments args28) mutable -> V {
            V v_rng = args28[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(3), V(4)})}});
        })},
        {L"get"_k, formula([=](Arguments args29) mutable -> V {
            V v_env = args29[0];
            V v_Q = args29[1];
            V v_K = v_KM({v_env});
            V v_q = (v_env[L"lt"_k] / v_clamp({(v_env[L"cut"_k][L"dur"_k] * V(0.5)), V(0.5), V(1.4)}));
            V v_r = (V(std::exp((((-v_q) * V(3.2))).number())) * V(std::cos(((v_q * V(4.4))).number())));
            return record({{L"rot"_k, v_clamp({(((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]) * ([&](V t)->V{return bool(t) ? t : V(3.5);})(v_Q[L"a"_k])) * v_K) * v_r), (-V(5)), V(5)})}, {L"s"_k, (V(1.035) - (V(0.012) * v_clamp({v_q})))}});
        })}
    })});
    v_reg({L"cam"_v, L"xqSquashRelax"_v, record({
        {L"name"_k, L"つぶれ戻り"_v},
        {L"en"_k, L"Squash Relax"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"jelly"_v},
        {L"plan"_k, formula([=](Arguments args30) mutable -> V {
            V v_rng = args30[0];
            return record({{L"ax"_k, v_rng.invoke(L"pick"_k, {list({L"x"_v, L"y"_v, L"y"_v})})}, {L"sg"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.07), V(0.095)})}});
        })},
        {L"get"_k, formula([=](Arguments args31) mutable -> V {
            V v_env = args31[0];
            V v_Q = args31[1];
            V v_K = v_K1({v_env});
            V v_r = (V(1) - v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / v_clamp({(v_env[L"cut"_k][L"dur"_k] * V(0.6)), V(0.5), V(1.6)}))})}));
            V v_a = (((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"sg"_k]) * ([&](V t)->V{return bool(t) ? t : V(0.08);})(v_Q[L"a"_k])) * v_K) * v_r);
            return (V(v_Q[L"ax"_k] == L"x"_v) ? record({{L"sx"_k, (V(1) + v_a)}, {L"sy"_k, (V(1) - (v_a * V(0.35)))}, {L"s"_k, V(1.005)}}) : record({{L"sy"_k, (V(1) + v_a)}, {L"sx"_k, (V(1) - (v_a * V(0.35)))}, {L"s"_k, V(1.005)}}));
        })}
    })});
    v_reg({L"cam"_v, L"xqDriftTurn"_v, record({
        {L"name"_k, L"折り返し"_v},
        {L"en"_k, L"Turnaround Drift"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"driftDiag"_v},
        {L"plan"_k, formula([=](Arguments args32) mutable -> V {
            V v_rng = args32[0];
            return record({{L"dx"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"dy"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.024), V(0.03)})}});
        })},
        {L"get"_k, formula([=](Arguments args33) mutable -> V {
            V v_env = args33[0];
            V v_Q = args33[1];
            V v_K = v_KM({v_env});
            V v_u = v_cuOf({v_env});
            return record({{L"x"_k, ((((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dx"_k]) * v_env[L"W"_k]) * ([&](V t)->V{return bool(t) ? t : V(0.027);})(v_Q[L"a"_k])) * v_K) * (V(std::sin(((V(3.141592653589793) * v_u)).number())) - V(0.55)))}, {L"y"_k, ((((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dy"_k]) * v_env[L"H"_k]) * V(0.014)) * v_K) * ((v_u * V(2)) - V(1)))}, {L"s"_k, V(1.025)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqCraneUp"_v, record({
        {L"name"_k, L"クレーン"_v},
        {L"en"_k, L"Crane Up"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"tiltDown"_v},
        {L"plan"_k, formula([=](Arguments args34) mutable -> V {
            V v_rng = args34[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"up"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"get"_k, formula([=](Arguments args35) mutable -> V {
            V v_env = args35[0];
            V v_Q = args35[1];
            V v_K = v_KM({v_env});
            V v_r = (V(1) - v_E[L"outCubic"_k]({v_cuOf({v_env})}));
            V v_v = (V(v_Q[L"up"_k] == V(false)) ? (-V(1)) : V(1));
            return record({{L"y"_k, ((((v_v * v_env[L"H"_k]) * V(0.036)) * v_K) * (v_r - V(0.2)))}, {L"s"_k, (V(1.01) + ((V(0.055) * v_K) * v_r))}, {L"sy"_k, (V(1) - ((V(0.035) * v_K) * v_r))}, {L"rot"_k, (((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]) * V(1.1)) * v_K) * v_r)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqTruckAround"_v, record({
        {L"name"_k, L"回り込み"_v},
        {L"en"_k, L"Truck Around"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"orbitDrift"_v},
        {L"plan"_k, formula([=](Arguments args36) mutable -> V {
            V v_rng = args36[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(0.045), V(0.06)})}});
        })},
        {L"get"_k, formula([=](Arguments args37) mutable -> V {
            V v_env = args37[0];
            V v_Q = args37[1];
            V v_K = v_KM({v_env});
            V v_u = v_cuOf({v_env});
            V v_k = ((((v_u * V(0.5)) + (v_E[L"inOutSine"_k]({v_u}) * V(0.5))) * V(2)) - V(1));
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]);
            return record({{L"sx"_k, (V(1) - (((([&](V t)->V{return bool(t) ? t : V(0.05);})(v_Q[L"a"_k]) * v_K) * v_k) * v_k))}, {L"x"_k, ((((v_d * v_env[L"W"_k]) * V(0.022)) * v_K) * v_k)}, {L"skx"_k, (((v_d * V(1.3)) * v_K) * v_k)}, {L"s"_k, V(1.03)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqHeartbeat"_v, record({
        {L"name"_k, L"鼓動"_v},
        {L"en"_k, L"Heartbeat"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"beatPunch"_v},
        {L"plan"_k, formula([=](Arguments args38) mutable -> V {
            V v_rng = args38[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.024), V(0.032)})}, {L"per"_k, v_rng.invoke(L"range"_k, {V(1), V(1.25)})}});
        })},
        {L"get"_k, formula([=](Arguments args39) mutable -> V {
            V v_env = args39[0];
            V v_Q = args39[1];
            V v_K = v_KM({v_env});
            V v_b = v_beat2({v_env, ([&](V t)->V{return bool(t) ? t : V(1.1);})(v_Q[L"per"_k])});
            V v_tt = (v_b[L"ph"_k] * v_b[L"T"_k]);
            V v_d2 = minimum({V(0.3), (v_b[L"T"_k] * V(0.27))});
            V v_k = (V(std::exp((((-v_tt) * V(10))).number())) + (V(v_tt > v_d2) ? (V(0.65) * V(std::exp((((-(v_tt - v_d2)) * V(10))).number()))) : V(0)));
            return record({{L"s"_k, (V(1.01) + ((([&](V t)->V{return bool(t) ? t : V(0.028);})(v_Q[L"a"_k]) * v_K) * v_k))}, {L"sy"_k, (V(1) + ((V(0.006) * v_K) * v_k))}});
        })}
    })});
    v_reg({L"cam"_v, L"xqLeafFall"_v, record({
        {L"name"_k, L"舞い降り"_v},
        {L"en"_k, L"Leaf Fall"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"pendulumSway"_v},
        {L"plan"_k, formula([=](Arguments args40) mutable -> V {
            V v_rng = args40[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"n"_k, v_rng.invoke(L"range"_k, {V(1.2), V(1.7)})}});
        })},
        {L"get"_k, formula([=](Arguments args41) mutable -> V {
            V v_env = args41[0];
            V v_Q = args41[1];
            V v_K = v_K1({v_env});
            V v_q = v_clamp({(v_env[L"lt"_k] / v_clamp({(v_env[L"cut"_k][L"dur"_k] * V(0.65)), V(0.6), V(1.9)}))});
            V v_r = (V(1) - v_E[L"outCubic"_k]({v_q}));
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]);
            V v_ph = ((v_q * v_TAU) * ([&](V t)->V{return bool(t) ? t : V(1.5);})(v_Q[L"n"_k]));
            return record({{L"y"_k, ((((-v_env[L"H"_k]) * V(0.042)) * v_K) * v_r)}, {L"x"_k, (((((v_d * v_env[L"W"_k]) * V(0.03)) * v_K) * v_r) * V(std::sin((v_ph).number())))}, {L"rot"_k, ((((v_d * V(2.6)) * v_K) * v_r) * V(std::cos((v_ph).number())))}, {L"s"_k, V(1.01)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqLoudZoom"_v, record({
        {L"name"_k, L"音量で寄る"_v},
        {L"en"_k, L"Loudness Zoom"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"beatPunch"_v},
        {L"plan"_k, formula([=](Arguments args42) mutable -> V {
            V v_rng = args42[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.04), V(0.055)})}});
        })},
        {L"get"_k, formula([=](Arguments args43) mutable -> V {
            V v_env = args43[0];
            V v_Q = args43[1];
            V v_K = v_KM({v_env});
            V v_en = (V(!(v_env[L"energy"_k]).present()) ? (V(0.5) + ((V(0.5) * V(std::sin(((v_env[L"lt"_k] * V(2.1))).number()))) * V(std::sin((((v_env[L"lt"_k] * V(0.7)) + V(1))).number())))) : v_clamp({v_env[L"energy"_k]}));
            return record({{L"s"_k, (V(1.005) + ((([&](V t)->V{return bool(t) ? t : V(0.047);})(v_Q[L"a"_k]) * v_K) * v_en))}, {L"y"_k, ((((-v_env[L"H"_k]) * V(0.004)) * v_K) * v_en)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqPushPull"_v, record({
        {L"name"_k, L"寄って引く"_v},
        {L"en"_k, L"Push Pull"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"dollyIn"_v},
        {L"plan"_k, formula([=](Arguments args44) mutable -> V {
            V v_rng = args44[0];
            return record({{L"a"_k, v_rng.invoke(L"range"_k, {V(0.065), V(0.085)})}, {L"at"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.58)})}});
        })},
        {L"get"_k, formula([=](Arguments args45) mutable -> V {
            V v_env = args45[0];
            V v_Q = args45[1];
            V v_K = v_KM({v_env});
            V v_u = v_cuOf({v_env});
            V v_at = ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"at"_k]);
            V v_v = (V(v_u < v_at) ? ((v_u / v_at) * V(0.5)) : (V(0.5) + (((v_u - v_at) / (V(1) - v_at)) * V(0.5))));
            V v_b = (V(0.5) - (V(0.5) * V(std::cos(((v_TAU * v_v)).number()))));
            return record({{L"s"_k, (V(1) + ((([&](V t)->V{return bool(t) ? t : V(0.075);})(v_Q[L"a"_k]) * v_K) * v_b))}, {L"y"_k, ((((-v_env[L"H"_k]) * V(0.006)) * v_K) * v_b)}});
        })}
    })});
    v_reg({L"cam"_v, L"xqFindFrame"_v, record({
        {L"name"_k, L"構図を探す"_v},
        {L"en"_k, L"Find Framing"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"spiralIn"_v},
        {L"plan"_k, formula([=](Arguments args46) mutable -> V {
            V v_rng = args46[0];
            return record({{L"cx"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"cy"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1)), V(0)})})}});
        })},
        {L"get"_k, formula([=](Arguments args47) mutable -> V {
            V v_env = args47[0];
            V v_Q = args47[1];
            V v_K = v_K1({v_env});
            V v_T = v_clamp({(v_env[L"cut"_k][L"dur"_k] * V(0.45)), V(0.45), V(1.1)});
            V v_r = (V(1) - v_E[L"outBack"_k]({v_clamp({((v_env[L"lt"_k] - (v_T * V(0.15))) / (v_T * V(0.85)))}), V(1.15)}));
            return record({{L"x"_k, ((((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"cx"_k]) * v_env[L"W"_k]) * V(0.028)) * v_K) * v_r)}, {L"y"_k, ((((([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"cy"_k]) * v_env[L"H"_k]) * V(0.03)) * v_K) * v_r)}, {L"s"_k, (V(1) + ((V(0.06) * v_K) * maximum({(-V(0.15)), v_r})))}});
        })}
    })});
    v_reg({L"cam"_v, L"xqTickRoll"_v, record({
        {L"name"_k, L"秒針ロール"_v},
        {L"en"_k, L"Tick Roll"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"roll"_v},
        {L"plan"_k, formula([=](Arguments args48) mutable -> V {
            V v_rng = args48[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"n"_k, v_rng.invoke(L"int"_k, {V(4), V(6)})}, {L"a"_k, v_rng.invoke(L"range"_k, {V(2), V(2.8)})}});
        })},
        {L"get"_k, formula([=](Arguments args49) mutable -> V {
            V v_env = args49[0];
            V v_Q = args49[1];
            V v_K = v_KM({v_env});
            V v_dur = maximum({V(0.3), v_env[L"cut"_k][L"dur"_k]});
            V v_n = maximum({V(2), minimum({([&](V t)->V{return bool(t) ? t : V(5);})(v_Q[L"n"_k]), V(std::floor(((v_dur / V(0.3))).number()))})});
            V v_per = (v_dur / v_n);
            V v_k = minimum({(v_n - V(1)), V(std::floor(((v_env[L"lt"_k] / v_per)).number()))});
            V v_A = ((([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]) * ([&](V t)->V{return bool(t) ? t : V(2.4);})(v_Q[L"a"_k])) * v_K);
            V v_pos = formula([=](Arguments args50) mutable -> V {
                V v_i = args50[0];
                return ((-v_A) + (((V(2) * v_A) * v_i) / (v_n - V(1))));
            });
            V v_e = v_E[L"outBack"_k]({v_clamp({((v_env[L"lt"_k] - (v_k * v_per)) / V(0.14))}), V(2.2)});
            return record({{L"rot"_k, (V(v_k > V(0)) ? v_lerp({v_pos({(v_k - V(1))}), v_pos({v_k}), v_e}) : v_pos({V(0)}))}, {L"s"_k, V(1.03)}});
        })}
    })});
    V v_bell = formula([=](Arguments args51) mutable -> V {
        V v_k = args51[0];
        return V(std::sin(((V(3.141592653589793) * v_clamp({v_k}))).number()));
    });
    V v_minD = formula([=](Arguments args52) mutable -> V {
        V v_I = args52[0];
        return minimum({v_I[L"cw"_k], v_I[L"ch"_k]});
    });
    V v_lwOf = formula([=](Arguments args53) mutable -> V {
        V v_I = args53[0];
        V v_k = fallback(args53[1], V(0.006));
        return maximum({V(2), (v_minD({v_I}) * v_k)});
    });
    V v_prevBg = formula([=](Arguments args54) mutable -> V {
        V v_I = args54[0];
        return ([&](V t)->V{return bool(t) ? t : v_I[L"sc"_k];})(v_I[L"scPrev"_k])[L"bg"_k];
    });
    V v_tAcc = formula([=](Arguments args55) mutable -> V {
        V v_I = args55[0];
        V v_second = args55[1];
        V v_sc = v_I[L"sc"_k];
        V v_pb = v_prevBg({v_I});
        V v_list = (v_second ? list({v_sc[L"accent2"_k], v_sc[L"accent"_k], v_sc[L"fg"_k]}) : list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}));
        V sourceentry56 = v_list;
        for(V entry56 : sourceentry56.each()){
            verifyBudget();
            V v_c = entry56;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_pb}) >= V(1.4)) : t;})(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.8)) : t;})(v_c))){
                return v_c;
            }
        }
        return v_sc[L"fg"_k];
    });
    V v_part = formula([=](Arguments args57) mutable -> V {
        V v_ctx = args57[0];
        V v_C = args57[1];
        V v_x = args57[2];
        V v_y = args57[3];
        V v_w = args57[4];
        V v_h = args57[5];
        V v_dx = fallback(args57[6], V(0));
        V v_dy = fallback(args57[7], V(0));
        V v_x0 = maximum({V(0), V(std::floor((v_x).number()))});
        V v_y0 = maximum({V(0), V(std::floor((v_y).number()))});
        V v_x1 = minimum({v_C[L"width"_k], V(std::ceil(((v_x + v_w)).number()))});
        V v_y1 = minimum({v_C[L"height"_k], V(std::ceil(((v_y + v_h)).number()))});
        if(([&](V t)->V{return bool(t) ? t : V((v_y1 - v_y0) < V(1));})(V((v_x1 - v_x0) < V(1)))){
            return V{};
        }
        v_ctx.invoke(L"drawImage"_k, {v_C, v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0), (v_x0 + v_dx), (v_y0 + v_dy), (v_x1 - v_x0), (v_y1 - v_y0)});
        return {};
    });
    V v_scaled = formula([=](Arguments args58) mutable -> V {
        V v_ctx = args58[0];
        V v_C = args58[1];
        V v_cw = args58[2];
        V v_ch = args58[3];
        V v_s = args58[4];
        V v_cx = fallback(args58[5], (v_cw / V(2)));
        V v_cy = fallback(args58[6], (v_ch / V(2)));
        return v_ctx.invoke(L"drawImage"_k, {v_C, (v_cx - (v_cx * v_s)), (v_cy - (v_cy * v_s)), (v_cw * v_s), (v_ch * v_s)});
    });
    V v_dim = formula([=](Arguments args59) mutable -> V {
        V v_ctx = args59[0];
        V v_I = args59[1];
        V v_a = args59[2];
        if(V(v_a > V(0.003))){
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_I[L"cw"_k], v_I[L"ch"_k]});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
        }
        return {};
    });
    V v_halfPlane = formula([=](Arguments args60) mutable -> V {
        V v_ctx = args60[0];
        V v_qx = args60[1];
        V v_qy = args60[2];
        V v_nx = args60[3];
        V v_ny = args60[4];
        V v_sign = args60[5];
        V v_L = args60[6];
        V v_tx = (-v_ny);
        V v_ty = v_nx;
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"moveTo"_k, {(v_qx + (v_tx * v_L)), (v_qy + (v_ty * v_L))});
        v_ctx.invoke(L"lineTo"_k, {(v_qx - (v_tx * v_L)), (v_qy - (v_ty * v_L))});
        v_ctx.invoke(L"lineTo"_k, {((v_qx - (v_tx * v_L)) + ((v_nx * v_sign) * v_L)), ((v_qy - (v_ty * v_L)) + ((v_ny * v_sign) * v_L))});
        v_ctx.invoke(L"lineTo"_k, {((v_qx + (v_tx * v_L)) + ((v_nx * v_sign) * v_L)), ((v_qy + (v_ty * v_L)) + ((v_ny * v_sign) * v_L))});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    V v_trReg = formula([=](Arguments args61) mutable -> V {
        V v_k = args61[0];
        V v_d = args61[1];
        return v_reg({L"trans"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args62) mutable -> V {
                V v_ctx = args62[0];
                V v_A = args62[1];
                V v_B = args62[2];
                V v_p = args62[3];
                V v_I = args62[4];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup63{[&](){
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
    v_trReg({L"xqBladeRun"_v, record({
        {L"name"_k, L"斜め刃走り"_v},
        {L"en"_k, L"Blade Run"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.42)},
        {L"ae"_k, L"diagonalWipe"_v},
        {L"plan"_k, formula([=](Arguments args64) mutable -> V {
            V v_rng = args64[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(5), V(8)})}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({(-V(32)), (-V(24)), V(24), V(32), V(58), (-V(58))})})}, {L"mid"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"draw"_k, formula([=](Arguments args65) mutable -> V {
            V v_ctx = args65[0];
            V v_A = args65[1];
            V v_B = args65[2];
            V v_p = args65[3];
            V v_I = args65[4];
            V v_Q = args65[5];
            V item66 = v_I;
            V v_cw = item66[L"cw"_k];
            V v_ch = item66[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(6);})(v_Q[L"n"_k]);
            V v_R = (V(std::hypot((v_cw).number(), (v_ch).number())) + V(4));
            V v_hb = (v_R / v_n);
            V v_lw = v_lwOf({v_I, V(0.005)});
            V v_tips = list({});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_cw / V(2)), (v_ch / V(2))});
            v_ctx.invoke(L"rotate"_k, {(([&](V t)->V{return bool(t) ? t : V(30);})(v_Q[L"ang"_k]) * v_DEG)});
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_o = (v_Q[L"mid"_k] ? (V(std::abs(((v_i - ((v_n - V(1)) / V(2)))).number())) / maximum({V(1), ((v_n - V(1)) / V(2))})) : (v_i / maximum({V(1), (v_n - V(1))})));
                V v_t = v_ioc({v_clamp({((v_p * V(1.5)) - (v_o * V(0.5)))})});
                V v_len = (v_R * v_t);
                V v_y0 = (((-v_R) / V(2)) + (v_i * v_hb));
                if(V(v_t <= V(0))){
                    continue;
                }
                if((v_i % V(2))){
                    v_ctx.invoke(L"rect"_k, {((v_R / V(2)) - v_len), (v_y0 - V(0.6)), v_len, (v_hb + V(1.2))});
                    v_tips.invoke(L"push"_k, {list({(((v_R / V(2)) - v_len) - v_lw), v_y0, v_t})});
                }else{
                    v_ctx.invoke(L"rect"_k, {((-v_R) / V(2)), (v_y0 - V(0.6)), v_len, (v_hb + V(1.2))});
                    v_tips.invoke(L"push"_k, {list({(((-v_R) / V(2)) + v_len), v_y0, v_t})});
                }
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"clip"_k);
            v_ctx.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
            V sourceentry67 = v_tips;
            for(V entry67 : sourceentry67.each()){
                verifyBudget();
                V item68 = entry67;
                V v_x = item68[0u];
                V v_y = item68[1u];
                V v_t = item68[2u];
                if(V(v_t >= V(1))){
                    continue;
                }
                (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), ((V(1) - v_t) * V(3))}));
                v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_lw, v_hb});
            }
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
    v_trReg({L"xqPropeller"_v, record({
        {L"name"_k, L"プロペラ"_v},
        {L"en"_k, L"Propeller Wipe"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.45)},
        {L"ae"_k, L"clockWipe"_v},
        {L"plan"_k, formula([=](Arguments args69) mutable -> V {
            V v_rng = args69[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(3), V(5)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"a0"_k, v_rng.invoke(L"range"_k, {V(0), V(360)})}, {L"x"_k, (V(0.5) + v_rng.invoke(L"range"_k, {(-V(0.08)), V(0.08)}))}, {L"y"_k, (V(0.5) + v_rng.invoke(L"range"_k, {(-V(0.06)), V(0.06)}))}});
        })},
        {L"draw"_k, formula([=](Arguments args70) mutable -> V {
            V v_ctx = args70[0];
            V v_A = args70[1];
            V v_B = args70[2];
            V v_p = args70[3];
            V v_I = args70[4];
            V v_Q = args70[5];
            V item71 = v_I;
            V v_cw = item71[L"cw"_k];
            V v_ch = item71[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(4);})(v_Q[L"n"_k]);
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]);
            V v_cx = (v_cw * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"x"_k]));
            V v_cy = (v_ch * ([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"y"_k]));
            V v_e = v_ioc({v_p});
            V v_R = (V(std::hypot((maximum({v_cx, (v_cw - v_cx)})).number(), (maximum({v_cy, (v_ch - v_cy)})).number())) + V(4));
            V v_sw = (((v_e * v_TAU) / v_n) + V(0.004));
            V v_base = ((([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"a0"_k]) * v_DEG) + ((v_d * v_e) * V(0.9)));
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_a = (v_base + ((v_i * v_TAU) / v_n));
                v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_R, (V(v_d > V(0)) ? v_a : (v_a - v_sw)), (V(v_d > V(0)) ? (v_a + v_sw) : v_a)});
                v_ctx.invoke(L"closePath"_k);
            }
            v_ctx.invoke(L"clip"_k);
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            (v_ctx.at(L"globalAlpha"_k) = V(std::pow((v_bell({v_p})).number(), (V(0.5)).number())));
            (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I}));
            (v_ctx.at(L"lineWidth"_k) = v_lwOf({v_I, V(0.005)}));
            (v_ctx.at(L"lineCap"_k) = L"round"_v);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_a = ((v_base + ((v_i * v_TAU) / v_n)) + (v_d * v_sw));
                v_ctx.invoke(L"moveTo"_k, {v_cx, v_cy});
                v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a).number())) * v_R)), (v_cy + (V(std::sin((v_a).number())) * v_R))});
            }
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_trReg({L"xqPolyIris"_v, record({
        {L"name"_k, L"多角アイリス"_v},
        {L"en"_k, L"Polygon Iris"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.42)},
        {L"ae"_k, L"irisOpen"_v},
        {L"plan"_k, formula([=](Arguments args72) mutable -> V {
            V v_rng = args72[0];
            return record({{L"n"_k, v_rng.invoke(L"pick"_k, {list({V(3), V(4), V(4), V(6)})})}, {L"spin"_k, ([&]()->V{V before18731=v_rng.invoke(L"range"_k, {V(50), V(110)});return before18731 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"a0"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(45), V(90), V(30)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args73) mutable -> V {
            V v_ctx = args73[0];
            V v_A = args73[1];
            V v_B = args73[2];
            V v_p = args73[3];
            V v_I = args73[4];
            V v_Q = args73[5];
            V item74 = v_I;
            V v_cw = item74[L"cw"_k];
            V v_ch = item74[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(4);})(v_Q[L"n"_k]);
            V v_e = (V(v_n == V(3)) ? ((v_E[L"inCubic"_k]({v_p}) * V(0.5)) + (v_ioc({v_p}) * V(0.5))) : v_ioc({v_p}));
            V v_cx = (v_cw / V(2));
            V v_cy = (v_ch / V(2));
            V v_r = ((((V(std::hypot((v_cw).number(), (v_ch).number())) / V(2)) + V(4)) / V(std::cos(((V(3.141592653589793) / v_n)).number()))) * v_e);
            V v_rot = ((([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"a0"_k]) + (([&](V t)->V{return bool(t) ? t : V(80);})(v_Q[L"spin"_k]) * (V(1) - v_e))) * v_DEG);
            V v_poly = formula([=](Arguments args75) mutable -> V {
                V v_rr = args75[0];
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    V v_a = (v_rot + ((v_i * v_TAU) / v_n));
                    if(v_i){
                        v_ctx.invoke(L"lineTo"_k, {(v_cx + (V(std::cos((v_a).number())) * v_rr)), (v_cy + (V(std::sin((v_a).number())) * v_rr))});
                    }else{
                        v_ctx.invoke(L"moveTo"_k, {(v_cx + (V(std::cos((v_a).number())) * v_rr)), (v_cy + (V(std::sin((v_a).number())) * v_rr))});
                    }
                }
                v_ctx.invoke(L"closePath"_k);
                return {};
            });
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            if(V(v_r < V(0.5))){
                return V{};
            }
            v_ctx.invoke(L"save"_k);
            v_poly({v_r});
            v_ctx.invoke(L"clip"_k);
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            V v_a = V(std::pow((v_bell({v_p})).number(), (V(0.6)).number()));
            V v_lw = v_lwOf({v_I, V(0.008)});
            (v_ctx.at(L"lineJoin"_k) = L"miter"_v);
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I}));
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            v_poly({v_r});
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.55)));
            (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I, V(true)}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_lw * V(0.4))}));
            v_poly({((v_r * V(1.12)) + (v_lw * V(3)))});
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_trReg({L"xqRingRipple"_v, record({
        {L"name"_k, L"同心リング"_v},
        {L"en"_k, L"Ring Ripple"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.45)},
        {L"ae"_k, L"irisOpen"_v},
        {L"plan"_k, formula([=](Arguments args76) mutable -> V {
            V v_rng = args76[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(4), V(7)})}, {L"x"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.2), V(0.8)})})}, {L"y"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.3), V(0.75)})})}, {L"inw"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}});
        })},
        {L"draw"_k, formula([=](Arguments args77) mutable -> V {
            V v_ctx = args77[0];
            V v_A = args77[1];
            V v_B = args77[2];
            V v_p = args77[3];
            V v_I = args77[4];
            V v_Q = args77[5];
            V item78 = v_I;
            V v_cw = item78[L"cw"_k];
            V v_ch = item78[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(5);})(v_Q[L"n"_k]);
            V v_cx = (v_cw * ([&](V t)->V{return t.present() ? t : V(0.5);})(v_Q[L"x"_k]));
            V v_cy = (v_ch * ([&](V t)->V{return t.present() ? t : V(0.5);})(v_Q[L"y"_k]));
            V v_R = (V(std::hypot((maximum({v_cx, (v_cw - v_cx)})).number(), (maximum({v_cy, (v_ch - v_cy)})).number())) + V(4));
            V v_bw = (v_R / v_n);
            V v_edges = list({});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                V v_o = ((v_Q[L"inw"_k] ? ((v_n - V(1)) - v_j) : v_j) / maximum({V(1), (v_n - V(1))}));
                V v_t = v_ioc({v_clamp({((v_p * V(1.6)) - (v_o * V(0.6)))})});
                if(V(v_t <= V(0))){
                    continue;
                }
                V v_r0 = maximum({V(0), ((v_j * v_bw) - V(0.8))});
                V v_r1 = ((v_j * v_bw) + (v_bw * v_t));
                v_ctx.invoke(L"moveTo"_k, {(v_cx + v_r1), v_cy});
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r1, V(0), v_TAU});
                if(V(v_r0 > V(0))){
                    v_ctx.invoke(L"moveTo"_k, {(v_cx + v_r0), v_cy});
                    v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r0, V(0), v_TAU, V(true)});
                }
                if(V(v_t < V(1))){
                    v_edges.invoke(L"push"_k, {list({v_r1, v_t})});
                }
            }
            v_ctx.invoke(L"clip"_k);
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I}));
            (v_ctx.at(L"lineWidth"_k) = v_lwOf({v_I, V(0.004)}));
            V sourceentry79 = v_edges;
            for(V entry79 : sourceentry79.each()){
                verifyBudget();
                V item80 = entry79;
                V v_r = item80[0u];
                V v_t = item80[1u];
                (v_ctx.at(L"globalAlpha"_k) = (minimum({V(1), ((V(1) - v_t) * V(2.5))}) * minimum({V(1), (v_t * V(6))})));
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), v_TAU});
                v_ctx.invoke(L"stroke"_k);
            }
            return {};
        })}
    })});
    v_trReg({L"xqLouverTurn"_v, record({
        {L"name"_k, L"ルーバー"_v},
        {L"en"_k, L"Louver Turn"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.42)},
        {L"ae"_k, L"blinds"_v},
        {L"plan"_k, formula([=](Arguments args81) mutable -> V {
            V v_rng = args81[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(7), V(12)})}, {L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.4)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"draw"_k, formula([=](Arguments args82) mutable -> V {
            V v_ctx = args82[0];
            V v_A = args82[1];
            V v_B = args82[2];
            V v_p = args82[3];
            V v_I = args82[4];
            V v_Q = args82[5];
            V item83 = v_I;
            V v_cw = item83[L"cw"_k];
            V v_ch = item83[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(9);})(v_Q[L"n"_k]);
            V v_L = (v_Q[L"vert"_k] ? v_cw : v_ch);
            V v_lw = maximum({V(1), v_lwOf({v_I, V(0.0025)})});
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            v_dim({v_ctx, v_I, (V(0.35) * (V(1) - v_ioc({v_p})))});
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_t = v_ioc({v_clamp({((v_p - (((v_Q[L"rev"_k] ? ((v_n - V(1)) - v_i) : v_i) / v_n) * V(0.4))) / V(0.6))})});
                V v_f = V(std::cos((((v_t * V(3.141592653589793)) / V(2))).number()));
                if(V(v_f <= V(0.004))){
                    continue;
                }
                V v_a0 = round(((v_i * v_L) / v_n));
                V v_a1 = round((((v_i + V(1)) * v_L) / v_n));
                V v_h = ((v_a1 - v_a0) * v_f);
                V v_m = (((v_a0 + v_a1) / V(2)) - (v_h / V(2)));
                if(v_Q[L"vert"_k]){
                    v_ctx.invoke(L"drawImage"_k, {v_A, v_a0, V(0), (v_a1 - v_a0), v_ch, v_m, V(0), v_h, v_ch});
                }else{
                    v_ctx.invoke(L"drawImage"_k, {v_A, V(0), v_a0, v_cw, (v_a1 - v_a0), V(0), v_m, v_cw, v_h});
                }
                if(V(v_t > V(0))){
                    (v_ctx.at(L"globalAlpha"_k) = (V(0.55) * v_t));
                    (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
                    if(v_Q[L"vert"_k]){
                        v_ctx.invoke(L"fillRect"_k, {v_m, V(0), v_h, v_ch});
                    }else{
                        v_ctx.invoke(L"fillRect"_k, {V(0), v_m, v_cw, v_h});
                    }
                    (v_ctx.at(L"globalAlpha"_k) = (minimum({V(1), (v_t * V(4))}) * v_f));
                    (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
                    if(v_Q[L"vert"_k]){
                        v_ctx.invoke(L"fillRect"_k, {v_m, V(0), v_lw, v_ch});
                    }else{
                        v_ctx.invoke(L"fillRect"_k, {V(0), v_m, v_cw, v_lw});
                    }
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                }
            }
            return {};
        })}
    })});
    v_trReg({L"xqHalftone"_v, record({
        {L"name"_k, L"網点ワイプ"_v},
        {L"en"_k, L"Halftone Wipe"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.48)},
        {L"ae"_k, L"checker"_v},
        {L"plan"_k, formula([=](Arguments args84) mutable -> V {
            V v_rng = args84[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(6), V(9)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({L"L"_v, L"R"_v, L"U"_v, L"D"_v, L"C"_v, L"X"_v})})}});
        })},
        {L"draw"_k, formula([=](Arguments args85) mutable -> V {
            V v_ctx = args85[0];
            V v_A = args85[1];
            V v_B = args85[2];
            V v_p = args85[3];
            V v_I = args85[4];
            V v_Q = args85[5];
            V item86 = v_I;
            V v_cw = item86[L"cw"_k];
            V v_ch = item86[L"ch"_k];
            V v_cell = (v_minD({v_I}) / ([&](V t)->V{return bool(t) ? t : V(7);})(v_Q[L"n"_k]));
            V v_cols = (V(std::ceil(((v_cw / v_cell)).number())) + V(1));
            V v_rows = (V(std::ceil(((v_ch / (v_cell * V(0.866)))).number())) + V(1));
            V v_d = ([&](V t)->V{return bool(t) ? t : L"L"_v;})(v_Q[L"dir"_k]);
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            V v_full = V(true);
            for(V v_j = V(0); V(v_j < v_rows); (v_j++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_x = (((v_i + ((v_j % V(2)) ? V(0.5) : V(0))) * v_cell) - (v_cell * V(0.25)));
                    V v_y = ((v_j * v_cell) * V(0.866));
                    V v_fx = v_clamp({(v_x / v_cw)});
                    V v_fy = v_clamp({(v_y / v_ch)});
                    V v_o = (V(v_d == L"R"_v) ? v_fx : (V(v_d == L"L"_v) ? (V(1) - v_fx) : (V(v_d == L"D"_v) ? v_fy : (V(v_d == L"U"_v) ? (V(1) - v_fy) : (V(v_d == L"C"_v) ? minimum({V(1), (V(std::hypot(((v_fx - V(0.5))).number(), ((v_fy - V(0.5))).number())) * V(1.42))}) : ((v_fx + v_fy) / V(2)))))));
                    V v_t = v_clamp({((v_p - (v_o * V(0.55))) / V(0.45))});
                    if(V(v_t <= V(0))){
                        (v_full = V(false));
                        continue;
                    }
                    if(V(v_t < V(1))){
                        (v_full = V(false));
                    }
                    V v_r = ((v_cell * V(0.62)) * v_E[L"inOutSine"_k]({v_t}));
                    v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
                    v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), v_TAU});
                }
            }
            if(v_full){
                v_ctx.invoke(L"restore"_k);
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
                return V{};
            }
            v_ctx.invoke(L"clip"_k);
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
    v_trReg({L"xqChevronPush"_v, record({
        {L"name"_k, L"くの字押し"_v},
        {L"en"_k, L"Chevron Push"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.42)},
        {L"ae"_k, L"pushSlide"_v},
        {L"plan"_k, formula([=](Arguments args87) mutable -> V {
            V v_rng = args87[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({L"L"_v, L"L"_v, L"R"_v, L"R"_v, L"U"_v, L"D"_v})})}, {L"n"_k, v_rng.invoke(L"pick"_k, {list({V(14), V(18), V(24)})})}, {L"inv"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}});
        })},
        {L"draw"_k, formula([=](Arguments args88) mutable -> V {
            V v_ctx = args88[0];
            V v_A = args88[1];
            V v_B = args88[2];
            V v_p = args88[3];
            V v_I = args88[4];
            V v_Q = args88[5];
            V item89 = v_I;
            V v_cw = item89[L"cw"_k];
            V v_ch = item89[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(18);})(v_Q[L"n"_k]);
            V v_hor = ([&](V t)->V{return bool(t) ? V(v_Q[L"dir"_k] != L"D"_v) : t;})(V(v_Q[L"dir"_k] != L"U"_v));
            V v_sg = (([&](V t)->V{return bool(t) ? t : V(v_Q[L"dir"_k] == L"D"_v);})(V(v_Q[L"dir"_k] == L"R"_v)) ? V(1) : (-V(1)));
            V v_L = (v_hor ? v_ch : v_cw);
            V v_M = (v_hor ? v_cw : v_ch);
            V v_lw = v_lwOf({v_I, V(0.004)});
            V v_ac = v_tAcc({v_I});
            V v_ba = V(std::pow((v_bell({v_p})).number(), (V(0.6)).number()));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_c = (V(std::abs(((v_i - ((v_n - V(1)) / V(2)))).number())) / ((v_n - V(1)) / V(2)));
                V v_t = v_ioc({v_clamp({((v_p - (V(0.34) * (v_Q[L"inv"_k] ? (V(1) - v_c) : v_c))) / V(0.66))})});
                V v_o = (round((v_t * v_M)) * v_sg);
                V v_a0 = round(((v_i * v_L) / v_n));
                V v_a1 = round((((v_i + V(1)) * v_L) / v_n));
                if(v_hor){
                    v_part({v_ctx, v_A, V(0), v_a0, v_cw, (v_a1 - v_a0), v_o, V(0)});
                    v_part({v_ctx, v_B, V(0), v_a0, v_cw, (v_a1 - v_a0), (v_o - (v_sg * v_cw)), V(0)});
                }else{
                    v_part({v_ctx, v_A, v_a0, V(0), (v_a1 - v_a0), v_ch, V(0), v_o});
                    v_part({v_ctx, v_B, v_a0, V(0), (v_a1 - v_a0), v_ch, V(0), (v_o - (v_sg * v_ch))});
                }
                if(([&](V t)->V{return bool(t) ? V(v_t < V(1)) : t;})(V(v_t > V(0)))){
                    V v_q = (V(v_sg < V(0)) ? (v_M + v_o) : v_o);
                    (v_ctx.at(L"globalAlpha"_k) = v_ba);
                    (v_ctx.at(L"fillStyle"_k) = v_ac);
                    if(v_hor){
                        v_ctx.invoke(L"fillRect"_k, {(v_q - (v_lw / V(2))), v_a0, v_lw, (v_a1 - v_a0)});
                    }else{
                        v_ctx.invoke(L"fillRect"_k, {v_a0, (v_q - (v_lw / V(2))), (v_a1 - v_a0), v_lw});
                    }
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                }
            }
            return {};
        })}
    })});
    v_trReg({L"xqDiagSplit"_v, record({
        {L"name"_k, L"斜め割り"_v},
        {L"en"_k, L"Diagonal Split"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.42)},
        {L"ae"_k, L"doorsOpen"_v},
        {L"plan"_k, formula([=](Arguments args90) mutable -> V {
            V v_rng = args90[0];
            return record({{L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(28), V(38), V(52), (-V(28)), (-V(38)), (-V(52)), V(142), V(128)})})}});
        })},
        {L"draw"_k, formula([=](Arguments args91) mutable -> V {
            V v_ctx = args91[0];
            V v_A = args91[1];
            V v_B = args91[2];
            V v_p = args91[3];
            V v_I = args91[4];
            V v_Q = args91[5];
            V item92 = v_I;
            V v_cw = item92[L"cw"_k];
            V v_ch = item92[L"ch"_k];
            V v_a = (([&](V t)->V{return bool(t) ? t : V(35);})(v_Q[L"ang"_k]) * v_DEG);
            V v_nx = V(std::cos((v_a).number()));
            V v_ny = V(std::sin((v_a).number()));
            V v_e = v_ioc({v_p});
            V v_L = ((v_cw + v_ch) * V(2));
            V v_dist = ((((V(std::abs((v_nx).number())) * v_cw) + (V(std::abs((v_ny).number())) * v_ch)) / V(2)) + V(4));
            V v_off = (v_e * v_dist);
            V v_lw = v_lwOf({v_I, V(0.005)});
            if(V(v_off < V(0.5))){
                v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
                return V{};
            }
            (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_scaled({v_ctx, v_B, v_cw, v_ch, (V(1.06) - (V(0.06) * v_E[L"outCubic"_k]({v_p})))});
            v_dim({v_ctx, v_I, (V(0.4) * (V(1) - v_e))});
            V sourceentry93 = list({V(1), (-V(1))});
            for(V entry93 : sourceentry93.each()){
                verifyBudget();
                V v_sg = entry93;
                V v_qx = ((v_cw / V(2)) + ((v_nx * v_off) * v_sg));
                V v_qy = ((v_ch / V(2)) + ((v_ny * v_off) * v_sg));
                v_ctx.invoke(L"save"_k);
                v_halfPlane({v_ctx, v_qx, v_qy, v_nx, v_ny, v_sg, v_L});
                v_ctx.invoke(L"clip"_k);
                v_ctx.invoke(L"drawImage"_k, {v_A, ((v_nx * v_off) * v_sg), ((v_ny * v_off) * v_sg)});
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(std::pow((v_bell({v_p})).number(), (V(0.5)).number())));
                (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I, V(v_sg < V(0))}));
                (v_ctx.at(L"lineWidth"_k) = v_lw);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"moveTo"_k, {(v_qx - (v_ny * v_L)), (v_qy + (v_nx * v_L))});
                v_ctx.invoke(L"lineTo"_k, {(v_qx + (v_ny * v_L)), (v_qy - (v_nx * v_L))});
                v_ctx.invoke(L"stroke"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            return {};
        })}
    })});
    v_trReg({L"xqAccordion"_v, record({
        {L"name"_k, L"蛇腹たたみ"_v},
        {L"en"_k, L"Accordion Fold"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.45)},
        {L"ae"_k, L"cover"_v},
        {L"plan"_k, formula([=](Arguments args94) mutable -> V {
            V v_rng = args94[0];
            return record({{L"n"_k, v_rng.invoke(L"pick"_k, {list({V(6), V(8), V(10)})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({L"L"_v, L"R"_v, L"L"_v, L"R"_v, L"U"_v})})}});
        })},
        {L"draw"_k, formula([=](Arguments args95) mutable -> V {
            V v_ctx = args95[0];
            V v_A = args95[1];
            V v_B = args95[2];
            V v_p = args95[3];
            V v_I = args95[4];
            V v_Q = args95[5];
            V item96 = v_I;
            V v_cw = item96[L"cw"_k];
            V v_ch = item96[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(8);})(v_Q[L"n"_k]);
            V v_e = v_ioc({v_p});
            V v_k = (V(1) - v_e);
            V v_vert = V(v_Q[L"dir"_k] == L"U"_v);
            V v_toEnd = V(v_Q[L"dir"_k] == L"R"_v);
            V v_L = (v_vert ? v_ch : v_cw);
            V v_sh = v_clamp({(v_e * V(3))});
            V v_po = ((((v_toEnd ? (-V(1)) : V(1)) * v_k) * v_L) * V(0.05));
            (v_ctx.at(L"fillStyle"_k) = v_I[L"sc"_k][L"bg"_k]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            if(v_vert){
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), v_po});
            }else{
                v_ctx.invoke(L"drawImage"_k, {v_B, v_po, V(0)});
            }
            v_dim({v_ctx, v_I, (V(0.35) * v_k)});
            if(V(v_k < V(0.002))){
                return V{};
            }
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_s0 = round(((v_i * v_L) / v_n));
                V v_s1 = round((((v_i + V(1)) * v_L) / v_n));
                V v_d0 = (v_toEnd ? (v_L - ((v_L - v_s0) * v_k)) : (v_s0 * v_k));
                V v_dw = (((v_s1 - v_s0) * v_k) + V(0.6));
                if(v_vert){
                    v_ctx.invoke(L"drawImage"_k, {v_A, V(0), v_s0, v_cw, (v_s1 - v_s0), V(0), v_d0, v_cw, v_dw});
                }else{
                    v_ctx.invoke(L"drawImage"_k, {v_A, v_s0, V(0), (v_s1 - v_s0), v_ch, v_d0, V(0), v_dw, v_ch});
                }
                (v_ctx.at(L"globalAlpha"_k) = (((v_i % V(2)) ? V(0.42) : V(0.1)) * v_sh));
                (v_ctx.at(L"fillStyle"_k) = ((v_i % V(2)) ? L"#000000"_v : L"#ffffff"_v));
                if(v_vert){
                    v_ctx.invoke(L"fillRect"_k, {V(0), v_d0, v_cw, v_dw});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {v_d0, V(0), v_dw, v_ch});
                }
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            V v_lw = v_lwOf({v_I, V(0.005)});
            V v_q = (v_toEnd ? ((v_L - (v_L * v_k)) - v_lw) : (v_L * v_k));
            (v_ctx.at(L"globalAlpha"_k) = V(std::pow((v_bell({v_p})).number(), (V(0.6)).number())));
            (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
            if(v_vert){
                v_ctx.invoke(L"fillRect"_k, {V(0), v_q, v_cw, v_lw});
            }else{
                v_ctx.invoke(L"fillRect"_k, {v_q, V(0), v_lw, v_ch});
            }
            return {};
        })}
    })});
    v_trReg({L"xqStripShuffle"_v, record({
        {L"name"_k, L"短冊シャッフル"_v},
        {L"en"_k, L"Strip Shuffle"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"dur"_k, V(0.5)},
        {L"ae"_k, L"sliceShift"_v},
        {L"plan"_k, formula([=](Arguments args97) mutable -> V {
            V v_rng = args97[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(4), V(7)})}, {L"k"_k, v_rng.invoke(L"int"_k, {V(1), V(5)})}});
        })},
        {L"draw"_k, formula([=](Arguments args98) mutable -> V {
            V v_ctx = args98[0];
            V v_A = args98[1];
            V v_B = args98[2];
            V v_p = args98[3];
            V v_I = args98[4];
            V v_Q = args98[5];
            V item99 = v_I;
            V v_cw = item99[L"cw"_k];
            V v_ch = item99[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(5);})(v_Q[L"n"_k]);
            V v_k = (V(1) + (([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"k"_k]) % (v_n - V(1))));
            V v_m = (V(0.5) - (V(0.5) * V(std::cos(((v_TAU * v_p)).number()))));
            V v_xf = root[L"smooth"_k]({V(0.4), V(0.6), v_p});
            V v_sh = (v_minD({v_I}) * V(0.012));
            (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({root[L"mix"_k]({v_prevBg({v_I}), v_I[L"sc"_k][L"bg"_k], v_p}), L"#000000"_v, V(0.55)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            for(V v_pass = V(0); V(v_pass < V(2)); (v_pass++)){
                verifyBudget();
                for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                    verifyBudget();
                    if(V((v_i % V(2)) != v_pass)){
                        continue;
                    }
                    V v_x0 = round(((v_i * v_cw) / v_n));
                    V v_x1 = round((((v_i + V(1)) * v_cw) / v_n));
                    V v_w = (v_x1 - v_x0);
                    V v_tx = round(((((((v_n - V(1)) - v_i) + v_k) % v_n) * v_cw) / v_n));
                    V v_dx = round(((v_tx - v_x0) * v_m));
                    V v_dy = round(((((v_pass ? (-V(1)) : V(1)) * v_ch) * V(0.04)) * v_m));
                    (v_ctx.at(L"globalAlpha"_k) = (V(0.35) * v_m));
                    (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
                    v_ctx.invoke(L"fillRect"_k, {((v_x0 + v_dx) - v_sh), v_dy, (v_w + (v_sh * V(2))), v_ch});
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    if(V(v_xf < V(1))){
                        v_ctx.invoke(L"drawImage"_k, {v_A, v_x0, V(0), v_w, v_ch, (v_x0 + v_dx), v_dy, v_w, v_ch});
                    }
                    if(V(v_xf > V(0))){
                        (v_ctx.at(L"globalAlpha"_k) = v_xf);
                        v_ctx.invoke(L"drawImage"_k, {v_B, v_x0, V(0), v_w, v_ch, (v_x0 + v_dx), v_dy, v_w, v_ch});
                        (v_ctx.at(L"globalAlpha"_k) = V(1));
                    }
                }
            }
            return {};
        })}
    })});
    v_trReg({L"xqWindowZoom"_v, record({
        {L"name"_k, L"窓ズーム"_v},
        {L"en"_k, L"Window Zoom"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.42)},
        {L"ae"_k, L"zoomThrough"_v},
        {L"plan"_k, formula([=](Arguments args100) mutable -> V {
            V v_rng = args100[0];
            return record({{L"x"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.3), V(0.7)})})}, {L"y"_k, v_rng.invoke(L"pick"_k, {list({V(0.5), V(0.5), V(0.4), V(0.62)})})}, {L"r"_k, v_rng.invoke(L"range"_k, {(-V(7)), V(7)})}});
        })},
        {L"draw"_k, formula([=](Arguments args101) mutable -> V {
            V v_ctx = args101[0];
            V v_A = args101[1];
            V v_B = args101[2];
            V v_p = args101[3];
            V v_I = args101[4];
            V v_Q = args101[5];
            V item102 = v_I;
            V v_cw = item102[L"cw"_k];
            V v_ch = item102[L"ch"_k];
            V v_e = v_ioc({v_p});
            V v_s = v_e;
            V v_cx = v_lerp({(v_cw * ([&](V t)->V{return t.present() ? t : V(0.5);})(v_Q[L"x"_k])), (v_cw / V(2)), v_e});
            V v_cy = v_lerp({(v_ch * ([&](V t)->V{return t.present() ? t : V(0.5);})(v_Q[L"y"_k])), (v_ch / V(2)), v_e});
            (v_ctx.at(L"fillStyle"_k) = v_prevBg({v_I}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_scaled({v_ctx, v_A, v_cw, v_ch, (V(1) + (V(0.18) * v_e))});
            v_dim({v_ctx, v_I, (V(0.45) * v_E[L"outCubic"_k]({v_p}))});
            if(V(v_s < V(0.004))){
                return V{};
            }
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {((([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"r"_k]) * (V(1) - v_e)) * v_DEG)});
            V v_w = (v_cw * v_s);
            V v_h = (v_ch * v_s);
            V v_lw = (v_lwOf({v_I, V(0.007)}) * (V(1) - root[L"smooth"_k]({V(0.75), V(1), v_p})));
            V v_so = ((v_minD({v_I}) * V(0.02)) * (V(1) - v_e));
            (v_ctx.at(L"globalAlpha"_k) = (V(0.4) * (V(1) - v_e)));
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            v_ctx.invoke(L"fillRect"_k, {(((-v_w) / V(2)) + v_so), (((-v_h) / V(2)) + v_so), v_w, v_h});
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            v_ctx.invoke(L"drawImage"_k, {v_B, ((-v_w) / V(2)), ((-v_h) / V(2)), v_w, v_h});
            if(V(v_lw > V(0.3))){
                (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I}));
                (v_ctx.at(L"lineWidth"_k) = v_lw);
                v_ctx.invoke(L"strokeRect"_k, {(((-v_w) / V(2)) - (v_lw / V(2))), (((-v_h) / V(2)) - (v_lw / V(2))), (v_w + v_lw), (v_h + v_lw)});
            }
            return {};
        })}
    })});
    v_trReg({L"xqSoftSweep"_v, record({
        {L"name"_k, L"流しディゾルブ"_v},
        {L"en"_k, L"Soft Sweep"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1.2)},
        {L"dur"_k, V(0.5)},
        {L"ae"_k, L"wipe"_v},
        {L"plan"_k, formula([=](Arguments args103) mutable -> V {
            V v_rng = args103[0];
            return record({{L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(180), V(0), V(180), V(90), (-V(90)), V(30), V(150), (-V(30)), (-V(150))})})}, {L"f"_k, v_rng.invoke(L"range"_k, {V(0.3), V(0.5)})}});
        })},
        {L"draw"_k, formula([=](Arguments args104) mutable -> V {
            V v_ctx = args104[0];
            V v_A = args104[1];
            V v_B = args104[2];
            V v_p = args104[3];
            V v_I = args104[4];
            V v_Q = args104[5];
            V item105 = v_I;
            V v_cw = item105[L"cw"_k];
            V v_ch = item105[L"ch"_k];
            V v_a = (([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"ang"_k]) * v_DEG);
            V v_dx = V(std::cos((v_a).number()));
            V v_dy = V(std::sin((v_a).number()));
            V v_D = ((V(std::abs((v_dx).number())) * v_cw) + (V(std::abs((v_dy).number())) * v_ch));
            V v_f = (v_D * ([&](V t)->V{return bool(t) ? t : V(0.4);})(v_Q[L"f"_k]));
            V v_pos = ((((-v_D) / V(2)) - v_f) + ((v_D + v_f) * v_E[L"inOutSine"_k]({v_p})));
            V v_T = v_I.invoke(L"tmp"_k, {v_cw, v_ch});
            V v_x = v_T.invoke(L"getContext"_k, {L"2d"_v});
            v_x.invoke(L"save"_k);
            v_x.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
            (v_x.at(L"globalAlpha"_k) = V(1));
            (v_x.at(L"filter"_k) = L"none"_v);
            (v_x.at(L"globalCompositeOperation"_k) = L"copy"_v);
            v_x.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            V v_g = v_x.invoke(L"createLinearGradient"_k, {((v_cw / V(2)) + (v_dx * v_pos)), ((v_ch / V(2)) + (v_dy * v_pos)), ((v_cw / V(2)) + (v_dx * (v_pos + v_f))), ((v_ch / V(2)) + (v_dy * (v_pos + v_f)))});
            v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,1)"_v});
            v_g.invoke(L"addColorStop"_k, {V(0.5), L"rgba(0,0,0,0.5)"_v});
            v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(0,0,0,0)"_v});
            (v_x.at(L"globalCompositeOperation"_k) = L"destination-in"_v);
            (v_x.at(L"fillStyle"_k) = v_g);
            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_x.invoke(L"restore"_k);
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            v_ctx.invoke(L"drawImage"_k, {v_T, V(0), V(0)});
            return {};
        })}
    })});
    v_trReg({L"xqLightLeak"_v, record({
        {L"name"_k, L"光漏れ"_v},
        {L"en"_k, L"Light Leak"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"dur"_k, V(0.5)},
        {L"ae"_k, L"flashCross"_v},
        {L"plan"_k, formula([=](Arguments args106) mutable -> V {
            V v_rng = args106[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"y"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.8)})}, {L"s0"_k, v_rng.invoke(L"int"_k, {V(0), V(99)})}});
        })},
        {L"draw"_k, formula([=](Arguments args107) mutable -> V {
            V v_ctx = args107[0];
            V v_A = args107[1];
            V v_B = args107[2];
            V v_p = args107[3];
            V v_I = args107[4];
            V v_Q = args107[5];
            V item108 = v_I;
            V v_cw = item108[L"cw"_k];
            V v_ch = item108[L"ch"_k];
            V v_sc = v_I[L"sc"_k];
            V v_x = root[L"smooth"_k]({V(0.3), V(0.7), v_p});
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]);
            V v_s0 = ((v_Q[L"s0"_k] | V(0)) + V(3));
            V v_md = v_minD({v_I});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            if(V(v_x > V(0))){
                (v_ctx.at(L"globalAlpha"_k) = v_x);
                v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }
            V v_light = ([&](V t)->V{return bool(t) ? V(root[L"lum"_k]({v_prevBg({v_I})}) > V(0.6)) : t;})(V(root[L"lum"_k]({v_sc[L"bg"_k]}) > V(0.6)));
            V v_a = V(std::pow((v_bell({v_p})).number(), (V(0.8)).number()));
            V v_cols = list({v_sc[L"accent"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"accent"_k];})(v_sc[L"accent2"_k]), root[L"mix"_k]({v_sc[L"accent"_k], (v_light ? ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"accent2"_k]) : L"#ffffff"_v), V(0.55)})});
            (v_ctx.at(L"globalCompositeOperation"_k) = (v_light ? L"multiply"_v : L"screen"_v));
            for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                verifyBudget();
                V v_u = v_E[L"inOutSine"_k]({v_clamp({((v_p * V(1.15)) - (v_i * V(0.07)))})});
                V v_fx = (V(v_d > V(0)) ? v_lerp({(-V(0.25)), V(1.25), v_u}) : v_lerp({V(1.25), (-V(0.25)), v_u}));
                V v_cx = (v_cw * v_fx);
                V v_cy = (v_ch * v_clamp({((([&](V t)->V{return bool(t) ? t : V(0.5);})(v_Q[L"y"_k]) + (root[L"rs"_k]({v_s0, v_i, V(1)}) * V(0.3))) + (((v_u - V(0.5)) * V(0.2)) * root[L"rs"_k]({v_s0, v_i, V(2)}))), V(0.05), V(0.95)}));
                V v_r = ((v_md * (V(0.75) + (V(0.45) * root[L"r"_k]({v_s0, v_i, V(3)})))) * (V(0.7) + (V(0.5) * v_bell({v_p}))));
                V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, v_cy, V(0), v_cx, v_cy, v_r});
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_cols[v_i], V(0.95)})});
                v_g.invoke(L"addColorStop"_k, {V(0.45), root[L"rgba"_k]({v_cols[v_i], V(0.45)})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_cols[v_i], V(0)})});
                (v_ctx.at(L"globalAlpha"_k) = (v_a * (v_light ? V(0.45) : V(1))));
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"fillRect"_k, {(v_cx - v_r), (v_cy - v_r), (v_r * V(2)), (v_r * V(2))});
            }
            (v_ctx.at(L"globalCompositeOperation"_k) = L"source-over"_v);
            (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.22)));
            (v_ctx.at(L"fillStyle"_k) = v_cols[V(2)]);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            return {};
        })}
    })});
    v_trReg({L"xqPagePeel"_v, record({
        {L"name"_k, L"ページめくり"_v},
        {L"en"_k, L"Page Peel"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.55)},
        {L"ae"_k, L"uncover"_v},
        {L"plan"_k, formula([=](Arguments args109) mutable -> V {
            V v_rng = args109[0];
            return record({{L"cx"_k, (v_rng.invoke(L"chance"_k, {V(0.7)}) ? V(1) : V(0))}, {L"cy"_k, (v_rng.invoke(L"chance"_k, {V(0.65)}) ? V(1) : V(0))}, {L"k"_k, v_rng.invoke(L"range"_k, {V(0.4), V(0.8)})}});
        })},
        {L"draw"_k, formula([=](Arguments args110) mutable -> V {
            V v_ctx = args110[0];
            V v_A = args110[1];
            V v_B = args110[2];
            V v_p = args110[3];
            V v_I = args110[4];
            V v_Q = args110[5];
            V item111 = v_I;
            V v_cw = item111[L"cw"_k];
            V v_ch = item111[L"ch"_k];
            V v_c0x = (V(v_Q[L"cx"_k] == V(0)) ? V(0) : v_cw);
            V v_c0y = (V(v_Q[L"cy"_k] == V(0)) ? V(0) : v_ch);
            V v_k = ([&](V t)->V{return bool(t) ? t : V(0.6);})(v_Q[L"k"_k]);
            V v_dx = (v_c0x ? (-V(1)) : V(1));
            V v_dy = ((v_c0y ? (-V(1)) : V(1)) * v_k);
            V v_dl = V(std::hypot((v_dx).number(), (v_dy).number()));
            (v_dx /= v_dl);
            (v_dy /= v_dl);
            V v_D = ((V(std::abs((v_dx).number())) * v_cw) + (V(std::abs((v_dy).number())) * v_ch));
            V v_t = (((v_E[L"inOutSine"_k]({v_p}) * V(0.6)) + (v_E[L"inQuad"_k]({v_p}) * V(0.4))) * (v_D + V(2)));
            V v_L = ((v_cw + v_ch) * V(2));
            V v_qx = (v_c0x + (v_dx * v_t));
            V v_qy = (v_c0y + (v_dy * v_t));
            V v_sw = (v_minD({v_I}) * V(0.09));
            V v_pb = v_prevBg({v_I});
            V v_on = v_clamp({(v_p * V(6))});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            v_ctx.invoke(L"save"_k);
            v_halfPlane({v_ctx, v_qx, v_qy, v_dx, v_dy, (-V(1)), v_L});
            v_ctx.invoke(L"clip"_k);
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            V v_g = v_ctx.invoke(L"createLinearGradient"_k, {v_qx, v_qy, (v_qx - (v_dx * v_sw)), (v_qy - (v_dy * v_sw))});
            v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0.38)"_v});
            v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(0,0,0,0)"_v});
            (v_ctx.at(L"globalAlpha"_k) = v_on);
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"restore"_k);
            v_ctx.invoke(L"save"_k);
            v_halfPlane({v_ctx, v_qx, v_qy, v_dx, v_dy, V(1), v_L});
            v_ctx.invoke(L"clip"_k);
            V v_kk = (V(2) * (((v_c0x * v_dx) + (v_c0y * v_dy)) + v_t));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"transform"_k, {(V(1) - ((V(2) * v_dx) * v_dx)), (((-V(2)) * v_dx) * v_dy), (((-V(2)) * v_dx) * v_dy), (V(1) - ((V(2) * v_dy) * v_dy)), (v_kk * v_dx), (v_kk * v_dy)});
            (v_ctx.at(L"fillStyle"_k) = L"rgba(0,0,0,0.16)"_v);
            v_ctx.invoke(L"fillRect"_k, {((-v_sw) * V(0.35)), ((-v_sw) * V(0.35)), (v_cw + (v_sw * V(0.7))), (v_ch + (v_sw * V(0.7)))});
            (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({v_pb, (V(root[L"lum"_k]({v_pb}) > V(0.5)) ? L"#000000"_v : L"#ffffff"_v), V(0.16)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            (v_ctx.at(L"globalAlpha"_k) = V(0.16));
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            V v_fw = maximum({V(2), minimum({v_t, (v_sw * V(2.2))})});
            (v_g = v_ctx.invoke(L"createLinearGradient"_k, {v_qx, v_qy, (v_qx + (v_dx * v_fw)), (v_qy + (v_dy * v_fw))}));
            v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0.42)"_v});
            v_g.invoke(L"addColorStop"_k, {V(0.35), L"rgba(0,0,0,0.08)"_v});
            v_g.invoke(L"addColorStop"_k, {V(0.7), L"rgba(255,255,255,0.1)"_v});
            v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(0,0,0,0)"_v});
            (v_ctx.at(L"globalAlpha"_k) = v_on);
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })});
    v_trReg({L"xqWaveWipe"_v, record({
        {L"name"_k, L"波ワイプ"_v},
        {L"en"_k, L"Wave Wipe"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.48)},
        {L"ae"_k, L"wipe"_v},
        {L"plan"_k, formula([=](Arguments args112) mutable -> V {
            V v_rng = args112[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({L"L"_v, L"R"_v, L"U"_v, L"U"_v, L"D"_v})})}, {L"w"_k, v_rng.invoke(L"range"_k, {V(1.1), V(2.2)})}, {L"sp"_k, ([&]()->V{V before35814=v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});return before35814 * v_rng.invoke(L"range"_k, {V(0.7), V(1.3)});}())}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(6.28)})}});
        })},
        {L"draw"_k, formula([=](Arguments args113) mutable -> V {
            V v_ctx = args113[0];
            V v_A = args113[1];
            V v_B = args113[2];
            V v_p = args113[3];
            V v_I = args113[4];
            V v_Q = args113[5];
            V item114 = v_I;
            V v_cw = item114[L"cw"_k];
            V v_ch = item114[L"ch"_k];
            V v_hor = ([&](V t)->V{return bool(t) ? t : V(v_Q[L"dir"_k] == L"R"_v);})(V(v_Q[L"dir"_k] == L"L"_v));
            V v_fromEnd = ([&](V t)->V{return bool(t) ? t : V(v_Q[L"dir"_k] == L"U"_v);})(V(v_Q[L"dir"_k] == L"L"_v));
            V v_Lm = (v_hor ? v_cw : v_ch);
            V v_Le = (v_hor ? v_ch : v_cw);
            V v_amp = (v_minD({v_I}) * V(0.055));
            V v_X = ((((-v_amp) * V(1.5)) - V(2)) + (((v_Lm + (v_amp * V(3))) + V(4)) * v_ioc({v_p})));
            V v_N = V(48);
            V v_wv = ([&](V t)->V{return bool(t) ? t : V(1.5);})(v_Q[L"w"_k]);
            V v_ph = (([&](V t)->V{return bool(t) ? t : V(0);})(v_Q[L"ph"_k]) + ((v_p * ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"sp"_k])) * v_TAU));
            V v_edge = formula([=](Arguments args115) mutable -> V {
                V v_u = args115[0];
                V v_o = args115[1];
                return (((v_X + v_o) + (v_amp * V(std::sin((((((v_u / v_Le) * v_TAU) * v_wv) + v_ph)).number())))) + ((v_amp * V(0.4)) * V(std::sin((((((v_u / v_Le) * v_TAU) * ((v_wv * V(2)) + V(1))) - (v_ph * V(1.7)))).number()))));
            });
            V v_pt = formula([=](Arguments args116) mutable -> V {
                V v_u = args116[0];
                V v_v = args116[1];
                V v_vv = (v_fromEnd ? (v_Lm - v_v) : v_v);
                return (v_hor ? list({v_vv, v_u}) : list({v_u, v_vv}));
            });
            V v_curve = formula([=](Arguments args117) mutable -> V {
                V v_o = args117[0];
                V v_move = args117[1];
                for(V v_i = V(0); V(v_i <= v_N); (v_i++)){
                    verifyBudget();
                    V v_u = ((v_Le * v_i) / v_N);
                    V v_q = v_pt({v_u, v_edge({v_u, v_o})});
                    if(([&](V t)->V{return bool(t) ? v_move : t;})(V(v_i == V(0)))){
                        v_ctx.invoke(L"moveTo"_k, {v_q[V(0)], v_q[V(1)]});
                    }else{
                        v_ctx.invoke(L"lineTo"_k, {v_q[V(0)], v_q[V(1)]});
                    }
                }
                return {};
            });
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            V v_q = v_pt({(-V(4)), ((-v_amp) * V(4))});
            v_ctx.invoke(L"moveTo"_k, {v_q[V(0)], v_q[V(1)]});
            v_curve({V(0), V(false)});
            (v_q = v_pt({(v_Le + V(4)), ((-v_amp) * V(4))}));
            v_ctx.invoke(L"lineTo"_k, {v_q[V(0)], v_q[V(1)]});
            v_ctx.invoke(L"closePath"_k);
            v_ctx.invoke(L"clip"_k);
            v_ctx.invoke(L"drawImage"_k, {v_B, V(0), V(0)});
            v_ctx.invoke(L"restore"_k);
            V v_a = V(std::pow((v_bell({v_p})).number(), (V(0.6)).number()));
            V v_lw = v_lwOf({v_I, V(0.006)});
            (v_ctx.at(L"lineJoin"_k) = L"round"_v);
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I}));
            (v_ctx.at(L"lineWidth"_k) = v_lw);
            v_ctx.invoke(L"beginPath"_k);
            v_curve({V(0), V(true)});
            v_ctx.invoke(L"stroke"_k);
            (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.6)));
            (v_ctx.at(L"strokeStyle"_k) = v_tAcc({v_I, V(true)}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_lw * V(0.4))}));
            v_ctx.invoke(L"beginPath"_k);
            v_curve({(v_lw * V(3.5)), V(true)});
            v_ctx.invoke(L"stroke"_k);
            return {};
        })}
    })});
    v_trReg({L"xqStretchSmear"_v, record({
        {L"name"_k, L"引き伸ばし"_v},
        {L"en"_k, L"Stretch Smear"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.45)},
        {L"ae"_k, L"whipPan"_v},
        {L"plan"_k, formula([=](Arguments args118) mutable -> V {
            V v_rng = args118[0];
            return record({{L"dir"_k, v_rng.invoke(L"pick"_k, {list({L"R"_v, L"L"_v, L"R"_v, L"L"_v, L"D"_v, L"U"_v})})}});
        })},
        {L"draw"_k, formula([=](Arguments args119) mutable -> V {
            V v_ctx = args119[0];
            V v_A = args119[1];
            V v_B = args119[2];
            V v_p = args119[3];
            V v_I = args119[4];
            V v_Q = args119[5];
            V item120 = v_I;
            V v_cw = item120[L"cw"_k];
            V v_ch = item120[L"ch"_k];
            V v_hor = ([&](V t)->V{return bool(t) ? V(v_Q[L"dir"_k] != L"D"_v) : t;})(V(v_Q[L"dir"_k] != L"U"_v));
            V v_fromEnd = ([&](V t)->V{return bool(t) ? t : V(v_Q[L"dir"_k] == L"U"_v);})(V(v_Q[L"dir"_k] == L"L"_v));
            V v_L = (v_hor ? v_cw : v_ch);
            V v_xe = round((v_L * v_E[L"outCubic"_k]({v_clamp({(v_p / V(0.62))})})));
            V v_xb = minimum({v_xe, round((v_L * v_ioc({v_clamp({((v_p - V(0.14)) / V(0.86))})})))});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            V v_b0 = (v_fromEnd ? (v_L - v_xb) : V(0));
            V v_s0 = (v_fromEnd ? (v_L - v_xe) : v_xb);
            V v_src = v_clamp({(v_fromEnd ? (v_L - v_xb) : (v_xb - V(1))), V(0), (v_L - V(1))});
            if(V(v_xb > V(0))){
                if(v_hor){
                    v_part({v_ctx, v_B, v_b0, V(0), v_xb, v_ch});
                }else{
                    v_part({v_ctx, v_B, V(0), v_b0, v_cw, v_xb});
                }
            }
            if(V((v_xe - v_xb) > V(0))){
                (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
                if(v_hor){
                    v_ctx.invoke(L"drawImage"_k, {v_B, v_src, V(0), V(1), v_ch, v_s0, V(0), (v_xe - v_xb), v_ch});
                }else{
                    v_ctx.invoke(L"drawImage"_k, {v_B, V(0), v_src, v_cw, V(1), V(0), v_s0, v_cw, (v_xe - v_xb)});
                }
                (v_ctx.at(L"imageSmoothingEnabled"_k) = V(true));
                V v_e0 = (v_fromEnd ? (v_L - v_xe) : v_xe);
                V v_e1 = (v_fromEnd ? (v_L - v_xb) : v_xb);
                V v_g = (v_hor ? v_ctx.invoke(L"createLinearGradient"_k, {v_e0, V(0), v_e1, V(0)}) : v_ctx.invoke(L"createLinearGradient"_k, {V(0), v_e0, V(0), v_e1}));
                v_g.invoke(L"addColorStop"_k, {V(0), L"rgba(0,0,0,0.3)"_v});
                v_g.invoke(L"addColorStop"_k, {V(1), L"rgba(0,0,0,0)"_v});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                if(v_hor){
                    v_ctx.invoke(L"fillRect"_k, {v_s0, V(0), (v_xe - v_xb), v_ch});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {V(0), v_s0, v_cw, (v_xe - v_xb)});
                }
            }
            if(V(v_xe < v_L)){
                V v_lw = v_lwOf({v_I, V(0.005)});
                V v_q = (v_fromEnd ? (v_L - v_xe) : (v_xe - v_lw));
                (v_ctx.at(L"globalAlpha"_k) = minimum({V(1), (v_p * V(8))}));
                (v_ctx.at(L"fillStyle"_k) = v_tAcc({v_I}));
                if(v_hor){
                    v_ctx.invoke(L"fillRect"_k, {v_q, V(0), v_lw, v_ch});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {V(0), v_q, v_cw, v_lw});
                }
            }
            return {};
        })}
    })});
    v_trReg({L"xqFlipOver"_v, record({
        {L"name"_k, L"裏返し"_v},
        {L"en"_k, L"Flip Over"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.46)},
        {L"ae"_k, L"cubeTurn"_v},
        {L"plan"_k, formula([=](Arguments args121) mutable -> V {
            V v_rng = args121[0];
            return record({{L"vert"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"draw"_k, formula([=](Arguments args122) mutable -> V {
            V v_ctx = args122[0];
            V v_A = args122[1];
            V v_B = args122[2];
            V v_p = args122[3];
            V v_I = args122[4];
            V v_Q = args122[5];
            V item123 = v_I;
            V v_cw = item123[L"cw"_k];
            V v_ch = item123[L"ch"_k];
            V v_ang = (v_ioc({v_p}) * V(3.141592653589793));
            V v_c = V(std::cos((v_ang).number()));
            V v_sn = V(std::sin((v_ang).number()));
            V v_f = V(std::abs((v_c).number()));
            V v_C = (V(v_c >= V(0)) ? v_A : v_B);
            V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(v_Q[L"dir"_k]);
            (v_ctx.at(L"fillStyle"_k) = root[L"mix"_k]({root[L"mix"_k]({v_prevBg({v_I}), v_I[L"sc"_k][L"bg"_k], v_p}), L"#000000"_v, V(0.6)}));
            v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_cw, v_ch});
            if(V(v_f < V(0.006))){
                return V{};
            }
            V v_N = (v_I[L"allowFilter"_k] ? V(24) : V(12));
            V v_per = (((V(0.16) * v_sn) * v_d) * (V(v_c >= V(0)) ? V(1) : (-V(1))));
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_u0 = (v_i / v_N);
                V v_u1 = ((v_i + V(1)) / v_N);
                V v_um = (((v_u0 + v_u1) / V(2)) - V(0.5));
                V v_k = ((V(1) - (V(0.05) * v_sn)) + (v_per * v_um));
                if(v_Q[L"vert"_k]){
                    V v_y0 = ((v_ch / V(2)) + (((v_u0 - V(0.5)) * v_ch) * v_f));
                    V v_h = (((v_ch * v_f) / v_N) + V(0.6));
                    V v_w = (v_cw * v_k);
                    v_ctx.invoke(L"drawImage"_k, {v_C, V(0), (v_u0 * v_ch), v_cw, (v_ch / v_N), ((v_cw / V(2)) - (v_w / V(2))), v_y0, v_w, v_h});
                }else{
                    V v_x0 = ((v_cw / V(2)) + (((v_u0 - V(0.5)) * v_cw) * v_f));
                    V v_w = (((v_cw * v_f) / v_N) + V(0.6));
                    V v_h = (v_ch * v_k);
                    v_ctx.invoke(L"drawImage"_k, {v_C, (v_u0 * v_cw), V(0), (v_cw / v_N), v_ch, v_x0, ((v_ch / V(2)) - (v_h / V(2))), v_w, v_h});
                }
            }
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_sn));
            (v_ctx.at(L"fillStyle"_k) = L"#000000"_v);
            if(v_Q[L"vert"_k]){
                v_ctx.invoke(L"fillRect"_k, {V(0), ((v_ch / V(2)) - ((v_ch * v_f) / V(2))), v_cw, (v_ch * v_f)});
            }else{
                v_ctx.invoke(L"fillRect"_k, {((v_cw / V(2)) - ((v_cw * v_f) / V(2))), V(0), (v_cw * v_f), v_ch});
            }
            return {};
        })}
    })});
}
}
