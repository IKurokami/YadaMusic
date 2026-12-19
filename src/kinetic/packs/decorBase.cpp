// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 07_decor
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_decorBase(V root){
    V v_E = root[L"E"_k];
    V v_center = formula([=](Arguments args1) mutable -> V {
        V v_env = args1[0];
        V v_bb = args1[1];
        return ([&](V t)->V{return bool(t) ? t : record({{L"x0"_k, (v_env[L"W"_k] * V(0.35))}, {L"x1"_k, (v_env[L"W"_k] * V(0.65))}, {L"y0"_k, (v_env[L"H"_k] * V(0.4))}, {L"y1"_k, (v_env[L"H"_k] * V(0.6))}, {L"cx"_k, (v_env[L"W"_k] / V(2))}, {L"cy"_k, (v_env[L"H"_k] / V(2))}});})(v_bb);
    });
    V v_monoF = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_inOut = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return (v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.3))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
    });
    (root.at(L"DECOR"_k) = record({{L"grid"_k, record({
        {L"name"_k, L"グリッド"_v},
        {L"layer"_k, L"back"_v},
        {L"draw"_k, formula([=](Arguments args4) mutable -> V {
            V v_env = args4[0];
            V v_bb = args4[1];
            V v_P = args4[2];
            V item5 = v_env;
            V v_W = item5[L"W"_k];
            V v_H = item5[L"H"_k];
            V v_sc = item5[L"sc"_k];
            V v_g = (v_H / ([&](V t)->V{return bool(t) ? t : V(8);})(v_P[L"n"_k]));
            V v_a = (V(0.12) * v_inOut({v_env}));
            if(V(v_a <= V(0))){
                return V{};
            }
            V v_pts = list({});
            for(V v_x = ((v_W / V(2)) % v_g); V(v_x < v_W); (v_x += v_g)){
                verifyBudget();
                v_env.invoke(L"line"_k, {list({list({v_x, V(0)}), list({v_x, v_H})}), v_sc[L"sub"_k], V(1), v_a, V(false)});
            }
            for(V v_y = ((v_H / V(2)) % v_g); V(v_y < v_H); (v_y += v_g)){
                verifyBudget();
                v_env.invoke(L"line"_k, {list({list({V(0), v_y}), list({v_W, v_y})}), v_sc[L"sub"_k], V(1), v_a, V(false)});
            }
            return {};
        })}
    })}, {L"stripes"_k, record({
        {L"name"_k, L"ストライプ"_v},
        {L"layer"_k, L"back"_v},
        {L"draw"_k, formula([=](Arguments args6) mutable -> V {
            V v_env = args6[0];
            V v_bb = args6[1];
            V v_P = args6[2];
            V item7 = v_env;
            V v_W = item7[L"W"_k];
            V v_H = item7[L"H"_k];
            V v_sc = item7[L"sc"_k];
            V v_ctx = item7[L"ctx"_k];
            V v_e = v_inOut({v_env});
            if(V(v_e <= V(0))){
                return V{};
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_P[L"corner"_k] ? (v_W * V(0.85)) : (v_W * V(0.15))), (v_P[L"corner"_k] ? (v_H * V(0.15)) : (v_H * V(0.85)))});
            v_ctx.invoke(L"rotate"_k, {((-V(35)) * root[L"DEG"_k])});
            V v_w = (v_H * V(0.04));
            for(V v_i = (-V(6)); V(v_i <= V(6)); (v_i++)){
                verifyBudget();
                v_env.invoke(L"rect"_k, {((((v_i * v_w) * V(2)) - (v_w / V(2))) + ((v_env[L"ltb"_k] * V(40)) % (v_w * V(2)))), (((-v_H) * V(0.18)) * v_e), v_w, ((v_H * V(0.36)) * v_e), (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"dim"_k]), V(0.9), V(false)});
            }
            v_ctx.invoke(L"restore"_k);
            return {};
        })}
    })}, {L"blobs"_k, record({
        {L"name"_k, L"インクの染み"_v},
        {L"layer"_k, L"back"_v},
        {L"draw"_k, formula([=](Arguments args8) mutable -> V {
            V v_env = args8[0];
            V v_bb = args8[1];
            V v_P = args8[2];
            V item9 = v_env;
            V v_W = item9[L"W"_k];
            V v_H = item9[L"H"_k];
            V v_sc = item9[L"sc"_k];
            V v_ctx = item9[L"ctx"_k];
            V v_s = v_P[L"seed"_k];
            V v_e = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.35))}), V(1.2)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_e <= V(0))){
                return V{};
            }
            for(V v_k = V(0); V(v_k < ([&](V t)->V{return bool(t) ? t : V(2);})(v_P[L"n"_k])); (v_k++)){
                verifyBudget();
                V v_cx = root[L"rr"_k]({(v_W * V(0.12)), (v_W * V(0.88)), v_s, v_k, V(1)});
                V v_cy = root[L"rr"_k]({(v_H * V(0.15)), (v_H * V(0.85)), v_s, v_k, V(2)});
                V v_R = (root[L"rr"_k]({(v_H * V(0.06)), (v_H * V(0.16)), v_s, v_k, V(3)}) * v_e);
                V v_m = V(14);
                V v_pts = list({});
                for(V v_i = V(0); V(v_i < v_m); (v_i++)){
                    verifyBudget();
                    V v_a = ((v_i / v_m) * root[L"TAU"_k]);
                    V v_r = (v_R * ((V(0.72) + (V(0.5) * root[L"r"_k]({v_s, v_k, v_i, V(4)}))) + (V(0.08) * V(std::sin((((v_env[L"ltb"_k] * V(3)) + v_i)).number())))));
                    v_pts.invoke(L"push"_k, {list({(v_cx + (V(std::cos((v_a).number())) * v_r)), (v_cy + (V(std::sin((v_a).number())) * v_r))})});
                }
                v_env.invoke(L"blob"_k, {v_pts, ((v_k % V(2)) ? v_sc[L"accent"_k] : ([&](V t)->V{return bool(t) ? t : v_sc[L"accent"_k];})(v_sc[L"accent2"_k])), V(0.95), V(true)});
            }
            return {};
        })}
    })}, {L"bars"_k, record({
        {L"name"_k, L"荒い帯"_v},
        {L"layer"_k, L"back"_v},
        {L"draw"_k, formula([=](Arguments args10) mutable -> V {
            V v_env = args10[0];
            V v_bb = args10[1];
            V v_P = args10[2];
            V item11 = v_env;
            V v_W = item11[L"W"_k];
            V v_H = item11[L"H"_k];
            V v_sc = item11[L"sc"_k];
            V v_s = v_P[L"seed"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(3);})(v_P[L"n"_k]);
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_k * V(0.05))) / V(0.3))})}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_y = (v_H * (V(root[L"r"_k]({v_s, v_k, V(11)}) < V(0.5)) ? root[L"rr"_k]({V(0.1), V(0.27), v_s, v_k, V(1)}) : root[L"rr"_k]({V(0.73), V(0.9), v_s, v_k, V(1)})));
                V v_h = (v_H * root[L"rr"_k]({V(0.03), V(0.08), v_s, v_k, V(2)}));
                V v_fromL = V(root[L"r"_k]({v_s, v_k, V(3)}) < V(0.5));
                V v_w = ((v_W * root[L"rr"_k]({V(0.35), V(0.75), v_s, v_k, V(4)})) * v_e);
                V v_x0 = (v_fromL ? (-V(10)) : ((v_W + V(10)) - v_w));
                V v_pts = list({});
                V v_m = V(10);
                for(V v_i = V(0); V(v_i <= v_m); (v_i++)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({(v_x0 + ((v_w * v_i) / v_m)), ((v_y - (v_h / V(2))) + ((root[L"rs"_k]({v_s, v_k, v_i, V(5)}) * v_h) * V(0.08)))})});
                }
                v_pts.invoke(L"push"_k, {list({((v_x0 + v_w) + ((root[L"rs"_k]({v_s, v_k, V(6)}) * v_h) * V(0.4))), (v_y + (v_h * V(0.1)))})});
                for(V v_i = v_m; V(v_i >= V(0)); (v_i--)){
                    verifyBudget();
                    v_pts.invoke(L"push"_k, {list({(v_x0 + ((v_w * v_i) / v_m)), ((v_y + (v_h / V(2))) + ((root[L"rs"_k]({v_s, v_k, v_i, V(7)}) * v_h) * V(0.08)))})});
                }
                v_env.invoke(L"poly"_k, {v_pts, (V(v_k == V(0)) ? v_sc[L"accent"_k] : v_sc[L"ink"_k]), V(0.92), V(true)});
            }
            return {};
        })}
    })}, {L"shapes"_k, record({
        {L"name"_k, L"図形"_v},
        {L"layer"_k, L"back"_v},
        {L"draw"_k, formula([=](Arguments args12) mutable -> V {
            V v_env = args12[0];
            V v_bb = args12[1];
            V v_P = args12[2];
            V item13 = v_env;
            V v_W = item13[L"W"_k];
            V v_H = item13[L"H"_k];
            V v_sc = item13[L"sc"_k];
            V v_ctx = item13[L"ctx"_k];
            V v_s = v_P[L"seed"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(5);})(v_P[L"n"_k]);
            for(V v_k = V(0); V(v_k < v_n); (v_k++)){
                verifyBudget();
                V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (root[L"r"_k]({v_s, v_k, V(9)}) * V(0.3))) / V(0.25))}), V(1.8)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_type = list({L"circle"_v, L"square"_v, L"tri"_v, L"halftone"_v, L"halftone"_v, L"ring"_v, L"ring"_v})[V(std::floor(((root[L"r"_k]({v_s, v_k, V(1)}) * V(7))).number()))];
                V v_top = V(root[L"r"_k]({v_s, v_k, V(4)}) < V(0.5));
                V v_x = (root[L"rr"_k]({(v_W * V(0.05)), (v_W * V(0.95)), v_s, v_k, V(2)}) + ((v_env[L"ltb"_k] * root[L"rs"_k]({v_s, v_k, V(3)})) * V(30)));
                V v_y = ((v_top ? root[L"rr"_k]({(v_H * V(0.06)), (v_H * V(0.24)), v_s, v_k, V(10)}) : root[L"rr"_k]({(v_H * V(0.76)), (v_H * V(0.94)), v_s, v_k, V(10)})) + ((v_env[L"ltb"_k] * root[L"rs"_k]({v_s, v_k, V(5)})) * V(20)));
                V v_r = (root[L"rr"_k]({(v_H * V(0.018)), (v_H * V(0.06)), v_s, v_k, V(6)}) * v_q);
                V v_rot = (((root[L"r"_k]({v_s, v_k, V(7)}) * V(360)) + ((v_env[L"ltb"_k] * root[L"rs"_k]({v_s, v_k, V(8)})) * V(60))) * root[L"DEG"_k]);
                V v_col = list({v_sc[L"accent"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_sc[L"accent2"_k]), v_sc[L"ink"_k], v_sc[L"fg"_k]})[(v_k % V(4))];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_y});
                v_ctx.invoke(L"rotate"_k, {v_rot});
                if(V(v_type == L"circle"_v)){
                    v_env.invoke(L"circle"_k, {V(0), V(0), v_r, v_col, V(nullptr), V(0), V(1), V(true)});
                }else{
                    if(V(v_type == L"ring"_v)){
                        v_env.invoke(L"circle"_k, {V(0), V(0), v_r, V(nullptr), v_col, maximum({V(2), (v_r * V(0.12))}), V(1), V(true)});
                    }else{
                        if(V(v_type == L"square"_v)){
                            v_env.invoke(L"rect"_k, {(-v_r), (-v_r), (v_r * V(2)), (v_r * V(2)), v_col, V(1), V(true)});
                        }else{
                            if(V(v_type == L"tri"_v)){
                                v_env.invoke(L"poly"_k, {list({list({V(0), (-v_r)}), list({(v_r * V(0.9)), (v_r * V(0.6))}), list({((-v_r) * V(0.9)), (v_r * V(0.6))})}), v_col, V(1), V(true)});
                            }else{
                                if(V(v_type == L"cross"_v)){
                                    v_env.invoke(L"rect"_k, {(-v_r), ((-v_r) * V(0.18)), (v_r * V(2)), (v_r * V(0.36)), v_col, V(1), V(true)});
                                    v_env.invoke(L"rect"_k, {((-v_r) * V(0.18)), (-v_r), (v_r * V(0.36)), (v_r * V(2)), v_col, V(1), V(true)});
                                }else{
                                    V v_d = (v_r / V(3.2));
                                    for(V v_i = (-V(3)); V(v_i <= V(3)); (v_i++)){
                                        verifyBudget();
                                        for(V v_j = (-V(3)); V(v_j <= V(3)); (v_j++)){
                                            verifyBudget();
                                            V v_rr = ((v_d * V(0.45)) * (V(1) - ((V(std::abs((v_i).number())) + V(std::abs((v_j).number()))) / V(8))));
                                            if(V(v_rr > V(0.5))){
                                                v_env.invoke(L"circle"_k, {(v_i * v_d), (v_j * v_d), v_rr, v_col, V(nullptr), V(0), V(1), V(true)});
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                v_ctx.invoke(L"restore"_k);
            }
            return {};
        })}
    })}, {L"counter"_k, record({
        {L"name"_k, L"大きな数字"_v},
        {L"layer"_k, L"back"_v},
        {L"draw"_k, formula([=](Arguments args14) mutable -> V {
            V v_env = args14[0];
            V v_bb = args14[1];
            V v_P = args14[2];
            V item15 = v_env;
            V v_W = item15[L"W"_k];
            V v_H = item15[L"H"_k];
            V v_sc = item15[L"sc"_k];
            V v_a = v_inOut({v_env});
            if(V(v_a <= V(0))){
                return V{};
            }
            V v_num = (V(v_P[L"mode"_k] == L"count"_v) ? string(V(std::floor((root[L"lerp"_k]({v_P[L"from"_k], v_P[L"to"_k], v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / (v_env[L"cut"_k][L"dur"_k] * V(0.8)))})})})).number()))) : string(((v_env[L"cut"_k][L"index"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v}));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_num}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"display"_k][V(0)]}, {L"size"_k, (v_H * V(0.5))}, {L"x"_k, (v_P[L"right"_k] ? (v_W * V(0.86)) : (v_W * V(0.14)))}, {L"y"_k, (v_H * (v_P[L"low"_k] ? V(0.72) : V(0.3)))}, {L"color"_k, (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"dim"_k])}, {L"alpha"_k, (v_a * (v_P[L"accent"_k] ? V(0.9) : V(1)))}, {L"ghost"_k, V(false)}})});
            return {};
        })}
    })}, {L"brackets"_k, record({
        {L"name"_k, L"枠マーク"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args16) mutable -> V {
            V v_env = args16[0];
            V v_bb = args16[1];
            V v_P = args16[2];
            (v_bb = v_center({v_env, v_bb}));
            V item17 = v_env;
            V v_sc = item17[L"sc"_k];
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.35))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_pad = (V(18) + ((v_bb[L"y1"_k] - v_bb[L"y0"_k]) * V(0.12)));
            V v_x0 = (v_bb[L"x0"_k] - v_pad);
            V v_x1 = (v_bb[L"x1"_k] + v_pad);
            V v_y0 = (v_bb[L"y0"_k] - v_pad);
            V v_y1 = (v_bb[L"y1"_k] + v_pad);
            V v_cx = ((v_x0 + v_x1) / V(2));
            V v_cy = ((v_y0 + v_y1) / V(2));
            V v_X0 = root[L"lerp"_k]({v_cx, v_x0, v_e});
            V v_X1 = root[L"lerp"_k]({v_cx, v_x1, v_e});
            V v_Y0 = root[L"lerp"_k]({v_cy, v_y0, v_e});
            V v_Y1 = root[L"lerp"_k]({v_cy, v_y1, v_e});
            V v_L = ((minimum({(v_x1 - v_x0), (v_y1 - v_y0)}) * V(0.16)) + V(8));
            V v_c = (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
            V v_w = V(2.2);
            v_env.invoke(L"line"_k, {list({list({v_X0, (v_Y0 + v_L)}), list({v_X0, v_Y0}), list({(v_X0 + v_L), v_Y0})}), v_c, v_w, V(1)});
            v_env.invoke(L"line"_k, {list({list({(v_X1 - v_L), v_Y0}), list({v_X1, v_Y0}), list({v_X1, (v_Y0 + v_L)})}), v_c, v_w, V(1)});
            v_env.invoke(L"line"_k, {list({list({v_X0, (v_Y1 - v_L)}), list({v_X0, v_Y1}), list({(v_X0 + v_L), v_Y1})}), v_c, v_w, V(1)});
            v_env.invoke(L"line"_k, {list({list({(v_X1 - v_L), v_Y1}), list({v_X1, v_Y1}), list({v_X1, (v_Y1 - v_L)})}), v_c, v_w, V(1)});
            return {};
        })}
    })}, {L"rings"_k, record({
        {L"name"_k, L"座標の円"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args18) mutable -> V {
            V v_env = args18[0];
            V v_bb = args18[1];
            V v_P = args18[2];
            (v_bb = v_center({v_env, v_bb}));
            V item19 = v_env;
            V v_W = item19[L"W"_k];
            V v_H = item19[L"H"_k];
            V v_sc = item19[L"sc"_k];
            V v_s = v_P[L"seed"_k];
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_R0 = ((maximum({(v_bb[L"x1"_k] - v_bb[L"x0"_k]), (v_bb[L"y1"_k] - v_bb[L"y0"_k])}) * V(0.55)) + (v_H * V(0.05)));
            for(V v_k = V(0); V(v_k < ([&](V t)->V{return bool(t) ? t : V(2);})(v_P[L"n"_k])); (v_k++)){
                verifyBudget();
                V v_R = (v_R0 * ((V(1) + (v_k * V(0.28))) + (root[L"r"_k]({v_s, v_k, V(1)}) * V(0.1))));
                V v_a0 = ((root[L"r"_k]({v_s, v_k, V(2)}) * V(360)) + (v_env[L"ltb"_k] * ((v_k % V(2)) ? (-V(14)) : V(10))));
                v_env.invoke(L"arc"_k, {v_cx, v_cy, v_R, v_a0, (v_a0 + ((V(360) * v_e) * (V(0.55) + (V(0.45) * root[L"r"_k]({v_s, v_k, V(3)}))))), v_sc[L"fg"_k], V(1.2), V(0.7), V(false)});
                V v_pa = ((v_a0 + V(40)) * root[L"DEG"_k]);
                V v_px = (v_cx + (V(std::cos((v_pa).number())) * v_R));
                V v_py = (v_cy + (V(std::sin((v_pa).number())) * v_R));
                v_env.invoke(L"circle"_k, {v_px, v_py, V(4), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"X"_v + string(round(v_px)) + L" Y"_v + string(round(v_py)))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, root[L"clamp"_k]({(v_H * V(0.015)), V(10), V(18)})}, {L"align"_k, L"left"_v}, {L"x"_k, (v_px + V(10))}, {L"y"_k, (v_py - V(12))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}})});
            }
            return {};
        })}
    })}, {L"dots"_k, record({
        {L"name"_k, L"ドットの輪"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args20) mutable -> V {
            V v_env = args20[0];
            V v_bb = args20[1];
            V v_P = args20[2];
            (v_bb = v_center({v_env, v_bb}));
            V item21 = v_env;
            V v_H = item21[L"H"_k];
            V v_sc = item21[L"sc"_k];
            V v_e = v_inOut({v_env});
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_cx = ((v_bb[L"x0"_k] + v_bb[L"x1"_k]) / V(2));
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_R = ((maximum({(v_bb[L"x1"_k] - v_bb[L"x0"_k]), (v_bb[L"y1"_k] - v_bb[L"y0"_k])}) * V(0.62)) + (v_H * V(0.04)));
            V v_m = V(36);
            for(V v_i = V(0); V(v_i < (v_m * v_e)); (v_i++)){
                verifyBudget();
                V v_a = ((((v_i / v_m) * V(360)) + (v_env[L"ltb"_k] * V(20))) * root[L"DEG"_k]);
                v_env.invoke(L"circle"_k, {(v_cx + (V(std::cos((v_a).number())) * v_R)), (v_cy + (V(std::sin((v_a).number())) * v_R)), (V((v_i % V(6)) == V(0)) ? V(4) : V(2.2)), (V((v_i % V(6)) == V(0)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), V(nullptr), V(0), V(0.85), V(false)});
            }
            return {};
        })}
    })}, {L"arrows"_k, record({
        {L"name"_k, L"矢印"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args22) mutable -> V {
            V v_env = args22[0];
            V v_bb = args22[1];
            V v_P = args22[2];
            (v_bb = v_center({v_env, v_bb}));
            V item23 = v_env;
            V v_W = item23[L"W"_k];
            V v_H = item23[L"H"_k];
            V v_sc = item23[L"sc"_k];
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.4))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_cy = ((v_bb[L"y0"_k] + v_bb[L"y1"_k]) / V(2));
            V v_s = root[L"clamp"_k]({(v_H * V(0.03)), V(14), V(40)});
            V v_gap = (v_s * V(0.9));
            V sourceentry24 = list({(-V(1)), V(1)});
            for(V entry24 : sourceentry24.each()){
                verifyBudget();
                V v_side = entry24;
                V v_xEdge = (V(v_side < V(0)) ? (v_bb[L"x0"_k] - (v_s * V(1.2))) : (v_bb[L"x1"_k] + (v_s * V(1.2))));
                for(V v_i = V(0); V(v_i < V(3)); (v_i++)){
                    verifyBudget();
                    V v_on = V(((v_env[L"step"_k] + v_i) % V(3)) != V(0));
                    V v_x = (v_xEdge + (v_side * ((v_i * v_gap) + (((V(1) - v_e) * v_W) * V(0.2)))));
                    V v_d = (-v_side);
                    v_env.invoke(L"line"_k, {list({list({(v_x - ((v_d * v_s) * V(0.35))), (v_cy - (v_s * V(0.5)))}), list({(v_x + ((v_d * v_s) * V(0.35))), v_cy}), list({(v_x - ((v_d * v_s) * V(0.35))), (v_cy + (v_s * V(0.5)))})}), (V(v_i == V(0)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), maximum({V(2), (v_s * V(0.14))}), (v_on ? V(1) : V(0.3)), V(false)});
                }
            }
            if(v_P[L"big"_k]){
                V v_x = (v_P[L"right"_k] ? (v_W * V(0.9)) : (v_W * V(0.1)));
                V v_y = (v_H * (v_P[L"low"_k] ? V(0.82) : V(0.2)));
                V v_L = ((v_H * V(0.1)) * v_e);
                V v_dx = (v_P[L"right"_k] ? (-V(1)) : V(1));
                V v_dy = (v_P[L"low"_k] ? (-V(1)) : V(1));
                v_env.invoke(L"line"_k, {list({list({v_x, v_y}), list({(v_x + (v_dx * v_L)), (v_y + (v_dy * v_L))})}), v_sc[L"fg"_k], maximum({V(3), (v_H * V(0.008))}), V(1), V(true)});
                v_env.invoke(L"line"_k, {list({list({(v_x + ((v_dx * v_L) * V(0.45))), (v_y + (v_dy * v_L))}), list({(v_x + (v_dx * v_L)), (v_y + (v_dy * v_L))}), list({(v_x + (v_dx * v_L)), (v_y + ((v_dy * v_L) * V(0.55)))})}), v_sc[L"fg"_k], maximum({V(3), (v_H * V(0.008))}), V(1), V(true)});
            }
            return {};
        })}
    })}, {L"slash"_k, record({
        {L"name"_k, L"スラッシュ"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args25) mutable -> V {
            V v_env = args25[0];
            V v_bb = args25[1];
            V v_P = args25[2];
            V item26 = v_env;
            V v_W = item26[L"W"_k];
            V v_H = item26[L"H"_k];
            V v_sc = item26[L"sc"_k];
            V v_s = v_P[L"seed"_k];
            for(V v_k = V(0); V(v_k < ([&](V t)->V{return bool(t) ? t : V(1);})(v_P[L"n"_k])); (v_k++)){
                verifyBudget();
                V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_k * V(0.06))) / V(0.35))})});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_ang = (root[L"rr"_k]({(-V(70)), (-V(20)), v_s, v_k, V(1)}) * root[L"DEG"_k]);
                V v_cx = root[L"rr"_k]({(v_W * V(0.3)), (v_W * V(0.7)), v_s, v_k, V(2)});
                V v_cy = root[L"rr"_k]({(v_H * V(0.3)), (v_H * V(0.7)), v_s, v_k, V(3)});
                V v_L = V(std::hypot((v_W).number(), (v_H).number()));
                V v_x0 = (v_cx - ((V(std::cos((v_ang).number())) * v_L) / V(2)));
                V v_y0 = (v_cy - ((V(std::sin((v_ang).number())) * v_L) / V(2)));
                V v_t0 = (V(v_env[L"pOut"_k] > V(0)) ? v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) : V(0));
                v_env.invoke(L"line"_k, {list({list({(v_x0 + ((V(std::cos((v_ang).number())) * v_L) * v_t0)), (v_y0 + ((V(std::sin((v_ang).number())) * v_L) * v_t0))}), list({(v_x0 + ((V(std::cos((v_ang).number())) * v_L) * v_e)), (v_y0 + ((V(std::sin((v_ang).number())) * v_L) * v_e))})}), (v_k ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), (v_k ? V(2) : V(1.4)), V(0.9), V(true)});
            }
            return {};
        })}
    })}, {L"sparks"_k, record({
        {L"name"_k, L"スパーク"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args27) mutable -> V {
            V v_env = args27[0];
            V v_bb = args27[1];
            V v_P = args27[2];
            V item28 = v_env;
            V v_W = item28[L"W"_k];
            V v_H = item28[L"H"_k];
            V v_sc = item28[L"sc"_k];
            V v_s = v_P[L"seed"_k];
            for(V v_k = V(0); V(v_k < ([&](V t)->V{return bool(t) ? t : V(6);})(v_P[L"n"_k])); (v_k++)){
                verifyBudget();
                V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (root[L"r"_k]({v_s, v_k, V(1)}) * V(0.4))) / V(0.2))}), V(2)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_x = root[L"rr"_k]({(v_W * V(0.05)), (v_W * V(0.95)), v_s, v_k, V(2)});
                V v_y = root[L"rr"_k]({(v_H * V(0.08)), (v_H * V(0.92)), v_s, v_k, V(3)});
                V v_r = (root[L"rr"_k]({(v_H * V(0.015)), (v_H * V(0.04)), v_s, v_k, V(4)}) * v_q);
                V v_rot = (((v_env[L"ltb"_k] * root[L"rs"_k]({v_s, v_k, V(5)})) * V(3)) + (root[L"r"_k]({v_s, v_k, V(6)}) * V(3)));
                V v_arms = (V(root[L"r"_k]({v_s, v_k, V(7)}) < V(0.5)) ? V(3) : V(4));
                for(V v_a = V(0); V(v_a < v_arms); (v_a++)){
                    verifyBudget();
                    V v_an = (v_rot + ((v_a * V(3.141592653589793)) / v_arms));
                    v_env.invoke(L"line"_k, {list({list({(v_x - (V(std::cos((v_an).number())) * v_r)), (v_y - (V(std::sin((v_an).number())) * v_r))}), list({(v_x + (V(std::cos((v_an).number())) * v_r)), (v_y + (V(std::sin((v_an).number())) * v_r))})}), (V((v_k % V(3)) == V(0)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]), maximum({V(1.5), (v_r * V(0.14))}), V(1), V(true)});
                }
            }
            return {};
        })}
    })}, {L"leaders"_k, record({
        {L"name"_k, L"引き出し線"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args29) mutable -> V {
            V v_env = args29[0];
            V v_bb = args29[1];
            V v_P = args29[2];
            (v_bb = v_center({v_env, v_bb}));
            V item30 = v_env;
            V v_W = item30[L"W"_k];
            V v_H = item30[L"H"_k];
            V v_sc = item30[L"sc"_k];
            V v_s = v_P[L"seed"_k];
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.1)) / V(0.45))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_labels = list({([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"lineText"_k];})(root[L"romaji"_k]({v_env[L"cut"_k][L"text"_k].invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})})), (((L"No."_v + string(((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v})) + L" / "_v) + root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})), ([&](V t)->V{return bool(t) ? t : L"─"_v;})(v_env[L"cut"_k][L"note"_k])});
            V v_fs = root[L"clamp"_k]({(v_H * V(0.018)), V(11), V(20)});
            V v_anchors = list({list({v_bb[L"x1"_k], v_bb[L"y0"_k]}), list({v_bb[L"x0"_k], v_bb[L"y1"_k]}), list({v_bb[L"x1"_k], v_bb[L"y1"_k]})});
            for(V v_k = V(0); V(v_k < V(2)); (v_k++)){
                verifyBudget();
                V item31 = v_anchors[v_k];
                V v_ax = item31[0u];
                V v_ay = item31[1u];
                V v_tx = root[L"clamp"_k]({(v_ax + (((V(v_k == V(1)) ? (-V(1)) : V(1)) * v_W) * root[L"rr"_k]({V(0.06), V(0.14), v_s, v_k, V(1)}))), (v_W * V(0.06)), (v_W * V(0.94))});
                V v_ty = root[L"clamp"_k]({(v_ay + (((V(v_k == V(0)) ? (-V(1)) : V(1)) * v_H) * root[L"rr"_k]({V(0.08), V(0.16), v_s, v_k, V(2)}))), (v_H * V(0.08)), (v_H * V(0.92))});
                v_env.invoke(L"polyPartial"_k, {list({list({v_ax, v_ay}), list({v_tx, v_ty}), list({(v_tx + (((V(v_k == V(1)) ? (-V(1)) : V(1)) * v_W) * V(0.05))), v_ty})}), v_e, v_sc[L"sub"_k], V(1.2), V(1), V(false)});
                v_env.invoke(L"circle"_k, {v_ax, v_ay, V(3.5), v_sc[L"accent"_k], V(nullptr), V(0), v_e, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_labels[v_k]}, {L"font"_k, (V(v_k == V(0)) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : v_monoF({v_env}))}, {L"size"_k, v_fs}, {L"align"_k, (V(v_k == V(1)) ? L"right"_v : L"left"_v)}, {L"x"_k, (v_tx + (((V(v_k == V(1)) ? (-V(1)) : V(1)) * v_W) * V(0.055)))}, {L"y"_k, (v_ty - (v_fs * V(0.9)))}, {L"track"_k, V(0.06)}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}})});
            }
            return {};
        })}
    })}, {L"waveform"_k, record({
        {L"name"_k, L"波形"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args32) mutable -> V {
            V v_env = args32[0];
            V v_bb = args32[1];
            V v_P = args32[2];
            V item33 = v_env;
            V v_W = item33[L"W"_k];
            V v_H = item33[L"H"_k];
            V v_sc = item33[L"sc"_k];
            V v_e = v_inOut({v_env});
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_y = (v_H * (v_P[L"low"_k] ? V(0.86) : V(0.14)));
            V v_n = V(120);
            V v_pts = list({});
            V v_en = (V((v_env[L"energy"_k]).present()) ? v_env[L"energy"_k] : V(0.5));
            for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
                verifyBudget();
                V v_u = (v_i / v_n);
                V v_x = root[L"lerp"_k]({(v_W * V(0.18)), (v_W * V(0.82)), v_u});
                V v_env2 = V(std::sin(((v_u * V(3.141592653589793))).number()));
                V v_amp = ((((v_H * V(0.035)) * v_env2) * (V(0.35) + v_en)) * (V(0.5) + (V(0.5) * root[L"noise1"_k]({((v_u * V(18)) + (v_env[L"t"_k] * V(9))), v_P[L"seed"_k]}))));
                v_pts.invoke(L"push"_k, {list({v_x, (v_y + ((v_i % V(2)) ? v_amp : (-v_amp)))})});
            }
            v_env.invoke(L"polyPartial"_k, {v_pts, v_e, v_sc[L"fg"_k], V(1.4), V(0.9), V(false)});
            return {};
        })}
    })}, {L"barcode"_k, record({
        {L"name"_k, L"バーコード"_v},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args34) mutable -> V {
            V v_env = args34[0];
            V v_bb = args34[1];
            V v_P = args34[2];
            V item35 = v_env;
            V v_W = item35[L"W"_k];
            V v_H = item35[L"H"_k];
            V v_sc = item35[L"sc"_k];
            V v_s = v_P[L"seed"_k];
            V v_e = v_inOut({v_env});
            if(V(v_e <= V(0))){
                return V{};
            }
            V v_x0 = (v_P[L"right"_k] ? (v_W * V(0.84)) : (v_W * V(0.06)));
            V v_y0 = (v_P[L"low"_k] ? (v_H * V(0.84)) : (v_H * V(0.07)));
            V v_h = (v_H * V(0.05));
            V v_x = v_x0;
            for(V v_i = V(0); V(v_i < V(34)); (v_i++)){
                verifyBudget();
                V v_w = (V(1) + V(std::floor(((root[L"r"_k]({v_s, v_i, V(1)}) * V(3.2))).number())));
                if(V(root[L"r"_k]({v_s, v_i, V(2)}) < V(0.62))){
                    v_env.invoke(L"rect"_k, {v_x, v_y0, (v_w * v_e), v_h, v_sc[L"fg"_k], V(0.9), V(false)});
                }
                (v_x += (v_w + V(1.5)));
            }
            v_env.invoke(L"draw"_k, {record({{L"text"_k, string((root[L"h"_k]({v_s, V(5)}) % V(1000000000))).invoke(L"padStart"_k, {V(9), L"0"_v})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, root[L"clamp"_k]({(v_H * V(0.014)), V(9), V(16)})}, {L"align"_k, L"left"_v}, {L"x"_k, v_x0}, {L"y"_k, ((v_y0 + v_h) + V(12))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_e * V(0.9))}, {L"ghost"_k, V(false)}, {L"track"_k, V(0.2)}})});
            return {};
        })}
    })}}));
    (root.at(L"DECOR_ORDER"_k) = list({L"brackets"_v, L"rings"_v, L"dots"_v, L"arrows"_v, L"slash"_v, L"sparks"_v, L"leaders"_v, L"waveform"_v, L"barcode"_v, L"grid"_v, L"stripes"_v, L"blobs"_v, L"bars"_v, L"shapes"_v, L"counter"_v}));
}
}
