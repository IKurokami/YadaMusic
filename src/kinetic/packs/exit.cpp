// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_exit
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_exit(V root){
    V v_orderOf=deferred();
    V v_merged=deferred();
    V v_addC=deferred();
    V v_chainPost=deferred();
    V v_chainPre=deferred();
    V v_withCopies=deferred();
    V v_inItem=deferred();
    V v_lineExt=deferred();
    V v_dBox=deferred();
    V v_scaleAbout=deferred();
    V v_sizeAbout=deferred();
    V v_rotateAbout=deferred();
    V v_winShift=deferred();
    V v_slideOut=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"exitHold"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_isHex = formula([=](Arguments args1) mutable -> V {
        V v_c = args1[0];
        return ([&](V t)->V{return bool(t) ? regex(L"^#([0-9a-f]{3}|[0-9a-f]{6})$", L"i").invoke(L"test"_k, {v_c}) : t;})(V(kindOf(v_c) == L"string"_v));
    });
    V v_mixC = formula([=](Arguments args2) mutable -> V {
        V v_a = args2[0];
        V v_b = args2[1];
        V v_t = args2[2];
        (v_t = root[L"clamp"_k]({v_t}));
        if(V(v_t <= V(0.002))){
            return v_a;
        }
        if(V(v_t >= V(0.998))){
            return v_b;
        }
        return (([&](V t)->V{return bool(t) ? v_isHex({v_b}) : t;})(v_isHex({v_a})) ? root[L"mix"_k]({v_a, v_b, v_t}) : (V(v_t < V(0.5)) ? v_a : v_b));
    });
    V v_colOf = formula([=](Arguments args3) mutable -> V {
        V v_it = args3[0];
        return ([&](V t)->V{return bool(t) ? t : L"#ffffff"_v;})(v_it[L"color"_k]);
    });
    V v_inBack = formula([=](Arguments args4) mutable -> V {
        V v_x = args4[0];
        V v_s = fallback(args4[1], V(1.7));
        (v_x = root[L"clamp"_k]({v_x}));
        return ((v_x * v_x) * (((v_s + V(1)) * v_x) - v_s));
    });
    V v_motionK = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return root[L"clamp"_k]({((([&](V t)->V{return bool(t) ? V((v_env[L"fx"_k][L"motion"_k]).present()) : t;})(v_env[L"fx"_k]) ? v_env[L"fx"_k][L"motion"_k] : V(0.7)) / V(0.7)), V(0), V(1.6)});
    });
    V v_isSp = formula([=](Arguments args6) mutable -> V {
        V v_ch = args6[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_layOf = formula([=](Arguments args7) mutable -> V {
        V v_it = args7[0];
        return ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k])[L"lay"_k];
    });
    V v_box = formula([=](Arguments args8) mutable -> V {
        V v_it = args8[0];
        (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));
        return root[L"itemBox"_k]({v_it});
    });
    V v_cutN = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return maximum({V(1), root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k])))})});
    });
    V v_cutBit = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        V v_k = args10[1];
        return V((root[L"h"_k]({([&](V t)->V{return bool(t) ? (v_env[L"cut"_k][L"seed"_k] | V(0)) : t;})(v_env[L"cut"_k]), v_k, V(991)}) & V(1)) == V(1));
    });
    V v_win = formula([=](Arguments args11) mutable -> V {
        V v_p = args11[0];
        V v_o = args11[1];
        V v_spread = args11[2];
        return root[L"clamp"_k]({((v_p - (v_o * v_spread)) / (V(1) - v_spread))});
    });
    V v_rot2 = formula([=](Arguments args12) mutable -> V {
        V v_x = args12[0];
        V v_y = args12[1];
        V v_r = args12[2];
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        return list({((v_x * v_c) - (v_y * v_s)), ((v_x * v_s) + (v_y * v_c))});
    });
    V v_toD = formula([=](Arguments args13) mutable -> V {
        V v_it = args13[0];
        V v_lx = args13[1];
        V v_ly = args13[2];
        V item14 = v_rot2({v_lx, v_ly, (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_x = item14[0u];
        V v_y = item14[1u];
        return list({(v_it[L"x"_k] + v_x), (v_it[L"y"_k] + v_y)});
    });
    V v_downI = formula([=](Arguments args15) mutable -> V {
        V v_it = args15[0];
        V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        return list({V(std::sin((v_r).number())), V(std::cos((v_r).number()))});
    });
    bindFormula(v_orderOf, [=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_it = args16[1];
        V v_N = v_cutN({v_env});
        V v_mi = ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]));
        return formula([=](Arguments args17) mutable -> V {
            V v_i = args17[0];
            V v_n = args17[1];
            return (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : (V(v_N > V(1)) ? root[L"clamp"_k]({(v_mi / (v_N - V(1)))}) : V(0)));
        });
    });
    bindFormula(v_merged, [=](Arguments args18) mutable -> V {
        V v_fns = args18[0];
        return formula([=](Arguments args19) mutable -> V {
            V v_i = args19[0];
            V v_g = args19[1];
            V v_n = args19[2];
            V v_o = V(nullptr);
            for(V v_k = V(0); V(v_k < v_fns[L"length"_k]); (v_k++)){
                verifyBudget();
                V v_r = v_fns[v_k]({v_i, v_g, v_n});
                if(V(!v_r)){
                    continue;
                }
                if(v_r[L"hide"_k]){
                    return v_HIDE;
                }
                if(V(!v_o)){
                    (v_o = record({{L"dx"_k, V(0)}, {L"dy"_k, V(0)}, {L"rot"_k, V(0)}, {L"s"_k, V(1)}, {L"a"_k, V(1)}}));
                }
                if(v_r[L"dx"_k]){
                    (v_o.at(L"dx"_k) += v_r[L"dx"_k]);
                }
                if(v_r[L"dy"_k]){
                    (v_o.at(L"dy"_k) += v_r[L"dy"_k]);
                }
                if(v_r[L"rot"_k]){
                    (v_o.at(L"rot"_k) += v_r[L"rot"_k]);
                }
                if(V((v_r[L"s"_k]).present())){
                    (v_o.at(L"s"_k) *= v_r[L"s"_k]);
                }
                if(V((v_r[L"a"_k]).present())){
                    (v_o.at(L"a"_k) *= v_r[L"a"_k]);
                }
                if(V((v_r[L"sx"_k]).present())){
                    (v_o.at(L"sx"_k) = ((V(!(v_o[L"sx"_k]).present()) ? V(1) : v_o[L"sx"_k]) * v_r[L"sx"_k]));
                }
                if(V((v_r[L"sy"_k]).present())){
                    (v_o.at(L"sy"_k) = ((V(!(v_o[L"sy"_k]).present()) ? V(1) : v_o[L"sy"_k]) * v_r[L"sy"_k]));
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
                if(v_r[L"ch"_k]){
                    (v_o.at(L"ch"_k) = v_r[L"ch"_k]);
                }
                if(v_r[L"color"_k]){
                    (v_o.at(L"color"_k) = v_r[L"color"_k]);
                }
                if(v_r[L"clipX"_k]){
                    (v_o.at(L"clipX"_k) = (v_o[L"clipX"_k] ? list({maximum({v_o[L"clipX"_k][V(0)], v_r[L"clipX"_k][V(0)]}), minimum({v_o[L"clipX"_k][V(1)], v_r[L"clipX"_k][V(1)]})}) : v_r[L"clipX"_k]));
                }
                if(v_r[L"clipY"_k]){
                    (v_o.at(L"clipY"_k) = (v_o[L"clipY"_k] ? list({maximum({v_o[L"clipY"_k][V(0)], v_r[L"clipY"_k][V(0)]}), minimum({v_o[L"clipY"_k][V(1)], v_r[L"clipY"_k][V(1)]})}) : v_r[L"clipY"_k]));
                }
            }
            if(V(!v_o)){
                return V(nullptr);
            }
            if(([&](V t)->V{return bool(t) ? t : V(V(std::abs((v_o[L"s"_k]).number())) < V(0.004));})(V(v_o[L"a"_k] <= V(0.003)))){
                return v_HIDE;
            }
            if(([&](V t)->V{return bool(t) ? V(V(std::abs((v_o[L"sx"_k]).number())) < V(0.004)) : t;})(V((v_o[L"sx"_k]).present()))){
                return v_HIDE;
            }
            if(([&](V t)->V{return bool(t) ? V(V(std::abs((v_o[L"sy"_k]).number())) < V(0.004)) : t;})(V((v_o[L"sy"_k]).present()))){
                return v_HIDE;
            }
            if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_o[L"clipY"_k][V(1)] <= v_o[L"clipY"_k][V(0)]) : t;})(v_o[L"clipY"_k]);})(([&](V t)->V{return bool(t) ? V(v_o[L"clipX"_k][V(1)] <= v_o[L"clipX"_k][V(0)]) : t;})(v_o[L"clipX"_k]))){
                return v_HIDE;
            }
            return v_o;
        });
    });
    bindFormula(v_addC, [=](Arguments args20) mutable -> V {
        V v_it = args20[0];
        V v_fn = args20[1];
        if(V(!v_it[L"charFns"_k])){
            (v_it.at(L"charFns"_k) = list({}));
        }
        V v_prev = v_it[L"charFns"_k].invoke(L"splice"_k, {V(0)});
        v_prev.invoke(L"push"_k, {v_fn});
        v_it[L"charFns"_k].invoke(L"push"_k, {v_merged({v_prev})});
        return {};
    });
    bindFormula(v_chainPost, [=](Arguments args21) mutable -> V {
        V v_it = args21[0];
        V v_fn = args21[1];
        V v_p0 = v_it[L"post"_k];
        (v_it.at(L"post"_k) = formula([=](Arguments args22) mutable -> V {
            V v_env = args22[0];
            V v_it2 = args22[1];
            V v_bb = args22[2];
            if(v_p0){
                v_p0({v_env, v_it2, v_bb});
            }
            v_fn({v_env, v_it2, v_bb});
            return {};
        }));
        return {};
    });
    bindFormula(v_chainPre, [=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        V v_fn = args23[1];
        V v_p0 = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = formula([=](Arguments args24) mutable -> V {
            V v_env = args24[0];
            V v_it2 = args24[1];
            if(v_p0){
                v_p0({v_env, v_it2});
            }
            v_fn({v_env, v_it2});
            return {};
        }));
        return {};
    });
    bindFormula(v_withCopies, [=](Arguments args25) mutable -> V {
        V v_it = args25[0];
        V v_mainFn = args25[1];
        V v_copyFns = args25[2];
        V v_extra = args25[3];
        if(V(!v_it[L"charFns"_k])){
            (v_it.at(L"charFns"_k) = list({}));
        }
        V v_prev = v_it[L"charFns"_k].invoke(L"slice"_k);
        V v_cfs = v_copyFns.invoke(L"map"_k, {formula([&](Arguments args26) mutable -> V {
            V v_f = args26[0];
            return v_merged({v_prev.invoke(L"concat"_k, {list({v_f})})});
        })});
        v_addC({v_it, v_mainFn});
        v_chainPost({v_it, formula([=](Arguments args27) mutable -> V {
            V v_env = args27[0];
            V v_it2 = args27[1];
            V sourceentry28 = v_cfs;
            for(V entry28 : sourceentry28.each()){
                verifyBudget();
                V v_cf = entry28;
                V v_c = assign({record(), v_it2, record({{L"charFn"_k, v_cf}, {L"pieceFn"_k, V(nullptr)}, {L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}}), ([&](V t)->V{return bool(t) ? t : V(nullptr);})(v_extra)});
                root[L"drawItem"_k]({v_env, v_c});
            }
            return {};
        })});
        return {};
    });
    bindFormula(v_inItem, [=](Arguments args29) mutable -> V {
        V v_env = args29[0];
        V v_it = args29[1];
        V v_fn = args29[2];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        {OnExit cleanup30{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({v_ctx});
        }}
        return {};
    });
    bindFormula(v_lineExt, [=](Arguments args31) mutable -> V {
        V v_it = args31[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry32 = v_lay;
        for(V entry32 : sourceentry32.each()){
            verifyBudget();
            V v_g = entry32;
            if(v_isSp({v_g[L"ch"_k]})){
                continue;
            }
            V v_L = ([&](V t)->V{return bool(t) ? t : (v_out.at(v_g[L"li"_k]) = record({{L"li"_k, v_g[L"li"_k]}, {L"x0"_k, V(1000000000)}, {L"x1"_k, (-V(1000000000))}, {L"y0"_k, V(1000000000)}, {L"y1"_k, (-V(1000000000))}}));})(v_out[v_g[L"li"_k]]);
            V v_hw = ((v_it[L"vertical"_k] ? v_it[L"size"_k] : v_g[L"w"_k]) / V(2));
            V v_hh = ((v_it[L"vertical"_k] ? v_g[L"h"_k] : v_it[L"size"_k]) / V(2));
            (v_L.at(L"x0"_k) = minimum({v_L[L"x0"_k], ((v_g[L"x"_k] - v_hw) * v_sx)}));
            (v_L.at(L"x1"_k) = maximum({v_L[L"x1"_k], ((v_g[L"x"_k] + v_hw) * v_sx)}));
            (v_L.at(L"y0"_k) = minimum({v_L[L"y0"_k], ((v_g[L"y"_k] - v_hh) * v_sy)}));
            (v_L.at(L"y1"_k) = maximum({v_L[L"y1"_k], ((v_g[L"y"_k] + v_hh) * v_sy)}));
        }
        return v_out.invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
    });
    bindFormula(v_dBox, [=](Arguments args33) mutable -> V {
        V v_it = args33[0];
        V v_pad = fallback(args33[1], V(0));
        V v_b = v_box({v_it});
        V v_x0 = V(1000000000);
        V v_y0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y1 = (-V(1000000000));
        V sourceentry34 = list({list({v_b[L"x0"_k], v_b[L"y0"_k]}), list({v_b[L"x1"_k], v_b[L"y0"_k]}), list({v_b[L"x0"_k], v_b[L"y1"_k]}), list({v_b[L"x1"_k], v_b[L"y1"_k]})});
        for(V entry34 : sourceentry34.each()){
            verifyBudget();
            V item35 = entry34;
            V v_px = item35[0u];
            V v_py = item35[1u];
            V item36 = v_toD({v_it, (v_px - v_it[L"x"_k]), (v_py - v_it[L"y"_k])});
            V v_X = item36[0u];
            V v_Y = item36[1u];
            (v_x0 = minimum({v_x0, v_X}));
            (v_x1 = maximum({v_x1, v_X}));
            (v_y0 = minimum({v_y0, v_Y}));
            (v_y1 = maximum({v_y1, v_Y}));
        }
        V v_sk = ((V(std::abs((V(std::tan(((([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) * v_DEG)).number()))).number())) * v_b[L"h"_k]) * V(0.5));
        return record({{L"x0"_k, ((v_x0 - v_pad) - v_sk)}, {L"y0"_k, (v_y0 - v_pad)}, {L"x1"_k, ((v_x1 + v_pad) + v_sk)}, {L"y1"_k, (v_y1 + v_pad)}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}});
    });
    bindFormula(v_scaleAbout, [=](Arguments args37) mutable -> V {
        V v_it = args37[0];
        V v_kx = args37[1];
        V v_ky = args37[2];
        V v_ax = args37[3];
        V v_ay = args37[4];
        if(V(!(v_ax).present())){
            V v_b = v_box({v_it});
            (v_ax = (v_b[L"cx"_k] - v_it[L"x"_k]));
            (v_ay = (v_b[L"cy"_k] - v_it[L"y"_k]));
        }
        V item38 = v_rot2({(v_ax * (V(1) - v_kx)), (v_ay * (V(1) - v_ky)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_dx = item38[0u];
        V v_dy = item38[1u];
        (v_it.at(L"x"_k) += v_dx);
        (v_it.at(L"y"_k) += v_dy);
        (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * v_kx));
        (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * v_ky));
        (v_it.at(L"_m"_k) = V(nullptr));
        return {};
    });
    bindFormula(v_sizeAbout, [=](Arguments args39) mutable -> V {
        V v_it = args39[0];
        V v_k = args39[1];
        V v_b = v_box({v_it});
        V v_ax = (v_b[L"cx"_k] - v_it[L"x"_k]);
        V v_ay = (v_b[L"cy"_k] - v_it[L"y"_k]);
        V item40 = v_rot2({(v_ax * (V(1) - v_k)), (v_ay * (V(1) - v_k)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_dx = item40[0u];
        V v_dy = item40[1u];
        (v_it.at(L"x"_k) += v_dx);
        (v_it.at(L"y"_k) += v_dy);
        (v_it.at(L"size"_k) *= v_k);
        (v_it.at(L"_m"_k) = V(nullptr));
        return {};
    });
    bindFormula(v_rotateAbout, [=](Arguments args41) mutable -> V {
        V v_it = args41[0];
        V v_deg = args41[1];
        V v_ax = args41[2];
        V v_ay = args41[3];
        V v_r0 = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V v_r1 = (v_r0 + (v_deg * v_DEG));
        V item42 = v_rot2({v_ax, v_ay, v_r0});
        V v_x0 = item42[0u];
        V v_y0 = item42[1u];
        V item43 = v_rot2({v_ax, v_ay, v_r1});
        V v_x1 = item43[0u];
        V v_y1 = item43[1u];
        (v_it.at(L"x"_k) += (v_x0 - v_x1));
        (v_it.at(L"y"_k) += (v_y0 - v_y1));
        (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_deg));
        return {};
    });
    bindFormula(v_winShift, [=](Arguments args44) mutable -> V {
        V v_g = args44[0];
        V v_it = args44[1];
        V v_dx = args44[2];
        V v_dy = args44[3];
        V v_kx = fallback(args44[4], V(1));
        V v_ky = fallback(args44[5], V(1));
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_mx = (v_dx ? V(0.66) : V(1.6));
        V v_my = (v_dy ? V(0.66) : V(1.6));
        if(V(!v_g[L"r90"_k])){
            V v_fx = (v_dx / (v_g[L"w"_k] * v_sx));
            V v_fy = (v_dy / (v_g[L"h"_k] * v_sy));
            return record({{L"clipX"_k, list({(((-v_mx) - v_fx) / v_kx), ((v_mx - v_fx) / v_kx)})}, {L"clipY"_k, list({(((-v_my) - v_fy) / v_ky), ((v_my - v_fy) / v_ky)})}});
        }
        V v_My = ((v_my * v_g[L"h"_k]) * v_sx);
        V v_Mx = ((v_mx * v_g[L"w"_k]) * v_sy);
        return record({{L"clipX"_k, list({(((-v_My) - v_dy) / ((v_sx * v_kx) * v_g[L"w"_k])), ((v_My - v_dy) / ((v_sx * v_kx) * v_g[L"w"_k]))})}, {L"clipY"_k, list({(((-v_Mx) + v_dx) / ((v_sy * v_ky) * v_g[L"h"_k])), ((v_Mx + v_dx) / ((v_sy * v_ky) * v_g[L"h"_k]))})}});
    });
    V v_beatLen = formula([=](Arguments args45) mutable -> V {
        V v_env = args45[0];
        V v_fb = args45[1];
        return (([&](V t)->V{return bool(t) ? v_env[L"beat"_k][L"len"_k] : t;})(v_env[L"beat"_k]) ? v_env[L"beat"_k][L"len"_k] : v_fb);
    });
    V v_beatSince = formula([=](Arguments args46) mutable -> V {
        V v_env = args46[0];
        V v_fb = args46[1];
        return (v_env[L"beat"_k] ? v_env[L"beat"_k][L"since"_k] : (((v_env[L"ltb"_k] % v_fb) + v_fb) % v_fb));
    });
    V v_beatIdx = formula([=](Arguments args47) mutable -> V {
        V v_env = args47[0];
        V v_fb = args47[1];
        return (v_env[L"beat"_k] ? v_env[L"beat"_k][L"index"_k] : V(std::floor(((v_env[L"ltb"_k] / v_fb)).number())));
    });
    V v_POOL = L"※◆◇■□▲△▼●○◎＃＊＋×÷＝≠∞§†01／＼＜＞"_v;
    V v_X = record();
    (v_X.at(L"sinkMask"_k) = record({
        {L"name"_k, L"沈む"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args48) mutable -> V {
            V v_env = args48[0];
            V v_it = args48[1];
            V v_p = args48[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_addC({v_it, formula([=](Arguments args49) mutable -> V {
                V v_i = args49[0];
                V v_g = args49[1];
                V v_n = args49[2];
                V v_q = v_win({v_p, v_ord({v_i, v_n}), V(0.5)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_d = ((((v_E[L"inOutCubic"_k]({v_q}) - (V(0.06) * V(std::sin(((V(3.141592653589793) * root[L"clamp"_k]({(v_q / V(0.3))}))).number())))) * v_g[L"h"_k]) * v_sy) * V(1.4));
                return assign({record({{L"dy"_k, v_d}}), v_winShift({v_g, v_it, V(0), v_d})});
            })});
            return {};
        })}
    }));
    (v_X.at(L"riseOut"_k) = record({
        {L"name"_k, L"上へ抜ける"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_it = args50[1];
            V v_p = args50[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_addC({v_it, formula([=](Arguments args51) mutable -> V {
                V v_i = args51[0];
                V v_g = args51[1];
                V v_q = v_win({v_p, root[L"r"_k]({v_seed, v_i, V(201)}), V(0.5)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_d = ((((-V(std::pow((v_q).number(), (V(2.2)).number()))) * v_g[L"h"_k]) * v_sy) * V(1.5));
                V v_st = (V(1) + ((V(0.5) * V(std::sin(((V(3.141592653589793) * v_q)).number()))) * v_q));
                return assign({record({{L"dy"_k, v_d}, {L"sy"_k, v_st}, {L"sx"_k, (V(1) - (V(0.1) * (v_st - V(1))))}}), v_winShift({v_g, v_it, V(0), v_d, V(1), v_st})});
            })});
            return {};
        })}
    }));
    bindFormula(v_slideOut, [=](Arguments args52) mutable -> V {
        V v_dir = args52[0];
        V v_name = args52[1];
        return record({
            {L"name"_k, v_name},
            {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
            {L"w"_k, V(0.8)},
            {L"apply"_k, formula([=](Arguments args53) mutable -> V {
                V v_env = args53[0];
                V v_it = args53[1];
                V v_p = args53[2];
                V v_ord = v_orderOf({v_env, v_it});
                V v_b = v_box({v_it});
                V v_dist = ((v_env[L"W"_k] + v_b[L"w"_k]) + (v_it[L"size"_k] * V(1.5)));
                V v_sz = v_it[L"size"_k];
                v_addC({v_it, formula([=](Arguments args54) mutable -> V {
                    V v_i = args54[0];
                    V v_g = args54[1];
                    V v_n = args54[2];
                    V v_o = (V(v_dir < V(0)) ? v_ord({v_i, v_n}) : (V(1) - v_ord({v_i, v_n})));
                    V v_q = v_win({v_p, v_o, V(0.5)});
                    if(V(v_q <= V(0))){
                        return V(nullptr);
                    }
                    V v_wind = (V(v_q < V(0.24)) ? ((V(std::sin((((v_q / V(0.24)) * V(3.141592653589793))).number())) * v_sz) * V(0.07)) : V(0));
                    V v_u = root[L"clamp"_k]({((v_q - V(0.1)) / V(0.9))});
                    V v_v = ((V(3) * v_u) * v_u);
                    return record({{L"dx"_k, (v_dir * ((((v_dist * v_u) * v_u) * v_u) - v_wind))}, {L"sx"_k, (V(1) + minimum({V(1.3), (v_v * V(0.45))}))}, {L"sy"_k, (V(1) - minimum({V(0.28), (v_v * V(0.09))}))}, {L"skew"_k, ((-v_dir) * minimum({V(22), (v_v * V(8))}))}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.82), V(1), v_q}))}});
                })});
                return {};
            })}
        });
    });
    (v_X.at(L"slideOutL"_k) = v_slideOut({(-V(1)), L"左へ流れる"_v}));
    (v_X.at(L"slideOutR"_k) = v_slideOut({V(1), L"右へ流れる"_v}));
    (v_X.at(L"flipOutX"_k) = record({
        {L"name"_k, L"扉が閉まる"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V v_it = args55[1];
            V v_p = args55[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_sx0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_c0 = v_colOf({v_it});
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_dir = (v_cutBit({v_env, V(1)}) ? V(1) : (-V(1)));
            v_addC({v_it, formula([=](Arguments args56) mutable -> V {
                V v_i = args56[0];
                V v_g = args56[1];
                V v_n = args56[2];
                V v_q = v_win({v_p, v_ord({v_i, v_n}), V(0.5)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_th = ((v_E[L"inQuad"_k]({v_q}) * V(3.141592653589793)) / V(2));
                V v_c = V(std::cos((v_th).number()));
                V v_s = V(std::sin((v_th).number()));
                return record({{L"sx"_k, v_c}, {L"sy"_k, (V(1) + (V(0.14) * v_s))}, {L"dx"_k, ((((v_dir * (V(1) - v_c)) * v_g[L"w"_k]) * v_sx0) * V(0.5))}, {L"color"_k, v_mixC({v_c0, v_bg, (v_s * V(0.55))})}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.8), V(1), v_q}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"flipOutY"_k) = record({
        {L"name"_k, L"パタン倒れ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args57) mutable -> V {
            V v_env = args57[0];
            V v_it = args57[1];
            V v_p = args57[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_c0 = v_colOf({v_it});
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            v_addC({v_it, formula([=](Arguments args58) mutable -> V {
                V v_i = args58[0];
                V v_g = args58[1];
                V v_q = v_win({v_p, root[L"r"_k]({v_seed, v_i, V(211)}), V(0.5)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_th = ((v_E[L"inQuad"_k]({v_q}) * V(3.141592653589793)) / V(2));
                V v_c = V(std::cos((v_th).number()));
                V v_s = V(std::sin((v_th).number()));
                return record({{L"sy"_k, v_c}, {L"sx"_k, (V(1) - (V(0.12) * v_s))}, {L"dy"_k, ((((V(1) - v_c) * v_g[L"h"_k]) * v_sy0) * V(0.5))}, {L"color"_k, v_mixC({v_c0, v_bg, (v_s * V(0.6))})}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"foldOut"_k) = record({
        {L"name"_k, L"折り畳み"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args59) mutable -> V {
            V v_dur = args59[0];
            return root[L"clamp"_k]({(v_dur * V(0.34)), V(0.28), V(0.65)});
        })},
        {L"apply"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V v_it = args60[1];
            V v_p = args60[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_back = v_mixC({v_colOf({v_it}), v_env[L"sc"_k][L"accent"_k], V(0.75)});
            V v_Q = formula([=](Arguments args61) mutable -> V {
                V v_i = args61[0];
                V v_n = args61[1];
                return v_win({v_p, v_ord({v_i, v_n}), V(0.3)});
            });
            V v_bottom = formula([=](Arguments args62) mutable -> V {
                V v_i = args62[0];
                V v_g = args62[1];
                V v_n = args62[2];
                V v_q = v_Q({v_i, v_n});
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_b = root[L"clamp"_k]({((v_q - V(0.5)) / V(0.5))});
                return record({{L"clipY"_k, list({V(0), V(1.2)})}, {L"sy"_k, V(std::cos((((v_E[L"inQuad"_k]({v_b}) * V(3.141592653589793)) / V(2))).number()))}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.85), V(1), v_q}))}});
            });
            V v_top = formula([=](Arguments args63) mutable -> V {
                V v_i = args63[0];
                V v_g = args63[1];
                V v_n = args63[2];
                V v_q = v_Q({v_i, v_n});
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_a = v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_q / V(0.5))})});
                V v_b = root[L"clamp"_k]({((v_q - V(0.5)) / V(0.5))});
                V v_sy = (V(std::cos(((v_a * V(3.141592653589793))).number())) * V(std::cos((((v_E[L"inQuad"_k]({v_b}) * V(3.141592653589793)) / V(2))).number())));
                return record({{L"clipY"_k, list({(-V(1.2)), V(0.012)})}, {L"sy"_k, v_sy}, {L"color"_k, (V(v_sy < V(0)) ? v_back : V{})}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.85), V(1), v_q}))}});
            });
            v_withCopies({v_it, v_bottom, list({v_top})});
            return {};
        })}
    }));
    (v_X.at(L"squash"_k) = record({
        {L"name"_k, L"潰れる"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args64) mutable -> V {
            V v_env = args64[0];
            V v_it = args64[1];
            V v_p = args64[2];
            V v_b0 = v_box({v_it});
            V v_sz = v_it[L"size"_k];
            V v_col = v_colOf({v_it});
            V v_N = v_cutN({v_env});
            V v_single = ([&](V t)->V{return bool(t) ? V(v_N > V(1)) : t;})(V(v_layOf({v_it})[L"N"_k] == V(1)));
            V v_a1 = root[L"clamp"_k]({(v_p / V(0.42))});
            V v_a2 = root[L"clamp"_k]({((v_p - V(0.4)) / V(0.45))});
            V v_ky = (V(1) - (V(0.97) * v_E[L"inCubic"_k]({v_a1})));
            V v_kx = ((V(1) + (V(0.08) * v_E[L"outCubic"_k]({v_a1}))) * (V(1) - v_E[L"inOutCubic"_k]({v_a2})));
            if(v_single){
                (v_it.at(L"x"_k) = root[L"lerp"_k]({v_it[L"x"_k], (v_env[L"W"_k] / V(2)), v_E[L"inOutCubic"_k]({v_a2})}));
                v_scaleAbout({v_it, (V(1) + (V(0.08) * v_E[L"outCubic"_k]({v_a1}))), v_ky});
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.7), V(0.9), v_p}))));
            }else{
                if(V(v_kx > V(0.01))){
                    v_scaleAbout({v_it, v_kx, v_ky});
                }else{
                    (v_it.at(L"alpha"_k) = V(0));
                }
            }
            V v_c = (v_single ? list({(v_env[L"W"_k] / V(2)), v_it[L"y"_k]}) : v_toD({v_it, (v_b0[L"cx"_k] - v_it[L"x"_k]), (v_b0[L"cy"_k] - v_it[L"y"_k])}));
            V v_dotA = (root[L"smooth"_k]({V(0.6), V(0.8), v_p}) * (V(1) - root[L"smooth"_k]({V(0.88), V(1), v_p})));
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) == V(std::floor((((v_N - V(1)) / V(2))).number())));})(V(!v_single)) : t;})(V(v_dotA > V(0.01)))){
                V v_r = (v_sz * V(0.08));
                v_chainPost({v_it, formula([=](Arguments args65) mutable -> V {
                    V v_env2 = args65[0];
                    v_env2.invoke(L"circle"_k, {v_c[V(0)], v_c[V(1)], v_r, v_col, V(nullptr), V(0), v_dotA, V(true)});
                    v_env2.invoke(L"rect"_k, {(v_c[V(0)] - ((v_r * V(5)) * (V(1) - (v_a2 * V(0.5))))), (v_c[V(1)] - (v_r * V(0.12))), ((v_r * V(10)) * (V(1) - (v_a2 * V(0.5)))), (v_r * V(0.24)), v_col, (v_dotA * V(0.8)), V(false)});
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"trackOutWide"_k) = record({
        {L"name"_k, L"字間が開く"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V v_it = args66[1];
            V v_p = args66[2];
            V v_b = v_box({v_it});
            V v_ox = (v_b[L"cx"_k] - v_it[L"x"_k]);
            V v_oy = (v_b[L"cy"_k] - v_it[L"y"_k]);
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_k = ((v_E[L"inQuad"_k]({v_p}) * V(1.6)) + (v_p * V(0.3)));
            V v_thin = (V(1) - (V(0.6) * v_E[L"inQuad"_k]({v_p})));
            v_addC({v_it, formula([=](Arguments args67) mutable -> V {
                V v_i = args67[0];
                V v_g = args67[1];
                return (v_vert ? record({{L"dy"_k, (((v_g[L"y"_k] * v_sy) - v_oy) * v_k)}, {L"sy"_k, v_thin}}) : record({{L"dx"_k, (((v_g[L"x"_k] * v_sx) - v_ox) * v_k)}, {L"sx"_k, v_thin}}));
            })});
            if(([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_layOf({v_it})[L"N"_k] == V(1)))){
                (v_it.at(L"x"_k) += (((v_it[L"x"_k] - (v_env[L"W"_k] / V(2))) * v_k) * V(0.7)));
                (v_it.at(L"y"_k) += (((v_it[L"y"_k] - (v_env[L"H"_k] / V(2))) * v_k) * V(0.4)));
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.2), V(1), v_p}))));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                (v_it.at(L"blur"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"blur"_k]) + minimum({((v_E[L"inQuad"_k]({v_p}) * v_it[L"size"_k]) * V(0.035)), (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.012))})));
            }
            return {};
        })}
    }));
    (v_X.at(L"collapse"_k) = record({
        {L"name"_k, L"吸い込み"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args68) mutable -> V {
            V v_env = args68[0];
            V v_it = args68[1];
            V v_p = args68[2];
            V v_dir = (v_cutBit({v_env, V(2)}) ? V(1) : (-V(1)));
            V v_r = (V(1) - v_E[L"inQuad"_k]({v_p}));
            V v_turn = ((v_dir * v_E[L"inQuad"_k]({v_p})) * v_DEG);
            V v_sc = maximum({V(0.02), (V(1) - (v_E[L"inQuad"_k]({v_p}) * V(0.94)))});
            V v_spiral = formula([=](Arguments args69) mutable -> V {
                V v_px = args69[0];
                V v_py = args69[1];
                V v_R = args69[2];
                V v_phi = (v_turn * (V(140) + (V(220) * (V(1) - root[L"clamp"_k]({(V(std::hypot((v_px).number(), (v_py).number())) / v_R)})))));
                V v_c = V(std::cos((v_phi).number()));
                V v_s = V(std::sin((v_phi).number()));
                return list({(((v_px * v_c) - (v_py * v_s)) * v_r), (((v_px * v_s) + (v_py * v_c)) * v_r), v_phi});
            });
            if(([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_layOf({v_it})[L"N"_k] == V(1)))){
                V v_px = (v_it[L"x"_k] - (v_env[L"W"_k] / V(2)));
                V v_py = (v_it[L"y"_k] - (v_env[L"H"_k] / V(2)));
                V item70 = v_spiral({v_px, v_py, (maximum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.5))});
                V v_nx = item70[0u];
                V v_ny = item70[1u];
                V v_phi = item70[2u];
                (v_it.at(L"x"_k) = ((v_env[L"W"_k] / V(2)) + v_nx));
                (v_it.at(L"y"_k) = ((v_env[L"H"_k] / V(2)) + v_ny));
                (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + (v_phi / v_DEG)));
                (v_it.at(L"size"_k) *= v_sc);
                (v_it.at(L"_m"_k) = V(nullptr));
            }else{
                V v_b = v_box({v_it});
                V v_ox = (v_b[L"cx"_k] - v_it[L"x"_k]);
                V v_oy = (v_b[L"cy"_k] - v_it[L"y"_k]);
                V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
                V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
                V v_R = maximum({V(1), (V(std::hypot((v_b[L"w"_k]).number(), (v_b[L"h"_k]).number())) * V(0.5))});
                v_addC({v_it, formula([=](Arguments args71) mutable -> V {
                    V v_i = args71[0];
                    V v_g = args71[1];
                    V v_px = ((v_g[L"x"_k] * v_sx) - v_ox);
                    V v_py = ((v_g[L"y"_k] * v_sy) - v_oy);
                    V item72 = v_spiral({v_px, v_py, v_R});
                    V v_nx = item72[0u];
                    V v_ny = item72[1u];
                    V v_phi = item72[2u];
                    return record({{L"dx"_k, (v_nx - v_px)}, {L"dy"_k, (v_ny - v_py)}, {L"rot"_k, (v_phi / v_DEG)}, {L"s"_k, v_sc}});
                })});
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.8), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"zoomThrough"_k) = record({
        {L"name"_k, L"手前へ抜ける"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V v_it = args73[1];
            V v_p = args73[2];
            V v_sz0 = v_it[L"size"_k];
            V v_single = ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_layOf({v_it})[L"N"_k] == V(1)));
            V v_maxK = maximum({V(1.3), ((maximum({v_env[L"W"_k], v_env[L"H"_k]}) * (v_single ? V(0.8) : V(1.6))) / maximum({V(1), v_sz0}))});
            V v_k = minimum({v_maxK, ((V(1) + (V(4.5) * v_E[L"inCubic"_k]({v_p}))) + (V(0.25) * v_p))});
            if(v_single){
                V v_kk = ((V(1) + (V(4.5) * v_E[L"inCubic"_k]({v_p}))) + (V(0.25) * v_p));
                (v_it.at(L"x"_k) = ((v_env[L"W"_k] / V(2)) + ((v_it[L"x"_k] - (v_env[L"W"_k] / V(2))) * v_kk)));
                (v_it.at(L"y"_k) = ((v_env[L"H"_k] / V(2)) + ((v_it[L"y"_k] - (v_env[L"H"_k] / V(2))) * v_kk)));
            }
            v_sizeAbout({v_it, v_k});
            V v_a = (V(1) - root[L"smooth"_k]({V(0.3), V(0.88), v_p}));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_a));
            if(V(v_a > V(0.01))){
                (v_it.at(L"echo"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}, {L"scale"_k, V(0.84)}, {L"a"_k, (V(0.45) * root[L"smooth"_k]({V(0), V(0.25), v_p}))}, {L"decay"_k, V(0.62)}}));
            }
            return {};
        })}
    }));
    (v_X.at(L"zoomFar"_k) = record({
        {L"name"_k, L"奥へ遠ざかる"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args74) mutable -> V {
            V v_env = args74[0];
            V v_it = args74[1];
            V v_p = args74[2];
            V v_sz0 = v_it[L"size"_k];
            V v_e = (V(1) - V(std::pow(((V(1) - v_p)).number(), (V(2.6)).number())));
            v_sizeAbout({v_it, (V(1) - (V(0.9) * v_e))});
            if(([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_layOf({v_it})[L"N"_k] == V(1)))){
                (v_it.at(L"x"_k) = root[L"lerp"_k]({v_it[L"x"_k], (v_env[L"W"_k] / V(2)), (v_e * V(0.85))}));
                (v_it.at(L"y"_k) = root[L"lerp"_k]({v_it[L"y"_k], (v_env[L"H"_k] / V(2)), (v_e * V(0.85))}));
            }
            (v_it.at(L"y"_k) -= ((v_sz0 * V(0.35)) * v_e));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.5), V(1), v_p}))));
            (v_it.at(L"echo"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, V(0)}, {L"dy"_k, ((v_sz0 * V(0.06)) * v_e)}, {L"scale"_k, V(1.2)}, {L"a"_k, (V(0.6) * root[L"smooth"_k]({V(0), V(0.2), v_p}))}, {L"decay"_k, V(0.62)}, {L"outline"_k, V(true)}}));
            return {};
        })}
    }));
    (v_X.at(L"spinOut"_k) = record({
        {L"name"_k, L"回って消える"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V v_it = args75[1];
            V v_p = args75[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_dir = (v_cutBit({v_env, V(3)}) ? V(1) : (-V(1)));
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_addC({v_it, formula([=](Arguments args76) mutable -> V {
                V v_i = args76[0];
                V v_g = args76[1];
                V v_n = args76[2];
                V v_q = v_win({v_p, v_ord({v_i, v_n}), V(0.45)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_e = v_E[L"inCubic"_k]({v_q});
                return record({{L"rot"_k, (((v_dir * ((v_i % V(2)) ? V(1) : V(0.8))) * V(250)) * v_E[L"inQuad"_k]({v_q}))}, {L"s"_k, maximum({V(0.01), (V(1) - v_e)})}, {L"dy"_k, ((((-V(std::sin(((V(3.141592653589793) * v_q)).number()))) * v_g[L"h"_k]) * v_sy) * V(0.18))}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.8), V(1), v_q}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"twist"_k) = record({
        {L"name"_k, L"ねじれ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args77) mutable -> V {
            V v_env = args77[0];
            V v_it = args77[1];
            V v_p = args77[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_back = v_mixC({v_colOf({v_it}), v_env[L"sc"_k][L"bg"_k], V(0.5)});
            V v_flat = (V(1) - v_E[L"inQuad"_k]({root[L"clamp"_k]({((v_p - V(0.55)) / V(0.45))})}));
            V v_e = V(std::pow((v_p).number(), (V(1.3)).number()));
            v_addC({v_it, formula([=](Arguments args78) mutable -> V {
                V v_i = args78[0];
                V v_g = args78[1];
                V v_n = args78[2];
                V v_th = ((v_e * (V(0.5) + (V(2) * v_ord({v_i, v_n})))) * V(3.141592653589793));
                V v_c = (V(std::cos((v_th).number())) * v_flat);
                V v_r = record({{L"color"_k, (V(v_c < V(0)) ? v_back : V{})}, {L"skew"_k, (v_vert ? V(0) : ((V(std::sin((v_th).number())) * V(12)) * v_flat))}});
                if(v_vert){
                    (v_r.at(L"sx"_k) = v_c);
                }else{
                    (v_r.at(L"sy"_k) = v_c);
                }
                return v_r;
            })});
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"waveOut"_k) = record({
        {L"name"_k, L"波で崩れる"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args79) mutable -> V {
            V v_env = args79[0];
            V v_it = args79[1];
            V v_p = args79[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            v_addC({v_it, formula([=](Arguments args80) mutable -> V {
                V v_i = args80[0];
                V v_g = args80[1];
                V v_n = args80[2];
                V v_q = v_win({v_p, v_ord({v_i, v_n}), V(0.55)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_A = (v_sz * V(0.42));
                return record({{L"dy"_k, (((-V(std::sin(((v_q * V(3.141592653589793))).number()))) * v_A) + (((v_q * v_q) * v_A) * V(2.6)))}, {L"dx"_k, ((v_q * v_A) * V(0.6))}, {L"rot"_k, ((V(std::sin((((v_q * V(3.141592653589793)) * V(1.5))).number())) * V(28)) + (v_q * V(30)))}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.45), V(1), v_q}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"blurOutStagger"_k) = record({
        {L"name"_k, L"字ごとボケ"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args81) mutable -> V {
            V v_env = args81[0];
            V v_it = args81[1];
            V v_p = args81[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_sz = v_it[L"size"_k];
            V v_bmax = (V(v_env[L"pass"_k] == L"main"_v) ? minimum({(v_sz * V(0.09)), (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.02))}) : V(0));
            v_addC({v_it, formula([=](Arguments args82) mutable -> V {
                V v_i = args82[0];
                V v_g = args82[1];
                V v_n = args82[2];
                V v_q = v_win({v_p, v_ord({v_i, v_n}), V(0.55)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_e = v_E[L"inOutSine"_k]({v_q});
                return record({{L"blur"_k, (v_e * v_bmax)}, {L"a"_k, (V(1) - v_q)}, {L"dy"_k, (((-v_e) * v_sz) * V(0.12))}, {L"s"_k, (V(1) + (v_e * V(0.22)))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"undraw"_k) = record({
        {L"name"_k, L"線に戻る"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"outDur"_k, formula([=](Arguments args83) mutable -> V {
            V v_dur = args83[0];
            return root[L"clamp"_k]({(v_dur * V(0.36)), V(0.25), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V v_it = args84[1];
            V v_p = args84[2];
            V v_a = root[L"clamp"_k]({(v_p / V(0.3))});
            V v_b = root[L"clamp"_k]({((v_p - V(0.24)) / V(0.76))});
            (v_it.at(L"stroke"_k) = maximum({([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"stroke"_k]), (v_it[L"size"_k] * V(0.022))}));
            if(V(!v_it[L"strokeColor"_k])){
                (v_it.at(L"strokeColor"_k) = v_colOf({v_it}));
            }
            (v_it.at(L"fillAlpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"fillAlpha"_k]) * (V(1) - v_E[L"inOutSine"_k]({v_a}))));
            if(V(v_b > V(0))){
                (v_it.at(L"dash"_k) = maximum({V(0.002), (V(1) - v_E[L"inOutSine"_k]({v_b}))}));
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"outlineOut"_k) = record({
        {L"name"_k, L"塗りが抜ける"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V v_it = args85[1];
            V v_p = args85[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_lw = maximum({V(1), (v_it[L"size"_k] * V(0.024))});
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_Q = formula([=](Arguments args86) mutable -> V {
                V v_i = args86[0];
                V v_n = args86[1];
                return v_win({v_p, v_ord({v_i, v_n}), V(0.35)});
            });
            V v_fill = formula([=](Arguments args87) mutable -> V {
                V v_i = args87[0];
                V v_g = args87[1];
                V v_n = args87[2];
                V v_q = v_Q({v_i, v_n});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                V v_k = v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_q / V(0.7))})});
                if(V(v_k >= V(0.999))){
                    return v_HIDE;
                }
                return record({{L"clipY"_k, list({((-V(0.72)) + (V(1.44) * v_k)), V(1.2)})}});
            });
            V v_line = formula([=](Arguments args88) mutable -> V {
                V v_i = args88[0];
                V v_g = args88[1];
                V v_n = args88[2];
                V v_q = v_Q({v_i, v_n});
                if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                    return v_HIDE;
                }
                V v_u = root[L"clamp"_k]({((v_q - V(0.68)) / V(0.32))});
                return record({{L"outline"_k, V(true)}, {L"s"_k, (V(1) + (V(0.3) * v_E[L"outCubic"_k]({v_u})))}, {L"a"_k, (minimum({V(1), (v_q * V(8))}) * (V(1) - v_u))}});
            });
            v_withCopies({v_it, v_fill, list({v_line}), record({{L"stroke"_k, v_lw}, {L"strokeColor"_k, v_acc}, {L"fill"_k, V(true)}})});
            return {};
        })}
    }));
    (v_X.at(L"irisClose"_k) = record({
        {L"name"_k, L"アイリス"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args89) mutable -> V {
            V v_env = args89[0];
            V v_it = args89[1];
            V v_p = args89[2];
            V v_b = v_box({v_it});
            V v_c = v_toD({v_it, (v_b[L"cx"_k] - v_it[L"x"_k]), (v_b[L"cy"_k] - v_it[L"y"_k])});
            V v_R0 = ((V(std::hypot((v_b[L"w"_k]).number(), (v_b[L"h"_k]).number())) * V(0.5)) + (v_it[L"size"_k] * V(0.12)));
            V v_r = (v_R0 * (V(1) - v_E[L"inOutCubic"_k]({v_p})));
            if(V(v_r < V(0.5))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args90) mutable -> V {
                V v_ctx = args90[0];
                v_ctx.invoke(L"moveTo"_k, {(v_c[V(0)] + v_r), v_c[V(1)]});
                v_ctx.invoke(L"arc"_k, {v_c[V(0)], v_c[V(1)], v_r, V(0), v_TAU});
                return {};
            }));
            V v_lw = maximum({V(1.5), (v_it[L"size"_k] * V(0.035))});
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_a = (minimum({V(1), (v_p * V(6))}) * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p})));
            v_chainPost({v_it, formula([=](Arguments args91) mutable -> V {
                V v_env2 = args91[0];
                return v_env2.invoke(L"circle"_k, {v_c[V(0)], v_c[V(1)], (v_r + (v_lw * V(0.5))), V(nullptr), v_acc, v_lw, v_a, V(false)});
            })});
            return {};
        })}
    }));
    (v_X.at(L"diagWipeOut"_k) = record({
        {L"name"_k, L"斜めワイプ"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args92) mutable -> V {
            V v_env = args92[0];
            V v_it = args92[1];
            V v_p = args92[2];
            V v_bb = v_dBox({v_it, (v_it[L"size"_k] * V(0.15))});
            V v_v = (shift(root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(77)}), V(3)) & V(3));
            V v_W = v_env[L"W"_k];
            V v_H = v_env[L"H"_k];
            V v_ang = (list({V(22), (-V(22)), V(158), V(202)})[v_v] * v_DEG);
            V v_d = list({V(std::cos((v_ang).number())), V(std::sin((v_ang).number()))});
            V v_t = list({(-v_d[V(1)]), v_d[V(0)]});
            V v_cs = list({list({v_bb[L"x0"_k], v_bb[L"y0"_k]}), list({v_bb[L"x1"_k], v_bb[L"y0"_k]}), list({v_bb[L"x0"_k], v_bb[L"y1"_k]}), list({v_bb[L"x1"_k], v_bb[L"y1"_k]}), list({V(0), V(0)}), list({v_W, V(0)}), list({V(0), v_H}), list({v_W, v_H})});
            V v_us = v_cs.invoke(L"map"_k, {formula([&](Arguments args93) mutable -> V {
                V v_q = args93[0];
                return ((v_q[V(0)] * v_d[V(0)]) + (v_q[V(1)] * v_d[V(1)]));
            })});
            V v_ws = v_cs.invoke(L"slice"_k, {V(4)}).invoke(L"map"_k, {formula([&](Arguments args94) mutable -> V {
                V v_q = args94[0];
                return ((v_q[V(0)] * v_t[V(0)]) + (v_q[V(1)] * v_t[V(1)]));
            })});
            V v_u0 = minimum(flatten({v_us}).items());
            V v_u1 = maximum(flatten({v_us}).items());
            V v_w0 = minimum(flatten({v_ws}).items());
            V v_w1 = maximum(flatten({v_ws}).items());
            V v_th = maximum({V(2), (minimum({v_W, v_H}) * V(0.011))});
            V v_s = root[L"lerp"_k]({(v_u0 - v_th), (v_u1 + v_th), v_E[L"inOutCubic"_k]({v_p})});
            if(V(v_p >= V(0.999))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_L = ((v_W + v_H) * V(3));
            V v_pt = formula([=](Arguments args95) mutable -> V {
                V v_u = args95[0];
                V v_w = args95[1];
                return list({((v_d[V(0)] * v_u) + (v_t[V(0)] * v_w)), ((v_d[V(1)] * v_u) + (v_t[V(1)] * v_w))});
            });
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args96) mutable -> V {
                V v_ctx = args96[0];
                V v_a = v_pt({v_s, (v_w0 - v_L)});
                V v_b2 = v_pt({v_s, (v_w1 + v_L)});
                V v_c = v_pt({(v_s + v_L), (v_w1 + v_L)});
                V v_e = v_pt({(v_s + v_L), (v_w0 - v_L)});
                v_ctx.invoke(L"moveTo"_k, {v_a[V(0)], v_a[V(1)]});
                v_ctx.invoke(L"lineTo"_k, {v_b2[V(0)], v_b2[V(1)]});
                v_ctx.invoke(L"lineTo"_k, {v_c[V(0)], v_c[V(1)]});
                v_ctx.invoke(L"lineTo"_k, {v_e[V(0)], v_e[V(1)]});
                v_ctx.invoke(L"closePath"_k);
                return {};
            }));
            if(V(V(std::abs((([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))).number())) < V(0.000001))){
                V v_acc = v_env[L"sc"_k][L"accent"_k];
                V v_pad = (maximum({v_W, v_H}) * V(0.1));
                v_chainPost({v_it, formula([=](Arguments args97) mutable -> V {
                    V v_env2 = args97[0];
                    return v_env2.invoke(L"poly"_k, {list({v_pt({(v_s - v_th), (v_w0 - v_pad)}), v_pt({v_s, (v_w0 - v_pad)}), v_pt({v_s, (v_w1 + v_pad)}), v_pt({(v_s - v_th), (v_w1 + v_pad)})}), v_acc, V(1), V(false)});
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"blindsClose"_k) = record({
        {L"name"_k, L"ブラインド"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args98) mutable -> V {
            V v_env = args98[0];
            V v_it = args98[1];
            V v_p = args98[2];
            V v_bb = v_dBox({v_it, (v_it[L"size"_k] * V(0.2))});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_span = (v_vert ? (v_bb[L"x1"_k] - v_bb[L"x0"_k]) : (v_bb[L"y1"_k] - v_bb[L"y0"_k]));
            V v_cnt = root[L"clamp"_k]({V(std::ceil(((v_span / maximum({V(4), (v_it[L"size"_k] * V(0.26))}))).number())), V(2), V(90)});
            V v_pitch = (v_span / v_cnt);
            V v_hs = list({});
            V v_any = V(false);
            for(V v_j = V(0); V(v_j < v_cnt); (v_j++)){
                verifyBudget();
                V v_h = (v_pitch * (V(1) - V(std::pow((v_win({v_p, (V(v_cnt > V(1)) ? (v_j / (v_cnt - V(1))) : V(0)), V(0.4)})).number(), (V(0.85)).number()))));
                v_hs.invoke(L"push"_k, {v_h});
                if(V(v_h > V(0.05))){
                    (v_any = V(true));
                }
            }
            if(V(!v_any)){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args99) mutable -> V {
                V v_ctx = args99[0];
                for(V v_j = V(0); V(v_j < v_cnt); (v_j++)){
                    verifyBudget();
                    V v_h = v_hs[v_j];
                    if(V(v_h <= V(0.05))){
                        continue;
                    }
                    if(v_vert){
                        v_ctx.invoke(L"rect"_k, {((v_bb[L"x0"_k] + (v_j * v_pitch)) + ((v_pitch - v_h) / V(2))), v_bb[L"y0"_k], v_h, (v_bb[L"y1"_k] - v_bb[L"y0"_k])});
                    }else{
                        v_ctx.invoke(L"rect"_k, {v_bb[L"x0"_k], ((v_bb[L"y0"_k] + (v_j * v_pitch)) + ((v_pitch - v_h) / V(2))), (v_bb[L"x1"_k] - v_bb[L"x0"_k]), v_h});
                    }
                }
                return {};
            }));
            return {};
        })}
    }));
    (v_X.at(L"checkerOut"_k) = record({
        {L"name"_k, L"市松"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args100) mutable -> V {
            V v_env = args100[0];
            V v_it = args100[1];
            V v_p = args100[2];
            V v_bb = v_dBox({v_it, (v_it[L"size"_k] * V(0.15))});
            V v_w = (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
            V v_h = (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
            V v_cell = maximum({V(4), (v_it[L"size"_k] * V(0.26))});
            while(V(((v_w / v_cell) * (v_h / v_cell)) > V(420))){
                verifyBudget();
                (v_cell *= V(1.25));
            }
            V v_nx = V(std::ceil(((v_w / v_cell)).number()));
            V v_ny = V(std::ceil(((v_h / v_cell)).number()));
            V v_dg = maximum({V(1), ((v_nx + v_ny) - V(2))});
            V v_rs = list({});
            V v_any = V(false);
            for(V v_y = V(0); V(v_y < v_ny); (v_y++)){
                verifyBudget();
                for(V v_x = V(0); V(v_x < v_nx); (v_x++)){
                    verifyBudget();
                    V v_st = ((((v_x + v_y) & V(1)) * V(0.42)) + (((v_x + v_y) / v_dg) * V(0.3)));
                    V v_k = (V(1) - v_E[L"inQuad"_k]({root[L"clamp"_k]({((v_p - v_st) / V(0.28))})}));
                    if(V(v_k > V(0.02))){
                        (v_any = V(true));
                        v_rs.invoke(L"push"_k, {list({(v_bb[L"x0"_k] + ((v_x + V(0.5)) * v_cell)), (v_bb[L"y0"_k] + ((v_y + V(0.5)) * v_cell)), ((v_cell * v_k) + (V(v_k > V(0.98)) ? V(0.8) : V(0)))})});
                    }
                }
            }
            if(V(!v_any)){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args101) mutable -> V {
                V v_ctx = args101[0];
                V sourceentry102 = v_rs;
                for(V entry102 : sourceentry102.each()){
                    verifyBudget();
                    V item103 = entry102;
                    V v_cx = item103[0u];
                    V v_cy = item103[1u];
                    V v_s = item103[2u];
                    v_ctx.invoke(L"rect"_k, {(v_cx - (v_s / V(2))), (v_cy - (v_s / V(2))), v_s, v_s});
                }
                return {};
            }));
            return {};
        })}
    }));
    (v_X.at(L"splitApart"_k) = record({
        {L"name"_k, L"上下に割れる"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args104) mutable -> V {
            V v_env = args104[0];
            V v_it = args104[1];
            V v_p = args104[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_sz = v_it[L"size"_k];
            V v_crack = root[L"clamp"_k]({(v_p / V(0.2))});
            V v_u = root[L"clamp"_k]({((v_p - V(0.16)) / V(0.84))});
            V v_e = v_E[L"outCubic"_k]({v_u});
            V v_off = (((v_crack * v_sz) * V(0.03)) + ((v_sz * V(0.75)) * v_e));
            V v_a = (V(1) - root[L"smooth"_k]({V(0.35), V(1), v_u}));
            V v_sq = (V(1) - (V(0.35) * v_e));
            V v_half = formula([=](Arguments args105) mutable -> V {
                V v_sgn = args105[0];
                return formula([=](Arguments ) mutable -> V {
                    return (v_vert ? record({{L"clipX"_k, (V(v_sgn < V(0)) ? list({(-V(1.6)), V(0.012)}) : list({V(0), V(1.6)}))}, {L"dx"_k, (v_sgn * v_off)}, {L"dy"_k, ((v_sgn * v_off) * V(0.3))}, {L"sx"_k, v_sq}, {L"a"_k, v_a}}) : record({{L"clipY"_k, (V(v_sgn < V(0)) ? list({(-V(1.6)), V(0.012)}) : list({V(0), V(1.6)}))}, {L"dy"_k, (v_sgn * v_off)}, {L"dx"_k, ((v_sgn * v_off) * V(0.3))}, {L"sy"_k, v_sq}, {L"a"_k, v_a}}));
                });
            });
            v_withCopies({v_it, v_half({(-V(1))}), list({v_half({V(1)})})});
            V v_fl = (root[L"clamp"_k]({(v_p / V(0.2))}) * (V(1) - root[L"smooth"_k]({V(0.55), V(1), v_p})));
            if(V(v_fl > V(0.02))){
                V v_lines = v_lineExt({v_it});
                V v_acc = v_env[L"sc"_k][L"accent"_k];
                V v_lw = maximum({V(1.5), (v_sz * (V(0.02) + (V(0.05) * v_e)))});
                V v_pad = (v_sz * (V(0.15) + (V(0.5) * v_e)));
                v_chainPost({v_it, formula([=](Arguments args107) mutable -> V {
                    V v_env2 = args107[0];
                    V v_it2 = args107[1];
                    return v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                        V sourceentry109 = v_lines;
                        for(V entry109 : sourceentry109.each()){
                            verifyBudget();
                            V v_L = entry109;
                            if(v_vert){
                                V v_x = ((v_L[L"x0"_k] + v_L[L"x1"_k]) / V(2));
                                v_env2.invoke(L"rect"_k, {(v_x - (v_lw / V(2))), (v_L[L"y0"_k] - v_pad), v_lw, ((v_L[L"y1"_k] - v_L[L"y0"_k]) + (v_pad * V(2))), v_acc, v_fl, V(false)});
                            }else{
                                V v_y = ((v_L[L"y0"_k] + v_L[L"y1"_k]) / V(2));
                                v_env2.invoke(L"rect"_k, {(v_L[L"x0"_k] - v_pad), (v_y - (v_lw / V(2))), ((v_L[L"x1"_k] - v_L[L"x0"_k]) + (v_pad * V(2))), v_lw, v_acc, v_fl, V(false)});
                            }
                        }
                        return {};
                    })});
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"vSliceDrop"_k) = record({
        {L"name"_k, L"縦スライス落下"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args110) mutable -> V {
            V v_dur = args110[0];
            return root[L"clamp"_k]({(v_dur * V(0.34)), V(0.25), V(0.62)});
        })},
        {L"apply"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V v_it = args111[1];
            V v_p = args111[2];
            V v_bb = v_dBox({v_it, (v_it[L"size"_k] * V(0.35))});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_w = (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
            V v_n = root[L"clamp"_k]({round((v_w / (v_it[L"size"_k] * V(0.24)))), V(4), V(14)});
            V v_D = ((v_env[L"H"_k] - v_bb[L"y0"_k]) + v_it[L"size"_k]);
            V v_out = list({});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_d0 = (root[L"r"_k]({v_seed, v_k, V(301)}) * V(0.45));
                V v_q = root[L"clamp"_k]({((v_p - v_d0) / V(0.55))});
                V v_dy = ((((v_q * v_q) * V(1.05)) - (V(std::sin(((V(3.141592653589793) * root[L"clamp"_k]({(v_q / V(0.25))}))).number())) * V(0.012))) * v_D);
                v_out.invoke(L"push"_k, {list({(v_bb[L"x0"_k] + ((v_k * v_w) / v_n)), ((v_bb[L"x0"_k] + (((v_k + V(1)) * v_w) / v_n)) + V(0.6)), v_dy})});
            }
            (v_it.at(L"vbands"_k) = v_out);
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.95), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"melt"_k) = record({
        {L"name"_k, L"溶ける"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args112) mutable -> V {
            V v_dur = args112[0];
            return root[L"clamp"_k]({(v_dur * V(0.4)), V(0.3), V(0.8)});
        })},
        {L"minDur"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args113) mutable -> V {
            V v_env = args113[0];
            V v_it = args113[1];
            V v_p = args113[2];
            V v_b0 = v_box({v_it});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            v_scaleAbout({v_it, (V(1) - (V(0.05) * v_p)), (V(1) + (V(0.8) * v_E[L"inQuad"_k]({v_p}))), (v_b0[L"cx"_k] - v_it[L"x"_k]), (v_b0[L"y0"_k] - v_it[L"y"_k])});
            V v_bb = v_dBox({v_it, (v_sz * V(0.35))});
            V v_w = (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
            V v_n = root[L"clamp"_k]({round((v_w / (v_sz * (V(v_layOf({v_it})[L"N"_k] == V(1)) ? V(0.3) : V(0.15))))), V(4), V(16)});
            V v_e = v_E[L"inQuad"_k]({v_p});
            V v_out = list({});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_drip = (V(0.5) + (V(0.5) * root[L"noise1"_k]({(v_k * V(0.6)), v_seed})));
                V v_spike = (V(root[L"r"_k]({v_seed, v_k, V(311)}) < V(0.3)) ? root[L"r"_k]({v_seed, v_k, V(312)}) : V(0));
                v_out.invoke(L"push"_k, {list({(v_bb[L"x0"_k] + ((v_k * v_w) / v_n)), ((v_bb[L"x0"_k] + (((v_k + V(1)) * v_w) / v_n)) + V(0.6)), ((v_e * v_sz) * ((V(0.1) + (V(1.3) * v_drip)) + (V(1.1) * v_spike)))})});
            }
            (v_it.at(L"vbands"_k) = v_out);
            (v_it.at(L"color"_k) = v_mixC({v_colOf({v_it}), v_env[L"sc"_k][L"accent"_k], (root[L"smooth"_k]({V(0.3), V(0.9), v_p}) * V(0.45))}));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.55), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"dissolve"_k) = record({
        {L"name"_k, L"ほろほろ"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"pieces"_k, V(true)},
        {L"apply"_k, formula([=](Arguments args114) mutable -> V {
            V v_env = args114[0];
            V v_it = args114[1];
            V v_p = args114[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_b = v_dBox({v_it, V(0)});
            V v_bw = maximum({V(1), (v_b[L"x1"_k] - v_b[L"x0"_k])});
            (v_it.at(L"shatter"_k) = V(true));
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args115) mutable -> V {
                V v_ci = args115[0];
                V v_pj = args115[1];
                V v_pc = args115[2];
                V v_ox = args115[3];
                V v_t0 = ((root[L"r"_k]({v_seed, v_ci, v_pj, V(71)}) * V(0.5)) + (root[L"clamp"_k]({(((v_ox + v_it[L"x"_k]) - v_b[L"x0"_k]) / v_bw)}) * V(0.25)));
                V v_x = ((v_p - v_t0) / V(0.25));
                if(V(v_x <= V(0))){
                    return root[L"PID"_k];
                }
                if(V(v_x >= V(1))){
                    return V(nullptr);
                }
                return root[L"PT"_k]({V(0), (((-v_x) * v_sz) * V(0.05)), V(0), (V(1) + (V(0.3) * v_x)), V(1), V(0), (V(1) - v_x)});
            })});
            if(([&](V t)->V{return bool(t) ? t : v_it[L"pattern"_k];})(([&](V t)->V{return bool(t) ? t : V((v_it[L"dash"_k]).present());})(([&](V t)->V{return bool(t) ? t : V(v_it[L"fill"_k] == V(false));})(v_it[L"gradient"_k])))){
                V v_step = v_env[L"step"_k];
                v_addC({v_it, formula([=](Arguments args116) mutable -> V {
                    V v_i = args116[0];
                    V v_t0 = (root[L"r"_k]({v_seed, v_i, V(72)}) * V(0.7));
                    return (V(v_p > (v_t0 + V(0.3))) ? v_HIDE : (([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_seed, v_step, v_i, V(73)}) < ((v_p - v_t0) / V(0.3))) : t;})(V(v_p > v_t0)) ? v_HIDE : V(nullptr)));
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"backspace"_k) = record({
        {L"name"_k, L"バックスペース"_v},
        {L"tags"_k, list({L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"cursor"_k, V(true)},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args117) mutable -> V {
            V v_dur = args117[0];
            V v_n = args117[1];
            return root[L"clamp"_k]({(V(0.2) + (v_n * V(0.035))), V(0.3), maximum({V(0.3), minimum({V(0.9), (v_dur * V(0.45))})})});
        })},
        {L"apply"_k, formula([=](Arguments args118) mutable -> V {
            V v_env = args118[0];
            V v_it = args118[1];
            V v_p = args118[2];
            V v_lay = v_layOf({v_it});
            V v_n = v_lay[L"N"_k];
            if(V(!v_n)){
                return V{};
            }
            V v_N = v_cutN({v_env});
            V v_single = ([&](V t)->V{return bool(t) ? V(v_N > V(1)) : t;})(V(v_n == V(1)));
            V v_sel = ([&](V t)->V{return bool(t) ? V((root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(601)}) & V(1)) == V(1)) : t;})(V(!v_single));
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_sz = v_it[L"size"_k];
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_blink = V((V(std::floor(((v_env[L"ltb"_k] * V(5))).number())) % V(2)) == V(0));
            V v_cw = maximum({V(2), (v_sz * V(0.07))});
            V v_cursorAfter = formula([=](Arguments args119) mutable -> V {
                V v_g = args119[0];
                return (v_vert ? list({((v_g[L"x"_k] * v_sx) - ((v_sz * v_sx) * V(0.48))), (((v_g[L"y"_k] + (v_g[L"h"_k] / V(2))) * v_sy) + (v_sz * V(0.05))), ((v_sz * v_sx) * V(0.96)), v_cw}) : list({(((v_g[L"x"_k] + (v_g[L"w"_k] / V(2))) * v_sx) + (v_sz * V(0.05))), ((v_g[L"y"_k] * v_sy) - ((v_sz * v_sy) * V(0.5))), v_cw, (v_sz * v_sy)}));
            });
            V v_cursorBefore = formula([=](Arguments args120) mutable -> V {
                V v_g = args120[0];
                return (v_vert ? list({((v_g[L"x"_k] * v_sx) - ((v_sz * v_sx) * V(0.48))), ((((v_g[L"y"_k] - (v_g[L"h"_k] / V(2))) * v_sy) - (v_sz * V(0.05))) - v_cw), ((v_sz * v_sx) * V(0.96)), v_cw}) : list({((((v_g[L"x"_k] - (v_g[L"w"_k] / V(2))) * v_sx) - (v_sz * V(0.05))) - v_cw), ((v_g[L"y"_k] * v_sy) - ((v_sz * v_sy) * V(0.5))), v_cw, (v_sz * v_sy)}));
            });
            V v_drawCur = formula([=](Arguments args121) mutable -> V {
                V v_r = args121[0];
                return v_chainPost({v_it, formula([=](Arguments args122) mutable -> V {
                    V v_env2 = args122[0];
                    V v_it2 = args122[1];
                    return v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                        return v_env2.invoke(L"rect"_k, {v_r[V(0)], v_r[V(1)], v_r[V(2)], v_r[V(3)], v_acc, V(1), V(false)});
                    })});
                })});
            });
            if(v_single){
                V v_j = root[L"clamp"_k]({round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))), V(0), (v_N - V(1))});
                V v_del = V(std::pow((root[L"clamp"_k]({((v_p - V(0.1)) / V(0.8))})).number(), (V(1.3)).number()));
                V v_tj = (((v_N - V(1)) - v_j) / v_N);
                V v_g = v_lay[V(0)];
                if(V(v_del > v_tj)){
                    v_addC({v_it, formula([=](Arguments ) mutable -> V {
                        return v_HIDE;
                    })});
                }
                V v_cur = V(nullptr);
                if(V(v_p < V(0.94))){
                    if(([&](V t)->V{return bool(t) ? V(v_del <= V(0)) : t;})(V(v_j == (v_N - V(1))))){
                        (v_cur = (v_blink ? v_cursorAfter({v_g}) : V(nullptr)));
                    }else{
                        if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_del <= (v_tj + (V(1) / v_N)));})(V(v_j == V(0))) : t;})(V(v_del > v_tj))){
                            (v_cur = (([&](V t)->V{return bool(t) ? V(!v_blink) : t;})(([&](V t)->V{return bool(t) ? V(v_del >= V(1)) : t;})(V(v_j == V(0)))) ? V(nullptr) : v_cursorBefore({v_g})));
                        }
                    }
                }
                if(v_cur){
                    v_drawCur({v_cur});
                }
                return V{};
            }
            V v_vis = v_lay.invoke(L"filter"_k, {formula([&](Arguments args125) mutable -> V {
                V v_g = args125[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            if(V(!v_vis[L"length"_k])){
                return V{};
            }
            if(v_sel){
                V v_s = V(std::ceil(((v_vis[L"length"_k] * v_E[L"outQuad"_k]({root[L"clamp"_k]({(v_p / V(0.42))})}))).number()));
                V v_from = (v_vis[L"length"_k] - v_s);
                if(V(v_p >= V(0.55))){
                    v_addC({v_it, formula([=](Arguments ) mutable -> V {
                        return v_HIDE;
                    })});
                }else{
                    if(V(v_s > V(0))){
                        V v_selIdx = collection(v_vis.invoke(L"slice"_k, {v_from}).invoke(L"map"_k, {formula([&](Arguments args127) mutable -> V {
                            V v_g = args127[0];
                            return v_g[L"i"_k];
                        })}));
                        v_chainPre({v_it, formula([=](Arguments args128) mutable -> V {
                            V v_env2 = args128[0];
                            V v_it2 = args128[1];
                            return v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                                V sourceentry130 = v_vis.invoke(L"slice"_k, {v_from});
                                for(V entry130 : sourceentry130.each()){
                                    verifyBudget();
                                    V v_g = entry130;
                                    if(v_vert){
                                        v_env2.invoke(L"rect"_k, {((v_g[L"x"_k] * v_sx) - ((v_sz * v_sx) * V(0.6))), (((v_g[L"y"_k] - (v_g[L"h"_k] / V(2))) * v_sy) - V(0.5)), ((v_sz * v_sx) * V(1.2)), (((v_g[L"h"_k] * v_sy) + ((v_sz * ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k])) * v_sy)) + V(1)), v_acc, V(1), V(true)});
                                    }else{
                                        v_env2.invoke(L"rect"_k, {(((v_g[L"x"_k] - (v_g[L"w"_k] / V(2))) * v_sx) - V(0.5)), ((v_g[L"y"_k] * v_sy) - ((v_sz * v_sy) * V(0.6))), (((v_g[L"w"_k] * v_sx) + ((v_sz * ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k])) * v_sx)) + V(1)), ((v_sz * v_sy) * V(1.2)), v_acc, V(1), V(true)});
                                    }
                                }
                                return {};
                            })});
                        })});
                        v_addC({v_it, formula([=](Arguments args131) mutable -> V {
                            V v_i = args131[0];
                            return (v_selIdx.invoke(L"has"_k, {v_i}) ? record({{L"color"_k, v_bg}}) : V(nullptr));
                        })});
                    }
                }
                if(V(v_p < V(0.94))){
                    V v_g0 = v_vis[minimum({(v_vis[L"length"_k] - V(1)), v_from})];
                    if(V(v_p >= V(0.55))){
                        if(v_blink){
                            v_drawCur({v_cursorBefore({v_vis[V(0)]})});
                        }
                    }else{
                        if(V(v_s == V(0))){
                            if(v_blink){
                                v_drawCur({v_cursorAfter({v_vis[(v_vis[L"length"_k] - V(1))]})});
                            }
                        }else{
                            v_drawCur({v_cursorBefore({v_g0})});
                        }
                    }
                }
                return V{};
            }
            V v_del = V(std::pow((root[L"clamp"_k]({((v_p - V(0.1)) / V(0.8))})).number(), (V(1.3)).number()));
            V v_k = (v_vis[L"length"_k] - minimum({v_vis[L"length"_k], V(std::floor(((v_del * (v_vis[L"length"_k] + V(0.999)))).number()))}));
            V v_keep = (V(v_k > V(0)) ? v_vis[(v_k - V(1))][L"i"_k] : (-V(1)));
            if(V(v_k < v_vis[L"length"_k])){
                v_addC({v_it, formula([=](Arguments args132) mutable -> V {
                    V v_i = args132[0];
                    return (V(v_i > v_keep) ? v_HIDE : V(nullptr));
                })});
            }
            if(V(v_p < V(0.94))){
                V v_idle = ([&](V t)->V{return bool(t) ? t : V(v_k == V(0));})(V(v_p < V(0.1)));
                if(([&](V t)->V{return bool(t) ? t : v_blink;})(V(!v_idle))){
                    v_drawCur({(V(v_k > V(0)) ? v_cursorAfter({v_vis[(v_k - V(1))]}) : v_cursorBefore({v_vis[V(0)]}))});
                }
            }
            return {};
        })}
    }));
    (v_X.at(L"scrambleOut"_k) = record({
        {L"name"_k, L"記号化"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args133) mutable -> V {
            V v_env = args133[0];
            V v_it = args133[1];
            V v_p = args133[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            v_addC({v_it, formula([=](Arguments args134) mutable -> V {
                V v_i = args134[0];
                V v_g = args134[1];
                V v_n = args134[2];
                V v_q = v_win({v_p, ((V(0.65) * v_ord({v_i, v_n})) + (V(0.35) * root[L"r"_k]({v_seed, v_i, V(701)}))), V(0.55)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_seed, v_i, v_step, V(703)}) < ((v_q - V(0.55)) * V(2.4))) : t;})(V(v_q > V(0.55)))){
                    return v_HIDE;
                }
                return record({{L"ch"_k, v_POOL[(root[L"h"_k]({v_seed, v_i, v_step, V(702)}) % v_POOL[L"length"_k])]}, {L"color"_k, (V(root[L"r"_k]({v_seed, v_i, v_step, V(704)}) < V(0.3)) ? v_acc : V{})}, {L"s"_k, (V(1) - (V(0.35) * root[L"smooth"_k]({V(0.4), V(1), v_q})))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"glitchDissolve"_k) = record({
        {L"name"_k, L"ブロック化"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args135) mutable -> V {
            V v_env = args135[0];
            V v_it = args135[1];
            V v_p = args135[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_sz = v_it[L"size"_k];
            V v_lay = v_layOf({v_it});
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_c0 = v_colOf({v_it});
            V v_cols = list({v_c0, v_acc, ([&](V t)->V{return bool(t) ? t : v_acc;})(v_env[L"sc"_k][L"ghostA"_k]), ([&](V t)->V{return bool(t) ? t : v_c0;})(v_env[L"sc"_k][L"ghostB"_k])});
            V v_T = formula([=](Arguments args136) mutable -> V {
                V v_i = args136[0];
                return (root[L"r"_k]({v_seed, v_i, V(801)}) * V(0.55));
            });
            v_addC({v_it, formula([=](Arguments args137) mutable -> V {
                V v_i = args137[0];
                V v_q = ((v_p - v_T({v_i})) / V(0.45));
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(0.3))){
                    return v_HIDE;
                }
                V v_r = root[L"r"_k]({v_seed, v_i, v_step, V(802)});
                V v_cut = (root[L"rs"_k]({v_seed, v_i, v_step, V(804)}) * V(0.35));
                return record({{L"dx"_k, ((root[L"rs"_k]({v_seed, v_i, v_step, V(803)}) * v_sz) * V(0.12))}, {L"clipY"_k, (V(v_r < V(0.5)) ? list({(-V(1.2)), v_cut}) : list({v_cut, V(1.2)}))}, {L"color"_k, (V(v_r < V(0.25)) ? v_acc : V{})}});
            })});
            v_chainPost({v_it, formula([=](Arguments args138) mutable -> V {
                V v_env2 = args138[0];
                V v_it2 = args138[1];
                return v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V sourceentry140 = v_lay;
                    for(V entry140 : sourceentry140.each()){
                        verifyBudget();
                        V v_g = entry140;
                        if(v_isSp({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_q = ((v_p - v_T({v_g[L"i"_k]})) / V(0.45));
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                            continue;
                        }
                        V v_cnt = V(std::ceil(((V(5) * (V(1) - (v_q * V(0.8))))).number()));
                        for(V v_b = V(0); V(v_b < v_cnt); (v_b++)){
                            verifyBudget();
                            V v_hk = ((v_g[L"i"_k] * V(8)) + v_b);
                            if(V(root[L"r"_k]({v_seed, v_hk, v_step, V(805)}) < (v_q * V(0.55)))){
                                continue;
                            }
                            V v_w = ((v_sz * root[L"rr"_k]({V(0.12), V(0.6), v_seed, v_hk, v_step, V(806)})) * (V(1) - (v_q * V(0.5))));
                            V v_h = (v_sz * root[L"rr"_k]({V(0.06), V(0.3), v_seed, v_hk, v_step, V(807)}));
                            V v_x = (((v_g[L"x"_k] * v_sx) + ((root[L"rs"_k]({v_seed, v_hk, v_step, V(808)}) * v_sz) * V(0.34))) - (v_w / V(2)));
                            V v_y = (((v_g[L"y"_k] * v_sy) + ((root[L"rs"_k]({v_seed, v_hk, v_step, V(809)}) * v_sz) * V(0.34))) - (v_h / V(2)));
                            v_env2.invoke(L"rect"_k, {v_x, v_y, v_w, v_h, v_cols[(root[L"h"_k]({v_seed, v_hk, v_step, V(810)}) % v_cols[L"length"_k])], V(1), V(false)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    }));
    (v_X.at(L"echoOut"_k) = record({
        {L"name"_k, L"残響"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args141) mutable -> V {
            V v_env = args141[0];
            V v_it = args141[1];
            V v_p = args141[2];
            V v_b = v_box({v_it});
            V v_ax = (v_b[L"cx"_k] - v_it[L"x"_k]);
            V v_ay = (v_b[L"cy"_k] - v_it[L"y"_k]);
            V v_a0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_sz = v_it[L"size"_k];
            V v_lw = maximum({V(1), (v_sz * V(0.016))});
            V v_col = v_colOf({v_it});
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            (v_it.at(L"alpha"_k) = (v_a0 * (V(1) - v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_p / V(0.45))})}))));
            v_chainPost({v_it, formula([=](Arguments args142) mutable -> V {
                V v_env2 = args142[0];
                V v_it2 = args142[1];
                for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                    verifyBudget();
                    V v_q = root[L"clamp"_k]({((v_p - (v_k * V(0.15))) / V(0.55))});
                    if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                        continue;
                    }
                    V v_s = (V(1) + ((V(0.5) * v_E[L"outCubic"_k]({v_q})) * (V(1) + (v_k * V(0.2)))));
                    V item143 = v_rot2({(v_ax * (V(1) - v_s)), (v_ay * (V(1) - v_s)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it2[L"rot"_k]) * v_DEG)});
                    V v_dx = item143[0u];
                    V v_dy = item143[1u];
                    root[L"drawItem"_k]({v_env2, assign({record(), v_it2, record({{L"x"_k, (v_it2[L"x"_k] + v_dx)}, {L"y"_k, (v_it2[L"y"_k] + v_dy)}, {L"size"_k, (v_it2[L"size"_k] * v_s)}, {L"alpha"_k, ((v_a0 * V(0.8)) * (V(1) - v_q))}, {L"fill"_k, V(false)}, {L"stroke"_k, (v_lw / v_s)}, {L"strokeColor"_k, (V(v_k == V(1)) ? v_acc : v_col)}, {L"pieceFn"_k, V(nullptr)}, {L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"dash"_k, V(nullptr)}, {L"fillAlpha"_k, V(1)}, {L"_lay"_k, V(nullptr)}, {L"_m"_k, V(nullptr)}})})});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"whipOut"_k) = record({
        {L"name"_k, L"ホイップ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args144) mutable -> V {
            V v_env = args144[0];
            V v_it = args144[1];
            V v_p = args144[2];
            V v_b = v_box({v_it});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_sz = v_it[L"size"_k];
            V v_dir = (v_cutBit({v_env, V(4)}) ? V(1) : (-V(1)));
            V v_dist = ((v_vert ? (v_env[L"H"_k] + v_b[L"h"_k]) : (v_env[L"W"_k] + v_b[L"w"_k])) + (v_sz * V(2)));
            V v_pb = ((v_sz * V(0.14)) * v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_p / V(0.28))})}));
            V v_u = root[L"clamp"_k]({((v_p - V(0.26)) / V(0.74))});
            V v_e = V(std::pow((v_u).number(), (V(2)).number()));
            V v_v = minimum({V(1.6), (V(2) * v_u)});
            V v_off = (v_dir * ((v_dist * v_e) - (v_pb * (V(1) - v_u))));
            V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
            if(v_vert){
                (v_it.at(L"x"_k) += ((-v_off) * V(std::sin((v_r).number()))));
                (v_it.at(L"y"_k) += (v_off * V(std::cos((v_r).number()))));
                v_scaleAbout({v_it, V(1), (V(1) + (v_v * V(0.45)))});
            }else{
                (v_it.at(L"x"_k) += (v_off * V(std::cos((v_r).number()))));
                (v_it.at(L"y"_k) += (v_off * V(std::sin((v_r).number()))));
                v_scaleAbout({v_it, (V(1) + (v_v * V(0.55))), (V(1) - (v_v * V(0.08)))});
                (v_it.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) - (v_dir * minimum({V(28), (v_v * V(16))}))));
            }
            if(V(v_v > V(0.05))){
                V v_m = minimum({V(1), v_v});
                (v_it.at(L"streak"_k) = (v_vert ? record({{L"n"_k, V(4)}, {L"dx"_k, V(0)}, {L"dy"_k, ((((-v_dir) * v_sz) * V(0.45)) * v_m)}, {L"a"_k, (V(0.4) * v_m)}}) : record({{L"n"_k, V(4)}, {L"dx"_k, ((((-v_dir) * v_sz) * V(0.45)) * v_m)}, {L"dy"_k, V(0)}, {L"a"_k, (V(0.4) * v_m)}})));
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"gravity"_k) = record({
        {L"name"_k, L"重力落下"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"outDur"_k, formula([=](Arguments args145) mutable -> V {
            V v_dur = args145[0];
            return root[L"clamp"_k]({(v_dur * V(0.38)), V(0.3), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args146) mutable -> V {
            V v_env = args146[0];
            V v_it = args146[1];
            V v_p = args146[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, V(0)});
            V item147 = v_downI({v_it});
            V v_dsx = item147[0u];
            V v_dsy = item147[1u];
            V v_D = maximum({(v_sz * V(2)), ((v_env[L"H"_k] - v_bb[L"y0"_k]) + (v_sz * V(1.2)))});
            v_addC({v_it, formula([=](Arguments args148) mutable -> V {
                V v_i = args148[0];
                V v_d0 = (root[L"r"_k]({v_seed, v_i, V(901)}) * V(0.4));
                V v_q = root[L"clamp"_k]({((v_p - v_d0) / V(0.6))});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_h = (v_sz * (V(0.12) + (V(0.22) * root[L"r"_k]({v_seed, v_i, V(902)}))));
                V v_v0 = ((V(2) * v_h) + V(std::sqrt(((((V(4) * v_h) * v_h) + ((V(4) * v_h) * v_D))).number())));
                V v_G = (v_D + v_v0);
                V v_down = (((-v_v0) * v_q) + ((v_G * v_q) * v_q));
                V v_side = (((root[L"rs"_k]({v_seed, v_i, V(903)}) * v_sz) * V(0.9)) * v_q);
                return record({{L"dx"_k, ((v_down * v_dsx) + (v_side * v_dsy))}, {L"dy"_k, ((v_down * v_dsy) - (v_side * v_dsx))}, {L"rot"_k, (((root[L"rs"_k]({v_seed, v_i, V(904)}) * V(240)) * v_q) * v_q)}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.92), V(1), v_q}))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"popOut"_k) = record({
        {L"name"_k, L"弾ける"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args149) mutable -> V {
            V v_env = args149[0];
            V v_it = args149[1];
            V v_p = args149[2];
            V v_ord = v_orderOf({v_env, v_it});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_c0 = v_colOf({v_it});
            V v_lay = v_layOf({v_it});
            V v_sz = v_it[L"size"_k];
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_Q = formula([=](Arguments args150) mutable -> V {
                V v_i = args150[0];
                V v_n = args150[1];
                return v_win({v_p, ((V(0.6) * v_ord({v_i, v_n})) + (V(0.4) * root[L"r"_k]({v_seed, v_i, V(1001)}))), V(0.5)});
            });
            v_addC({v_it, formula([=](Arguments args151) mutable -> V {
                V v_i = args151[0];
                V v_g = args151[1];
                V v_n = args151[2];
                V v_q = v_Q({v_i, v_n});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(0.55))){
                    return v_HIDE;
                }
                V v_u = (v_q / V(0.55));
                return record({{L"s"_k, (V(1) + ((V(0.5) * v_u) * v_u))}, {L"sx"_k, (V(1) + ((V(0.07) * V(std::sin(((v_u * V(26))).number()))) * v_u))}, {L"sy"_k, (V(1) - ((V(0.07) * V(std::sin(((v_u * V(26))).number()))) * v_u))}, {L"color"_k, v_mixC({v_c0, v_acc, (v_u * V(0.7))})}});
            })});
            v_chainPost({v_it, formula([=](Arguments args152) mutable -> V {
                V v_env2 = args152[0];
                V v_it2 = args152[1];
                return v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V sourceentry154 = v_lay;
                    for(V entry154 : sourceentry154.each()){
                        verifyBudget();
                        V v_g = entry154;
                        if(v_isSp({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_Q({v_g[L"i"_k], v_lay[L"N"_k]});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q < V(0.55)))){
                            continue;
                        }
                        V v_u = ((v_q - V(0.55)) / V(0.45));
                        V v_e = v_E[L"outCubic"_k]({v_u});
                        V v_cx = (v_g[L"x"_k] * v_sx);
                        V v_cy = (v_g[L"y"_k] * v_sy);
                        V v_lw = maximum({V(1), ((v_sz * V(0.08)) * (V(1) - v_u))});
                        v_env2.invoke(L"circle"_k, {v_cx, v_cy, (v_sz * (V(0.35) + (V(0.45) * v_e))), V(nullptr), v_acc, v_lw, (V(1) - v_u), V(false)});
                        V v_a0 = (root[L"r"_k]({v_seed, v_g[L"i"_k], V(1002)}) * v_TAU);
                        for(V v_k = V(0); V(v_k < V(8)); (v_k++)){
                            verifyBudget();
                            V v_a = (v_a0 + ((v_k / V(8)) * v_TAU));
                            V v_r0 = (v_sz * (V(0.5) + (V(0.55) * v_e)));
                            V v_r1 = (v_r0 + ((v_sz * V(0.16)) * (V(1) - v_u)));
                            v_env2.invoke(L"line"_k, {list({list({(v_cx + (V(std::cos((v_a).number())) * v_r0)), (v_cy + (V(std::sin((v_a).number())) * v_r0))}), list({(v_cx + (V(std::cos((v_a).number())) * v_r1)), (v_cy + (V(std::sin((v_a).number())) * v_r1))})}), v_acc, v_lw, (V(1) - v_u), V(false)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    }));
    (v_X.at(L"burn"_k) = record({
        {L"name"_k, L"焼失"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args155) mutable -> V {
            V v_dur = args155[0];
            return root[L"clamp"_k]({(v_dur * V(0.36)), V(0.28), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args156) mutable -> V {
            V v_env = args156[0];
            V v_it = args156[1];
            V v_p = args156[2];
            V v_ord0 = v_orderOf({v_env, v_it});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_rev = v_cutBit({v_env, V(5)});
            V v_ord = formula([=](Arguments args157) mutable -> V {
                V v_i = args157[0];
                V v_n = args157[1];
                return (v_rev ? (V(1) - v_ord0({v_i, v_n})) : v_ord0({v_i, v_n}));
            });
            V v_c0 = v_colOf({v_it});
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_sz = v_it[L"size"_k];
            V v_lay = v_layOf({v_it});
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_step = v_env[L"step"_k];
            V v_Q = formula([=](Arguments args158) mutable -> V {
                V v_i = args158[0];
                V v_n = args158[1];
                return v_win({v_p, ((V(0.6) * v_ord({v_i, v_n})) + (V(0.4) * root[L"r"_k]({v_seed, v_i, V(1101)}))), V(0.45)});
            });
            V v_K = formula([=](Arguments args159) mutable -> V {
                V v_q = args159[0];
                return V(std::pow((root[L"clamp"_k]({((v_q - V(0.12)) / V(0.88))})).number(), (V(1.15)).number()));
            });
            v_addC({v_it, formula([=](Arguments args160) mutable -> V {
                V v_i = args160[0];
                V v_g = args160[1];
                V v_n = args160[2];
                V v_q = v_Q({v_i, v_n});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_heat = root[L"smooth"_k]({V(0), V(0.2), v_q});
                V v_char = root[L"smooth"_k]({V(0.35), V(0.95), v_q});
                V v_k = v_K({v_q});
                return record({{L"color"_k, (V(v_char > V(0)) ? v_mixC({v_acc, v_bg, (v_char * V(0.75))}) : v_mixC({v_c0, v_acc, v_heat}))}, {L"clipY"_k, list({(-V(1.2)), (V(0.72) - (V(1.44) * v_k))})}, {L"dy"_k, (((-v_k) * v_sz) * V(0.1))}, {L"dx"_k, (((root[L"rs"_k]({v_seed, v_i, v_step, V(1102)}) * v_sz) * V(0.012)) * v_heat)}});
            })});
            v_chainPost({v_it, formula([=](Arguments args161) mutable -> V {
                V v_env2 = args161[0];
                V v_it2 = args161[1];
                return v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V sourceentry163 = v_lay;
                    for(V entry163 : sourceentry163.each()){
                        verifyBudget();
                        V v_g = entry163;
                        if(v_isSp({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_Q({v_g[L"i"_k], v_lay[L"N"_k]});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0.15)))){
                            continue;
                        }
                        for(V v_j = V(0); V(v_j < V(5)); (v_j++)){
                            verifyBudget();
                            V v_b0 = (V(0.15) + (root[L"r"_k]({v_seed, v_g[L"i"_k], v_j, V(1103)}) * V(0.6)));
                            V v_age = ((v_q - v_b0) / V(0.35));
                            if(([&](V t)->V{return bool(t) ? t : V(v_age >= V(1));})(V(v_age <= V(0)))){
                                continue;
                            }
                            V v_ey = ((((v_g[L"y"_k] * v_sy) + (((V(0.72) - (V(1.44) * v_K({v_b0}))) * v_g[L"h"_k]) * v_sy)) - ((v_K({v_b0}) * v_sz) * V(0.1))) - ((v_age * v_sz) * V(0.55)));
                            V v_ex = (((v_g[L"x"_k] * v_sx) + (((root[L"rs"_k]({v_seed, v_g[L"i"_k], v_j, V(1104)}) * v_g[L"w"_k]) * v_sx) * V(0.4))) + ((V(std::sin((((v_age * V(6)) + v_j)).number())) * v_sz) * V(0.05)));
                            v_env2.invoke(L"circle"_k, {v_ex, v_ey, maximum({V(1), ((v_sz * V(0.04)) * (V(1) - v_age))}), v_acc, V(nullptr), V(0), (V(1) - v_age), V(false)});
                        }
                    }
                    return {};
                })});
            })});
            return {};
        })}
    }));
    (v_X.at(L"sweepCover"_k) = record({
        {L"name"_k, L"バーで隠す"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"outDur"_k, formula([=](Arguments args164) mutable -> V {
            V v_dur = args164[0];
            return root[L"clamp"_k]({(v_dur * V(0.34)), V(0.26), V(0.6)});
        })},
        {L"apply"_k, formula([=](Arguments args165) mutable -> V {
            V v_env = args165[0];
            V v_it = args165[1];
            V v_p = args165[2];
            V v_lines = v_lineExt({v_it});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_sz = v_it[L"size"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_L = v_lines[L"length"_k];
            if(V(!v_L)){
                return V{};
            }
            V v_st = (V(v_L > V(1)) ? minimum({V(0.12), (V(0.3) / (v_L - V(1)))}) : V(0));
            V v_span = (V(1) - ((v_L - V(1)) * v_st));
            V v_N = v_cutN({v_env});
            V v_single = ([&](V t)->V{return bool(t) ? V(v_N > V(1)) : t;})(V(v_layOf({v_it})[L"N"_k] == V(1)));
            V v_U = (v_single ? list({v_win({v_p, v_orderOf({v_env, v_it})({V(0), V(1)}), V(0.45)})}) : v_lines.invoke(L"map"_k, {formula([&](Arguments args166) mutable -> V {
                V v_ln = args166[0];
                V v_k = args166[1];
                return root[L"clamp"_k]({((v_p - (v_k * v_st)) / v_span)});
            })}));
            V v_hidden = collection(v_lines.invoke(L"filter"_k, {formula([&](Arguments args167) mutable -> V {
                V v_ln = args167[0];
                V v_k = args167[1];
                return V(v_U[v_k] >= V(0.5));
            })}).invoke(L"map"_k, {formula([&](Arguments args168) mutable -> V {
                V v_ln = args168[0];
                return v_ln[L"li"_k];
            })}));
            if(v_hidden[L"size"_k]){
                v_addC({v_it, formula([=](Arguments args169) mutable -> V {
                    V v_i = args169[0];
                    V v_g = args169[1];
                    return (v_hidden.invoke(L"has"_k, {v_g[L"li"_k]}) ? v_HIDE : V(nullptr));
                })});
            }
            V v_pa = (v_sz * V(0.14));
            V v_pc = (v_sz * V(0.1));
            v_chainPost({v_it, formula([=](Arguments args170) mutable -> V {
                V v_env2 = args170[0];
                V v_it2 = args170[1];
                return v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    v_lines.invoke(L"forEach"_k, {formula([&](Arguments args172) mutable -> V {
                        V v_ln = args172[0];
                        V v_k = args172[1];
                        V v_u = v_U[v_k];
                        if(([&](V t)->V{return bool(t) ? t : V(v_u >= V(1));})(V(v_u <= V(0)))){
                            return V{};
                        }
                        V v_c1 = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_u / V(0.5))})});
                        V v_c2 = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_u - V(0.5)) / V(0.5))})});
                        if(v_vert){
                            V v_a0 = (v_ln[L"y0"_k] - v_pa);
                            V v_a1 = (v_ln[L"y1"_k] + v_pa);
                            V v_y0 = root[L"lerp"_k]({v_a0, v_a1, v_c2});
                            V v_y1 = root[L"lerp"_k]({v_a0, v_a1, v_c1});
                            if(V((v_y1 - v_y0) > V(0.3))){
                                v_env2.invoke(L"rect"_k, {(v_ln[L"x0"_k] - v_pc), v_y0, ((v_ln[L"x1"_k] - v_ln[L"x0"_k]) + (v_pc * V(2))), (v_y1 - v_y0), v_acc, V(1), V(false)});
                            }
                        }else{
                            V v_a0 = (v_ln[L"x0"_k] - v_pa);
                            V v_a1 = (v_ln[L"x1"_k] + v_pa);
                            V v_x0 = root[L"lerp"_k]({v_a0, v_a1, v_c2});
                            V v_x1 = root[L"lerp"_k]({v_a0, v_a1, v_c1});
                            if(V((v_x1 - v_x0) > V(0.3))){
                                v_env2.invoke(L"rect"_k, {v_x0, (v_ln[L"y0"_k] - v_pc), (v_x1 - v_x0), ((v_ln[L"y1"_k] - v_ln[L"y0"_k]) + (v_pc * V(2))), v_acc, V(1), V(false)});
                            }
                        }
                        return {};
                    })});
                    return {};
                })});
            })});
            return {};
        })}
    }));
    (v_X.at(L"shatterLite"_k) = record({
        {L"name"_k, L"四分割飛散"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args173) mutable -> V {
            V v_env = args173[0];
            V v_it = args173[1];
            V v_p = args173[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_dist = (v_sz * V(1.7));
            V v_quad = formula([=](Arguments args174) mutable -> V {
                V v_qx = args174[0];
                V v_qy = args174[1];
                V v_id = args174[2];
                return formula([=](Arguments args175) mutable -> V {
                    V v_i = args175[0];
                    V v_clipX = (V(v_qx < V(0)) ? list({(-V(1.6)), V(0.012)}) : list({V(0), V(1.6)}));
                    V v_clipY = (V(v_qy < V(0)) ? list({(-V(1.6)), V(0.012)}) : list({V(0), V(1.6)}));
                    V v_d0 = (root[L"r"_k]({v_seed, v_i, V(1201)}) * V(0.35));
                    V v_q = root[L"clamp"_k]({((v_p - v_d0) / V(0.65))});
                    if(V(v_q <= V(0))){
                        return record({{L"clipX"_k, v_clipX}, {L"clipY"_k, v_clipY}});
                    }
                    if(V(v_q >= V(1))){
                        return v_HIDE;
                    }
                    V v_e = v_E[L"outCubic"_k]({v_q});
                    V v_dd = (v_dist * (V(0.7) + (V(0.6) * root[L"r"_k]({v_seed, v_i, v_id, V(1203)}))));
                    return record({{L"clipX"_k, v_clipX}, {L"clipY"_k, v_clipY}, {L"dx"_k, (((v_qx + (root[L"rs"_k]({v_seed, v_i, v_id, V(1202)}) * V(0.5))) * v_dd) * v_e)}, {L"dy"_k, ((((v_qy + (root[L"rs"_k]({v_seed, v_i, v_id, V(1205)}) * V(0.5))) * v_dd) * v_e) + (((v_sz * V(0.9)) * v_q) * v_q))}, {L"rot"_k, ((root[L"rs"_k]({v_seed, v_i, v_id, V(1204)}) * V(110)) * v_e)}, {L"s"_k, (V(1) - (V(0.45) * v_q))}, {L"a"_k, (V(1) - root[L"smooth"_k]({V(0.45), V(1), v_q}))}});
                });
            });
            v_withCopies({v_it, v_quad({(-V(1)), (-V(1)), V(0)}), list({v_quad({V(1), (-V(1)), V(1)}), v_quad({(-V(1)), V(1), V(2)}), v_quad({V(1), V(1), V(3)})})});
            return {};
        })}
    }));
    V sourceentry176 = keys(v_X);
    for(V entry176 : sourceentry176.each()){
        verifyBudget();
        V v_k = entry176;
        V v_f = v_X[v_k][L"apply"_k];
        (v_X[v_k].at(L"apply"_k) = formula([=](Arguments args177) mutable -> V {
            V v_env = args177[0];
            V v_it = args177[1];
            V v_p = args177[2];
            V v_ctx = args177[3];
            if(V(v_p >= V(0.998))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            v_f({v_env, v_it, v_p, v_ctx});
            return {};
        }));
        root[L"register"_k]({L"exit"_v, v_k, v_X[v_k], v_P});
    }
    V v_H = record();
    (v_H.at(L"float"_k) = record({
        {L"name"_k, L"ふわふわ"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args178) mutable -> V {
            V v_env = args178[0];
            V v_it = args178[1];
            V v_amt = args178[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_A = ((v_it[L"size"_k] * V(0.075)) * v_k);
            V v_ph = ((v_seed % V(97)) * V(0.13));
            v_addC({v_it, formula([=](Arguments args179) mutable -> V {
                V v_i = args179[0];
                return record({{L"dy"_k, (((V(0.55) * V(std::sin(((((v_t * V(2.1)) + (v_i * V(1.3))) + v_ph)).number()))) + (V(0.6) * root[L"noise1"_k]({((v_t * V(0.9)) + (v_i * V(0.43))), v_seed}))) * v_A)}, {L"dx"_k, ((root[L"noise1"_k]({((v_t * V(0.6)) + (v_i * V(0.31))), (v_seed + V(7))}) * v_A) * V(0.35))}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"sway"_k) = record({
        {L"name"_k, L"ゆらぎ"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"apply"_k, formula([=](Arguments args180) mutable -> V {
            V v_env = args180[0];
            V v_it = args180[1];
            V v_amt = args180[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_b = v_box({v_it});
            V v_ang = ((V(std::sin(((((v_env[L"ltb"_k] * v_TAU) / V(3.2)) + ((v_it[L"seed"_k] | V(0)) % V(7)))).number())) * V(2.6)) * v_k);
            v_rotateAbout({v_it, v_ang, (v_b[L"cx"_k] - v_it[L"x"_k]), ((v_b[L"y0"_k] - v_it[L"y"_k]) - (v_it[L"size"_k] * V(0.6)))});
            return {};
        })}
    }));
    (v_H.at(L"pulse"_k) = record({
        {L"name"_k, L"脈動"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"apply"_k, formula([=](Arguments args181) mutable -> V {
            V v_env = args181[0];
            V v_it = args181[1];
            V v_amt = args181[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_f = (V(1) + ((V(0.055) * V(std::exp((((-v_beatSince({v_env, V(0.5)})) * V(9))).number()))) * v_k));
            v_scaleAbout({v_it, v_f, v_f});
            return {};
        })}
    }));
    (v_H.at(L"shimmer"_k) = record({
        {L"name"_k, L"きらめき"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.5)},
        {L"apply"_k, formula([=](Arguments args182) mutable -> V {
            V v_env = args182[0];
            V v_it = args182[1];
            V v_amt = args182[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_c0 = v_colOf({v_it});
            v_addC({v_it, formula([=](Arguments args183) mutable -> V {
                V v_i = args183[0];
                V v_tw = (V(0.5) + (V(0.5) * root[L"noise1"_k]({((v_t * V(3.2)) + (v_i * V(1.7))), v_seed})));
                V v_sp = V(root[L"r"_k]({v_seed, v_step, v_i, V(401)}) < (V(0.03) * v_k));
                return record({{L"a"_k, (V(1) - (((V(0.42) * minimum({V(1), v_k})) * v_tw) * v_tw))}, {L"color"_k, (v_sp ? v_mixC({v_c0, v_acc, V(0.85)}) : V{})}, {L"s"_k, (v_sp ? V(1.05) : V(1))}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"colorRun"_k) = record({
        {L"name"_k, L"色が走る"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.5)},
        {L"apply"_k, formula([=](Arguments args184) mutable -> V {
            V v_env = args184[0];
            V v_it = args184[1];
            V v_amt = args184[2];
            V v_k = (v_amt * minimum({V(1), v_motionK({v_env})}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_c0 = v_colOf({v_it});
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            if(([&](V t)->V{return bool(t) ? t : V(!v_isHex({v_acc}));})(V(!v_isHex({v_c0})))){
                return V{};
            }
            V v_N = v_cutN({v_env});
            V v_mi = ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]));
            V v_sz = v_it[L"size"_k];
            V v_per = (v_N + V(5));
            V v_pos = (((((v_env[L"ltb"_k] * V(7)) % v_per) + v_per) % v_per) - V(2.5));
            v_addC({v_it, formula([=](Arguments args185) mutable -> V {
                V v_i = args185[0];
                V v_g = args185[1];
                V v_n = args185[2];
                V v_d = ((V(v_n > V(1)) ? v_i : v_mi) - v_pos);
                V v_w = V(std::exp(((((-v_d) * v_d) / V(1.6))).number()));
                if(V(v_w < V(0.02))){
                    return V(nullptr);
                }
                return record({{L"color"_k, v_mixC({v_c0, v_acc, ((v_w * V(0.9)) * v_k)})}, {L"dy"_k, ((((-v_w) * v_sz) * V(0.035)) * v_k)}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"rotateSlow"_k) = record({
        {L"name"_k, L"ゆっくり回転"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.4)},
        {L"apply"_k, formula([=](Arguments args186) mutable -> V {
            V v_env = args186[0];
            V v_it = args186[1];
            V v_amt = args186[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_dir = ((shift((v_it[L"seed"_k] | V(0)), V(1)) & V(1)) ? V(1) : (-V(1)));
            V v_b = v_box({v_it});
            v_rotateAbout({v_it, ((v_dir * minimum({V(10), (v_env[L"ltb"_k] * V(2.6))})) * v_k), (v_b[L"cx"_k] - v_it[L"x"_k]), (v_b[L"cy"_k] - v_it[L"y"_k])});
            return {};
        })}
    }));
    (v_H.at(L"trackBreathe"_k) = record({
        {L"name"_k, L"字間の呼吸"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.5)},
        {L"apply"_k, formula([=](Arguments args187) mutable -> V {
            V v_env = args187[0];
            V v_it = args187[1];
            V v_amt = args187[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_b = v_box({v_it});
            V v_ox = (v_b[L"cx"_k] - v_it[L"x"_k]);
            V v_oy = (v_b[L"cy"_k] - v_it[L"y"_k]);
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_f = ((V(std::sin((((v_env[L"ltb"_k] * v_TAU) / V(2.8))).number())) * V(0.075)) * v_k);
            v_addC({v_it, formula([=](Arguments args188) mutable -> V {
                V v_i = args188[0];
                V v_g = args188[1];
                return (v_vert ? record({{L"dy"_k, (((v_g[L"y"_k] * v_sy) - v_oy) * v_f)}}) : record({{L"dx"_k, (((v_g[L"x"_k] * v_sx) - v_ox) * v_f)}}));
            })});
            return {};
        })}
    }));
    (v_H.at(L"skewWobble"_k) = record({
        {L"name"_k, L"斜め揺れ"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.4)},
        {L"apply"_k, formula([=](Arguments args189) mutable -> V {
            V v_env = args189[0];
            V v_it = args189[1];
            V v_amt = args189[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_b = v_box({v_it});
            V v_oy = (v_b[L"cy"_k] - v_it[L"y"_k]);
            V v_s0 = ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]);
            V v_s1 = (v_s0 + ((V(std::sin((((v_env[L"ltb"_k] * v_TAU) / V(1.9))).number())) * V(12)) * v_k));
            V item190 = v_rot2({((-(V(std::tan(((v_s1 * v_DEG)).number())) - V(std::tan(((v_s0 * v_DEG)).number())))) * v_oy), V(0), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
            V v_dx = item190[0u];
            V v_dy = item190[1u];
            (v_it.at(L"skew"_k) = v_s1);
            (v_it.at(L"x"_k) += v_dx);
            (v_it.at(L"y"_k) += v_dy);
            return {};
        })}
    }));
    (v_H.at(L"beatHop"_k) = record({
        {L"name"_k, L"拍で跳ねる"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.5)},
        {L"apply"_k, formula([=](Arguments args191) mutable -> V {
            V v_env = args191[0];
            V v_it = args191[1];
            V v_amt = args191[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_len = v_beatLen({v_env, V(0.45)});
            V v_u = (v_beatSince({v_env, V(0.45)}) / (v_len * V(0.85)));
            if(V(v_u >= V(1))){
                return V{};
            }
            V v_N = v_cutN({v_env});
            V v_idx = v_beatIdx({v_env, V(0.45)});
            V v_cur = (((v_idx % v_N) + v_N) % v_N);
            V v_mi = ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]));
            V v_sz = v_it[L"size"_k];
            V v_h = V(std::pow((V(std::sin(((V(3.141592653589793) * v_u)).number()))).number(), (V(0.7)).number()));
            v_addC({v_it, formula([=](Arguments args192) mutable -> V {
                V v_i = args192[0];
                V v_g = args192[1];
                V v_n = args192[2];
                V v_d = V(std::abs((((V(v_n > V(1)) ? v_i : v_mi) - v_cur)).number()));
                V v_w = (V(v_d == V(0)) ? V(1) : (V(v_d == V(1)) ? V(0.3) : V(0)));
                return (v_w ? record({{L"dy"_k, (((((-v_h) * v_w) * v_sz) * V(0.2)) * v_k)}, {L"sy"_k, (V(1) + (((V(0.08) * v_h) * v_w) * v_k))}, {L"sx"_k, (V(1) - (((V(0.05) * v_h) * v_w) * v_k))}}) : V(nullptr));
            })});
            return {};
        })}
    }));
    (v_H.at(L"hWave"_k) = record({
        {L"name"_k, L"横波"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.4)},
        {L"apply"_k, formula([=](Arguments args193) mutable -> V {
            V v_env = args193[0];
            V v_it = args193[1];
            V v_amt = args193[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_sz = v_it[L"size"_k];
            v_addC({v_it, formula([=](Arguments args194) mutable -> V {
                V v_i = args194[0];
                V v_a = (((v_t * v_TAU) * V(0.55)) - (v_i * V(0.9)));
                return record({{L"dx"_k, (((V(std::sin((v_a).number())) * v_sz) * V(0.085)) * v_k)}, {L"skew"_k, (((-V(std::cos((v_a).number()))) * V(9)) * v_k)}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"heartbeat"_k) = record({
        {L"name"_k, L"鼓動"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.4)},
        {L"apply"_k, formula([=](Arguments args195) mutable -> V {
            V v_env = args195[0];
            V v_it = args195[1];
            V v_amt = args195[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_u = (v_env[L"beat"_k] ? (((v_env[L"beat"_k][L"index"_k] % V(2)) * v_env[L"beat"_k][L"len"_k]) + v_env[L"beat"_k][L"since"_k]) : (((v_env[L"ltb"_k] % V(1.05)) + V(1.05)) % V(1.05)));
            V v_v = (V(std::exp((((-v_u) * V(9))).number())) + (V(v_u > V(0.2)) ? (V(0.75) * V(std::exp((((-(v_u - V(0.2))) * V(9))).number()))) : V(0)));
            V v_f = (V(1) + ((V(0.055) * v_v) * v_k));
            v_scaleAbout({v_it, v_f, v_f});
            (v_it.at(L"color"_k) = v_mixC({v_colOf({v_it}), v_env[L"sc"_k][L"accent"_k], minimum({V(0.85), ((V(0.6) * v_v) * minimum({V(1), v_k}))})}));
            return {};
        })}
    }));
    (v_H.at(L"orbitSmall"_k) = record({
        {L"name"_k, L"小さな円運動"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.5)},
        {L"apply"_k, formula([=](Arguments args196) mutable -> V {
            V v_env = args196[0];
            V v_it = args196[1];
            V v_amt = args196[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = ((v_env[L"ltb"_k] * v_TAU) / V(1.7));
            V v_r = ((v_it[L"size"_k] * V(0.05)) * v_k);
            V v_dir = ((shift((v_it[L"seed"_k] | V(0)), V(2)) & V(1)) ? V(1) : (-V(1)));
            v_addC({v_it, formula([=](Arguments args197) mutable -> V {
                V v_i = args197[0];
                return record({{L"dx"_k, (V(std::cos((((v_t * v_dir) + (v_i * V(0.9)))).number())) * v_r)}, {L"dy"_k, (V(std::sin((((v_t * v_dir) + (v_i * V(0.9)))).number())) * v_r)}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"jelly"_k) = record({
        {L"name"_k, L"ゼリー"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.4)},
        {L"apply"_k, formula([=](Arguments args198) mutable -> V {
            V v_env = args198[0];
            V v_it = args198[1];
            V v_amt = args198[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_t = v_env[L"ltb"_k];
            V v_bs = (v_env[L"beat"_k] ? v_env[L"beat"_k][L"since"_k] : V(nullptr));
            v_addC({v_it, formula([=](Arguments args199) mutable -> V {
                V v_i = args199[0];
                V v_g = args199[1];
                V v_w = (V((v_bs).present()) ? (V(std::exp((((-(v_bs - (v_i * V(0.03)))) * V(4.5))).number())) * V(std::sin(((maximum({V(0), (v_bs - (v_i * V(0.03)))}) * V(21))).number()))) : V(std::sin(((((v_t * v_TAU) * V(1.1)) - (v_i * V(0.55)))).number())));
                V v_a = ((V(0.1) * v_w) * v_k);
                V v_syk = (V(1) - v_a);
                return record({{L"sx"_k, (V(1) + v_a)}, {L"sy"_k, v_syk}, {L"dy"_k, ((((V(1) - v_syk) * v_g[L"h"_k]) * v_sy0) * V(0.5))}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"scanBand"_k) = record({
        {L"name"_k, L"走査帯"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.4)},
        {L"apply"_k, formula([=](Arguments args200) mutable -> V {
            V v_env = args200[0];
            V v_it = args200[1];
            V v_amt = args200[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            if(([&](V t)->V{return bool(t) ? t : v_it[L"vbands"_k];})(v_it[L"bands"_k])){
                return V{};
            }
            V v_per = V(2.2);
            V v_cyc = V(std::floor(((v_env[L"ltb"_k] / v_per)).number()));
            V v_v = ((((v_env[L"ltb"_k] % v_per) + v_per) % v_per) / (v_per * V(0.7)));
            if(V(v_v >= V(1))){
                return V{};
            }
            V v_bb = v_dBox({v_it, (v_it[L"size"_k] * V(0.1))});
            V v_h = (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
            V v_bh = maximum({(v_it[L"size"_k] * V(0.24)), (v_h * V(0.12))});
            V v_y = ((v_bb[L"y0"_k] - v_bh) + ((v_h + v_bh) * v_v));
            V v_dx = (((v_it[L"size"_k] * V(0.075)) * v_k) * (V(root[L"r"_k]({(v_it[L"seed"_k] | V(0)), v_cyc, V(451)}) < V(0.5)) ? V(1) : (-V(1))));
            (v_it.at(L"bands"_k) = list({list({v_y, (v_y + v_bh), v_dx})}));
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_lw = maximum({V(1), (v_it[L"size"_k] * V(0.012))});
            v_chainPost({v_it, formula([=](Arguments args201) mutable -> V {
                V v_env2 = args201[0];
                return v_env2.invoke(L"rect"_k, {v_bb[L"x0"_k], ((v_y + v_bh) - v_lw), (v_bb[L"x1"_k] - v_bb[L"x0"_k]), v_lw, v_acc, (V(0.55) * minimum({V(1), v_k})), V(false)});
            })});
            return {};
        })}
    }));
    (v_H.at(L"noiseDrift"_k) = record({
        {L"name"_k, L"ノイズ漂流"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"apply"_k, formula([=](Arguments args202) mutable -> V {
            V v_env = args202[0];
            V v_it = args202[1];
            V v_amt = args202[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = (v_env[L"ltb"_k] * V(0.35));
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_A = ((v_it[L"size"_k] * V(0.075)) * v_k);
            v_addC({v_it, formula([=](Arguments args203) mutable -> V {
                V v_i = args203[0];
                return record({{L"dx"_k, (root[L"noise1"_k]({(v_t + (v_i * V(1.7))), (v_seed + V(11))}) * v_A)}, {L"dy"_k, (root[L"noise1"_k]({(v_t + (v_i * V(2.3))), (v_seed + V(23))}) * v_A)}, {L"rot"_k, ((root[L"noise1"_k]({((v_t * V(1.3)) + (v_i * V(0.9))), (v_seed + V(37))}) * V(7)) * v_k)}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"tilt"_k) = record({
        {L"name"_k, L"シーソー"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.4)},
        {L"apply"_k, formula([=](Arguments args204) mutable -> V {
            V v_env = args204[0];
            V v_it = args204[1];
            V v_amt = args204[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_b = v_box({v_it});
            V v_ox = (v_b[L"cx"_k] - v_it[L"x"_k]);
            V v_oy = (v_b[L"cy"_k] - v_it[L"y"_k]);
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_tn = V(std::tan(((((V(std::sin(((((v_env[L"ltb"_k] * v_TAU) / V(4.2)) + ((v_it[L"seed"_k] | V(0)) % V(5)))).number())) * V(4)) * v_k) * v_DEG)).number()));
            v_addC({v_it, formula([=](Arguments args205) mutable -> V {
                V v_i = args205[0];
                V v_g = args205[1];
                return (v_vert ? record({{L"dx"_k, ((-((v_g[L"y"_k] * v_sy) - v_oy)) * v_tn)}}) : record({{L"dy"_k, (((v_g[L"x"_k] * v_sx) - v_ox) * v_tn)}}));
            })});
            return {};
        })}
    }));
    (v_H.at(L"zoomSlow"_k) = record({
        {L"name"_k, L"じわ寄り"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args206) mutable -> V {
            V v_env = args206[0];
            V v_it = args206[1];
            V v_amt = args206[2];
            V v_ctx = args206[3];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_u = root[L"clamp"_k]({(v_env[L"ltb"_k] / maximum({V(0.3), ([&](V t)->V{return bool(t) ? t : V(1);})(([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"dur"_k];})(([&](V t)->V{return bool(t) ? v_ctx[L"dur"_k] : t;})(v_ctx)))}))});
            V v_f = (V(1) + ((V(0.07) * v_E[L"outQuad"_k]({v_u})) * v_k));
            v_scaleAbout({v_it, v_f, v_f});
            return {};
        })}
    }));
    (v_H.at(L"stretchPulse"_k) = record({
        {L"name"_k, L"横伸び拍"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.4)},
        {L"apply"_k, formula([=](Arguments args207) mutable -> V {
            V v_env = args207[0];
            V v_it = args207[1];
            V v_amt = args207[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_kick = (V(std::exp((((-v_beatSince({v_env, V(0.5)})) * V(8))).number())) * v_k);
            v_scaleAbout({v_it, (V(1) + (V(0.12) * v_kick)), (V(1) - (V(0.045) * v_kick))});
            return {};
        })}
    }));
    (v_H.at(L"glitchJump"_k) = record({
        {L"name"_k, L"時々ずれる"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(0.4)},
        {L"apply"_k, formula([=](Arguments args208) mutable -> V {
            V v_env = args208[0];
            V v_it = args208[1];
            V v_amt = args208[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_slot = V(std::floor(((v_step / V(8))).number()));
            V v_ph = (v_step - (v_slot * V(8)));
            V v_gl = (V((v_env[L"fx"_k][L"glitch"_k]).present()) ? v_env[L"fx"_k][L"glitch"_k] : V(0.5));
            if(([&](V t)->V{return bool(t) ? t : V(root[L"r"_k]({v_seed, v_slot, V(501)}) > (V(0.4) + (V(0.3) * v_gl)));})(V(v_ph > V(2)))){
                return V{};
            }
            V v_sz = v_it[L"size"_k];
            (v_it.at(L"x"_k) += (((root[L"rs"_k]({v_seed, v_slot, V(502)}) * v_sz) * V(0.2)) * v_k));
            (v_it.at(L"y"_k) += (((root[L"rs"_k]({v_seed, v_slot, V(503)}) * v_sz) * V(0.04)) * v_k));
            if(([&](V t)->V{return bool(t) ? V(!v_it[L"vbands"_k]) : t;})(([&](V t)->V{return bool(t) ? V(!v_it[L"bands"_k]) : t;})(V(v_ph == V(0))))){
                (v_it.at(L"bands"_k) = root[L"itemBands"_k]({v_env, v_it, V(5), formula([=](Arguments args209) mutable -> V {
                    V v_b = args209[0];
                    return (V(root[L"r"_k]({v_seed, v_slot, v_b, V(504)}) < V(0.6)) ? (((root[L"rs"_k]({v_seed, v_slot, v_b, V(505)}) * v_sz) * V(0.12)) * v_k) : V(0));
                })}));
                if(V(root[L"r"_k]({v_seed, v_slot, V(506)}) < V(0.5))){
                    (v_it.at(L"color"_k) = ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"accent"_k];})(v_env[L"sc"_k][L"ghostA"_k]));
                }
            }
            return {};
        })}
    }));
    (v_H.at(L"echoTrail"_k) = record({
        {L"name"_k, L"残像を引く"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.4)},
        {L"apply"_k, formula([=](Arguments args210) mutable -> V {
            V v_env = args210[0];
            V v_it = args210[1];
            V v_amt = args210[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_sz = v_it[L"size"_k];
            V v_w = (v_TAU / V(3.4));
            V v_ph = (((v_it[L"seed"_k] | V(0)) % V(100)) * V(0.1));
            V v_Ax = ((v_sz * V(0.09)) * v_k);
            V v_Ay = ((v_sz * V(0.05)) * v_k);
            (v_it.at(L"x"_k) += (V(std::sin((((v_w * v_t) + v_ph)).number())) * v_Ax));
            (v_it.at(L"y"_k) += (V(std::sin(((((v_w * V(1.37)) * v_t) + (v_ph * V(1.3)))).number())) * v_Ay));
            V v_vx = ((V(std::cos((((v_w * v_t) + v_ph)).number())) * v_w) * v_Ax);
            V v_vy = (((V(std::cos(((((v_w * V(1.37)) * v_t) + (v_ph * V(1.3)))).number())) * v_w) * V(1.37)) * v_Ay);
            if(V(!v_it[L"echo"_k])){
                (v_it.at(L"echo"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, ((-v_vx) * V(0.3))}, {L"dy"_k, ((-v_vy) * V(0.3))}, {L"a"_k, (V(0.34) * minimum({V(1), v_k}))}, {L"decay"_k, V(0.62)}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_it[L"color"_k];})(v_env[L"sc"_k][L"sub"_k])}}));
            }
            return {};
        })}
    }));
    V sourceentry211 = keys(v_H);
    for(V entry211 : sourceentry211.each()){
        verifyBudget();
        V v_k = entry211;
        root[L"register"_k]({L"hold"_v, v_k, v_H[v_k], v_P});
    }
}
}
