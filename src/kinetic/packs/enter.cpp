// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_enter
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_enter(V root){
    V v_mergeChar=deferred();
    V v_addPre=deferred();
    V v_addPost=deferred();
    V v_glyphs=deferred();
    V v_box=deferred();
    V v_toLocal=deferred();
    V v_clipLocal=deferred();
    V v_postLocal=deferred();
    V v_dRange=deferred();
    V v_scaleAbout=deferred();
    V v_setTrack=deferred();
    V v_hBands=deferred();
    V v_masked=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"enter"_v;
    V v_DEG = root[L"DEG"_k];
    V v_TAU = root[L"TAU"_k];
    V v_PI = V(3.141592653589793);
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_HIDE = record({{L"hide"_k, V(true)}});
    V v_oQuart = formula([=](Arguments args1) mutable -> V {
        V v_x = args1[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(4)).number())));
    });
    V v_oQuint = formula([=](Arguments args2) mutable -> V {
        V v_x = args2[0];
        return (V(1) - V(std::pow(((V(1) - v_clamp({v_x}))).number(), (V(5)).number())));
    });
    V v_ioQuart = formula([=](Arguments args3) mutable -> V {
        V v_x = args3[0];
        (v_x = v_clamp({v_x}));
        return (V(v_x < V(0.5)) ? ((((V(8) * v_x) * v_x) * v_x) * v_x) : (V(1) - (V(std::pow(((((-V(2)) * v_x) + V(2))).number(), (V(4)).number())) / V(2))));
    });
    V v_oBack = formula([=](Arguments args4) mutable -> V {
        V v_x = args4[0];
        V v_s = args4[1];
        return v_E[L"outBack"_k]({v_clamp({v_x}), v_s});
    });
    V v_stg = formula([=](Arguments args5) mutable -> V {
        V v_p = args5[0];
        V v_k = args5[1];
        V v_spread = args5[2];
        return v_clamp({((v_p - (v_spread * v_k)) / (V(1) - v_spread))});
    });
    V v_ordLR = formula([=](Arguments args6) mutable -> V {
        V v_i = args6[0];
        V v_n = args6[1];
        return (V(v_n > V(1)) ? (v_i / (v_n - V(1))) : V(0));
    });
    V v_ordC = formula([=](Arguments args7) mutable -> V {
        V v_i = args7[0];
        V v_n = args7[1];
        return (V(v_n > V(1)) ? (V(std::abs(((v_i - ((v_n - V(1)) / V(2)))).number())) / ((v_n - V(1)) / V(2))) : V(0));
    });
    V v_isHex = formula([=](Arguments args8) mutable -> V {
        V v_c = args8[0];
        return ([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c[L"length"_k] == V(4));})(V(v_c[L"length"_k] == V(7))) : t;})(([&](V t)->V{return bool(t) ? V(v_c[V(0)] == L"#"_v) : t;})(V(kindOf(v_c) == L"string"_v)));
    });
    V v_colOf = formula([=](Arguments args9) mutable -> V {
        V v_it = args9[0];
        return (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : L"#ffffff"_v);
    });
    V v_pick = formula([=](Arguments args10) mutable -> V {
        V v_cs = argsList(args10, 0);
        return ([&](V t)->V{return bool(t) ? t : L"#ffffff"_v;})(v_cs.invoke(L"find"_k, {v_isHex}));
    });
    V v_dirOf = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_salt = args11[1];
        return (V(root[L"r"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), v_salt, V(5)}) < V(0.5)) ? (-V(1)) : V(1));
    });
    V v_glyphN = formula([=](Arguments args12) mutable -> V {
        V v_it = args12[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k])).invoke(L"replace"_k, {regex(L"\\s", L"g"), L""_v})})[L"length"_k];
    });
    bindFormula(v_mergeChar, [=](Arguments args13) mutable -> V {
        V v_fns = args13[0];
        if(V(v_fns[L"length"_k] == V(1))){
            return v_fns[V(0)];
        }
        return formula([=](Arguments args14) mutable -> V {
            V v_i = args14[0];
            V v_g = args14[1];
            V v_n = args14[2];
            V v_o = V(nullptr);
            for(V v_k = V(0); V(v_k < v_fns[L"length"_k]); (v_k++)){
                verifyBudget();
                V v_r = v_fns[v_k]({v_i, v_g, v_n});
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
    });
    bindFormula(v_addPre, [=](Arguments args15) mutable -> V {
        V v_it = args15[0];
        V v_fn = args15[1];
        V v_prev = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = (v_prev ? formula([=](Arguments args16) mutable -> V {
            V v_env = args16[0];
            V v_x = args16[1];
            v_prev({v_env, v_x});
            v_fn({v_env, v_x});
            return {};
        }) : v_fn));
        return {};
    });
    bindFormula(v_addPost, [=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_fn = args17[1];
        V v_prev = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_prev ? formula([=](Arguments args18) mutable -> V {
            V v_env = args18[0];
            V v_x = args18[1];
            V v_bb = args18[2];
            v_prev({v_env, v_x, v_bb});
            v_fn({v_env, v_x, v_bb});
            return {};
        }) : v_fn));
        return {};
    });
    bindFormula(v_glyphs, [=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_fn = args19[1];
        if(V(!v_it[L"charFns"_k])){
            (v_it.at(L"charFns"_k) = list({}));
        }
        v_it[L"charFns"_k].invoke(L"push"_k, {v_fn});
        if(V(!v_it[L"_enterFix"_k])){
            (v_it.at(L"_enterFix"_k) = V(true));
            v_addPre({v_it, formula([=](Arguments args20) mutable -> V {
                V v_env = args20[0];
                V v_x = args20[1];
                if(([&](V t)->V{return bool(t) ? V(v_x[L"charFns"_k][L"length"_k] > V(1)) : t;})(v_x[L"charFns"_k])){
                    (v_x.at(L"charFn"_k) = v_mergeChar({v_x[L"charFns"_k]}));
                }
                return {};
            })});
        }
        return v_fn;
    });
    bindFormula(v_box, [=](Arguments args21) mutable -> V {
        V v_it = args21[0];
        V v_m = root[L"measure"_k]({v_it});
        V v_x0 = (v_it[L"vertical"_k] ? ((-v_m[L"w"_k]) / V(2)) : (V(v_it[L"align"_k] == L"left"_v) ? V(0) : (V(v_it[L"align"_k] == L"right"_v) ? (-v_m[L"w"_k]) : ((-v_m[L"w"_k]) / V(2)))));
        V v_y0 = (([&](V t)->V{return bool(t) ? V(v_it[L"align"_k] == L"left"_v) : t;})(v_it[L"vertical"_k]) ? V(0) : ((-v_m[L"h"_k]) / V(2)));
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, (v_x0 + v_m[L"w"_k])}, {L"y1"_k, (v_y0 + v_m[L"h"_k])}, {L"w"_k, v_m[L"w"_k]}, {L"h"_k, v_m[L"h"_k]}, {L"cx"_k, (v_x0 + (v_m[L"w"_k] / V(2)))}, {L"cy"_k, (v_y0 + (v_m[L"h"_k] / V(2)))}, {L"lay"_k, v_m[L"lay"_k]}});
    });
    bindFormula(v_toLocal, [=](Arguments args22) mutable -> V {
        V v_ctx = args22[0];
        V v_it = args22[1];
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        if(v_it[L"skew"_k]){
            v_ctx.invoke(L"transform"_k, {V(1), V(0), V(std::tan(((v_it[L"skew"_k] * v_DEG)).number())), V(1), V(0), V(0)});
        }
        return {};
    });
    bindFormula(v_clipLocal, [=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        V v_fn = args23[1];
        (v_it.at(L"clipFn"_k) = formula([=](Arguments args24) mutable -> V {
            V v_ctx = args24[0];
            V v_env = args24[1];
            V v_x = args24[2];
            V v_b = v_box({v_x});
            v_ctx.invoke(L"save"_k);
            v_toLocal({v_ctx, v_x});
            v_fn({v_ctx, v_b, v_x, v_env});
            v_ctx.invoke(L"restore"_k);
            return {};
        }));
        return {};
    });
    bindFormula(v_postLocal, [=](Arguments args25) mutable -> V {
        V v_it = args25[0];
        V v_fn = args25[1];
        v_addPost({v_it, formula([=](Arguments args26) mutable -> V {
            V v_env = args26[0];
            V v_x = args26[1];
            V v_A = v_clamp({([&](V t)->V{return t.present() ? t : V(1);})(v_x[L"alpha"_k])});
            if(V(v_A <= V(0.01))){
                return V{};
            }
            V v_b = v_box({v_x});
            V v_ctx = v_env[L"ctx"_k];
            v_ctx.invoke(L"save"_k);
            v_toLocal({v_ctx, v_x});
            {OnExit cleanup27{[&](){
                v_ctx.invoke(L"restore"_k);
                (v_ctx.at(L"globalAlpha"_k) = V(1));
            }}; {
                v_fn({v_env, v_b, v_x, v_A});
            }}
            return {};
        })});
        return {};
    });
    bindFormula(v_dRange, [=](Arguments args28) mutable -> V {
        V v_it = args28[0];
        V v_b = args28[1];
        V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        V v_x0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y0 = V(1000000000);
        V v_y1 = (-V(1000000000));
        V sourceentry29 = list({list({v_b[L"x0"_k], v_b[L"y0"_k]}), list({v_b[L"x1"_k], v_b[L"y0"_k]}), list({v_b[L"x0"_k], v_b[L"y1"_k]}), list({v_b[L"x1"_k], v_b[L"y1"_k]})});
        for(V entry29 : sourceentry29.each()){
            verifyBudget();
            V item30 = entry29;
            V v_u = item30[0u];
            V v_v = item30[1u];
            V v_X = ((v_it[L"x"_k] + (v_c * v_u)) - (v_s * v_v));
            V v_Y = ((v_it[L"y"_k] + (v_s * v_u)) + (v_c * v_v));
            (v_x0 = minimum({v_x0, v_X}));
            (v_x1 = maximum({v_x1, v_X}));
            (v_y0 = minimum({v_y0, v_Y}));
            (v_y1 = maximum({v_y1, v_Y}));
        }
        return record({{L"x0"_k, v_x0}, {L"x1"_k, v_x1}, {L"y0"_k, v_y0}, {L"y1"_k, v_y1}});
    });
    bindFormula(v_scaleAbout, [=](Arguments args31) mutable -> V {
        V v_it = args31[0];
        V v_k = args31[1];
        V v_b = args31[2];
        if(V(v_k == V(1))){
            return V{};
        }
        (v_b = ([&](V t)->V{return bool(t) ? t : v_box({v_it});})(v_b));
        (v_it.at(L"size"_k) *= v_k);
        V v_cx = (v_b[L"cx"_k] * (v_k - V(1)));
        V v_cy = (v_b[L"cy"_k] * (v_k - V(1)));
        if(([&](V t)->V{return bool(t) ? t : v_cy;})(v_cx)){
            V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
            V v_c = V(std::cos((v_r).number()));
            V v_s = V(std::sin((v_r).number()));
            (v_it.at(L"x"_k) -= ((v_c * v_cx) - (v_s * v_cy)));
            (v_it.at(L"y"_k) -= ((v_s * v_cx) + (v_c * v_cy)));
        }
        return {};
    });
    bindFormula(v_setTrack, [=](Arguments args32) mutable -> V {
        V v_it = args32[0];
        V v_tr = args32[1];
        V v_b0 = v_box({v_it});
        (v_it.at(L"track"_k) = v_tr);
        V v_b1 = v_box({v_it});
        V v_cx = (v_b1[L"cx"_k] - v_b0[L"cx"_k]);
        V v_cy = (v_b1[L"cy"_k] - v_b0[L"cy"_k]);
        if(([&](V t)->V{return bool(t) ? t : v_cy;})(v_cx)){
            V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
            V v_c = V(std::cos((v_r).number()));
            V v_s = V(std::sin((v_r).number()));
            (v_it.at(L"x"_k) -= ((v_c * v_cx) - (v_s * v_cy)));
            (v_it.at(L"y"_k) -= ((v_s * v_cx) + (v_c * v_cy)));
        }
        return {};
    });
    bindFormula(v_hBands, [=](Arguments args33) mutable -> V {
        V v_it = args33[0];
        V v_n = args33[1];
        V v_dxFn = args33[2];
        V v_R = v_dRange({v_it, v_box({v_it})});
        V v_pad = (v_it[L"size"_k] * V(0.3));
        V v_y0 = (v_R[L"y0"_k] - v_pad);
        V v_h = ((v_R[L"y1"_k] - v_R[L"y0"_k]) + (v_pad * V(2)));
        V v_cuts = list({V(0)});
        for(V v_i = V(1); V(v_i < v_n); (v_i++)){
            verifyBudget();
            v_cuts.invoke(L"push"_k, {root[L"r"_k]({(v_it[L"seed"_k] | V(0)), v_n, v_i, V(3)})});
        }
        v_cuts.invoke(L"push"_k, {V(1)});
        v_cuts.invoke(L"sort"_k, {formula([&](Arguments args34) mutable -> V {
            V v_a = args34[0];
            V v_b = args34[1];
            return (v_a - v_b);
        })});
        V v_out = list({});
        for(V v_i = V(0); V(v_i < (v_cuts[L"length"_k] - V(1))); (v_i++)){
            verifyBudget();
            v_out.invoke(L"push"_k, {list({(v_y0 + (v_cuts[v_i] * v_h)), (v_y0 + (v_cuts[(v_i + V(1))] * v_h)), v_dxFn({v_i})})});
        }
        return v_out;
    });
    bindFormula(v_masked, [=](Arguments args35) mutable -> V {
        V v_g = args35[0];
        V v_fx = args35[1];
        V v_fy = args35[2];
        V v_isx = args35[3];
        V v_isy = args35[4];
        V v_o = record({{L"dx"_k, ((v_fx * v_g[L"w"_k]) * v_isx)}, {L"dy"_k, ((v_fy * v_g[L"h"_k]) * v_isy)}});
        if(v_g[L"r90"_k]){
            (v_o.at(L"a"_k) = v_clamp({(V(1) - (maximum({V(std::abs((v_fx).number())), V(std::abs((v_fy).number()))}) * V(1.4)))}));
            return v_o;
        }
        (v_o.at(L"clipX"_k) = list({((-V(2)) - v_fx), (V(2) - v_fx)}));
        (v_o.at(L"clipY"_k) = list({((-V(0.66)) - v_fy), (V(0.66) - v_fy)}));
        if(v_fx){
            (v_o.at(L"clipX"_k) = list({((-V(0.62)) - v_fx), (V(0.62) - v_fx)}));
        }
        if(V(!v_fy)){
            (v_o.at(L"clipY"_k) = list({(-V(2)), V(2)}));
        }
        return v_o;
    });
    V v_glyphPos = formula([=](Arguments args36) mutable -> V {
        V v_g = args36[0];
        V v_isx = args36[1];
        V v_isy = args36[2];
        return list({((v_g[L"x"_k] + v_g[L"vx"_k]) * v_isx), ((v_g[L"y"_k] + v_g[L"vy"_k]) * v_isy)});
    });
    V v_DEFS = record({{L"riseMask"_k, record({
        {L"name"_k, L"下から出現"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1.4)},
        {L"apply"_k, formula([=](Arguments args37) mutable -> V {
            V v_env = args37[0];
            V v_it = args37[1];
            V v_p = args37[2];
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_glyphs({v_it, formula([=](Arguments args38) mutable -> V {
                V v_i = args38[0];
                V v_g = args38[1];
                V v_n = args38[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                return v_masked({v_g, V(0), (V(1.15) * (V(1) - v_oQuint({v_q}))), v_isx, v_isy});
            })});
            return {};
        })}
    })}, {L"dropMask"_k, record({
        {L"name"_k, L"上から出現"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(1.2)},
        {L"apply"_k, formula([=](Arguments args39) mutable -> V {
            V v_env = args39[0];
            V v_it = args39[1];
            V v_p = args39[2];
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_glyphs({v_it, formula([=](Arguments args40) mutable -> V {
                V v_i = args40[0];
                V v_g = args40[1];
                V v_n = args40[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                return v_masked({v_g, V(0), ((-V(1.15)) * (V(1) - v_oBack({v_q, V(1.35)}))), v_isx, v_isy});
            })});
            return {};
        })}
    })}, {L"slideL"_k, record({
        {L"name"_k, L"左からスライド"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args41) mutable -> V {
            V v_env = args41[0];
            V v_it = args41[1];
            V v_p = args41[2];
            V v_size = v_it[L"size"_k];
            v_glyphs({v_it, formula([=](Arguments args42) mutable -> V {
                V v_i = args42[0];
                V v_g = args42[1];
                V v_n = args42[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.5)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_e = v_oQuint({v_q});
                return record({{L"dx"_k, (((-(V(1) - v_e)) * v_size) * V(0.85))}, {L"a"_k, V(std::pow((v_clamp({(v_q * V(1.6))})).number(), (V(1.6)).number()))}});
            })});
            return {};
        })}
    })}, {L"slideR"_k, record({
        {L"name"_k, L"右からスライド"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args43) mutable -> V {
            V v_env = args43[0];
            V v_it = args43[1];
            V v_p = args43[2];
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_glyphs({v_it, formula([=](Arguments args44) mutable -> V {
                V v_i = args44[0];
                V v_g = args44[1];
                V v_n = args44[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                return v_masked({v_g, (V(1.2) * (V(1) - v_oQuint({v_q}))), V(0), v_isx, v_isy});
            })});
            return {};
        })}
    })}, {L"slideWhole"_k, record({
        {L"name"_k, L"全体スライド"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args45) mutable -> V {
            V v_env = args45[0];
            V v_it = args45[1];
            V v_p = args45[2];
            V v_dir = v_dirOf({v_env, V(11)});
            V v_e = v_oBack({v_p, V(1.7)});
            V v_D = ((v_it[L"size"_k] * (V(v_glyphN({v_it}) <= V(1)) ? V(1.3) : V(3.2))) * (V(0.7) + (V(0.6) * v_env[L"fx"_k][L"motion"_k])));
            if(v_it[L"vertical"_k]){
                (v_it.at(L"y"_k) += ((v_dir * v_D) * (V(1) - v_e)));
            }else{
                (v_it.at(L"x"_k) += ((v_dir * v_D) * (V(1) - v_e)));
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(4))})));
            return {};
        })}
    })}, {L"flipX"_k, record({
        {L"name"_k, L"縦軸フリップ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args46) mutable -> V {
            V v_env = args46[0];
            V v_it = args46[1];
            V v_p = args46[2];
            V v_col = v_colOf({v_it});
            V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
            V v_back = (V(v_it[L"color"_k] == v_env[L"sc"_k][L"accent"_k]) ? v_pick({v_env[L"sc"_k][L"accent2"_k], v_env[L"sc"_k][L"fg"_k]}) : v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]}));
            v_glyphs({v_it, formula([=](Arguments args47) mutable -> V {
                V v_i = args47[0];
                V v_g = args47[1];
                V v_n = args47[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_pop = v_oBack({(v_q / V(0.22)), V(1.6)});
                V v_th = (((V(1) - v_oBack({((v_q - V(0.22)) / V(0.78)), V(1.25)})) * V(180)) * v_DEG);
                V v_c = V(std::cos((v_th).number()));
                V v_sh = V(std::abs((V(std::sin((v_th).number()))).number()));
                if(V(v_c < V(0))){
                    return record({{L"ch"_k, L"■"_v}, {L"sx"_k, maximum({V(0.04), (-v_c)})}, {L"s"_k, (V(1.02) * v_pop)}, {L"color"_k, root[L"mix"_k]({v_back, v_bg, (v_sh * V(0.35))})}, {L"a"_k, v_clamp({(v_q * V(8))})}});
                }
                return record({{L"sx"_k, maximum({V(0.04), v_c})}, {L"color"_k, root[L"mix"_k]({v_col, v_bg, minimum({V(0.5), (v_sh * V(0.5))})})}});
            })});
            return {};
        })}
    })}, {L"flipY"_k, record({
        {L"name"_k, L"横軸フリップ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args48) mutable -> V {
            V v_env = args48[0];
            V v_it = args48[1];
            V v_p = args48[2];
            V v_col = v_colOf({v_it});
            V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
            v_glyphs({v_it, formula([=](Arguments args49) mutable -> V {
                V v_i = args49[0];
                V v_g = args49[1];
                V v_n = args49[2];
                V v_q = v_stg({v_p, v_ordC({v_i, v_n}), V(0.4)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_th = (((V(1) - v_oQuart({v_q})) * V(270)) * v_DEG);
                V v_c = V(std::cos((v_th).number()));
                if(V(V(std::abs((v_c).number())) < V(0.04))){
                    (v_c = (V(v_c < V(0)) ? (-V(0.04)) : V(0.04)));
                }
                return record({{L"sy"_k, v_c}, {L"a"_k, v_clamp({(v_q * V(3))})}, {L"color"_k, root[L"mix"_k]({v_col, v_bg, minimum({V(0.75), ((V(std::abs((V(std::sin((v_th).number()))).number())) * V(0.6)) + (V(v_c < V(0)) ? V(0.2) : V(0)))})})}});
            })});
            return {};
        })}
    })}, {L"domino"_k, record({
        {L"name"_k, L"ドミノ"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args50) mutable -> V {
            V v_dur = args50[0];
            return v_clamp({(v_dur * V(0.42)), V(0.15), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args51) mutable -> V {
            V v_env = args51[0];
            V v_it = args51[1];
            V v_p = args51[2];
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_glyphs({v_it, formula([=](Arguments args52) mutable -> V {
                V v_i = args52[0];
                V v_g = args52[1];
                V v_n = args52[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.55)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_th = (((V(1) - v_oBack({v_q, V(1.5)})) * V(90)) * v_DEG);
                V v_hw = ((v_g[L"w"_k] * v_isx) / V(2));
                V v_hh = ((v_g[L"h"_k] * v_isy) / V(2));
                V v_vx = (-v_hw);
                V v_vy = (-v_hh);
                V v_c = V(std::cos((v_th).number()));
                V v_s = V(std::sin((v_th).number()));
                return record({{L"dx"_k, (((v_c * v_vx) - (v_s * v_vy)) - v_vx)}, {L"dy"_k, (((v_s * v_vx) + (v_c * v_vy)) - v_vy)}, {L"rot"_k, (v_th / v_DEG)}, {L"a"_k, v_clamp({(v_q * V(4))})}});
            })});
            return {};
        })}
    })}, {L"fold"_k, record({
        {L"name"_k, L"折り開き"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args53) mutable -> V {
            V v_env = args53[0];
            V v_it = args53[1];
            V v_p = args53[2];
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_col = v_colOf({v_it});
            V v_bg = v_pick({v_env[L"sc"_k][L"bg"_k]});
            v_glyphs({v_it, formula([=](Arguments args54) mutable -> V {
                V v_i = args54[0];
                V v_g = args54[1];
                V v_n = args54[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.5)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_sy = maximum({V(0.02), v_oBack({v_q, V(1.6)})});
                V v_dy = ((((((v_i % V(2)) ? V(1) : (-V(1))) * (V(1) - v_sy)) * v_g[L"h"_k]) * v_isy) / V(2));
                return record({{L"sy"_k, v_sy}, {L"dy"_k, v_dy}, {L"a"_k, v_clamp({(v_q * V(4))})}, {L"color"_k, root[L"mix"_k]({v_col, v_bg, (v_clamp({(V(1) - v_sy)}) * V(0.6))})}});
            })});
            return {};
        })}
    })}, {L"unroll"_k, record({
        {L"name"_k, L"巻き開き"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args55) mutable -> V {
            V v_env = args55[0];
            V v_it = args55[1];
            V v_p = args55[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_size = v_it[L"size"_k];
            V v_q = formula([=](Arguments args56) mutable -> V {
                V v_i = args56[0];
                V v_n = args56[1];
                return v_stg({v_p, v_ordLR({v_i, v_n}), V(0.5)});
            });
            v_glyphs({v_it, formula([=](Arguments args57) mutable -> V {
                V v_i = args57[0];
                V v_g = args57[1];
                V v_n = args57[2];
                V v_u = v_q({v_i, v_n});
                if(V(v_u <= V(0))){
                    return v_HIDE;
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_e = v_E[L"outCubic"_k]({v_u});
                V v_k = v_lerp({V(0.3), V(1), v_e});
                V v_r = v_lerp({(-V(0.62)), V(0.62), v_e});
                return (v_vert ? record({{L"sy"_k, v_k}, {L"dy"_k, ((((-(V(1) - v_k)) * v_g[L"h"_k]) * v_isy) / V(2))}, {L"clipY"_k, list({(-V(2)), v_r})}, {L"clipX"_k, list({(-V(2)), V(2)})}}) : record({{L"sx"_k, v_k}, {L"dx"_k, ((((-(V(1) - v_k)) * v_g[L"w"_k]) * v_isx) / V(2))}, {L"clipX"_k, list({(-V(2)), v_r})}, {L"clipY"_k, list({(-V(2)), V(2)})}}));
            })});
            v_postLocal({v_it, formula([=](Arguments args58) mutable -> V {
                V v_env2 = args58[0];
                V v_b = args58[1];
                V v_x = args58[2];
                V v_A = args58[3];
                V v_lay = root[L"layoutText"_k]({v_x});
                V v_n = v_lay[L"N"_k];
                V v_t = maximum({V(1.5), (v_size * V(0.028))});
                V sourceentry59 = v_lay;
                for(V entry59 : sourceentry59.each()){
                    verifyBudget();
                    V v_g = entry59;
                    if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
                        continue;
                    }
                    V v_u = v_q({v_g[L"i"_k], v_n});
                    if(([&](V t)->V{return bool(t) ? t : V(v_u >= V(1));})(V(v_u <= V(0)))){
                        continue;
                    }
                    V v_e = v_E[L"outCubic"_k]({v_u});
                    V v_k = v_lerp({V(0.3), V(1), v_e});
                    V v_r = v_lerp({(-V(0.62)), V(0.62), v_e});
                    V v_a = (V(std::pow(((V(1) - v_e)).number(), (V(0.6)).number())) * v_A);
                    V item60 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item60[0u];
                    V v_gy = item60[1u];
                    if(v_vert){
                        V v_y = ((v_gy - ((((V(1) - v_k) * v_g[L"h"_k]) * v_isy) / V(2))) + (((v_r * v_g[L"h"_k]) * v_isy) * v_k));
                        v_env2.invoke(L"rect"_k, {(v_gx - ((v_g[L"w"_k] * v_isx) * V(0.56))), (v_y - (v_t / V(2))), ((v_g[L"w"_k] * v_isx) * V(1.12)), v_t, v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                    }else{
                        V v_X = ((v_gx - ((((V(1) - v_k) * v_g[L"w"_k]) * v_isx) / V(2))) + (((v_r * v_g[L"w"_k]) * v_isx) * v_k));
                        v_env2.invoke(L"rect"_k, {(v_X - (v_t / V(2))), (v_gy - ((v_g[L"h"_k] * v_isy) * V(0.56))), v_t, ((v_g[L"h"_k] * v_isy) * V(1.12)), v_env2[L"sc"_k][L"accent"_k], v_a, V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })}, {L"strokeDraw"_k, record({
        {L"name"_k, L"線画から塗り"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"minDur"_k, V(0.8)},
        {L"inDur"_k, formula([=](Arguments args61) mutable -> V {
            V v_dur = args61[0];
            return v_clamp({(v_dur * V(0.5)), V(0.2), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_it = args62[1];
            V v_p = args62[2];
            (v_it.at(L"dash"_k) = v_E[L"outQuad"_k]({v_clamp({(v_p / V(0.86))})}));
            (v_it.at(L"fillAlpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"fillAlpha"_k]) * root[L"smooth"_k]({V(0.42), V(0.9), v_p})));
            if(V(!V(v_it[L"stroke"_k] > V(0)))){
                (v_it.at(L"stroke"_k) = maximum({V(0.6), ((v_it[L"size"_k] * V(0.032)) * (V(1) - root[L"smooth"_k]({V(0.55), V(0.86), v_p})))}));
            }
            return {};
        })}
    })}, {L"outlineFill"_k, record({
        {L"name"_k, L"輪郭→塗り"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"minDur"_k, V(0.7)},
        {L"inDur"_k, formula([=](Arguments args63) mutable -> V {
            V v_dur = args63[0];
            return v_clamp({(v_dur * V(0.5)), V(0.2), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args64) mutable -> V {
            V v_env = args64[0];
            V v_it = args64[1];
            V v_p = args64[2];
            V v_sw = (V(v_it[L"stroke"_k] > V(0)) ? v_it[L"stroke"_k] : maximum({V(1.2), (v_it[L"size"_k] * V(0.028))}));
            V v_hasFill = V(v_it[L"fill"_k] != V(false));
            V v_q = formula([=](Arguments args65) mutable -> V {
                V v_i = args65[0];
                V v_n = args65[1];
                return v_stg({v_p, v_ordLR({v_i, v_n}), V(0.4)});
            });
            V v_fnOut = formula([=](Arguments args66) mutable -> V {
                V v_i = args66[0];
                V v_g = args66[1];
                V v_n = args66[2];
                V v_u = v_q({v_i, v_n});
                if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_u >= V(0.9)) : t;})(v_hasFill);})(V(v_u <= V(0)))){
                    return v_HIDE;
                }
                V v_e = v_oQuint({(v_u / V(0.35))});
                return record({{L"outline"_k, V(true)}, {L"s"_k, v_lerp({V(1.3), V(1), v_e})}, {L"a"_k, (v_clamp({(v_u * V(5))}) * (V(1) - root[L"smooth"_k]({V(0.68), V(0.9), v_u})))}});
            });
            if(V(!v_hasFill)){
                v_glyphs({v_it, formula([=](Arguments args67) mutable -> V {
                    V v_i = args67[0];
                    V v_g = args67[1];
                    V v_n = args67[2];
                    V v_u = v_q({v_i, v_n});
                    if(V(v_u <= V(0))){
                        return v_HIDE;
                    }
                    if(V(v_u >= V(1))){
                        return V(nullptr);
                    }
                    return record({{L"s"_k, v_lerp({V(1.3), V(1), v_oQuint({(v_u / V(0.35))})})}, {L"a"_k, v_clamp({(v_u * V(5))})}});
                })});
                return V{};
            }
            V v_main = v_glyphs({v_it, formula([=](Arguments args68) mutable -> V {
                V v_i = args68[0];
                V v_g = args68[1];
                V v_n = args68[2];
                V v_u = v_q({v_i, v_n});
                if(V(v_u <= V(0.3))){
                    return v_HIDE;
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                if(v_g[L"r90"_k]){
                    return record({{L"a"_k, v_clamp({((v_u - V(0.3)) / V(0.55))})}});
                }
                V v_f = v_ioQuart({((v_u - V(0.3)) / V(0.55))});
                if(V(v_f >= V(1))){
                    return V(nullptr);
                }
                return record({{L"clipY"_k, list({v_lerp({V(0.66), (-V(0.68)), v_f}), V(0.72)})}, {L"clipX"_k, list({(-V(2)), V(2)})}});
            })});
            v_addPre({v_it, formula([=](Arguments args69) mutable -> V {
                V v_env2 = args69[0];
                V v_x = args69[1];
                V v_others = ([&](V t)->V{return bool(t) ? t : list({});})(v_x[L"charFns"_k]).invoke(L"filter"_k, {formula([&](Arguments args70) mutable -> V {
                    V v_f = args70[0];
                    return V(v_f != v_main);
                })});
                V v_c = assign({record(), v_x, record({{L"charFn"_k, (v_others[L"length"_k] ? v_mergeChar({v_others.invoke(L"concat"_k, {list({v_fnOut})})}) : v_fnOut)}, {L"stroke"_k, v_sw}, {L"strokeColor"_k, ([&](V t)->V{return bool(t) ? t : v_x[L"color"_k];})(v_x[L"strokeColor"_k])}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"dash"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}, {L"blur"_k, V(0)}})});
                root[L"drawItem"_k]({v_env2, v_c});
                return {};
            })});
            return {};
        })}
    })}, {L"splitJoin"_k, record({
        {L"name"_k, L"上下合体"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args71) mutable -> V {
            V v_env = args71[0];
            V v_it = args71[1];
            V v_p = args71[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_dir = v_dirOf({v_env, V(13)});
            V v_q = formula([=](Arguments args72) mutable -> V {
                V v_i = args72[0];
                V v_n = args72[1];
                return v_stg({v_p, v_ordLR({v_i, v_n}), V(0.4)});
            });
            V v_half = formula([=](Arguments args73) mutable -> V {
                V v_g = args73[0];
                V v_u = args73[1];
                V v_sgn = args73[2];
                V v_f = (((v_sgn * v_dir) * V(1.1)) * (V(1) - v_oQuint({v_u})));
                if(v_g[L"r90"_k]){
                    return record({{L"a"_k, v_clamp({(v_u * V(2))})}});
                }
                return (v_vert ? record({{L"dy"_k, ((v_f * v_g[L"h"_k]) * v_isy)}, {L"clipY"_k, list({((-V(0.62)) - v_f), (V(0.62) - v_f)})}, {L"clipX"_k, (V(v_sgn < V(0)) ? list({V(0), V(2)}) : list({(-V(2)), V(0.004)}))}}) : record({{L"dx"_k, ((v_f * v_g[L"w"_k]) * v_isx)}, {L"clipX"_k, list({((-V(0.62)) - v_f), (V(0.62) - v_f)})}, {L"clipY"_k, (V(v_sgn < V(0)) ? list({(-V(2)), V(0.004)}) : list({V(0), V(2)}))}}));
            });
            v_glyphs({v_it, formula([=](Arguments args74) mutable -> V {
                V v_i = args74[0];
                V v_g = args74[1];
                V v_n = args74[2];
                V v_u = v_q({v_i, v_n});
                if(V(v_u <= V(0))){
                    return v_HIDE;
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                return v_half({v_g, v_u, (-V(1))});
            })});
            V v_fnB = formula([=](Arguments args75) mutable -> V {
                V v_i = args75[0];
                V v_g = args75[1];
                V v_n = args75[2];
                V v_u = v_q({v_i, v_n});
                if(([&](V t)->V{return bool(t) ? t : v_g[L"r90"_k];})(([&](V t)->V{return bool(t) ? t : V(v_u >= V(1));})(V(v_u <= V(0))))){
                    return v_HIDE;
                }
                return v_half({v_g, v_u, V(1)});
            });
            v_addPre({v_it, formula([=](Arguments args76) mutable -> V {
                V v_env2 = args76[0];
                V v_x = args76[1];
                root[L"drawItem"_k]({v_env2, assign({record(), v_x, record({{L"charFn"_k, v_fnB}, {L"shadow"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}})})});
                return {};
            })});
            return {};
        })}
    })}, {L"vSlice"_k, record({
        {L"name"_k, L"縦スライス"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args77) mutable -> V {
            V v_env = args77[0];
            V v_it = args77[1];
            V v_p = args77[2];
            V v_b = v_box({v_it});
            V v_R = v_dRange({v_it, v_b});
            V v_size = v_it[L"size"_k];
            V v_pad = (v_size * V(0.3));
            V v_X0 = (v_R[L"x0"_k] - v_pad);
            V v_X1 = (v_R[L"x1"_k] + v_pad);
            V v_n = v_clamp({round(((v_X1 - v_X0) / (v_size * V(0.55)))), V(4), V(8)});
            V v_w = ((v_X1 - v_X0) / v_n);
            V v_dist = (((v_R[L"y1"_k] - v_R[L"y0"_k]) * V(0.9)) + (v_size * V(1.4)));
            (v_it.at(L"vbands"_k) = list({}));
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_e = v_oQuint({v_stg({v_p, v_ordC({v_k, v_n}), V(0.5)})});
                v_it[L"vbands"_k].invoke(L"push"_k, {list({(v_X0 + (v_k * v_w)), ((v_X0 + ((v_k + V(1)) * v_w)) + V(0.6)), ((((v_k % V(2)) ? V(1) : (-V(1))) * v_dist) * (V(1) - v_e))})});
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(3))})));
            return {};
        })}
    })}, {L"shutter"_k, record({
        {L"name"_k, L"シャッター"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args78) mutable -> V {
            V v_env = args78[0];
            V v_it = args78[1];
            V v_p = args78[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_size = v_it[L"size"_k];
            V v_grow = v_oQuint({(v_p / V(0.32))});
            V v_open = v_ioQuart({((v_p - V(0.18)) / V(0.82))});
            V v_m = (v_size * V(0.2));
            v_clipLocal({v_it, formula([=](Arguments args79) mutable -> V {
                V v_ctx = args79[0];
                V v_b = args79[1];
                if(V(v_open <= V(0))){
                    v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                    return V{};
                }
                if(v_vert){
                    V v_hw = (((v_b[L"w"_k] / V(2)) + v_m) * v_open);
                    v_ctx.invoke(L"rect"_k, {(v_b[L"cx"_k] - v_hw), (v_b[L"y0"_k] - v_m), (v_hw * V(2)), (v_b[L"h"_k] + (v_m * V(2)))});
                }else{
                    V v_hh = (((v_b[L"h"_k] / V(2)) + v_m) * v_open);
                    v_ctx.invoke(L"rect"_k, {(v_b[L"x0"_k] - v_m), (v_b[L"cy"_k] - v_hh), (v_b[L"w"_k] + (v_m * V(2))), (v_hh * V(2))});
                }
                return {};
            })});
            v_postLocal({v_it, formula([=](Arguments args80) mutable -> V {
                V v_env2 = args80[0];
                V v_b = args80[1];
                V v_x = args80[2];
                V v_A = args80[3];
                V v_a = ((V(1) - root[L"smooth"_k]({V(0.6), V(0.9), v_p})) * v_A);
                if(V(v_a <= V(0))){
                    return V{};
                }
                V v_t = maximum({V(2), (v_size * V(0.03))});
                V v_col = v_env2[L"sc"_k][L"accent"_k];
                if(v_vert){
                    V v_L = ((v_b[L"h"_k] + (v_m * V(2))) * v_grow);
                    V v_y = (v_b[L"cy"_k] - (v_L / V(2)));
                    V v_hw = (((v_b[L"w"_k] / V(2)) + v_m) * v_open);
                    v_env2.invoke(L"rect"_k, {((v_b[L"cx"_k] - v_hw) - (v_t / V(2))), v_y, v_t, v_L, v_col, v_a, V(false)});
                    if(V(v_open > V(0))){
                        v_env2.invoke(L"rect"_k, {((v_b[L"cx"_k] + v_hw) - (v_t / V(2))), v_y, v_t, v_L, v_col, v_a, V(false)});
                    }
                }else{
                    V v_L = ((v_b[L"w"_k] + (v_m * V(2))) * v_grow);
                    V v_x = (v_b[L"cx"_k] - (v_L / V(2)));
                    V v_hh = (((v_b[L"h"_k] / V(2)) + v_m) * v_open);
                    v_env2.invoke(L"rect"_k, {v_x, ((v_b[L"cy"_k] - v_hh) - (v_t / V(2))), v_L, v_t, v_col, v_a, V(false)});
                    if(V(v_open > V(0))){
                        v_env2.invoke(L"rect"_k, {v_x, ((v_b[L"cy"_k] + v_hh) - (v_t / V(2))), v_L, v_t, v_col, v_a, V(false)});
                    }
                }
                return {};
            })});
            return {};
        })}
    })}, {L"iris"_k, record({
        {L"name"_k, L"アイリス"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args81) mutable -> V {
            V v_env = args81[0];
            V v_it = args81[1];
            V v_p = args81[2];
            V v_e = v_oQuart({v_p});
            v_scaleAbout({v_it, v_lerp({V(1.14), V(1), v_e})});
            V v_radius = formula([=](Arguments args82) mutable -> V {
                V v_b = args82[0];
                return (((V(std::hypot((v_b[L"w"_k]).number(), (v_b[L"h"_k]).number())) / V(2)) + (v_it[L"size"_k] * V(0.25))) * v_e);
            });
            v_clipLocal({v_it, formula([=](Arguments args83) mutable -> V {
                V v_ctx = args83[0];
                V v_b = args83[1];
                V v_r = maximum({V(0.01), v_radius({v_b})});
                v_ctx.invoke(L"moveTo"_k, {(v_b[L"cx"_k] + v_r), v_b[L"cy"_k]});
                v_ctx.invoke(L"arc"_k, {v_b[L"cx"_k], v_b[L"cy"_k], v_r, V(0), v_TAU});
                return {};
            })});
            v_postLocal({v_it, formula([=](Arguments args84) mutable -> V {
                V v_env2 = args84[0];
                V v_b = args84[1];
                V v_x = args84[2];
                V v_A = args84[3];
                V v_a = ((V(1) - root[L"smooth"_k]({V(0.3), V(0.8), v_p})) * v_A);
                if(V(v_a <= V(0))){
                    return V{};
                }
                v_env2.invoke(L"circle"_k, {v_b[L"cx"_k], v_b[L"cy"_k], v_radius({v_b}), V(nullptr), v_env2[L"sc"_k][L"accent"_k], maximum({V(2), (v_it[L"size"_k] * V(0.03))}), v_a, V(false)});
                return {};
            })});
            return {};
        })}
    })}, {L"diagWipe"_k, record({
        {L"name"_k, L"斜めワイプ"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V v_it = args85[1];
            V v_p = args85[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(17)});
            V v_k = V(0.5);
            V v_eL = v_oQuart({(v_p / V(0.5))});
            V v_eT = v_E[L"inOutCubic"_k]({((v_p - V(0.18)) / V(0.74))});
            V v_geo = formula([=](Arguments args86) mutable -> V {
                V v_b = args86[0];
                V v_U0 = (v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]);
                V v_U1 = (v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]);
                V v_V0 = (v_vert ? v_b[L"x0"_k] : v_b[L"y0"_k]);
                V v_V1 = (v_vert ? v_b[L"x1"_k] : v_b[L"y1"_k]);
                V v_m = (v_size * V(0.16));
                V v_hv = (((v_V1 - v_V0) / V(2)) + v_m);
                V v_half = ((((v_U1 - v_U0) / V(2)) + v_m) + (v_k * v_hv));
                return record({{L"uc"_k, ((v_U0 + v_U1) / V(2))}, {L"vc"_k, ((v_V0 + v_V1) / V(2))}, {L"hv"_k, v_hv}, {L"L"_k, v_lerp({(-v_half), v_half, v_eL})}, {L"T"_k, v_lerp({(-v_half), v_half, v_eT})}, {L"big"_k, ((v_U1 - v_U0) + (v_size * V(4)))}});
            });
            V v_pt = formula([=](Arguments args87) mutable -> V {
                V v_G = args87[0];
                V v_du = args87[1];
                V v_dv = args87[2];
                V v_u = (v_G[L"uc"_k] + (v_dir * v_du));
                V v_v = (v_G[L"vc"_k] + v_dv);
                return (v_vert ? list({v_v, v_u}) : list({v_u, v_v}));
            });
            V v_para = formula([=](Arguments args88) mutable -> V {
                V v_G = args88[0];
                V v_a0 = args88[1];
                V v_a1 = args88[2];
                return list({v_pt({v_G, (v_a0 - (v_k * v_G[L"hv"_k])), (-v_G[L"hv"_k])}), v_pt({v_G, (v_a1 - (v_k * v_G[L"hv"_k])), (-v_G[L"hv"_k])}), v_pt({v_G, (v_a1 + (v_k * v_G[L"hv"_k])), v_G[L"hv"_k]}), v_pt({v_G, (v_a0 + (v_k * v_G[L"hv"_k])), v_G[L"hv"_k]})});
            });
            v_clipLocal({v_it, formula([=](Arguments args89) mutable -> V {
                V v_ctx = args89[0];
                V v_b = args89[1];
                V v_G = v_geo({v_b});
                v_para({v_G, (-v_G[L"big"_k]), v_G[L"T"_k]}).invoke(L"forEach"_k, {formula([&](Arguments args90) mutable -> V {
                    V v_q = args90[0];
                    V v_i = args90[1];
                    return (v_i ? v_ctx.invoke(L"lineTo"_k, {v_q[V(0)], v_q[V(1)]}) : v_ctx.invoke(L"moveTo"_k, {v_q[V(0)], v_q[V(1)]}));
                })});
                v_ctx.invoke(L"closePath"_k);
                return {};
            })});
            v_postLocal({v_it, formula([=](Arguments args91) mutable -> V {
                V v_env2 = args91[0];
                V v_b = args91[1];
                V v_x = args91[2];
                V v_A = args91[3];
                V v_G = v_geo({v_b});
                if(V((v_G[L"L"_k] - v_G[L"T"_k]) < V(0.5))){
                    return V{};
                }
                v_env2.invoke(L"poly"_k, {v_para({v_G, v_G[L"T"_k], v_G[L"L"_k]}), v_env2[L"sc"_k][L"accent"_k], v_A, V(false)});
                return {};
            })});
            return {};
        })}
    })}, {L"blinds"_k, record({
        {L"name"_k, L"ブラインド"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"apply"_k, formula([=](Arguments args92) mutable -> V {
            V v_env = args92[0];
            V v_it = args92[1];
            V v_p = args92[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_size = v_it[L"size"_k];
            v_clipLocal({v_it, formula([=](Arguments args93) mutable -> V {
                V v_ctx = args93[0];
                V v_b = args93[1];
                V v_m = (v_size * V(0.2));
                V v_V0 = ((v_vert ? v_b[L"x0"_k] : v_b[L"y0"_k]) - v_m);
                V v_V1 = ((v_vert ? v_b[L"x1"_k] : v_b[L"y1"_k]) + v_m);
                V v_U0 = ((v_vert ? v_b[L"y0"_k] : v_b[L"x0"_k]) - v_m);
                V v_U1 = ((v_vert ? v_b[L"y1"_k] : v_b[L"x1"_k]) + v_m);
                V v_pitch = maximum({(v_size * V(0.2)), ((v_V1 - v_V0) / V(40))});
                V v_N = maximum({V(1), V(std::ceil((((v_V1 - v_V0) / v_pitch)).number()))});
                V v_any = V(false);
                for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                    verifyBudget();
                    V v_e = v_oQuart({v_stg({v_p, v_ordLR({(v_vert ? ((v_N - V(1)) - v_k) : v_k), v_N}), V(0.55)})});
                    if(V(v_e <= V(0))){
                        continue;
                    }
                    V v_c = (v_V0 + ((v_k + V(0.5)) * v_pitch));
                    V v_hw = (((v_pitch * V(0.5)) * v_e) + V(0.4));
                    if(v_vert){
                        v_ctx.invoke(L"rect"_k, {(v_c - v_hw), v_U0, (v_hw * V(2)), (v_U1 - v_U0)});
                    }else{
                        v_ctx.invoke(L"rect"_k, {v_U0, (v_c - v_hw), (v_U1 - v_U0), (v_hw * V(2))});
                    }
                    (v_any = V(true));
                }
                if(V(!v_any)){
                    v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                }
                return {};
            })});
            return {};
        })}
    })}, {L"checker"_k, record({
        {L"name"_k, L"市松"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"apply"_k, formula([=](Arguments args94) mutable -> V {
            V v_env = args94[0];
            V v_it = args94[1];
            V v_p = args94[2];
            V v_size = v_it[L"size"_k];
            V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
            V v_tiles = formula([=](Arguments args95) mutable -> V {
                V v_b = args95[0];
                V v_fn = args95[1];
                V v_m = (v_size * V(0.15));
                V v_W = (v_b[L"w"_k] + (v_m * V(2)));
                V v_H = (v_b[L"h"_k] + (v_m * V(2)));
                V v_cell = (v_size * V(0.34));
                while(V(((v_W / v_cell) * (v_H / v_cell)) > V(320))){
                    verifyBudget();
                    (v_cell *= V(1.25));
                }
                V v_nx = V(std::ceil(((v_W / v_cell)).number()));
                V v_ny = V(std::ceil(((v_H / v_cell)).number()));
                V v_ox = (v_b[L"cx"_k] - ((v_nx * v_cell) / V(2)));
                V v_oy = (v_b[L"cy"_k] - ((v_ny * v_cell) / V(2)));
                for(V v_iy = V(0); V(v_iy < v_ny); (v_iy++)){
                    verifyBudget();
                    for(V v_ix = V(0); V(v_ix < v_nx); (v_ix++)){
                        verifyBudget();
                        V v_d = (((((v_ix + v_iy) & V(1)) * V(0.25)) + (v_ordLR({v_ix, v_nx}) * V(0.3))) + (root[L"r"_k]({v_seed, v_ix, v_iy, V(7)}) * V(0.08)));
                        V v_u = v_clamp({((v_p - v_d) / V(0.22))});
                        if(V(v_u > V(0))){
                            v_fn({(v_ox + ((v_ix + V(0.5)) * v_cell)), (v_oy + ((v_iy + V(0.5)) * v_cell)), v_cell, v_u});
                        }
                    }
                }
                return {};
            });
            v_clipLocal({v_it, formula([=](Arguments args96) mutable -> V {
                V v_ctx = args96[0];
                V v_b = args96[1];
                auto* state_v_any_1 = pool->make(V{});
                (*state_v_any_1) = V(false);
                v_tiles({v_b, formula([=](Arguments args97) mutable -> V {
                    V v_cx = args97[0];
                    V v_cy = args97[1];
                    V v_cell = args97[2];
                    V v_u = args97[3];
                    V v_hs = (((v_cell * V(0.5)) * v_oQuart({v_u})) + V(0.5));
                    v_ctx.invoke(L"rect"_k, {(v_cx - v_hs), (v_cy - v_hs), (v_hs * V(2)), (v_hs * V(2))});
                    ((*state_v_any_1) = V(true));
                    return {};
                })});
                if(V(!(*state_v_any_1))){
                    v_ctx.invoke(L"rect"_k, {V(0), V(0), V(0), V(0)});
                }
                return {};
            })});
            v_postLocal({v_it, formula([=](Arguments args98) mutable -> V {
                V v_env2 = args98[0];
                V v_b = args98[1];
                V v_x = args98[2];
                V v_A = args98[3];
                v_tiles({v_b, formula([=](Arguments args99) mutable -> V {
                    V v_cx = args99[0];
                    V v_cy = args99[1];
                    V v_cell = args99[2];
                    V v_u = args99[3];
                    if(V(v_u >= V(0.75))){
                        return V{};
                    }
                    V v_hs = (((v_cell * V(0.5)) * (V(1) - v_E[L"inCubic"_k]({(v_u / V(0.75))}))) * minimum({V(1), (v_u * V(6))}));
                    if(V(v_hs > V(0.5))){
                        v_env2.invoke(L"rect"_k, {(v_cx - v_hs), (v_cy - v_hs), (v_hs * V(2)), (v_hs * V(2)), v_env2[L"sc"_k][L"accent"_k], (V(0.9) * v_A), V(false)});
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })}, {L"randomOrder"_k, record({
        {L"name"_k, L"ランダム順"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args100) mutable -> V {
            V v_env = args100[0];
            V v_it = args100[1];
            V v_p = args100[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_fl = (V(v_it[L"color"_k] == v_env[L"sc"_k][L"accent"_k]) ? v_pick({v_env[L"sc"_k][L"accent2"_k], v_env[L"sc"_k][L"fg"_k]}) : v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]}));
            v_glyphs({v_it, formula([=](Arguments args101) mutable -> V {
                V v_i = args101[0];
                V v_g = args101[1];
                V v_n = args101[2];
                V v_d = (root[L"r"_k]({v_seed, v_i, V(61)}) * V(0.62));
                V v_u = v_clamp({((v_p - v_d) / V(0.38))});
                if(V(v_u <= V(0))){
                    return v_HIDE;
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_o = record({{L"s"_k, v_lerp({V(1.45), V(1), v_oQuint({v_u})})}, {L"a"_k, v_clamp({(v_u * V(6))})}});
                if(V(v_u < V(0.42))){
                    (v_o.at(L"color"_k) = v_fl);
                }
                return v_o;
            })});
            return {};
        })}
    })}, {L"bounceBig"_k, record({
        {L"name"_k, L"大ジャンプ"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"minDur"_k, V(0.7)},
        {L"inDur"_k, formula([=](Arguments args102) mutable -> V {
            V v_dur = args102[0];
            return v_clamp({(v_dur * V(0.5)), V(0.2), V(0.95)});
        })},
        {L"apply"_k, formula([=](Arguments args103) mutable -> V {
            V v_env = args103[0];
            V v_it = args103[1];
            V v_p = args103[2];
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_seed = (v_it[L"seed"_k] | V(0));
            v_glyphs({v_it, formula([=](Arguments args104) mutable -> V {
                V v_i = args104[0];
                V v_g = args104[1];
                V v_n = args104[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.35)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_y;
                V v_rot = V(0);
                if(V(v_q < V(0.5))){
                    V v_s = (v_q / V(0.5));
                    (v_y = ((((V(7.666) * v_s) * v_s) - (V(9.266) * v_s)) + V(1.6)));
                    (v_rot = ((root[L"rs"_k]({v_seed, v_i, V(21)}) * V(28)) * V(std::sin(((v_PI * v_s)).number()))));
                }else{
                    if(V(v_q < V(0.76))){
                        V v_s = ((v_q - V(0.5)) / V(0.26));
                        (v_y = ((((-V(0.24)) * V(4)) * v_s) * (V(1) - v_s)));
                    }else{
                        if(V(v_q < V(0.9))){
                            V v_s = ((v_q - V(0.76)) / V(0.14));
                            (v_y = ((((-V(0.06)) * V(4)) * v_s) * (V(1) - v_s)));
                        }else{
                            (v_y = V(0));
                        }
                    }
                }
                V v_imp = (V(std::exp(((-V(std::pow((((v_q - V(0.5)) / V(0.035))).number(), (V(2)).number())))).number())) + (V(0.6) * V(std::exp(((-V(std::pow((((v_q - V(0.76)) / V(0.03))).number(), (V(2)).number())))).number()))));
                V v_sy = (V(1) - (V(0.3) * v_imp));
                V v_sx = (V(1) + (V(0.24) * v_imp));
                V v_h = (v_g[L"h"_k] * v_isy);
                return record({{L"dy"_k, ((v_y * v_h) + (((V(1) - v_sy) * v_h) / V(2)))}, {L"sy"_k, v_sy}, {L"sx"_k, v_sx}, {L"rot"_k, v_rot}, {L"a"_k, v_clamp({(v_q * V(7))})}});
            })});
            return {};
        })}
    })}, {L"squashDrop"_k, record({
        {L"name"_k, L"潰れて着地"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args105) mutable -> V {
            V v_dur = args105[0];
            return v_clamp({(v_dur * V(0.42)), V(0.15), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args106) mutable -> V {
            V v_env = args106[0];
            V v_it = args106[1];
            V v_p = args106[2];
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            v_glyphs({v_it, formula([=](Arguments args107) mutable -> V {
                V v_i = args107[0];
                V v_g = args107[1];
                V v_n = args107[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.4)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_h = (v_g[L"h"_k] * v_isy);
                V v_tA = V(0.22);
                V v_dy = V(0);
                V v_sy;
                if(V(v_q < v_tA)){
                    V v_t = (v_q / v_tA);
                    (v_dy = (((-(V(1) - (v_t * v_t))) * v_h) * V(1.7)));
                    (v_sy = (V(1) + (V(0.4) * v_t)));
                }else{
                    V v_t = ((v_q - v_tA) / (V(1) - v_tA));
                    (v_sy = (V(1) - (((V(0.58) * V(std::exp((((-V(3)) * v_t)).number()))) * V(std::cos(((v_t * V(6.2))).number()))) * (V(1) - v_t))));
                }
                V v_sx = (V(1) / V(std::pow((v_sy).number(), (V(0.8)).number())));
                return record({{L"dy"_k, (v_dy + (((V(1) - v_sy) * v_h) / V(2)))}, {L"sy"_k, v_sy}, {L"sx"_k, v_sx}, {L"a"_k, v_clamp({(v_q * V(10))})}});
            })});
            return {};
        })}
    })}, {L"rubber"_k, record({
        {L"name"_k, L"ゴム伸び"_v},
        {L"tags"_k, list({L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"minDur"_k, V(0.45)},
        {L"inDur"_k, formula([=](Arguments args108) mutable -> V {
            V v_dur = args108[0];
            return v_clamp({(v_dur * V(0.42)), V(0.15), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args109) mutable -> V {
            V v_env = args109[0];
            V v_it = args109[1];
            V v_p = args109[2];
            v_glyphs({v_it, formula([=](Arguments args110) mutable -> V {
                V v_i = args110[0];
                V v_g = args110[1];
                V v_n = args110[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.4)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_f = (V(std::pow(((V(1) - v_q)).number(), (V(2)).number())) * V(std::cos((((v_q * V(3.5)) * v_PI)).number())));
                V v_sx = maximum({V(0.03), (V(1) - v_f)});
                return record({{L"sx"_k, v_sx}, {L"sy"_k, v_clamp({(V(1) + ((V(1) - v_sx) * V(0.45))), V(0.72), V(1.45)})}, {L"a"_k, v_clamp({(v_q * V(6))})}});
            })});
            return {};
        })}
    })}, {L"glitchIn"_k, record({
        {L"name"_k, L"グリッチ出現"_v},
        {L"tags"_k, list({L"glitch"_v})},
        {L"w"_k, V(1.2)},
        {L"apply"_k, formula([=](Arguments args111) mutable -> V {
            V v_env = args111[0];
            V v_it = args111[1];
            V v_p = args111[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_size = v_it[L"size"_k];
            V v_sc = v_env[L"sc"_k];
            V v_cols = list({v_sc[L"accent"_k], v_sc[L"ghostA"_k], v_sc[L"ghostB"_k], v_sc[L"accent2"_k]}).invoke(L"filter"_k, {v_isHex});
            v_glyphs({v_it, formula([=](Arguments args112) mutable -> V {
                V v_i = args112[0];
                V v_g = args112[1];
                V v_n = args112[2];
                V v_settle = (V(0.38) + (V(0.52) * root[L"r"_k]({v_seed, v_i, V(71)})));
                if(V(v_p >= v_settle)){
                    return V(nullptr);
                }
                V v_u = (v_p / v_settle);
                if(V(root[L"r"_k]({v_seed, v_i, v_step, V(72)}) > ((V(0.25) * v_clamp({(v_p * V(12))})) + (V(0.75) * v_u)))){
                    return v_HIDE;
                }
                V v_k = (V(1) - v_u);
                V v_o = record({{L"dx"_k, (((root[L"rs"_k]({v_seed, v_i, v_step, V(73)}) * v_size) * V(0.5)) * v_k)}, {L"dy"_k, (((root[L"rs"_k]({v_seed, v_i, v_step, V(74)}) * v_size) * V(0.14)) * v_k)}});
                if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_seed, v_i, v_step, V(75)}) < V(0.55)) : t;})(v_cols[L"length"_k])){
                    (v_o.at(L"color"_k) = v_cols[(root[L"h"_k]({v_seed, v_i, v_step, V(76)}) % v_cols[L"length"_k])]);
                }
                if(V(root[L"r"_k]({v_seed, v_i, v_step, V(77)}) < V(0.35))){
                    (v_o.at(L"sx"_k) = v_lerp({V(0.55), V(1.9), root[L"r"_k]({v_seed, v_i, v_step, V(78)})}));
                }
                return v_o;
            })});
            V v_k = V(std::pow(((V(1) - v_p)).number(), (V(1.2)).number()));
            if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_seed, v_step, V(79)}) < V(0.6)) : t;})(V(v_p < V(0.85)))){
                (v_it.at(L"bands"_k) = v_hBands({v_it, V(5), formula([=](Arguments args113) mutable -> V {
                    V v_b = args113[0];
                    return (V(root[L"r"_k]({v_seed, v_step, v_b, V(80)}) < V(0.7)) ? (((root[L"rs"_k]({v_seed, v_step, v_b, V(81)}) * v_size) * V(0.6)) * v_k) : V(0));
                })}));
            }
            return {};
        })}
    })}, {L"echoIn"_k, record({
        {L"name"_k, L"残像集束"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args114) mutable -> V {
            V v_env = args114[0];
            V v_it = args114[1];
            V v_p = args114[2];
            V v_col = v_pick({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"fg"_k]});
            V v_qf = formula([=](Arguments args115) mutable -> V {
                V v_i = args115[0];
                V v_n = args115[1];
                return v_stg({v_p, v_ordLR({v_i, v_n}), V(0.35)});
            });
            v_glyphs({v_it, formula([=](Arguments args116) mutable -> V {
                V v_i = args116[0];
                V v_g = args116[1];
                V v_n = args116[2];
                V v_q = v_qf({v_i, v_n});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                return record({{L"a"_k, v_clamp({(v_q * V(2.2))})}, {L"s"_k, v_lerp({V(0.88), V(1), v_oQuart({v_q})})}});
            })});
            v_addPre({v_it, formula([=](Arguments args117) mutable -> V {
                V v_env2 = args117[0];
                V v_x = args117[1];
                for(V v_m = V(3); V(v_m >= V(1)); (v_m--)){
                    verifyBudget();
                    V v_fn = formula([=](Arguments args118) mutable -> V {
                        V v_i = args118[0];
                        V v_g = args118[1];
                        V v_n = args118[2];
                        V v_q = v_qf({v_i, v_n});
                        if(([&](V t)->V{return bool(t) ? t : V(v_q >= V(1));})(V(v_q <= V(0)))){
                            return v_HIDE;
                        }
                        V v_k = (V(1) - v_oQuart({v_q}));
                        return record({{L"outline"_k, V(true)}, {L"s"_k, (V(1) + ((v_m * V(0.3)) * v_k))}, {L"a"_k, (((V(0.95) - (v_m * V(0.2))) * minimum({V(1), (v_k * V(1.8))})) * v_clamp({(v_q * V(6))}))}});
                    });
                    root[L"drawItem"_k]({v_env2, assign({record(), v_x, record({{L"charFn"_k, v_fn}, {L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.4), (v_x[L"size"_k] * V(0.02))})}, {L"strokeColor"_k, v_col}, {L"color"_k, v_col}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"dash"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}, {L"blur"_k, V(0)}})})});
                }
                return {};
            })});
            return {};
        })}
    })}, {L"whip"_k, record({
        {L"name"_k, L"ホイップ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"inDur"_k, formula([=](Arguments args119) mutable -> V {
            V v_dur = args119[0];
            return v_clamp({(v_dur * V(0.3)), V(0.12), V(0.45)});
        })},
        {L"apply"_k, formula([=](Arguments args120) mutable -> V {
            V v_env = args120[0];
            V v_it = args120[1];
            V v_p = args120[2];
            V v_dir = v_dirOf({v_env, V(19)});
            V v_b = v_box({v_it});
            V v_D = maximum({(v_it[L"size"_k] * V(4.5)), (v_b[L"w"_k] * V(0.9))});
            V v_e = v_E[L"outExpo"_k]({v_p});
            (v_it.at(L"x"_k) += ((v_dir * v_D) * (V(1) - v_e)));
            V v_lean = ((v_dir * V(34)) * V(std::pow(((V(1) - v_e)).number(), (V(0.7)).number())));
            V v_follow = ((((-v_dir) * V(14)) * V(std::sin(((v_PI * v_clamp({((v_p - V(0.3)) / V(0.7))}))).number()))) * (V(1) - root[L"smooth"_k]({V(0.6), V(1), v_p})));
            (v_it.at(L"skew"_k) = ((([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) + v_lean) + v_follow));
            (v_it.at(L"streak"_k) = record({{L"n"_k, V(6)}, {L"dx"_k, (((v_dir * v_it[L"size"_k]) * V(0.42)) * (V(1) - v_e))}, {L"dy"_k, V(0)}, {L"a"_k, (V(0.5) * (V(1) - v_e))}}));
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(8))})));
            return {};
        })}
    })}, {L"skewIn"_k, record({
        {L"name"_k, L"スキュー"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"apply"_k, formula([=](Arguments args121) mutable -> V {
            V v_env = args121[0];
            V v_it = args121[1];
            V v_p = args121[2];
            V v_dir = v_dirOf({v_env, V(23)});
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_size = v_it[L"size"_k];
            v_glyphs({v_it, formula([=](Arguments args122) mutable -> V {
                V v_i = args122[0];
                V v_g = args122[1];
                V v_n = args122[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.45)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_sk = v_clamp({((v_dir * V(60)) * (V(1) - v_oBack({v_q, V(1.6)}))), (-V(66)), V(66)});
                return record({{L"skew"_k, v_sk}, {L"dx"_k, (((((-V(std::tan(((v_sk * v_DEG)).number()))) * v_g[L"h"_k]) * v_isy) / V(2)) + (((v_dir * (V(1) - v_oQuint({v_q}))) * v_size) * V(0.7)))}, {L"a"_k, v_clamp({(v_q * V(3))})}});
            })});
            return {};
        })}
    })}, {L"trackIn"_k, record({
        {L"name"_k, L"字間収束"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(1.2)},
        {L"apply"_k, formula([=](Arguments args123) mutable -> V {
            V v_env = args123[0];
            V v_it = args123[1];
            V v_p = args123[2];
            V v_e = v_oQuint({v_p});
            if(V(v_glyphN({v_it}) <= V(1))){
                (v_it.at(L"x"_k) = ((v_env[L"W"_k] / V(2)) + ((v_it[L"x"_k] - (v_env[L"W"_k] / V(2))) * (V(1) + (V(0.9) * (V(1) - v_e))))));
            }else{
                v_setTrack({v_it, (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) + (V(1.6) * (V(1) - v_e)))});
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_E[L"outCubic"_k]({v_clamp({(v_p * V(1.7))})})));
            return {};
        })}
    })}, {L"trackOut"_k, record({
        {L"name"_k, L"字間拡張"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args124) mutable -> V {
            V v_env = args124[0];
            V v_it = args124[1];
            V v_p = args124[2];
            V v_e = v_oQuint({v_p});
            if(V(v_glyphN({v_it}) <= V(1))){
                (v_it.at(L"x"_k) = v_lerp({(v_env[L"W"_k] / V(2)), v_it[L"x"_k], v_e}));
                (v_it.at(L"y"_k) = v_lerp({(v_env[L"H"_k] / V(2)), v_it[L"y"_k], v_e}));
            }else{
                v_setTrack({v_it, (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]) - (V(0.72) * (V(1) - v_e)))});
            }
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(2.5))})));
            v_glyphs({v_it, formula([=](Arguments ) mutable -> V {
                return record({{L"a"_k, v_lerp({V(0.55), V(1), v_e})}});
            })});
            return {};
        })}
    })}, {L"blurStagger"_k, record({
        {L"name"_k, L"ブラー段差"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1.2)},
        {L"apply"_k, formula([=](Arguments args126) mutable -> V {
            V v_env = args126[0];
            V v_it = args126[1];
            V v_p = args126[2];
            V v_size = v_it[L"size"_k];
            V v_bl = minimum({V(42), (v_size * V(0.14))});
            v_glyphs({v_it, formula([=](Arguments args127) mutable -> V {
                V v_i = args127[0];
                V v_g = args127[1];
                V v_n = args127[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.55)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_e = v_E[L"outCubic"_k]({v_q});
                return record({{L"blur"_k, (v_bl * (V(1) - v_e))}, {L"a"_k, V(std::pow((v_e).number(), (V(0.6)).number()))}, {L"s"_k, v_lerp({V(1.35), V(1), v_e})}, {L"dy"_k, (((-(V(1) - v_e)) * v_size) * V(0.16))}});
            })});
            return {};
        })}
    })}, {L"fadeStagger"_k, record({
        {L"name"_k, L"字ごとフェード"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1.2)},
        {L"inDur"_k, formula([=](Arguments args128) mutable -> V {
            V v_dur = args128[0];
            return v_clamp({(v_dur * V(0.45)), V(0.15), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args129) mutable -> V {
            V v_env = args129[0];
            V v_it = args129[1];
            V v_p = args129[2];
            V v_size = v_it[L"size"_k];
            v_glyphs({v_it, formula([=](Arguments args130) mutable -> V {
                V v_i = args130[0];
                V v_g = args130[1];
                V v_n = args130[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.62)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                return record({{L"a"_k, v_E[L"inOutSine"_k]({v_q})}, {L"dy"_k, (((V(1) - v_E[L"outCubic"_k]({v_q})) * v_size) * V(0.07))}});
            })});
            return {};
        })}
    })}, {L"waveIn"_k, record({
        {L"name"_k, L"波立ち"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args131) mutable -> V {
            V v_dur = args131[0];
            return v_clamp({(v_dur * V(0.45)), V(0.15), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args132) mutable -> V {
            V v_env = args132[0];
            V v_it = args132[1];
            V v_p = args132[2];
            V v_size = v_it[L"size"_k];
            V v_damp = V(std::pow(((V(1) - v_p)).number(), (V(1.6)).number()));
            v_glyphs({v_it, formula([=](Arguments args133) mutable -> V {
                V v_i = args133[0];
                V v_g = args133[1];
                V v_n = args133[2];
                V v_a = v_clamp({((v_p * V(2.4)) - (v_ordLR({v_i, v_n}) * V(1.3)))});
                if(V(v_a <= V(0))){
                    return v_HIDE;
                }
                V v_ph = (((v_p * V(3.6)) * v_PI) - (v_i * V(0.8)));
                return record({{L"dy"_k, ((((-V(std::sin((v_ph).number()))) * v_size) * V(0.66)) * v_damp)}, {L"rot"_k, ((V(std::cos((v_ph).number())) * V(13)) * v_damp)}, {L"a"_k, v_a}});
            })});
            return {};
        })}
    })}, {L"spiralIn"_k, record({
        {L"name"_k, L"螺旋集合"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.7)},
        {L"minDur"_k, V(0.5)},
        {L"inDur"_k, formula([=](Arguments args134) mutable -> V {
            V v_dur = args134[0];
            return v_clamp({(v_dur * V(0.42)), V(0.15), V(0.75)});
        })},
        {L"apply"_k, formula([=](Arguments args135) mutable -> V {
            V v_env = args135[0];
            V v_it = args135[1];
            V v_p = args135[2];
            V v_b = v_box({v_it});
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_size = v_it[L"size"_k];
            V v_dir = v_dirOf({v_env, V(29)});
            V v_seed = (v_env[L"cut"_k][L"seed"_k] | V(0));
            v_glyphs({v_it, formula([=](Arguments args136) mutable -> V {
                V v_i = args136[0];
                V v_g = args136[1];
                V v_n = args136[2];
                V v_q = v_stg({v_p, v_ordLR({v_i, v_n}), V(0.15)});
                if(V(v_q <= V(0))){
                    return v_HIDE;
                }
                if(V(v_q >= V(1))){
                    return V(nullptr);
                }
                V v_e = v_E[L"outCubic"_k]({v_q});
                V v_k = (V(1) - v_e);
                V item137 = v_glyphPos({v_g, v_isx, v_isy});
                V v_gx = item137[0u];
                V v_gy = item137[1u];
                V v_px = (v_gx - v_b[L"cx"_k]);
                V v_py = (v_gy - v_b[L"cy"_k]);
                V v_ang = (((v_dir * v_k) * V(200)) * v_DEG);
                V v_c = V(std::cos((v_ang).number()));
                V v_s = V(std::sin((v_ang).number()));
                V v_r = (V(1) + (V(0.7) * v_k));
                V v_th = ((root[L"r"_k]({v_seed, v_i, V(31)}) * v_TAU) + v_ang);
                V v_orb = ((v_size * V(1)) * v_k);
                V v_nx = ((((v_c * v_px) - (v_s * v_py)) * v_r) + (V(std::cos((v_th).number())) * v_orb));
                V v_ny = ((((v_s * v_px) + (v_c * v_py)) * v_r) + (V(std::sin((v_th).number())) * v_orb));
                return record({{L"dx"_k, (v_nx - v_px)}, {L"dy"_k, (v_ny - v_py)}, {L"rot"_k, ((v_dir * v_k) * V(320))}, {L"s"_k, v_lerp({V(0.45), V(1), v_e})}, {L"a"_k, v_clamp({(v_q * V(5))})}});
            })});
            return {};
        })}
    })}, {L"zoomOut"_k, record({
        {L"name"_k, L"巨大→等倍"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"apply"_k, formula([=](Arguments args138) mutable -> V {
            V v_env = args138[0];
            V v_it = args138[1];
            V v_p = args138[2];
            V v_e = v_E[L"outExpo"_k]({v_p});
            V v_dip = (V(0.035) * V(std::sin(((v_PI * v_clamp({((v_p - V(0.22)) / V(0.58))}))).number())));
            v_scaleAbout({v_it, ((V(1) + (V(3.4) * (V(1) - v_e))) - v_dip)});
            (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({(v_p * V(6))})));
            return {};
        })}
    })}, {L"resolve"_k, record({
        {L"name"_k, L"解読"_v},
        {L"tags"_k, list({L"glitch"_v, L"editorial"_v})},
        {L"w"_k, V(0.9)},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args139) mutable -> V {
            V v_dur = args139[0];
            V v_n = args139[1];
            return v_clamp({(V(0.2) + (v_n * V(0.045))), V(0.3), maximum({V(0.3), minimum({V(0.95), (v_dur * V(0.55))})})});
        })},
        {L"apply"_k, formula([=](Arguments args140) mutable -> V {
            V v_env = args140[0];
            V v_it = args140[1];
            V v_p = args140[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            V v_sc = v_env[L"sc"_k];
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_lay = root[L"layoutText"_k]({v_it});
            V v_N = v_lay[L"N"_k];
            V v_f = (v_p * (v_N + V(1.8)));
            V v_front = V(std::floor((v_f).number()));
            V v_hi = v_pick({v_sc[L"accent"_k], v_sc[L"fg"_k]});
            V v_dim = v_pick({v_sc[L"sub"_k], v_sc[L"fg"_k]});
            if(V(v_p < V(0.03))){
                v_glyphs({v_it, formula([=](Arguments ) mutable -> V {
                    return v_HIDE;
                })});
                return V{};
            }
            v_glyphs({v_it, formula([=](Arguments args142) mutable -> V {
                V v_i = args142[0];
                if(V(v_i < v_front)){
                    return (V(((v_f - v_i) - V(1)) < V(0.6)) ? record({{L"color"_k, v_hi}}) : V(nullptr));
                }
                if(V(v_i == v_front)){
                    return v_HIDE;
                }
                if(V(v_i <= (v_front + V(4)))){
                    return record({{L"ch"_k, root[L"pool"_k]({L"signs"_v})[(root[L"h"_k]({v_seed, v_i, v_step, V(51)}) % root[L"pool"_k]({L"signs"_v})[L"length"_k])]}, {L"a"_k, V(0.5)}, {L"color"_k, v_dim}});
                }
                return v_HIDE;
            })});
            if(V(v_front < v_N)){
                V v_g = v_lay[v_front];
                v_postLocal({v_it, formula([=](Arguments args143) mutable -> V {
                    V v_env2 = args143[0];
                    V v_b = args143[1];
                    V v_x = args143[2];
                    V v_A = args143[3];
                    V item144 = v_glyphPos({v_g, v_isx, v_isy});
                    V v_gx = item144[0u];
                    V v_gy = item144[1u];
                    V v_w = ((v_g[L"w"_k] * v_isx) * V(0.9));
                    V v_h = ((v_g[L"h"_k] * v_isy) * V(0.98));
                    v_env2.invoke(L"rect"_k, {(v_gx - (v_w / V(2))), (v_gy - (v_h / V(2))), v_w, v_h, v_sc[L"accent"_k], v_A, V(false)});
                    return {};
                })});
            }
            return {};
        })}
    })}, {L"magnet"_k, record({
        {L"name"_k, L"磁石"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args145) mutable -> V {
            V v_dur = args145[0];
            return v_clamp({(v_dur * V(0.48)), V(0.2), V(0.85)});
        })},
        {L"apply"_k, formula([=](Arguments args146) mutable -> V {
            V v_env = args146[0];
            V v_it = args146[1];
            V v_p = args146[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_size = v_it[L"size"_k];
            v_glyphs({v_it, formula([=](Arguments args147) mutable -> V {
                V v_i = args147[0];
                V v_g = args147[1];
                V v_n = args147[2];
                V v_d = (V(v_n > V(1)) ? (root[L"r"_k]({v_seed, v_i, V(81)}) * V(0.3)) : V(0));
                V v_u = v_clamp({((v_p - v_d) / V(0.7))});
                if(V(v_u <= V(0))){
                    return v_HIDE;
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_ang = (root[L"r"_k]({v_seed, v_i, V(82)}) * v_TAU);
                V v_dist = (v_size * (V(1.3) + (V(1.5) * root[L"r"_k]({v_seed, v_i, V(83)}))));
                V v_rot0 = (root[L"rs"_k]({v_seed, v_i, V(84)}) * V(55));
                V v_f;
                V v_a;
                if(V(v_u < V(0.36))){
                    (v_f = (V(1) - (V(0.16) * v_E[L"outCubic"_k]({(v_u / V(0.36))}))));
                    (v_a = (V(0.5) * v_clamp({(v_u * V(8))})));
                }else{
                    if(V(v_u < V(0.6))){
                        V v_t = ((v_u - V(0.36)) / V(0.24));
                        (v_f = (V(0.84) * (V(1) - v_E[L"inCubic"_k]({v_t}))));
                        (v_a = v_lerp({V(0.5), V(1), v_clamp({(v_t * V(3))})}));
                    }else{
                        V v_t = ((v_u - V(0.6)) / V(0.4));
                        (v_f = (((-V(0.1)) * V(std::sin(((v_t * v_TAU)).number()))) * (V(1) - v_t)));
                        (v_a = V(1));
                    }
                }
                V v_s = (V(1) + (V(0.14) * V(std::exp(((-V(std::pow((((v_u - V(0.6)) / V(0.05))).number(), (V(2)).number())))).number()))));
                return record({{L"dx"_k, ((V(std::cos((v_ang).number())) * v_dist) * v_f)}, {L"dy"_k, ((V(std::sin((v_ang).number())) * v_dist) * v_f)}, {L"rot"_k, (v_rot0 * v_f)}, {L"s"_k, v_s}, {L"a"_k, v_a}});
            })});
            return {};
        })}
    })}, {L"inkBleed"_k, record({
        {L"name"_k, L"にじみ"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"inDur"_k, formula([=](Arguments args148) mutable -> V {
            V v_dur = args148[0];
            return v_clamp({(v_dur * V(0.45)), V(0.15), V(0.8)});
        })},
        {L"apply"_k, formula([=](Arguments args149) mutable -> V {
            V v_env = args149[0];
            V v_it = args149[1];
            V v_p = args149[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_size = v_it[L"size"_k];
            V v_bl = minimum({V(36), (v_size * V(0.16))});
            v_glyphs({v_it, formula([=](Arguments args150) mutable -> V {
                V v_i = args150[0];
                V v_g = args150[1];
                V v_n = args150[2];
                V v_d = (V(v_n > V(1)) ? (root[L"r"_k]({v_seed, v_i, V(91)}) * V(0.45)) : V(0));
                V v_u = v_clamp({((v_p - v_d) / V(0.55))});
                if(V(v_u <= V(0))){
                    return v_HIDE;
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_e = v_E[L"outCubic"_k]({v_u});
                return record({{L"s"_k, v_lerp({V(0.5), V(1), v_oBack({v_u, V(1.1)})})}, {L"blur"_k, (v_bl * V(std::pow(((V(1) - v_e)).number(), (V(1.3)).number())))}, {L"a"_k, v_clamp({(v_u * V(3.2))})}});
            })});
            V v_h = (V(1) - root[L"smooth"_k]({V(0.2), V(0.88), v_p}));
            if(([&](V t)->V{return bool(t) ? V(v_h > V(0.02)) : t;})(V(!v_it[L"shadow"_k]))){
                (v_it.at(L"shadow"_k) = record({{L"color"_k, root[L"rgba"_k]({v_colOf({v_it}), (V(0.55) * v_h)})}, {L"blur"_k, ((v_size * V(0.3)) * v_h)}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}}));
            }
            return {};
        })}
    })}, {L"neonOn"_k, record({
        {L"name"_k, L"ネオン点灯"_v},
        {L"tags"_k, list({L"glitch"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"minDur"_k, V(0.6)},
        {L"inDur"_k, formula([=](Arguments args151) mutable -> V {
            V v_dur = args151[0];
            return v_clamp({(v_dur * V(0.5)), V(0.2), V(0.9)});
        })},
        {L"apply"_k, formula([=](Arguments args152) mutable -> V {
            V v_env = args152[0];
            V v_it = args152[1];
            V v_p = args152[2];
            V v_seed = (v_it[L"seed"_k] | V(0));
            V v_step = v_env[L"step"_k];
            v_glyphs({v_it, formula([=](Arguments args153) mutable -> V {
                V v_i = args153[0];
                V v_ig = (V(0.3) + (V(0.45) * root[L"r"_k]({v_seed, v_i, V(101)})));
                if(V(v_p >= (v_ig + V(0.12)))){
                    return V(nullptr);
                }
                if(V(v_p < (v_ig - V(0.22)))){
                    return record({{L"a"_k, (V(0.1) * v_clamp({(v_p * V(8))}))}});
                }
                V v_on = V(root[L"r"_k]({v_seed, v_i, v_step, V(102)}) < (V(0.25) + (V(0.75) * v_clamp({(((v_p - v_ig) + V(0.22)) / V(0.34))}))));
                return (v_on ? V(nullptr) : record({{L"a"_k, V(0.1)}}));
            })});
            V v_glow = (root[L"smooth"_k]({V(0.1), V(0.4), v_p}) * (V(1) - root[L"smooth"_k]({V(0.62), V(0.92), v_p})));
            V v_gc = (V(root[L"lum"_k]({v_colOf({v_it})}) > V(0.35)) ? v_colOf({v_it}) : v_pick({v_env[L"sc"_k][L"accent"_k], v_colOf({v_it})}));
            if(([&](V t)->V{return bool(t) ? V(!v_it[L"shadow"_k]) : t;})(V(v_glow > V(0.01)))){
                (v_it.at(L"shadow"_k) = record({{L"color"_k, root[L"rgba"_k]({v_gc, V(0.95)})}, {L"blur"_k, (minimum({V(80), (v_it[L"size"_k] * V(0.32))}) * v_glow)}, {L"dx"_k, V(0)}, {L"dy"_k, V(0)}}));
            }
            return {};
        })}
    })}, {L"cursorSweep"_k, record({
        {L"name"_k, L"カーソル掃引"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"inDur"_k, formula([=](Arguments args154) mutable -> V {
            V v_dur = args154[0];
            return v_clamp({(v_dur * V(0.4)), V(0.14), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args155) mutable -> V {
            V v_env = args155[0];
            V v_it = args155[1];
            V v_p = args155[2];
            V v_vert = V(!V(!v_it[L"vertical"_k]));
            V v_size = v_it[L"size"_k];
            V v_isx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_isy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_b0 = v_box({v_it});
            V v_bw = ((v_size * V(0.28)) * (v_vert ? v_isy : v_isx));
            V v_U0 = ((v_vert ? v_b0[L"y0"_k] : v_b0[L"x0"_k]) - v_bw);
            V v_U1 = ((v_vert ? v_b0[L"y1"_k] : v_b0[L"x1"_k]) + (v_bw * V(1.5)));
            V v_pos = v_lerp({v_U0, v_U1, v_E[L"outQuad"_k]({v_clamp({(v_p / V(0.85))})})});
            v_glyphs({v_it, formula([=](Arguments args156) mutable -> V {
                V v_i = args156[0];
                V v_g = args156[1];
                V item157 = v_glyphPos({v_g, v_isx, v_isy});
                V v_gx = item157[0u];
                V v_gy = item157[1u];
                V v_gu = (v_vert ? v_gy : v_gx);
                V v_hs = ((v_vert ? (v_g[L"h"_k] * v_isy) : (v_g[L"w"_k] * v_isx)) / V(2));
                V v_u = v_clamp({(((v_pos - (v_bw / V(2))) - (v_gu - v_hs)) / ((v_hs * V(2)) + (v_size * V(0.2))))});
                if(V(v_u <= V(0))){
                    return v_HIDE;
                }
                if(V(v_u >= V(1))){
                    return V(nullptr);
                }
                V v_e = v_oQuint({v_u});
                V v_o = record({{L"a"_k, v_clamp({(v_u * V(3))})}, {L"s"_k, v_lerp({V(0.7), V(1), v_e})}});
                if(v_vert){
                    (v_o.at(L"dy"_k) = (((V(1) - v_e) * v_size) * V(0.3)));
                }else{
                    (v_o.at(L"dx"_k) = (((V(1) - v_e) * v_size) * V(0.3)));
                }
                return v_o;
            })});
            v_postLocal({v_it, formula([=](Arguments args158) mutable -> V {
                V v_env2 = args158[0];
                V v_b = args158[1];
                V v_x = args158[2];
                V v_A = args158[3];
                V v_t = (v_bw * (V(1) - root[L"smooth"_k]({V(0.78), V(0.94), v_p})));
                if(V(v_t < V(0.5))){
                    return V{};
                }
                V v_m = (v_size * V(0.15));
                if(v_vert){
                    v_env2.invoke(L"rect"_k, {(v_b[L"x0"_k] - v_m), (v_pos - (v_t / V(2))), (v_b[L"w"_k] + (v_m * V(2))), v_t, v_env2[L"sc"_k][L"accent"_k], v_A, V(false)});
                }else{
                    v_env2.invoke(L"rect"_k, {(v_pos - (v_t / V(2))), (v_b[L"y0"_k] - v_m), v_t, (v_b[L"h"_k] + (v_m * V(2))), v_env2[L"sc"_k][L"accent"_k], v_A, V(false)});
                }
                return {};
            })});
            return {};
        })}
    })}, {L"stamp"_k, record({
        {L"name"_k, L"スタンプ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"inDur"_k, formula([=](Arguments args159) mutable -> V {
            V v_dur = args159[0];
            return v_clamp({(v_dur * V(0.4)), V(0.14), V(0.7)});
        })},
        {L"apply"_k, formula([=](Arguments args160) mutable -> V {
            V v_env = args160[0];
            V v_it = args160[1];
            V v_p = args160[2];
            V v_tI = V(0.42);
            V v_dir = v_dirOf({v_env, V(37)});
            V v_b = v_box({v_it});
            V v_size = v_it[L"size"_k];
            if(V(v_p < v_tI)){
                V v_t = v_E[L"inQuad"_k]({(v_p / v_tI)});
                v_scaleAbout({v_it, v_lerp({V(2.3), V(1), v_t}), v_b});
                (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + ((v_dir * (-V(22))) * (V(1) - v_t))));
                (v_it.at(L"alpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_clamp({((v_p / v_tI) * V(3))})));
            }else{
                V v_t = ((v_p - v_tI) / (V(1) - v_tI));
                V v_dec = V(std::pow(((V(1) - v_t)).number(), (V(2)).number()));
                (v_it.at(L"x"_k) += (((root[L"rs"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), v_env[L"step"_k], V(1)}) * v_size) * V(0.05)) * v_dec));
                (v_it.at(L"y"_k) += (((root[L"rs"_k]({(v_env[L"cut"_k][L"seed"_k] | V(0)), v_env[L"step"_k], V(2)}) * v_size) * V(0.03)) * v_dec));
                v_scaleAbout({v_it, (V(1) - ((V(0.05) * V(std::exp((((-v_t) * V(9))).number()))) * (V(1) - v_t))), v_b});
                V v_lt = v_clamp({(v_t / V(0.7))});
                if(V(v_lt < V(1))){
                    v_postLocal({v_it, formula([=](Arguments args161) mutable -> V {
                        V v_env2 = args161[0];
                        V v_bb = args161[1];
                        V v_x = args161[2];
                        V v_A = args161[3];
                        V v_m = (v_size * V(0.28));
                        V v_rx = ((v_bb[L"w"_k] / V(2)) + v_m);
                        V v_ry = ((v_bb[L"h"_k] / V(2)) + v_m);
                        V v_e = v_oQuart({v_lt});
                        V v_a = ((V(1) - v_lt) * v_A);
                        V v_L = (v_size * V(0.42));
                        V v_lw = maximum({V(2), (v_size * V(0.05))});
                        V v_N = (V(v_glyphN({v_x}) <= V(1)) ? V(6) : V(12));
                        for(V v_k = V(0); V(v_k < v_N); (v_k++)){
                            verifyBudget();
                            V v_an = (((v_k / v_N) * v_TAU) + V(0.26));
                            V v_c = V(std::cos((v_an).number()));
                            V v_s = V(std::sin((v_an).number()));
                            V v_r0 = (V(1) + (V(0.08) * v_e));
                            V v_x0 = ((v_bb[L"cx"_k] + ((v_c * v_rx) * v_r0)) + (((v_c * v_L) * V(0.6)) * v_e));
                            V v_y0 = ((v_bb[L"cy"_k] + ((v_s * v_ry) * v_r0)) + (((v_s * v_L) * V(0.6)) * v_e));
                            v_env2.invoke(L"line"_k, {list({list({v_x0, v_y0}), list({(v_x0 + ((v_c * v_L) * (V(1) - (v_e * V(0.6))))), (v_y0 + ((v_s * v_L) * (V(1) - (v_e * V(0.6)))))})}), v_env2[L"sc"_k][L"accent"_k], v_lw, v_a, V(false)});
                        }
                        return {};
                    })});
                }
            }
            return {};
        })}
    })}});
    V sourceentry162 = keys(v_DEFS);
    for(V entry162 : sourceentry162.each()){
        verifyBudget();
        V v_k = entry162;
        root[L"register"_k]({L"enter"_v, v_k, v_DEFS[v_k], v_P});
    }
}
}
