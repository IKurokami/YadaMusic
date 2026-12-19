// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_x2_exC
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_x2_exC(V root){
    V v_chainPost=deferred();
    V v_chainPre=deferred();
    V v_at=deferred();
    V v_dBox=deferred();
    V v_pivot=deferred();
    V v_scaleAt=deferred();
    V v_stretch=deferred();
    V v_toOutline=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"x2exC"_v;
    V v_DEG = root[L"DEG"_k];
    V v_PI = V(3.141592653589793);
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_BIG = V(8000);
    V v_X = record();
    V v_seg = formula([=](Arguments args1) mutable -> V {
        V v_x = args1[0];
        V v_a = args1[1];
        V v_b = args1[2];
        return v_clamp({((v_x - v_a) / (v_b - v_a))});
    });
    V v_ioC = formula([=](Arguments args2) mutable -> V {
        V v_x = args2[0];
        return v_E[L"inOutCubic"_k]({v_clamp({v_x})});
    });
    V v_oC = formula([=](Arguments args3) mutable -> V {
        V v_x = args3[0];
        return v_E[L"outCubic"_k]({v_clamp({v_x})});
    });
    V v_iC = formula([=](Arguments args4) mutable -> V {
        V v_x = args4[0];
        (v_x = v_clamp({v_x}));
        return ((v_x * v_x) * v_x);
    });
    V v_iQ = formula([=](Arguments args5) mutable -> V {
        V v_x = args5[0];
        (v_x = v_clamp({v_x}));
        return (v_x * v_x);
    });
    V v_win = formula([=](Arguments args6) mutable -> V {
        V v_p = args6[0];
        V v_o = args6[1];
        V v_spread = args6[2];
        return v_clamp({((v_p - (v_o * v_spread)) / (V(1) - v_spread))});
    });
    V v_isHex = formula([=](Arguments args7) mutable -> V {
        V v_c = args7[0];
        return ([&](V t)->V{return bool(t) ? regex(L"^#([0-9a-f]{3}|[0-9a-f]{6})$", L"i").invoke(L"test"_k, {v_c}) : t;})(V(kindOf(v_c) == L"string"_v));
    });
    V v_mixC = formula([=](Arguments args8) mutable -> V {
        V v_a = args8[0];
        V v_b = args8[1];
        V v_t = args8[2];
        (v_t = v_clamp({v_t}));
        if(V(v_t <= V(0.002))){
            return v_a;
        }
        if(V(v_t >= V(0.998))){
            return v_b;
        }
        return (([&](V t)->V{return bool(t) ? v_isHex({v_b}) : t;})(v_isHex({v_a})) ? root[L"mix"_k]({v_a, v_b, v_t}) : (V(v_t < V(0.5)) ? v_a : v_b));
    });
    V v_al = formula([=](Arguments args9) mutable -> V {
        V v_it = args9[0];
        return ([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]);
    });
    V v_cutN = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        return maximum({V(1), root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"text"_k] : t;})(v_env[L"cut"_k])))})});
    });
    V v_cutBit = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        V v_k = args11[1];
        return V((root[L"h"_k]({([&](V t)->V{return bool(t) ? (v_env[L"cut"_k][L"seed"_k] | V(0)) : t;})(v_env[L"cut"_k]), v_k, V(977)}) & V(1)) == V(1));
    });
    V v_hot = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        V v_it = args12[1];
        V v_sc = v_env[L"sc"_k];
        return (V(v_it[L"color"_k] == v_sc[L"accent"_k]) ? ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"accent2"_k]) : v_sc[L"accent"_k]);
    });
    V v_inkOf = formula([=](Arguments args13) mutable -> V {
        V v_env = args13[0];
        V v_it = args13[1];
        return (v_isHex({v_it[L"color"_k]}) ? v_it[L"color"_k] : v_env[L"sc"_k][L"fg"_k]);
    });
    V v_rot2 = formula([=](Arguments args14) mutable -> V {
        V v_x = args14[0];
        V v_y = args14[1];
        V v_r = args14[2];
        V v_c = V(std::cos((v_r).number()));
        V v_s = V(std::sin((v_r).number()));
        return list({((v_x * v_c) - (v_y * v_s)), ((v_x * v_s) + (v_y * v_c))});
    });
    V v_fresh = formula([=](Arguments args15) mutable -> V {
        V v_it = args15[0];
        (v_it.at(L"_m"_k) = V(nullptr));
        (v_it.at(L"_lay"_k) = V(nullptr));
        return {};
    });
    V v_lbox = formula([=](Arguments args16) mutable -> V {
        V v_it = args16[0];
        (v_it.at(L"_m"_k) = root[L"measure"_k]({v_it}));
        return root[L"itemBox"_k]({v_it});
    });
    bindFormula(v_chainPost, [=](Arguments args17) mutable -> V {
        V v_it = args17[0];
        V v_fn = args17[1];
        V v_p0 = v_it[L"post"_k];
        (v_it.at(L"post"_k) = formula([=](Arguments args18) mutable -> V {
            V v_env = args18[0];
            V v_it2 = args18[1];
            V v_bb = args18[2];
            if(v_p0){
                v_p0({v_env, v_it2, v_bb});
            }
            v_fn({v_env, v_it2, v_bb});
            return {};
        }));
        return {};
    });
    bindFormula(v_chainPre, [=](Arguments args19) mutable -> V {
        V v_it = args19[0];
        V v_fn = args19[1];
        V v_p0 = v_it[L"pre"_k];
        (v_it.at(L"pre"_k) = formula([=](Arguments args20) mutable -> V {
            V v_env = args20[0];
            V v_it2 = args20[1];
            if(v_p0){
                v_p0({v_env, v_it2});
            }
            v_fn({v_env, v_it2});
            return {};
        }));
        return {};
    });
    bindFormula(v_at, [=](Arguments args21) mutable -> V {
        V v_it = args21[0];
        V v_u = args21[1];
        V v_v = args21[2];
        V v_b = v_lbox({v_it});
        V item22 = v_rot2({(v_lerp({v_b[L"x0"_k], v_b[L"x1"_k], v_u}) - v_it[L"x"_k]), (v_lerp({v_b[L"y0"_k], v_b[L"y1"_k], v_v}) - v_it[L"y"_k]), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_dx = item22[0u];
        V v_dy = item22[1u];
        return list({(v_it[L"x"_k] + v_dx), (v_it[L"y"_k] + v_dy)});
    });
    bindFormula(v_dBox, [=](Arguments args23) mutable -> V {
        V v_it = args23[0];
        V v_pad = args23[1];
        V v_b = v_lbox({v_it});
        V v_r = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG);
        V v_x0 = V(1000000000);
        V v_y0 = V(1000000000);
        V v_x1 = (-V(1000000000));
        V v_y1 = (-V(1000000000));
        V sourceentry24 = list({list({v_b[L"x0"_k], v_b[L"y0"_k]}), list({v_b[L"x1"_k], v_b[L"y0"_k]}), list({v_b[L"x0"_k], v_b[L"y1"_k]}), list({v_b[L"x1"_k], v_b[L"y1"_k]})});
        for(V entry24 : sourceentry24.each()){
            verifyBudget();
            V item25 = entry24;
            V v_px = item25[0u];
            V v_py = item25[1u];
            V item26 = v_rot2({(v_px - v_it[L"x"_k]), (v_py - v_it[L"y"_k]), v_r});
            V v_dx = item26[0u];
            V v_dy = item26[1u];
            V v_x = (v_it[L"x"_k] + v_dx);
            V v_y = (v_it[L"y"_k] + v_dy);
            (v_x0 = minimum({v_x0, v_x}));
            (v_x1 = maximum({v_x1, v_x}));
            (v_y0 = minimum({v_y0, v_y}));
            (v_y1 = maximum({v_y1, v_y}));
        }
        (v_x0 -= v_pad);
        (v_x1 += v_pad);
        (v_y0 -= v_pad);
        (v_y1 += v_pad);
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"w"_k, (v_x1 - v_x0)}, {L"h"_k, (v_y1 - v_y0)}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}});
    });
    bindFormula(v_pivot, [=](Arguments args27) mutable -> V {
        V v_it = args27[0];
        V v_px = args27[1];
        V v_py = args27[2];
        V v_deg = args27[3];
        if(V(!v_deg)){
            return V{};
        }
        V item28 = v_rot2({(v_it[L"x"_k] - v_px), (v_it[L"y"_k] - v_py), (v_deg * v_DEG)});
        V v_dx = item28[0u];
        V v_dy = item28[1u];
        (v_it.at(L"x"_k) = (v_px + v_dx));
        (v_it.at(L"y"_k) = (v_py + v_dy));
        (v_it.at(L"rot"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + v_deg));
        return {};
    });
    bindFormula(v_scaleAt, [=](Arguments args29) mutable -> V {
        V v_it = args29[0];
        V v_px = args29[1];
        V v_py = args29[2];
        V v_k = args29[3];
        (v_k = maximum({V(0), v_k}));
        (v_it.at(L"size"_k) *= v_k);
        (v_it.at(L"x"_k) = (v_px + ((v_it[L"x"_k] - v_px) * v_k)));
        (v_it.at(L"y"_k) = (v_py + ((v_it[L"y"_k] - v_py) * v_k)));
        if(V(v_it[L"stroke"_k] > V(0))){
            (v_it.at(L"stroke"_k) *= v_k);
        }
        v_fresh({v_it});
        return {};
    });
    bindFormula(v_stretch, [=](Arguments args30) mutable -> V {
        V v_it = args30[0];
        V v_u = args30[1];
        V v_v = args30[2];
        V v_kx = args30[3];
        V v_ky = args30[4];
        V v_b = v_lbox({v_it});
        V v_ax = (v_lerp({v_b[L"x0"_k], v_b[L"x1"_k], v_u}) - v_it[L"x"_k]);
        V v_ay = (v_lerp({v_b[L"y0"_k], v_b[L"y1"_k], v_v}) - v_it[L"y"_k]);
        V item31 = v_rot2({(v_ax * (V(1) - v_kx)), (v_ay * (V(1) - v_ky)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)});
        V v_dx = item31[0u];
        V v_dy = item31[1u];
        (v_it.at(L"x"_k) += v_dx);
        (v_it.at(L"y"_k) += v_dy);
        (v_it.at(L"sx"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]) * v_kx));
        (v_it.at(L"sy"_k) = (([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]) * v_ky));
        v_fresh({v_it});
        return {};
    });
    V v_stretchAlong = formula([=](Arguments args32) mutable -> V {
        V v_it = args32[0];
        V v_a = args32[1];
        V v_kA = args32[2];
        V v_kC = args32[3];
        return (v_it[L"vertical"_k] ? v_stretch({v_it, V(0.5), v_a, v_kC, v_kA}) : v_stretch({v_it, v_a, V(0.5), v_kA, v_kC}));
    });
    V v_alongV = formula([=](Arguments args33) mutable -> V {
        V v_it = args33[0];
        return (v_it[L"vertical"_k] ? v_rot2({V(0), V(1), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)}) : v_rot2({V(1), V(0), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)}));
    });
    V v_crossV = formula([=](Arguments args34) mutable -> V {
        V v_it = args34[0];
        return (v_it[L"vertical"_k] ? v_rot2({V(1), V(0), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)}) : v_rot2({V(0), (-V(1)), (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)}));
    });
    V v_lenAlong = formula([=](Arguments args35) mutable -> V {
        V v_it = args35[0];
        V v_b = v_lbox({v_it});
        return (v_it[L"vertical"_k] ? v_b[L"h"_k] : v_b[L"w"_k]);
    });
    V v_offX = formula([=](Arguments args36) mutable -> V {
        V v_env = args36[0];
        V v_bb = args36[1];
        V v_dir = args36[2];
        V v_pad = args36[3];
        return ((V(v_dir > V(0)) ? (v_env[L"W"_k] - v_bb[L"x0"_k]) : v_bb[L"x1"_k]) + v_pad);
    });
    V v_offDown = formula([=](Arguments args37) mutable -> V {
        V v_env = args37[0];
        V v_bb = args37[1];
        V v_pad = args37[2];
        return ((v_env[L"H"_k] - v_bb[L"y0"_k]) + v_pad);
    });
    V v_copyOf = formula([=](Arguments args38) mutable -> V {
        V v_it = args38[0];
        V v_mods = args38[1];
        return assign({record(), v_it, record({{L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"pieceFn"_k, V(nullptr)}, {L"_m"_k, V(nullptr)}, {L"_lay"_k, V(nullptr)}}), v_mods});
    });
    bindFormula(v_toOutline, [=](Arguments args39) mutable -> V {
        V v_it = args39[0];
        V v_lw = args39[1];
        V v_o = record({{L"fill"_k, v_it[L"fill"_k]}, {L"stroke"_k, v_it[L"stroke"_k]}, {L"strokeColor"_k, v_it[L"strokeColor"_k]}, {L"shadow"_k, v_it[L"shadow"_k]}, {L"extrude"_k, v_it[L"extrude"_k]}, {L"alpha"_k, v_al({v_it})}});
        (v_it.at(L"fill"_k) = V(false));
        (v_it.at(L"stroke"_k) = maximum({([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"stroke"_k]), v_lw}));
        if(V(!v_it[L"strokeColor"_k])){
            (v_it.at(L"strokeColor"_k) = ([&](V t)->V{return bool(t) ? t : L"#ffffff"_v;})(v_it[L"color"_k]));
        }
        (v_it.at(L"shadow"_k) = V(nullptr));
        (v_it.at(L"extrude"_k) = V(nullptr));
        return v_o;
    });
    V v_OD = formula([=](Arguments args40) mutable -> V {
        V v_dur = args40[0];
        return v_clamp({(v_dur * V(0.42)), V(0.34), V(0.85)});
    });
    V v_OS = formula([=](Arguments args41) mutable -> V {
        V v_dur = args41[0];
        return v_clamp({(v_dur * V(0.34)), V(0.24), V(0.62)});
    });
    (v_X.at(L"xjGateSwing"_k) = record({
        {L"name"_k, L"開き戸"_v},
        {L"en"_k, L"Swing Gate"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"stretch"_v},
        {L"outDur"_k, v_OS},
        {L"apply"_k, formula([=](Arguments args42) mutable -> V {
            V v_env = args42[0];
            V v_it = args42[1];
            V v_p = args42[2];
            V v_end = (v_cutBit({v_env, V(1)}) ? V(1) : V(0));
            V v_v = V(!V(!v_it[L"vertical"_k]));
            V v_c0 = v_inkOf({v_env, v_it});
            V v_a = v_al({v_it});
            V v_sz = v_it[L"size"_k];
            V v_q = v_seg({v_p, V(0.1), V(1)});
            V v_th = ((v_E[L"inOutSine"_k]({v_q}) * v_PI) / V(2));
            V v_s = V(std::sin((v_th).number()));
            V v_k = (V(std::cos((v_th).number())) + ((V(0.05) * V(std::sin(((v_PI * v_seg({v_p, V(0), V(0.3)}))).number()))) * (V(1) - v_q)));
            V v_h0 = (v_v ? v_at({v_it, (-V(0.12)), v_end}) : v_at({v_it, v_end, (-V(0.12))}));
            V v_h1 = (v_v ? v_at({v_it, V(1.12), v_end}) : v_at({v_it, v_end, V(1.12)}));
            if(V(v_k < V(0.012))){
                (v_it.at(L"alpha"_k) = V(0));
            }else{
                v_stretchAlong({v_it, v_end, v_k, (V(1) + (V(0.14) * v_s))});
                if(v_isHex({v_it[L"color"_k]})){
                    (v_it.at(L"color"_k) = v_mixC({v_c0, v_env[L"sc"_k][L"bg"_k], (v_s * V(0.5))}));
                }
                (v_it.at(L"alpha"_k) = (v_a * (V(1) - root[L"smooth"_k]({V(0.86), V(1), v_q}))));
            }
            V v_la = (v_a * V(std::sqrt((V(std::sin(((v_PI * v_clamp({v_p}))).number()))).number())));
            V v_lw = maximum({V(2), (v_sz * V(0.03))});
            V v_acc = v_hot({v_env, v_it});
            if(V(v_la > V(0.01))){
                v_chainPost({v_it, formula([=](Arguments args43) mutable -> V {
                    V v_env2 = args43[0];
                    return v_env2.invoke(L"line"_k, {list({v_h0, v_h1}), v_acc, v_lw, v_la, V(false)});
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjQuarterTurn"_k) = record({
        {L"name"_k, L"直角に抜ける"_v},
        {L"en"_k, L"Quarter Turn"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"stretch"_v},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args44) mutable -> V {
            V v_env = args44[0];
            V v_it = args44[1];
            V v_p = args44[2];
            V v_dir = (v_cutBit({v_env, V(2)}) ? V(1) : (-V(1)));
            V v_go = (v_cutBit({v_env, V(3)}) ? V(1) : (-V(1)));
            V v_sz = v_it[L"size"_k];
            V v_c = v_at({v_it, V(0.5), V(0.5)});
            V v_L0 = v_lenAlong({v_it});
            V v_room = ((v_it[L"vertical"_k] ? v_env[L"W"_k] : v_env[L"H"_k]) * V(0.8));
            v_pivot({v_it, v_c[V(0)], v_c[V(1)], ((v_dir * V(90)) * v_E[L"outBack"_k]({v_seg({v_p, V(0), V(0.5)}), V(1.3)}))});
            if(V(v_L0 > v_room)){
                v_scaleAt({v_it, v_c[V(0)], v_c[V(1)], v_lerp({V(1), (v_room / v_L0), v_ioC({v_seg({v_p, V(0), V(0.45)})})})});
            }
            V v_u = v_iC({v_seg({v_p, V(0.42), V(1)})});
            V v_ax = v_alongV({v_it});
            V v_L = v_lenAlong({v_it});
            V v_dist = ((maximum({v_env[L"W"_k], v_env[L"H"_k]}) + (v_L * V(0.5))) + v_sz);
            (v_it.at(L"x"_k) += (((v_ax[V(0)] * v_dist) * v_u) * v_go));
            (v_it.at(L"y"_k) += (((v_ax[V(1)] * v_dist) * v_u) * v_go));
            if(V(v_u > V(0.004))){
                V v_m = minimum({V(1), (v_u * V(5))});
                v_stretchAlong({v_it, V(0.5), (V(1) + (V(0.35) * v_m)), (V(1) - (V(0.1) * v_m))});
                (v_it.at(L"streak"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, (((((-v_ax[V(0)]) * v_sz) * V(0.5)) * v_m) * v_go)}, {L"dy"_k, (((((-v_ax[V(1)]) * v_sz) * V(0.5)) * v_m) * v_go)}, {L"a"_k, (V(0.32) * v_m)}}));
            }
            return {};
        })}
    }));
    (v_X.at(L"xjNeedle"_k) = record({
        {L"name"_k, L"針になって飛ぶ"_v},
        {L"en"_k, L"Needle Shot"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args45) mutable -> V {
            V v_env = args45[0];
            V v_it = args45[1];
            V v_p = args45[2];
            V v_sz = v_it[L"size"_k];
            V v_go = (v_cutBit({v_env, V(4)}) ? V(1) : (-V(1)));
            V v_c0 = v_inkOf({v_env, v_it});
            V v_q1 = v_ioC({v_seg({v_p, V(0), V(0.44)})});
            V v_u = v_iC({v_seg({v_p, V(0.46), V(1)})});
            V v_cr = v_crossV({v_it});
            V v_b = v_lbox({v_it});
            V v_cl = (v_it[L"vertical"_k] ? v_b[L"w"_k] : v_b[L"h"_k]);
            v_stretchAlong({v_it, V(0.5), v_lerp({V(1), V(0.022), v_q1}), (v_lerp({V(1), V(1.55), v_q1}) + (V(1.5) * v_u))});
            if(v_isHex({v_it[L"color"_k]})){
                (v_it.at(L"color"_k) = v_mixC({v_c0, v_hot({v_env, v_it}), (v_q1 * V(0.85))}));
            }
            V v_dist = ((v_it[L"vertical"_k] ? v_env[L"W"_k] : v_env[L"H"_k]) + (v_cl * V(4)));
            (v_it.at(L"x"_k) += (((v_cr[V(0)] * v_dist) * v_u) * v_go));
            (v_it.at(L"y"_k) += (((v_cr[V(1)] * v_dist) * v_u) * v_go));
            if(V(v_u > V(0.004))){
                V v_m = minimum({V(1), (v_u * V(6))});
                (v_it.at(L"streak"_k) = record({{L"n"_k, V(4)}, {L"dx"_k, (((((-v_cr[V(0)]) * v_sz) * V(0.6)) * v_m) * v_go)}, {L"dy"_k, (((((-v_cr[V(1)]) * v_sz) * V(0.6)) * v_m) * v_go)}, {L"a"_k, (V(0.4) * v_m)}}));
            }
            return {};
        })}
    }));
    (v_X.at(L"xjBigWheel"_k) = record({
        {L"name"_k, L"大きな弧で去る"_v},
        {L"en"_k, L"Big Wheel"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"drift"_v},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args46) mutable -> V {
            V v_env = args46[0];
            V v_it = args46[1];
            V v_p = args46[2];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, V(0)});
            V v_side = (v_cutBit({v_env, V(5)}) ? V(1) : (-V(1)));
            V v_dir = (v_cutBit({v_env, V(6)}) ? V(1) : (-V(1)));
            V v_R = maximum({(v_env[L"H"_k] * V(0.75)), (v_bb[L"w"_k] * V(0.65))});
            V v_px = v_bb[L"cx"_k];
            V v_py = (v_bb[L"cy"_k] + (v_side * v_R));
            V v_travel = ((((v_env[L"W"_k] / V(2)) + V(std::abs(((v_bb[L"cx"_k] - (v_env[L"W"_k] / V(2)))).number()))) + (v_bb[L"w"_k] / V(2))) + v_sz);
            V v_ang = (V(v_travel < (v_R * V(0.9))) ? ((V(std::asin(((v_travel / v_R)).number())) / v_DEG) + V(14)) : V(150));
            V v_back = (((-V(5)) * v_oC({v_seg({v_p, V(0), V(0.2)})})) * (V(1) - v_ioC({v_seg({v_p, V(0.2), V(0.42)})})));
            v_pivot({v_it, v_px, v_py, ((v_dir * v_side) * (v_back + (v_ang * v_iC({v_seg({v_p, V(0.2), V(1)})}))))});
            (v_it.at(L"alpha"_k) = (v_al({v_it}) * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"xjWiper"_k) = record({
        {L"name"_k, L"角を軸に払う"_v},
        {L"en"_k, L"Corner Sweep"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"shrink"_v},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args47) mutable -> V {
            V v_env = args47[0];
            V v_it = args47[1];
            V v_p = args47[2];
            V v_sz = v_it[L"size"_k];
            V v_c = (v_cutBit({v_env, V(7)}) ? V(0) : V(1));
            V v_pv = v_at({v_it, v_c, V(1)});
            V v_a = v_al({v_it});
            V v_acc = v_hot({v_env, v_it});
            v_pivot({v_it, v_pv[V(0)], v_pv[V(1)], (((v_c ? V(1) : (-V(1))) * V(112)) * v_ioC({v_seg({v_p, V(0.06), V(0.88)})}))});
            v_scaleAt({v_it, v_pv[V(0)], v_pv[V(1)], (V(1) - (V(0.95) * v_iQ({v_seg({v_p, V(0.1), V(0.9)})})))});
            if(V(v_p > V(0.9))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            V v_r = (((v_sz * V(0.085)) * v_E[L"outBack"_k]({v_seg({v_p, V(0), V(0.12)}), V(2)})) * (V(1) - v_iC({v_seg({v_p, V(0.86), V(1)})})));
            if(V(v_r > V(0.3))){
                v_chainPost({v_it, formula([=](Arguments args48) mutable -> V {
                    V v_env2 = args48[0];
                    return v_env2.invoke(L"circle"_k, {v_pv[V(0)], v_pv[V(1)], v_r, v_acc, V(nullptr), V(1), v_a, V(false)});
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjRatchet"_k) = record({
        {L"name"_k, L"歯車送り"_v},
        {L"en"_k, L"Ratchet Out"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args49) mutable -> V {
            V v_env = args49[0];
            V v_it = args49[1];
            V v_p = args49[2];
            V v_n = V(5);
            V v_dir = (v_cutBit({v_env, V(8)}) ? V(1) : (-V(1)));
            V v_c = v_at({v_it, V(0.5), V(0.5)});
            V v_r = V(0);
            V v_s = V(0);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_x = v_seg({((v_p * v_n) - v_i), V(0.05), V(0.5)});
                (v_r += v_E[L"outBack"_k]({v_x, V(2.2)}));
                (v_s += v_ioC({v_x}));
            }
            v_pivot({v_it, v_c[V(0)], v_c[V(1)], ((v_dir * V(30)) * v_r)});
            V v_k = (V(1) - (v_s / v_n));
            if(V(v_k < V(0.02))){
                (v_it.at(L"alpha"_k) = V(0));
            }else{
                v_scaleAt({v_it, v_c[V(0)], v_c[V(1)], v_k});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjYank"_k) = record({
        {L"name"_k, L"糸で引き抜く"_v},
        {L"en"_k, L"Yanked Away"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"emotional"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args50) mutable -> V {
            V v_env = args50[0];
            V v_it = args50[1];
            V v_p = args50[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_dx = (v_cutBit({v_env, V(9)}) ? V(1) : (-V(1)));
            V v_v = V(!V(!v_it[L"vertical"_k]));
            V v_d = list({(v_dx * V(0.8)), (-V(0.6))});
            V v_hu = (v_v ? V(0.5) : (V(v_dx > V(0)) ? V(1) : V(0)));
            V v_hv = (v_v ? V(0) : V(0.5));
            V v_A = v_at({v_it, v_hu, v_hv});
            V v_bb = v_dBox({v_it, V(0)});
            V v_far = (((v_env[L"W"_k] + (v_bb[L"w"_k] * V(1.2))) + v_sz) / V(0.8));
            V v_T = list({(v_A[V(0)] + (v_d[V(0)] * v_far)), (v_A[V(1)] + (v_d[V(1)] * v_far))});
            V v_s1 = v_oC({v_seg({v_p, V(0), V(0.17)})});
            V v_j1 = V(std::sin(((v_PI * v_seg({v_p, V(0.2), V(0.32)}))).number()));
            V v_j2 = V(std::sin(((v_PI * v_seg({v_p, V(0.35), V(0.5)}))).number()));
            V v_u = v_seg({v_p, V(0.55), V(1)});
            V v_e = V(std::pow((v_u).number(), (V(1.25)).number()));
            V v_mv = ((v_sz * ((V(0.07) * v_j1) + (V(0.16) * v_j2))) + (v_far * v_e));
            v_pivot({v_it, v_A[V(0)], v_A[V(1)], (((-v_dx) * (((V(2.5) * v_j1) + (V(5) * v_j2)) + (V(13) * root[L"smooth"_k]({V(0), V(0.3), v_u})))) * (v_v ? (-V(0.6)) : V(1)))});
            (v_it.at(L"x"_k) += (v_d[V(0)] * v_mv));
            (v_it.at(L"y"_k) += (v_d[V(1)] * v_mv));
            if(V(v_u > V(0.02))){
                V v_m = minimum({V(1), (v_u * V(4))});
                (v_it.at(L"streak"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, ((((-v_d[V(0)]) * v_sz) * V(0.5)) * v_m)}, {L"dy"_k, ((((-v_d[V(1)]) * v_sz) * V(0.5)) * v_m)}, {L"a"_k, (V(0.3) * v_m)}}));
            }
            V v_lw = maximum({V(1.5), (v_sz * V(0.014))});
            V v_acc = v_hot({v_env, v_it});
            V v_sa = (v_a * (V(1) - v_seg({v_p, V(0.9), V(1)})));
            if(V(v_sa > V(0.01))){
                v_chainPost({v_it, formula([=](Arguments args51) mutable -> V {
                    V v_env2 = args51[0];
                    V v_it2 = args51[1];
                    V v_h = v_at({v_it2, v_hu, v_hv});
                    V v_sag = ((v_sz * V(0.35)) * (V(1) - v_seg({v_p, V(0.14), V(0.24)})));
                    V v_tip = list({v_lerp({v_T[V(0)], v_h[V(0)], v_s1}), v_lerp({v_T[V(1)], v_h[V(1)], v_s1})});
                    v_env2.invoke(L"line"_k, {list({v_T, list({((v_T[V(0)] + v_tip[V(0)]) / V(2)), (((v_T[V(1)] + v_tip[V(1)]) / V(2)) + v_sag)}), v_tip}), v_acc, v_lw, v_sa, V(false)});
                    if(V(v_s1 >= V(1))){
                        v_env2.invoke(L"circle"_k, {v_h[V(0)], v_h[V(1)], (v_lw * V(2.2)), v_acc, V(nullptr), V(1), v_sa, V(false)});
                    }
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjTrapdoor"_k) = record({
        {L"name"_k, L"床が抜ける"_v},
        {L"en"_k, L"Trapdoor"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args52) mutable -> V {
            V v_env = args52[0];
            V v_it = args52[1];
            V v_p = args52[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_bb = v_dBox({v_it, V(0)});
            V v_yf = (v_bb[L"y1"_k] + (v_sz * V(0.1)));
            V v_x0 = (v_bb[L"x0"_k] - (v_sz * V(0.2)));
            V v_x1 = (v_bb[L"x1"_k] + (v_sz * V(0.2)));
            V v_half = ((v_x1 - v_x0) / V(2));
            V v_h = v_seg({v_p, V(0.08), V(0.36)});
            V v_sq = V(std::sin(((v_PI * v_seg({v_p, V(0.36), V(0.5)}))).number()));
            V v_cr = V(std::sin(((v_PI * v_seg({v_p, V(0), V(0.1)}))).number()));
            v_stretch({v_it, V(0.5), V(1), ((V(1) + (V(0.1) * v_sq)) + (V(0.05) * v_cr)), ((V(1) - (V(0.24) * v_sq)) - (V(0.1) * v_cr))});
            (v_it.at(L"y"_k) += ((((((-v_sz) * V(0.45)) * V(4)) * v_h) * (V(1) - v_h)) + (v_offDown({v_env, v_bb, v_sz}) * v_iQ({v_seg({v_p, V(0.46), V(1)})}))));
            V v_l = v_oC({v_seg({v_p, V(0), V(0.1)})});
            V v_ang = ((V(86) * v_DEG) * v_E[L"outBack"_k]({v_seg({v_p, V(0.43), V(0.66)}), V(1.4)}));
            V v_la = (v_a * (V(1) - v_seg({v_p, V(0.84), V(1)})));
            V v_lw = maximum({V(2), (v_sz * V(0.03))});
            V v_acc = v_hot({v_env, v_it});
            V v_cx = ((V(std::cos((v_ang).number())) * v_half) * v_l);
            V v_cy = ((V(std::sin((v_ang).number())) * v_half) * v_l);
            if(([&](V t)->V{return bool(t) ? V(v_l > V(0.01)) : t;})(V(v_la > V(0.01)))){
                v_chainPost({v_it, formula([=](Arguments args53) mutable -> V {
                    V v_env2 = args53[0];
                    v_env2.invoke(L"line"_k, {list({list({v_x0, v_yf}), list({(v_x0 + v_cx), (v_yf + v_cy)})}), v_acc, v_lw, v_la, V(false)});
                    v_env2.invoke(L"line"_k, {list({list({v_x1, v_yf}), list({(v_x1 - v_cx), (v_yf + v_cy)})}), v_acc, v_lw, v_la, V(false)});
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjEdgeTeeter"_k) = record({
        {L"name"_k, L"縁から落ちる"_v},
        {L"en"_k, L"Off The Ledge"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.6)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args54) mutable -> V {
            V v_env = args54[0];
            V v_it = args54[1];
            V v_p = args54[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_bb = v_dBox({v_it, V(0)});
            V v_dir = (v_cutBit({v_env, V(10)}) ? V(1) : (-V(1)));
            V v_yl = (v_bb[L"y1"_k] + (v_sz * V(0.08)));
            V v_ex = (v_bb[L"cx"_k] + ((v_dir * v_bb[L"w"_k]) * V(0.1)));
            V v_sx0 = (V(v_dir > V(0)) ? (v_bb[L"x0"_k] - (v_sz * V(0.2))) : (v_bb[L"x1"_k] + (v_sz * V(0.2))));
            V v_th = ((v_dir * V(78)) * v_iQ({v_seg({v_p, V(0.3), V(0.8)})}));
            V v_s2 = ((v_bb[L"w"_k] * V(0.9)) * v_iQ({v_seg({v_p, V(0.42), V(1)})}));
            (v_it.at(L"x"_k) += (((v_dir * v_bb[L"w"_k]) * V(0.24)) * v_oC({v_seg({v_p, V(0), V(0.4)})})));
            v_pivot({v_it, v_ex, v_yl, v_th});
            (v_it.at(L"x"_k) += ((v_dir * V(std::cos(((v_th * v_DEG)).number()))) * v_s2));
            (v_it.at(L"y"_k) += (((v_dir * V(std::sin(((v_th * v_DEG)).number()))) * v_s2) + (v_offDown({v_env, v_bb, ((v_bb[L"w"_k] * V(0.5)) + v_sz)}) * v_iQ({v_seg({v_p, V(0.55), V(1)})}))));
            V v_l = v_oC({v_seg({v_p, V(0), V(0.12)})});
            V v_la = (v_a * (V(1) - v_seg({v_p, V(0.8), V(1)})));
            V v_lw = maximum({V(2), (v_sz * V(0.03))});
            V v_acc = v_hot({v_env, v_it});
            if(([&](V t)->V{return bool(t) ? V(v_l > V(0.01)) : t;})(V(v_la > V(0.01)))){
                v_chainPost({v_it, formula([=](Arguments args55) mutable -> V {
                    V v_env2 = args55[0];
                    v_env2.invoke(L"line"_k, {list({list({v_ex, v_yl}), list({v_lerp({v_ex, v_sx0, v_l}), v_yl})}), v_acc, v_lw, v_la, V(false)});
                    v_env2.invoke(L"line"_k, {list({list({v_ex, (v_yl - (v_lw / V(2)))}), list({v_ex, (v_yl + ((v_sz * V(0.22)) * v_l))})}), v_acc, v_lw, v_la, V(false)});
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjPuckHit"_k) = record({
        {L"name"_k, L"横から弾かれる"_v},
        {L"en"_k, L"Knocked Out"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"scatter"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args56) mutable -> V {
            V v_env = args56[0];
            V v_it = args56[1];
            V v_p = args56[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_bb = v_dBox({v_it, V(0)});
            V v_dir = (v_cutBit({v_env, V(11)}) ? V(1) : (-V(1)));
            V v_s = (v_sz * V(0.3));
            V v_t0 = V(0.3);
            V v_hitX = ((V(v_dir > V(0)) ? v_bb[L"x0"_k] : v_bb[L"x1"_k]) - ((v_dir * v_s) * V(0.5)));
            V v_u = v_seg({v_p, v_t0, V(1)});
            if(V(v_u > V(0))){
                V v_k = (V(1) - (V(0.14) * V(std::sin(((v_PI * v_seg({v_u, V(0), V(0.22)}))).number()))));
                v_stretch({v_it, (V(v_dir > V(0)) ? V(1) : V(0)), V(0.5), v_k, V(1)});
                (v_it.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) + (((v_dir * V(22)) * v_seg({v_u, V(0), V(0.05)})) * V(std::pow(((V(1) - v_u)).number(), (V(3)).number())))));
                V v_c = v_at({v_it, V(0.5), V(0.5)});
                v_pivot({v_it, v_c[V(0)], v_c[V(1)], ((v_dir * V(9)) * v_u)});
                (v_it.at(L"x"_k) += ((v_dir * v_offX({v_env, v_bb, v_dir, (v_sz * V(1.5))})) * V(std::pow((v_u).number(), (V(1.15)).number()))));
                (v_it.at(L"y"_k) -= ((v_sz * V(0.45)) * v_u));
                V v_m = (minimum({V(1), (v_u * V(5))}) * (V(1) - (v_u * V(0.5))));
                (v_it.at(L"streak"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, ((((-v_dir) * v_sz) * V(0.4)) * v_m)}, {L"dy"_k, V(0)}, {L"a"_k, (V(0.28) * v_m)}}));
            }
            V v_px = (V(v_p < v_t0) ? v_lerp({(V(v_dir > V(0)) ? (-v_s) : (v_env[L"W"_k] + v_s)), v_hitX, v_iQ({v_seg({v_p, V(0), v_t0})})}) : (v_hitX + (((v_dir * v_sz) * V(0.35)) * v_oC({v_seg({v_p, v_t0, V(0.62)})}))));
            V v_pa = (v_a * (V(1) - v_seg({v_p, V(0.6), V(0.86)})));
            V v_acc = v_hot({v_env, v_it});
            if(V(v_pa > V(0.01))){
                v_chainPost({v_it, formula([=](Arguments args57) mutable -> V {
                    V v_env2 = args57[0];
                    v_env2.invoke(L"rect"_k, {(v_px - (v_s / V(2))), (v_bb[L"cy"_k] - (v_s / V(2))), v_s, v_s, v_acc, v_pa, V(false)});
                    V v_f = V(std::sin(((v_PI * v_seg({v_p, v_t0, (v_t0 + V(0.12))}))).number()));
                    if(V(v_f > V(0.02))){
                        for(V v_i = (-V(1)); V(v_i <= V(1)); (v_i++)){
                            verifyBudget();
                            v_env2.invoke(L"line"_k, {list({list({(v_hitX + ((v_dir * v_s) * V(0.7))), (v_bb[L"cy"_k] + ((v_i * v_s) * V(0.7)))}), list({(v_hitX + ((v_dir * v_s) * (V(0.7) + (V(0.8) * v_f)))), (v_bb[L"cy"_k] + ((v_i * v_s) * (V(0.7) + (V(0.5) * v_f))))})}), v_acc, maximum({V(1.5), (v_sz * V(0.02))}), (v_pa * v_f), V(false)});
                        }
                    }
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjRubberSnap"_k) = record({
        {L"name"_k, L"ゴムで弾ける"_v},
        {L"en"_k, L"Rubber Snap"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V v_it = args58[1];
            V v_p = args58[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_a0 = (v_cutBit({v_env, V(12)}) ? V(0) : V(1));
            V v_sgn = (v_a0 ? (-V(1)) : V(1));
            V v_t0 = V(0.52);
            V v_pin = (v_it[L"vertical"_k] ? v_at({v_it, V(0.5), v_a0}) : v_at({v_it, v_a0, V(0.5)}));
            V v_acc = v_hot({v_env, v_it});
            V v_s1 = v_oC({v_seg({v_p, V(0), v_t0})});
            V v_K = (V(1) + (V(0.36) * v_s1));
            V v_kc = (V(1) - (V(0.2) * v_s1));
            v_stretchAlong({v_it, v_a0, v_K, v_kc});
            if(V(v_p > v_t0)){
                V v_u = v_seg({v_p, v_t0, V(1)});
                V v_k2 = ((v_lerp({V(1.36), V(0.5), v_E[L"outExpo"_k]({v_seg({v_u, V(0), V(0.22)})})}) + ((V(0.16) * V(std::sin(((v_u * V(34))).number()))) * V(std::exp((((-V(5)) * v_u)).number())))) / V(1.36));
                v_stretchAlong({v_it, (V(1) - v_a0), v_k2, v_lerp({V(1), V(1.4), v_oC({v_seg({v_u, V(0), V(0.2)})})})});
                V v_ax = v_alongV({v_it});
                V v_dist = ((maximum({v_env[L"W"_k], v_env[L"H"_k]}) + v_lenAlong({v_it})) + v_sz);
                V v_e = v_iQ({v_u});
                (v_it.at(L"x"_k) += (((v_ax[V(0)] * v_sgn) * v_dist) * v_e));
                (v_it.at(L"y"_k) += (((v_ax[V(1)] * v_sgn) * v_dist) * v_e));
                V v_m = minimum({V(1), (v_u * V(5))});
                (v_it.at(L"streak"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, (((((-v_ax[V(0)]) * v_sgn) * v_sz) * V(0.5)) * v_m)}, {L"dy"_k, (((((-v_ax[V(1)]) * v_sgn) * v_sz) * V(0.5)) * v_m)}, {L"a"_k, (V(0.3) * v_m)}}));
            }else{
                if(V(v_p > V(0.3))){
                    (v_it.at(L"x"_k) += (((V(std::sin(((v_p * V(190))).number())) * v_sz) * V(0.006)) * v_s1));
                }
            }
            V v_pop = v_seg({v_p, v_t0, (v_t0 + V(0.12))});
            V v_r = (((v_sz * V(0.07)) * v_E[L"outBack"_k]({v_seg({v_p, V(0), V(0.1)}), V(2)})) * (V(1) + (V(1.6) * v_pop)));
            V v_pa = (v_a * (V(1) - v_pop));
            if(([&](V t)->V{return bool(t) ? V(v_r > V(0.3)) : t;})(V(v_pa > V(0.01)))){
                v_chainPost({v_it, formula([=](Arguments args59) mutable -> V {
                    V v_env2 = args59[0];
                    return (V(v_pop > V(0)) ? v_env2.invoke(L"circle"_k, {v_pin[V(0)], v_pin[V(1)], v_r, V(nullptr), v_acc, maximum({V(1.5), (v_sz * V(0.02))}), v_pa, V(false)}) : v_env2.invoke(L"circle"_k, {v_pin[V(0)], v_pin[V(1)], v_r, v_acc, V(nullptr), V(1), v_pa, V(false)}));
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjCardToss"_k) = record({
        {L"name"_k, L"放り投げる"_v},
        {L"en"_k, L"Card Toss"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args60) mutable -> V {
            V v_env = args60[0];
            V v_it = args60[1];
            V v_p = args60[2];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, V(0)});
            V v_dir = (v_cutBit({v_env, V(13)}) ? V(1) : (-V(1)));
            V v_c0 = v_inkOf({v_env, v_it});
            V v_u = v_clamp({v_p});
            V v_c = v_at({v_it, V(0.5), V(0.5)});
            V v_ph = ((v_PI * V(3.5)) * V(std::pow((v_u).number(), (V(1.15)).number())));
            V v_cs = V(std::cos((v_ph).number()));
            V v_up = (v_env[L"H"_k] * V(0.7));
            v_scaleAt({v_it, v_c[V(0)], v_c[V(1)], (V(1) - (V(0.42) * v_u))});
            v_pivot({v_it, v_c[V(0)], v_c[V(1)], ((v_dir * V(22)) * v_u)});
            v_stretchAlong({v_it, V(0.5), V(1), maximum({V(0.045), V(std::abs((v_cs).number()))})});
            if(([&](V t)->V{return bool(t) ? v_isHex({v_it[L"color"_k]}) : t;})(V(v_cs < V(0)))){
                (v_it.at(L"color"_k) = v_mixC({v_c0, v_env[L"sc"_k][L"bg"_k], V(0.5)}));
            }
            (v_it.at(L"x"_k) += (((v_dir * v_env[L"W"_k]) * V(0.3)) * v_u));
            (v_it.at(L"y"_k) += (((-v_up) * v_u) + (((v_up + (v_offDown({v_env, v_bb, v_sz}) * V(1.15))) * v_u) * v_u)));
            (v_it.at(L"alpha"_k) = (v_al({v_it}) * (V(1) - root[L"smooth"_k]({V(0.92), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"xjWallSplat"_k) = record({
        {L"name"_k, L"壁にぶつかる"_v},
        {L"en"_k, L"Wall Splat"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"fall"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args61) mutable -> V {
            V v_env = args61[0];
            V v_it = args61[1];
            V v_p = args61[2];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, V(0)});
            V v_dir = (v_cutBit({v_env, V(14)}) ? V(1) : (-V(1)));
            V v_d = (V(v_dir > V(0)) ? (v_env[L"W"_k] - v_bb[L"x1"_k]) : v_bb[L"x0"_k]);
            V v_q1 = v_iQ({v_seg({v_p, V(0), V(0.4)})});
            V v_sq = v_oC({v_seg({v_p, V(0.4), V(0.5)})});
            V v_rb = V(std::sin(((v_PI * v_seg({v_p, V(0.5), V(0.66)}))).number()));
            V v_f = v_seg({v_p, V(0.58), V(1)});
            V v_turned = V(V(std::abs((V(std::sin(((([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)).number()))).number())) > V(0.72));
            (v_it.at(L"x"_k) += ((v_dir * v_d) * v_q1));
            if(([&](V t)->V{return bool(t) ? V(v_q1 > V(0.01)) : t;})(V(v_q1 < V(1)))){
                (v_it.at(L"streak"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, ((((-v_dir) * v_sz) * V(0.5)) * v_q1)}, {L"dy"_k, V(0)}, {L"a"_k, (V(0.3) * v_q1)}}));
            }
            if(V(v_sq > V(0))){
                V v_kx = ((V(1) - (V(0.7) * v_sq)) + (V(0.1) * v_rb));
                V v_ky = ((V(1) + (V(0.3) * v_sq)) + (V(0.5) * v_f));
                if(v_turned){
                    v_stretch({v_it, V(0.5), V(0.5), v_ky, v_kx});
                }else{
                    v_stretch({v_it, (V(v_dir > V(0)) ? V(1) : V(0)), V(0.5), v_kx, v_ky});
                }
                if(v_turned){
                    (v_it.at(L"x"_k) += (((v_dir * v_bb[L"w"_k]) * V(0.5)) * (V(1) - v_kx)));
                }
            }
            (v_it.at(L"y"_k) += (v_offDown({v_env, v_bb, (v_bb[L"h"_k] + v_sz)}) * v_iQ({v_f})));
            return {};
        })}
    }));
    (v_X.at(L"xjSlump"_k) = record({
        {L"name"_k, L"へたり込む"_v},
        {L"en"_k, L"Slump"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_it = args62[1];
            V v_p = args62[2];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, V(0)});
            V v_dir = (v_cutBit({v_env, V(15)}) ? V(1) : (-V(1)));
            V v_Lv = list({V(1), V(0.68), V(0.38), V(0.09)});
            V v_x = (v_clamp({(v_p / V(0.54))}) * V(3));
            V v_i = minimum({V(2), V(std::floor((v_x).number()))});
            V v_fr = (v_x - v_i);
            V v_L = (v_lerp({v_Lv[v_i], v_Lv[(v_i + V(1))], v_oC({v_seg({v_fr, V(0), V(0.6)})})}) + ((V(0.035) * V(std::sin(((v_PI * v_seg({v_fr, V(0.6), V(1)}))).number()))) * (V(v_p < V(0.54)) ? V(1) : V(0))));
            v_stretch({v_it, V(0.5), V(1), (V(1) + (V(0.1) * (V(1) - v_L))), v_L});
            (v_it.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) + ((v_dir * V(42)) * (V(1) - v_L))));
            (v_it.at(L"x"_k) += (v_dir * ((v_offX({v_env, v_bb, v_dir, (v_sz * V(2))}) * v_iQ({v_seg({v_p, V(0.55), V(0.97)})})) + ((v_sz * V(0.25)) * (V(1) - v_L)))));
            (v_it.at(L"alpha"_k) = (v_al({v_it}) * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"xjSpringHop"_k) = record({
        {L"name"_k, L"ばねで跳ぶ"_v},
        {L"en"_k, L"Spring Leap"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args63) mutable -> V {
            V v_env = args63[0];
            V v_it = args63[1];
            V v_p = args63[2];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, V(0)});
            V v_c = v_ioC({v_seg({v_p, V(0), V(0.34)})});
            V v_u = v_seg({v_p, V(0.37), V(1)});
            V v_ky = (V(v_u > V(0)) ? (V(1) - ((V(0.5) * V(std::cos(((v_u * V(17))).number()))) * V(std::exp((((-V(4.2)) * v_u)).number())))) : (V(1) - (V(0.5) * v_c)));
            v_stretch({v_it, V(0.5), V(1), (V(1) - (V(0.32) * (v_ky - V(1)))), v_ky});
            (v_it.at(L"y"_k) -= ((v_bb[L"y1"_k] + (v_sz * V(0.8))) * (V(1) - V(std::pow(((V(1) - v_u)).number(), (V(2.2)).number())))));
            V v_base = (v_bb[L"y1"_k] + (v_sz * V(0.04)));
            V v_w = ((v_bb[L"w"_k] * (V(0.5) + (V(0.5) * v_c))) * (V(1) + (V(0.5) * v_seg({v_u, V(0), V(0.3)}))));
            V v_la = ((v_al({v_it}) * v_c) * (V(1) - v_seg({v_u, V(0.05), V(0.4)})));
            V v_acc = v_hot({v_env, v_it});
            if(V(v_la > V(0.01))){
                v_chainPost({v_it, formula([=](Arguments args64) mutable -> V {
                    V v_env2 = args64[0];
                    return v_env2.invoke(L"rect"_k, {(v_bb[L"cx"_k] - (v_w / V(2))), v_base, v_w, maximum({V(2), (v_sz * V(0.025))}), v_acc, v_la, V(false)});
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjTug"_k) = record({
        {L"name"_k, L"揺さぶられる"_v},
        {L"en"_k, L"Tug Of War"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args65) mutable -> V {
            V v_env = args65[0];
            V v_it = args65[1];
            V v_p = args65[2];
            V v_sz = v_it[L"size"_k];
            V v_bb = v_dBox({v_it, V(0)});
            V v_dir = (v_cutBit({v_env, V(16)}) ? V(1) : (-V(1)));
            V v_W = v_env[L"W"_k];
            V v_off = v_offX({v_env, v_bb, v_dir, (v_sz * V(2))});
            V v_K = list({V(0), ((-V(0.045)) * v_W), (V(0.08) * v_W), ((-V(0.13)) * v_W)});
            V v_T = list({V(0), V(0.17), V(0.36), V(0.56)});
            V v_xAt = formula([=](Arguments args66) mutable -> V {
                V v_q = args66[0];
                (v_q = v_clamp({v_q}));
                if(V(v_q >= v_T[V(3)])){
                    return v_lerp({v_K[V(3)], (v_off - v_K[V(3)]), V(std::pow((v_seg({v_q, v_T[V(3)], V(0.97)})).number(), (V(2.4)).number()))});
                }
                for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                    verifyBudget();
                    if(V(v_q < v_T[(v_i + V(1))])){
                        return v_lerp({v_K[v_i], v_K[(v_i + V(1))], v_ioC({v_seg({v_q, v_T[v_i], v_T[(v_i + V(1))]})})});
                    }
                }
                return v_K[V(3)];
            });
            V v_x = v_xAt({v_p});
            V v_vx = ((v_xAt({(v_p + V(0.008))}) - v_xAt({(v_p - V(0.008))})) / v_W);
            (v_it.at(L"x"_k) += (v_dir * v_x));
            (v_it.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) + (v_dir * v_clamp({(v_vx * V(1100)), (-V(24)), V(24)}))));
            V v_sp = minimum({V(1), (V(std::abs((v_vx).number())) * V(40))});
            v_stretch({v_it, V(0.5), V(0.5), (V(1) + (V(0.12) * v_sp)), (V(1) - (V(0.05) * v_sp))});
            if(([&](V t)->V{return bool(t) ? V(v_sp > V(0.05)) : t;})(V(v_p > v_T[V(3)]))){
                (v_it.at(L"streak"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, ((((-v_dir) * v_sz) * V(0.5)) * v_sp)}, {L"dy"_k, V(0)}, {L"a"_k, (V(0.3) * v_sp)}}));
            }
            return {};
        })}
    }));
    (v_X.at(L"xjFocusPull"_k) = record({
        {L"name"_k, L"ピント送り"_v},
        {L"en"_k, L"Focus Pull"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"blur"_v},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args67) mutable -> V {
            V v_env = args67[0];
            V v_it = args67[1];
            V v_p = args67[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_c = v_at({v_it, V(0.5), V(0.5)});
            V v_b = (V(v_p < V(0.3)) ? (V(0.5) * v_ioC({(v_p / V(0.3))})) : (V(v_p < V(0.48)) ? v_lerp({V(0.5), V(0.08), v_ioC({v_seg({v_p, V(0.3), V(0.48)})})}) : v_lerp({V(0.08), V(1), v_iQ({v_seg({v_p, V(0.48), V(1)})})})));
            v_scaleAt({v_it, v_c[V(0)], v_c[V(1)], (V(1) + (V(0.1) * v_b))});
            V v_fade = (V(1) - root[L"smooth"_k]({V(0.58), V(1), v_p}));
            if(v_env[L"allowFilter"_k]){
                (v_it.at(L"blur"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"blur"_k]) + ((v_b * v_sz) * V(0.26))));
                (v_it.at(L"alpha"_k) = (v_a * v_fade));
                return V{};
            }
            V v_r = ((v_b * v_sz) * V(0.1));
            V v_ca = (((v_a * v_fade) * V(0.24)) * minimum({V(1), (v_b * V(6))}));
            (v_it.at(L"alpha"_k) = ((v_a * v_fade) * (V(1) - (V(0.6) * minimum({V(1), (v_b * V(3))})))));
            if(V(v_ca > V(0.01))){
                v_chainPre({v_it, formula([=](Arguments args68) mutable -> V {
                    V v_env2 = args68[0];
                    V v_it2 = args68[1];
                    for(V v_k = V(0); V(v_k < V(6)); (v_k++)){
                        verifyBudget();
                        root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, record({{L"x"_k, (v_it2[L"x"_k] + (V(std::cos((((v_k * v_PI) / V(3))).number())) * v_r))}, {L"y"_k, (v_it2[L"y"_k] + (V(std::sin((((v_k * v_PI) / V(3))).number())) * v_r))}, {L"alpha"_k, v_ca}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}})})});
                    }
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjDoubleVision"_k) = record({
        {L"name"_k, L"二重像に割れる"_v},
        {L"en"_k, L"Double Vision"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v, L"calm"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"blur"_v},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args69) mutable -> V {
            V v_env = args69[0];
            V v_it = args69[1];
            V v_p = args69[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_e1 = ((v_sz * V(0.46)) * v_oC({v_seg({v_p, V(0), V(0.7)})}));
            V v_e2 = ((v_sz * V(0.3)) * v_oC({v_seg({v_p, V(0.28), V(1)})}));
            V v_cr = v_crossV({v_it});
            V v_ax = v_alongV({v_it});
            V v_A = ((v_a * v_lerp({V(1), V(0.5), v_seg({v_p, V(0), V(0.3)})})) * (V(1) - v_iQ({v_seg({v_p, V(0.4), V(1)})})));
            V v_c = v_at({v_it, V(0.5), V(0.5)});
            v_scaleAt({v_it, v_c[V(0)], v_c[V(1)], (V(1) + (V(0.05) * v_p))});
            V v_x1 = v_it[L"x"_k];
            V v_y1 = v_it[L"y"_k];
            V v_at4 = formula([=](Arguments args70) mutable -> V {
                V v_s1 = args70[0];
                V v_s2 = args70[1];
                return record({{L"x"_k, ((v_x1 + ((v_s1 * v_cr[V(0)]) * v_e1)) + ((v_s2 * v_ax[V(0)]) * v_e2))}, {L"y"_k, ((v_y1 + ((v_s1 * v_cr[V(1)]) * v_e1)) + ((v_s2 * v_ax[V(1)]) * v_e2))}});
            });
            assign({v_it, v_at4({V(1), V(1)})});
            (v_it.at(L"alpha"_k) = v_A);
            if(V(v_A > V(0.004))){
                v_chainPost({v_it, formula([=](Arguments args71) mutable -> V {
                    V v_env2 = args71[0];
                    V v_it2 = args71[1];
                    V v_m = record({{L"alpha"_k, v_A}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}});
                    root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, assign({v_at4({(-V(1)), V(1)}), v_m})})});
                    if(V(v_e2 > V(0.3))){
                        root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, assign({v_at4({V(1), (-V(1))}), v_m})})});
                        root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, assign({v_at4({(-V(1)), (-V(1))}), v_m})})});
                    }
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjColourDrain"_k) = record({
        {L"name"_k, L"色が抜ける"_v},
        {L"en"_k, L"Colour Drain"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"wipe"_v},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args72) mutable -> V {
            V v_env = args72[0];
            V v_it = args72[1];
            V v_p = args72[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_bb = v_dBox({v_it, (v_sz * V(0.3))});
            V v_turned = V(V(std::abs((V(std::sin(((([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) * v_DEG)).number()))).number())) > V(0.72));
            V v_v = V(V(!V(!v_it[L"vertical"_k])) != v_turned);
            V v_rev = v_cutBit({v_env, V(17)});
            V v_c0 = v_inkOf({v_env, v_it});
            V v_pale = v_mixC({v_c0, v_env[L"sc"_k][L"bg"_k], V(0.8)});
            V v_band = (v_sz * V(0.45));
            V v_N = V(3);
            V v_a0 = (v_v ? v_bb[L"y0"_k] : v_bb[L"x0"_k]);
            V v_a1 = (v_v ? v_bb[L"y1"_k] : v_bb[L"x1"_k]);
            V v_e = v_ioC({v_seg({v_p, V(0), V(0.62)})});
            V v_edge = (v_rev ? v_lerp({(v_a1 + (v_band * v_N)), v_a0, v_e}) : v_lerp({(v_a0 - (v_band * v_N)), v_a1, v_e}));
            V v_sg = (v_rev ? V(1) : (-V(1)));
            V v_R = formula([=](Arguments args73) mutable -> V {
                V v_ctx = args73[0];
                V v_t0 = args73[1];
                V v_t1 = args73[2];
                V v_lo = minimum({(v_edge + (v_sg * v_t0)), (v_edge + (v_sg * v_t1))});
                V v_hi = maximum({(v_edge + (v_sg * v_t0)), (v_edge + (v_sg * v_t1))});
                if(v_v){
                    v_ctx.invoke(L"rect"_k, {(-v_BIG), v_lo, (v_BIG * V(3)), (v_hi - v_lo)});
                }else{
                    v_ctx.invoke(L"rect"_k, {v_lo, (-v_BIG), (v_hi - v_lo), (v_BIG * V(3))});
                }
                return {};
            });
            V v_fa = (v_a * (V(1) - v_ioC({v_seg({v_p, V(0.5), V(1)})})));
            (v_it.at(L"clipFn"_k) = formula([=](Arguments args74) mutable -> V {
                V v_ctx = args74[0];
                return v_R({v_ctx, V(0), ((-v_BIG) * V(2))});
            }));
            if(V(v_fa > V(0.004))){
                v_chainPost({v_it, formula([=](Arguments args75) mutable -> V {
                    V v_env2 = args75[0];
                    V v_it2 = args75[1];
                    V v_ctx = v_env2[L"ctx"_k];
                    for(V v_k = V(0); V(v_k <= v_N); (v_k++)){
                        verifyBudget();
                        v_ctx.invoke(L"save"_k);
                        v_ctx.invoke(L"beginPath"_k);
                        v_R({v_ctx, (v_k * v_band), (V(v_k == v_N) ? (v_BIG * V(2)) : ((v_k + V(1)) * v_band))});
                        v_ctx.invoke(L"clip"_k);
                        root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, record({{L"color"_k, v_mixC({v_c0, v_pale, ((v_k + V(1)) / (v_N + V(1)))})}, {L"strokeColor"_k, (v_it2[L"strokeColor"_k] ? v_mixC({v_c0, v_pale, ((v_k + V(1)) / (v_N + V(1)))}) : v_it2[L"strokeColor"_k])}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"alpha"_k, v_fa}, {L"clipFn"_k, V(nullptr)}})})});
                        v_ctx.invoke(L"restore"_k);
                    }
                    return {};
                })});
            }
            if(V(v_e >= V(1))){
                (v_it.at(L"alpha"_k) = V(0));
            }
            return {};
        })}
    }));
    (v_X.at(L"xjComet"_k) = record({
        {L"name"_k, L"尾を引いて飛ぶ"_v},
        {L"en"_k, L"Comet Tail"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(1.2)},
        {L"ae"_k, L"drift"_v},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args76) mutable -> V {
            V v_env = args76[0];
            V v_it = args76[1];
            V v_p = args76[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_bb = v_dBox({v_it, V(0)});
            V v_dir = (v_cutBit({v_env, V(18)}) ? V(1) : (-V(1)));
            V v_off = v_offX({v_env, v_bb, v_dir, (v_sz * V(2))});
            V v_acc = v_hot({v_env, v_it});
            V v_c0 = v_inkOf({v_env, v_it});
            V v_c = v_at({v_it, V(0.5), V(0.5)});
            V v_base = record({{L"x"_k, v_it[L"x"_k]}, {L"y"_k, v_it[L"y"_k]}, {L"size"_k, v_it[L"size"_k]}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k])}, {L"stroke"_k, v_it[L"stroke"_k]}});
            V v_pose = formula([=](Arguments args77) mutable -> V {
                V v_o = args77[0];
                V v_u = args77[1];
                (v_u = v_clamp({v_u}));
                v_scaleAt({v_o, v_c[V(0)], v_c[V(1)], (V(1) - (V(0.5) * v_u))});
                v_pivot({v_o, v_c[V(0)], v_c[V(1)], (((-v_dir) * V(10)) * root[L"smooth"_k]({V(0.1), V(0.7), v_u}))});
                (v_o.at(L"x"_k) += ((v_dir * v_off) * V(std::pow((v_u).number(), (V(2.5)).number()))));
                (v_o.at(L"y"_k) += ((((-v_env[L"H"_k]) * V(0.42)) * V(std::pow((v_u).number(), (V(1.7)).number()))) + (((v_sz * V(0.3)) * V(std::sin(((v_PI * minimum({V(1), (v_u * V(2.4))}))).number()))) * (V(1) - v_u))));
                return {};
            });
            v_pose({v_it, v_p});
            V v_ta = ((v_a * V(0.55)) * minimum({V(1), (v_p * V(5))}));
            if(V(v_ta > V(0.01))){
                v_chainPre({v_it, formula([=](Arguments args78) mutable -> V {
                    V v_env2 = args78[0];
                    V v_it2 = args78[1];
                    if(V(v_env2[L"pass"_k] != L"main"_v)){
                        return V{};
                    }
                    for(V v_k = V(4); V(v_k >= V(1)); (v_k--)){
                        verifyBudget();
                        V v_o = v_copyOf({v_it2, assign({record(), v_base, record({{L"alpha"_k, (v_ta * V(std::pow((V(0.7)).number(), ((v_k - V(1))).number())))}, {L"color"_k, v_mixC({v_c0, v_acc, (v_k / V(5))})}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"blur"_k, V(0)}, {L"stroke"_k, V(0)}})})});
                        v_pose({v_o, (v_p - ((v_k * V(0.055)) * (V(0.4) + (V(0.6) * v_p))))});
                        root[L"drawItem"_k]({v_env2, v_o});
                    }
                    return {};
                })});
            }
            (v_it.at(L"alpha"_k) = (v_a * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"xjShellChase"_k) = record({
        {L"name"_k, L"抜け殻が追う"_v},
        {L"en"_k, L"Shell Follows"_v},
        {L"tags"_k, list({L"graphic"_v, L"emotional"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"stretch"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args79) mutable -> V {
            V v_env = args79[0];
            V v_it = args79[1];
            V v_p = args79[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_bb = v_dBox({v_it, V(0)});
            V v_dir = (v_cutBit({v_env, V(19)}) ? V(1) : (-V(1)));
            V v_off = v_offX({v_env, v_bb, v_dir, (v_sz * V(2))});
            V v_u = v_seg({v_p, V(0.42), V(0.96)});
            V v_e = v_iC({v_u});
            V v_hollow = V(v_it[L"fill"_k] == V(false));
            V v_b0 = record({{L"x"_k, v_it[L"x"_k]}, {L"y"_k, v_it[L"y"_k]}, {L"sx"_k, v_it[L"sx"_k]}, {L"sy"_k, v_it[L"sy"_k]}});
            V v_o = (v_hollow ? V(nullptr) : v_toOutline({v_it, (maximum({V(1.5), (v_sz * V(0.02))}) * minimum({V(1), (v_p * V(8))}))}));
            if(V(!v_hollow)){
                V v_q = v_seg({v_p, V(0), V(0.48)});
                V v_bx = ((v_dir * v_off) * v_iC({v_q}));
                V v_sk = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) - ((v_dir * V(14)) * V(std::sin(((v_PI * minimum({V(1), (v_q * V(1.4))}))).number()))));
                v_chainPost({v_it, formula([=](Arguments args80) mutable -> V {
                    V v_env2 = args80[0];
                    V v_it2 = args80[1];
                    if(V(v_q < V(1))){
                        root[L"drawItem"_k]({v_env2, v_copyOf({v_it2, assign({record(), v_o, v_b0, record({{L"x"_k, (v_b0[L"x"_k] + v_bx)}, {L"skew"_k, v_sk}})})})});
                    }
                    return {};
                })});
            }
            (v_it.at(L"x"_k) += (((((V(std::sin(((v_p * V(140))).number())) * v_sz) * V(0.012)) * v_seg({v_p, V(0.2), V(0.4)})) * (V(1) - v_u)) + ((v_dir * v_off) * v_e)));
            if(V(v_u > V(0))){
                v_stretch({v_it, V(0.5), V(0.5), (V(1) + (V(0.45) * minimum({V(1), (v_u * V(2.5))}))), (V(1) - (V(0.1) * minimum({V(1), (v_u * V(2.5))})))});
                (v_it.at(L"skew"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"skew"_k]) - ((v_dir * V(10)) * minimum({V(1), (v_u * V(3))}))));
            }
            (v_it.at(L"alpha"_k) = (v_a * (V(1) - root[L"smooth"_k]({V(0.9), V(1), v_p}))));
            return {};
        })}
    }));
    (v_X.at(L"xjShadowStay"_k) = record({
        {L"name"_k, L"影だけ残る"_v},
        {L"en"_k, L"Shadow Stays"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"drift"_v},
        {L"minDur"_k, V(0.55)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args81) mutable -> V {
            V v_env = args81[0];
            V v_it = args81[1];
            V v_p = args81[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_bb = v_dBox({v_it, V(0)});
            V v_c = v_at({v_it, V(0.5), V(0.5)});
            V v_c0 = v_inkOf({v_env, v_it});
            V v_base = record({{L"x"_k, v_it[L"x"_k]}, {L"y"_k, v_it[L"y"_k]}, {L"size"_k, v_it[L"size"_k]}, {L"stroke"_k, v_it[L"stroke"_k]}});
            V v_q1 = v_oC({v_seg({v_p, V(0), V(0.32)})});
            V v_u = v_iC({v_seg({v_p, V(0.26), V(0.74)})});
            V v_shC = v_mixC({v_env[L"sc"_k][L"bg"_k], v_c0, V(0.34)});
            v_scaleAt({v_it, v_c[V(0)], v_c[V(1)], ((V(1) + (V(0.09) * v_q1)) + (V(0.45) * v_u))});
            (v_it.at(L"x"_k) -= ((v_sz * V(0.03)) * v_q1));
            (v_it.at(L"y"_k) -= (((v_sz * V(0.22)) * v_q1) + (((v_bb[L"y1"_k] + (v_bb[L"h"_k] * V(0.8))) + v_sz) * v_u)));
            V v_sa = ((v_a * v_seg({v_p, V(0), V(0.1)})) * (V(1) - v_ioC({v_seg({v_p, V(0.66), V(1)})})));
            V v_k = (V(1) + (V(0.05) * v_u));
            if(V(v_sa > V(0.004))){
                v_chainPre({v_it, formula([=](Arguments args82) mutable -> V {
                    V v_env2 = args82[0];
                    V v_it2 = args82[1];
                    V v_o = v_copyOf({v_it2, assign({record(), v_base, record({{L"x"_k, (v_base[L"x"_k] + ((v_sz * V(0.05)) * v_q1))}, {L"y"_k, (v_base[L"y"_k] + ((v_sz * V(0.1)) * v_q1))}, {L"color"_k, v_shC}, {L"strokeColor"_k, (v_it2[L"strokeColor"_k] ? v_shC : v_it2[L"strokeColor"_k])}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"alpha"_k, v_sa}, {L"ghost"_k, V(false)}})})});
                    v_scaleAt({v_o, v_c[V(0)], (v_c[V(1)] + ((v_sz * V(0.1)) * v_q1)), v_k});
                    root[L"drawItem"_k]({v_env2, v_o});
                    return {};
                })});
            }
            return {};
        })}
    }));
    (v_X.at(L"xjThroughFocus"_k) = record({
        {L"name"_k, L"焦点を越える"_v},
        {L"en"_k, L"Through Focus"_v},
        {L"tags"_k, list({L"emotional"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"shrink"_v},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args83) mutable -> V {
            V v_env = args83[0];
            V v_it = args83[1];
            V v_p = args83[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_c = v_at({v_it, V(0.5), V(0.5)});
            V v_t0 = V(0.44);
            if(V(v_p < v_t0)){
                v_scaleAt({v_it, v_c[V(0)], v_c[V(1)], (V(1) - v_iC({(v_p / v_t0)}))});
                return V{};
            }
            V v_q = v_seg({v_p, v_t0, V(1)});
            V v_g = v_oC({v_q});
            v_pivot({v_it, v_c[V(0)], v_c[V(1)], V(180)});
            v_scaleAt({v_it, v_c[V(0)], v_c[V(1)], (V(1.25) * v_g)});
            (v_it.at(L"alpha"_k) = ((v_a * V(0.7)) * V(std::pow(((V(1) - v_q)).number(), (V(1.3)).number()))));
            (v_it.at(L"shadow"_k) = V(nullptr));
            (v_it.at(L"extrude"_k) = V(nullptr));
            if(v_env[L"allowFilter"_k]){
                (v_it.at(L"blur"_k) = (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"blur"_k]) + ((v_sz * V(0.12)) * v_g)));
            }else{
                (v_it.at(L"fillAlpha"_k) = (([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"fillAlpha"_k]) * V(0.45)));
                (v_it.at(L"stroke"_k) = maximum({([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"stroke"_k]), (v_sz * V(0.012))}));
                if(V(!v_it[L"strokeColor"_k])){
                    (v_it.at(L"strokeColor"_k) = v_it[L"color"_k]);
                }
            }
            return {};
        })}
    }));
    (v_X.at(L"xjPanSmear"_k) = record({
        {L"name"_k, L"流れて滲む"_v},
        {L"en"_k, L"Pan Smear"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"glitch"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"blur"_v},
        {L"outDur"_k, v_OS},
        {L"apply"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V v_it = args84[1];
            V v_p = args84[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_ax = v_alongV({v_it});
            V v_d = ((v_sz * V(0.42)) * v_oC({v_seg({v_p, V(0), V(0.85)})}));
            V v_e = v_iQ({v_p});
            V v_ca = (V(0.55) * v_seg({v_p, V(0), V(0.14)}));
            v_stretchAlong({v_it, V(0.5), (V(1) + (V(0.3) * v_e)), (V(1) - (V(0.45) * v_e))});
            (v_it.at(L"streak"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, ((v_ax[V(0)] * v_d) * V(1.25))}, {L"dy"_k, ((v_ax[V(1)] * v_d) * V(1.25))}, {L"a"_k, v_ca}}));
            (v_it.at(L"echo"_k) = record({{L"n"_k, V(3)}, {L"dx"_k, (((-v_ax[V(0)]) * v_d) * V(1.25))}, {L"dy"_k, (((-v_ax[V(1)]) * v_d) * V(1.25))}, {L"a"_k, (v_ca * V(0.8))}, {L"decay"_k, V(0.72)}}));
            (v_it.at(L"alpha"_k) = (v_a * (V(1) - v_ioC({v_seg({v_p, V(0.22), V(1)})}))));
            return {};
        })}
    }));
    (v_X.at(L"xjStepFade"_k) = record({
        {L"name"_k, L"コマ落ちフェード"_v},
        {L"en"_k, L"Stepped Fade"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"blur"_v},
        {L"outDur"_k, v_OS},
        {L"apply"_k, formula([=](Arguments args85) mutable -> V {
            V v_env = args85[0];
            V v_it = args85[1];
            V v_p = args85[2];
            V v_T = list({V(0.07), V(0.29), V(0.51), V(0.73), V(0.92)});
            V v_sz = v_it[L"size"_k];
            V v_s = V(0);
            while(([&](V t)->V{return bool(t) ? V(v_p >= v_T[v_s]) : t;})(V(v_s < V(5)))){
                verifyBudget();
                (v_s++);
            }
            if(V(!v_s)){
                return V{};
            }
            if(V(v_s >= V(5))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_c = v_at({v_it, V(0.5), V(0.5)});
            (v_it.at(L"alpha"_k) = (v_al({v_it}) * list({V(1), V(0.66), V(0.4), V(0.2), V(0.08)})[v_s]));
            if(v_isHex({v_it[L"color"_k]})){
                (v_it.at(L"color"_k) = v_mixC({v_it[L"color"_k], v_env[L"sc"_k][L"bg"_k], list({V(0), V(0.12), V(0.26), V(0.4), V(0.5)})[v_s]}));
            }
            v_scaleAt({v_it, v_c[V(0)], v_c[V(1)], (V(1) - (V(0.014) * v_s))});
            (v_it.at(L"y"_k) += ((v_sz * V(0.04)) * v_s));
            (v_it.at(L"shadow"_k) = V(nullptr));
            return {};
        })}
    }));
    (v_X.at(L"xjOnionSkin"_k) = record({
        {L"name"_k, L"残像コマ送り"_v},
        {L"en"_k, L"Onion Skin"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"glitch"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"glitch"_v},
        {L"minDur"_k, V(0.5)},
        {L"outDur"_k, v_OD},
        {L"apply"_k, formula([=](Arguments args86) mutable -> V {
            V v_env = args86[0];
            V v_it = args86[1];
            V v_p = args86[2];
            V v_sz = v_it[L"size"_k];
            V v_a = v_al({v_it});
            V v_dir = (v_cutBit({v_env, V(20)}) ? V(1) : (-V(1)));
            V v_up = (v_cutBit({v_env, V(21)}) ? (-V(1)) : V(1));
            V v_acc = v_hot({v_env, v_it});
            V v_c0 = v_inkOf({v_env, v_it});
            V v_c = v_at({v_it, V(0.5), V(0.5)});
            V v_base = record({{L"x"_k, v_it[L"x"_k]}, {L"y"_k, v_it[L"y"_k]}, {L"size"_k, v_it[L"size"_k]}, {L"rot"_k, ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k])}, {L"stroke"_k, v_it[L"stroke"_k]}});
            V v_L = maximum({(v_sz * V(0.9)), (v_env[L"W"_k] * V(0.07))});
            V v_OF = list({V(0), V(1), V(2.3), V(3.9)});
            V v_RT = list({V(0), (-V(5)), V(4), (-V(9))});
            V v_SC = list({V(1), V(0.95), V(0.89), V(0.82)});
            V v_pose = formula([=](Arguments args87) mutable -> V {
                V v_o = args87[0];
                V v_j = args87[1];
                v_pivot({v_o, v_c[V(0)], v_c[V(1)], (v_dir * v_RT[v_j])});
                v_scaleAt({v_o, v_c[V(0)], v_c[V(1)], v_SC[v_j]});
                (v_o.at(L"x"_k) += ((v_dir * v_L) * v_OF[v_j]));
                (v_o.at(L"y"_k) += (((v_up * v_L) * V(0.32)) * v_OF[v_j]));
                return {};
            });
            V v_s = (V(v_p < V(0.1)) ? V(0) : (V(v_p < V(0.3)) ? V(1) : (V(v_p < V(0.5)) ? V(2) : (V(v_p < V(0.7)) ? V(3) : V(4)))));
            if(V(!v_s)){
                return V{};
            }
            V v_fade = (V(v_s == V(4)) ? (V(1) - v_seg({v_p, V(0.7), V(0.98)})) : V(1));
            V v_lw = maximum({V(1.5), (v_sz * V(0.016))});
            v_chainPre({v_it, formula([=](Arguments args88) mutable -> V {
                V v_env2 = args88[0];
                V v_it2 = args88[1];
                for(V v_j = maximum({V(0), (v_s - V(2))}); V(v_j < v_s); (v_j++)){
                    verifyBudget();
                    V v_o = v_copyOf({v_it2, assign({record(), v_base, record({{L"fill"_k, V(false)}, {L"stroke"_k, v_lw}, {L"strokeColor"_k, (V(v_j == (v_s - V(1))) ? v_acc : v_c0)}, {L"alpha"_k, ((v_a * (V(v_j == (v_s - V(1))) ? V(0.75) : V(0.35))) * v_fade)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"dash"_k, V(nullptr)}})})});
                    v_pose({v_o, v_j});
                    root[L"drawItem"_k]({v_env2, v_o});
                }
                return {};
            })});
            if(V(v_s == V(4))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            v_pose({v_it, v_s});
            return {};
        })}
    }));
    V sourceentry89 = keys(v_X);
    for(V entry89 : sourceentry89.each()){
        verifyBudget();
        V v_k = entry89;
        V v_f = v_X[v_k][L"apply"_k];
        (v_X[v_k].at(L"apply"_k) = formula([=](Arguments args90) mutable -> V {
            V v_env = args90[0];
            V v_it = args90[1];
            V v_p = args90[2];
            V v_ctx = args90[3];
            (v_p = (v_p / V(0.88)));
            if(V(v_p >= V(0.998))){
                (v_it.at(L"alpha"_k) = V(0));
                return V{};
            }
            V v_N = v_cutN({v_env});
            if(([&](V t)->V{return bool(t) ? V(root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k]))}) == V(1)) : t;})(V(v_N > V(1)))){
                (v_p = v_win({v_p, v_clamp({(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k])) / (v_N - V(1)))}), V(0.4)}));
                if(V(v_p <= V(0))){
                    return V{};
                }
                if(V(v_p >= V(0.998))){
                    (v_it.at(L"alpha"_k) = V(0));
                    return V{};
                }
            }
            v_f({v_env, v_it, v_p, v_ctx});
            return {};
        }));
        root[L"register"_k]({L"exit"_v, v_k, v_X[v_k], v_P});
    }
}
}
