// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_exitB
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_exitB(V root){
    V v_orderOf=deferred();
    V v_merged=deferred();
    V v_addC=deferred();
    V v_chainPost=deferred();
    V v_chainPre=deferred();
    V v_withCopies=deferred();
    V v_inItem=deferred();
    V v_lineExt=deferred();
    V v_lBox=deferred();
    V v_dBox=deferred();
    V v_scaleAbout=deferred();
    V v_sizeAbout=deferred();
    V v_rotateAbout=deferred();
    V v_gclip=deferred();
    V v_halfPlane=deferred();
    V v_polyL=deferred();
    V v_glyphBlur=deferred();
    V v_scaleGlyphBlur=deferred();
    V v_hops=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"exitB"_v;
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
        return (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : L"#ffffff"_v);
    });
    V v_motionK = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return root[L"clamp"_k]({((([&](V t)->V{return bool(t) ? V((v_env[L"fx"_k][L"motion"_k]).present()) : t;})(v_env[L"fx"_k]) ? v_env[L"fx"_k][L"motion"_k] : V(0.7)) / V(0.7)), V(0), V(1.6)});
    });
    V v_isSp = formula([=](Arguments args5) mutable -> V {
        V v_ch = args5[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_ch == L"　"_v);})(V(v_ch == L" "_v));
    });
    V v_layOf = formula([=](Arguments args6) mutable -> V {
        V v_it = args6[0];
        return ([&](V t)->V{return bool(t) ? t : (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));})(v_it[L"_m"_k])[L"lay"_k];
    });
    V v_box = formula([=](Arguments args7) mutable -> V {
        V v_it = args7[0];
        (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));
        return root[L"itemBox"_k]({v_it});
    });
    V v_cutN = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return maximum({V(1), root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k])))})});
    });
    V v_cutBit = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        V v_k = args9[1];
        return V((root[L"h"_k]({([&](V t)->V{return bool(t) ? (v_env[L"cut"_k][L"seed"_k] | V(0)) : t;})(v_env[L"cut"_k]), v_k, V(1991)}) & V(1)) == V(1));
    });
    V v_cutR = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        V v_k = args10[1];
        return root[L"r"_k]({([&](V t)->V{return bool(t) ? (v_env[L"cut"_k][L"seed"_k] | V(0)) : t;})(v_env[L"cut"_k]), v_k, V(1993)});
    });
    V v_isSingle = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_it = args11[1];
        return ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_layOf({v_it})[L"N"_k] == V(1)));
    });
    V v_win = formula([=](Arguments args12) mutable -> V {
        V v_p = args12[0];
        V v_o = args12[1];
        V v_spread = args12[2];
        return root[L"clamp"_k]({((v_p - (v_o * v_spread)) / (V(1) - v_spread))});
    });
    V v_rot2 = formula([=](Arguments args13) mutable -> V {
        V v_x = args13[0];
        V v_y = args13[1];
        V v_r = args13[2];
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        return list({((v_x * v_c) - (v_y * v_s)), ((v_x * v_s) + (v_y * v_c))});
    });
    V v_toD = formula([=](Arguments args14) mutable -> V {
        V v_it = args14[0];
        V v_lx = args14[1];
        V v_ly = args14[2];
        V item15 = v_rot2({v_lx, v_ly, (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_x = item15[0u];
        V v_y = item15[1u];
        return list({(v_it[L"x"_k] + v_x), (v_it[L"y"_k] + v_y)});
    });
    V v_toL = formula([=](Arguments args16) mutable -> V {
        V v_it = args16[0];
        V v_X = args16[1];
        V v_Y = args16[2];
        return v_rot2({(v_X - v_it[L"x"_k]), (v_Y - v_it[L"y"_k]), ((-([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k])) * v_DEG)});
    });
    V v_downI = formula([=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        return list({V(std::sin((v_r).number())), V(std::cos((v_r).number()))});
    });
    V v_rightI = formula([=](Arguments args18) mutable -> V {
        V v_it = args18[0];
        V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        return list({V(std::cos((v_r).number())), (-V(std::sin((v_r).number())))});
    });
    V v_dirI = formula([=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_X = args19[1];
        V v_Y = args19[2];
        V item20 = v_rightI({v_it});
        V v_a = item20[0u];
        V v_b = item20[1u];
        V item21 = v_downI({v_it});
        V v_c = item21[0u];
        V v_d = item21[1u];
        return list({((v_a * v_X) + (v_c * v_Y)), ((v_b * v_X) + (v_d * v_Y))});
    });
    V v_fadeEnd = formula([=](Arguments args22) mutable -> V {
        V v_p = args22[0];
        V v_a = fallback(args22[1], V(0.85));
        return (V(1) - root[L"smooth"_k]({v_a, V(1), v_p}));
    });
    V v_easeInPow = formula([=](Arguments args23) mutable -> V {
        V v_x = args23[0];
        V v_k = args23[1];
        return V(std::pow((root[L"clamp"_k]({v_x})).number(), (v_k).number()));
    });
    bindFormula(v_orderOf, [=](Arguments args24) mutable -> V {
        V v_env = args24[0];
        V v_it = args24[1];
        V v_N = v_cutN({v_env});
        V v_mi = ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]));
        return formula([=](Arguments args25) mutable -> V {
            V v_i = args25[0];
            V v_n = args25[1];
            return (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : (V(v_N > V(1)) ? root[L"clamp"_k]({(v_mi / (v_N - V(1)))}) : V(0)));
        });
    });
    bindFormula(v_merged, [=](Arguments args26) mutable -> V {
        V v_fns = args26[0];
        return formula([=](Arguments args27) mutable -> V {
            V v_i = args27[0];
            V v_g = args27[1];
            V v_n = args27[2];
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
    bindFormula(v_addC, [=](Arguments args28) mutable -> V {
        V v_it = args28[0];
        V v_fn = args28[1];
        if(V(!v_it[L"charFns"_k])){
            (v_it.at(L"charFns"_k) = list({}));
        }
        V v_prev = v_it[L"charFns"_k].invoke(L"splice"_k, {V(0)});
        v_prev.invoke(L"push"_k, {v_fn});
        v_it[L"charFns"_k].invoke(L"push"_k, {v_merged({v_prev})});
        return {};
    });
    bindFormula(v_chainPost, [=](Arguments args29) mutable -> V {
        V v_it = args29[0];
        V v_fn = args29[1];
        V v_p0 = v_it[L"post"_k];
        (v_it.at(L"post"_k) = formula([=](Arguments args30) mutable -> V {
            V v_env = args30[0];
            V v_it2 = args30[1];
            V v_bb = args30[2];
            if(v_p0){
                v_p0({v_env, v_it2, v_bb});
            }
            v_fn({v_env, v_it2, v_bb});
            return {};
        }));
        return {};
    });
    bindFormula(v_chainPre, [=](Arguments args31) mutable -> V {
        V v_it = args31[0];
        V v_fn = args31[1];
        V v_p0 = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = formula([=](Arguments args32) mutable -> V {
            V v_env = args32[0];
            V v_it2 = args32[1];
            if(v_p0){
                v_p0({v_env, v_it2});
            }
            v_fn({v_env, v_it2});
            return {};
        }));
        return {};
    });
    bindFormula(v_withCopies, [=](Arguments args33) mutable -> V {
        V v_it = args33[0];
        V v_mainFn = args33[1];
        V v_copyFns = args33[2];
        V v_extra = args33[3];
        if(V(!v_it[L"charFns"_k])){
            (v_it.at(L"charFns"_k) = list({}));
        }
        V v_prev = v_it[L"charFns"_k].invoke(L"slice"_k);
        V v_cfs = v_copyFns.invoke(L"map"_k, {formula([&](Arguments args34) mutable -> V {
            V v_f = args34[0];
            return v_merged({v_prev.invoke(L"concat"_k, {list({v_f})})});
        })});
        v_addC({v_it, v_mainFn});
        v_chainPost({v_it, formula([=](Arguments args35) mutable -> V {
            V v_env = args35[0];
            V v_it2 = args35[1];
            for(V v_k = V(0); V(v_k < v_cfs[L"length"_k]); (v_k++)){
                verifyBudget();
                V v_ex = (V(kindOf(v_extra) == L"function"_v) ? v_extra({v_k, v_env}) : v_extra);
                V v_c = assign({record(), v_it2, record({{L"charFn"_k, v_cfs[v_k]}, {L"pieceFn"_k, V(nullptr)}, {L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}}), ([&](V t)->V{return bool(t) ? t : V(nullptr);})(v_ex)});
                root[L"drawItem"_k]({v_env, v_c});
            }
            return {};
        })});
        return {};
    });
    V v_COPY_RESET = record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, (-V(1))}, {L"clip"_k, V(nullptr)}, {L"clipY"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}});
    V v_copyOf = formula([=](Arguments args36) mutable -> V {
        V v_it2 = args36[0];
        V v_over = args36[1];
        return assign({record(), v_it2, v_COPY_RESET, ([&](V t)->V{return bool(t) ? t : V(nullptr);})(v_over)});
    });
    bindFormula(v_inItem, [=](Arguments args37) mutable -> V {
        V v_env = args37[0];
        V v_it = args37[1];
        V v_fn = args37[2];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        {OnExit cleanup38{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({v_ctx});
        }}
        return {};
    });
    bindFormula(v_lineExt, [=](Arguments args39) mutable -> V {
        V v_it = args39[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry40 = v_lay;
        for(V entry40 : sourceentry40.each()){
            verifyBudget();
            V v_g = entry40;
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
    bindFormula(v_lBox, [=](Arguments args41) mutable -> V {
        V v_it = args41[0];
        V v_pad = fallback(args41[1], V(0));
        V v_b = v_box({v_it});
        return record({{L"x0"_k, ((v_b[L"x0"_k] - v_it[L"x"_k]) - v_pad)}, {L"y0"_k, ((v_b[L"y0"_k] - v_it[L"y"_k]) - v_pad)}, {L"x1"_k, ((v_b[L"x1"_k] - v_it[L"x"_k]) + v_pad)}, {L"y1"_k, ((v_b[L"y1"_k] - v_it[L"y"_k]) + v_pad)}, {L"cx"_k, (v_b[L"cx"_k] - v_it[L"x"_k])}, {L"cy"_k, (v_b[L"cy"_k] - v_it[L"y"_k])}, {L"w"_k, (v_b[L"w"_k] + (v_pad * V(2)))}, {L"h"_k, (v_b[L"h"_k] + (v_pad * V(2)))}});
    });
    bindFormula(v_dBox, [=](Arguments args42) mutable -> V {
        V v_it = args42[0];
        V v_pad = fallback(args42[1], V(0));
        V v_b = v_box({v_it});
        V v_x0 = V(1000000000);
        V v_y0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y1 = (-V(1000000000));
        V sourceentry43 = list({list({v_b[L"x0"_k], v_b[L"y0"_k]}), list({v_b[L"x1"_k], v_b[L"y0"_k]}), list({v_b[L"x0"_k], v_b[L"y1"_k]}), list({v_b[L"x1"_k], v_b[L"y1"_k]})});
        for(V entry43 : sourceentry43.each()){
            verifyBudget();
            V item44 = entry43;
            V v_px = item44[0u];
            V v_py = item44[1u];
            V item45 = v_toD({v_it, (v_px - v_it[L"x"_k]), (v_py - v_it[L"y"_k])});
            V v_X = item45[0u];
            V v_Y = item45[1u];
            (v_x0 = minimum({v_x0, v_X}));
            (v_x1 = maximum({v_x1, v_X}));
            (v_y0 = minimum({v_y0, v_Y}));
            (v_y1 = maximum({v_y1, v_Y}));
        }
        V v_sk = ((V(std::abs((V(std::tan(((([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) * v_DEG)).number()))).number())) * v_b[L"h"_k]) * V(0.5));
        return record({{L"x0"_k, ((v_x0 - v_pad) - v_sk)}, {L"y0"_k, (v_y0 - v_pad)}, {L"x1"_k, ((v_x1 + v_pad) + v_sk)}, {L"y1"_k, (v_y1 + v_pad)}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}, {L"w"_k, (((v_x1 - v_x0) + (V(2) * v_pad)) + (V(2) * v_sk))}, {L"h"_k, ((v_y1 - v_y0) + (V(2) * v_pad))}});
    });
    bindFormula(v_scaleAbout, [=](Arguments args46) mutable -> V {
        V v_it = args46[0];
        V v_kx = args46[1];
        V v_ky = args46[2];
        V v_ax = args46[3];
        V v_ay = args46[4];
        if(V(!(v_ax).present())){
            V v_b = v_box({v_it});
            (v_ax = (v_b[L"cx"_k] - v_it[L"x"_k]));
            (v_ay = (v_b[L"cy"_k] - v_it[L"y"_k]));
        }
        V item47 = v_rot2({(v_ax * (V(1) - v_kx)), (v_ay * (V(1) - v_ky)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_dx = item47[0u];
        V v_dy = item47[1u];
        (v_it.at(L"x"_k) += v_dx);
        (v_it.at(L"y"_k) += v_dy);
        (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * v_kx));
        (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * v_ky));
        (v_it.at(L"_m"_k) = V(nullptr));
        return {};
    });
    bindFormula(v_sizeAbout, [=](Arguments args48) mutable -> V {
        V v_it = args48[0];
        V v_k = args48[1];
        V v_b = v_box({v_it});
        V v_ax = (v_b[L"cx"_k] - v_it[L"x"_k]);
        V v_ay = (v_b[L"cy"_k] - v_it[L"y"_k]);
        V item49 = v_rot2({(v_ax * (V(1) - v_k)), (v_ay * (V(1) - v_k)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_dx = item49[0u];
        V v_dy = item49[1u];
        (v_it.at(L"x"_k) += v_dx);
        (v_it.at(L"y"_k) += v_dy);
        (v_it.at(L"size"_k) *= v_k);
        (v_it.at(L"_m"_k) = V(nullptr));
        return {};
    });
    bindFormula(v_rotateAbout, [=](Arguments args50) mutable -> V {
        V v_it = args50[0];
        V v_deg = args50[1];
        V v_ax = args50[2];
        V v_ay = args50[3];
        V v_r0 = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V v_r1 = (v_r0 + (v_deg * v_DEG));
        V item51 = v_rot2({v_ax, v_ay, v_r0});
        V v_x0 = item51[0u];
        V v_y0 = item51[1u];
        V item52 = v_rot2({v_ax, v_ay, v_r1});
        V v_x1 = item52[0u];
        V v_y1 = item52[1u];
        (v_it.at(L"x"_k) += (v_x0 - v_x1));
        (v_it.at(L"y"_k) += (v_y0 - v_y1));
        (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_deg));
        return {};
    });
    bindFormula(v_gclip, [=](Arguments args53) mutable -> V {
        V v_g = args53[0];
        V v_it = args53[1];
        V v_gx = args53[2];
        V v_gy = args53[3];
        V v_kx = args53[4];
        V v_ky = args53[5];
        V v_xr = args53[6];
        V v_yr = args53[7];
        V v_sx = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * v_kx);
        V v_sy = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * v_ky);
        V v_o = record();
        if(V(!v_g[L"r90"_k])){
            if(v_xr){
                (v_o.at(L"clipX"_k) = list({((v_xr[V(0)] - v_gx) / (v_g[L"w"_k] * v_sx)), ((v_xr[V(1)] - v_gx) / (v_g[L"w"_k] * v_sx))}));
            }
            if(v_yr){
                (v_o.at(L"clipY"_k) = list({((v_yr[V(0)] - v_gy) / (v_g[L"h"_k] * v_sy)), ((v_yr[V(1)] - v_gy) / (v_g[L"h"_k] * v_sy))}));
            }
        }else{
            if(v_yr){
                (v_o.at(L"clipX"_k) = list({((v_yr[V(0)] - v_gy) / (v_sx * v_g[L"w"_k])), ((v_yr[V(1)] - v_gy) / (v_sx * v_g[L"w"_k]))}));
            }
            if(v_xr){
                (v_o.at(L"clipY"_k) = list({((-(v_xr[V(1)] - v_gx)) / (v_sy * v_g[L"h"_k])), ((-(v_xr[V(0)] - v_gx)) / (v_sy * v_g[L"h"_k]))}));
            }
        }
        return v_o;
    });
    V v_gCX = formula([=](Arguments args54) mutable -> V {
        V v_g = args54[0];
        V v_it = args54[1];
        return ((v_g[L"x"_k] + v_g[L"vx"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]));
    });
    V v_gCY = formula([=](Arguments args55) mutable -> V {
        V v_g = args55[0];
        V v_it = args55[1];
        return ((v_g[L"y"_k] + v_g[L"vy"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]));
    });
    bindFormula(v_halfPlane, [=](Arguments args56) mutable -> V {
        V v_ctx = args56[0];
        V v_dx = args56[1];
        V v_dy = args56[2];
        V v_s = args56[3];
        V v_sign = args56[4];
        V v_L = fallback(args56[5], V(100000));
        V v_tx = (-v_dy);
        V v_ty = v_dx;
        V v_a = (V(v_sign > V(0)) ? v_s : (v_s - v_L));
        V v_b = (V(v_sign > V(0)) ? (v_s + v_L) : v_s);
        v_ctx.invoke(L"moveTo"_k, {((v_dx * v_a) + (v_tx * v_L)), ((v_dy * v_a) + (v_ty * v_L))});
        v_ctx.invoke(L"lineTo"_k, {((v_dx * v_b) + (v_tx * v_L)), ((v_dy * v_b) + (v_ty * v_L))});
        v_ctx.invoke(L"lineTo"_k, {((v_dx * v_b) - (v_tx * v_L)), ((v_dy * v_b) - (v_ty * v_L))});
        v_ctx.invoke(L"lineTo"_k, {((v_dx * v_a) - (v_tx * v_L)), ((v_dy * v_a) - (v_ty * v_L))});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    bindFormula(v_polyL, [=](Arguments args57) mutable -> V {
        V v_ctx = args57[0];
        V v_it = args57[1];
        V v_pts = args57[2];
        for(V v_k = V(0); V(v_k < v_pts[L"length"_k]); (v_k++)){
            verifyBudget();
            V item58 = v_toD({v_it, v_pts[v_k][V(0)], v_pts[v_k][V(1)]});
            V v_X = item58[0u];
            V v_Y = item58[1u];
            (v_k ? v_ctx.invoke(L"lineTo"_k, {v_X, v_Y}) : v_ctx.invoke(L"moveTo"_k, {v_X, v_Y}));
        }
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    bindFormula(v_glyphBlur, [=](Arguments args59) mutable -> V {
        V v_it = args59[0];
        if(([&](V t)->V{return bool(t) ? t : V(!v_it[L"charFns"_k][L"length"_k]);})(V(!v_it[L"charFns"_k]))){
            return V(false);
        }
        V v_lay = v_layOf({v_it});
        V sourceentry60 = v_lay;
        for(V entry60 : sourceentry60.each()){
            verifyBudget();
            V v_g = entry60;
            V sourceentry61 = v_it[L"charFns"_k];
            for(V entry61 : sourceentry61.each()){
                verifyBudget();
                V v_f = entry61;
                V v_r = v_f({v_g[L"i"_k], v_g, v_lay[L"N"_k]});
                if(([&](V t)->V{return bool(t) ? V(v_r[L"blur"_k] > V(0.4)) : t;})(v_r)){
                    return V(true);
                }
            }
        }
        return V(false);
    });
    bindFormula(v_scaleGlyphBlur, [=](Arguments args62) mutable -> V {
        V v_it = args62[0];
        V v_k = args62[1];
        if(([&](V t)->V{return bool(t) ? t : V(!v_it[L"charFns"_k][L"length"_k]);})(V(!v_it[L"charFns"_k]))){
            return V{};
        }
        V v_m = v_merged({v_it[L"charFns"_k].invoke(L"splice"_k, {V(0)})});
        v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args63) mutable -> V {
            V v_i = args63[0];
            V v_g = args63[1];
            V v_n = args63[2];
            V v_r = v_m({v_i, v_g, v_n});
            return (([&](V t)->V{return bool(t) ? v_r[L"blur"_k] : t;})(v_r) ? assign({record(), v_r, record({{L"blur"_k, (v_r[L"blur"_k] * v_k)}})}) : v_r);
        })});
        return {};
    });
    V v_beatLen = formula([=](Arguments args64) mutable -> V {
        V v_env = args64[0];
        V v_fb = args64[1];
        return (([&](V t)->V{return bool(t) ? v_env[L"beat"_k][L"len"_k] : t;})(v_env[L"beat"_k]) ? v_env[L"beat"_k][L"len"_k] : v_fb);
    });
    V v_beatSince = formula([=](Arguments args65) mutable -> V {
        V v_env = args65[0];
        V v_fb = args65[1];
        return (v_env[L"beat"_k] ? v_env[L"beat"_k][L"since"_k] : (((v_env[L"ltb"_k] % v_fb) + v_fb) % v_fb));
    });
    V v_beatIdx = formula([=](Arguments args66) mutable -> V {
        V v_env = args66[0];
        V v_fb = args66[1];
        return (v_env[L"beat"_k] ? v_env[L"beat"_k][L"index"_k] : V(std::floor(((v_env[L"ltb"_k] / v_fb)).number())));
    });
    V v_darkBg = formula([=](Arguments args67) mutable -> V {
        V v_env = args67[0];
        return V(root[L"lum"_k]({v_env[L"sc"_k][L"bg"_k]}) < V(0.5));
    });
    V v_primary = formula([=](Arguments args68) mutable -> V {
        V v_it = args68[0];
        return ([&](V t)->V{return bool(t) ? V(v_it[L"fill"_k] != V(false)) : t;})(V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) > V(0.9)));
    });
    V v_X = record();
    (v_X.at(L"peelOff"_k) = record({
        {L"name"_k, L"ステッカー剥がし"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args69) mutable -> V {
            V v_dur = args69[0];
            return root[L"clamp"_k]({(v_dur * V(0.36)), V(0.3), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args70) mutable -> V {
            V v_env = args70[0];
            V v_it = args70[1];
            V v_p = args70[2];
            V v_q = (v_isSingle({v_env, v_it}) ? v_win({v_p, v_orderOf({v_env, v_it})({V(0), V(1)}), V(0.4)}) : v_p);
            if(V(v_q <= V(0))){
                return V{};
            }
            V v_v = (shift(root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), V(311)}), V(5)) & V(3));
            V v_dx = list({V(0.83), (-V(0.83)), V(0.83), (-V(0.83))})[v_v];
            V v_dy = list({V(0.56), V(0.56), (-V(0.56)), (-V(0.56))})[v_v];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, (v_sz * V(0.06))});
            V v_us = list({list({v_bb[L"x0"_k], v_bb[L"y0"_k]}), list({v_bb[L"x1"_k], v_bb[L"y0"_k]}), list({v_bb[L"x0"_k], v_bb[L"y1"_k]}), list({v_bb[L"x1"_k], v_bb[L"y1"_k]})}).invoke(L"map"_k, {formula([&](Arguments args71) mutable -> V {
                V v_c = args71[0];
                return ((v_c[V(0)] * v_dx) + (v_c[V(1)] * v_dy));
            })});
            V v_u0 = minimum(flatten({v_us}).items());
            V v_u1 = maximum(flatten({v_us}).items());
            V v_PE = V(0.74);
            V v_f = root[L"clamp"_k]({(v_q / v_PE)});
            V v_fly = root[L"clamp"_k]({((v_q - v_PE) / (V(1) - v_PE))});
            V v_s = root[L"lerp"_k]({v_u0, v_u1, ((V(0.1) * v_f) + (((V(0.9) * v_f) * v_f) * (V(3) - (V(2) * v_f))))});
            V v_a0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_c0 = v_colOf({v_it});
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_back = v_mixC({v_mixC({v_c0, v_bg, V(0.5)}), v_env[L"sc"_k][L"accent"_k], V(0.18)});
            if(V(v_f < V(1))){
                (v_it.at(L"clipFn"_k) = formula([=](Arguments args72) mutable -> V {
                    V v_ctx = args72[0];
                    return v_halfPlane({v_ctx, v_dx, v_dy, v_s, V(1)});
                }));
            }else{
                (v_it.at(L"alpha"_k) = V(0));
            }
            v_chainPost({v_it, formula([=](Arguments args73) mutable -> V {
                V v_env2 = args73[0];
                V v_it2 = args73[1];
                V v_ctx = v_env2[L"ctx"_k];
                V v_fa = (v_a0 * (V(1) - v_E[L"inQuad"_k]({v_fly})));
                if(V(v_fa <= V(0.01))){
                    return V{};
                }
                V v_lift = (v_sz * (V(0.05) + (V(0.1) * v_f)));
                V v_flap = v_copyOf({v_it2, record({{L"alpha"_k, v_fa}, {L"color"_k, v_back}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"blur"_k, V(0)}, {L"ghost"_k, V(false)}, {L"shadow"_k, (V(v_env2[L"pass"_k] == L"main"_v) ? record({{L"color"_k, root[L"rgba"_k]({L"#000000"_v, (v_darkBg({v_env2}) ? V(0.5) : V(0.28))})}, {L"blur"_k, (v_sz * V(0.12))}, {L"dx"_k, (v_dx * v_lift)}, {L"dy"_k, ((v_dy * v_lift) + v_lift)}}) : V(nullptr))}})});
                v_ctx.invoke(L"save"_k);
                if(V(v_fly <= V(0))){
                    v_ctx.invoke(L"beginPath"_k);
                    v_halfPlane({v_ctx, v_dx, v_dy, v_s, V(1)});
                    v_ctx.invoke(L"clip"_k);
                }else{
                    V v_m = (((v_sz * V(2.2)) * v_fly) * v_fly);
                    v_ctx.invoke(L"translate"_k, {(v_dx * v_m), ((v_dy * v_m) - ((v_sz * V(1.2)) * v_fly))});
                }
                v_ctx.invoke(L"transform"_k, {(V(1) - ((V(2) * v_dx) * v_dx)), (((-V(2)) * v_dx) * v_dy), (((-V(2)) * v_dx) * v_dy), (V(1) - ((V(2) * v_dy) * v_dy)), ((V(2) * v_s) * v_dx), ((V(2) * v_s) * v_dy)});
                root[L"drawItem"_k]({v_env2, v_flap});
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"crumpleOut"_k) = record({
        {L"name"_k, L"丸めて捨てる"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args74) mutable -> V {
            V v_dur = args74[0];
            return root[L"clamp"_k]({(v_dur * V(0.42)), V(0.36), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args75) mutable -> V {
            V v_env = args75[0];
            V v_it = args75[1];
            V v_p = args75[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_W = v_env[L"W"_k];
            V v_H = v_env[L"H"_k];
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_c0 = v_colOf({v_it});
            V v_g1 = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_p / V(0.15))}), V(1.6)});
            V v_g2 = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_p - V(0.17)) / V(0.15))}), V(1.6)});
            V v_g3 = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_p - V(0.34)) / V(0.15))}), V(1.6)});
            V v_cr = root[L"clamp"_k]({(((V(0.45) * v_g1) + (V(0.3) * v_g2)) + (V(0.25) * v_g3)), V(0), V(1.08)});
            V v_k = (V(1) - (V(0.93) * minimum({V(1), v_cr})));
            V v_v = root[L"clamp"_k]({((v_p - V(0.5)) / V(0.5))});
            V v_dir = (v_cutBit({v_env, V(21)}) ? V(1) : (-V(1)));
            V v_spin = (v_dir * ((v_cr * V(25)) + ((V(620) * v_v) * v_v)));
            V v_tx = (((v_dir * v_W) * V(0.42)) * v_v);
            V v_ty = ((((-v_H) * V(0.8)) * v_v) + (((v_H * V(1.75)) * v_v) * v_v));
            V v_alpha = v_fadeEnd({v_p, V(0.88)});
            if(v_isSingle({v_env, v_it})){
                V v_mi = ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]));
                V v_jx = ((root[L"rs"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), v_mi, V(23)}) * v_it[L"size"_k]) * V(0.25));
                V v_jy = ((root[L"rs"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), v_mi, V(24)}) * v_it[L"size"_k]) * V(0.25));
                V item76 = v_rot2({(((v_it[L"x"_k] - (v_W / V(2))) * v_k) + (v_jx * v_cr)), (((v_it[L"y"_k] - (v_H / V(2))) * v_k) + (v_jy * v_cr)), (v_spin * v_DEG)});
                V v_nx = item76[0u];
                V v_ny = item76[1u];
                (v_it.at(L"x"_k) = (((v_W / V(2)) + v_nx) + v_tx));
                (v_it.at(L"y"_k) = (((v_H / V(2)) + v_ny) + v_ty));
                (v_it.at(L"rot"_k) = ((([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_spin) + ((root[L"rs"_k]({v_seed, V(22)}) * V(150)) * v_cr)));
                (v_it.at(L"size"_k) *= (V(1) - (V(0.5) * minimum({V(1), v_cr}))));
                (v_it.at(L"_m"_k) = V(nullptr));
                (v_it.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) + ((root[L"rs"_k]({v_seed, V(25)}) * V(22)) * v_cr)));
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_alpha));
                return V{};
            }
            V v_b = v_lBox({v_it});
            V v_ox = v_b[L"cx"_k];
            V v_oy = v_b[L"cy"_k];
            V v_sz = v_it[L"size"_k];
            V item77 = v_dirI({v_it, v_tx, v_ty});
            V v_tix = item77[0u];
            V v_tiy = item77[1u];
            v_addC({v_it, formula([=](Arguments args78) mutable -> V {
                V v_i = args78[0];
                V v_g = args78[1];
                V v_px = (v_gCX({v_g, v_it}) - v_ox);
                V v_py = (v_gCY({v_g, v_it}) - v_oy);
                V v_jx = ((root[L"rs"_k]({v_seed, v_i, V(26)}) * v_sz) * V(0.22));
                V v_jy = ((root[L"rs"_k]({v_seed, v_i, V(27)}) * v_sz) * V(0.22));
                V item79 = v_rot2({((v_px * v_k) + (v_jx * v_cr)), ((v_py * v_k) + (v_jy * v_cr)), (v_spin * v_DEG)});
                V v_nx = item79[0u];
                V v_ny = item79[1u];
                V v_r1 = root[L"r"_k]({v_seed, v_i, V(28)});
                V v_r2 = root[L"r"_k]({v_seed, v_i, V(29)});
                return record({{L"dx"_k, ((v_nx - v_px) + v_tix)}, {L"dy"_k, ((v_ny - v_py) + v_tiy)}, {L"rot"_k, (v_spin + ((root[L"rs"_k]({v_seed, v_i, V(30)}) * V(170)) * v_cr))}, {L"s"_k, (V(1) - (V(0.55) * minimum({V(1), v_cr})))}, {L"sx"_k, (V(1) - ((V(0.35) * v_r1) * v_cr))}, {L"sy"_k, (V(1) - ((V(0.35) * v_r2) * v_cr))}, {L"skew"_k, ((root[L"rs"_k]({v_seed, v_i, V(31)}) * V(26)) * v_cr)}, {L"color"_k, (V(v_r1 < V(0.45)) ? v_mixC({v_c0, v_bg, (V(0.3) * minimum({V(1), v_cr}))}) : V{})}, {L"a"_k, v_alpha}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"tearOut"_k) = record({
        {L"name"_k, L"破り捨て"_v},
        {L"tags"_k, list({L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"slice"_v},
        {L"outDur"_k, formula([=](Arguments args80) mutable -> V {
            V v_dur = args80[0];
            return root[L"clamp"_k]({(v_dur * V(0.38)), V(0.3), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args81) mutable -> V {
            V v_env = args81[0];
            V v_it = args81[1];
            V v_p = args81[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_polyA;
            V v_polyB;
            V v_piv;
            if(([&](V t)->V{return bool(t) ? V(!v_vert) : t;})(v_isSingle({v_env, v_it}))){
                V v_cs = (v_env[L"cut"_k][L"seed"_k] | V(0));
                V v_bb = v_dBox({v_it, (v_sz * V(0.3))});
                V v_W = v_env[L"W"_k];
                V v_K = root[L"clamp"_k]({V(std::ceil((((v_bb[L"y1"_k] - v_bb[L"y0"_k]) / (v_sz * V(0.08)))).number())), V(4), V(40)});
                V v_jD = list({});
                for(V v_k = V(0); V(v_k <= v_K); (v_k++)){
                    verifyBudget();
                    V v_Y = root[L"lerp"_k]({v_bb[L"y0"_k], v_bb[L"y1"_k], (v_k / v_K)});
                    v_jD.invoke(L"push"_k, {list({(((v_W / V(2)) + ((root[L"noise1"_k]({(v_Y / (v_env[L"H"_k] * V(0.035))), (v_cs + V(5))}) * v_env[L"H"_k]) * V(0.02))) + ((root[L"rs"_k]({v_cs, round((v_Y / (v_env[L"H"_k] * V(0.008)))), V(331)}) * v_env[L"H"_k]) * V(0.006))), v_Y})});
                }
                V v_L = formula([=](Arguments args82) mutable -> V {
                    V v_pts = args82[0];
                    return v_pts.invoke(L"map"_k, {formula([&](Arguments args83) mutable -> V {
                        V item84 = args83[0];
                        V v_X2 = item84[0u];
                        V v_Y2 = item84[1u];
                        return v_toL({v_it, v_X2, v_Y2});
                    })});
                });
                (v_polyA = v_L({flatten({list({list({(-v_W), v_bb[L"y0"_k]})}), v_jD, list({list({(-v_W), v_bb[L"y1"_k]})})})}));
                (v_polyB = v_L({flatten({list({list({(V(2) * v_W), v_bb[L"y0"_k]})}), v_jD, list({list({(V(2) * v_W), v_bb[L"y1"_k]})})})}));
                (v_piv = v_toL({v_it, (v_W / V(2)), (v_env[L"H"_k] * V(0.62))}));
            }else{
                V v_b = v_lBox({v_it, (v_sz * V(0.3))});
                V v_mid = (v_vert ? v_b[L"cy"_k] : v_b[L"cx"_k]);
                V v_a0 = (v_vert ? v_b[L"x0"_k] : v_b[L"y0"_k]);
                V v_a1 = (v_vert ? v_b[L"x1"_k] : v_b[L"y1"_k]);
                V v_K = root[L"clamp"_k]({V(std::ceil((((v_a1 - v_a0) / (v_sz * V(0.08)))).number())), V(6), V(48)});
                V v_jag = list({});
                for(V v_k = V(0); V(v_k <= v_K); (v_k++)){
                    verifyBudget();
                    V v_t = root[L"lerp"_k]({v_a0, v_a1, (v_k / v_K)});
                    V v_off = (((root[L"rs"_k]({v_seed, v_k, V(331)}) * v_sz) * V(0.05)) + ((root[L"noise1"_k]({(v_k * V(0.35)), (v_seed + V(5))}) * v_sz) * V(0.16)));
                    v_jag.invoke(L"push"_k, {(v_vert ? list({v_t, (v_mid + v_off)}) : list({(v_mid + v_off), v_t}))});
                }
                (v_polyA = (v_vert ? flatten({list({list({v_b[L"x0"_k], (v_b[L"y0"_k] - v_sz)})}), v_jag, list({list({v_b[L"x1"_k], (v_b[L"y0"_k] - v_sz)})})}) : flatten({list({list({(v_b[L"x0"_k] - v_sz), v_b[L"y0"_k]})}), v_jag, list({list({(v_b[L"x0"_k] - v_sz), v_b[L"y1"_k]})})})));
                (v_polyB = (v_vert ? flatten({list({list({v_b[L"x0"_k], (v_b[L"y1"_k] + v_sz)})}), v_jag, list({list({v_b[L"x1"_k], (v_b[L"y1"_k] + v_sz)})})}) : flatten({list({list({(v_b[L"x1"_k] + v_sz), v_b[L"y0"_k]})}), v_jag, list({list({(v_b[L"x1"_k] + v_sz), v_b[L"y1"_k]})})})));
                (v_piv = v_jag[(v_jag[L"length"_k] - V(1))]);
            }
            V v_o = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_p / V(0.32))})});
            V v_v = root[L"clamp"_k]({((v_p - V(0.26)) / V(0.74))});
            V v_th = ((V(7) * v_o) + ((V(40) * v_v) * v_v));
            V v_fall = (((v_env[L"H"_k] * V(1.1)) * v_v) * v_v);
            V v_side = ((v_sz * V(1.6)) * v_v);
            V v_place = formula([=](Arguments args85) mutable -> V {
                V v_h = args85[0];
                V v_sgn = args85[1];
                v_rotateAbout({v_h, ((v_vert ? (-v_sgn) : v_sgn) * v_th), v_piv[V(0)], v_piv[V(1)]});
                if(v_vert){
                    (v_h.at(L"x"_k) += (((v_sgn * v_side) * V(0.35)) - (v_side * V(0.4))));
                    (v_h.at(L"y"_k) += (v_fall + (((v_sgn * v_sz) * V(0.3)) * v_v)));
                }else{
                    (v_h.at(L"x"_k) += (v_sgn * v_side));
                    (v_h.at(L"y"_k) += (v_fall * (V(v_sgn < V(0)) ? V(1) : V(0.85))));
                }
                return {};
            });
            V v_A = record({{L"x"_k, v_it[L"x"_k]}, {L"y"_k, v_it[L"y"_k]}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k])}});
            V v_B = record({{L"x"_k, v_it[L"x"_k]}, {L"y"_k, v_it[L"y"_k]}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k])}});
            v_place({v_A, (-V(1))});
            v_place({v_B, V(1)});
            V v_alpha = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_fadeEnd({v_p, V(0.82)}));
            (v_it.at(L"x"_k) = v_A[L"x"_k]);
            (v_it.at(L"y"_k) = v_A[L"y"_k]);
            (v_it.at(L"rot"_k) = v_A[L"rot"_k]);
            (v_it.at(L"alpha"_k) = v_alpha);
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args86) mutable -> V {
                V v_ctx = args86[0];
                V v_e2 = args86[1];
                V v_it3 = args86[2];
                return v_polyL({v_ctx, v_it3, v_polyA});
            }));
            v_chainPost({v_it, formula([=](Arguments args87) mutable -> V {
                V v_env2 = args87[0];
                V v_it2 = args87[1];
                root[L"drawFx"_k]({v_env2, v_copyOf({v_it2, record({
                    {L"x"_k, v_B[L"x"_k]},
                    {L"y"_k, v_B[L"y"_k]},
                    {L"rot"_k, v_B[L"rot"_k]},
                    {L"clipFn"_k, formula([=](Arguments args88) mutable -> V {
                        V v_ctx = args88[0];
                        V v_e3 = args88[1];
                        V v_it3 = args88[2];
                        return v_polyL({v_ctx, v_it3, v_polyB});
                    })}
                })})});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"scorchOut"_k) = record({
        {L"name"_k, L"焦げて消える"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args89) mutable -> V {
            V v_dur = args89[0];
            return root[L"clamp"_k]({(v_dur * V(0.4)), V(0.32), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V v_it = args90[1];
            V v_p = args90[2];
            V v_single = v_isSingle({v_env, v_it});
            V v_q = v_p;
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_sz = v_it[L"size"_k];
            V v_t = v_env[L"ltb"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_c0 = v_colOf({v_it});
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_seed = (v_single ? (v_env[L"cut"_k][L"seed"_k] | V(0)) : (v_it[L"seed"_k] | V(0)));
            V v_U = (v_single ? (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.16)) : v_sz);
            V v_bb = v_dBox({v_it, (v_sz * V(0.2))});
            V v_d = (v_vert ? list({V(0.22), V(1)}) : list({V(1), V(0.22)}));
            V v_dl = V(std::hypot((v_d[V(0)]).number(), (v_d[V(1)]).number()));
            (v_d = list({(v_d[V(0)] / v_dl), (v_d[V(1)] / v_dl)}));
            if(v_cutBit({v_env, V(31)})){
                (v_d = list({(-v_d[V(0)]), (-v_d[V(1)])}));
            }
            V v_tn = list({(-v_d[V(1)]), v_d[V(0)]});
            V v_cs = list({list({v_bb[L"x0"_k], v_bb[L"y0"_k]}), list({v_bb[L"x1"_k], v_bb[L"y0"_k]}), list({v_bb[L"x0"_k], v_bb[L"y1"_k]}), list({v_bb[L"x1"_k], v_bb[L"y1"_k]})});
            V v_us = v_cs.invoke(L"map"_k, {formula([&](Arguments args91) mutable -> V {
                V v_c = args91[0];
                return ((v_c[V(0)] * v_d[V(0)]) + (v_c[V(1)] * v_d[V(1)]));
            })});
            V v_ws = v_cs.invoke(L"map"_k, {formula([&](Arguments args92) mutable -> V {
                V v_c = args92[0];
                return ((v_c[V(0)] * v_tn[V(0)]) + (v_c[V(1)] * v_tn[V(1)]));
            })});
            V v_w0 = minimum(flatten({v_ws}).items());
            V v_w1 = maximum(flatten({v_ws}).items());
            V v_ux = (v_single ? list({list({V(0), V(0)}), list({v_env[L"W"_k], V(0)}), list({V(0), v_env[L"H"_k]}), list({v_env[L"W"_k], v_env[L"H"_k]})}).invoke(L"map"_k, {formula([&](Arguments args93) mutable -> V {
                V v_c = args93[0];
                return ((v_c[V(0)] * v_d[V(0)]) + (v_c[V(1)] * v_d[V(1)]));
            })}) : v_us);
            V v_u0 = minimum(flatten({v_ux}).items());
            V v_u1 = maximum(flatten({v_ux}).items());
            V v_rough = (v_U * V(0.2));
            V v_band = (v_U * V(0.4));
            V v_S = formula([=](Arguments args94) mutable -> V {
                V v_x = args94[0];
                return root[L"lerp"_k]({(v_u0 - (v_rough * V(1.3))), ((v_u1 + (v_rough * V(1.3))) + v_band), v_E[L"inOutSine"_k]({v_x})});
            });
            V v_s = v_S({v_q});
            V v_K = root[L"clamp"_k]({V(std::ceil((((v_w1 - v_w0) / (v_U * V(0.07)))).number())), V(6), V(60)});
            V v_pt = formula([=](Arguments args95) mutable -> V {
                V v_u = args95[0];
                V v_w = args95[1];
                return list({((v_d[V(0)] * v_u) + (v_tn[V(0)] * v_w)), ((v_d[V(1)] * v_u) + (v_tn[V(1)] * v_w))});
            });
            V v_edgeU = formula([=](Arguments args96) mutable -> V {
                V v_w = args96[0];
                return (v_s + (v_rough * ((V(0.75) * root[L"noise1"_k]({((v_w / v_U) * V(2.4)), v_seed})) + (V(0.3) * root[L"noise1"_k]({(((v_w / v_U) * V(8)) + (v_t * V(6))), (v_seed + V(3))})))));
            });
            V v_edge = list({});
            for(V v_k = V(0); V(v_k <= v_K); (v_k++)){
                verifyBudget();
                V v_w = root[L"lerp"_k]({v_w0, v_w1, (v_k / v_K)});
                v_edge.invoke(L"push"_k, {list({v_edgeU({v_w}), v_w})});
            }
            V v_uMax = maximum(flatten({v_us}).items());
            if(v_edge.invoke(L"every"_k, {formula([&](Arguments args97) mutable -> V {
                V v_e = args97[0];
                return V(v_e[V(0)] > (v_uMax + v_rough));
            })})){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_far = (maximum({v_u1, v_uMax}) + (v_U * V(4)));
            V v_path = formula([=](Arguments args98) mutable -> V {
                V v_ctx = args98[0];
                V v_off0 = args98[1];
                V v_off1 = args98[2];
                v_edge.invoke(L"forEach"_k, {formula([&](Arguments args99) mutable -> V {
                    V item100 = args99[0];
                    V v_u = item100[0u];
                    V v_w = item100[1u];
                    V v_k = args99[1];
                    V v_P2 = v_pt({(v_u + v_off0), v_w});
                    (v_k ? v_ctx.invoke(L"lineTo"_k, {v_P2[V(0)], v_P2[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_P2[V(0)], v_P2[V(1)]}));
                    return {};
                })});
                if(V(!(v_off1).present())){
                    V v_A2 = v_pt({v_far, v_w1});
                    V v_B2 = v_pt({v_far, v_w0});
                    v_ctx.invoke(L"lineTo"_k, {v_A2[V(0)], v_A2[V(1)]});
                    v_ctx.invoke(L"lineTo"_k, {v_B2[V(0)], v_B2[V(1)]});
                }else{
                    for(V v_k = (v_edge[L"length"_k] - V(1)); V(v_k >= V(0)); (v_k--)){
                        verifyBudget();
                        V v_P2 = v_pt({(v_edge[v_k][V(0)] + v_off1), v_edge[v_k][V(1)]});
                        v_ctx.invoke(L"lineTo"_k, {v_P2[V(0)], v_P2[V(1)]});
                    }
                }
                v_ctx.invoke(L"closePath"_k);
                return {};
            });
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args101) mutable -> V {
                V v_ctx = args101[0];
                return v_path({v_ctx, V(0), V(nullptr)});
            }));
            V v_heat = v_mixC({v_c0, v_acc, V(0.85)});
            V v_soot = (v_darkBg({v_env}) ? v_mixC({v_bg, v_acc, V(0.25)}) : v_mixC({v_bg, L"#000000"_v, V(0.45)}));
            V v_lw = maximum({V(1.5), (v_U * V(0.03))});
            V v_a0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_rimA = (v_a0 * (V(1) - root[L"smooth"_k]({V(0.86), V(1), v_q})));
            v_chainPost({v_it, formula([=](Arguments args102) mutable -> V {
                V v_env2 = args102[0];
                V v_it2 = args102[1];
                root[L"drawFx"_k]({v_env2, v_copyOf({v_it2, record({
                    {L"color"_k, v_heat},
                    {L"gradient"_k, V(nullptr)},
                    {L"pattern"_k, V(nullptr)},
                    {L"alpha"_k, (v_a0 * V(0.9))},
                    {L"clipFn"_k, formula([=](Arguments args103) mutable -> V {
                        V v_ctx = args103[0];
                        return v_path({v_ctx, V(0), v_band});
                    })}
                })})});
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_ep = v_edge.invoke(L"map"_k, {formula([&](Arguments args104) mutable -> V {
                    V item105 = args104[0];
                    V v_u = item105[0u];
                    V v_w = item105[1u];
                    return v_pt({v_u, v_w});
                })});
                V v_sp = v_edge.invoke(L"map"_k, {formula([&](Arguments args106) mutable -> V {
                    V item107 = args106[0];
                    V v_u = item107[0u];
                    V v_w = item107[1u];
                    return v_pt({(v_u - (v_lw * V(1.6))), v_w});
                })});
                v_env2.invoke(L"line"_k, {v_sp, v_soot, (v_lw * V(2.2)), (V(0.8) * v_rimA), V(false)});
                v_env2.invoke(L"line"_k, {v_ep, v_acc, (v_lw * V(4)), (V(0.22) * v_rimA), V(false)});
                v_env2.invoke(L"line"_k, {v_ep, v_acc, v_lw, v_rimA, V(false)});
                for(V v_j = V(0); V(v_j < (v_single ? V(6) : V(22))); (v_j++)){
                    verifyBudget();
                    V v_t0 = (root[L"r"_k]({v_seed, v_j, V(341)}) * V(0.85));
                    V v_age = ((v_q - v_t0) / V(0.28));
                    if(([&](V t)->V{return bool(t) ? t : V(v_age >= V(1));})(V(v_age <= V(0)))){
                        continue;
                    }
                    V v_w = root[L"lerp"_k]({v_w0, v_w1, root[L"r"_k]({v_seed, v_j, V(342)})});
                    V item108 = v_pt({((v_edgeU({v_w}) - (v_s - v_S({v_t0}))) - (v_U * V(0.05))), v_w});
                    V v_X0 = item108[0u];
                    V v_Y0 = item108[1u];
                    V v_X1 = ((v_X0 - (((v_d[V(0)] * v_U) * V(0.3)) * v_age)) + ((V(std::sin((((v_age * V(7)) + v_j)).number())) * v_U) * V(0.06)));
                    V v_Y1 = ((v_Y0 - (((v_d[V(1)] * v_U) * V(0.3)) * v_age)) - ((v_U * V(0.9)) * v_age));
                    v_env2.invoke(L"circle"_k, {v_X1, v_Y1, maximum({V(0.8), ((v_U * V(0.028)) * (V(1) - v_age))}), v_acc, V(nullptr), V(0), (v_a0 * (V(1) - v_age)), V(false)});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"overexposeOut"_k) = record({
        {L"name"_k, L"白飛び"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"blur"_v},
        {L"apply"_k, formula([=](Arguments args109) mutable -> V {
            V v_env = args109[0];
            V v_it = args109[1];
            V v_p = args109[2];
            V v_dark = v_darkBg({v_env});
            V v_c0 = v_colOf({v_it});
            V v_sz = v_it[L"size"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_hot = (v_dark ? L"#ffffff"_v : v_env[L"sc"_k][L"bg"_k]);
            V v_glow = (v_dark ? v_mixC({v_acc, L"#ffffff"_v, V(0.45)}) : v_acc);
            V v_a = v_E[L"inQuad"_k]({root[L"clamp"_k]({(v_p / V(0.5))})});
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_p / V(0.7))})});
            (v_it.at(L"color"_k) = v_mixC({v_c0, v_hot, v_a}));
            if(v_it[L"gradient"_k]){
                (v_it.at(L"gradient"_k) = V(nullptr));
            }
            if(v_it[L"pattern"_k]){
                (v_it.at(L"pattern"_k) = V(nullptr));
            }
            v_scaleGlyphBlur({v_it, (V(1) - root[L"smooth"_k]({V(0), V(0.12), v_p}))});
            if(V(v_p > V(0.08))){
                (v_it.at(L"extrude"_k) = V(nullptr));
                v_chainPre({v_it, formula([=](Arguments args110) mutable -> V {
                    V v_e2 = args110[0];
                    V v_i2 = args110[1];
                    (v_i2.at(L"extrude"_k) = V(nullptr));
                    return {};
                })});
            }
            v_sizeAbout({v_it, (V(1) + (V(0.07) * v_e))});
            (v_it.at(L"track"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) + (V(0.06) * v_e)));
            V v_fade = (V(1) - v_E[L"inOutSine"_k]({root[L"clamp"_k]({((v_p - V(0.38)) / V(0.62))})}));
            if(V(v_env[L"pass"_k] == L"main"_v)){
                (v_it.at(L"shadow"_k) = record({{L"color"_k, root[L"rgba"_k]({v_glow, V(0.95)})}, {L"blur"_k, (v_sz * (V(0.05) + (V(0.4) * v_e)))}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}}));
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_fade));
            if(([&](V t)->V{return bool(t) ? V(v_p > V(0.12)) : t;})(([&](V t)->V{return bool(t) ? V(v_e > V(0.02)) : t;})(V(v_env[L"pass"_k] == L"main"_v)))){
                V v_ga = v_it[L"alpha"_k];
                v_chainPre({v_it, formula([=](Arguments args111) mutable -> V {
                    V v_env2 = args111[0];
                    V v_it2 = args111[1];
                    return root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, record({{L"color"_k, v_glow}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"stroke"_k, V(0)}, {L"alpha"_k, (v_ga * V(0.8))}, {L"blur"_k, V(0)}, {L"charFn"_k, v_it2[L"charFn"_k]}, {L"shadow"_k, record({{L"color"_k, root[L"rgba"_k]({v_glow, V(1)})}, {L"blur"_k, ((v_sz * V(0.9)) * v_e)}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}})}})})});
                })});
            }
            V v_st = V(std::sin(((V(3.141592653589793) * root[L"clamp"_k]({((v_p - V(0.12)) / V(0.88))}))).number()));
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) == V(0));})(V(!v_isSingle({v_env, v_it}))) : t;})(([&](V t)->V{return bool(t) ? v_primary({v_it}) : t;})(V(v_st > V(0.02))))){
                v_chainPost({v_it, formula([=](Arguments args112) mutable -> V {
                    V v_env2 = args112[0];
                    V v_it2 = args112[1];
                    V v_bb = args112[2];
                    V v_B = (v_isSingle({v_env2, v_it2}) ? record({{L"cx"_k, (v_env2[L"W"_k] / V(2))}, {L"cy"_k, v_it2[L"y"_k]}}) : v_dBox({v_it2, V(0)}));
                    V v_w = ((v_isSingle({v_env2, v_it2}) ? (v_env2[L"W"_k] * V(0.5)) : v_B[L"w"_k]) * (V(0.8) + (V(0.9) * v_e)));
                    V v_cy = v_B[L"cy"_k];
                    V v_cx = v_B[L"cx"_k];
                    v_env2.invoke(L"rect"_k, {(v_cx - (v_w / V(2))), (v_cy - (v_sz * V(0.09))), v_w, (v_sz * V(0.18)), v_glow, (V(0.14) * v_st), V(false)});
                    v_env2.invoke(L"rect"_k, {(v_cx - (v_w * V(0.75))), (v_cy - (v_sz * V(0.03))), (v_w * V(1.5)), (v_sz * V(0.06)), v_glow, (V(0.35) * v_st), V(false)});
                    v_env2.invoke(L"rect"_k, {(v_cx - (v_w * V(0.9))), (v_cy - (v_sz * V(0.009))), (v_w * V(1.8)), (v_sz * V(0.018)), v_glow, (V(0.95) * v_st), V(false)});
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"scanOut"_k) = record({
        {L"name"_k, L"走査線消去"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"slice"_v},
        {L"apply"_k, formula([=](Arguments args113) mutable -> V {
            V v_env = args113[0];
            V v_it = args113[1];
            V v_p = args113[2];
            V v_sz = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_bb = v_dBox({v_it, (v_sz * V(0.3))});
            V v_h = (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
            V v_pitch = maximum({V(2.5), (v_sz * V(0.065))});
            if(V((v_h / v_pitch) > V(64))){
                (v_pitch = (v_h / V(64)));
            }
            V v_n = V(std::ceil(((v_h / v_pitch)).number()));
            V v_ph = (v_h / v_n);
            V v_single = v_isSingle({v_env, v_it});
            V v_L = (v_single ? (v_env[L"H"_k] * V(0.14)) : maximum({(v_sz * V(0.9)), (v_h * V(0.3))}));
            V v_ys = (v_single ? root[L"lerp"_k]({(v_env[L"H"_k] * V(0.2)), ((v_env[L"H"_k] * V(0.8)) + v_L), v_p}) : root[L"lerp"_k]({(v_bb[L"y0"_k] - (v_sz * V(0.02))), (v_bb[L"y1"_k] + v_L), v_p}));
            V v_rects = list({});
            V v_lastScan = (-V(1));
            for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                verifyBudget();
                V v_y0 = (v_bb[L"y0"_k] + (v_j * v_ph));
                V v_yc = (v_y0 + (v_ph / V(2)));
                V v_a = root[L"clamp"_k]({((v_ys - v_yc) / v_L)});
                if(V(v_a <= V(0))){
                    break;
                }
                (v_lastScan = v_j);
                V v_keep = ((v_j & V(1)) ? (V(1) - root[L"clamp"_k]({(v_a / V(0.4))})) : (V(1) - v_E[L"inQuad"_k]({v_a})));
                V v_hh = ((v_ph * v_keep) * V(0.8));
                if(V(v_hh > V(0.08))){
                    v_rects.invoke(L"push"_k, {list({(v_yc - (v_hh / V(2))), v_hh})});
                }
            }
            V v_yU = (v_bb[L"y0"_k] + ((v_lastScan + V(1)) * v_ph));
            if(([&](V t)->V{return bool(t) ? V(v_yU >= (v_bb[L"y1"_k] - V(0.5))) : t;})(V(!v_rects[L"length"_k]))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args114) mutable -> V {
                V v_ctx = args114[0];
                V sourceentry115 = v_rects;
                for(V entry115 : sourceentry115.each()){
                    verifyBudget();
                    V item116 = entry115;
                    V v_y = item116[0u];
                    V v_hh = item116[1u];
                    v_ctx.invoke(L"rect"_k, {(v_bb[L"x0"_k] - (v_sz * V(3))), v_y, (v_bb[L"w"_k] + (v_sz * V(6))), v_hh});
                }
                if(V(v_yU < v_bb[L"y1"_k])){
                    v_ctx.invoke(L"rect"_k, {(v_bb[L"x0"_k] - (v_sz * V(3))), v_yU, (v_bb[L"w"_k] + (v_sz * V(6))), ((v_bb[L"y1"_k] - v_yU) + V(1))});
                }
                return {};
            }));
            V v_G = V(7);
            V v_gh = ((v_yU - v_bb[L"y0"_k]) / v_G);
            V v_bands = list({});
            if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(V(v_yU > (v_bb[L"y0"_k] + V(0.5))))){
                for(V v_k = V(0); V(v_k < v_G); (v_k++)){
                    verifyBudget();
                    V v_y0 = (v_bb[L"y0"_k] + (v_k * v_gh));
                    V v_a = root[L"clamp"_k]({((v_ys - (v_y0 + (v_gh / V(2)))) / v_L)});
                    v_bands.invoke(L"push"_k, {list({v_y0, ((v_y0 + v_gh) + V(0.3)), (((((v_k & V(1)) ? (-V(1)) : V(1)) * v_sz) * (V(0.04) + ((V(1.1) * v_a) * v_a))) * (V(0.5) + (V(0.5) * root[L"r"_k]({v_seed, v_k, V(351)}))))})});
                }
            }
            if(v_bands[L"length"_k]){
                v_bands.invoke(L"push"_k, {list({v_yU, v_bb[L"y1"_k], V(0)})});
                (v_it.at(L"bands"_k) = v_bands);
            }
            if(([&](V t)->V{return bool(t) ? V(v_ys > (v_bb[L"y0"_k] - (v_sz * V(0.1)))) : t;})(V(v_ys < (v_bb[L"y1"_k] + (v_sz * V(0.1)))))){
                V v_acc = v_env[L"sc"_k][L"accent"_k];
                V v_lw = maximum({V(1.5), (v_sz * V(0.025))});
                V v_a0 = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.8), V(1), v_p})));
                v_chainPost({v_it, formula([=](Arguments args117) mutable -> V {
                    V v_env2 = args117[0];
                    v_env2.invoke(L"rect"_k, {(v_bb[L"x0"_k] - (v_sz * V(0.2))), (v_ys - (v_lw * V(3))), (v_bb[L"w"_k] + (v_sz * V(0.4))), (v_lw * V(6)), v_acc, (V(0.18) * v_a0), V(false)});
                    v_env2.invoke(L"rect"_k, {(v_bb[L"x0"_k] - (v_sz * V(0.2))), (v_ys - (v_lw / V(2))), (v_bb[L"w"_k] + (v_sz * V(0.4))), v_lw, v_acc, v_a0, V(false)});
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"stripesOut"_k) = record({
        {L"name"_k, L"ストライプ消去"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args118) mutable -> V {
            V v_env = args118[0];
            V v_it = args118[1];
            V v_p = args118[2];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, (v_sz * V(0.12))});
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_ang = ((v_cutBit({v_env, V(41)}) ? V(64) : V(116)) * v_DEG);
            V v_Ld = list({V(std::cos((v_ang).number())), V(std::sin((v_ang).number()))});
            V v_Ad = list({(-v_Ld[V(1)]), v_Ld[V(0)]});
            V v_cs = list({list({v_bb[L"x0"_k], v_bb[L"y0"_k]}), list({v_bb[L"x1"_k], v_bb[L"y0"_k]}), list({v_bb[L"x0"_k], v_bb[L"y1"_k]}), list({v_bb[L"x1"_k], v_bb[L"y1"_k]})});
            V v_as = v_cs.invoke(L"map"_k, {formula([&](Arguments args119) mutable -> V {
                V v_c = args119[0];
                return ((v_c[V(0)] * v_Ad[V(0)]) + (v_c[V(1)] * v_Ad[V(1)]));
            })});
            V v_ls = v_cs.invoke(L"map"_k, {formula([&](Arguments args120) mutable -> V {
                V v_c = args120[0];
                return ((v_c[V(0)] * v_Ld[V(0)]) + (v_c[V(1)] * v_Ld[V(1)]));
            })});
            V v_a0 = minimum(flatten({v_as}).items());
            V v_a1 = maximum(flatten({v_as}).items());
            V v_l0 = minimum(flatten({v_ls}).items());
            V v_l1 = maximum(flatten({v_ls}).items());
            V v_n = maximum({V(2), V(std::ceil((((v_a1 - v_a0) / maximum({V(6), (v_sz * V(0.38))}))).number()))});
            if(V(v_n > V(48))){
                (v_n = V(48));
            }
            V v_sw = ((v_a1 - v_a0) / v_n);
            V v_rem = list({});
            V v_caps = list({});
            V v_rev = v_cutBit({v_env, V(42)});
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_o = (V(v_n > V(1)) ? (v_k / (v_n - V(1))) : V(0));
                V v_st = ((v_rev ? (V(1) - v_o) : v_o) * V(0.42));
                V v_q = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_p - v_st) / V(0.58))})});
                if(V(v_q >= V(1))){
                    continue;
                }
                V v_fromStart = V((v_k & V(1)) == V(1));
                V v_la = (v_fromStart ? root[L"lerp"_k]({v_l0, v_l1, v_q}) : v_l0);
                V v_lb = (v_fromStart ? v_l1 : root[L"lerp"_k]({v_l1, v_l0, v_q}));
                v_rem.invoke(L"push"_k, {list({(v_a0 + (v_k * v_sw)), ((v_a0 + ((v_k + V(1)) * v_sw)) + V(0.6)), v_la, v_lb})});
                if(V(v_q > V(0))){
                    v_caps.invoke(L"push"_k, {list({(v_a0 + (v_k * v_sw)), (v_a0 + ((v_k + V(1)) * v_sw)), (v_fromStart ? v_la : v_lb), (v_fromStart ? V(1) : (-V(1))), (V(1) - root[L"smooth"_k]({V(0.8), V(1), v_q}))})});
                }
            }
            if(V(!v_rem[L"length"_k])){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_pt = formula([=](Arguments args121) mutable -> V {
                V v_a = args121[0];
                V v_l = args121[1];
                return list({((v_Ad[V(0)] * v_a) + (v_Ld[V(0)] * v_l)), ((v_Ad[V(1)] * v_a) + (v_Ld[V(1)] * v_l))});
            });
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args122) mutable -> V {
                V v_ctx = args122[0];
                V sourceentry123 = v_rem;
                for(V entry123 : sourceentry123.each()){
                    verifyBudget();
                    V item124 = entry123;
                    V v_aa = item124[0u];
                    V v_ab = item124[1u];
                    V v_la = item124[2u];
                    V v_lb = item124[3u];
                    V v_A2 = v_pt({v_aa, v_la});
                    V v_B2 = v_pt({v_ab, v_la});
                    V v_C2 = v_pt({v_ab, v_lb});
                    V v_D2 = v_pt({v_aa, v_lb});
                    v_ctx.invoke(L"moveTo"_k, {v_A2[V(0)], v_A2[V(1)]});
                    v_ctx.invoke(L"lineTo"_k, {v_B2[V(0)], v_B2[V(1)]});
                    v_ctx.invoke(L"lineTo"_k, {v_C2[V(0)], v_C2[V(1)]});
                    v_ctx.invoke(L"lineTo"_k, {v_D2[V(0)], v_D2[V(1)]});
                    v_ctx.invoke(L"closePath"_k);
                }
                return {};
            }));
            V v_th = maximum({V(2), (v_sz * V(0.045))});
            V v_al = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_tb = v_dBox({v_it, (v_sz * V(0.02))});
            if(v_caps[L"length"_k]){
                v_chainPost({v_it, formula([=](Arguments args125) mutable -> V {
                    V v_env2 = args125[0];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    V v_ctx = v_env2[L"ctx"_k];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {v_tb[L"x0"_k], v_tb[L"y0"_k], v_tb[L"w"_k], v_tb[L"h"_k]});
                    v_ctx.invoke(L"clip"_k);
                    V sourceentry126 = v_caps;
                    for(V entry126 : sourceentry126.each()){
                        verifyBudget();
                        V item127 = entry126;
                        V v_aa = item127[0u];
                        V v_ab = item127[1u];
                        V v_l = item127[2u];
                        V v_sg = item127[3u];
                        V v_ca = item127[4u];
                        v_env2.invoke(L"poly"_k, {list({v_pt({(v_aa + V(0.5)), (v_l - (v_sg * v_th))}), v_pt({(v_ab - V(0.5)), (v_l - (v_sg * v_th))}), v_pt({(v_ab - V(0.5)), v_l}), v_pt({(v_aa + V(0.5)), v_l})}), v_acc, (v_al * v_ca), V(false)});
                    }
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"halftoneOut"_k) = record({
        {L"name"_k, L"網点に消える"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"shrink"_v},
        {L"apply"_k, formula([=](Arguments args128) mutable -> V {
            V v_env = args128[0];
            V v_it = args128[1];
            V v_p = args128[2];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, (v_sz * V(0.1))});
            V v_w = (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
            V v_h = (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_c = maximum({V(3), (v_sz * V(0.15))});
            while(V((((v_w / v_c) + V(2)) * ((v_h / (v_c * V(0.866))) + V(2))) > V(220))){
                verifyBudget();
                (v_c *= V(1.1));
            }
            V v_rows = (V(std::ceil(((v_h / (v_c * V(0.866)))).number())) + V(1));
            V v_cols = (V(std::ceil(((v_w / v_c)).number())) + V(2));
            V v_R0 = (v_c * V(0.64));
            V v_rev = v_cutBit({v_env, V(51)});
            V v_dots = list({});
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                for(V v_q = V(0); V(v_q < v_cols); (v_q++)){
                    verifyBudget();
                    V v_cx = (v_bb[L"x0"_k] + (((v_q + ((v_r & V(1)) * V(0.5))) - V(0.5)) * v_c));
                    V v_cy = (v_bb[L"y0"_k] + ((v_r * v_c) * V(0.866)));
                    V v_pos = (v_vert ? ((((v_cy - v_bb[L"y0"_k]) / v_h) * V(0.8)) + (((v_cx - v_bb[L"x0"_k]) / v_w) * V(0.2))) : ((((v_cx - v_bb[L"x0"_k]) / v_w) * V(0.8)) + (((v_cy - v_bb[L"y0"_k]) / v_h) * V(0.2))));
                    if(v_rev){
                        (v_pos = (V(1) - v_pos));
                    }
                    V v_k = root[L"clamp"_k]({((v_p * V(1.55)) - (v_pos * V(0.55)))});
                    V v_rr = (v_R0 * (V(1) - v_E[L"inOutSine"_k]({v_k})));
                    if(V(v_rr > V(0.3))){
                        v_dots.invoke(L"push"_k, {v_cx, v_cy, v_rr});
                    }
                }
            }
            if(V(!v_dots[L"length"_k])){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args129) mutable -> V {
                V v_ctx = args129[0];
                for(V v_j = V(0); V(v_j < v_dots[L"length"_k]); (v_j += V(3))){
                    verifyBudget();
                    v_ctx.invoke(L"moveTo"_k, {(v_dots[v_j] + v_dots[(v_j + V(2))]), v_dots[(v_j + V(1))]});
                    v_ctx.invoke(L"arc"_k, {v_dots[v_j], v_dots[(v_j + V(1))], v_dots[(v_j + V(2))], V(0), v_TAU});
                }
                return {};
            }));
            (v_it.at(L"color"_k) = v_mixC({v_colOf({v_it}), v_env[L"sc"_k][L"accent"_k], (V(0.4) * root[L"smooth"_k]({V(0.05), V(0.5), v_p}))}));
            return {};
        })}
    }));
    (v_X.at(L"eraserOut"_k) = record({
        {L"name"_k, L"黒板消し"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args130) mutable -> V {
            V v_dur = args130[0];
            return root[L"clamp"_k]({(v_dur * V(0.42)), V(0.36), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args131) mutable -> V {
            V v_env = args131[0];
            V v_it = args131[1];
            V v_p = args131[2];
            V v_sz = v_it[L"size"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_single = v_isSingle({v_env, v_it});
            V v_W = v_env[L"W"_k];
            V v_H = v_env[L"H"_k];
            V v_bb = (v_single ? record({{L"x0"_k, (v_W * V(0.03))}, {L"x1"_k, (v_W * V(0.97))}, {L"y0"_k, (v_H * V(0.3))}, {L"y1"_k, (v_H * V(0.7))}}) : v_dBox({v_it, (v_sz * V(0.12))}));
            (v_bb.at(L"w"_k) = (v_bb[L"x1"_k] - v_bb[L"x0"_k]));
            (v_bb.at(L"h"_k) = (v_bb[L"y1"_k] - v_bb[L"y0"_k]));
            V v_U = (v_single ? (v_H * V(0.13)) : v_sz);
            V v_span = (v_vert ? v_bb[L"w"_k] : v_bb[L"h"_k]);
            V v_len = (v_vert ? v_bb[L"h"_k] : v_bb[L"w"_k]);
            V v_K = (v_single ? V(3) : root[L"clamp"_k]({round((v_span / (v_U * V(0.7)))), V(2), V(10)}));
            V v_lh = (v_span / v_K);
            V v_ew = (v_U * V(0.8));
            V v_leg = (v_len + v_ew);
            V v_pos = ((root[L"clamp"_k]({(v_p / V(0.9))}) * v_K) * v_leg);
            V v_lane = minimum({(v_K - V(1)), V(std::floor(((v_pos / v_leg)).number()))});
            V v_along = ((v_pos - (v_lane * v_leg)) - (v_ew / V(2)));
            V v_fwd = formula([=](Arguments args132) mutable -> V {
                V v_j = args132[0];
                return V((v_j & V(1)) == V(0));
            });
            V v_laneR = formula([=](Arguments args133) mutable -> V {
                V v_j = args133[0];
                V v_s0 = args133[1];
                V v_s1 = args133[2];
                V v_a0 = (v_vert ? (v_bb[L"x1"_k] - ((v_j + V(1)) * v_lh)) : (v_bb[L"y0"_k] + (v_j * v_lh)));
                V v_L0 = (v_vert ? v_bb[L"y0"_k] : v_bb[L"x0"_k]);
                V v_t0 = (v_fwd({v_j}) ? (v_L0 + v_s0) : ((v_L0 + v_len) - v_s1));
                V v_t1 = (v_fwd({v_j}) ? (v_L0 + v_s1) : ((v_L0 + v_len) - v_s0));
                return (v_vert ? list({v_a0, v_t0, v_lh, (v_t1 - v_t0)}) : list({v_t0, v_a0, (v_t1 - v_t0), v_lh}));
            });
            V v_cut = root[L"clamp"_k]({(v_along + (v_ew * V(0.3))), V(0), v_len});
            V v_keep = list({});
            V v_gone = list({});
            if(V((v_along + (v_ew * V(0.3))) < (v_len + V(0.5)))){
                v_keep.invoke(L"push"_k, {v_laneR({v_lane, v_cut, v_len})});
            }
            for(V v_j = (v_lane + V(1)); V(v_j < v_K); (v_j++)){
                verifyBudget();
                v_keep.invoke(L"push"_k, {v_laneR({v_j, V(0), v_len})});
            }
            for(V v_j = V(0); V(v_j < v_lane); (v_j++)){
                verifyBudget();
                v_gone.invoke(L"push"_k, {v_laneR({v_j, V(0), v_len})});
            }
            if(V(v_cut > V(0))){
                v_gone.invoke(L"push"_k, {v_laneR({v_lane, V(0), v_cut})});
            }
            if(([&](V t)->V{return bool(t) ? V(v_p > V(0.9)) : t;})(V(!v_keep[L"length"_k]))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            V v_pad = formula([=](Arguments args134) mutable -> V {
                V v_a = args134[0];
                V v_e2 = args134[1];
                V sourceentry135 = v_a;
                for(V entry135 : sourceentry135.each()){
                    verifyBudget();
                    V v_r = entry135;
                    v_e2.invoke(L"rect"_k, {v_r[V(0)], v_r[V(1)], (v_r[V(2)] + V(0.4)), (v_r[V(3)] + V(0.4))});
                }
                return {};
            });
            V v_a0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args136) mutable -> V {
                V v_ctx = args136[0];
                return v_pad({v_keep, v_ctx});
            }));
            V v_smear = ((v_a0 * V(0.26)) * (V(1) - root[L"smooth"_k]({V(0.35), V(0.95), v_p})));
            V v_eA = (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}));
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_felt = v_mixC({v_acc, v_env[L"sc"_k][L"bg"_k], V(0.45)});
            V v_drawEraser = ([&](V t)->V{return bool(t) ? t : V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) == V(0));})(V(!v_single));
            v_chainPost({v_it, formula([=](Arguments args137) mutable -> V {
                V v_env2 = args137[0];
                V v_it2 = args137[1];
                if(([&](V t)->V{return bool(t) ? V(v_env2[L"pass"_k] == L"main"_v) : t;})(([&](V t)->V{return bool(t) ? v_gone[L"length"_k] : t;})(V(v_smear > V(0.01))))){
                    V v_sm = v_copyOf({v_it2, record({
                        {L"alpha"_k, v_smear},
                        {L"blur"_k, minimum({(v_sz * V(0.1)), V(28)})},
                        {L"clipFn"_k, formula([=](Arguments args138) mutable -> V {
                            V v_ctx = args138[0];
                            return v_pad({v_gone, v_ctx});
                        })},
                        {L"gradient"_k, V(nullptr)},
                        {L"pattern"_k, V(nullptr)},
                        {L"shadow"_k, V(nullptr)},
                        {L"extrude"_k, V(nullptr)},
                        {L"color"_k, v_mixC({v_colOf({v_it2}), v_env2[L"sc"_k][L"bg"_k], V(0.25)})}
                    })});
                    if(v_vert){
                        (v_sm.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_sm[L"sy"_k]) * V(1.12)));
                    }else{
                        (v_sm.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_sm[L"sx"_k]) * V(1.1)));
                    }
                    root[L"drawFx"_k]({v_env2, v_sm});
                }
                if(([&](V t)->V{return bool(t) ? t : V(v_eA <= V(0.01));})(V(!v_drawEraser))){
                    return V{};
                }
                V v_c = root[L"clamp"_k]({v_along, ((-v_ew) / V(2)), (v_len + (v_ew / V(2)))});
                V v_r = v_laneR({v_lane, (v_c - (v_ew / V(2))), (v_c + (v_ew / V(2)))});
                V v_x = (v_r[V(0)] - (v_vert ? (v_lh * V(0.03)) : V(0)));
                V v_y = (v_r[V(1)] - (v_vert ? V(0) : (v_lh * V(0.03))));
                V v_w = (v_r[V(2)] + (v_vert ? (v_lh * V(0.06)) : V(0)));
                V v_h = (v_r[V(3)] + (v_vert ? V(0) : (v_lh * V(0.06))));
                v_env2.invoke(L"rrect"_k, {v_x, v_y, v_w, v_h, (minimum({v_w, v_h}) * V(0.18)), v_acc, v_eA, V(false)});
                V v_k = V(0.3);
                if(v_vert){
                    V v_fy = (v_fwd({v_lane}) ? v_y : (v_y + (v_h * (V(1) - v_k))));
                    v_env2.invoke(L"rrect"_k, {v_x, v_fy, v_w, (v_h * v_k), (minimum({v_w, v_h}) * V(0.12)), v_felt, v_eA, V(false)});
                }else{
                    V v_fx = (v_fwd({v_lane}) ? v_x : (v_x + (v_w * (V(1) - v_k))));
                    v_env2.invoke(L"rrect"_k, {v_fx, v_y, (v_w * v_k), v_h, (minimum({v_w, v_h}) * V(0.12)), v_felt, v_eA, V(false)});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"vacuumOut"_k) = record({
        {L"name"_k, L"一点に吸われる"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"shrink"_v},
        {L"apply"_k, formula([=](Arguments args139) mutable -> V {
            V v_env = args139[0];
            V v_it = args139[1];
            V v_p = args139[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_sz = v_it[L"size"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_rev = v_cutBit({v_env, V(61)});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_single = v_isSingle({v_env, v_it});
            V v_dot = formula([=](Arguments args140) mutable -> V {
                V v_T = args140[0];
                V v_fr = args140[1];
                V v_drawIt = args140[2];
                if(V(!v_drawIt)){
                    return V{};
                }
                V v_pulse = (V(1) + ((V(0.25) * V(std::sin(((v_p * V(40))).number()))) * (V(1) - v_p)));
                V v_R = (((v_sz * (V(0.05) + (V(0.09) * v_fr))) * v_pulse) * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p})));
                V v_ring = root[L"clamp"_k]({((v_p - V(0.86)) / V(0.14))});
                v_chainPost({v_it, formula([=](Arguments args141) mutable -> V {
                    V v_env2 = args141[0];
                    if(V(v_R > V(0.3))){
                        v_env2.invoke(L"circle"_k, {v_T[V(0)], v_T[V(1)], v_R, v_acc, V(nullptr), V(0), V(1), V(true)});
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_ring < V(1)) : t;})(V(v_ring > V(0)))){
                        v_env2.invoke(L"circle"_k, {v_T[V(0)], v_T[V(1)], (v_sz * (V(0.15) + (V(0.5) * v_E[L"outCubic"_k]({v_ring})))), V(nullptr), v_acc, maximum({V(1), ((v_sz * V(0.03)) * (V(1) - v_ring))}), (V(1) - v_ring), V(false)});
                    }
                    return {};
                })});
                return {};
            });
            if(v_single){
                V v_T = list({(v_rev ? (v_env[L"W"_k] * V(0.08)) : (v_env[L"W"_k] * V(0.92))), (v_env[L"H"_k] / V(2))});
                V v_d0 = V(std::hypot(((v_T[V(0)] - v_it[L"x"_k])).number(), ((v_T[V(1)] - v_it[L"y"_k])).number()));
                V v_dm = (v_env[L"W"_k] * V(0.85));
                V v_q = v_win({v_p, root[L"clamp"_k]({(v_d0 / v_dm)}), V(0.6)});
                if(V(v_q >= V(1))){
                    (v_it.at(L"alpha"_k) = V(0));
                }else{
                    if(V(v_q > V(0))){
                        V v_e = v_E[L"inCubic"_k]({v_q});
                        V v_bend = (((root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])), V(62)}) - V(0.5)) * v_d0) * V(0.5));
                        V v_nx = ((-(v_T[V(1)] - v_it[L"y"_k])) / maximum({V(1), v_d0}));
                        V v_ny = ((v_T[V(0)] - v_it[L"x"_k]) / maximum({V(1), v_d0}));
                        V v_bx = ((v_it[L"x"_k] + ((v_T[V(0)] - v_it[L"x"_k]) * v_e)) + ((v_nx * v_bend) * V(std::sin(((V(3.141592653589793) * v_e)).number()))));
                        V v_by = ((v_it[L"y"_k] + ((v_T[V(1)] - v_it[L"y"_k]) * v_e)) + ((v_ny * v_bend) * V(std::sin(((V(3.141592653589793) * v_e)).number()))));
                        (v_it.at(L"x"_k) = v_bx);
                        (v_it.at(L"y"_k) = v_by);
                        (v_it.at(L"size"_k) *= (V(1) - (V(0.85) * v_e)));
                        (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * (V(1) + ((V(1.3) * v_q) * v_q))));
                        (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * (V(1) - ((V(0.4) * v_q) * v_q))));
                        (v_it.at(L"_m"_k) = V(nullptr));
                    }
                }
                v_dot({v_T, root[L"clamp"_k]({(v_p * V(1.2))}), V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) == V(0))});
                return V{};
            }
            V v_b = v_lBox({v_it});
            V v_lay = v_layOf({v_it});
            V v_Tl = (v_vert ? list({v_b[L"cx"_k], (v_rev ? (v_b[L"y0"_k] - (v_sz * V(0.8))) : (v_b[L"y1"_k] + (v_sz * V(0.8))))}) : list({(v_rev ? (v_b[L"x0"_k] - (v_sz * V(0.8))) : (v_b[L"x1"_k] + (v_sz * V(0.8)))), v_b[L"cy"_k]}));
            V v_dm = V(1);
            V sourceentry142 = v_lay;
            for(V entry142 : sourceentry142.each()){
                verifyBudget();
                V v_g = entry142;
                (v_dm = maximum({v_dm, V(std::hypot(((v_Tl[V(0)] - v_gCX({v_g, v_it}))).number(), ((v_Tl[V(1)] - v_gCY({v_g, v_it}))).number()))}));
            }
            V v_alongX = V(!v_vert);
            v_addC({v_it, formula([=](Arguments args143) mutable -> V {
                V v_i = args143[0];
                V v_g = args143[1];
                V v_gx = v_gCX({v_g, v_it});
                V v_gy = v_gCY({v_g, v_it});
                V v_vx = (v_Tl[V(0)] - v_gx);
                V v_vy = (v_Tl[V(1)] - v_gy);
                V v_dd = V(std::hypot((v_vx).number(), (v_vy).number()));
                V v_q = v_win({v_p, root[L"clamp"_k]({((v_dd - (v_sz * V(0.8))) / maximum({V(1), (v_dm - (v_sz * V(0.8)))}))}), V(0.5)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(0.94))){
                    return v_HIDE;
                }
                V v_e = minimum({V(1), v_E[L"inQuad"_k]({(v_q / V(0.94))})});
                V v_bend = (((root[L"rs"_k]({v_seed, v_i, V(63)}) * v_dd) * V(0.1)) * V(std::sin(((V(3.141592653589793) * v_e)).number())));
                V v_nx = ((-v_vy) / maximum({V(1), v_dd}));
                V v_ny = (v_vx / maximum({V(1), v_dd}));
                V v_st = minimum({V(1.8), ((V(3) * v_q) * v_q)});
                V v_along = V(v_alongX != V(!V(!v_g[L"r90"_k])));
                return record({{L"dx"_k, ((v_vx * v_e) + (v_nx * v_bend))}, {L"dy"_k, ((v_vy * v_e) + (v_ny * v_bend))}, {L"s"_k, (V(1) - (V(0.8) * v_e))}, {L"sx"_k, (v_along ? (V(1) + v_st) : (V(1) - ((V(0.3) * v_st) / V(1.8))))}, {L"sy"_k, (v_along ? (V(1) - ((V(0.3) * v_st) / V(1.8))) : (V(1) + v_st))}});
            })});
            V v_fr = V(0);
            V sourceentry144 = v_lay;
            for(V entry144 : sourceentry144.each()){
                verifyBudget();
                V v_g = entry144;
                V v_dd = V(std::hypot(((v_Tl[V(0)] - v_gCX({v_g, v_it}))).number(), ((v_Tl[V(1)] - v_gCY({v_g, v_it}))).number()));
                if(V(v_win({v_p, root[L"clamp"_k]({((v_dd - (v_sz * V(0.8))) / maximum({V(1), (v_dm - (v_sz * V(0.8)))}))}), V(0.5)}) >= V(0.94))){
                    (v_fr++);
                }
            }
            v_dot({v_toD({v_it, v_Tl[V(0)], v_Tl[V(1)]}), (v_fr / maximum({V(1), v_lay[L"N"_k]})), V(true)});
            return {};
        })}
    }));
    (v_X.at(L"sandOut"_k) = record({
        {L"name"_k, L"砂になって飛ぶ"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drift"_v},
        {L"outDur"_k, formula([=](Arguments args145) mutable -> V {
            V v_dur = args145[0];
            return root[L"clamp"_k]({(v_dur * V(0.44)), V(0.36), V(0.9)});
        })},
        {L"minDur"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args146) mutable -> V {
            V v_env = args146[0];
            V v_it = args146[1];
            V v_p = args146[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_W = v_env[L"W"_k];
            V v_dir = (v_cutBit({v_env, V(71)}) ? V(1) : (-V(1)));
            V item147 = v_dirI({v_it, v_dir, V(0)});
            V v_wx = item147[0u];
            V v_wy = item147[1u];
            V item148 = v_dirI({v_it, V(0), (-V(1))});
            V v_ux = item148[0u];
            V v_uy = item148[1u];
            V v_sdir = (V(std::atan2((v_wy).number(), (v_wx).number())) / v_DEG);
            V v_b = v_lBox({v_it});
            V v_single = v_isSingle({v_env, v_it});
            V v_og = v_orderOf({v_env, v_it})({V(0), V(1)});
            V v_posOf = formula([=](Arguments args149) mutable -> V {
                V v_ox = args149[0];
                V v_oy = args149[1];
                V v_pos = (v_vert ? ((v_oy - v_b[L"y0"_k]) / maximum({V(1), v_b[L"h"_k]})) : ((v_ox - v_b[L"x0"_k]) / maximum({V(1), v_b[L"w"_k]})));
                if(([&](V t)->V{return bool(t) ? V(v_dir > V(0)) : t;})(V(!v_vert))){
                    (v_pos = (V(1) - v_pos));
                }
                if(v_single){
                    (v_pos = ((V(0.8) * (V(v_dir > V(0)) ? (V(1) - v_og) : v_og)) + (V(0.2) * v_pos)));
                }
                return root[L"clamp"_k]({v_pos});
            });
            V v_D = ((v_sz * V(3)) + (v_W * V(0.18)));
            V v_move = formula([=](Arguments args150) mutable -> V {
                V v_x = args150[0];
                V v_k1 = args150[1];
                V v_k2 = args150[2];
                V v_along = ((v_D * v_x) * v_x);
                V v_lift = (((v_sz * V(0.55)) * v_x) + (((V(std::sin((((v_x * V(5)) + (v_k1 * V(6)))).number())) * v_sz) * V(0.07)) * v_x));
                return list({((v_wx * v_along) + (v_ux * v_lift)), ((v_wy * v_along) + (v_uy * v_lift)), v_k2});
            });
            if(([&](V t)->V{return bool(t) ? t : v_it[L"pattern"_k];})(([&](V t)->V{return bool(t) ? t : V((v_it[L"dash"_k]).present());})(([&](V t)->V{return bool(t) ? t : V(v_it[L"fill"_k] == V(false));})(v_it[L"gradient"_k])))){
                v_addC({v_it, formula([=](Arguments args151) mutable -> V {
                    V v_i = args151[0];
                    V v_g = args151[1];
                    V v_x = ((v_p - (v_posOf({v_gCX({v_g, v_it}), v_gCY({v_g, v_it})}) * V(0.5))) / V(0.5));
                    if(V(v_x <= V(0))){
                        return V(nullptr);
                    }
                    if(V(v_x >= V(1))){
                        return v_HIDE;
                    }
                    V item152 = v_move({v_x, root[L"r"_k]({v_seed, v_i, V(82)}), V(0)});
                    V v_dx = item152[0u];
                    V v_dy = item152[1u];
                    return record({{L"dx"_k, v_dx}, {L"dy"_k, v_dy}, {L"a"_k, (V(1) - v_x)}, {L"s"_k, (V(1) - (V(0.4) * v_x))}, {L"sx"_k, (V(1) + v_x)}, {L"blur"_k, (V(v_env[L"pass"_k] == L"main"_v) ? ((v_sz * V(0.05)) * v_x) : V(0))}});
                })});
                return V{};
            }
            (v_it.at(L"shatter"_k) = V(true));
            v_it[L"pieceFns"_k].invoke(L"push"_k, {formula([=](Arguments args153) mutable -> V {
                V v_ci = args153[0];
                V v_pj = args153[1];
                V v_pc = args153[2];
                V v_ox = args153[3];
                V v_oy = args153[4];
                V v_t0 = ((v_posOf({v_ox, v_oy}) * V(0.5)) + (root[L"r"_k]({v_seed, v_ci, v_pj, V(81)}) * V(0.18)));
                V v_x = ((v_p - v_t0) / V(0.32));
                if(V(v_x <= V(0))){
                    return root[L"PID"_k];
                }
                if(V(v_x >= V(1))){
                    return V(nullptr);
                }
                V item154 = v_move({v_x, root[L"r"_k]({v_seed, v_ci, v_pj, V(82)}), V(0)});
                V v_dx = item154[0u];
                V v_dy = item154[1u];
                return root[L"PT"_k]({v_dx, v_dy, ((root[L"rs"_k]({v_seed, v_ci, v_pj, V(83)}) * V(140)) * v_x), (V(1) - (V(0.55) * v_x)), (V(1) + (V(2.4) * v_x)), v_sdir, (V(1) - (v_x * v_x))});
            })});
            return {};
        })}
    }));
    (v_X.at(L"shredOut"_k) = record({
        {L"name"_k, L"シュレッダー"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args155) mutable -> V {
            V v_dur = args155[0];
            return root[L"clamp"_k]({(v_dur * V(0.44)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args156) mutable -> V {
            V v_env = args156[0];
            V v_it = args156[1];
            V v_p = args156[2];
            V v_sz = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_single = v_isSingle({v_env, v_it});
            V v_H = v_env[L"H"_k];
            V v_bb = v_dBox({v_it, (v_sz * V(0.06))});
            V v_ySlot = (v_single ? maximum({(v_bb[L"y1"_k] + (v_sz * V(0.1))), (v_H * V(0.66))}) : (v_bb[L"y1"_k] + (v_sz * V(0.12))));
            V v_travel = ((v_ySlot - v_bb[L"y0"_k]) + (v_sz * V(0.1)));
            V v_f = root[L"clamp"_k]({((v_p - V(0.08)) / V(0.72))});
            V v_D = (v_travel * (((V(0.2) * v_f) * v_f) + (V(0.8) * v_f)));
            V v_v = root[L"clamp"_k]({((v_p - V(0.72)) / V(0.28))});
            V v_drop = (((v_H * V(0.9)) * v_v) * v_v);
            (v_it.at(L"y"_k) += v_D);
            (v_it.at(L"clipY"_k) = list({(-V(100000)), v_ySlot}));
            V v_n = root[L"clamp"_k]({round((v_bb[L"w"_k] / (v_sz * V(0.2)))), V(5), V(20)});
            V v_sw = (v_bb[L"w"_k] / v_n);
            V v_below = maximum({V(0), ((v_bb[L"y1"_k] + v_D) - v_ySlot)});
            V v_curl = root[L"clamp"_k]({(v_below / (v_sz * V(1.5)))});
            V v_ink = ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"fg"_k];})(v_env[L"sc"_k][L"ink"_k]);
            V v_lw = maximum({V(2), (v_sz * V(0.05))});
            V v_barA = (root[L"smooth"_k]({V(0), V(0.1), v_p}) * (V(1) - root[L"smooth"_k]({V(0.82), V(0.98), v_p})));
            V v_a0 = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.8), V(0.97), v_p})));
            v_chainPost({v_it, formula([=](Arguments args157) mutable -> V {
                V v_env2 = args157[0];
                V v_it2 = args157[1];
                V v_ctx = v_env2[L"ctx"_k];
                if(([&](V t)->V{return bool(t) ? V(v_env2[L"pass"_k] == L"main"_v) : t;})(V(v_below > V(0.5)))){
                    for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                        verifyBudget();
                        V v_xs0 = (v_bb[L"x0"_k] + (v_k * v_sw));
                        V v_xs1 = (v_xs0 + (v_sw * V(0.74)));
                        V v_xc = ((v_xs0 + v_xs1) / V(2));
                        V v_ang = ((((((v_k - ((v_n - V(1)) / V(2))) / maximum({V(1), v_n})) * V(0.5)) + (root[L"rs"_k]({v_seed, v_k, V(131)}) * V(0.12))) * v_curl) + ((V(std::sin((((v_p * V(9)) + v_k)).number())) * V(0.03)) * v_curl));
                        V v_lx0 = ((v_xs0 - v_it2[L"x"_k]) - (v_sz * V(0.6)));
                        V v_lx1 = ((v_xs1 - v_it2[L"x"_k]) + (v_sz * V(0.6)));
                        V v_cf = v_merged({list({([&](V t)->V{return bool(t) ? t : formula([=](Arguments ) mutable -> V {
                            return V(nullptr);
                        });})(v_it2[L"charFn"_k]), formula([=](Arguments args159) mutable -> V {
                            V v_i = args159[0];
                            V v_g = args159[1];
                            V v_gx = v_gCX({v_g, v_it2});
                            return (([&](V t)->V{return bool(t) ? t : V((v_gx - ((v_g[L"w"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it2[L"sx"_k])) / V(2))) > v_lx1);})(V((v_gx + ((v_g[L"w"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it2[L"sx"_k])) / V(2))) < v_lx0)) ? v_HIDE : V(nullptr));
                        })})});
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"translate"_k, {v_xc, v_ySlot});
                        v_ctx.invoke(L"rotate"_k, {v_ang});
                        v_ctx.invoke(L"translate"_k, {(-v_xc), ((-v_ySlot) + (v_drop * (V(0.7) + (V(0.6) * root[L"r"_k]({v_seed, v_k, V(132)})))))});
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"rect"_k, {v_xs0, v_ySlot, (v_xs1 - v_xs0), (v_H * V(3))});
                        v_ctx.invoke(L"clip"_k);
                        root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, record({{L"charFn"_k, v_cf}, {L"alpha"_k, v_a0}})})});
                        v_ctx.invoke(L"restore"_k);
                    }
                }
                if(V(v_barA > V(0.01))){
                    V v_w = ((v_bb[L"w"_k] + (v_sz * V(0.5))) * v_E[L"outCubic"_k]({root[L"smooth"_k]({V(0), V(0.12), v_p})}));
                    v_env2.invoke(L"rect"_k, {(v_bb[L"cx"_k] - (v_w / V(2))), (v_ySlot - (v_lw / V(2))), v_w, v_lw, v_ink, v_barA, V(false)});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"dominoOut"_k) = record({
        {L"name"_k, L"ドミノ倒し"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args160) mutable -> V {
            V v_dur = args160[0];
            V v_n = args160[1];
            return root[L"clamp"_k]({(v_dur * V(0.42)), V(0.36), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args161) mutable -> V {
            V v_env = args161[0];
            V v_it = args161[1];
            V v_p = args161[2];
            V v_ord0 = v_orderOf({v_env, v_it});
            V v_rev = v_cutBit({v_env, V(91)});
            V v_sgn = (v_rev ? (-V(1)) : V(1));
            V v_sx0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_sz = v_it[L"size"_k];
            V v_ord = formula([=](Arguments args162) mutable -> V {
                V v_i = args162[0];
                V v_n = args162[1];
                return (v_rev ? (V(1) - v_ord0({v_i, v_n})) : v_ord0({v_i, v_n}));
            });
            V v_fade = (V(1) - root[L"smooth"_k]({V(0.74), V(0.98), v_p}));
            V v_sink = ((v_sz * V(0.9)) * v_E[L"inQuad"_k]({root[L"clamp"_k]({((v_p - V(0.7)) / V(0.3))})}));
            V item163 = v_downI({v_it});
            V v_dnx = item163[0u];
            V v_dny = item163[1u];
            v_addC({v_it, formula([=](Arguments args164) mutable -> V {
                V v_i = args164[0];
                V v_g = args164[1];
                V v_n = args164[2];
                V v_q = v_win({v_p, v_ord({v_i, v_n}), V(0.55)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                V v_tf = V(0.62);
                V v_th;
                if(V(v_q < v_tf)){
                    (v_th = (V(90) * v_E[L"inCubic"_k]({(v_q / v_tf)})));
                }else{
                    V v_u = ((v_q - v_tf) / (V(1) - v_tf));
                    (v_th = (V(90) - ((V(10) * V(std::sin(((V(3.141592653589793) * minimum({V(1), (v_u * V(1.6))}))).number()))) * (V(1) - v_u))));
                }
                V v_px = (((v_sgn * v_g[L"w"_k]) * v_sx0) / V(2));
                V v_py = ((v_sz * v_sy0) * V(0.5));
                V item165 = v_rot2({(-v_px), (-v_py), ((v_sgn * v_th) * v_DEG)});
                V v_rx = item165[0u];
                V v_ry = item165[1u];
                return record({{L"dx"_k, ((v_px + v_rx) + (v_dnx * v_sink))}, {L"dy"_k, ((v_py + v_ry) + (v_dny * v_sink))}, {L"rot"_k, (v_sgn * v_th)}, {L"a"_k, v_fade}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"hingeOut"_k) = record({
        {L"name"_k, L"片留めが外れる"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args166) mutable -> V {
            V v_dur = args166[0];
            return root[L"clamp"_k]({(v_dur * V(0.46)), V(0.42), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args167) mutable -> V {
            V v_env = args167[0];
            V v_it = args167[1];
            V v_p = args167[2];
            V v_single = v_isSingle({v_env, v_it});
            V v_q = (v_single ? v_win({v_p, root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])), V(101)}), V(0.3)}) : v_p);
            if(V(v_q <= V(0))){
                return V{};
            }
            V v_sz = v_it[L"size"_k];
            V v_b = v_lBox({v_it, (v_sz * V(0.02))});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_left = V(!v_cutBit({v_env, V(102)}));
            V v_H = v_env[L"H"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_sg = (v_left ? V(1) : (-V(1)));
            V v_ax = ((v_left ? v_b[L"x0"_k] : v_b[L"x1"_k]) + (v_sg * minimum({(v_sz * V(0.14)), (v_b[L"w"_k] * V(0.2))})));
            V v_ay = (v_b[L"y0"_k] + minimum({(v_sz * V(0.12)), (v_b[L"h"_k] * V(0.2))}));
            V v_reach = maximum({V(1), (v_b[L"w"_k] - (v_sz * V(0.14)))});
            V v_hang = (v_vert ? V(24) : minimum({V(58), maximum({V(14), (V(std::asin((root[L"clamp"_k]({((v_H * V(0.3)) / v_reach), V(0), V(1)})).number())) / v_DEG)})}));
            V v_t1 = V(0.64);
            V v_u = root[L"clamp"_k]({(v_q / v_t1)});
            V v_v = root[L"clamp"_k]({((v_q - v_t1) / (V(1) - v_t1))});
            V v_th = ((v_hang * (V(1) - (V(std::exp((((-v_u) * V(4.5))).number())) * V(std::cos(((v_u * V(12))).number()))))) + ((V(30) * v_v) * v_v));
            V v_pin0 = v_toD({v_it, v_ax, v_ay});
            V v_bx = (v_left ? (v_b[L"x1"_k] - (v_sz * V(0.14))) : (v_b[L"x0"_k] + (v_sz * V(0.14))));
            V v_pin1 = v_toD({v_it, v_bx, v_ay});
            v_rotateAbout({v_it, (v_sg * v_th), v_ax, v_ay});
            (v_it.at(L"y"_k) += (((v_H * V(1.25)) * v_v) * v_v));
            (v_it.at(L"x"_k) += (((v_sg * v_sz) * V(0.4)) * v_v));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_q}))));
            V v_r = maximum({V(2), (v_sz * V(0.045))});
            V v_pa = (V(1) - root[L"smooth"_k]({V(0.05), V(0.25), v_v}));
            V v_fl = root[L"clamp"_k]({(v_q / V(0.16))});
            v_chainPost({v_it, formula([=](Arguments args168) mutable -> V {
                V v_env2 = args168[0];
                if(V(v_pa > V(0.01))){
                    v_env2.invoke(L"circle"_k, {v_pin0[V(0)], v_pin0[V(1)], v_r, v_acc, V(nullptr), V(0), v_pa, V(false)});
                }
                if(V(v_fl < V(1))){
                    v_env2.invoke(L"circle"_k, {(v_pin1[V(0)] + (((v_sg * v_sz) * V(0.5)) * v_fl)), ((v_pin1[V(1)] - ((v_sz * V(0.6)) * v_fl)) + (((v_sz * V(1.6)) * v_fl) * v_fl)), v_r, v_acc, V(nullptr), V(0), (V(1) - v_fl), V(false)});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"rocketOff"_k) = record({
        {L"name"_k, L"打ち上げ"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args169) mutable -> V {
            V v_dur = args169[0];
            return root[L"clamp"_k]({(v_dur * V(0.44)), V(0.36), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args170) mutable -> V {
            V v_env = args170[0];
            V v_it = args170[1];
            V v_p = args170[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_sub = v_env[L"sc"_k][L"sub"_k];
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_lay = v_layOf({v_it});
            V item171 = v_downI({v_it});
            V v_dnx = item171[0u];
            V v_dny = item171[1u];
            V v_bb = v_dBox({v_it, V(0)});
            V v_D = (v_bb[L"y1"_k] + (v_sz * V(1.6)));
            V v_step = v_env[L"step"_k];
            V v_Q = formula([=](Arguments args172) mutable -> V {
                V v_i = args172[0];
                return v_win({v_p, (root[L"r"_k]({v_seed, v_i, V(111)}) * V(0.85)), V(0.55)});
            });
            V v_lift = formula([=](Arguments args173) mutable -> V {
                V v_u = args173[0];
                return (v_D * V(std::pow((v_u).number(), (V(2.3)).number())));
            });
            v_addC({v_it, formula([=](Arguments args174) mutable -> V {
                V v_i = args174[0];
                V v_g = args174[1];
                V v_q = v_Q({v_i});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_hh = ((v_g[L"h"_k] * v_sy0) / V(2));
                V v_r90 = V(!V(!v_g[L"r90"_k]));
                if(V(v_q < V(0.3))){
                    V v_u = (v_q / V(0.3));
                    V v_sq = V(std::sin((((v_u * V(3.141592653589793)) / V(2))).number()));
                    V v_k = (V(1) - (V(0.22) * v_sq));
                    V v_w = (V(1) + (V(0.12) * v_sq));
                    V v_sh = (((root[L"rs"_k]({v_seed, v_i, v_step, V(112)}) * v_sz) * V(0.02)) * v_u);
                    return record({{L"dx"_k, (((v_dnx * (V(1) - v_k)) * v_hh) + v_sh)}, {L"dy"_k, ((v_dny * (V(1) - v_k)) * v_hh)}, {L"sx"_k, (v_r90 ? v_k : v_w)}, {L"sy"_k, (v_r90 ? v_w : v_k)}});
                }
                V v_u = ((v_q - V(0.3)) / V(0.7));
                V v_L = v_lift({v_u});
                V v_st = (V(1) + minimum({V(0.8), ((V(3) * v_u) * v_u)}));
                return record({{L"dx"_k, ((-v_dnx) * v_L)}, {L"dy"_k, ((-v_dny) * v_L)}, {L"sx"_k, (v_r90 ? v_st : (V(1) - (V(0.12) * (v_st - V(1)))))}, {L"sy"_k, (v_r90 ? (V(1) - (V(0.12) * (v_st - V(1)))) : v_st)}});
            })});
            v_chainPost({v_it, formula([=](Arguments args175) mutable -> V {
                V v_env2 = args175[0];
                V v_it2 = args175[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V sourceentry177 = v_lay;
                    for(V entry177 : sourceentry177.each()){
                        verifyBudget();
                        V v_g = entry177;
                        if(v_isSp({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_Q({v_g[L"i"_k]});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q < V(0.3)))){
                            continue;
                        }
                        V v_u = ((v_q - V(0.3)) / V(0.7));
                        V v_L = v_lift({v_u});
                        V v_hh = ((v_g[L"h"_k] * v_sy0) / V(2));
                        V v_gx = v_gCX({v_g, v_it2});
                        V v_gy = v_gCY({v_g, v_it2});
                        V v_bx = ((v_gx - (v_dnx * v_L)) + (v_dnx * v_hh));
                        V v_by = ((v_gy - (v_dny * v_L)) + (v_dny * v_hh));
                        V v_tl = minimum({v_L, (v_sz * V(2.6))});
                        V v_a = (V(1) - (v_u * V(0.8)));
                        v_env2.invoke(L"line"_k, {list({list({v_bx, v_by}), list({(v_bx + (v_dnx * v_tl)), (v_by + (v_dny * v_tl))})}), v_acc, maximum({V(1.5), ((v_sz * V(0.2)) * (V(1) - (v_u * V(0.5))))}), (V(0.28) * v_a), V(false)});
                        v_env2.invoke(L"line"_k, {list({list({v_bx, v_by}), list({(v_bx + ((v_dnx * v_tl) * V(0.75))), (v_by + ((v_dny * v_tl) * V(0.75)))})}), v_acc, maximum({V(1), (v_sz * V(0.08))}), (V(0.95) * v_a), V(false)});
                        v_env2.invoke(L"poly"_k, {list({list({(v_bx - ((v_dny * v_sz) * V(0.1))), (v_by + ((v_dnx * v_sz) * V(0.1)))}), list({(v_bx + ((v_dny * v_sz) * V(0.1))), (v_by - ((v_dnx * v_sz) * V(0.1)))}), list({(v_bx + ((v_dnx * v_sz) * V(0.45))), (v_by + ((v_dny * v_sz) * V(0.45)))})}), v_acc, v_a, V(false)});
                        V v_ox = (v_gx + (v_dnx * v_hh));
                        V v_oy = (v_gy + (v_dny * v_hh));
                        for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                            verifyBudget();
                            v_env2.invoke(L"circle"_k, {(v_ox + ((((v_k - V(1)) * v_sz) * V(0.25)) * (V(0.4) + v_u))), (v_oy - (v_sz * V(0.05))), ((v_sz * (V(0.08) + (V(0.22) * v_u))) * (V(1) - (V(std::abs(((v_k - V(1))).number())) * V(0.3)))), v_sub, V(nullptr), V(0), (V(0.35) * (V(1) - v_u)), V(false)});
                        }
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    }));
    bindFormula(v_hops, [=](Arguments args178) mutable -> V {
        V v_q = args178[0];
        V v_R = V(0.64);
        V v_NH = V(4);
        V v_S = V(0);
        for(V v_j = V(0); V(v_j < v_NH); (v_j++)){
            verifyBudget();
            (v_S += V(std::pow((v_R).number(), (v_j).number())));
        }
        V v_t = (v_q * v_S);
        for(V v_j = V(0); V(v_j < v_NH); (v_j++)){
            verifyBudget();
            V v_d = V(std::pow((v_R).number(), (v_j).number()));
            if(([&](V t)->V{return bool(t) ? t : V(v_j == (v_NH - V(1)));})(V(v_t <= v_d))){
                V v_u = root[L"clamp"_k]({(v_t / v_d)});
                V v_hk = (v_d * v_d);
                return record({{L"h"_k, (((v_hk * V(4)) * v_u) * (V(1) - v_u))}, {L"land"_k, (maximum({V(0), (V(1) - (minimum({v_u, (V(1) - v_u)}) / V(0.09)))}) * V(std::sqrt((v_hk).number())))}});
            }
            (v_t -= v_d);
        }
        return record({{L"h"_k, V(0)}, {L"land"_k, V(0)}});
    });
    (v_X.at(L"bounceOff"_k) = record({
        {L"name"_k, L"弾んで去る"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"scatter"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args179) mutable -> V {
            V v_dur = args179[0];
            return root[L"clamp"_k]({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args180) mutable -> V {
            V v_env = args180[0];
            V v_it = args180[1];
            V v_p = args180[2];
            V v_dir = (v_cutBit({v_env, V(121)}) ? V(1) : (-V(1)));
            V v_sz = v_it[L"size"_k];
            V v_ord = v_orderOf({v_env, v_it});
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V item181 = v_rightI({v_it});
            V v_rx = item181[0u];
            V v_ry = item181[1u];
            V item182 = v_downI({v_it});
            V v_dnx = item182[0u];
            V v_dny = item182[1u];
            v_addC({v_it, formula([=](Arguments args183) mutable -> V {
                V v_i = args183[0];
                V v_g = args183[1];
                V v_n = args183[2];
                V v_o = (V(v_dir > V(0)) ? (V(1) - v_ord({v_i, v_n})) : v_ord({v_i, v_n}));
                V v_q = v_win({v_p, v_o, V(0.42)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V item184 = v_toD({v_it, v_gCX({v_g, v_it}), v_gCY({v_g, v_it})});
                V v_gxD = item184[0u];
                V v_dist = (V(v_dir > V(0)) ? ((v_env[L"W"_k] - v_gxD) + (v_sz * V(1.2))) : (v_gxD + (v_sz * V(1.2))));
                V v_along = (v_dist * V(std::pow((v_q).number(), (V(1.25)).number())));
                V v_hp = v_hops({v_q});
                V v_h = ((v_hp[L"h"_k] * v_sz) * V(1.4));
                V v_sq = (V(0.3) * v_hp[L"land"_k]);
                V v_hh = ((v_g[L"h"_k] * v_sy0) / V(2));
                V v_r90 = V(!V(!v_g[L"r90"_k]));
                V v_k = (V(1) - v_sq);
                V v_w = (V(1) + (v_sq * V(0.7)));
                return record({{L"dx"_k, ((((v_rx * v_dir) * v_along) - (v_dnx * v_h)) + ((v_dnx * (V(1) - v_k)) * v_hh))}, {L"dy"_k, ((((v_ry * v_dir) * v_along) - (v_dny * v_h)) + ((v_dny * (V(1) - v_k)) * v_hh))}, {L"rot"_k, ((v_dir * V(14)) * V(std::sin(((V(3.141592653589793) * minimum({V(1), (v_hp[L"h"_k] * V(4))}))).number())))}, {L"sx"_k, (v_r90 ? v_k : v_w)}, {L"sy"_k, (v_r90 ? v_w : v_k)}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"balloonOff"_k) = record({
        {L"name"_k, L"風船で飛ぶ"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(0.9)},
        {L"outDur"_k, formula([=](Arguments args185) mutable -> V {
            V v_dur = args185[0];
            return root[L"clamp"_k]({(v_dur * V(0.48)), V(0.42), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args186) mutable -> V {
            V v_env = args186[0];
            V v_it = args186[1];
            V v_p = args186[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_sub = v_env[L"sc"_k][L"sub"_k];
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_lay = v_layOf({v_it});
            V v_bb = v_dBox({v_it, V(0)});
            V v_D = (v_bb[L"y1"_k] + (v_sz * V(1.8)));
            V v_Q = formula([=](Arguments args187) mutable -> V {
                V v_i = args187[0];
                return v_win({v_p, root[L"r"_k]({v_seed, v_i, V(141)}), V(0.45)});
            });
            V v_st = formula([=](Arguments args188) mutable -> V {
                V v_i = args188[0];
                V v_q = args188[1];
                V v_L = (v_D * V(std::pow((v_q).number(), (V(1.7)).number())));
                V v_ph = (root[L"r"_k]({v_seed, v_i, V(142)}) * v_TAU);
                V v_w = (V(7) + (V(3) * root[L"r"_k]({v_seed, v_i, V(143)})));
                V v_amp = minimum({V(1), (v_q * V(3))});
                return record({{L"L"_k, v_L}, {L"sw"_k, (((V(std::sin((((v_q * v_w) + v_ph)).number())) * v_sz) * V(0.22)) * v_amp)}, {L"rot"_k, (((-V(std::cos((((v_q * v_w) + v_ph)).number()))) * V(11)) * v_amp)}, {L"inf"_k, (V(1) + (V(0.07) * V(std::sin(((V(3.141592653589793) * minimum({V(1), (v_q * V(2.5))}))).number()))))}});
            });
            v_addC({v_it, formula([=](Arguments args189) mutable -> V {
                V v_i = args189[0];
                V v_g = args189[1];
                V v_q = v_Q({v_i});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_s = v_st({v_i, v_q});
                V item190 = v_dirI({v_it, v_s[L"sw"_k], (-v_s[L"L"_k])});
                V v_dx = item190[0u];
                V v_dy = item190[1u];
                return record({{L"dx"_k, v_dx}, {L"dy"_k, v_dy}, {L"rot"_k, v_s[L"rot"_k]}, {L"s"_k, v_s[L"inf"_k]}});
            })});
            v_chainPost({v_it, formula([=](Arguments args191) mutable -> V {
                V v_env2 = args191[0];
                V v_it2 = args191[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V item193 = v_downI({v_it2});
                    V v_dnx = item193[0u];
                    V v_dny = item193[1u];
                    V item194 = v_rightI({v_it2});
                    V v_rx = item194[0u];
                    V v_ry = item194[1u];
                    V sourceentry195 = v_lay;
                    for(V entry195 : sourceentry195.each()){
                        verifyBudget();
                        V v_g = entry195;
                        if(v_isSp({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_q = v_Q({v_g[L"i"_k]});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                            continue;
                        }
                        V v_s = v_st({v_g[L"i"_k], v_q});
                        V item196 = v_dirI({v_it2, v_s[L"sw"_k], (-v_s[L"L"_k])});
                        V v_dx = item196[0u];
                        V v_dy = item196[1u];
                        V v_r = (v_s[L"rot"_k] * v_DEG);
                        V v_hh = (((v_g[L"h"_k] * v_sy0) / V(2)) * v_s[L"inf"_k]);
                        V v_bx = ((v_gCX({v_g, v_it2}) + v_dx) - (V(std::sin((v_r).number())) * v_hh));
                        V v_by = ((v_gCY({v_g, v_it2}) + v_dy) + (V(std::cos((v_r).number())) * v_hh));
                        V v_pts = list({});
                        for(V v_k = V(0); V(v_k <= V(6)); (v_k++)){
                            verifyBudget();
                            V v_u = (v_k / V(6));
                            V v_lag = (((V(std::sin(((((v_q * V(8)) + (root[L"r"_k]({v_seed, v_g[L"i"_k], V(142)}) * v_TAU)) - (v_u * V(1.6)))).number())) * v_sz) * V(0.1)) * v_u);
                            v_pts.invoke(L"push"_k, {list({((v_bx + (((v_dnx * v_sz) * V(0.95)) * v_u)) + (v_rx * v_lag)), ((v_by + (((v_dny * v_sz) * V(0.95)) * v_u)) + (v_ry * v_lag))})});
                        }
                        v_env2.invoke(L"line"_k, {v_pts, v_sub, maximum({V(1), (v_sz * V(0.014))}), (V(0.85) * minimum({V(1), (v_q * V(8))})), V(false)});
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"deflateOut"_k) = record({
        {L"name"_k, L"しぼんで飛ぶ"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"scatter"_v},
        {L"outDur"_k, formula([=](Arguments args197) mutable -> V {
            V v_dur = args197[0];
            return root[L"clamp"_k]({(v_dur * V(0.42)), V(0.36), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args198) mutable -> V {
            V v_env = args198[0];
            V v_it = args198[1];
            V v_p = args198[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            v_addC({v_it, formula([=](Arguments args199) mutable -> V {
                V v_i = args199[0];
                V v_q = v_win({v_p, (root[L"r"_k]({v_seed, v_i, V(151)}) * V(0.8)), V(0.4)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(0.97))){
                    return v_HIDE;
                }
                if(V(v_q < V(0.16))){
                    V v_u = (v_q / V(0.16));
                    return record({{L"s"_k, (V(1) + (V(0.16) * v_E[L"outCubic"_k]({v_u})))}, {L"sx"_k, (V(1) + (V(0.05) * V(std::sin(((v_u * V(25))).number()))))}, {L"sy"_k, (V(1) - (V(0.05) * V(std::sin(((v_u * V(25))).number()))))}, {L"rot"_k, ((root[L"rs"_k]({v_seed, v_i, V(152)}) * V(4)) * v_u)}});
                }
                V v_u = ((v_q - V(0.16)) / V(0.81));
                V v_th0 = (root[L"r"_k]({v_seed, v_i, V(153)}) * v_TAU);
                V v_x = V(0);
                V v_y = V(0);
                V v_th = v_th0;
                V v_NS = V(14);
                V v_uu = v_u;
                for(V v_k = V(0); V(v_k < v_NS); (v_k++)){
                    verifyBudget();
                    V v_t = (((v_k + V(0.5)) / v_NS) * v_uu);
                    (v_th = ((v_th0 + (V(7) * root[L"noise1"_k]({(v_t * V(5)), (v_seed + (v_i * V(7)))}))) + (V(3) * v_t)));
                    V v_v = (((v_sz * V(7.5)) * (V(0.5) + v_t)) * (v_uu / v_NS));
                    (v_x += (V(std::cos((v_th).number())) * v_v));
                    (v_y += (V(std::sin((v_th).number())) * v_v));
                }
                V v_wob = ((V(std::sin(((v_u * V(70))).number())) * V(0.14)) * (V(1) - v_u));
                return record({{L"dx"_k, v_x}, {L"dy"_k, v_y}, {L"rot"_k, (((v_th - v_th0) / v_DEG) * V(0.5))}, {L"s"_k, (V(1.16) * (V(1) - V(std::pow((v_u).number(), (V(1.3)).number()))))}, {L"sx"_k, (V(1) + v_wob)}, {L"sy"_k, (V(1) - v_wob)}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"hazeOut"_k) = record({
        {L"name"_k, L"陽炎に消える"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"blur"_v},
        {L"apply"_k, formula([=](Arguments args200) mutable -> V {
            V v_env = args200[0];
            V v_it = args200[1];
            V v_p = args200[2];
            V v_sz = v_it[L"size"_k];
            V v_t = v_env[L"ltb"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_e = v_E[L"inQuad"_k]({v_p});
            V v_b0 = v_box({v_it});
            v_scaleAbout({v_it, (V(1) - (V(0.05) * v_e)), (V(1) + (V(0.3) * v_e)), (v_b0[L"cx"_k] - v_it[L"x"_k]), (v_b0[L"y1"_k] - v_it[L"y"_k])});
            (v_it.at(L"y"_k) -= ((v_sz * V(0.3)) * v_e));
            (v_it.at(L"color"_k) = v_mixC({v_colOf({v_it}), v_env[L"sc"_k][L"accent"_k], (V(0.3) * root[L"smooth"_k]({V(0.1), V(0.7), v_p}))}));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.3), V(0.94), v_p}))));
            V v_bb = v_dBox({v_it, (v_sz * V(0.3))});
            V v_A = (v_sz * (V(0.02) + (V(0.26) * v_E[L"inOutSine"_k]({v_p}))));
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(V(v_A < V(0.4)))){
                return V{};
            }
            if(V(!v_vert)){
                V v_n = root[L"clamp"_k]({V(std::ceil(((v_bb[L"h"_k] / (v_sz * V(0.09)))).number())), V(6), (v_isSingle({v_env, v_it}) ? V(7) : V(14))});
                V v_bh = (v_bb[L"h"_k] / v_n);
                V v_out = list({});
                for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                    verifyBudget();
                    V v_y = (v_bb[L"y0"_k] + (v_j * v_bh));
                    V v_c = ((v_y + (v_bh / V(2))) / v_sz);
                    v_out.invoke(L"push"_k, {list({v_y, ((v_y + v_bh) + V(0.4)), ((v_A * V(std::sin((((v_c * V(6.5)) - (v_t * V(12)))).number()))) * (V(0.6) + (V(0.4) * V(std::sin((((v_c * V(2.3)) + (v_t * V(5)))).number())))))})});
                }
                (v_it.at(L"bands"_k) = v_out);
            }else{
                V v_n = root[L"clamp"_k]({V(std::ceil(((v_bb[L"w"_k] / (v_sz * V(0.08)))).number())), V(6), V(16)});
                V v_bw = (v_bb[L"w"_k] / v_n);
                V v_out = list({});
                for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                    verifyBudget();
                    V v_x = (v_bb[L"x0"_k] + (v_j * v_bw));
                    V v_c = ((v_x + (v_bw / V(2))) / v_sz);
                    v_out.invoke(L"push"_k, {list({v_x, ((v_x + v_bw) + V(0.4)), ((v_A * V(std::sin((((v_c * V(6.5)) - (v_t * V(12)))).number()))) * (V(0.6) + (V(0.4) * V(std::sin((((v_c * V(2.3)) + (v_t * V(5)))).number())))))})});
                }
                (v_it.at(L"vbands"_k) = v_out);
            }
            return {};
        })}
    }));
    (v_X.at(L"glassBreak"_k) = record({
        {L"name"_k, L"ガラス割れ"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"explode"_v},
        {L"outDur"_k, formula([=](Arguments args201) mutable -> V {
            V v_dur = args201[0];
            return root[L"clamp"_k]({(v_dur * V(0.42)), V(0.36), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args202) mutable -> V {
            V v_env = args202[0];
            V v_it = args202[1];
            V v_p = args202[2];
            V v_single = v_isSingle({v_env, v_it});
            V v_q = (v_single ? v_win({v_p, v_orderOf({v_env, v_it})({V(0), V(1)}), V(0.4)}) : v_p);
            if(V(v_q <= V(0))){
                return V{};
            }
            V v_sz = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_H = v_env[L"H"_k];
            V v_b = v_lBox({v_it, (v_sz * V(0.12))});
            V v_ix = (v_b[L"cx"_k] + ((root[L"rs"_k]({v_seed, V(151)}) * v_b[L"w"_k]) * V(0.2)));
            V v_iy = (v_b[L"cy"_k] + ((root[L"rs"_k]({v_seed, V(152)}) * v_b[L"h"_k]) * V(0.12)));
            V v_K = (v_single ? V(4) : root[L"clamp"_k]({round((V(5) + ((v_b[L"w"_k] / maximum({V(1), v_b[L"h"_k]})) * V(0.8)))), V(6), V(10)}));
            V v_B = list({});
            V v_R = list({});
            for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                verifyBudget();
                V v_a = (((v_k + (V(0.35) * root[L"rs"_k]({v_seed, v_k, V(153)}))) / v_K) * v_TAU);
                V v_c = V(std::cos((v_a).number()));
                V v_s = V(std::sin((v_a).number()));
                V v_tx = (V(v_c > V(0)) ? ((v_b[L"x1"_k] - v_ix) / v_c) : (V(v_c < V(0)) ? ((v_b[L"x0"_k] - v_ix) / v_c) : V(1000000000)));
                V v_ty = (V(v_s > V(0)) ? ((v_b[L"y1"_k] - v_iy) / v_s) : (V(v_s < V(0)) ? ((v_b[L"y0"_k] - v_iy) / v_s) : V(1000000000)));
                V v_tt = minimum({v_tx, v_ty});
                V v_f = (V(0.3) + (V(0.25) * root[L"r"_k]({v_seed, v_k, V(154)})));
                v_B.invoke(L"push"_k, {list({(v_ix + (v_c * v_tt)), (v_iy + (v_s * v_tt))})});
                v_R.invoke(L"push"_k, {list({(v_ix + ((v_c * v_tt) * v_f)), (v_iy + ((v_s * v_tt) * v_f))})});
            }
            V v_shards = list({});
            for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                verifyBudget();
                V v_k2 = ((v_k + V(1)) % v_K);
                v_shards.invoke(L"push"_k, {list({list({v_ix, v_iy}), v_R[v_k], v_R[v_k2]})});
                v_shards.invoke(L"push"_k, {list({v_R[v_k], v_B[v_k], v_B[v_k2], v_R[v_k2]})});
            }
            for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                verifyBudget();
                V v_k2 = ((v_k + V(1)) % v_K);
                V v_poly = v_shards[((v_k * V(2)) + V(1))];
                V v_a1 = V(std::atan2(((v_B[v_k][V(1)] - v_iy)).number(), ((v_B[v_k][V(0)] - v_ix)).number()));
                V v_a2 = V(std::atan2(((v_B[v_k2][V(1)] - v_iy)).number(), ((v_B[v_k2][V(0)] - v_ix)).number()));
                V v_corners = list({list({v_b[L"x1"_k], v_b[L"y1"_k]}), list({v_b[L"x0"_k], v_b[L"y1"_k]}), list({v_b[L"x0"_k], v_b[L"y0"_k]}), list({v_b[L"x1"_k], v_b[L"y0"_k]})}).invoke(L"filter"_k, {formula([&](Arguments args203) mutable -> V {
                    V item204 = args203[0];
                    V v_cx = item204[0u];
                    V v_cy = item204[1u];
                    V v_da = (V(std::atan2(((v_cy - v_iy)).number(), ((v_cx - v_ix)).number())) - v_a1);
                    V v_dd = (v_a2 - v_a1);
                    (v_da = (((v_da % v_TAU) + v_TAU) % v_TAU));
                    (v_dd = (((v_dd % v_TAU) + v_TAU) % v_TAU));
                    return ([&](V t)->V{return bool(t) ? V(v_da < v_dd) : t;})(V(v_da > V(0)));
                })}).invoke(L"sort"_k, {formula([&](Arguments args205) mutable -> V {
                    V v_m = args205[0];
                    V v_n2 = args205[1];
                    return (((((V(std::atan2(((v_m[V(1)] - v_iy)).number(), ((v_m[V(0)] - v_ix)).number())) - v_a1) % v_TAU) + v_TAU) % v_TAU) - ((((V(std::atan2(((v_n2[V(1)] - v_iy)).number(), ((v_n2[V(0)] - v_ix)).number())) - v_a1) % v_TAU) + v_TAU) % v_TAU));
                })});
                if(v_corners[L"length"_k]){
                    (v_shards.at(((v_k * V(2)) + V(1))) = flatten({list({v_R[v_k]}), list({v_B[v_k]}), v_corners, list({v_B[v_k2]}), list({v_R[v_k2]})}));
                }
            }
            V v_crack = root[L"clamp"_k]({(v_q / V(0.2))});
            V v_v = root[L"clamp"_k]({((v_q - V(0.18)) / V(0.82))});
            V v_a0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_lw = maximum({V(1.5), (v_sz * V(0.032))});
            if(V(v_v <= V(0))){
                v_chainPost({v_it, formula([=](Arguments args206) mutable -> V {
                    V v_env2 = args206[0];
                    V v_it2 = args206[1];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                        for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                            verifyBudget();
                            v_env2.invoke(L"polyPartial"_k, {list({list({v_ix, v_iy}), v_B[v_k]}), v_crack, v_bg, v_lw, V(1), V(false)});
                        }
                        if(V(v_crack > V(0.5))){
                            for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                                verifyBudget();
                                v_env2.invoke(L"polyPartial"_k, {list({v_R[v_k], v_R[((v_k + V(1)) % v_K)]}), ((v_crack - V(0.5)) * V(2)), v_bg, (v_lw * V(0.8)), V(1), V(false)});
                            }
                        }
                        v_env2.invoke(L"circle"_k, {v_ix, v_iy, (v_sz * (V(0.06) + (V(0.2) * v_crack))), v_env2[L"sc"_k][L"accent"_k], V(nullptr), V(0), (V(0.5) * (V(1) - v_crack)), V(false)});
                        return {};
                    })});
                    return {};
                })});
                return V{};
            }
            (v_it.at(L"alpha"_k) = V(0));
            v_chainPost({v_it, formula([=](Arguments args208) mutable -> V {
                V v_env2 = args208[0];
                V v_it2 = args208[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_shards.invoke(L"forEach"_k, {formula([&](Arguments args209) mutable -> V {
                    V v_poly = args209[0];
                    V v_j = args209[1];
                    V v_cx = V(0);
                    V v_cy = V(0);
                    V sourceentry210 = v_poly;
                    for(V entry210 : sourceentry210.each()){
                        verifyBudget();
                        V item211 = entry210;
                        V v_x = item211[0u];
                        V v_y = item211[1u];
                        (v_cx += v_x);
                        (v_cy += v_y);
                    }
                    (v_cx /= v_poly[L"length"_k]);
                    (v_cy /= v_poly[L"length"_k]);
                    V v_d = ((root[L"r"_k]({v_seed, v_j, V(155)}) * V(0.3)) + ((v_j & V(1)) ? V(0) : V(0.12)));
                    V v_u = root[L"clamp"_k]({((v_v - v_d) / (V(1) - v_d))});
                    V v_h = record({{L"x"_k, v_it2[L"x"_k]}, {L"y"_k, v_it2[L"y"_k]}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_it2[L"rot"_k])}});
                    if(V(v_u > V(0))){
                        v_rotateAbout({v_h, (((root[L"rs"_k]({v_seed, v_j, V(156)}) * V(120)) * v_u) * v_u), v_cx, v_cy});
                        V v_ox = (((((v_cx - v_ix) / maximum({V(1), v_b[L"w"_k]})) * v_sz) * V(1.2)) * v_u);
                        V v_oy = (((((v_cy - v_iy) / maximum({V(1), v_b[L"h"_k]})) * v_sz) * V(0.5)) * v_u);
                        V item212 = v_rot2({v_ox, v_oy, (([&](V t)->V{return bool(t) ? t : V(0);})(v_it2[L"rot"_k]) * v_DEG)});
                        V v_Ox = item212[0u];
                        V v_Oy = item212[1u];
                        (v_h.at(L"x"_k) += v_Ox);
                        (v_h.at(L"y"_k) += (v_Oy + (((v_H * V(1.1)) * v_u) * v_u)));
                    }
                    V v_x0 = V(1000000000);
                    V v_x1 = (-V(1000000000));
                    V v_y0 = V(1000000000);
                    V v_y1 = (-V(1000000000));
                    V sourceentry213 = v_poly;
                    for(V entry213 : sourceentry213.each()){
                        verifyBudget();
                        V item214 = entry213;
                        V v_x = item214[0u];
                        V v_y = item214[1u];
                        (v_x0 = minimum({v_x0, v_x}));
                        (v_x1 = maximum({v_x1, v_x}));
                        (v_y0 = minimum({v_y0, v_y}));
                        (v_y1 = maximum({v_y1, v_y}));
                    }
                    V v_sx2 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it2[L"sx"_k]);
                    V v_sy2 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it2[L"sy"_k]);
                    V v_vt = V(!V(!v_it2[L"vertical"_k]));
                    V v_cf = v_merged({list({([&](V t)->V{return bool(t) ? t : formula([=](Arguments ) mutable -> V {
                        return V(nullptr);
                    });})(v_it2[L"charFn"_k]), formula([=](Arguments args216) mutable -> V {
                        V v_i = args216[0];
                        V v_g = args216[1];
                        V v_gx = v_gCX({v_g, v_it2});
                        V v_gy = v_gCY({v_g, v_it2});
                        V v_hw = (((v_vt ? v_it2[L"size"_k] : v_g[L"w"_k]) * v_sx2) * V(0.6));
                        V v_hh = (((v_vt ? v_g[L"h"_k] : v_it2[L"size"_k]) * v_sy2) * V(0.6));
                        return (([&](V t)->V{return bool(t) ? t : V((v_gy - v_hh) > v_y1);})(([&](V t)->V{return bool(t) ? t : V((v_gy + v_hh) < v_y0);})(([&](V t)->V{return bool(t) ? t : V((v_gx - v_hw) > v_x1);})(V((v_gx + v_hw) < v_x0)))) ? v_HIDE : V(nullptr));
                    })})});
                    root[L"drawFx"_k]({v_env2, v_copyOf({v_it2, record({
                        {L"x"_k, v_h[L"x"_k]},
                        {L"y"_k, v_h[L"y"_k]},
                        {L"rot"_k, v_h[L"rot"_k]},
                        {L"charFn"_k, v_cf},
                        {L"alpha"_k, (v_a0 * (V(1) - root[L"smooth"_k]({V(0.75), V(1), v_u})))},
                        {L"clipFn"_k, formula([=](Arguments args217) mutable -> V {
                            V v_ctx = args217[0];
                            V v_e3 = args217[1];
                            V v_it3 = args217[2];
                            return v_polyL({v_ctx, v_it3, v_poly});
                        })}
                    })})});
                    return {};
                })});
                if(([&](V t)->V{return bool(t) ? V(v_v < V(0.25)) : t;})(V(v_env2[L"pass"_k] == L"main"_v))){
                    v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                        for(V v_k = V(0); V(v_k < v_K); (v_k++)){
                            verifyBudget();
                            v_env2.invoke(L"line"_k, {list({list({v_ix, v_iy}), v_B[v_k]}), v_bg, (v_lw * (V(1) - (v_v * V(4)))), V(1), V(false)});
                        }
                        return {};
                    })});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"zipOut"_k) = record({
        {L"name"_k, L"ジッパー"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args219) mutable -> V {
            V v_env = args219[0];
            V v_it = args219[1];
            V v_p = args219[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_sz = v_it[L"size"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_rev = v_cutBit({v_env, V(161)});
            V v_sub = v_env[L"sc"_k][L"sub"_k];
            V v_single = v_isSingle({v_env, v_it});
            V v_N = v_cutN({v_env});
            V v_pos = root[L"lerp"_k]({(-V(0.12)), V(1.12), v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_p / V(0.8))})})});
            V v_lines = v_lineExt({v_it});
            V v_sx0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_band = (v_single ? (V(1.2) / maximum({V(1), (v_N - V(1))})) : V(0.22));
            V v_og = v_orderOf({v_env, v_it})({V(0), V(1)});
            V v_along = formula([=](Arguments args220) mutable -> V {
                V v_L = args220[0];
                V v_g = args220[1];
                V v_a0 = (v_vert ? v_L[L"y0"_k] : v_L[L"x0"_k]);
                V v_a1 = (v_vert ? v_L[L"y1"_k] : v_L[L"x1"_k]);
                V v_v = (v_vert ? v_gCY({v_g, v_it}) : v_gCX({v_g, v_it}));
                V v_o = ((v_v - v_a0) / maximum({V(1), (v_a1 - v_a0)}));
                return (v_rev ? (V(1) - v_o) : v_o);
            });
            V v_byLi = record();
            V sourceentry221 = v_lines;
            for(V entry221 : sourceentry221.each()){
                verifyBudget();
                V v_L = entry221;
                (v_byLi.at(v_L[L"li"_k]) = v_L);
            }
            v_addC({v_it, formula([=](Arguments args222) mutable -> V {
                V v_i = args222[0];
                V v_g = args222[1];
                V v_L = v_byLi[v_g[L"li"_k]];
                if(V(!v_L)){
                    return V(nullptr);
                }
                V v_o = (v_single ? (v_rev ? (V(1) - v_og) : v_og) : v_along({v_L, v_g}));
                V v_c = v_E[L"inOutSine"_k]({root[L"clamp"_k]({(((v_pos - v_o) / v_band) + V(0.15))})});
                if(V(v_c <= V(0))){
                    return V(nullptr);
                }
                if(V(v_c >= V(0.99))){
                    return v_HIDE;
                }
                V v_k = (V(1) - v_c);
                V v_acrossX = V(v_vert != V(!V(!v_g[L"r90"_k])));
                return (v_acrossX ? record({{L"sx"_k, v_k}}) : record({{L"sy"_k, v_k}}));
            })});
            V v_fa = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.76), V(0.96), v_p})));
            v_chainPost({v_it, formula([=](Arguments args223) mutable -> V {
                V v_env2 = args223[0];
                V v_it2 = args223[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_fa <= V(0.01));})(V(v_env2[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V sourceentry225 = v_lines;
                    for(V entry225 : sourceentry225.each()){
                        verifyBudget();
                        V v_L = entry225;
                        V v_a0 = (v_vert ? v_L[L"y0"_k] : v_L[L"x0"_k]);
                        V v_a1 = (v_vert ? v_L[L"y1"_k] : v_L[L"x1"_k]);
                        V v_mid = (v_vert ? ((v_L[L"x0"_k] + v_L[L"x1"_k]) / V(2)) : ((v_L[L"y0"_k] + v_L[L"y1"_k]) / V(2)));
                        V v_len = (v_a1 - v_a0);
                        V v_sp = (v_single ? (v_a0 + (v_len * (((v_pos - (v_rev ? (V(1) - v_og) : v_og)) * maximum({V(1), (v_N - V(1))})) + V(0.5)))) : (v_a0 + (v_len * v_pos)));
                        if(v_rev){
                            (v_sp = ((v_a0 + v_a1) - v_sp));
                        }
                        V v_z0 = (v_rev ? maximum({v_sp, (v_a0 - (v_sz * V(0.1)))}) : (v_a0 - (v_sz * V(0.1))));
                        V v_z1 = (v_rev ? (v_a1 + (v_sz * V(0.1))) : minimum({v_sp, (v_a1 + (v_sz * V(0.1)))}));
                        V v_tp = maximum({V(3), (v_sz * V(0.09))});
                        V v_th = (v_sz * V(0.05));
                        for(V v_a = v_z0, v_k = V(0); V(v_a < v_z1); ((v_a += v_tp), (v_k++))){
                            verifyBudget();
                            V v_o = ((((v_k & V(1)) ? V(1) : (-V(1))) * v_th) * V(0.5));
                            if(v_vert){
                                v_env2.invoke(L"rect"_k, {((v_mid - (v_th * V(0.5))) + v_o), v_a, v_th, (v_tp * V(0.6)), v_sub, v_fa, V(false)});
                            }else{
                                v_env2.invoke(L"rect"_k, {v_a, ((v_mid - (v_th * V(0.5))) + v_o), (v_tp * V(0.6)), v_th, v_sub, v_fa, V(false)});
                            }
                        }
                        if(([&](V t)->V{return bool(t) ? V(v_sp < (v_a1 + (v_sz * V(0.5)))) : t;})(V(v_sp > (v_a0 - (v_sz * V(0.5)))))){
                            V v_w = (v_sz * V(0.3));
                            V v_h = (v_sz * V(0.46));
                            if(v_vert){
                                v_env2.invoke(L"rrect"_k, {(v_mid - (v_h / V(2))), (v_sp - (v_w / V(2))), v_h, v_w, (v_w * V(0.3)), v_acc, v_fa, V(false)});
                                v_env2.invoke(L"rrect"_k, {((v_mid + (v_h / V(2))) - (v_sz * V(0.02))), (v_sp - (v_w * V(0.2))), (v_sz * V(0.36)), (v_w * V(0.4)), (v_w * V(0.2)), v_acc, v_fa, V(false)});
                            }else{
                                v_env2.invoke(L"rrect"_k, {(v_sp - (v_w / V(2))), (v_mid - (v_h / V(2))), v_w, v_h, (v_w * V(0.3)), v_acc, v_fa, V(false)});
                                v_env2.invoke(L"rrect"_k, {(v_sp - (v_w * V(0.2))), ((v_mid + (v_h / V(2))) - (v_sz * V(0.02))), (v_w * V(0.4)), (v_sz * V(0.36)), (v_w * V(0.2)), v_acc, v_fa, V(false)});
                            }
                        }
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"clapShut"_k) = record({
        {L"name"_k, L"中央で閉じる"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args226) mutable -> V {
            V v_env = args226[0];
            V v_it = args226[1];
            V v_p = args226[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_sz = v_it[L"size"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_W = v_env[L"W"_k];
            V v_e = v_E[L"inCubic"_k]({root[L"clamp"_k]({(v_p / V(0.62))})});
            V v_hit = root[L"clamp"_k]({((v_p - V(0.6)) / V(0.4))});
            if(v_isSingle({v_env, v_it})){
                V v_left = V(v_it[L"x"_k] < (v_W / V(2)));
                V v_D = ((v_W * V(0.47)) * v_e);
                (v_it.at(L"x"_k) += (v_left ? v_D : (-v_D)));
                (v_it.at(L"clipFn"_k) = formula([=](Arguments args227) mutable -> V {
                    V v_ctx = args227[0];
                    return (v_left ? v_ctx.invoke(L"rect"_k, {(-v_W), (-v_env[L"H"_k]), (v_W * V(1.5)), (v_env[L"H"_k] * V(3))}) : v_ctx.invoke(L"rect"_k, {(v_W / V(2)), (-v_env[L"H"_k]), (v_W * V(1.5)), (v_env[L"H"_k] * V(3))}));
                }));
                if(V(v_e >= V(0.999))){
                    (v_it.at(L"alpha"_k) = V(0));
                }
                if(([&](V t)->V{return bool(t) ? V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) == V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_hit < V(1)) : t;})(V(v_hit > V(0))))){
                    V v_h = ((v_env[L"H"_k] * V(0.3)) * (V(1) + (V(0.6) * v_E[L"outCubic"_k]({v_hit}))));
                    V v_lw = ((v_sz * V(0.12)) * (V(1) - v_hit));
                    v_chainPost({v_it, formula([=](Arguments args228) mutable -> V {
                        V v_env2 = args228[0];
                        return v_env2.invoke(L"rect"_k, {((v_W / V(2)) - (v_lw / V(2))), ((v_env[L"H"_k] / V(2)) - (v_h / V(2))), v_lw, v_h, v_acc, (V(1) - v_hit), V(false)});
                    })});
                }
                return V{};
            }
            V v_b = v_lBox({v_it, (v_sz * V(0.04))});
            V v_seam = (v_vert ? v_b[L"cy"_k] : v_b[L"cx"_k]);
            V v_half = (((v_vert ? v_b[L"h"_k] : v_b[L"w"_k]) / V(2)) + (v_sz * V(0.05)));
            V v_D = (v_half * v_e);
            V v_side = formula([=](Arguments args229) mutable -> V {
                V v_sgn = args229[0];
                return formula([=](Arguments args230) mutable -> V {
                    V v_i = args230[0];
                    V v_g = args230[1];
                    V v_gx = v_gCX({v_g, v_it});
                    V v_gy = v_gCY({v_g, v_it});
                    V v_c = (v_vert ? v_gy : v_gx);
                    V v_hw = ((v_vert ? (v_g[L"h"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k])) : (v_g[L"w"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]))) / V(2));
                    if((V(v_sgn < V(0)) ? V((v_c - v_hw) >= v_seam) : V((v_c + v_hw) <= v_seam))){
                        return v_HIDE;
                    }
                    V v_k = (V(1) - (V(0.12) * v_e));
                    V v_nx = (v_vert ? v_gx : (v_gx - (v_sgn * v_D)));
                    V v_ny = (v_vert ? (v_gy - (v_sgn * v_D)) : v_gy);
                    V v_r = (v_vert ? v_gclip({v_g, v_it, v_nx, v_ny, V(1), v_k, V(nullptr), (V(v_sgn < V(0)) ? list({(-V(100000)), v_seam}) : list({v_seam, V(100000)}))}) : v_gclip({v_g, v_it, v_nx, v_ny, v_k, V(1), (V(v_sgn < V(0)) ? list({(-V(100000)), v_seam}) : list({v_seam, V(100000)})), V(nullptr)}));
                    return assign({record({{L"dx"_k, (v_nx - v_gx)}, {L"dy"_k, (v_ny - v_gy)}}), (v_vert ? (v_g[L"r90"_k] ? record({{L"sx"_k, v_k}}) : record({{L"sy"_k, v_k}})) : (v_g[L"r90"_k] ? record({{L"sy"_k, v_k}}) : record({{L"sx"_k, v_k}}))), v_r});
                });
            });
            v_withCopies({v_it, v_side({(-V(1))}), list({v_side({V(1)})})});
            V v_sa = (root[L"smooth"_k]({V(0), V(0.15), v_p}) * (V(1) - root[L"smooth"_k]({V(0.6), V(0.7), v_p})));
            if(V(v_sa > V(0.01))){
                v_chainPost({v_it, formula([=](Arguments args231) mutable -> V {
                    V v_env2 = args231[0];
                    V v_it2 = args231[1];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    V v_lw = maximum({V(1.5), (v_sz * V(0.025))});
                    V v_ext = (((v_vert ? v_b[L"w"_k] : v_b[L"h"_k]) * V(1.1)) * v_E[L"outCubic"_k]({root[L"smooth"_k]({V(0), V(0.15), v_p})}));
                    V v_mc = (v_vert ? v_b[L"cx"_k] : v_b[L"cy"_k]);
                    v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                        if(v_vert){
                            v_env2.invoke(L"rect"_k, {(v_mc - (v_ext / V(2))), (v_seam - (v_lw / V(2))), v_ext, v_lw, v_acc, v_sa, V(false)});
                        }else{
                            v_env2.invoke(L"rect"_k, {(v_seam - (v_lw / V(2))), (v_mc - (v_ext / V(2))), v_lw, v_ext, v_acc, v_sa, V(false)});
                        }
                        return {};
                    })});
                    return {};
                })});
            }
            if(([&](V t)->V{return bool(t) ? V(v_hit < V(1)) : t;})(V(v_hit > V(0)))){
                V v_lw = ((v_sz * V(0.14)) * (V(1) - v_E[L"outCubic"_k]({v_hit})));
                V v_ext = ((v_vert ? v_b[L"w"_k] : v_b[L"h"_k]) * (V(1) + (V(0.7) * v_E[L"outCubic"_k]({v_hit}))));
                V v_fa = (V(1) - v_hit);
                v_chainPost({v_it, formula([=](Arguments args233) mutable -> V {
                    V v_env2 = args233[0];
                    V v_it2 = args233[1];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                        V v_mc = (v_vert ? v_b[L"cx"_k] : v_b[L"cy"_k]);
                        if(v_vert){
                            v_env2.invoke(L"rect"_k, {(v_mc - (v_ext / V(2))), (v_seam - (v_lw / V(2))), v_ext, v_lw, v_acc, v_fa, V(false)});
                        }else{
                            v_env2.invoke(L"rect"_k, {(v_seam - (v_lw / V(2))), (v_mc - (v_ext / V(2))), v_lw, v_ext, v_acc, v_fa, V(false)});
                        }
                        for(V v_k = V(0); V(v_k < V(4)); (v_k++)){
                            verifyBudget();
                            V v_a = ((((v_k + V(0.5)) / V(4)) * v_TAU) + V(0.3));
                            V v_r0 = (v_sz * (V(0.2) + (V(0.6) * v_hit)));
                            V v_r1 = (v_r0 + ((v_sz * V(0.25)) * (V(1) - v_hit)));
                            V v_cx = (v_vert ? v_mc : v_seam);
                            V v_cy = (v_vert ? v_seam : v_mc);
                            v_env2.invoke(L"line"_k, {list({list({(v_cx + (V(std::cos((v_a).number())) * v_r0)), (v_cy + (V(std::sin((v_a).number())) * v_r0))}), list({(v_cx + (V(std::cos((v_a).number())) * v_r1)), (v_cy + (V(std::sin((v_a).number())) * v_r1))})}), v_acc, maximum({V(1), (v_sz * V(0.03))}), v_fa, V(false)});
                        }
                        return {};
                    })});
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"lampOff"_k) = record({
        {L"name"_k, L"消灯"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"glitch"_v},
        {L"apply"_k, formula([=](Arguments args235) mutable -> V {
            V v_env = args235[0];
            V v_it = args235[1];
            V v_p = args235[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_c0 = v_colOf({v_it});
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_dark = v_darkBg({v_env});
            V v_sz = v_it[L"size"_k];
            V v_dimC = v_mixC({v_c0, v_bg, V(0.78)});
            V v_hot = (v_dark ? v_mixC({v_c0, L"#ffffff"_v, V(0.5)}) : v_c0);
            V v_N = v_layOf({v_it})[L"N"_k];
            V v_T = formula([=](Arguments args236) mutable -> V {
                V v_i = args236[0];
                return (root[L"r"_k]({v_seed, v_i, V(171)}) * V(0.46));
            });
            V v_lit = V(0);
            for(V v_i = V(0); V(v_i < v_N); (v_i++)){
                verifyBudget();
                V v_q = ((v_p - v_T({v_i})) / V(0.36));
                (v_lit += (V(v_q <= V(0)) ? V(1) : (V(v_q < V(0.5)) ? V(0.5) : V(0))));
            }
            v_addC({v_it, formula([=](Arguments args237) mutable -> V {
                V v_i = args237[0];
                V v_q = ((v_p - v_T({v_i})) / V(0.36));
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                if(V(v_q > V(0.55))){
                    return record({{L"color"_k, v_dimC}, {L"a"_k, (V(1) - ((v_q - V(0.55)) / V(0.45)))}});
                }
                V v_off = V(root[L"r"_k]({v_seed, v_i, v_step, V(172)}) < (V(0.3) + (V(0.7) * (v_q / V(0.55)))));
                return (v_off ? record({{L"color"_k, v_dimC}}) : record({{L"color"_k, v_hot}}));
            })});
            if(([&](V t)->V{return bool(t) ? V(!v_it[L"shadow"_k]) : t;})(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(v_dark))){
                (v_it.at(L"shadow"_k) = record({{L"color"_k, root[L"rgba"_k]({v_mixC({v_c0, v_env[L"sc"_k][L"accent"_k], V(0.4)}), V(0.85)})}, {L"blur"_k, (((v_sz * V(0.22)) * v_lit) / maximum({V(1), v_N}))}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}}));
            }
            return {};
        })}
    }));
    (v_X.at(L"slotOut"_k) = record({
        {L"name"_k, L"スロット回転"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"glitch"_v},
        {L"outDur"_k, formula([=](Arguments args238) mutable -> V {
            V v_dur = args238[0];
            return root[L"clamp"_k]({(v_dur * V(0.38)), V(0.3), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args239) mutable -> V {
            V v_env = args239[0];
            V v_it = args239[1];
            V v_p = args239[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_ord = v_orderOf({v_env, v_it});
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_M = formula([=](Arguments args240) mutable -> V {
                V v_i = args240[0];
                return (V(3) + (root[L"h"_k]({v_seed, v_i, V(182)}) % V(4)));
            });
            V v_chOf = formula([=](Arguments args241) mutable -> V {
                V v_i = args241[0];
                V v_m = args241[1];
                return root[L"pool"_k]({L"reel"_v})[(root[L"h"_k]({v_seed, v_i, v_m, V(181)}) % root[L"pool"_k]({L"reel"_v})[L"length"_k])];
            });
            V v_state = formula([=](Arguments args242) mutable -> V {
                V v_i = args242[0];
                V v_n = args242[1];
                V v_q = v_win({v_p, v_ord({v_i, v_n}), V(0.35)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                V v_ph = ((v_M({v_i}) + V(1)) * v_E[L"inOutCubic"_k]({v_q}));
                V v_m = V(std::floor((v_ph).number()));
                return record({{L"q"_k, v_q}, {L"ph"_k, v_ph}, {L"m"_k, v_m}, {L"fr"_k, (v_ph - v_m)}, {L"sp"_k, minimum({V(0.6), ((V(6) * V(std::sin(((V(3.141592653589793) * v_q)).number()))) * V(0.12))})}});
            });
            V v_reel = formula([=](Arguments args243) mutable -> V {
                V v_next = args243[0];
                return formula([=](Arguments args244) mutable -> V {
                    V v_i = args244[0];
                    V v_g = args244[1];
                    V v_n = args244[2];
                    V v_s = v_state({v_i, v_n});
                    if(V(!v_s)){
                        return (v_next ? v_HIDE : V(nullptr));
                    }
                    V v_m = (v_s[L"m"_k] + (v_next ? V(1) : V(0)));
                    if(V(v_m > v_M({v_i}))){
                        return v_HIDE;
                    }
                    V v_pitch = ((v_g[L"h"_k] * v_sy0) * V(1.12));
                    V v_dy = (v_next ? ((V(1) - v_s[L"fr"_k]) * v_pitch) : ((-v_s[L"fr"_k]) * v_pitch));
                    V v_gx = v_gCX({v_g, v_it});
                    V v_gy = v_gCY({v_g, v_it});
                    V v_hh = ((v_g[L"h"_k] * v_sy0) * V(0.55));
                    V v_ky = (V(1) + v_s[L"sp"_k]);
                    V v_r = v_gclip({v_g, v_it, v_gx, (v_gy + v_dy), V(1), v_ky, V(nullptr), list({(v_gy - v_hh), (v_gy + v_hh)})});
                    V v_o = assign({record({{L"dy"_k, v_dy}}), v_r, (v_g[L"r90"_k] ? record({{L"sx"_k, v_ky}}) : record({{L"sy"_k, v_ky}}))});
                    if(V(v_m > V(0))){
                        (v_o.at(L"ch"_k) = v_chOf({v_i, v_m}));
                        if(V(root[L"r"_k]({v_seed, v_i, v_m, V(183)}) < V(0.3))){
                            (v_o.at(L"color"_k) = v_acc);
                        }
                    }
                    return v_o;
                });
            });
            v_withCopies({v_it, v_reel({V(false)}), list({v_reel({V(true)})})});
            return {};
        })}
    }));
    (v_X.at(L"clockOut"_k) = record({
        {L"name"_k, L"時計ワイプ"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"apply"_k, formula([=](Arguments args245) mutable -> V {
            V v_env = args245[0];
            V v_it = args245[1];
            V v_p = args245[2];
            V v_sz = v_it[L"size"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_cw = V(!v_cutBit({v_env, V(191)}));
            V v_sg = (v_cw ? V(1) : (-V(1)));
            V v_a0 = ((-V(3.141592653589793)) / V(2));
            V v_ord = v_orderOf({v_env, v_it});
            V v_lay = v_layOf({v_it});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_sx0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_cells = list({});
            V sourceentry246 = v_lay;
            for(V entry246 : sourceentry246.each()){
                verifyBudget();
                V v_g = entry246;
                if(v_isSp({v_g[L"ch"_k]})){
                    continue;
                }
                V v_q = v_win({v_p, v_ord({v_g[L"i"_k], v_lay[L"N"_k]}), V(0.55)});
                if(V(v_q >= V(1))){
                    continue;
                }
                V v_e = v_E[L"inOutSine"_k]({v_q});
                v_cells.invoke(L"push"_k, {record({{L"cx"_k, v_gCX({v_g, v_it})}, {L"cy"_k, v_gCY({v_g, v_it})}, {L"hw"_k, ((v_vert ? (v_sz * v_sx0) : (v_g[L"w"_k] * v_sx0)) * V(0.56))}, {L"hh"_k, ((v_vert ? (v_g[L"h"_k] * v_sy0) : (v_sz * v_sy0)) * V(0.56))}, {L"e"_k, v_e}})});
            }
            if(V(!v_cells[L"length"_k])){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_P2 = formula([=](Arguments args247) mutable -> V {
                V v_c = args247[0];
                V v_a = args247[1];
                V v_ca = V(std::cos((v_a).number()));
                V v_sa = V(std::sin((v_a).number()));
                V v_t = minimum({(V(V(std::abs((v_ca).number())) > V(0.000001)) ? (v_c[L"hw"_k] / V(std::abs((v_ca).number()))) : V(1000000000)), (V(V(std::abs((v_sa).number())) > V(0.000001)) ? (v_c[L"hh"_k] / V(std::abs((v_sa).number()))) : V(1000000000))});
                return list({(v_c[L"cx"_k] + (v_ca * v_t)), (v_c[L"cy"_k] + (v_sa * v_t))});
            });
            V v_region = formula([=](Arguments args248) mutable -> V {
                V v_c = args248[0];
                V v_ah = (v_a0 + ((v_sg * v_c[L"e"_k]) * v_TAU));
                V v_span = ((V(1) - v_c[L"e"_k]) * v_TAU);
                V v_pts = list({list({v_c[L"cx"_k], v_c[L"cy"_k]}), v_P2({v_c, v_ah})});
                V v_cor = list({list({v_c[L"hw"_k], (-v_c[L"hh"_k])}), list({v_c[L"hw"_k], v_c[L"hh"_k]}), list({(-v_c[L"hw"_k]), v_c[L"hh"_k]}), list({(-v_c[L"hw"_k]), (-v_c[L"hh"_k])})}).invoke(L"map"_k, {formula([&](Arguments args249) mutable -> V {
                    V item250 = args249[0];
                    V v_x = item250[0u];
                    V v_y = item250[1u];
                    V v_rel = (((((V(std::atan2((v_y).number(), (v_x).number())) - v_ah) * v_sg) % v_TAU) + v_TAU) % v_TAU);
                    return list({v_rel, (v_c[L"cx"_k] + v_x), (v_c[L"cy"_k] + v_y)});
                })}).invoke(L"filter"_k, {formula([&](Arguments args251) mutable -> V {
                    V v_k = args251[0];
                    return ([&](V t)->V{return bool(t) ? V(v_k[V(0)] < v_span) : t;})(V(v_k[V(0)] > V(0.000001)));
                })}).invoke(L"sort"_k, {formula([&](Arguments args252) mutable -> V {
                    V v_m = args252[0];
                    V v_n2 = args252[1];
                    return (v_m[V(0)] - v_n2[V(0)]);
                })});
                V sourceentry253 = v_cor;
                for(V entry253 : sourceentry253.each()){
                    verifyBudget();
                    V v_k = entry253;
                    v_pts.invoke(L"push"_k, {list({v_k[V(1)], v_k[V(2)]})});
                }
                v_pts.invoke(L"push"_k, {list({v_c[L"cx"_k], (v_c[L"cy"_k] - v_c[L"hh"_k])})});
                return v_pts;
            });
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args254) mutable -> V {
                V v_ctx = args254[0];
                V v_e2 = args254[1];
                V v_it3 = args254[2];
                V sourceentry255 = v_cells;
                for(V entry255 : sourceentry255.each()){
                    verifyBudget();
                    V v_c = entry255;
                    v_polyL({v_ctx, v_it3, (V(v_c[L"e"_k] <= V(0.001)) ? list({list({(v_c[L"cx"_k] - v_c[L"hw"_k]), (v_c[L"cy"_k] - v_c[L"hh"_k])}), list({(v_c[L"cx"_k] + v_c[L"hw"_k]), (v_c[L"cy"_k] - v_c[L"hh"_k])}), list({(v_c[L"cx"_k] + v_c[L"hw"_k]), (v_c[L"cy"_k] + v_c[L"hh"_k])}), list({(v_c[L"cx"_k] - v_c[L"hw"_k]), (v_c[L"cy"_k] + v_c[L"hh"_k])})}) : v_region({v_c}))});
                }
                return {};
            }));
            V v_fa = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            v_chainPost({v_it, formula([=](Arguments args256) mutable -> V {
                V v_env2 = args256[0];
                V v_it2 = args256[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V sourceentry258 = v_cells;
                    for(V entry258 : sourceentry258.each()){
                        verifyBudget();
                        V v_c = entry258;
                        if(V(v_c[L"e"_k] <= V(0.001))){
                            continue;
                        }
                        V v_ah = (v_a0 + ((v_sg * v_c[L"e"_k]) * v_TAU));
                        V v_glow = list({list({v_c[L"cx"_k], v_c[L"cy"_k]})});
                        V v_a = (v_fa * minimum({V(1), ((V(1) - v_c[L"e"_k]) * V(6))}));
                        for(V v_k = V(0); V(v_k <= V(5)); (v_k++)){
                            verifyBudget();
                            v_glow.invoke(L"push"_k, {v_P2({v_c, (v_ah - (((v_sg * minimum({(v_c[L"e"_k] * v_TAU), V(0.6)})) * v_k) / V(5)))})});
                        }
                        v_env2.invoke(L"poly"_k, {v_glow, v_acc, (V(0.22) * v_a), V(false)});
                        v_env2.invoke(L"line"_k, {list({list({v_c[L"cx"_k], v_c[L"cy"_k]}), v_P2({v_c, v_ah})}), v_acc, maximum({V(1.5), (v_sz * V(0.03))}), v_a, V(false)});
                        v_env2.invoke(L"circle"_k, {v_c[L"cx"_k], v_c[L"cy"_k], maximum({V(1.5), (v_sz * V(0.04))}), v_acc, V(nullptr), V(0), v_a, V(false)});
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"matrixOut"_k) = record({
        {L"name"_k, L"デジタル雨"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"glitch"_v},
        {L"outDur"_k, formula([=](Arguments args259) mutable -> V {
            V v_dur = args259[0];
            return root[L"clamp"_k]({(v_dur * V(0.42)), V(0.34), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args260) mutable -> V {
            V v_env = args260[0];
            V v_it = args260[1];
            V v_p = args260[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_sz = v_it[L"size"_k];
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_c0 = v_colOf({v_it});
            V v_bb = v_dBox({v_it, V(0)});
            V v_D = ((v_env[L"H"_k] - v_bb[L"y0"_k]) + (v_sz * V(1.2)));
            V v_head = (v_darkBg({v_env}) ? v_mixC({v_c0, L"#ffffff"_v, V(0.4)}) : v_c0);
            V v_Q = formula([=](Arguments args261) mutable -> V {
                V v_i = args261[0];
                return v_win({v_p, (root[L"r"_k]({v_seed, v_i, V(201)}) * V(0.9)), V(0.5)});
            });
            V v_rch = formula([=](Arguments args262) mutable -> V {
                V v_i = args262[0];
                V v_k = args262[1];
                return root[L"pool"_k]({L"half"_v})[(root[L"h"_k]({v_seed, v_i, v_k, V(std::floor(((v_step / V(2))).number())), V(202)}) % root[L"pool"_k]({L"half"_v})[L"length"_k])];
            });
            V v_fall = formula([=](Arguments args263) mutable -> V {
                V v_i = args263[0];
                V v_g = args263[1];
                V v_q = v_Q({v_i});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                V v_u = root[L"clamp"_k]({((v_q - V(0.22)) / V(0.78))});
                return record({{L"q"_k, v_q}, {L"u"_k, v_u}, {L"L"_k, (v_D * V(std::pow((v_u).number(), (V(1.7)).number())))}, {L"pitch"_k, ((v_g[L"h"_k] * v_sy0) * V(0.92))}});
            });
            V v_headFn = formula([=](Arguments args264) mutable -> V {
                V v_i = args264[0];
                V v_g = args264[1];
                V v_f = v_fall({v_i, v_g});
                if(V(!v_f)){
                    return V(nullptr);
                }
                if(V(v_f[L"q"_k] >= V(1))){
                    return v_HIDE;
                }
                V item265 = v_dirI({v_it, V(0), v_f[L"L"_k]});
                V v_dx = item265[0u];
                V v_dy = item265[1u];
                if(V(v_f[L"q"_k] < V(0.22))){
                    return (V(root[L"r"_k]({v_seed, v_i, v_step, V(203)}) < ((v_f[L"q"_k] / V(0.22)) + V(0.2))) ? record({{L"ch"_k, v_rch({v_i, V(0)})}, {L"color"_k, v_acc}}) : V(nullptr));
                }
                return record({{L"dx"_k, v_dx}, {L"dy"_k, v_dy}, {L"ch"_k, v_rch({v_i, V(0)})}, {L"color"_k, v_head}});
            });
            V v_trail = formula([=](Arguments args266) mutable -> V {
                V v_k = args266[0];
                return formula([=](Arguments args267) mutable -> V {
                    V v_i = args267[0];
                    V v_g = args267[1];
                    V v_f = v_fall({v_i, v_g});
                    if(([&](V t)->V{return bool(t) ? t : V(v_f[L"L"_k] < ((v_k * v_f[L"pitch"_k]) * V(0.6)));})(([&](V t)->V{return bool(t) ? t : V(v_f[L"q"_k] >= V(1));})(([&](V t)->V{return bool(t) ? t : V(v_f[L"q"_k] < V(0.22));})(V(!v_f))))){
                        return v_HIDE;
                    }
                    V item268 = v_dirI({v_it, V(0), (v_f[L"L"_k] - (v_k * v_f[L"pitch"_k]))});
                    V v_dx = item268[0u];
                    V v_dy = item268[1u];
                    return record({{L"dx"_k, v_dx}, {L"dy"_k, v_dy}, {L"ch"_k, v_rch({v_i, v_k})}, {L"color"_k, v_acc}, {L"a"_k, ((V(1) - (v_k / V(6))) * (V(1) - (V(0.5) * v_f[L"u"_k])))}});
                });
            });
            v_withCopies({v_it, v_headFn, list({v_trail({V(1)}), v_trail({V(2)}), v_trail({V(3)}), v_trail({V(4)}), v_trail({V(5)})})});
            return {};
        })}
    }));
    (v_X.at(L"tornadoOut"_k) = record({
        {L"name"_k, L"竜巻"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"scatter"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args269) mutable -> V {
            V v_dur = args269[0];
            return root[L"clamp"_k]({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args270) mutable -> V {
            V v_env = args270[0];
            V v_it = args270[1];
            V v_p = args270[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_dir = (v_cutBit({v_env, V(211)}) ? V(1) : (-V(1)));
            V v_single = v_isSingle({v_env, v_it});
            V v_W = v_env[L"W"_k];
            V v_bb = v_dBox({v_it, V(0)});
            V v_up = (v_bb[L"y1"_k] + (v_sz * V(1.8)));
            V v_lay = v_layOf({v_it});
            V v_cx = v_bb[L"cx"_k];
            V v_R0 = V(1);
            if(v_single){
                (v_cx = (v_W / V(2)));
                (v_R0 = (v_W * V(0.45)));
            }else{
                V sourceentry271 = v_lay;
                for(V entry271 : sourceentry271.each()){
                    verifyBudget();
                    V v_g = entry271;
                    (v_R0 = maximum({v_R0, V(std::abs(((v_toD({v_it, v_gCX({v_g, v_it}), v_gCY({v_g, v_it})})[V(0)] - v_cx)).number()))}));
                }
            }
            (v_R0 += (v_sz * V(0.3)));
            V v_orbit = formula([=](Arguments args272) mutable -> V {
                V v_X0 = args272[0];
                V v_i = args272[1];
                V v_q = args272[2];
                V v_hx = args272[3];
                V v_ox = (v_X0 - v_cx);
                V v_th0 = V(std::asin((root[L"clamp"_k]({(v_ox / v_R0), (-V(1)), V(1)})).number()));
                V v_r = root[L"r"_k]({v_seed, v_i, V(212)});
                V v_th = (v_th0 + ((((v_dir * V(3.141592653589793)) * (V(3.2) + v_r)) * v_q) * v_q));
                V v_lift = (((v_up * V(std::pow((v_q).number(), (V(2.2)).number()))) * (V(0.8) + (V(0.3) * v_r))) + (((v_sz * V(1.4)) * v_hx) * v_E[L"outCubic"_k]({v_q})));
                V v_R = (((v_R0 * (V(1) - (V(0.35) * v_E[L"outCubic"_k]({v_q})))) + (v_lift * V(0.25))) + ((v_sz * V(0.6)) * v_q));
                return record({{L"dx"_k, ((v_R * V(std::sin((v_th).number()))) - v_ox)}, {L"dy"_k, (-v_lift)}, {L"z"_k, V(std::cos((v_th).number()))}, {L"tilt"_k, (((-V(std::sin((v_th).number()))) * V(14)) * v_q)}});
            });
            V v_alpha = (V(1) - root[L"smooth"_k]({V(0.8), V(0.98), v_p}));
            if(v_single){
                V v_q = v_win({v_p, (root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])), V(213)}) * V(0.5)), V(0.25)});
                if(V(v_q <= V(0))){
                    return V{};
                }
                V v_o = v_orbit({v_it[L"x"_k], ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])), v_q, v_orderOf({v_env, v_it})({V(0), V(1)})});
                (v_it.at(L"x"_k) += v_o[L"dx"_k]);
                (v_it.at(L"y"_k) += v_o[L"dy"_k]);
                (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_o[L"tilt"_k]));
                (v_it.at(L"size"_k) *= (V(0.72) + (V(0.28) * v_o[L"z"_k])));
                (v_it.at(L"_m"_k) = V(nullptr));
                (v_it.at(L"alpha"_k) = ((([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(0.3) + ((V(0.7) * (v_o[L"z"_k] + V(1))) / V(2)))) * v_alpha));
                return V{};
            }
            v_addC({v_it, formula([=](Arguments args273) mutable -> V {
                V v_i = args273[0];
                V v_g = args273[1];
                V v_q = v_win({v_p, (root[L"r"_k]({v_seed, v_i, V(214)}) * V(0.5)), V(0.25)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                V item274 = v_toD({v_it, v_gCX({v_g, v_it}), v_gCY({v_g, v_it})});
                V v_X0 = item274[0u];
                V v_o = v_orbit({v_X0, v_i, v_q, (V(v_lay[L"N"_k] > V(1)) ? (v_i / (v_lay[L"N"_k] - V(1))) : V(0))});
                V item275 = v_dirI({v_it, v_o[L"dx"_k], v_o[L"dy"_k]});
                V v_dx = item275[0u];
                V v_dy = item275[1u];
                return record({{L"dx"_k, v_dx}, {L"dy"_k, v_dy}, {L"rot"_k, v_o[L"tilt"_k]}, {L"s"_k, (V(0.72) + (V(0.28) * v_o[L"z"_k]))}, {L"a"_k, ((V(0.3) + ((V(0.7) * (v_o[L"z"_k] + V(1))) / V(2))) * v_alpha)}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"rollUpOut"_k) = record({
        {L"name"_k, L"巻き取る"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args276) mutable -> V {
            V v_dur = args276[0];
            return root[L"clamp"_k]({(v_dur * V(0.4)), V(0.32), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args277) mutable -> V {
            V v_env = args277[0];
            V v_it = args277[1];
            V v_p = args277[2];
            V v_sz = v_it[L"size"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_rev = v_cutBit({v_env, V(221)});
            V v_single = v_isSingle({v_env, v_it});
            V v_c0 = v_colOf({v_it});
            V v_bg = v_env[L"sc"_k][L"bg"_k];
            V v_b = v_lBox({v_it, (v_sz * V(0.08))});
            V v_sx0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_a0 = (v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]);
            V v_a1 = (v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]);
            V v_c0x = (v_vert ? v_b[L"x0"_k] : v_b[L"y0"_k]);
            V v_c1x = (v_vert ? v_b[L"x1"_k] : v_b[L"y1"_k]);
            V v_Xr;
            V v_r0 = (v_sz * V(0.26));
            V v_e = v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_p / V(0.86))})});
            if(v_single){
                V v_X0 = ((v_env[L"W"_k] * V(0.03)) - v_it[L"x"_k]);
                V v_X1 = ((v_env[L"W"_k] * V(0.97)) - v_it[L"x"_k]);
                (v_Xr = (v_rev ? root[L"lerp"_k]({v_X1, v_X0, v_e}) : root[L"lerp"_k]({v_X0, v_X1, v_e})));
            }else{
                (v_Xr = (v_rev ? root[L"lerp"_k]({(v_a1 + v_r0), (v_a0 - (v_r0 * V(3))), v_e}) : root[L"lerp"_k]({(v_a0 - v_r0), (v_a1 + (v_r0 * V(3))), v_e})));
            }
            V v_rolled = (v_rev ? maximum({V(0), ((v_single ? ((v_env[L"W"_k] * V(0.97)) - v_it[L"x"_k]) : v_a1) - v_Xr)}) : maximum({V(0), (v_Xr - (v_single ? ((v_env[L"W"_k] * V(0.03)) - v_it[L"x"_k]) : v_a0))}));
            V v_r = (v_r0 * V(std::sqrt(((V(1) + (v_rolled / (v_sz * V(2))))).number())));
            V v_sg = (v_rev ? (-V(1)) : V(1));
            V v_edge = (v_Xr + (v_sg * v_r));
            v_addC({v_it, formula([=](Arguments args278) mutable -> V {
                V v_i = args278[0];
                V v_g = args278[1];
                V v_c = (v_vert ? v_gCY({v_g, v_it}) : v_gCX({v_g, v_it}));
                V v_hw = ((v_vert ? (v_g[L"h"_k] * v_sy0) : (v_g[L"w"_k] * v_sx0)) / V(2));
                V v_d = ((v_c - v_edge) * v_sg);
                if(V((v_d + v_hw) <= V(0))){
                    return v_HIDE;
                }
                V v_near = root[L"clamp"_k]({(V(1) - ((v_d - v_hw) / (v_r * V(2.6))))});
                if(V(v_near <= V(0))){
                    return V(nullptr);
                }
                V v_k = (V(1) - (V(0.55) * V(std::pow((v_near).number(), (V(1.6)).number()))));
                V v_nc = (v_c - ((v_sg * (V(1) - v_k)) * v_hw));
                V v_alongLocalX = (v_vert ? V(!V(!v_g[L"r90"_k])) : V(!v_g[L"r90"_k]));
                V v_kx = (v_alongLocalX ? v_k : V(1));
                V v_ky = (v_alongLocalX ? V(1) : v_k);
                V v_o = assign({record({{L"color"_k, v_mixC({v_c0, v_bg, (V(0.45) * v_near)})}, {L"sx"_k, v_kx}, {L"sy"_k, v_ky}}), (v_vert ? record({{L"dy"_k, (v_nc - v_c)}}) : record({{L"dx"_k, (v_nc - v_c)}}))});
                if(V((((v_nc - v_edge) * v_sg) - (v_k * v_hw)) < V(0))){
                    assign({v_o, (v_vert ? v_gclip({v_g, v_it, v_gCX({v_g, v_it}), v_nc, v_kx, v_ky, V(nullptr), (V(v_sg > V(0)) ? list({v_edge, V(100000)}) : list({(-V(100000)), v_edge}))}) : v_gclip({v_g, v_it, v_nc, v_gCY({v_g, v_it}), v_kx, v_ky, (V(v_sg > V(0)) ? list({v_edge, V(100000)}) : list({(-V(100000)), v_edge})), V(nullptr)}))});
                }
                return v_o;
            })});
            V v_fa = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.82), V(0.98), v_p})));
            V v_back = v_mixC({v_c0, v_bg, V(0.55)});
            V v_hi = v_mixC({v_c0, v_bg, V(0.25)});
            V v_lo = v_mixC({v_c0, v_bg, V(0.8)});
            if(V(v_fa <= V(0.01))){
                return V{};
            }
            v_chainPost({v_it, formula([=](Arguments args279) mutable -> V {
                V v_env2 = args279[0];
                V v_it2 = args279[1];
                v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V v_lift = v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_p - V(0.8)) / V(0.18))})});
                    V v_cm = ((v_c0x + v_c1x) / V(2));
                    V v_ext0 = root[L"lerp"_k]({(v_c0x - (v_sz * V(0.06))), v_cm, v_lift});
                    V v_ext1 = root[L"lerp"_k]({(v_c1x + (v_sz * V(0.06))), v_cm, v_lift});
                    V v_x0 = (v_Xr - (v_r * (V(1) - v_lift)));
                    V v_w = ((V(2) * v_r) * (V(1) - v_lift));
                    if(([&](V t)->V{return bool(t) ? t : V((v_ext1 - v_ext0) < V(0.3));})(V(v_w < V(0.3)))){
                        return V{};
                    }
                    V v_R = formula([=](Arguments args281) mutable -> V {
                        V v_s0 = args281[0];
                        V v_s1 = args281[1];
                        V v_col = args281[2];
                        V v_a = args281[3];
                        return (v_vert ? v_env2.invoke(L"rect"_k, {v_ext0, (v_x0 + (v_s0 * v_w)), (v_ext1 - v_ext0), ((v_s1 - v_s0) * v_w), v_col, v_a, V(false)}) : v_env2.invoke(L"rect"_k, {(v_x0 + (v_s0 * v_w)), v_ext0, ((v_s1 - v_s0) * v_w), (v_ext1 - v_ext0), v_col, v_a, V(false)}));
                    });
                    v_R({V(0), V(1), v_back, v_fa});
                    v_R({V(0.18), V(0.38), v_hi, v_fa});
                    v_R({V(0.72), V(1), v_lo, v_fa});
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"snakeOut"_k) = record({
        {L"name"_k, L"列になって去る"_v},
        {L"tags"_k, list({L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args282) mutable -> V {
            V v_dur = args282[0];
            return root[L"clamp"_k]({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args283) mutable -> V {
            V v_env = args283[0];
            V v_it = args283[1];
            V v_p = args283[2];
            V v_sz = v_it[L"size"_k];
            V v_rev = v_cutBit({v_env, V(231)});
            V v_n = (v_cutBit({v_env, V(232)}) ? V(1) : (-V(1)));
            V v_W = v_env[L"W"_k];
            V v_H = v_env[L"H"_k];
            V v_d = formula([=](Arguments args284) mutable -> V {
                V v_a2 = args284[0];
                V v_o = args284[1];
                V v_aEnd = args284[2];
                V v_R = args284[3];
                if(V(v_a2 <= v_aEnd)){
                    return list({v_a2, v_o, V(0)});
                }
                V v_s = (v_a2 - v_aEnd);
                V v_arc = ((v_R * V(3.141592653589793)) / V(2));
                if(V(v_s <= v_arc)){
                    V v_f = (v_s / v_R);
                    V v_ca = V(std::cos((v_f).number()));
                    V v_sa = V(std::sin((v_f).number()));
                    return list({((v_aEnd + (v_R * v_sa)) - ((v_n * v_sa) * v_o)), (((v_n * v_R) * (V(1) - v_ca)) + (v_ca * v_o)), ((v_n * v_f) / v_DEG)});
                }
                return list({((v_aEnd + v_R) - (v_n * v_o)), (v_n * ((v_R + v_s) - v_arc)), (v_n * V(90))});
            });
            V v_ease = formula([=](Arguments args285) mutable -> V {
                V v_x = args285[0];
                return (((V(0.35) * v_x) * v_x) + (V(0.65) * V(std::pow((v_x).number(), (V(2.4)).number()))));
            });
            if(v_isSingle({v_env, v_it})){
                V v_ux = (v_rev ? (-V(1)) : V(1));
                V v_aEnd = (v_rev ? ((-v_W) * V(0.1)) : (v_W * V(0.9)));
                V v_R = (minimum({v_W, v_H}) * V(0.2));
                V v_a = (v_it[L"x"_k] * v_ux);
                V v_o = ((v_it[L"y"_k] - (v_H / V(2))) * v_ux);
                V v_Dt = (((v_W * V(1.2)) + (v_R * V(2))) + (v_H * V(0.8)));
                V item286 = v_d({(v_a + (v_Dt * v_ease({v_p}))), v_o, v_aEnd, v_R});
                V v_na = item286[0u];
                V v_no = item286[1u];
                V v_rd = item286[2u];
                (v_it.at(L"x"_k) = (v_na * v_ux));
                (v_it.at(L"y"_k) = ((v_H / V(2)) + (v_no * v_ux)));
                (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_rd));
                return V{};
            }
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_b = v_lBox({v_it});
            V v_u = (v_vert ? list({V(0), V(1)}) : list({V(1), V(0)}));
            if(v_rev){
                (v_u = list({(-v_u[V(0)]), (-v_u[V(1)])}));
            }
            V v_v = list({(-v_u[V(1)]), v_u[V(0)]});
            V v_lay = v_layOf({v_it});
            V v_aMin = V(1000000000);
            V v_aMax = (-V(1000000000));
            V sourceentry287 = v_lay;
            for(V entry287 : sourceentry287.each()){
                verifyBudget();
                V v_g = entry287;
                V v_a = ((v_gCX({v_g, v_it}) * v_u[V(0)]) + (v_gCY({v_g, v_it}) * v_u[V(1)]));
                (v_aMin = minimum({v_aMin, v_a}));
                (v_aMax = maximum({v_aMax, v_a}));
            }
            V v_aEnd = (v_aMax + (v_sz * V(0.5)));
            V v_R = (v_sz * V(1.3));
            V v_oc = ((v_b[L"cx"_k] * v_v[V(0)]) + (v_b[L"cy"_k] * v_v[V(1)]));
            V v_Dt = (((v_aEnd - v_aMin) + (v_R * V(2))) + (maximum({v_W, v_H}) * V(0.75)));
            V v_trav = (v_Dt * v_ease({v_p}));
            v_addC({v_it, formula([=](Arguments args288) mutable -> V {
                V v_i = args288[0];
                V v_g = args288[1];
                V v_gx = v_gCX({v_g, v_it});
                V v_gy = v_gCY({v_g, v_it});
                V v_a = ((v_gx * v_u[V(0)]) + (v_gy * v_u[V(1)]));
                V v_o = (((v_gx * v_v[V(0)]) + (v_gy * v_v[V(1)])) - v_oc);
                V item289 = v_d({(v_a + v_trav), v_o, v_aEnd, v_R});
                V v_na = item289[0u];
                V v_no = item289[1u];
                V v_rd = item289[2u];
                V v_X2 = ((v_u[V(0)] * v_na) + (v_v[V(0)] * (v_no + v_oc)));
                V v_Y2 = ((v_u[V(1)] * v_na) + (v_v[V(1)] * (v_no + v_oc)));
                return record({{L"dx"_k, (v_X2 - v_gx)}, {L"dy"_k, (v_Y2 - v_gy)}, {L"rot"_k, v_rd}});
            })});
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"flutterOut"_k) = record({
        {L"name"_k, L"ひらひら落ちる"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args290) mutable -> V {
            V v_dur = args290[0];
            return root[L"clamp"_k]({(v_dur * V(0.48)), V(0.42), V(1)});
        })},
        {L"apply"_k, formula([=](Arguments args291) mutable -> V {
            V v_env = args291[0];
            V v_it = args291[1];
            V v_p = args291[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, V(0)});
            V v_D = ((v_env[L"H"_k] - v_bb[L"y0"_k]) + (v_sz * V(1.2)));
            V v_c0 = v_colOf({v_it});
            V v_back = v_mixC({v_c0, v_env[L"sc"_k][L"bg"_k], V(0.45)});
            v_addC({v_it, formula([=](Arguments args292) mutable -> V {
                V v_i = args292[0];
                V v_q = v_win({v_p, root[L"r"_k]({v_seed, v_i, V(241)}), V(0.5)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V v_ph = (root[L"r"_k]({v_seed, v_i, V(242)}) * v_TAU);
                V v_w = (V(7) + (V(4) * root[L"r"_k]({v_seed, v_i, V(243)})));
                V v_amp = minimum({V(1), (v_q * V(4))});
                V v_sway = (((V(std::sin((((v_q * v_w) + v_ph)).number())) * v_sz) * V(0.55)) * v_amp);
                V v_L = (v_D * ((V(0.25) * v_q) + (V(0.75) * V(std::pow((v_q).number(), (V(1.6)).number())))));
                V v_flip = V(std::cos((((v_q * (V(9) + (V(5) * root[L"r"_k]({v_seed, v_i, V(244)})))) + (v_ph * V(0.5)))).number()));
                V item293 = v_dirI({v_it, v_sway, v_L});
                V v_dx = item293[0u];
                V v_dy = item293[1u];
                V v_shiver = (V(v_q < V(0.08)) ? ((V(std::sin(((v_q * V(300))).number())) * V(6)) * (V(1) - (v_q / V(0.08)))) : V(0));
                return record({{L"dx"_k, v_dx}, {L"dy"_k, v_dy}, {L"rot"_k, (((V(std::cos((((v_q * v_w) + v_ph)).number())) * V(28)) * v_amp) + v_shiver)}, {L"sx"_k, root[L"lerp"_k]({V(1), v_flip, v_amp})}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(v_amp > V(0.5)) : t;})(V(v_flip < V(0))) ? v_back : V{})}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"rollOff"_k) = record({
        {L"name"_k, L"転がって去る"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"scatter"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args294) mutable -> V {
            V v_dur = args294[0];
            return root[L"clamp"_k]({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args295) mutable -> V {
            V v_env = args295[0];
            V v_it = args295[1];
            V v_p = args295[2];
            V v_dir = (v_cutBit({v_env, V(251)}) ? V(1) : (-V(1)));
            V v_sz = v_it[L"size"_k];
            V v_ord = v_orderOf({v_env, v_it});
            V v_sx0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V item296 = v_rightI({v_it});
            V v_rx = item296[0u];
            V v_ry = item296[1u];
            V item297 = v_downI({v_it});
            V v_dnx = item297[0u];
            V v_dny = item297[1u];
            v_addC({v_it, formula([=](Arguments args298) mutable -> V {
                V v_i = args298[0];
                V v_g = args298[1];
                V v_n = args298[2];
                V v_o = (V(v_dir > V(0)) ? (V(1) - v_ord({v_i, v_n})) : v_ord({v_i, v_n}));
                V v_q = v_win({v_p, v_o, V(0.45)});
                if(V(v_q <= V(0))){
                    return V(nullptr);
                }
                if(V(v_q >= V(1))){
                    return v_HIDE;
                }
                V item299 = v_toD({v_it, v_gCX({v_g, v_it}), v_gCY({v_g, v_it})});
                V v_gxD = item299[0u];
                V v_dist = (V(v_dir > V(0)) ? ((v_env[L"W"_k] - v_gxD) + (v_sz * V(1.3))) : (v_gxD + (v_sz * V(1.3))));
                V v_r = (maximum({(v_g[L"w"_k] * v_sx0), ((v_sz * v_sy0) * V(0.8))}) / V(2));
                V v_along = (v_dist * V(std::pow((v_q).number(), (V(1.7)).number())));
                V v_th = (v_along / v_r);
                V v_ph = (((v_th % (V(3.141592653589793) / V(2))) + (V(3.141592653589793) / V(2))) % (V(3.141592653589793) / V(2)));
                V v_rise = (v_r * ((V(1.4142135623730951) * V(std::cos(((v_ph - (V(3.141592653589793) / V(4)))).number()))) - V(1)));
                return record({{L"dx"_k, (((v_rx * v_dir) * v_along) - (v_dnx * v_rise))}, {L"dy"_k, (((v_ry * v_dir) * v_along) - (v_dny * v_rise))}, {L"rot"_k, ((v_dir * v_th) / v_DEG)}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"fanClose"_k) = record({
        {L"name"_k, L"扇を閉じる"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.8)},
        {L"outDur"_k, formula([=](Arguments args300) mutable -> V {
            V v_dur = args300[0];
            return root[L"clamp"_k]({(v_dur * V(0.44)), V(0.36), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args301) mutable -> V {
            V v_env = args301[0];
            V v_it = args301[1];
            V v_p = args301[2];
            V v_sz = v_it[L"size"_k];
            V v_rev = v_cutBit({v_env, V(261)});
            V v_bend = v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_p / V(0.3))})});
            V v_close = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_p - V(0.24)) / V(0.5))})});
            V v_fin = root[L"clamp"_k]({((v_p - V(0.72)) / V(0.28))});
            V v_fs = (V(1) - (V(0.75) * v_E[L"inQuad"_k]({v_fin})));
            V v_alpha = (V(1) - root[L"smooth"_k]({V(0.8), V(0.99), v_p}));
            V v_spin = (((v_rev ? V(1) : (-V(1))) * V(0.5)) * v_E[L"inQuad"_k]({v_fin}));
            V v_place = formula([=](Arguments args302) mutable -> V {
                V v_a = args302[0];
                V v_w = args302[1];
                V v_R = args302[2];
                V v_aLim = args302[3];
                V v_alT = (root[L"lerp"_k]({(v_a / v_R), v_aLim, v_close}) + v_spin);
                V v_rr = (v_R - v_w);
                return list({root[L"lerp"_k]({v_a, (V(std::sin((v_alT).number())) * v_rr), v_bend}), root[L"lerp"_k]({v_w, (v_R - (V(std::cos((v_alT).number())) * v_rr)), v_bend}), ((v_alT * v_bend) / v_DEG)});
            });
            if(v_isSingle({v_env, v_it})){
                V v_W = v_env[L"W"_k];
                V v_H = v_env[L"H"_k];
                V v_R = (v_W * V(0.55));
                V v_aLim = ((((v_rev ? V(1) : (-V(1))) * v_W) * V(0.45)) / v_R);
                V item303 = v_place({(v_it[L"x"_k] - (v_W / V(2))), (v_it[L"y"_k] - (v_H / V(2))), v_R, v_aLim});
                V v_na = item303[0u];
                V v_nw = item303[1u];
                V v_rd = item303[2u];
                V v_N = v_cutN({v_env});
                V v_lead = V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) == (v_rev ? (v_N - V(1)) : V(0)));
                (v_it.at(L"x"_k) = ((v_W / V(2)) + v_na));
                (v_it.at(L"y"_k) = ((v_H / V(2)) + v_nw));
                (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_rd));
                (v_it.at(L"size"_k) *= v_fs);
                (v_it.at(L"_m"_k) = V(nullptr));
                (v_it.at(L"alpha"_k) = ((([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_alpha) * (v_lead ? V(1) : (V(1) - root[L"smooth"_k]({V(0.55), V(0.95), v_close})))));
                return V{};
            }
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_b = v_lBox({v_it});
            V v_lay = v_layOf({v_it});
            V v_u = (v_vert ? list({V(0), V(1)}) : list({V(1), V(0)}));
            V v_v = list({(-v_u[V(1)]), v_u[V(0)]});
            V v_ac = ((v_b[L"cx"_k] * v_u[V(0)]) + (v_b[L"cy"_k] * v_u[V(1)]));
            V v_oc = ((v_b[L"cx"_k] * v_v[V(0)]) + (v_b[L"cy"_k] * v_v[V(1)]));
            V v_aMin = V(1000000000);
            V v_aMax = (-V(1000000000));
            V sourceentry304 = v_lay;
            for(V entry304 : sourceentry304.each()){
                verifyBudget();
                V v_g = entry304;
                V v_a = (((v_gCX({v_g, v_it}) * v_u[V(0)]) + (v_gCY({v_g, v_it}) * v_u[V(1)])) - v_ac);
                (v_aMin = minimum({v_aMin, v_a}));
                (v_aMax = maximum({v_aMax, v_a}));
            }
            V v_half = maximum({v_sz, ((v_aMax - v_aMin) / V(2))});
            V v_R = maximum({(v_sz * V(2)), (v_half * V(1.15))});
            V v_aLim = ((v_rev ? v_aMax : v_aMin) / v_R);
            v_addC({v_it, formula([=](Arguments args305) mutable -> V {
                V v_i = args305[0];
                V v_g = args305[1];
                V v_gx = v_gCX({v_g, v_it});
                V v_gy = v_gCY({v_g, v_it});
                V v_a = (((v_gx * v_u[V(0)]) + (v_gy * v_u[V(1)])) - v_ac);
                V item306 = v_place({v_a, (((v_gx * v_v[V(0)]) + (v_gy * v_v[V(1)])) - v_oc), v_R, v_aLim});
                V v_na = item306[0u];
                V v_nw = item306[1u];
                V v_rd = item306[2u];
                V v_lead = V(V(std::abs((((v_a / v_R) - v_aLim)).number())) < V(0.001));
                return record({{L"dx"_k, (((v_u[V(0)] * (v_na + v_ac)) + (v_v[V(0)] * (v_nw + v_oc))) - v_gx)}, {L"dy"_k, (((v_u[V(1)] * (v_na + v_ac)) + (v_v[V(1)] * (v_nw + v_oc))) - v_gy)}, {L"rot"_k, v_rd}, {L"s"_k, v_fs}, {L"a"_k, (v_alpha * (v_lead ? V(1) : (V(1) - root[L"smooth"_k]({V(0.55), V(0.95), v_close}))))}});
            })});
            return {};
        })}
    }));
    (v_X.at(L"rgbSplitOut"_k) = record({
        {L"name"_k, L"色分解"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"glitch"_v},
        {L"apply"_k, formula([=](Arguments args307) mutable -> V {
            V v_env = args307[0];
            V v_it = args307[1];
            V v_p = args307[2];
            V v_sc = v_env[L"sc"_k];
            V v_sz = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_dark = v_darkBg({v_env});
            V v_cols = list({([&](V t)->V{return bool(t) ? t : v_sc[L"accent"_k];})(v_sc[L"ghostA"_k]), ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"ghostB"_k]), v_sc[L"accent"_k]});
            V v_e = v_E[L"inCubic"_k]({v_p});
            V v_sp = (v_sz * (V(0.05) + (V(1.5) * v_e)));
            V v_dirs = list({list({(-V(1)), (-V(0.3))}), list({V(1), V(0.25)}), list({V(0.15), V(0.9)})});
            V v_a0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_ca = ((v_a0 * root[L"smooth"_k]({V(0), V(0.1), v_p})) * (V(1) - root[L"smooth"_k]({V(0.55), V(0.96), v_p})));
            (v_it.at(L"alpha"_k) = (v_a0 * (V(1) - root[L"smooth"_k]({V(0.05), V(0.35), v_p}))));
            v_chainPost({v_it, formula([=](Arguments args308) mutable -> V {
                V v_env2 = args308[0];
                V v_it2 = args308[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_ca <= V(0.01));})(V(v_env2[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                    verifyBudget();
                    V v_jx = (((root[L"rs"_k]({v_seed, v_step, v_k, V(271)}) * v_sz) * V(0.06)) * (V(0.3) + v_e));
                    V v_jy = ((root[L"rs"_k]({v_seed, v_step, v_k, V(272)}) * v_sz) * V(0.015));
                    V item309 = list({((v_dirs[v_k][V(0)] * v_sp) + v_jx), (((v_dirs[v_k][V(1)] * v_sp) * V(0.5)) + v_jy)});
                    V v_ox = item309[0u];
                    V v_oy = item309[1u];
                    root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, record({{L"x"_k, (v_it2[L"x"_k] + v_ox)}, {L"y"_k, (v_it2[L"y"_k] + v_oy)}, {L"size"_k, (v_it2[L"size"_k] * (V(1) + ((V(0.08) * v_k) * v_e)))}, {L"_m"_k, V(nullptr)}, {L"_lay"_k, V(nullptr)}, {L"color"_k, v_cols[v_k]}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"alpha"_k, (v_ca * (V(v_k == V(2)) ? V(0.8) : V(0.9)))}, {L"blend"_k, (v_dark ? L"screen"_v : L"multiply"_v)}, {L"fill"_k, V(true)}})})});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"shockOut"_k) = record({
        {L"name"_k, L"衝撃波"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"explode"_v},
        {L"apply"_k, formula([=](Arguments args310) mutable -> V {
            V v_env = args310[0];
            V v_it = args310[1];
            V v_p = args310[2];
            V v_sz = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_single = v_isSingle({v_env, v_it});
            V v_pre = (V(std::sin(((V(3.141592653589793) * root[L"clamp"_k]({(v_p / V(0.16))}))).number())) * (V(v_p < V(0.16)) ? V(1) : V(0)));
            V v_radial = record();
            V v_push = formula([=](Arguments args311) mutable -> V {
                V v_dd = args311[0];
                V v_i = args311[1];
                V v_passed = (v_radial[L"r"_k] - v_dd);
                if(V(v_passed <= V(0))){
                    return list({(((-v_pre) * v_sz) * V(0.08)), (V(1) - (V(0.05) * v_pre)), V(1), V(0)});
                }
                V v_k = (V(1) - V(std::exp((((-v_passed) / (v_sz * V(0.7)))).number())));
                return list({((v_sz * V(1.6)) * v_k), ((V(1) + (V(0.2) * V(std::exp((((-v_passed) / (v_sz * V(0.25)))).number())))) - (V(0.45) * root[L"smooth"_k]({V(0), (v_sz * V(2)), v_passed}))), (V(1) - root[L"smooth"_k]({(v_sz * V(0.15)), (v_sz * V(1.5)), v_passed})), ((root[L"rs"_k]({v_seed, v_i, V(281)}) * V(50)) * v_k)});
            });
            V v_r;
            V v_Rmax;
            V v_C;
            if(v_single){
                (v_C = list({(v_env[L"W"_k] / V(2)), (v_env[L"H"_k] / V(2))}));
                (v_Rmax = (V(std::hypot((v_env[L"W"_k]).number(), (v_env[L"H"_k]).number())) * V(0.55)));
                (v_r = (v_radial.at(L"r"_k) = (v_Rmax * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_p - V(0.12)) / V(0.88))})}))));
                V v_dx = (v_it[L"x"_k] - v_C[V(0)]);
                V v_dy = (v_it[L"y"_k] - v_C[V(1)]);
                V v_dd = ([&](V t)->V{return bool(t) ? t : V(1);})(V(std::hypot((v_dx).number(), (v_dy).number())));
                V item312 = v_push({v_dd, ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))});
                V v_m = item312[0u];
                V v_s = item312[1u];
                V v_a = item312[2u];
                V v_rt = item312[3u];
                (v_it.at(L"x"_k) += ((v_dx / v_dd) * v_m));
                (v_it.at(L"y"_k) += ((v_dy / v_dd) * v_m));
                (v_it.at(L"size"_k) *= maximum({V(0.05), v_s}));
                (v_it.at(L"_m"_k) = V(nullptr));
                (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_rt));
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_a));
                if(V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) != V(0))){
                    return V{};
                }
            }else{
                V v_b = v_lBox({v_it});
                (v_C = v_toD({v_it, v_b[L"cx"_k], v_b[L"cy"_k]}));
                (v_Rmax = ((V(std::hypot((v_b[L"w"_k]).number(), (v_b[L"h"_k]).number())) / V(2)) + (v_sz * V(1.8))));
                (v_r = (v_radial.at(L"r"_k) = (v_Rmax * v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_p - V(0.12)) / V(0.88))})}))));
                v_addC({v_it, formula([=](Arguments args313) mutable -> V {
                    V v_i = args313[0];
                    V v_g = args313[1];
                    V v_dx = (v_gCX({v_g, v_it}) - v_b[L"cx"_k]);
                    V v_dy = (v_gCY({v_g, v_it}) - v_b[L"cy"_k]);
                    V v_dd = ([&](V t)->V{return bool(t) ? t : V(1);})(V(std::hypot((v_dx).number(), (v_dy).number())));
                    V item314 = v_push({v_dd, v_i});
                    V v_m = item314[0u];
                    V v_s = item314[1u];
                    V v_a = item314[2u];
                    V v_rt = item314[3u];
                    return record({{L"dx"_k, ((v_dx / v_dd) * v_m)}, {L"dy"_k, ((v_dy / v_dd) * v_m)}, {L"s"_k, maximum({V(0.05), v_s})}, {L"a"_k, v_a}, {L"rot"_k, v_rt}});
                })});
            }
            if(([&](V t)->V{return bool(t) ? t : V(!v_primary({v_it}));})(V(v_r <= V(0.5)))){
                return V{};
            }
            V v_fa = (V(1) - root[L"smooth"_k]({V(0.3), V(1), v_p}));
            v_chainPost({v_it, formula([=](Arguments args315) mutable -> V {
                V v_env2 = args315[0];
                v_env2.invoke(L"circle"_k, {v_C[V(0)], v_C[V(1)], v_r, V(nullptr), v_acc, maximum({V(1.5), ((v_sz * V(0.09)) * v_fa)}), v_fa, V(false)});
                v_env2.invoke(L"circle"_k, {v_C[V(0)], v_C[V(1)], (v_r * V(0.82)), V(nullptr), v_acc, maximum({V(1), ((v_sz * V(0.025)) * v_fa)}), (v_fa * V(0.6)), V(false)});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"floodOut"_k) = record({
        {L"name"_k, L"水没"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args316) mutable -> V {
            V v_dur = args316[0];
            return root[L"clamp"_k]({(v_dur * V(0.4)), V(0.32), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args317) mutable -> V {
            V v_env = args317[0];
            V v_it = args317[1];
            V v_p = args317[2];
            V v_sz = v_it[L"size"_k];
            V v_t = v_env[L"ltb"_k];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_c0 = v_colOf({v_it});
            V v_single = v_isSingle({v_env, v_it});
            V v_H = v_env[L"H"_k];
            V v_bb = v_dBox({v_it, (v_sz * V(0.15))});
            V v_U = (v_single ? (v_H * V(0.12)) : v_sz);
            V v_A = (v_U * V(0.07));
            V v_e = v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_p / V(0.9))})});
            V v_Y = (v_single ? root[L"lerp"_k]({(v_H * V(0.74)), (v_H * V(0.24)), v_e}) : root[L"lerp"_k]({(v_bb[L"y1"_k] + (v_A * V(2))), (v_bb[L"y0"_k] - (v_A * V(3))), v_e}));
            V v_K = root[L"clamp"_k]({V(std::ceil(((v_bb[L"w"_k] / (v_U * V(0.12)))).number())), V(8), V(80)});
            V v_x0 = (v_bb[L"x0"_k] - (v_sz * V(0.2)));
            V v_x1 = (v_bb[L"x1"_k] + (v_sz * V(0.2)));
            V v_surf = list({});
            for(V v_k = V(0); V(v_k <= v_K); (v_k++)){
                verifyBudget();
                V v_x = root[L"lerp"_k]({v_x0, v_x1, (v_k / v_K)});
                v_surf.invoke(L"push"_k, {list({v_x, ((v_Y + (v_A * V(std::sin(((((v_x / v_U) * V(4.2)) + (v_t * V(5)))).number())))) + ((v_A * V(0.5)) * V(std::sin(((((v_x / v_U) * V(9.5)) - (v_t * V(7.3)))).number()))))})});
            }
            if(V(v_Y < (v_bb[L"y0"_k] - (v_A * V(2))))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            V v_above = formula([=](Arguments args318) mutable -> V {
                V v_ctx = args318[0];
                v_surf.invoke(L"forEach"_k, {formula([&](Arguments args319) mutable -> V {
                    V item320 = args319[0];
                    V v_x = item320[0u];
                    V v_y = item320[1u];
                    V v_k = args319[1];
                    return (v_k ? v_ctx.invoke(L"lineTo"_k, {v_x, v_y}) : v_ctx.invoke(L"moveTo"_k, {v_x, v_y}));
                })});
                v_ctx.invoke(L"lineTo"_k, {v_x1, ((-v_H) * V(2))});
                v_ctx.invoke(L"lineTo"_k, {v_x0, ((-v_H) * V(2))});
                v_ctx.invoke(L"closePath"_k);
                return {};
            });
            V v_below = formula([=](Arguments args321) mutable -> V {
                V v_ctx = args321[0];
                v_surf.invoke(L"forEach"_k, {formula([&](Arguments args322) mutable -> V {
                    V item323 = args322[0];
                    V v_x = item323[0u];
                    V v_y = item323[1u];
                    V v_k = args322[1];
                    return (v_k ? v_ctx.invoke(L"lineTo"_k, {v_x, v_y}) : v_ctx.invoke(L"moveTo"_k, {v_x, v_y}));
                })});
                v_ctx.invoke(L"lineTo"_k, {v_x1, (v_H * V(3))});
                v_ctx.invoke(L"lineTo"_k, {v_x0, (v_H * V(3))});
                v_ctx.invoke(L"closePath"_k);
                return {};
            });
            (v_it.at(L"clipFn"_k) = v_above);
            V v_a0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_uw = ((V(1) - root[L"smooth"_k]({V(0.3), V(0.95), v_p})) * V(0.5));
            V v_fa = (V(1) - root[L"smooth"_k]({V(0.82), V(0.98), v_p}));
            v_chainPost({v_it, formula([=](Arguments args324) mutable -> V {
                V v_env2 = args324[0];
                V v_it2 = args324[1];
                if(([&](V t)->V{return bool(t) ? V(v_env2[L"pass"_k] == L"main"_v) : t;})(V(v_uw > V(0.01)))){
                    V v_n = V(6);
                    V v_h = (v_bb[L"h"_k] + v_sz);
                    V v_out = list({});
                    for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                        verifyBudget();
                        V v_y = ((v_bb[L"y0"_k] - (v_sz * V(0.5))) + ((v_j * v_h) / v_n));
                        v_out.invoke(L"push"_k, {list({v_y, ((v_y + (v_h / v_n)) + V(0.4)), ((V(std::sin(((((v_y / v_sz) * V(7)) + (v_t * V(6)))).number())) * v_sz) * V(0.04))})});
                    }
                    root[L"drawFx"_k]({v_env2, v_copyOf({v_it2, record({{L"y"_k, (v_it2[L"y"_k] + (v_sz * V(0.05)))}, {L"alpha"_k, (v_a0 * v_uw)}, {L"color"_k, v_mixC({v_c0, v_acc, V(0.55)})}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"clipFn"_k, v_below}, {L"bands"_k, v_out}})})});
                }
                if(([&](V t)->V{return bool(t) ? t : V(v_fa <= V(0.01));})(V(v_env2[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                v_env2.invoke(L"line"_k, {v_surf, v_acc, maximum({V(4), (v_U * V(0.1))}), (V(0.15) * v_fa), V(false)});
                v_env2.invoke(L"line"_k, {v_surf, v_acc, maximum({V(1.5), (v_U * V(0.028))}), v_fa, V(false)});
                for(V v_j = V(0); V(v_j < V(7)); (v_j++)){
                    verifyBudget();
                    V v_x = root[L"lerp"_k]({v_x0, v_x1, root[L"r"_k]({(v_it2[L"seed"_k] | V(0)), v_j, V(291)})});
                    V v_ph = (((v_p * V(2.2)) + root[L"r"_k]({(v_it2[L"seed"_k] | V(0)), v_j, V(292)})) % V(1));
                    V v_y = ((v_Y + v_A) + (((V(1) - v_ph) * v_sz) * V(0.9)));
                    if(V(v_y > (v_bb[L"y1"_k] + (v_sz * V(0.3))))){
                        continue;
                    }
                    v_env2.invoke(L"circle"_k, {(v_x + ((V(std::sin((((v_ph * V(9)) + v_j)).number())) * v_sz) * V(0.03))), v_y, maximum({V(1), ((v_sz * V(0.03)) * (V(0.5) + v_ph))}), V(nullptr), v_acc, maximum({V(1), (v_sz * V(0.01))}), ((V(0.7) * v_fa) * (V(1) - (v_ph * V(0.5)))), V(false)});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"slashOut"_k) = record({
        {L"name"_k, L"一刀両断"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"slice"_v},
        {L"outDur"_k, formula([=](Arguments args325) mutable -> V {
            V v_dur = args325[0];
            return root[L"clamp"_k]({(v_dur * V(0.4)), V(0.32), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args326) mutable -> V {
            V v_env = args326[0];
            V v_it = args326[1];
            V v_p = args326[2];
            V v_sz = v_it[L"size"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_b = v_lBox({v_it, (v_sz * V(0.2))});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_tilt = ((v_cutBit({v_env, V(301)}) ? V(1) : (-V(1))) * (v_vert ? (V(16) + (V(8) * v_cutR({v_env, V(302)}))) : (V(7) + (V(5) * v_cutR({v_env, V(302)})))));
            V v_th = (((v_vert ? V(90) : V(0)) + v_tilt) * v_DEG);
            V v_d = list({V(std::cos((v_th).number())), V(std::sin((v_th).number()))});
            V v_n = list({(-v_d[V(1)]), v_d[V(0)]});
            V v_c = list({v_b[L"cx"_k], v_b[L"cy"_k]});
            V v_L = (V(std::hypot((v_b[L"w"_k]).number(), (v_b[L"h"_k]).number())) + (v_sz * V(4)));
            V v_halfL = formula([=](Arguments args327) mutable -> V {
                V v_sign = args327[0];
                V v_o = list({(v_c[V(0)] + ((v_n[V(0)] * v_sign) * v_L)), (v_c[V(1)] + ((v_n[V(1)] * v_sign) * v_L))});
                return list({list({(v_c[V(0)] - (v_d[V(0)] * v_L)), (v_c[V(1)] - (v_d[V(1)] * v_L))}), list({(v_c[V(0)] + (v_d[V(0)] * v_L)), (v_c[V(1)] + (v_d[V(1)] * v_L))}), list({(v_o[V(0)] + (v_d[V(0)] * v_L)), (v_o[V(1)] + (v_d[V(1)] * v_L))}), list({(v_o[V(0)] - (v_d[V(0)] * v_L)), (v_o[V(1)] - (v_d[V(1)] * v_L))})});
            });
            V v_lower = v_halfL({V(1)});
            V v_upper = v_halfL({(-V(1))});
            V v_down = (V(v_d[V(1)] > V(0)) ? v_d : list({(-v_d[V(0)]), (-v_d[V(1)])}));
            V v_fl = root[L"clamp"_k]({(v_p / V(0.12))});
            V v_gap = root[L"smooth"_k]({V(0.12), V(0.3), v_p});
            V v_v = root[L"clamp"_k]({((v_p - V(0.3)) / V(0.7))});
            V v_slide = (((v_sz * V(0.06)) * v_gap) + ((v_sz * V(2.2)) * v_E[L"inQuad"_k]({v_v})));
            V v_a0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V item328 = v_rot2({((v_down[V(0)] * v_slide) - (((v_n[V(0)] * v_sz) * V(0.05)) * v_gap)), ((v_down[V(1)] * v_slide) - (((v_n[V(1)] * v_sz) * V(0.05)) * v_gap)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
            V v_ux = item328[0u];
            V v_uy = item328[1u];
            V item329 = v_rot2({(((((-v_down[V(0)]) * v_sz) * V(0.35)) * v_E[L"inQuad"_k]({v_v})) + (((v_n[V(0)] * v_sz) * V(0.03)) * v_gap)), (((((-v_down[V(1)]) * v_sz) * V(0.35)) * v_E[L"inQuad"_k]({v_v})) + (v_n[V(1)] * (((v_sz * V(0.03)) * v_gap) + ((v_sz * V(0.5)) * v_E[L"inQuad"_k]({v_v}))))), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
            V v_lx = item329[0u];
            V v_ly = item329[1u];
            V v_X0 = v_it[L"x"_k];
            V v_Y0 = v_it[L"y"_k];
            (v_it.at(L"x"_k) = (v_X0 + v_lx));
            (v_it.at(L"y"_k) = (v_Y0 + v_ly));
            (v_it.at(L"alpha"_k) = (v_a0 * (V(1) - root[L"smooth"_k]({V(0.5), V(0.95), v_p}))));
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args330) mutable -> V {
                V v_ctx = args330[0];
                V v_e2 = args330[1];
                V v_it3 = args330[2];
                return v_polyL({v_ctx, v_it3, v_lower});
            }));
            V v_ua = (v_a0 * (V(1) - root[L"smooth"_k]({V(0.62), V(0.98), v_p})));
            v_chainPost({v_it, formula([=](Arguments args331) mutable -> V {
                V v_env2 = args331[0];
                V v_it2 = args331[1];
                root[L"drawFx"_k]({v_env2, v_copyOf({v_it2, record({
                    {L"x"_k, (v_X0 + v_ux)},
                    {L"y"_k, (v_Y0 + v_uy)},
                    {L"alpha"_k, v_ua},
                    {L"clipFn"_k, formula([=](Arguments args332) mutable -> V {
                        V v_ctx = args332[0];
                        V v_e3 = args332[1];
                        V v_it3 = args332[2];
                        return v_polyL({v_ctx, v_it3, v_upper});
                    })}
                })})});
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_fa = (V(1) - root[L"smooth"_k]({V(0.12), V(0.34), v_p}));
                if(V(v_fa <= V(0.01))){
                    return V{};
                }
                V v_ext = (((v_vert ? v_b[L"h"_k] : v_b[L"w"_k]) / V(2)) + (v_sz * V(0.9)));
                V v_P0 = list({(v_c[V(0)] - (v_d[V(0)] * v_ext)), (v_c[V(1)] - (v_d[V(1)] * v_ext))});
                V v_P1 = list({(v_c[V(0)] + (v_d[V(0)] * v_ext)), (v_c[V(1)] + (v_d[V(1)] * v_ext))});
                V v_st = v_cutBit({v_env2, V(303)});
                V v_A = (v_st ? v_P1 : v_P0);
                V v_B = (v_st ? v_P0 : v_P1);
                V v_e = v_E[L"outExpo"_k]({v_fl});
                V v_tail = root[L"smooth"_k]({V(0.08), V(0.3), v_p});
                V v_S = list({root[L"lerp"_k]({v_A[V(0)], v_B[V(0)], v_tail}), root[L"lerp"_k]({v_A[V(1)], v_B[V(1)], v_tail})});
                V v_T = list({root[L"lerp"_k]({v_A[V(0)], v_B[V(0)], v_e}), root[L"lerp"_k]({v_A[V(1)], v_B[V(1)], v_e})});
                v_inItem({v_env2, record({{L"x"_k, v_X0}, {L"y"_k, v_Y0}, {L"rot"_k, v_it2[L"rot"_k]}}), formula([=](Arguments ) mutable -> V {
                    v_env2.invoke(L"line"_k, {list({v_S, v_T}), v_acc, maximum({V(2), ((v_sz * V(0.09)) * v_fa)}), (V(0.35) * v_fa), V(false)});
                    v_env2.invoke(L"line"_k, {list({v_S, v_T}), v_acc, maximum({V(1.5), ((v_sz * V(0.03)) * v_fa)}), v_fa, V(false)});
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    }));
    auto* state_v_MOS_1 = pool->make(V{});
    (*state_v_MOS_1) = V(nullptr);
    (v_X.at(L"mosaicOut"_k) = record({
        {L"name"_k, L"モザイク"_v},
        {L"tags"_k, list({L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"glitch"_v},
        {L"apply"_k, formula([=](Arguments args334) mutable -> V {
            V v_env = args334[0];
            V v_it = args334[1];
            V v_p = args334[2];
            V v_sz = v_it[L"size"_k];
            V v_blk = (v_sz * (V(0.01) + (V(0.34) * V(std::pow((v_p).number(), (V(1.5)).number())))));
            if(V((v_blk * ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k])) < V(1.6))){
                return V{};
            }
            V v_a0 = ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
            V v_fade = (V(1) - root[L"smooth"_k]({V(0.55), V(0.97), v_p}));
            V v_bb = v_dBox({v_it, (v_sz * V(0.15))});
            (v_it.at(L"alpha"_k) = V(0));
            v_chainPost({v_it, formula([=](Arguments args335) mutable -> V {
                V v_env2 = args335[0];
                V v_it2 = args335[1];
                if(([&](V t)->V{return bool(t) ? t : V(kindOf(V(true)) == L"undefined"_v);})(V(v_env2[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                V v_b = v_blk;
                V v_ow = V(std::ceil(((v_bb[L"w"_k] / v_b)).number()));
                V v_oh = V(std::ceil(((v_bb[L"h"_k] / v_b)).number()));
                if(([&](V t)->V{return bool(t) ? t : V(v_oh > V(360));})(V(v_ow > V(360)))){
                    (v_b *= (maximum({v_ow, v_oh}) / V(360)));
                    (v_ow = V(std::ceil(((v_bb[L"w"_k] / v_b)).number())));
                    (v_oh = V(std::ceil(((v_bb[L"h"_k] / v_b)).number())));
                }
                V v_cv = ([&](V t)->V{return bool(t) ? t : ((*state_v_MOS_1) = makeCanvas());})((*state_v_MOS_1));
                if(([&](V t)->V{return bool(t) ? t : V(v_cv[L"height"_k] < (v_oh + V(2)));})(V(v_cv[L"width"_k] < (v_ow + V(2))))){
                    (v_cv.at(L"width"_k) = maximum({v_cv[L"width"_k], (v_ow + V(2)), V(64)}));
                    (v_cv.at(L"height"_k) = maximum({v_cv[L"height"_k], (v_oh + V(2)), V(64)}));
                }
                V v_c2 = v_cv.invoke(L"getContext"_k, {L"2d"_v});
                v_c2.invoke(L"setTransform"_k, {V(1), V(0), V(0), V(1), V(0), V(0)});
                (v_c2.at(L"globalAlpha"_k) = V(1));
                (v_c2.at(L"globalCompositeOperation"_k) = L"source-over"_v);
                (v_c2.at(L"filter"_k) = L"none"_v);
                v_c2.invoke(L"clearRect"_k, {V(0), V(0), (v_ow + V(2)), (v_oh + V(2))});
                v_c2.invoke(L"setTransform"_k, {(V(1) / v_b), V(0), V(0), (V(1) / v_b), ((-v_bb[L"x0"_k]) / v_b), ((-v_bb[L"y0"_k]) / v_b)});
                root[L"drawItem"_k]({assign({record(), v_env2, record({{L"ctx"_k, v_c2}, {L"scale"_k, (V(1) / v_b)}, {L"allowFilter"_k, V(false)}})}), v_copyOf({v_it2, record({{L"alpha"_k, (v_a0 * v_fade)}, {L"blur"_k, V(0)}, {L"shadow"_k, V(nullptr)}, {L"blend"_k, V(nullptr)}})})});
                V v_ctx = v_env2[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"imageSmoothingEnabled"_k) = V(false));
                v_ctx.invoke(L"drawImage"_k, {v_cv, V(0), V(0), v_ow, v_oh, v_bb[L"x0"_k], v_bb[L"y0"_k], (v_ow * v_b), (v_oh * v_b)});
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"scribbleOut"_k) = record({
        {L"name"_k, L"ぐしゃぐしゃ消し"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, formula([=](Arguments args336) mutable -> V {
            V v_dur = args336[0];
            return root[L"clamp"_k]({(v_dur * V(0.4)), V(0.32), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args337) mutable -> V {
            V v_env = args337[0];
            V v_it = args337[1];
            V v_p = args337[2];
            V v_sz = v_it[L"size"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_lines = v_lineExt({v_it});
            if(V(!v_lines[L"length"_k])){
                return V{};
            }
            V v_paths = v_lines.invoke(L"map"_k, {formula([&](Arguments args338) mutable -> V {
                V v_L = args338[0];
                V v_li = args338[1];
                V v_a0 = ((v_vert ? v_L[L"y0"_k] : v_L[L"x0"_k]) - (v_sz * V(0.15)));
                V v_a1 = ((v_vert ? v_L[L"y1"_k] : v_L[L"x1"_k]) + (v_sz * V(0.15)));
                V v_mid = (v_vert ? ((v_L[L"x0"_k] + v_L[L"x1"_k]) / V(2)) : ((v_L[L"y0"_k] + v_L[L"y1"_k]) / V(2)));
                V v_half = ((v_vert ? (v_L[L"x1"_k] - v_L[L"x0"_k]) : (v_L[L"y1"_k] - v_L[L"y0"_k])) / V(2));
                V v_len = (v_a1 - v_a0);
                V v_pts = list({});
                V v_P = formula([=](Arguments args339) mutable -> V {
                    V v_a = args339[0];
                    V v_o = args339[1];
                    return (v_vert ? list({(v_mid + v_o), v_a}) : list({v_a, (v_mid + v_o)}));
                });
                V v_a = v_a0;
                V v_k = V(0);
                while(([&](V t)->V{return bool(t) ? V(v_k < V(200)) : t;})(V(v_a < v_a1))){
                    verifyBudget();
                    V v_drift = ((V(std::sin(((((v_a / v_sz) * V(1.3)) + v_li)).number())) * v_half) * V(0.18));
                    v_pts.invoke(L"push"_k, {v_P({v_a, (v_drift + ((((v_k & V(1)) ? V(1) : (-V(1))) * v_half) * (V(0.8) + (V(0.45) * root[L"r"_k]({v_seed, v_li, v_k, V(312)})))))})});
                    (v_a += (v_sz * (V(0.14) + (V(0.2) * root[L"r"_k]({v_seed, v_li, v_k, V(311)})))));
                    (v_k++);
                }
                (v_a = v_a1);
                while(([&](V t)->V{return bool(t) ? V(v_k < V(400)) : t;})(V(v_a > v_a0))){
                    verifyBudget();
                    V v_drift = ((V(std::sin(((((v_a / v_sz) * V(2.1)) + (v_li * V(3)))).number())) * v_half) * V(0.25));
                    v_pts.invoke(L"push"_k, {v_P({v_a, (v_drift + ((((v_k & V(1)) ? V(1) : (-V(1))) * v_half) * (V(0.45) + (V(0.4) * root[L"r"_k]({v_seed, v_li, v_k, V(314)})))))})});
                    (v_a -= (v_sz * (V(0.2) + (V(0.25) * root[L"r"_k]({v_seed, v_li, v_k, V(313)})))));
                    (v_k++);
                }
                return v_pts;
            })});
            V v_dr = v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_p / V(0.58))})});
            V v_lw = ((v_sz * V(0.15)) * (V(1) - (V(0.7) * root[L"smooth"_k]({V(0.62), V(0.95), v_p}))));
            V v_sa = (V(1) - root[L"smooth"_k]({V(0.66), V(0.97), v_p}));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - root[L"smooth"_k]({V(0.45), V(0.75), v_p}))));
            v_chainPost({v_it, formula([=](Arguments args340) mutable -> V {
                V v_env2 = args340[0];
                V v_it2 = args340[1];
                if(([&](V t)->V{return bool(t) ? t : V(v_sa <= V(0.01));})(V(v_env2[L"pass"_k] != L"main"_v))){
                    return V{};
                }
                v_inItem({v_env2, v_it2, formula([=](Arguments args341) mutable -> V {
                    V v_ctx = args341[0];
                    v_ctx.invoke(L"save"_k);
                    (v_ctx.at(L"lineJoin"_k) = L"round"_v);
                    (v_ctx.at(L"lineCap"_k) = L"round"_v);
                    (v_ctx.at(L"strokeStyle"_k) = v_acc);
                    (v_ctx.at(L"lineWidth"_k) = maximum({V(1), v_lw}));
                    (v_ctx.at(L"globalAlpha"_k) = v_sa);
                    V sourceentry342 = v_paths;
                    for(V entry342 : sourceentry342.each()){
                        verifyBudget();
                        V v_pts = entry342;
                        V v_tot = V(0);
                        V v_seg = list({});
                        for(V v_k = V(1); V(v_k < v_pts[L"length"_k]); (v_k++)){
                            verifyBudget();
                            V v_s2 = V(std::hypot(((v_pts[v_k][V(0)] - v_pts[(v_k - V(1))][V(0)])).number(), ((v_pts[v_k][V(1)] - v_pts[(v_k - V(1))][V(1)])).number()));
                            v_seg.invoke(L"push"_k, {v_s2});
                            (v_tot += v_s2);
                        }
                        V v_rem = (v_tot * v_dr);
                        v_ctx.invoke(L"beginPath"_k);
                        v_ctx.invoke(L"moveTo"_k, {v_pts[V(0)][V(0)], v_pts[V(0)][V(1)]});
                        for(V v_k = V(1); ([&](V t)->V{return bool(t) ? V(v_rem > V(0)) : t;})(V(v_k < v_pts[L"length"_k])); (v_k++)){
                            verifyBudget();
                            V v_s2 = v_seg[(v_k - V(1))];
                            if(V(v_rem >= v_s2)){
                                v_ctx.invoke(L"lineTo"_k, {v_pts[v_k][V(0)], v_pts[v_k][V(1)]});
                            }else{
                                V v_f = (v_rem / v_s2);
                                v_ctx.invoke(L"lineTo"_k, {root[L"lerp"_k]({v_pts[(v_k - V(1))][V(0)], v_pts[v_k][V(0)], v_f}), root[L"lerp"_k]({v_pts[(v_k - V(1))][V(1)], v_pts[v_k][V(1)], v_f})});
                            }
                            (v_rem -= v_s2);
                        }
                        v_ctx.invoke(L"stroke"_k);
                    }
                    v_ctx.invoke(L"restore"_k);
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    }));
    (v_X.at(L"candleOut"_k) = record({
        {L"name"_k, L"吹き消す"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"drift"_v},
        {L"outDur"_k, formula([=](Arguments args343) mutable -> V {
            V v_dur = args343[0];
            return root[L"clamp"_k]({(v_dur * V(0.45)), V(0.38), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args344) mutable -> V {
            V v_env = args344[0];
            V v_it = args344[1];
            V v_p = args344[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_step = v_env[L"step"_k];
            V v_ord0 = v_orderOf({v_env, v_it});
            V v_dir = (v_cutBit({v_env, V(321)}) ? V(1) : (-V(1)));
            V v_ord = formula([=](Arguments args345) mutable -> V {
                V v_i = args345[0];
                V v_n = args345[1];
                return (V(v_dir > V(0)) ? v_ord0({v_i, v_n}) : (V(1) - v_ord0({v_i, v_n})));
            });
            V v_warm = v_mixC({v_colOf({v_it}), v_env[L"sc"_k][L"accent"_k], V(0.5)});
            V v_sub = v_env[L"sc"_k][L"sub"_k];
            V v_lay = v_layOf({v_it});
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_U = formula([=](Arguments args346) mutable -> V {
                V v_i = args346[0];
                V v_n = args346[1];
                return ((v_p - (v_ord({v_i, v_n}) * V(0.42))) / V(0.5));
            });
            v_addC({v_it, formula([=](Arguments args347) mutable -> V {
                V v_i = args347[0];
                V v_g = args347[1];
                V v_n = args347[2];
                V v_u = v_U({v_i, v_n});
                if(V(v_u <= V(0))){
                    return V(nullptr);
                }
                if(V(v_u >= V(0.45))){
                    return v_HIDE;
                }
                V v_lean = V(std::sin(((V(3.141592653589793) * minimum({V(1), (v_u / V(0.45))}))).number()));
                V v_fl = root[L"r"_k]({v_seed, v_i, v_step, V(322)});
                return record({{L"skew"_k, (((-v_dir) * V(22)) * v_lean)}, {L"dx"_k, (((v_dir * v_sz) * V(0.06)) * v_lean)}, {L"color"_k, v_warm}, {L"a"_k, (V(v_u > V(0.3)) ? ((V(1) - ((v_u - V(0.3)) / V(0.15))) * (V(v_fl < V(0.5)) ? V(1) : V(0.6))) : (V(0.65) + (V(0.35) * v_fl)))}, {L"s"_k, (V(1) + (V(0.04) * v_lean))}});
            })});
            v_chainPost({v_it, formula([=](Arguments args348) mutable -> V {
                V v_env2 = args348[0];
                V v_it2 = args348[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V item350 = v_dirI({v_it2, V(0), (-V(1))});
                    V v_ux = item350[0u];
                    V v_uy = item350[1u];
                    V item351 = v_dirI({v_it2, V(1), V(0)});
                    V v_rx = item351[0u];
                    V v_ry = item351[1u];
                    V sourceentry352 = v_lay;
                    for(V entry352 : sourceentry352.each()){
                        verifyBudget();
                        V v_g = entry352;
                        if(v_isSp({v_g[L"ch"_k]})){
                            continue;
                        }
                        V v_u = v_U({v_g[L"i"_k], v_lay[L"N"_k]});
                        if(([&](V t)->V{return bool(t) ? t : V(v_u >= V(1));})(V(v_u < V(0.36)))){
                            continue;
                        }
                        V v_age = ((v_u - V(0.36)) / V(0.64));
                        V v_tx = (v_gCX({v_g, v_it2}) + (((v_ux * v_g[L"h"_k]) * v_sy0) * V(0.4)));
                        V v_ty = (v_gCY({v_g, v_it2}) + (((v_uy * v_g[L"h"_k]) * v_sy0) * V(0.4)));
                        V v_pts = list({});
                        for(V v_k = V(0); V(v_k <= V(9)); (v_k++)){
                            verifyBudget();
                            V v_f = (v_k / V(9));
                            V v_h = ((v_sz * (V(0.25) + (V(1.3) * v_age))) * v_f);
                            V v_w = ((((V(std::sin(((((v_f * V(5)) + (v_age * V(7))) + v_g[L"i"_k])).number())) * v_sz) * V(0.09)) * v_f) + ((((v_dir * v_sz) * V(0.4)) * v_age) * v_f));
                            v_pts.invoke(L"push"_k, {list({((v_tx + (v_ux * v_h)) + (v_rx * v_w)), ((v_ty + (v_uy * v_h)) + (v_ry * v_w))})});
                        }
                        v_env2.invoke(L"line"_k, {v_pts, v_sub, maximum({V(1.2), ((v_sz * V(0.03)) * (V(1) - (v_age * V(0.5))))}), (V(0.9) * (V(1) - v_age)), V(false)});
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    }));
    V sourceentry353 = keys(v_X);
    for(V entry353 : sourceentry353.each()){
        verifyBudget();
        V v_k = entry353;
        V v_f = v_X[v_k][L"apply"_k];
        (v_X[v_k].at(L"apply"_k) = formula([=](Arguments args354) mutable -> V {
            V v_env = args354[0];
            V v_it = args354[1];
            V v_p = args354[2];
            V v_ctx = args354[3];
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
    (v_H.at(L"glowFlicker"_k) = record({
        {L"name"_k, L"灯火のゆらぎ"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.5)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args355) mutable -> V {
            V v_env = args355[0];
            V v_it = args355[1];
            V v_amt = args355[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_kk = minimum({V(1), v_k});
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_f = ((V(0.6) + (V(0.28) * root[L"noise1"_k]({(v_t * V(3.3)), v_seed}))) + (V(0.12) * root[L"noise1"_k]({(v_t * V(11)), (v_seed + V(5))})));
            V v_lvl = root[L"clamp"_k]({(v_f * (V(1) - (V(0.45) * root[L"smooth"_k]({V(0.35), V(0.8), root[L"noise1"_k]({(v_t * V(1.1)), (v_seed + V(9))})}))))});
            V v_glow = (v_darkBg({v_env}) ? v_mixC({v_env[L"sc"_k][L"accent"_k], L"#ffffff"_v, V(0.3)}) : v_env[L"sc"_k][L"accent"_k]);
            if(([&](V t)->V{return bool(t) ? V(!v_glyphBlur({v_it})) : t;})(([&](V t)->V{return bool(t) ? V(!v_it[L"extrude"_k]) : t;})(([&](V t)->V{return bool(t) ? V(!v_it[L"shadow"_k]) : t;})(V(v_env[L"pass"_k] == L"main"_v))))){
                (v_it.at(L"shadow"_k) = record({{L"color"_k, root[L"rgba"_k]({v_glow, (v_darkBg({v_env}) ? V(0.9) : V(0.6))})}, {L"blur"_k, ((v_sz * (V(0.06) + (V(0.3) * v_lvl))) * v_kk)}, {L"dx"_k, V(0)}, {L"dy"_k, ((((-v_sz) * V(0.02)) * v_lvl) * v_kk)}}));
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - ((V(0.16) * (V(1) - v_lvl)) * v_kk))));
            (v_it.at(L"color"_k) = v_mixC({v_colOf({v_it}), v_env[L"sc"_k][L"accent"_k], ((V(0.1) * v_lvl) * v_kk)}));
            v_addC({v_it, formula([=](Arguments args356) mutable -> V {
                V v_i = args356[0];
                V v_g = args356[1];
                V v_st = (V(1) + ((V(0.025) * v_k) * (V(0.5) + (V(0.5) * root[L"noise1"_k]({((v_t * V(6)) + (v_i * V(2.3))), (v_seed + v_i)})))));
                return (v_g[L"r90"_k] ? record({{L"sx"_k, v_st}}) : record({{L"sy"_k, v_st}, {L"dy"_k, ((((-(v_st - V(1))) * v_sz) * v_sy0) * V(0.5))}}));
            })});
            return {};
        })}
    }));
    (v_H.at(L"windGust"_k) = record({
        {L"name"_k, L"突風"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.5)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args357) mutable -> V {
            V v_env = args357[0];
            V v_it = args357[1];
            V v_amt = args357[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_cs = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_ord = v_orderOf({v_env, v_it});
            V v_cyc;
            V v_since;
            if(([&](V t)->V{return bool(t) ? v_env[L"beat"_k][L"len"_k] : t;})(v_env[L"beat"_k])){
                V v_L = v_env[L"beat"_k][L"len"_k];
                V v_bi = (v_env[L"beat"_k][L"index"_k] - V(1));
                (v_cyc = V(std::floor(((v_bi / V(4))).number())));
                (v_since = (((((v_bi % V(4)) + V(4)) % V(4)) * v_L) + v_env[L"beat"_k][L"since"_k]));
            }else{
                V v_per = V(2.2);
                V v_T = ((v_env[L"ltb"_k] - V(0.5)) - ((v_cs % V(5)) * V(0.06)));
                (v_cyc = V(std::floor(((v_T / v_per)).number())));
                (v_since = (v_T - (v_cyc * v_per)));
            }
            V v_dir = (V(root[L"r"_k]({v_cs, v_cyc, V(601)}) < V(0.5)) ? V(1) : (-V(1)));
            V v_str = (V(0.7) + (V(0.3) * root[L"r"_k]({v_cs, v_cyc, V(602)})));
            v_addC({v_it, formula([=](Arguments args358) mutable -> V {
                V v_i = args358[0];
                V v_g = args358[1];
                V v_n = args358[2];
                V v_tau = (v_since - ((V(v_dir > V(0)) ? v_ord({v_i, v_n}) : (V(1) - v_ord({v_i, v_n}))) * V(0.4)));
                if(([&](V t)->V{return bool(t) ? t : V(v_tau > V(1.7));})(V(v_tau <= V(0)))){
                    return V(nullptr);
                }
                V v_r = (V(v_tau < V(0.25)) ? root[L"smooth"_k]({V(0), V(0.25), v_tau}) : (V(v_tau < V(0.6)) ? (V(1) + (V(0.08) * V(std::sin((((v_tau - V(0.25)) * V(30))).number())))) : (V(std::cos((((v_tau - V(0.6)) * V(9))).number())) * V(std::exp((((-(v_tau - V(0.6))) * V(4))).number())))));
                return record({{L"dx"_k, (((((v_dir * v_sz) * V(0.12)) * v_r) * v_k) * v_str)}, {L"skew"_k, (((((-v_dir) * V(18)) * v_r) * v_k) * v_str)}, {L"rot"_k, ((((v_dir * V(3)) * v_r) * v_k) * v_str)}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"dangle"_k) = record({
        {L"name"_k, L"ぶら下がり"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.5)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args359) mutable -> V {
            V v_env = args359[0];
            V v_it = args359[1];
            V v_amt = args359[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            v_addC({v_it, formula([=](Arguments args360) mutable -> V {
                V v_i = args360[0];
                V v_g = args360[1];
                V v_w = (v_TAU * (V(0.5) + (V(0.28) * root[L"r"_k]({v_seed, v_i, V(611)}))));
                V v_ph = (root[L"r"_k]({v_seed, v_i, V(612)}) * v_TAU);
                V v_th = ((((V(6.5) * V(std::sin((((v_w * v_t) + v_ph)).number()))) + (V(1.6) * V(std::sin(((((v_w * V(2.7)) * v_t) + (v_ph * V(2)))).number())))) * v_k) * v_DEG);
                V v_hh = (((v_vert ? v_g[L"h"_k] : v_sz) * v_sy0) / V(2));
                return record({{L"dx"_k, ((-v_hh) * V(std::sin((v_th).number())))}, {L"dy"_k, (v_hh * (V(std::cos((v_th).number())) - V(1)))}, {L"rot"_k, (v_th / v_DEG)}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"eqBounce"_k) = record({
        {L"name"_k, L"音圧で伸びる"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.5)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args361) mutable -> V {
            V v_env = args361[0];
            V v_it = args361[1];
            V v_amt = args361[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_c0 = v_colOf({v_it});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_base = (V((v_env[L"energy"_k]).present()) ? root[L"clamp"_k]({(v_env[L"energy"_k] * V(1.2))}) : (v_env[L"beat"_k] ? (V(0.25) + (V(0.75) * V(std::exp((((-v_env[L"beat"_k][L"since"_k]) * V(7))).number())))) : (V(0.45) + (V(0.4) * root[L"noise1"_k]({(v_t * V(2.6)), v_seed})))));
            V v_mi = ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]));
            v_addC({v_it, formula([=](Arguments args362) mutable -> V {
                V v_i = args362[0];
                V v_g = args362[1];
                V v_band = root[L"clamp"_k]({((v_base * (V(0.3) + (V(0.7) * (V(0.5) + (V(0.5) * root[L"noise1"_k]({((v_t * V(6.5)) + ((v_i + v_mi) * V(1.9))), (v_seed + V(3))})))))) * V(1.15))});
                V v_st = (V(1) + ((V(0.32) * v_band) * v_k));
                V v_col = (V(v_band > V(0.72)) ? v_mixC({v_c0, v_acc, ((((v_band - V(0.72)) / V(0.28)) * V(0.7)) * minimum({V(1), v_k}))}) : V{});
                if(v_vert){
                    return (v_g[L"r90"_k] ? record({{L"sy"_k, v_st}, {L"color"_k, v_col}}) : record({{L"sx"_k, v_st}, {L"color"_k, v_col}}));
                }
                return record({{L"sy"_k, v_st}, {L"dy"_k, ((((-(v_st - V(1))) * v_sz) * v_sy0) * V(0.5))}, {L"color"_k, v_col}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"flashBox"_k) = record({
        {L"name"_k, L"拍で反転"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.4)},
        {L"ae"_k, L"glitchtick"_v},
        {L"apply"_k, formula([=](Arguments args363) mutable -> V {
            V v_env = args363[0];
            V v_it = args363[1];
            V v_amt = args363[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.35))){
                return V{};
            }
            V v_len = v_beatLen({v_env, V(0.62)});
            V v_since = v_beatSince({v_env, V(0.62)});
            V v_idx = v_beatIdx({v_env, V(0.62)});
            V v_u = (v_since / (v_len * V(0.6)));
            if(V(v_u >= V(1))){
                return V{};
            }
            V v_N = v_cutN({v_env});
            V v_lay = v_layOf({v_it});
            V v_vis = v_lay.invoke(L"filter"_k, {formula([&](Arguments args364) mutable -> V {
                V v_g = args364[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            if(V(!v_vis[L"length"_k])){
                return V{};
            }
            V v_pick = (root[L"h"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), v_idx, V(621)}) % v_N);
            V v_g;
            if(v_isSingle({v_env, v_it})){
                if(V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) != v_pick)){
                    return V{};
                }
                (v_g = v_vis[V(0)]);
            }else{
                (v_g = v_vis[(v_pick % v_vis[L"length"_k])]);
            }
            V v_pop = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_u / V(0.18))}), V(2.2)});
            V v_sz = v_it[L"size"_k];
            V v_sx0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_bg = (root[L"fitContrast"_k] ? root[L"fitContrast"_k]({v_env[L"sc"_k][L"bg"_k], v_acc, V(2.5)}) : v_env[L"sc"_k][L"bg"_k]);
            v_addC({v_it, formula([=](Arguments args365) mutable -> V {
                V v_i = args365[0];
                return (V(v_i == v_g[L"i"_k]) ? record({{L"color"_k, v_bg}, {L"s"_k, (V(1) + (V(0.05) * (V(1) - v_u)))}}) : V(nullptr));
            })});
            v_chainPre({v_it, formula([=](Arguments args366) mutable -> V {
                V v_env2 = args366[0];
                V v_it2 = args366[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_inItem({v_env2, v_it2, formula([=](Arguments ) mutable -> V {
                    V v_w = (((v_vert ? (v_sz * v_sx0) : (v_g[L"w"_k] * v_sx0)) * V(1.06)) * v_pop);
                    V v_h = (((v_vert ? (v_g[L"h"_k] * v_sy0) : (v_sz * v_sy0)) * V(1.06)) * v_pop);
                    v_env2.invoke(L"rect"_k, {(v_gCX({v_g, v_it2}) - (v_w / V(2))), (v_gCY({v_g, v_it2}) - (v_h / V(2))), v_w, v_h, v_acc, V(1), V(false)});
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    }));
    (v_H.at(L"glintSweep"_k) = record({
        {L"name"_k, L"光沢"_v},
        {L"tags"_k, list({L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.5)},
        {L"ae"_k, L"still"_v},
        {L"apply"_k, formula([=](Arguments args368) mutable -> V {
            V v_env = args368[0];
            V v_it = args368[1];
            V v_amt = args368[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(V(v_k < V(0.05)))){
                return V{};
            }
            V v_per = V(2.4);
            V v_T = ((v_env[L"ltb"_k] - V(0.5)) - (([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])) * V(0.04)));
            V v_u = ((((v_T % v_per) + v_per) % v_per) / V(0.75));
            if(V(v_u >= V(1))){
                return V{};
            }
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, (v_sz * V(0.2))});
            V v_c0 = v_colOf({v_it});
            V v_gc = (V(root[L"lum"_k]({v_c0}) > V(0.72)) ? v_env[L"sc"_k][L"accent"_k] : v_mixC({v_c0, L"#ffffff"_v, V(0.85)}));
            V v_bw = (v_sz * V(0.34));
            V v_sl = (v_bb[L"h"_k] * V(0.45));
            V v_x = root[L"lerp"_k]({((v_bb[L"x0"_k] - v_bw) - v_sl), ((v_bb[L"x1"_k] + v_bw) + v_sl), v_E[L"inOutSine"_k]({v_u})});
            V v_a = (minimum({V(1), v_k}) * V(0.9));
            v_chainPost({v_it, formula([=](Arguments args369) mutable -> V {
                V v_env2 = args369[0];
                V v_it2 = args369[1];
                V v_ctx = v_env2[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                V v_band = formula([=](Arguments args370) mutable -> V {
                    V v_x0 = args370[0];
                    V v_w = args370[1];
                    v_ctx.invoke(L"moveTo"_k, {(v_x0 + v_sl), v_bb[L"y0"_k]});
                    v_ctx.invoke(L"lineTo"_k, {((v_x0 + v_sl) + v_w), v_bb[L"y0"_k]});
                    v_ctx.invoke(L"lineTo"_k, {((v_x0 - v_sl) + v_w), v_bb[L"y1"_k]});
                    v_ctx.invoke(L"lineTo"_k, {(v_x0 - v_sl), v_bb[L"y1"_k]});
                    v_ctx.invoke(L"closePath"_k);
                    return {};
                });
                v_band({(v_x - (v_bw / V(2))), v_bw});
                v_band({(v_x + (v_bw * V(0.75))), (v_bw * V(0.28))});
                v_ctx.invoke(L"clip"_k);
                root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, record({{L"color"_k, v_gc}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_it2[L"alpha"_k]) * v_a)}})})});
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return {};
        })}
    }));
    (v_H.at(L"flipSwap"_k) = record({
        {L"name"_k, L"時々裏返る"_v},
        {L"tags"_k, list({L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.4)},
        {L"ae"_k, L"glitchtick"_v},
        {L"apply"_k, formula([=](Arguments args371) mutable -> V {
            V v_env = args371[0];
            V v_it = args371[1];
            V v_amt = args371[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.5))){
                return V{};
            }
            V v_cs = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_per = V(1.6);
            V v_T = (v_env[L"ltb"_k] - V(0.45));
            V v_cyc = V(std::floor(((v_T / v_per)).number()));
            V v_u = ((v_T - (v_cyc * v_per)) / V(0.95));
            if(V(v_u >= V(1))){
                return V{};
            }
            V v_N = v_cutN({v_env});
            V v_lay = v_layOf({v_it});
            V v_vis = v_lay.invoke(L"filter"_k, {formula([&](Arguments args372) mutable -> V {
                V v_g = args372[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            if(V(!v_vis[L"length"_k])){
                return V{};
            }
            V v_pick = (root[L"h"_k]({v_cs, v_cyc, V(631)}) % v_N);
            V v_gi;
            if(v_isSingle({v_env, v_it})){
                if(V(round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) != v_pick)){
                    return V{};
                }
                (v_gi = v_vis[V(0)][L"i"_k]);
            }else{
                (v_gi = v_vis[(v_pick % v_vis[L"length"_k])][L"i"_k]);
            }
            V v_ch = root[L"pool"_k]({L"kana"_v})[(root[L"h"_k]({v_cs, v_cyc, V(632)}) % root[L"pool"_k]({L"kana"_v})[L"length"_k])];
            V v_acc = v_env[L"sc"_k][L"accent"_k];
            V v_sx;
            V v_alt;
            if(V(v_u < V(0.18))){
                (v_sx = V(std::cos(((((v_u / V(0.18)) * V(3.141592653589793)) / V(2))).number())));
                (v_alt = V(false));
            }else{
                if(V(v_u < V(0.36))){
                    (v_sx = V(std::sin((((((v_u - V(0.18)) / V(0.18)) * V(3.141592653589793)) / V(2))).number())));
                    (v_alt = V(true));
                }else{
                    if(V(v_u < V(0.64))){
                        (v_sx = V(1));
                        (v_alt = V(true));
                    }else{
                        if(V(v_u < V(0.82))){
                            (v_sx = V(std::cos((((((v_u - V(0.64)) / V(0.18)) * V(3.141592653589793)) / V(2))).number())));
                            (v_alt = V(true));
                        }else{
                            (v_sx = V(std::sin((((((v_u - V(0.82)) / V(0.18)) * V(3.141592653589793)) / V(2))).number())));
                            (v_alt = V(false));
                        }
                    }
                }
            }
            (v_sx = maximum({V(0.02), v_sx}));
            v_addC({v_it, formula([=](Arguments args373) mutable -> V {
                V v_i = args373[0];
                V v_g = args373[1];
                return (V(v_i == v_gi) ? assign({(v_g[L"r90"_k] ? record({{L"sy"_k, v_sx}}) : record({{L"sx"_k, v_sx}})), (v_alt ? record({{L"ch"_k, v_ch}, {L"color"_k, v_acc}}) : V(nullptr))}) : V(nullptr));
            })});
            return {};
        })}
    }));
    (v_H.at(L"shadowSway"_k) = record({
        {L"name"_k, L"影が揺れる"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.5)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args374) mutable -> V {
            V v_env = args374[0];
            V v_it = args374[1];
            V v_amt = args374[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"pass"_k] != L"main"_v);})(([&](V t)->V{return bool(t) ? t : v_it[L"extrude"_k];})(V(v_k < V(0.01))))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_ang = ((V(60) + (V(45) * V(std::sin(((((v_t * v_TAU) / V(5.5)) + (v_seed % V(10)))).number())))) * v_DEG);
            V v_L = ((v_sz * (V(0.12) + (V(0.05) * V(std::sin(((((v_t * v_TAU) / V(3.3)) + V(1))).number()))))) * minimum({V(1.3), v_k}));
            V v_col = (v_darkBg({v_env}) ? v_mixC({v_env[L"sc"_k][L"bg"_k], v_env[L"sc"_k][L"accent"_k], V(0.42)}) : v_mixC({v_env[L"sc"_k][L"bg"_k], v_colOf({v_it}), V(0.3)}));
            (v_it.at(L"extrude"_k) = record({{L"n"_k, V(12)}, {L"dx"_k, (V(std::cos((v_ang).number())) * v_L)}, {L"dy"_k, (V(std::sin((v_ang).number())) * v_L)}, {L"color"_k, v_col}, {L"fade"_k, V(true)}, {L"a"_k, V(0.9)}}));
            return {};
        })}
    }));
    (v_H.at(L"magnetJiggle"_k) = record({
        {L"name"_k, L"磁力"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.4)},
        {L"ae"_k, L"jitter"_v},
        {L"apply"_k, formula([=](Arguments args375) mutable -> V {
            V v_env = args375[0];
            V v_it = args375[1];
            V v_amt = args375[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_step = v_env[L"step"_k];
            V v_Mx;
            V v_My;
            V v_toItem = V(nullptr);
            if(v_isSingle({v_env, v_it})){
                V v_W = v_env[L"W"_k];
                V v_H = v_env[L"H"_k];
                V item376 = list({((v_W / V(2)) + ((V(std::sin((((v_t * V(0.9)) + (v_env[L"cut"_k][L"seed"_k] % V(9)))).number())) * v_W) * V(0.36))), ((v_H / V(2)) + ((V(std::sin((((v_t * V(1.7)) + V(1))).number())) * v_H) * V(0.12)))});
                V v_X2 = item376[0u];
                V v_Y2 = item376[1u];
                ([&]()->V{
                    V item377 = v_toL({v_it, v_X2, v_Y2});
                    v_Mx = item377[0u];
                    v_My = item377[1u];
                return {}; }());
                (v_toItem = V(true));
            }else{
                V v_b = v_lBox({v_it});
                (v_Mx = (v_b[L"cx"_k] + ((V(std::sin((((v_t * V(0.9)) + (v_seed % V(9)))).number())) * v_b[L"w"_k]) * V(0.5))));
                (v_My = (v_b[L"cy"_k] + ((V(std::sin((((v_t * V(1.7)) + V(1))).number())) * v_b[L"h"_k]) * V(0.9))));
            }
            v_addC({v_it, formula([=](Arguments args378) mutable -> V {
                V v_i = args378[0];
                V v_g = args378[1];
                V v_gx = (v_toItem ? V(0) : v_gCX({v_g, v_it}));
                V v_gy = (v_toItem ? V(0) : v_gCY({v_g, v_it}));
                V v_vx = (v_Mx - v_gx);
                V v_vy = (v_My - v_gy);
                V v_d = ([&](V t)->V{return bool(t) ? t : V(1);})(V(std::hypot((v_vx).number(), (v_vy).number())));
                V v_f = (V(1) / (V(1) + V(std::pow(((v_d / (v_sz * V(1.1)))).number(), (V(2)).number()))));
                V v_pull = (((v_sz * V(0.2)) * v_f) * v_k);
                V v_buzz = (V(v_f > V(0.35)) ? ((((root[L"rs"_k]({v_seed, v_step, v_i, V(641)}) * v_sz) * V(0.014)) * v_k) * v_f) : V(0));
                return record({{L"dx"_k, (((v_vx / v_d) * v_pull) + v_buzz)}, {L"dy"_k, ((v_vy / v_d) * v_pull)}, {L"rot"_k, ((((v_vx / v_d) * V(7)) * v_f) * v_k)}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"typeRattle"_k) = record({
        {L"name"_k, L"タイプの震え"_v},
        {L"tags"_k, list({L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.5)},
        {L"ae"_k, L"jitter"_v},
        {L"apply"_k, formula([=](Arguments args379) mutable -> V {
            V v_env = args379[0];
            V v_it = args379[1];
            V v_amt = args379[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_idx = v_beatIdx({v_env, V(0.45)});
            V v_since = v_beatSince({v_env, V(0.45)});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_kk = minimum({V(1), v_k});
            v_addC({v_it, formula([=](Arguments args380) mutable -> V {
                V v_i = args380[0];
                V v_ep = (-V(1));
                for(V v_b = v_idx; V(v_b > (v_idx - V(7))); (v_b--)){
                    verifyBudget();
                    if(V(root[L"r"_k]({v_seed, v_b, v_i, V(651)}) < V(0.3))){
                        (v_ep = v_b);
                        break;
                    }
                }
                V v_hit = (([&](V t)->V{return bool(t) ? V(v_since < V(0.1)) : t;})(V(v_ep == v_idx)) ? (V(1) - (v_since / V(0.1))) : V(0));
                return record({{L"dy"_k, ((((root[L"rs"_k]({v_seed, v_ep, v_i, V(652)}) * v_sz) * V(0.045)) * v_k) + (((v_hit * v_sz) * V(0.04)) * v_k))}, {L"dx"_k, (((root[L"rs"_k]({v_seed, v_ep, v_i, V(655)}) * v_sz) * V(0.01)) * v_k)}, {L"rot"_k, ((root[L"rs"_k]({v_seed, v_ep, v_i, V(653)}) * V(3.2)) * v_k)}, {L"a"_k, ((V(1) - ((V(0.2) * root[L"r"_k]({v_seed, v_ep, v_i, V(654)})) * v_kk)) - ((V(0.15) * v_hit) * v_kk))}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"focusRack"_k) = record({
        {L"name"_k, L"ピント送り"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.5)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args381) mutable -> V {
            V v_env = args381[0];
            V v_it = args381[1];
            V v_amt = args381[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_ord = v_orderOf({v_env, v_it});
            V v_t = v_env[L"ltb"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_kk = minimum({V(1), v_k});
            V v_fpos = (V(0.5) + (V(0.62) * V(std::sin(((((v_t * v_TAU) / V(4.6)) + ((v_env[L"cut"_k][L"seed"_k] | V(0)) % V(7)))).number()))));
            V v_maxB = (([&](V t)->V{return bool(t) ? V(!v_it[L"extrude"_k]) : t;})(([&](V t)->V{return bool(t) ? v_env[L"allowFilter"_k] : t;})(V(v_env[L"pass"_k] == L"main"_v))) ? (minimum({(v_sz * V(0.065)), V(18)}) * v_kk) : V(0));
            v_addC({v_it, formula([=](Arguments args382) mutable -> V {
                V v_i = args382[0];
                V v_g = args382[1];
                V v_n = args382[2];
                V v_df = root[L"clamp"_k]({((V(std::abs(((v_ord({v_i, v_n}) - v_fpos)).number())) - V(0.1)) / V(0.5))});
                if(V(v_df <= V(0))){
                    return V(nullptr);
                }
                return record({{L"blur"_k, ((v_maxB * v_df) * v_df)}, {L"a"_k, (V(1) - ((V(0.28) * v_df) * v_kk))}, {L"s"_k, (V(1) + ((V(0.035) * v_df) * v_k))}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"pluckString"_k) = record({
        {L"name"_k, L"弦の振動"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.4)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args383) mutable -> V {
            V v_env = args383[0];
            V v_it = args383[1];
            V v_amt = args383[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_tau;
            if(([&](V t)->V{return bool(t) ? v_env[L"beat"_k][L"len"_k] : t;})(v_env[L"beat"_k])){
                (v_tau = (((((v_env[L"beat"_k][L"index"_k] % V(4)) + V(4)) % V(4)) * v_env[L"beat"_k][L"len"_k]) + v_env[L"beat"_k][L"since"_k]));
            }else{
                V v_per = V(2.4);
                (v_tau = ((((v_env[L"ltb"_k] - V(0.45)) % v_per) + v_per) % v_per));
            }
            V v_sz = v_it[L"size"_k];
            V v_A = ((((v_sz * V(0.18)) * v_k) * V(std::exp((((-v_tau) * V(1.7))).number()))) * minimum({V(1), (v_tau / V(0.04))}));
            if(V(v_A < V(0.3))){
                return V{};
            }
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_single = v_isSingle({v_env, v_it});
            V v_N = v_cutN({v_env});
            V v_mi = ([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]));
            V v_w1 = V(std::cos((((v_tau * v_TAU) * V(3.2))).number()));
            V v_w2 = V(std::cos(((((v_tau * v_TAU) * V(6.6)) + V(1))).number()));
            v_addC({v_it, formula([=](Arguments args384) mutable -> V {
                V v_i = args384[0];
                V v_g = args384[1];
                V v_x = (v_single ? ((v_mi + V(1)) / (v_N + V(1))) : ((v_g[L"ci"_k] + V(1)) / (v_g[L"n"_k] + V(1))));
                V v_y = (v_A * ((V(std::sin(((V(3.141592653589793) * v_x)).number())) * v_w1) + ((V(0.3) * V(std::sin(((v_TAU * v_x)).number()))) * v_w2)));
                return (v_vert ? record({{L"dx"_k, v_y}}) : record({{L"dy"_k, v_y}}));
            })});
            return {};
        })}
    }));
    V sourceentry385 = keys(v_H);
    for(V entry385 : sourceentry385.each()){
        verifyBudget();
        V v_k = entry385;
        root[L"register"_k]({L"hold"_v, v_k, v_H[v_k], v_P});
    }
}
}
