// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_hold
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_hold(V root){
    V v_orderOf=deferred();
    V v_seqOf=deferred();
    V v_merged=deferred();
    V v_addC=deferred();
    V v_chainPost=deferred();
    V v_chainPre=deferred();
    V v_lBox=deferred();
    V v_dBox=deferred();
    V v_scaleAbout=deferred();
    V v_sizeAbout=deferred();
    V v_rotateAbout=deferred();
    V v_axisOf=deferred();
    V v_loud=deferred();
    V v_accFor=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2hold"_v;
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
    V v_cseed = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return (([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"seed"_k] : t;})(v_env[L"cut"_k]) | V(0));
    });
    V v_cphase = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        V v_m = fallback(args10[1], V(97));
        return (((v_cseed({v_env}) % v_m) / v_m) * v_TAU);
    });
    V v_isSingle = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_it = args11[1];
        return ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_layOf({v_it})[L"N"_k] == V(1)));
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
    V v_frac = formula([=](Arguments args15) mutable -> V {
        V v_x = args15[0];
        return (v_x - V(std::floor((v_x).number())));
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
    bindFormula(v_seqOf, [=](Arguments args18) mutable -> V {
        V v_env = args18[0];
        V v_it = args18[1];
        V v_lay = v_layOf({v_it});
        V v_single = ([&](V t)->V{return bool(t) ? V(v_cutN({v_env}) > V(1)) : t;})(V(v_lay[L"N"_k] == V(1)));
        V v_mi = round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])));
        return record({
            {L"single"_k, v_single},
            {L"tot"_k, (v_single ? v_cutN({v_env}) : maximum({V(1), v_lay[L"N"_k]}))},
            {L"idx"_k, formula([=](Arguments args19) mutable -> V {
                V v_i = args19[0];
                return (v_single ? v_mi : v_i);
            })}
        });
    });
    bindFormula(v_merged, [=](Arguments args20) mutable -> V {
        V v_fns = args20[0];
        return formula([=](Arguments args21) mutable -> V {
            V v_i = args21[0];
            V v_g = args21[1];
            V v_n = args21[2];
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
            return v_o;
        });
    });
    bindFormula(v_addC, [=](Arguments args22) mutable -> V {
        V v_it = args22[0];
        V v_fn = args22[1];
        if(V(!v_it[L"charFns"_k])){
            (v_it.at(L"charFns"_k) = list({}));
        }
        V v_prev = v_it[L"charFns"_k].invoke(L"splice"_k, {V(0)});
        v_prev.invoke(L"push"_k, {v_fn});
        v_it[L"charFns"_k].invoke(L"push"_k, {v_merged({v_prev})});
        return {};
    });
    bindFormula(v_chainPost, [=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        V v_fn = args23[1];
        V v_p0 = v_it[L"post"_k];
        (v_it.at(L"post"_k) = formula([=](Arguments args24) mutable -> V {
            V v_env = args24[0];
            V v_it2 = args24[1];
            V v_bb = args24[2];
            if(v_p0){
                v_p0({v_env, v_it2, v_bb});
            }
            v_fn({v_env, v_it2, v_bb});
            return {};
        }));
        return {};
    });
    bindFormula(v_chainPre, [=](Arguments args25) mutable -> V {
        V v_it = args25[0];
        V v_fn = args25[1];
        V v_p0 = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = formula([=](Arguments args26) mutable -> V {
            V v_env = args26[0];
            V v_it2 = args26[1];
            if(v_p0){
                v_p0({v_env, v_it2});
            }
            v_fn({v_env, v_it2});
            return {};
        }));
        return {};
    });
    V v_COPY_RESET = record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"wipeBar"_k, V(nullptr)}, {L"cursorAt"_k, (-V(1))}, {L"clip"_k, V(nullptr)}, {L"clipY"_k, V(nullptr)}, {L"clipFn"_k, V(nullptr)}, {L"bands"_k, V(nullptr)}, {L"vbands"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}});
    V v_copyOf = formula([=](Arguments args27) mutable -> V {
        V v_it2 = args27[0];
        V v_over = args27[1];
        return assign({record(), v_it2, v_COPY_RESET, ([&](V t)->V{return bool(t) ? t : V(nullptr);})(v_over)});
    });
    bindFormula(v_lBox, [=](Arguments args28) mutable -> V {
        V v_it = args28[0];
        V v_pad = fallback(args28[1], V(0));
        V v_b = v_box({v_it});
        return record({{L"x0"_k, ((v_b[L"x0"_k] - v_it[L"x"_k]) - v_pad)}, {L"y0"_k, ((v_b[L"y0"_k] - v_it[L"y"_k]) - v_pad)}, {L"x1"_k, ((v_b[L"x1"_k] - v_it[L"x"_k]) + v_pad)}, {L"y1"_k, ((v_b[L"y1"_k] - v_it[L"y"_k]) + v_pad)}, {L"cx"_k, (v_b[L"cx"_k] - v_it[L"x"_k])}, {L"cy"_k, (v_b[L"cy"_k] - v_it[L"y"_k])}, {L"w"_k, (v_b[L"w"_k] + (v_pad * V(2)))}, {L"h"_k, (v_b[L"h"_k] + (v_pad * V(2)))}});
    });
    bindFormula(v_dBox, [=](Arguments args29) mutable -> V {
        V v_it = args29[0];
        V v_pad = fallback(args29[1], V(0));
        V v_b = v_box({v_it});
        V v_x0 = V(1000000000);
        V v_y0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y1 = (-V(1000000000));
        V sourceentry30 = list({list({v_b[L"x0"_k], v_b[L"y0"_k]}), list({v_b[L"x1"_k], v_b[L"y0"_k]}), list({v_b[L"x0"_k], v_b[L"y1"_k]}), list({v_b[L"x1"_k], v_b[L"y1"_k]})});
        for(V entry30 : sourceentry30.each()){
            verifyBudget();
            V item31 = entry30;
            V v_px = item31[0u];
            V v_py = item31[1u];
            V item32 = v_toD({v_it, (v_px - v_it[L"x"_k]), (v_py - v_it[L"y"_k])});
            V v_X = item32[0u];
            V v_Y = item32[1u];
            (v_x0 = minimum({v_x0, v_X}));
            (v_x1 = maximum({v_x1, v_X}));
            (v_y0 = minimum({v_y0, v_Y}));
            (v_y1 = maximum({v_y1, v_Y}));
        }
        V v_sk = ((V(std::abs((V(std::tan(((([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) * v_DEG)).number()))).number())) * v_b[L"h"_k]) * V(0.5));
        return record({{L"x0"_k, ((v_x0 - v_pad) - v_sk)}, {L"y0"_k, (v_y0 - v_pad)}, {L"x1"_k, ((v_x1 + v_pad) + v_sk)}, {L"y1"_k, (v_y1 + v_pad)}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}, {L"w"_k, (((v_x1 - v_x0) + (V(2) * v_pad)) + (V(2) * v_sk))}, {L"h"_k, ((v_y1 - v_y0) + (V(2) * v_pad))}});
    });
    bindFormula(v_scaleAbout, [=](Arguments args33) mutable -> V {
        V v_it = args33[0];
        V v_kx = args33[1];
        V v_ky = args33[2];
        V v_ax = args33[3];
        V v_ay = args33[4];
        if(V(!(v_ax).present())){
            V v_b = v_box({v_it});
            (v_ax = (v_b[L"cx"_k] - v_it[L"x"_k]));
            (v_ay = (v_b[L"cy"_k] - v_it[L"y"_k]));
        }
        V item34 = v_rot2({(v_ax * (V(1) - v_kx)), (v_ay * (V(1) - v_ky)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_dx = item34[0u];
        V v_dy = item34[1u];
        (v_it.at(L"x"_k) += v_dx);
        (v_it.at(L"y"_k) += v_dy);
        (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * v_kx));
        (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * v_ky));
        (v_it.at(L"_m"_k) = V(nullptr));
        (v_it.at(L"_lay"_k) = V(nullptr));
        return {};
    });
    bindFormula(v_sizeAbout, [=](Arguments args35) mutable -> V {
        V v_it = args35[0];
        V v_k = args35[1];
        V v_b = v_box({v_it});
        V v_ax = (v_b[L"cx"_k] - v_it[L"x"_k]);
        V v_ay = (v_b[L"cy"_k] - v_it[L"y"_k]);
        V item36 = v_rot2({(v_ax * (V(1) - v_k)), (v_ay * (V(1) - v_k)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_dx = item36[0u];
        V v_dy = item36[1u];
        (v_it.at(L"x"_k) += v_dx);
        (v_it.at(L"y"_k) += v_dy);
        (v_it.at(L"size"_k) *= v_k);
        (v_it.at(L"_m"_k) = V(nullptr));
        (v_it.at(L"_lay"_k) = V(nullptr));
        return {};
    });
    bindFormula(v_rotateAbout, [=](Arguments args37) mutable -> V {
        V v_it = args37[0];
        V v_deg = args37[1];
        V v_ax = args37[2];
        V v_ay = args37[3];
        V v_r0 = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V v_r1 = (v_r0 + (v_deg * v_DEG));
        V item38 = v_rot2({v_ax, v_ay, v_r0});
        V v_x0 = item38[0u];
        V v_y0 = item38[1u];
        V item39 = v_rot2({v_ax, v_ay, v_r1});
        V v_x1 = item39[0u];
        V v_y1 = item39[1u];
        (v_it.at(L"x"_k) += (v_x0 - v_x1));
        (v_it.at(L"y"_k) += (v_y0 - v_y1));
        (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_deg));
        return {};
    });
    V v_gCX = formula([=](Arguments args40) mutable -> V {
        V v_g = args40[0];
        V v_it = args40[1];
        return ((v_g[L"x"_k] + v_g[L"vx"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]));
    });
    V v_gCY = formula([=](Arguments args41) mutable -> V {
        V v_g = args41[0];
        V v_it = args41[1];
        return ((v_g[L"y"_k] + v_g[L"vy"_k]) * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]));
    });
    bindFormula(v_axisOf, [=](Arguments args42) mutable -> V {
        V v_it = args42[0];
        V v_b = v_lBox({v_it});
        V v_vert = V(!V(!v_it[L"vertical"_k]));
        return record({{L"vert"_k, v_vert}, {L"c"_k, (v_vert ? v_b[L"cy"_k] : v_b[L"cx"_k])}, {L"half"_k, maximum({V(1), ((v_vert ? v_b[L"h"_k] : v_b[L"w"_k]) / V(2))})}, {L"b"_k, v_b}});
    });
    V v_uOf = formula([=](Arguments args43) mutable -> V {
        V v_g = args43[0];
        V v_it = args43[1];
        V v_A = args43[2];
        return root[L"clamp"_k]({(((v_A[L"vert"_k] ? v_gCY({v_g, v_it}) : v_gCX({v_g, v_it})) - v_A[L"c"_k]) / v_A[L"half"_k]), (-V(1)), V(1)});
    });
    V v_along = formula([=](Arguments args44) mutable -> V {
        V v_A = args44[0];
        V v_v = args44[1];
        V v_extra = args44[2];
        return assign({(v_A[L"vert"_k] ? record({{L"dy"_k, v_v}}) : record({{L"dx"_k, v_v}})), ([&](V t)->V{return bool(t) ? t : V(nullptr);})(v_extra)});
    });
    V v_across = formula([=](Arguments args45) mutable -> V {
        V v_A = args45[0];
        V v_v = args45[1];
        V v_extra = args45[2];
        return assign({(v_A[L"vert"_k] ? record({{L"dx"_k, (-v_v)}}) : record({{L"dy"_k, v_v}})), ([&](V t)->V{return bool(t) ? t : V(nullptr);})(v_extra)});
    });
    V v_beatLen = formula([=](Arguments args46) mutable -> V {
        V v_env = args46[0];
        V v_fb = args46[1];
        return (([&](V t)->V{return bool(t) ? v_env[L"beat"_k][L"len"_k] : t;})(v_env[L"beat"_k]) ? v_env[L"beat"_k][L"len"_k] : v_fb);
    });
    V v_beatSince = formula([=](Arguments args47) mutable -> V {
        V v_env = args47[0];
        V v_fb = args47[1];
        return (v_env[L"beat"_k] ? v_env[L"beat"_k][L"since"_k] : (((v_env[L"ltb"_k] % v_fb) + v_fb) % v_fb));
    });
    V v_beatIdx = formula([=](Arguments args48) mutable -> V {
        V v_env = args48[0];
        V v_fb = args48[1];
        return (v_env[L"beat"_k] ? v_env[L"beat"_k][L"index"_k] : V(std::floor(((v_env[L"ltb"_k] / v_fb)).number())));
    });
    bindFormula(v_loud, [=](Arguments args49) mutable -> V {
        V v_env = args49[0];
        V v_seed = args49[1];
        V v_rate = fallback(args49[2], V(1.5));
        if(V((v_env[L"energy"_k]).present())){
            return root[L"clamp"_k]({(v_env[L"energy"_k] * V(1.15))});
        }
        if(v_env[L"beat"_k]){
            return (V(0.2) + (V(0.75) * V(std::exp((((-v_env[L"beat"_k][L"since"_k]) * V(4.5))).number()))));
        }
        return root[L"clamp"_k]({((V(0.5) + (V(0.34) * V(std::sin((((v_env[L"ltb"_k] * v_rate) + (v_seed % V(7)))).number())))) + (V(0.3) * root[L"noise1"_k]({((v_env[L"ltb"_k] * v_rate) * V(1.9)), v_seed})))});
    });
    V v_rgbOf = formula([=](Arguments args50) mutable -> V {
        V v_c = args50[0];
        V v_h = v_c.invoke(L"slice"_k, {V(1)});
        if(V(v_h[L"length"_k] == V(3))){
            (v_h = (((((v_h[V(0)] + v_h[V(0)]) + v_h[V(1)]) + v_h[V(1)]) + v_h[V(2)]) + v_h[V(2)]));
        }
        V v_v = parseInt(v_h, V(16));
        return list({((v_v >> V(16)) & V(255)), ((v_v >> V(8)) & V(255)), (v_v & V(255))});
    });
    V v_cdist = formula([=](Arguments args51) mutable -> V {
        V v_a = args51[0];
        V v_b = args51[1];
        if(([&](V t)->V{return bool(t) ? t : V(!v_isHex({v_b}));})(V(!v_isHex({v_a})))){
            return V(0);
        }
        V v_p = v_rgbOf({v_a});
        V v_q = v_rgbOf({v_b});
        return (((V(std::abs(((v_p[V(0)] - v_q[V(0)])).number())) + V(std::abs(((v_p[V(1)] - v_q[V(1)])).number()))) + V(std::abs(((v_p[V(2)] - v_q[V(2)])).number()))) / V(765));
    });
    bindFormula(v_accFor, [=](Arguments args52) mutable -> V {
        V v_env = args52[0];
        V v_it = args52[1];
        V v_sc = v_env[L"sc"_k];
        V v_c0 = v_colOf({v_it});
        V sourceentry53 = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k], v_sc[L"sub"_k]});
        for(V entry53 : sourceentry53.each()){
            verifyBudget();
            V v_c = entry53;
            if(([&](V t)->V{return bool(t) ? V(v_cdist({v_c, v_sc[L"bg"_k]}) > V(0.16)) : t;})(([&](V t)->V{return bool(t) ? V(v_cdist({v_c, v_c0}) > V(0.16)) : t;})(v_isHex({v_c})))){
                return v_c;
            }
        }
        return (v_isHex({v_sc[L"accent"_k]}) ? v_sc[L"accent"_k] : v_c0);
    });
    V v_primary = formula([=](Arguments args54) mutable -> V {
        V v_it = args54[0];
        return ([&](V t)->V{return bool(t) ? V(v_it[L"fill"_k] != V(false)) : t;})(V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) > V(0.9)));
    });
    V v_H = record();
    (v_H.at(L"xkDepthRock"_k) = record({
        {L"name"_k, L"奥行きゆれ"_v},
        {L"en"_k, L"Depth Rock"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V v_it = args55[1];
            V v_amt = args55[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_a = (V(std::sin(((((v_env[L"ltb"_k] * v_TAU) / V(5.2)) + v_cphase({v_env}))).number())) * minimum({v_k, V(1.4)}));
            if(v_isSingle({v_env, v_it})){
                V v_vert = V(v_env[L"H"_k] > (v_env[L"W"_k] * V(1.2)));
                V v_u = root[L"clamp"_k]({((v_vert ? (v_it[L"y"_k] - (v_env[L"H"_k] / V(2))) : (v_it[L"x"_k] - (v_env[L"W"_k] / V(2)))) / ((v_vert ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.4))), (-V(1)), V(1)});
                v_sizeAbout({v_it, (V(1) + ((V(0.1) * v_a) * v_u))});
                return V{};
            }
            V v_A = v_axisOf({v_it});
            V v_c = (V(0.12) * v_a);
            V v_nar = (V(1) - ((V(0.06) * v_a) * v_a));
            v_addC({v_it, formula([=](Arguments args56) mutable -> V {
                V v_i = args56[0];
                V v_g = args56[1];
                V v_u = v_uOf({v_g, v_it, v_A});
                return v_along({v_A, (v_A[L"half"_k] * (((v_u + ((V(0.5) * v_c) * ((v_u * v_u) - (V(1) / V(3))))) * v_nar) - v_u)), record({{L"s"_k, (V(1) + (v_c * v_u))}})});
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkParallax"_k) = record({
        {L"name"_k, L"視差ゆれ"_v},
        {L"en"_k, L"Parallax Sway"_v},
        {L"tags"_k, list({L"calm"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args57) mutable -> V {
            V v_env = args57[0];
            V v_it = args57[1];
            V v_amt = args57[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_sz = v_it[L"size"_k];
            V v_kk = minimum({V(1), v_k});
            V v_mi = round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])));
            V v_single = v_isSingle({v_env, v_it});
            V v_sway = V(std::sin(((((v_env[L"ltb"_k] * v_TAU) / V(4.6)) + v_cphase({v_env}))).number()));
            V v_bob = V(std::sin(((((v_env[L"ltb"_k] * v_TAU) / V(6.3)) + V(1))).number()));
            v_addC({v_it, formula([=](Arguments args58) mutable -> V {
                V v_i = args58[0];
                V v_d = ((root[L"h"_k]({v_cs, (v_single ? v_mi : v_i), (v_single ? V(0) : v_mi), V(711)}) % V(3)) - V(1));
                if(V(!v_d)){
                    return V(nullptr);
                }
                return record({{L"dx"_k, ((((v_sway * v_sz) * V(0.075)) * v_d) * v_k)}, {L"dy"_k, ((((v_bob * v_sz) * V(0.022)) * v_d) * v_k)}, {L"s"_k, (V(1) + ((V(0.06) * v_d) * v_kk))}, {L"a"_k, (V(v_d < V(0)) ? (V(1) - (V(0.22) * v_kk)) : V(1))}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkTallBreath"_k) = record({
        {L"name"_k, L"縦の呼吸"_v},
        {L"en"_k, L"Tall Breath"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args59) mutable -> V {
            V v_env = args59[0];
            V v_it = args59[1];
            V v_amt = args59[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_u = v_frac({(v_env[L"ltb"_k] / V(3.8))});
            V v_b = (V(v_u < V(0.62)) ? v_E[L"inOutSine"_k]({(v_u / V(0.62))}) : (V(1) - v_E[L"inOutSine"_k]({((v_u - V(0.62)) / V(0.38))})));
            V v_f = (V(1) + ((V(0.1) * v_b) * v_k));
            V v_B = v_lBox({v_it});
            if(v_it[L"vertical"_k]){
                v_scaleAbout({v_it, v_f, V(1), v_B[L"cx"_k], v_B[L"cy"_k]});
            }else{
                v_scaleAbout({v_it, V(1), v_f, v_B[L"cx"_k], v_B[L"y1"_k]});
            }
            return {};
        })}
    }));
    (v_H.at(L"xkBeatBump"_k) = record({
        {L"name"_k, L"拍で小突く"_v},
        {L"en"_k, L"Beat Bump"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"jitter"_v},
        {L"apply"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V v_it = args60[1];
            V v_amt = args60[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_s = v_beatSince({v_env, V(0.6)});
            V v_idx = v_beatIdx({v_env, V(0.6)});
            V v_sz = v_it[L"size"_k];
            V v_v = ((V(std::exp((((-v_s) * V(5.5))).number())) * V(std::cos(((v_s * V(20))).number()))) * minimum({V(1), (v_s / V(0.03))}));
            if(V(V(std::abs((v_v).number())) < V(0.004))){
                return V{};
            }
            V v_ang = (root[L"r"_k]({v_cs, v_idx, V(721)}) * v_TAU);
            V v_d = (((v_sz * V(0.14)) * v_k) * v_v);
            V v_B = v_lBox({v_it});
            (v_it.at(L"x"_k) += (V(std::cos((v_ang).number())) * v_d));
            (v_it.at(L"y"_k) += ((V(std::sin((v_ang).number())) * v_d) * V(0.75)));
            v_rotateAbout({v_it, (((root[L"rs"_k]({v_cs, v_idx, V(722)}) * V(2)) * v_k) * v_v), v_B[L"cx"_k], v_B[L"cy"_k]});
            return {};
        })}
    }));
    (v_H.at(L"xkMetronome"_k) = record({
        {L"name"_k, L"メトロノーム"_v},
        {L"en"_k, L"Metronome"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args61) mutable -> V {
            V v_env = args61[0];
            V v_it = args61[1];
            V v_amt = args61[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_len = v_beatLen({v_env, V(0.62)});
            V v_s = v_beatSince({v_env, V(0.62)});
            V v_idx = v_beatIdx({v_env, V(0.62)});
            V v_to = ((v_idx % V(2)) ? V(1) : (-V(1)));
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_s / (v_len * V(0.55)))})});
            V v_B = v_lBox({v_it});
            v_rotateAbout({v_it, ((root[L"lerp"_k]({(-v_to), v_to, v_e}) * V(2.4)) * v_k), v_B[L"cx"_k], (v_B[L"y1"_k] + maximum({(v_it[L"size"_k] * V(1.2)), (v_B[L"h"_k] * V(0.8))}))});
            return {};
        })}
    }));
    (v_H.at(L"xkBuoy"_k) = record({
        {L"name"_k, L"波に浮かぶ"_v},
        {L"en"_k, L"Buoy"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_it = args62[1];
            V v_amt = args62[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_ph = v_cphase({v_env});
            V v_w = (v_TAU / V(3.4));
            V v_sz = v_it[L"size"_k];
            V v_B = v_lBox({v_it});
            V v_y = (V(std::sin((((v_w * v_t) + v_ph)).number())) + (V(0.35) * V(std::sin(((((v_w * V(1.83)) * v_t) + (v_ph * V(2)))).number()))));
            V v_tip = (V(std::cos(((((v_w * v_t) + v_ph) - V(0.5))).number())) + (V(0.35) * V(std::cos((((((v_w * V(1.83)) * v_t) + (v_ph * V(2))) - V(0.5))).number()))));
            (v_it.at(L"y"_k) += (((v_y * v_sz) * V(0.045)) * v_k));
            (v_it.at(L"x"_k) += (((V(std::sin(((((v_w * V(0.5)) * v_t) + v_ph)).number())) * v_sz) * V(0.03)) * v_k));
            v_rotateAbout({v_it, ((v_tip * V(1.5)) * v_k), v_B[L"cx"_k], v_B[L"cy"_k]});
            return {};
        })}
    }));
    (v_H.at(L"xkTiltSnap"_k) = record({
        {L"name"_k, L"ずれて直る"_v},
        {L"en"_k, L"Creep & Snap"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args63) mutable -> V {
            V v_env = args63[0];
            V v_it = args63[1];
            V v_amt = args63[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_cyc;
            V v_u;
            if(([&](V t)->V{return bool(t) ? v_env[L"beat"_k][L"len"_k] : t;})(v_env[L"beat"_k])){
                V v_L = v_env[L"beat"_k][L"len"_k];
                V v_bi = v_env[L"beat"_k][L"index"_k];
                (v_cyc = V(std::floor(((v_bi / V(4))).number())));
                (v_u = ((((((v_bi % V(4)) + V(4)) % V(4)) * v_L) + v_env[L"beat"_k][L"since"_k]) / (V(4) * v_L)));
            }else{
                V v_per = V(2.6);
                V v_T = (v_env[L"ltb"_k] / v_per);
                (v_cyc = V(std::floor((v_T).number())));
                (v_u = (v_T - v_cyc));
            }
            V v_dir = (((root[L"h"_k]({v_cseed({v_env}), V(731)}) + v_cyc) % V(2)) ? V(1) : (-V(1)));
            V v_v = (V(v_u < V(0.9)) ? V(std::pow(((v_u / V(0.9))).number(), (V(1.4)).number())) : (V(1) - v_E[L"outBack"_k]({((v_u - V(0.9)) / V(0.1)), V(2.4)})));
            V v_B = v_lBox({v_it});
            v_rotateAbout({v_it, (((v_dir * V(3.4)) * v_k) * v_v), v_B[L"cx"_k], v_B[L"cy"_k]});
            (v_it.at(L"y"_k) += (((v_v * v_it[L"size"_k]) * V(0.02)) * v_k));
            return {};
        })}
    }));
    (v_H.at(L"xkStopMotion"_k) = record({
        {L"name"_k, L"コマ撮りゆれ"_v},
        {L"en"_k, L"Stop Motion"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"jitter"_v},
        {L"apply"_k, formula([=](Arguments args64) mutable -> V {
            V v_env = args64[0];
            V v_it = args64[1];
            V v_amt = args64[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_q = V(std::floor(((v_env[L"step"_k] / V(3))).number()));
            V v_cs = v_cseed({v_env});
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_sz = v_it[L"size"_k];
            V v_B = v_lBox({v_it});
            (v_it.at(L"x"_k) += (((root[L"noise1"_k]({(v_q * V(0.31)), (v_cs + V(3))}) * v_sz) * V(0.06)) * v_k));
            (v_it.at(L"y"_k) += (((root[L"noise1"_k]({(v_q * V(0.37)), (v_cs + V(11))}) * v_sz) * V(0.045)) * v_k));
            v_rotateAbout({v_it, ((V(std::sin((((v_q * V(0.42)) + v_cphase({v_env}))).number())) * V(2.2)) * v_k), v_B[L"cx"_k], v_B[L"cy"_k]});
            v_addC({v_it, formula([=](Arguments args65) mutable -> V {
                V v_i = args65[0];
                return record({{L"rot"_k, ((root[L"rs"_k]({v_seed, v_q, v_i, V(741)}) * V(1.6)) * v_k)}, {L"dy"_k, (((root[L"rs"_k]({v_seed, v_q, v_i, V(742)}) * v_sz) * V(0.008)) * v_k)}});
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkSlideBunch"_k) = record({
        {L"name"_k, L"片寄り"_v},
        {L"en"_k, L"Slide & Bunch"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args66) mutable -> V {
            V v_env = args66[0];
            V v_it = args66[1];
            V v_amt = args66[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_t = (((v_env[L"ltb"_k] * v_TAU) / V(4.4)) + v_cphase({v_env}));
            V v_tiltV = V(std::sin((v_t).number()));
            V v_slide = V(std::sin(((v_t - V(0.9))).number()));
            V v_A = v_axisOf({v_it});
            V v_c = ((V(0.15) * minimum({v_k, V(1.3)})) * v_slide);
            v_rotateAbout({v_it, ((v_tiltV * V(3)) * v_k), v_A[L"b"_k][L"cx"_k], v_A[L"b"_k][L"cy"_k]});
            if(v_isSingle({v_env, v_it})){
                return V{};
            }
            v_addC({v_it, formula([=](Arguments args67) mutable -> V {
                V v_i = args67[0];
                V v_g = args67[1];
                V v_u = v_uOf({v_g, v_it, v_A});
                return v_along({v_A, ((v_A[L"half"_k] * v_c) * (V(1) - (v_u * v_u)))});
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkWallBounce"_k) = record({
        {L"name"_k, L"壁で弾む"_v},
        {L"en"_k, L"Wall Bounce"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args68) mutable -> V {
            V v_env = args68[0];
            V v_it = args68[1];
            V v_amt = args68[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_T = V(1.5);
            V v_p = (v_env[L"ltb"_k] / v_T);
            V v_tri = ((V(std::asin((V(std::sin(((V(3.141592653589793) * v_p)).number()))).number())) * V(2)) / V(3.141592653589793));
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_R = (minimum({((v_vert ? v_env[L"H"_k] : v_env[L"W"_k]) * V(0.028)), (v_it[L"size"_k] * V(0.4))}) * v_k);
            if(v_vert){
                (v_it.at(L"y"_k) += (v_tri * v_R));
            }else{
                (v_it.at(L"x"_k) += (v_tri * v_R));
            }
            if(V(v_p > V(0.5))){
                V v_tau = (v_frac({(v_p - V(0.5))}) * v_T);
                V v_q = (((V(0.07) * v_k) * V(std::exp((((-v_tau) * V(9))).number()))) * V(std::cos(((v_tau * V(24))).number())));
                V v_B = v_lBox({v_it});
                V v_side = ((V(std::floor(((v_p - V(0.5))).number())) % V(2)) ? (-V(1)) : V(1));
                if(v_vert){
                    v_scaleAbout({v_it, (V(1) + (v_q * V(0.5))), (V(1) - v_q), v_B[L"cx"_k], (V(v_side > V(0)) ? v_B[L"y1"_k] : v_B[L"y0"_k])});
                }else{
                    v_scaleAbout({v_it, (V(1) - v_q), (V(1) + (v_q * V(0.5))), (V(v_side > V(0)) ? v_B[L"x1"_k] : v_B[L"x0"_k]), v_B[L"cy"_k]});
                }
            }
            return {};
        })}
    }));
    (v_H.at(L"xkFocusBreath"_k) = record({
        {L"name"_k, L"ピントの呼吸"_v},
        {L"en"_k, L"Focus Breath"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args69) mutable -> V {
            V v_env = args69[0];
            V v_it = args69[1];
            V v_amt = args69[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_per = V(2.9);
            V v_T = (v_env[L"ltb"_k] - V(0.55));
            if(V(v_T < V(0))){
                return V{};
            }
            V v_u = (v_frac({(v_T / v_per)}) / V(0.42));
            if(V(v_u >= V(1))){
                return V{};
            }
            V v_p = V(std::pow((V(std::sin(((V(3.141592653589793) * v_u)).number()))).number(), (V(1.5)).number()));
            V v_kk = minimum({V(1), v_k});
            v_sizeAbout({v_it, (V(1) + ((V(0.03) * v_p) * v_k))});
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * (V(1) - ((V(0.14) * v_p) * v_kk))));
            if(([&](V t)->V{return bool(t) ? V(!v_it[L"extrude"_k]) : t;})(([&](V t)->V{return bool(t) ? v_env[L"allowFilter"_k] : t;})(V(v_env[L"pass"_k] == L"main"_v)))){
                (v_it.at(L"blur"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"blur"_k]) + ((minimum({(v_it[L"size"_k] * V(0.04)), V(9)}) * v_p) * v_kk)));
            }else{
                (v_it.at(L"track"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) + ((V(0.012) * v_p) * v_k)));
            }
            return {};
        })}
    }));
    (v_H.at(L"xkDoubleVision"_k) = record({
        {L"name"_k, L"二重像"_v},
        {L"en"_k, L"Double Vision"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"drift"_v},
        {L"apply"_k, formula([=](Arguments args70) mutable -> V {
            V v_env = args70[0];
            V v_it = args70[1];
            V v_amt = args70[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(([&](V t)->V{return bool(t) ? t : V(!v_primary({v_it}));})(V(v_k < V(0.01)))){
                return V{};
            }
            V v_t = v_env[L"ltb"_k];
            V v_ph = v_cphase({v_env});
            V v_kk = minimum({V(1), v_k});
            V v_open = V(std::pow(((V(0.5) - (V(0.5) * V(std::cos(((((v_t * v_TAU) / V(3.6)) + v_ph)).number()))))).number(), (V(1.6)).number()));
            V v_sep = (((v_it[L"size"_k] * V(0.085)) * v_k) * v_open);
            if(V(v_sep < V(0.4))){
                return V{};
            }
            V v_dy = ((v_sep * V(0.22)) * V(std::sin(((((v_t * v_TAU) / V(5.1)) + v_ph)).number())));
            v_chainPre({v_it, formula([=](Arguments args71) mutable -> V {
                V v_env2 = args71[0];
                V v_it2 = args71[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_a = ((([&](V t)->V{return t.present() ? t : V(1);})(v_it2[L"alpha"_k]) * V(0.36)) * v_kk);
                V sourceentry72 = list({(-V(1)), V(1)});
                for(V entry72 : sourceentry72.each()){
                    verifyBudget();
                    V v_s = entry72;
                    root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, record({{L"x"_k, (v_it2[L"x"_k] + (v_s * v_sep))}, {L"y"_k, (v_it2[L"y"_k] + (v_s * v_dy))}, {L"alpha"_k, v_a}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"blur"_k, V(0)}})})});
                }
                return {};
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkReflection"_k) = record({
        {L"name"_k, L"床の映り込み"_v},
        {L"en"_k, L"Floor Reflection"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"still"_v},
        {L"apply"_k, formula([=](Arguments args73) mutable -> V {
            V v_env = args73[0];
            V v_it = args73[1];
            V v_amt = args73[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(([&](V t)->V{return bool(t) ? t : V(!v_primary({v_it}));})(V(v_k < V(0.01)))){
                return V{};
            }
            V v_lay = v_layOf({v_it});
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_t = v_env[L"ltb"_k];
            V v_sz = v_it[L"size"_k];
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_kk = minimum({V(1), v_k});
            V v_lastLi = V(0);
            V sourceentry74 = v_lay;
            for(V entry74 : sourceentry74.each()){
                verifyBudget();
                V v_g = entry74;
                if(V(v_g[L"li"_k] > v_lastLi)){
                    (v_lastLi = v_g[L"li"_k]);
                }
            }
            V v_c0 = v_colOf({v_it});
            V v_sq = V(0.72);
            v_chainPost({v_it, formula([=](Arguments args75) mutable -> V {
                V v_env2 = args75[0];
                V v_it2 = args75[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_base = v_it2[L"charFn"_k];
                V v_fn = formula([=](Arguments args76) mutable -> V {
                    V v_i = args76[0];
                    V v_g = args76[1];
                    V v_n = args76[2];
                    if(([&](V t)->V{return bool(t) ? t : (v_vert ? V(v_g[L"ci"_k] != (v_g[L"n"_k] - V(1))) : V(v_g[L"li"_k] != v_lastLi));})(v_g[L"r90"_k])){
                        return v_HIDE;
                    }
                    V v_r = (v_base ? v_base({v_i, v_g, v_n}) : V(nullptr));
                    if(([&](V t)->V{return bool(t) ? v_r[L"hide"_k] : t;})(v_r)){
                        return v_HIDE;
                    }
                    V v_o = assign({record(), v_r});
                    V v_ph = ((v_t * V(2.6)) + (v_i * V(1.3)));
                    (v_o.at(L"sy"_k) = (((-(V(!(v_o[L"sy"_k]).present()) ? V(1) : v_o[L"sy"_k])) * v_sq) * (V(1) + (V(0.05) * V(std::sin(((v_ph * V(1.3))).number()))))));
                    (v_o.at(L"dy"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"dy"_k]) + ((v_g[L"h"_k] * v_sy0) * ((V(0.5) + (v_sq * V(0.5))) - V(0.03)))));
                    (v_o.at(L"dx"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"dx"_k]) + (((V(std::sin((v_ph).number())) * v_sz) * V(0.014)) * v_k)));
                    (v_o.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"skew"_k]) + ((V(std::sin(((v_ph + V(1))).number())) * V(5)) * v_kk)));
                    (v_o.at(L"rot"_k) = (-([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"rot"_k])));
                    (v_o.at(L"color"_k) = V{});
                    return v_o;
                });
                root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, record({{L"charFn"_k, v_fn}, {L"alpha"_k, ((([&](V t)->V{return t.present() ? t : V(1);})(v_it2[L"alpha"_k]) * V(0.34)) * v_kk)}, {L"color"_k, v_c0}, {L"gradient"_k, list({root[L"rgba"_k]({v_c0, V(0)}), root[L"rgba"_k]({v_c0, V(1)})})}, {L"pattern"_k, V(nullptr)}, {L"stroke"_k, V(0)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"blur"_k, V(0)}})})});
                return {};
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkMarchEdge"_k) = record({
        {L"name"_k, L"走る破線"_v},
        {L"en"_k, L"Marching Edge"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"still"_v},
        {L"apply"_k, formula([=](Arguments args77) mutable -> V {
            V v_env = args77[0];
            V v_it = args77[1];
            V v_amt = args77[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(([&](V t)->V{return bool(t) ? t : V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) < V(0.5));})(V(v_k < V(0.01)))){
                return V{};
            }
            V v_sz = v_it[L"size"_k];
            V v_kk = minimum({V(1), v_k});
            V v_t = v_env[L"ltb"_k];
            V v_filled = V(v_it[L"fill"_k] != V(false));
            V v_col = v_accFor({v_env, v_it});
            if(([&](V t)->V{return bool(t) ? V(v_cdist({v_col, v_colOf({v_it})}) < V(0.3)) : t;})(([&](V t)->V{return bool(t) ? V(V(root[L"lum"_k]({v_colOf({v_it})}) > V(0.5)) == V(root[L"lum"_k]({v_col}) > V(0.5))) : t;})(v_filled))){
                (v_col = v_env[L"sc"_k][L"bg"_k]);
            }
            V v_lw = maximum({V(1.5), (v_sz * (v_filled ? V(0.028) : V(0.034)))});
            V v_d = (v_sz * V(0.11));
            v_chainPost({v_it, formula([=](Arguments args78) mutable -> V {
                V v_env2 = args78[0];
                V v_it2 = args78[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_ctx = v_env2[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"lineDashOffset"_k) = ((((-v_t) * v_sz) * V(0.42)) * (V(0.4) + (V(0.6) * v_kk))));
                root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, record({{L"fill"_k, V(false)}, {L"stroke"_k, v_lw}, {L"strokeColor"_k, v_col}, {L"strokeDash"_k, list({v_d, (v_d * V(0.8))})}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_it2[L"alpha"_k]) * v_kk)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"blur"_k, V(0)}, {L"dash"_k, V(nullptr)}})})});
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkHeatHaze"_k) = record({
        {L"name"_k, L"陽炎"_v},
        {L"en"_k, L"Heat Haze"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args79) mutable -> V {
            V v_env = args79[0];
            V v_it = args79[1];
            V v_amt = args79[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(([&](V t)->V{return bool(t) ? t : v_it[L"vbands"_k];})(([&](V t)->V{return bool(t) ? t : v_it[L"bands"_k];})(V(v_k < V(0.01))))){
                return V{};
            }
            V v_sz = v_it[L"size"_k];
            V v_t = v_env[L"ltb"_k];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_bb = v_dBox({v_it, (v_sz * V(0.12))});
            V v_n = V(9);
            V v_A = ((v_sz * V(0.03)) * v_k);
            V v_f = formula([=](Arguments args80) mutable -> V {
                V v_j = args80[0];
                return (((V(std::sin((((v_t * V(4.2)) - (v_j * V(0.85)))).number())) * V(0.7)) + (root[L"noise1"_k]({((v_t * V(1.7)) + (v_j * V(0.6))), v_seed}) * V(0.5))) * v_A);
            });
            if(V(v_A < V(0.25))){
                return V{};
            }
            V v_px = (V(1) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k]));
            V v_snap = formula([=](Arguments args81) mutable -> V {
                V v_v = args81[0];
                return (round((v_v / v_px)) * v_px);
            });
            if(v_it[L"vertical"_k]){
                V v_w = (v_bb[L"w"_k] / v_n);
                (v_it.at(L"vbands"_k) = list({}));
                for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                    verifyBudget();
                    v_it[L"vbands"_k].invoke(L"push"_k, {list({(v_j ? v_snap({(v_bb[L"x0"_k] + (v_j * v_w))}) : (-v_env[L"W"_k])), (V(v_j == (v_n - V(1))) ? (v_env[L"W"_k] * V(2)) : (v_snap({(v_bb[L"x0"_k] + ((v_j + V(1)) * v_w))}) + v_px)), v_f({v_j})})});
                }
            }else{
                V v_h = (v_bb[L"h"_k] / v_n);
                (v_it.at(L"bands"_k) = list({}));
                for(V v_j = V(0); V(v_j < v_n); (v_j++)){
                    verifyBudget();
                    v_it[L"bands"_k].invoke(L"push"_k, {list({v_snap({(v_bb[L"y0"_k] + (v_j * v_h))}), (v_snap({(v_bb[L"y0"_k] + ((v_j + V(1)) * v_h))}) + (V(v_j < (v_n - V(1))) ? v_px : V(0))), v_f({v_j})})});
                }
            }
            return {};
        })}
    }));
    (v_H.at(L"xkSplitShear"_k) = record({
        {L"name"_k, L"上下すれ違い"_v},
        {L"en"_k, L"Split Shear"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"glitchtick"_v},
        {L"apply"_k, formula([=](Arguments args82) mutable -> V {
            V v_env = args82[0];
            V v_it = args82[1];
            V v_amt = args82[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(([&](V t)->V{return bool(t) ? t : v_it[L"vbands"_k];})(([&](V t)->V{return bool(t) ? t : v_it[L"bands"_k];})(V(v_k < V(0.01))))){
                return V{};
            }
            V v_per = V(2.4);
            V v_T = (v_env[L"ltb"_k] - V(0.4));
            if(V(v_T < V(0))){
                return V{};
            }
            V v_cyc = V(std::floor(((v_T / v_per)).number()));
            V v_u = ((v_T - (v_cyc * v_per)) / V(1));
            if(V(v_u >= V(1))){
                return V{};
            }
            V v_dir = (((root[L"h"_k]({v_cseed({v_env}), V(751)}) + v_cyc) % V(2)) ? V(1) : (-V(1)));
            V v_v = (V(v_u < V(0.3)) ? v_E[L"outCubic"_k]({(v_u / V(0.3))}) : (V(v_u < V(0.7)) ? V(1) : (V(1) - v_E[L"inOutCubic"_k]({((v_u - V(0.7)) / V(0.3))}))));
            V v_d = ((((v_dir * v_it[L"size"_k]) * V(0.055)) * v_k) * v_v);
            if(V(V(std::abs((v_d).number())) < V(0.3))){
                return V{};
            }
            V v_bb = v_dBox({v_it, V(0)});
            V v_big = maximum({v_env[L"W"_k], v_env[L"H"_k]});
            V v_px = (V(1) / ([&](V t)->V{return bool(t) ? t : V(1);})(v_env[L"scale"_k]));
            V v_snap = formula([=](Arguments args83) mutable -> V {
                V v_v = args83[0];
                return (round((v_v / v_px)) * v_px);
            });
            if(v_it[L"vertical"_k]){
                (v_it.at(L"vbands"_k) = list({list({(-v_big), v_snap({v_bb[L"cx"_k]}), v_d}), list({v_snap({v_bb[L"cx"_k]}), (v_big * V(2)), (-v_d)})}));
            }else{
                (v_it.at(L"bands"_k) = list({list({(v_bb[L"y0"_k] - v_big), v_snap({v_bb[L"cy"_k]}), v_d}), list({v_snap({v_bb[L"cy"_k]}), (v_bb[L"y1"_k] + v_big), (-v_d)})}));
            }
            return {};
        })}
    }));
    (v_H.at(L"xkLevelFill"_k) = record({
        {L"name"_k, L"音量の水位"_v},
        {L"en"_k, L"Level Fill"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V v_it = args84[1];
            V v_amt = args84[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_seed = v_cseed({v_env});
            V v_lv = v_loud({v_env, v_seed, V(1.3)});
            V v_kk = minimum({V(1), v_k});
            if(([&](V t)->V{return bool(t) ? t : V(!v_isHex({v_it[L"color"_k]}));})(([&](V t)->V{return bool(t) ? t : V(v_it[L"fill"_k] == V(false));})(([&](V t)->V{return bool(t) ? t : v_it[L"pattern"_k];})(v_it[L"gradient"_k])))){
                V v_f = (V(1) + ((V(0.035) * v_lv) * v_k));
                v_scaleAbout({v_it, v_f, v_f});
                return V{};
            }
            V v_L = ((V(0.12) + (V(0.8) * v_lv)) * v_kk);
            if(V(v_L < V(0.02))){
                return V{};
            }
            V v_o = root[L"clamp"_k]({(V(1) - v_L), V(0.002), V(0.998)});
            V v_acc = v_accFor({v_env, v_it});
            V v_soft = minimum({V(0.03), (v_o * V(0.5))});
            (v_it.at(L"gradient"_k) = list({list({V(0), v_it[L"color"_k]}), list({(v_o - v_soft), v_it[L"color"_k]}), list({v_o, v_mixC({v_it[L"color"_k], v_acc, V(0.9)})}), list({V(1), v_acc})}));
            return {};
        })}
    }));
    (v_H.at(L"xkLoudWeight"_k) = record({
        {L"name"_k, L"音圧で太る"_v},
        {L"en"_k, L"Loud Weight"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V v_it = args85[1];
            V v_amt = args85[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_lv = v_loud({v_env, v_cseed({v_env}), V(2.1)});
            V v_sz = v_it[L"size"_k];
            if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_it[L"fill"_k] != V(false)) : t;})(V(v_it[L"stroke"_k] > V(0)));})(([&](V t)->V{return bool(t) ? t : v_it[L"pattern"_k];})(v_it[L"gradient"_k]))){
                V v_f = (V(1) + ((V(0.04) * v_lv) * v_k));
                v_scaleAbout({v_it, v_f, v_f});
                return V{};
            }
            V v_add = minimum({(v_sz * V(0.08)), (((v_sz * V(0.065)) * v_lv) * v_k)});
            if(V(v_add < V(0.3))){
                return V{};
            }
            if(V(v_it[L"fill"_k] == V(false))){
                (v_it.at(L"stroke"_k) = (([&](V t)->V{return bool(t) ? t : maximum({V(1), (v_sz * V(0.02))});})(v_it[L"stroke"_k]) + v_add));
                return V{};
            }
            (v_it.at(L"stroke"_k) = v_add);
            (v_it.at(L"strokeColor"_k) = v_it[L"color"_k]);
            return {};
        })}
    }));
    (v_H.at(L"xkLoudArch"_k) = record({
        {L"name"_k, L"音圧アーチ"_v},
        {L"en"_k, L"Loud Arch"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args86) mutable -> V {
            V v_env = args86[0];
            V v_it = args86[1];
            V v_amt = args86[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_lv = v_loud({v_env, v_cseed({v_env}), V(1.7)});
            V v_sz = v_it[L"size"_k];
            V v_S = v_seqOf({v_env, v_it});
            if(V(v_S[L"tot"_k] < V(2))){
                V v_f = (V(1) + ((V(0.04) * v_lv) * v_k));
                v_scaleAbout({v_it, v_f, v_f});
                return V{};
            }
            V v_A0 = (((v_sz * V(0.26)) * v_lv) * minimum({v_k, V(1.3)}));
            if(v_S[L"single"_k]){
                V v_u = (((v_S.invoke(L"idx"_k, {V(0)}) / (v_S[L"tot"_k] - V(1))) * V(2)) - V(1));
                (v_it.at(L"y"_k) -= ((v_A0 * V(0.7)) * (V(0.5) - (v_u * v_u))));
                (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + (((v_u * V(7)) * v_lv) * v_k)));
                return V{};
            }
            V v_A = v_axisOf({v_it});
            V v_slope = minimum({V(0.35), ((V(2) * v_A0) / v_A[L"half"_k])});
            v_addC({v_it, formula([=](Arguments args87) mutable -> V {
                V v_i = args87[0];
                V v_g = args87[1];
                V v_u = v_uOf({v_g, v_it, v_A});
                return v_across({v_A, ((-v_A0) * (V(0.5) - (v_u * v_u))), (v_A[L"vert"_k] ? V(nullptr) : record({{L"rot"_k, (V(std::atan(((v_slope * v_u)).number())) / v_DEG)}}))});
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkMagnifier"_k) = record({
        {L"name"_k, L"虫めがね"_v},
        {L"en"_k, L"Magnifier"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args88) mutable -> V {
            V v_env = args88[0];
            V v_it = args88[1];
            V v_amt = args88[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_S = v_seqOf({v_env, v_it});
            V v_kk = minimum({v_k, V(1.2)});
            V v_sz = v_it[L"size"_k];
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_per = (V(1.6) + (v_S[L"tot"_k] * V(0.3)));
            V v_pos = (((v_S[L"tot"_k] + V(1)) * (V(0.5) - (V(0.5) * V(std::cos((((v_env[L"ltb"_k] * v_TAU) / v_per)).number()))))) - V(1));
            v_addC({v_it, formula([=](Arguments args89) mutable -> V {
                V v_i = args89[0];
                V v_g = args89[1];
                V v_d = (v_S.invoke(L"idx"_k, {v_i}) - v_pos);
                V v_w = V(std::exp(((((-v_d) * v_d) / V(1.3))).number()));
                V v_push = (v_S[L"single"_k] ? V(0) : (((((V(std::tanh(((v_d / V(1.1))).number())) * (V(1) - V(std::exp(((((-v_d) * v_d) * V(4))).number())))) * v_sz) * V(0.2)) * v_kk) * root[L"clamp"_k]({(V(1.6) - (V(std::abs((v_d).number())) * V(0.12)))})));
                if(([&](V t)->V{return bool(t) ? V(V(std::abs((v_push).number())) < V(0.2)) : t;})(V(v_w < V(0.01)))){
                    return V(nullptr);
                }
                V v_s = (V(1) + (((v_S[L"single"_k] ? V(0.13) : V(0.24)) * v_kk) * v_w));
                return (v_vert ? record({{L"dy"_k, v_push}, {L"s"_k, v_s}}) : record({{L"dx"_k, v_push}, {L"s"_k, v_s}, {L"dy"_k, ((((-(v_s - V(1))) * v_g[L"h"_k]) * v_sy0) * V(0.3))}}));
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkNod"_k) = record({
        {L"name"_k, L"順にうなずく"_v},
        {L"en"_k, L"Nodding"_v},
        {L"tags"_k, list({L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V v_it = args90[1];
            V v_amt = args90[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_len = v_beatLen({v_env, V(0.5)});
            V v_u = (v_beatSince({v_env, V(0.5)}) / minimum({(v_len * V(0.95)), V(0.6)}));
            if(V(v_u >= V(1))){
                return V{};
            }
            V v_S = v_seqOf({v_env, v_it});
            V v_lay = v_layOf({v_it});
            V v_vis = v_lay.invoke(L"filter"_k, {formula([&](Arguments args91) mutable -> V {
                V v_g = args91[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            if(V(!v_vis[L"length"_k])){
                return V{};
            }
            V v_idx = v_beatIdx({v_env, V(0.5)});
            V v_gi;
            if(v_S[L"single"_k]){
                if(V(v_S.invoke(L"idx"_k, {V(0)}) != (((v_idx % v_S[L"tot"_k]) + v_S[L"tot"_k]) % v_S[L"tot"_k]))){
                    return V{};
                }
                (v_gi = v_vis[V(0)][L"i"_k]);
            }else{
                (v_gi = v_vis[(((v_idx % v_vis[L"length"_k]) + v_vis[L"length"_k]) % v_vis[L"length"_k])][L"i"_k]);
            }
            V v_h = (V(v_u < V(0.35)) ? v_E[L"outCubic"_k]({(v_u / V(0.35))}) : (V(std::cos((((((v_u - V(0.35)) / V(0.65)) * V(3.141592653589793)) * V(1.5))).number())) * V(std::exp((((-(v_u - V(0.35))) * V(3.2))).number()))));
            V v_th = (((V(17) * v_k) * v_h) * v_DEG);
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_addC({v_it, formula([=](Arguments args92) mutable -> V {
                V v_i = args92[0];
                V v_g = args92[1];
                if(V(v_i != v_gi)){
                    return V(nullptr);
                }
                V v_hh = ((v_g[L"h"_k] * v_sy0) * V(0.5));
                return (v_g[L"r90"_k] ? record({{L"rot"_k, ((v_th / v_DEG) * V(0.6))}}) : record({{L"dx"_k, (v_hh * V(std::sin((v_th).number())))}, {L"dy"_k, (v_hh * (V(1) - V(std::cos((v_th).number()))))}, {L"rot"_k, (v_th / v_DEG)}}));
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkKaraoke"_k) = record({
        {L"name"_k, L"カラオケ塗り"_v},
        {L"en"_k, L"Karaoke Fill"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"still"_v},
        {L"apply"_k, formula([=](Arguments args93) mutable -> V {
            V v_env = args93[0];
            V v_it = args93[1];
            V v_amt = args93[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(([&](V t)->V{return bool(t) ? t : V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) < V(0.5));})(V(v_k < V(0.01)))){
                return V{};
            }
            V v_S = v_seqOf({v_env, v_it});
            V v_N = v_cutN({v_env});
            V v_per = root[L"clamp"_k]({(V(1.5) + (v_N * V(0.16))), V(2.2), V(4)});
            V v_T = (v_env[L"ltb"_k] - V(0.25));
            if(V(v_T < V(0))){
                return V{};
            }
            V v_u = v_frac({(v_T / v_per)});
            V v_F = v_E[L"inOutSine"_k]({root[L"clamp"_k]({(v_u / V(0.5))})});
            V v_Tl = v_E[L"inOutSine"_k]({root[L"clamp"_k]({((v_u - V(0.62)) / V(0.38))})});
            if(v_S[L"single"_k]){
                V v_a = (v_S.invoke(L"idx"_k, {V(0)}) / v_S[L"tot"_k]);
                V v_b = ((v_S.invoke(L"idx"_k, {V(0)}) + V(1)) / v_S[L"tot"_k]);
                (v_F = root[L"clamp"_k]({((v_F - v_a) / (v_b - v_a))}));
                (v_Tl = root[L"clamp"_k]({((v_Tl - v_a) / (v_b - v_a))}));
            }
            if(V((v_F - v_Tl) < V(0.004))){
                return V{};
            }
            V v_acc = v_accFor({v_env, v_it});
            V v_kk = minimum({V(1), v_k});
            V v_sz = v_it[L"size"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            v_chainPost({v_it, formula([=](Arguments args94) mutable -> V {
                V v_env2 = args94[0];
                V v_it2 = args94[1];
                if(V(v_env2[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                V v_bb = v_dBox({v_it2, (v_sz * V(0.2))});
                V v_ctx = v_env2[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                if(v_vert){
                    v_ctx.invoke(L"rect"_k, {v_bb[L"x0"_k], (v_bb[L"y0"_k] + (v_bb[L"h"_k] * v_Tl)), v_bb[L"w"_k], (v_bb[L"h"_k] * (v_F - v_Tl))});
                }else{
                    v_ctx.invoke(L"rect"_k, {(v_bb[L"x0"_k] + (v_bb[L"w"_k] * v_Tl)), v_bb[L"y0"_k], (v_bb[L"w"_k] * (v_F - v_Tl)), v_bb[L"h"_k]});
                }
                v_ctx.invoke(L"clip"_k);
                root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, record({{L"color"_k, v_acc}, {L"strokeColor"_k, (([&](V t)->V{return bool(t) ? t : V(!V(v_it2[L"stroke"_k] > V(0)));})(V(v_it2[L"fill"_k] == V(false))) ? v_acc : v_it2[L"strokeColor"_k])}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"alpha"_k, (([&](V t)->V{return t.present() ? t : V(1);})(v_it2[L"alpha"_k]) * v_kk)}})})});
                v_ctx.invoke(L"restore"_k);
                return {};
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkPairUp"_k) = record({
        {L"name"_k, L"寄り添う"_v},
        {L"en"_k, L"Pair Up"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args95) mutable -> V {
            V v_env = args95[0];
            V v_it = args95[1];
            V v_amt = args95[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_per = (([&](V t)->V{return bool(t) ? v_env[L"beat"_k][L"len"_k] : t;})(v_env[L"beat"_k]) ? (v_env[L"beat"_k][L"len"_k] * V(2)) : V(1.5));
            V v_T = (v_env[L"ltb"_k] / v_per);
            V v_cyc = V(std::floor((v_T).number()));
            V v_e = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_T - v_cyc) / V(0.4))})});
            V v_sz = v_it[L"size"_k];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_single = v_isSingle({v_env, v_it});
            V v_mi = round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])));
            V v_N = v_cutN({v_env});
            V v_side = formula([=](Arguments args96) mutable -> V {
                V v_ci = args96[0];
                V v_n = args96[1];
                V v_par = args96[2];
                return (V(((((v_ci - v_par) % V(2)) + V(2)) % V(2)) == V(0)) ? (V((v_ci + V(1)) < v_n) ? V(1) : V(0)) : (V((v_ci - V(1)) >= v_par) ? (-V(1)) : V(0)));
            });
            v_addC({v_it, formula([=](Arguments args97) mutable -> V {
                V v_i = args97[0];
                V v_g = args97[1];
                V v_ci = (v_single ? v_mi : v_g[L"ci"_k]);
                V v_n = (v_single ? v_N : v_g[L"n"_k]);
                V v_v = root[L"lerp"_k]({v_side({v_ci, v_n, ((v_cyc + V(1)) % V(2))}), v_side({v_ci, v_n, (v_cyc % V(2))}), v_e});
                if(V(!v_v)){
                    return V(nullptr);
                }
                return (v_vert ? record({{L"dy"_k, (((v_v * v_sz) * V(0.06)) * v_k)}}) : record({{L"dx"_k, (((v_v * v_sz) * V(0.06)) * v_k)}, {L"rot"_k, ((v_v * V(5)) * v_k)}}));
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkRippleOut"_k) = record({
        {L"name"_k, L"波紋"_v},
        {L"en"_k, L"Ripple Out"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args98) mutable -> V {
            V v_env = args98[0];
            V v_it = args98[1];
            V v_amt = args98[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_cyc;
            V v_since;
            if(([&](V t)->V{return bool(t) ? v_env[L"beat"_k][L"len"_k] : t;})(v_env[L"beat"_k])){
                V v_L = v_env[L"beat"_k][L"len"_k];
                V v_bi = v_env[L"beat"_k][L"index"_k];
                (v_cyc = V(std::floor(((v_bi / V(4))).number())));
                (v_since = (((((v_bi % V(4)) + V(4)) % V(4)) * v_L) + v_env[L"beat"_k][L"since"_k]));
            }else{
                V v_per = V(2.3);
                V v_T = (v_env[L"ltb"_k] - V(0.3));
                if(V(v_T < V(0))){
                    return V{};
                }
                (v_cyc = V(std::floor(((v_T / v_per)).number())));
                (v_since = (v_T - (v_cyc * v_per)));
            }
            V v_ord = v_orderOf({v_env, v_it});
            V v_e0 = root[L"r"_k]({v_cseed({v_env}), v_cyc, V(761)});
            V v_N = v_cutN({v_env});
            V v_sz = v_it[L"size"_k];
            V v_A = v_axisOf({v_it});
            V v_span = (maximum({V(3), minimum({v_N, V(16)})}) * V(0.075));
            v_addC({v_it, formula([=](Arguments args99) mutable -> V {
                V v_i = args99[0];
                V v_g = args99[1];
                V v_n = args99[2];
                V v_d = V(std::abs(((v_ord({v_i, v_n}) - v_e0)).number()));
                V v_tau = (v_since - ((v_d * v_span) * V(2.2)));
                if(V(v_tau <= V(0))){
                    return V(nullptr);
                }
                V v_y = ((V(std::exp((((-v_tau) * V(3))).number())) * V(std::sin(((v_tau * V(12))).number()))) / (V(1) + (v_d * V(1.4))));
                if(V(V(std::abs((v_y).number())) < V(0.004))){
                    return V(nullptr);
                }
                return v_across({v_A, ((((-v_y) * v_sz) * V(0.17)) * v_k), record({{L"s"_k, (V(1) + ((V(0.06) * v_y) * v_k))}})});
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkZigzagFlip"_k) = record({
        {L"name"_k, L"互い違い拍"_v},
        {L"en"_k, L"Zigzag Flip"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"jitter"_v},
        {L"apply"_k, formula([=](Arguments args100) mutable -> V {
            V v_env = args100[0];
            V v_it = args100[1];
            V v_amt = args100[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_s = v_beatSince({v_env, V(0.55)});
            V v_idx = v_beatIdx({v_env, V(0.55)});
            V v_to = ((v_idx % V(2)) ? V(1) : (-V(1)));
            V v_v = (((root[L"lerp"_k]({(-v_to), v_to, v_E[L"outBack"_k]({root[L"clamp"_k]({(v_s / V(0.16))}), V(2.4)})}) * v_it[L"size"_k]) * V(0.042)) * v_k);
            V v_single = v_isSingle({v_env, v_it});
            V v_mi = round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])));
            V v_A = v_axisOf({v_it});
            v_addC({v_it, formula([=](Arguments args101) mutable -> V {
                V v_i = args101[0];
                V v_g = args101[1];
                return v_across({v_A, ((((v_single ? v_mi : v_g[L"ci"_k]) % V(2)) ? V(1) : (-V(1))) * v_v)});
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkSpinOne"_k) = record({
        {L"name"_k, L"一字くるり"_v},
        {L"en"_k, L"Spin One"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"glitchtick"_v},
        {L"apply"_k, formula([=](Arguments args102) mutable -> V {
            V v_env = args102[0];
            V v_it = args102[1];
            V v_amt = args102[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_per = V(1.5);
            V v_T = (v_env[L"ltb"_k] - V(0.35));
            if(V(v_T < V(0))){
                return V{};
            }
            V v_cyc = V(std::floor(((v_T / v_per)).number()));
            V v_u = ((v_T - (v_cyc * v_per)) / V(0.8));
            if(V(v_u >= V(1))){
                return V{};
            }
            V v_S = v_seqOf({v_env, v_it});
            V v_lay = v_layOf({v_it});
            V v_vis = v_lay.invoke(L"filter"_k, {formula([&](Arguments args103) mutable -> V {
                V v_g = args103[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            if(V(!v_vis[L"length"_k])){
                return V{};
            }
            V v_cs = v_cseed({v_env});
            V v_pick = root[L"h"_k]({v_cs, v_cyc, V(771)});
            V v_gi;
            if(v_S[L"single"_k]){
                if(V(v_S.invoke(L"idx"_k, {V(0)}) != (v_pick % v_S[L"tot"_k]))){
                    return V{};
                }
                (v_gi = v_vis[V(0)][L"i"_k]);
            }else{
                (v_gi = v_vis[(v_pick % v_vis[L"length"_k])][L"i"_k]);
            }
            V v_dir = ((root[L"h"_k]({v_cs, v_cyc, V(772)}) & V(1)) ? V(1) : (-V(1)));
            V v_full = V(v_motionK({v_env}) >= V(0.4));
            V v_rot = (v_full ? (((v_dir * V(360)) * v_E[L"inOutCubic"_k]({v_u})) * v_amt) : (((v_dir * V(14)) * v_k) * V(std::sin(((v_TAU * v_u)).number()))));
            V v_s = (V(1) + ((V(0.12) * V(std::sin(((V(3.141592653589793) * v_u)).number()))) * minimum({V(1), v_k})));
            v_addC({v_it, formula([=](Arguments args104) mutable -> V {
                V v_i = args104[0];
                return (V(v_i == v_gi) ? record({{L"rot"_k, v_rot}, {L"s"_k, v_s}}) : V(nullptr));
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkBlink"_k) = record({
        {L"name"_k, L"まばたき"_v},
        {L"en"_k, L"Blink"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"glitch"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"glitchtick"_v},
        {L"apply"_k, formula([=](Arguments args105) mutable -> V {
            V v_env = args105[0];
            V v_it = args105[1];
            V v_amt = args105[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_per = V(2.5);
            V v_T = (v_env[L"ltb"_k] - V(0.7));
            if(V(v_T < V(0))){
                return V{};
            }
            V v_cyc = V(std::floor(((v_T / v_per)).number()));
            V v_tau = (v_T - (v_cyc * v_per));
            V v_twice = V(root[L"r"_k]({v_cseed({v_env}), v_cyc, V(781)}) < V(0.4));
            if(V(v_tau > V(0.75))){
                return V{};
            }
            V v_ord = v_orderOf({v_env, v_it});
            V v_kk = minimum({V(1), v_k});
            V v_D = V(0.2);
            V v_shut = formula([=](Arguments args106) mutable -> V {
                V v_x = args106[0];
                return (([&](V t)->V{return bool(t) ? V(v_x < v_D) : t;})(V(v_x > V(0))) ? V(std::pow((V(std::sin((((V(3.141592653589793) * v_x) / v_D)).number()))).number(), (V(0.8)).number())) : V(0));
            });
            v_addC({v_it, formula([=](Arguments args107) mutable -> V {
                V v_i = args107[0];
                V v_g = args107[1];
                V v_n = args107[2];
                V v_x = (v_tau - (v_ord({v_i, v_n}) * V(0.09)));
                V v_c = maximum({v_shut({v_x}), (v_twice ? v_shut({(v_x - V(0.3))}) : V(0))});
                if(V(v_c <= V(0))){
                    return V(nullptr);
                }
                V v_f = (V(1) - ((V(0.62) * v_kk) * v_c));
                return (v_g[L"r90"_k] ? record({{L"sx"_k, v_f}}) : record({{L"sy"_k, v_f}}));
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkStairStep"_k) = record({
        {L"name"_k, L"階段送り"_v},
        {L"en"_k, L"Stair Step"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"jitter"_v},
        {L"apply"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V v_it = args108[1];
            V v_amt = args108[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_b;
            V v_e;
            if(v_env[L"beat"_k]){
                (v_b = v_env[L"beat"_k][L"index"_k]);
                (v_e = root[L"clamp"_k]({(v_env[L"beat"_k][L"since"_k] / V(0.07))}));
            }else{
                V v_q = (v_env[L"step"_k] / V(9));
                (v_b = V(std::floor((v_q).number())));
                (v_e = root[L"clamp"_k]({(((v_q - v_b) * V(9)) / V(2))}));
            }
            V v_single = v_isSingle({v_env, v_it});
            V v_mi = round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])));
            V v_A = v_axisOf({v_it});
            V v_d = ((v_it[L"size"_k] * V(0.05)) * v_k);
            V v_lvl = formula([=](Arguments args109) mutable -> V {
                V v_ci = args109[0];
                V v_bb = args109[1];
                return (((((v_ci - v_bb) % V(3)) + V(3)) % V(3)) - V(1));
            });
            v_addC({v_it, formula([=](Arguments args110) mutable -> V {
                V v_i = args110[0];
                V v_g = args110[1];
                V v_ci = (v_single ? v_mi : v_g[L"ci"_k]);
                return v_across({v_A, ((-root[L"lerp"_k]({v_lvl({v_ci, (v_b - V(1))}), v_lvl({v_ci, v_b}), v_e})) * v_d)});
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkBigSmall"_k) = record({
        {L"name"_k, L"大小交代"_v},
        {L"en"_k, L"Big Small Swap"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"breathe"_v},
        {L"apply"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V v_it = args111[1];
            V v_amt = args111[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_v = ((root[L"clamp"_k]({(V(std::sin(((((v_env[L"ltb"_k] * v_TAU) / V(3.2)) + v_cphase({v_env}))).number())) * V(1.7)), (-V(1)), V(1)}) * V(0.1)) * minimum({v_k, V(1.3)}));
            V v_single = v_isSingle({v_env, v_it});
            V v_mi = round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])));
            V v_sy0 = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            v_addC({v_it, formula([=](Arguments args112) mutable -> V {
                V v_i = args112[0];
                V v_g = args112[1];
                V v_s = (V(1) + (((v_single ? v_mi : v_g[L"ci"_k]) % V(2)) ? v_v : (-v_v)));
                return (v_vert ? record({{L"s"_k, v_s}}) : record({{L"s"_k, v_s}, {L"dy"_k, ((((-(v_s - V(1))) * v_g[L"h"_k]) * v_sy0) * V(0.36))}}));
            })});
            return {};
        })}
    }));
    (v_H.at(L"xkCradle"_k) = record({
        {L"name"_k, L"振り子玉"_v},
        {L"en"_k, L"Newton's Cradle"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"wave"_v},
        {L"apply"_k, formula([=](Arguments args113) mutable -> V {
            V v_env = args113[0];
            V v_it = args113[1];
            V v_amt = args113[2];
            V v_k = (v_amt * v_motionK({v_env}));
            if(V(v_k < V(0.01))){
                return V{};
            }
            V v_half = (([&](V t)->V{return bool(t) ? v_env[L"beat"_k][L"len"_k] : t;})(v_env[L"beat"_k]) ? maximum({V(0.35), v_env[L"beat"_k][L"len"_k]}) : V(0.62));
            V v_T = (v_env[L"ltb"_k] / v_half);
            V v_hc = V(std::floor((v_T).number()));
            V v_u = (v_T - v_hc);
            V v_end = ((v_hc % V(2)) ? (-V(1)) : V(1));
            V v_sw = V(std::sin(((V(3.141592653589793) * v_u)).number()));
            V v_th = (((V(13) * v_k) * v_sw) * v_DEG);
            V v_sz = v_it[L"size"_k];
            V v_L = (v_sz * V(1.25));
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_single = v_isSingle({v_env, v_it});
            V v_mi = round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])));
            V v_N = v_cutN({v_env});
            V v_lay = v_layOf({v_it});
            V v_first = list({});
            V v_last = list({});
            V sourceentry114 = v_lay;
            for(V entry114 : sourceentry114.each()){
                verifyBudget();
                V v_g = entry114;
                if(v_isSp({v_g[L"ch"_k]})){
                    continue;
                }
                if(V(!(v_first[v_g[L"li"_k]]).present())){
                    (v_first.at(v_g[L"li"_k]) = v_g[L"ci"_k]);
                }
                (v_last.at(v_g[L"li"_k]) = v_g[L"ci"_k]);
            }
            V v_knock = (((V(std::exp((((-v_u) * V(14))).number())) * v_sz) * V(0.012)) * v_k);
            v_addC({v_it, formula([=](Arguments args115) mutable -> V {
                V v_i = args115[0];
                V v_g = args115[1];
                V v_ci = (v_single ? v_mi : v_g[L"ci"_k]);
                V v_a = (v_single ? V(0) : v_first[v_g[L"li"_k]]);
                V v_b = (v_single ? (v_N - V(1)) : v_last[v_g[L"li"_k]]);
                if(V(v_a == v_b)){
                    return (v_vert ? V(nullptr) : record({{L"rot"_k, (((v_end * v_sw) * V(3)) * v_k)}}));
                }
                if(V(v_ci == (V(v_end > V(0)) ? v_b : v_a))){
                    V v_out = ((v_end * v_L) * V(std::sin((v_th).number())));
                    V v_up = ((-v_L) * (V(1) - V(std::cos((v_th).number()))));
                    return (v_vert ? record({{L"dy"_k, v_out}, {L"dx"_k, (-v_up)}}) : record({{L"dx"_k, v_out}, {L"dy"_k, v_up}, {L"rot"_k, (((-v_end) * v_th) / v_DEG)}}));
                }
                return (v_vert ? record({{L"dy"_k, (v_end * v_knock)}}) : record({{L"dx"_k, (v_end * v_knock)}}));
            })});
            return {};
        })}
    }));
    V sourceentry116 = keys(v_H);
    for(V entry116 : sourceentry116.each()){
        verifyBudget();
        V v_k = entry116;
        root[L"register"_k]({L"hold"_v, v_k, v_H[v_k], v_P});
    }
}
}
