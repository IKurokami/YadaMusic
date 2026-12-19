// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_typo3
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_typo3(V root){
    V v_cornerSpot=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"typo"_v;
    V v_SET = L"typo"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_g = args1[0];
        V v_key = args1[1];
        V v_def = args1[2];
        return root[L"register"_k]({v_g, v_key, assign({record({{L"set"_k, v_SET}}), v_def}), v_P});
    });
    V v_clamp = root[L"clamp"_k];
    V v_lerp = root[L"lerp"_k];
    V v_DEG = root[L"DEG"_k];
    V v_U = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        return (minimum({v_env[L"W"_k], v_env[L"H"_k]}) / V(1080));
    });
    V v_MG = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return round((minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.05)));
    });
    V v_monoF = formula([=](Arguments args4) mutable -> V {
        V v_env = args4[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_bodyF = formula([=](Arguments args5) mutable -> V {
        V v_env = args5[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_outE = formula([=](Arguments args6) mutable -> V {
        V v_env = args6[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_inE = formula([=](Arguments args7) mutable -> V {
        V v_env = args7[0];
        V v_d = fallback(args7[1], V(0.4));
        V v_delay = fallback(args7[2], V(0));
        return v_E[L"outExpo"_k]({v_clamp({((v_env[L"lt"_k] - v_delay) / v_d)})});
    });
    V v_pad2 = formula([=](Arguments args8) mutable -> V {
        V v_n = args8[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_FS = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return maximum({V(11), (V(16) * v_U({v_env}))});
    });
    V v_isSp = formula([=](Arguments args10) mutable -> V {
        V v_c = args10[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L"　"_v);})(V(v_c == L" "_v));
    });
    V v_accentOf = formula([=](Arguments args11) mutable -> V {
        V v_sc = args11[0];
        return (V(root[L"contrast"_k]({v_sc[L"accent"_k], v_sc[L"bg"_k]}) >= V(1.8)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k]);
    });
    V v_bw = formula([=](Arguments args12) mutable -> V {
        V v_bb = args12[0];
        return (v_bb[L"x1"_k] - v_bb[L"x0"_k]);
    });
    V v_bh = formula([=](Arguments args13) mutable -> V {
        V v_bb = args13[0];
        return (v_bb[L"y1"_k] - v_bb[L"y0"_k]);
    });
    V v_hitBB = formula([=](Arguments args14) mutable -> V {
        V v_x0 = args14[0];
        V v_y0 = args14[1];
        V v_x1 = args14[2];
        V v_y1 = args14[3];
        V v_bb = args14[4];
        V v_pad = fallback(args14[5], V(0));
        return V(!([&](V t)->V{return bool(t) ? t : V(v_y0 > (v_bb[L"y1"_k] + v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_y1 < (v_bb[L"y0"_k] - v_pad));})(([&](V t)->V{return bool(t) ? t : V(v_x0 > (v_bb[L"x1"_k] + v_pad));})(V(v_x1 < (v_bb[L"x0"_k] - v_pad))))));
    });
    V v_BBC = cache();
    V v_getBB = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        V v_bb = args15[1];
        if(([&](V t)->V{return bool(t) ? V(v_bb[L"y1"_k] > v_bb[L"y0"_k]) : t;})(([&](V t)->V{return bool(t) ? V(v_bb[L"x1"_k] > v_bb[L"x0"_k]) : t;})(([&](V t)->V{return bool(t) ? V(std::isfinite(((((v_bb[L"x0"_k] + v_bb[L"x1"_k]) + v_bb[L"y0"_k]) + v_bb[L"y1"_k])).number())) : t;})(v_bb)))){
            V v_b = record({{L"x0"_k, maximum({v_bb[L"x0"_k], ((-v_env[L"W"_k]) * V(0.1))})}, {L"x1"_k, minimum({v_bb[L"x1"_k], (v_env[L"W"_k] * V(1.1))})}, {L"y0"_k, maximum({v_bb[L"y0"_k], ((-v_env[L"H"_k]) * V(0.1))})}, {L"y1"_k, minimum({v_bb[L"y1"_k], (v_env[L"H"_k] * V(1.1))})}, {L"boxes"_k, ([&](V t)->V{return bool(t) ? t : list({});})(v_bb[L"boxes"_k])}, {L"cx"_k, v_bb[L"cx"_k]}, {L"cy"_k, v_bb[L"cy"_k]}});
            if(v_env[L"cut"_k]){
                v_BBC.invoke(L"set"_k, {v_env[L"cut"_k], v_b});
            }
            return v_b;
        }
        V v_c = ([&](V t)->V{return bool(t) ? v_BBC.invoke(L"get"_k, {v_env[L"cut"_k]}) : t;})(v_env[L"cut"_k]);
        return ([&](V t)->V{return bool(t) ? t : assign({record({{L"boxes"_k, list({})}}), root[L"centerBB"_k]({v_env, V(nullptr)})});})(v_c);
    });
    bindFormula(v_cornerSpot, [=](Arguments args16) mutable -> V {
        V v_env = args16[0];
        V v_bb = args16[1];
        V v_w = args16[2];
        V v_h = args16[3];
        V v_P = args16[4];
        V item17 = v_env;
        V v_W = item17[L"W"_k];
        V v_H = item17[L"H"_k];
        V v_m = v_MG({v_env});
        V v_sx0 = (v_P[L"right"_k] ? V(1) : (-V(1)));
        V v_sy0 = (v_P[L"low"_k] ? V(1) : (-V(1)));
        V sourceentry18 = list({list({v_sx0, v_sy0}), list({(-v_sx0), v_sy0}), list({v_sx0, (-v_sy0)}), list({(-v_sx0), (-v_sy0)})});
        for(V entry18 : sourceentry18.each()){
            verifyBudget();
            V item19 = entry18;
            V v_sx = item19[0u];
            V v_sy = item19[1u];
            V v_X = (V(v_sx > V(0)) ? ((v_W - v_m) - v_w) : v_m);
            V v_Y = (V(v_sy > V(0)) ? ((v_H - v_m) - v_h) : v_m);
            if(V(!v_hitBB({v_X, v_Y, (v_X + v_w), (v_Y + v_h), v_bb, (V(14) * v_U({v_env}))}))){
                return record({{L"x"_k, v_X}, {L"y"_k, v_Y}, {L"ok"_k, V(true)}, {L"sx"_k, v_sx}, {L"sy"_k, v_sy}});
            }
        }
        return record({{L"x"_k, v_m}, {L"y"_k, v_m}, {L"ok"_k, V(false)}, {L"sx"_k, (-V(1))}, {L"sy"_k, (-V(1))}});
    });
    V v_label = formula([=](Arguments args20) mutable -> V {
        V v_env = args20[0];
        V v_text = args20[1];
        V v_x = args20[2];
        V v_y = args20[3];
        V v_o = fallback(args20[4], record());
        return v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_text)}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : v_monoF({v_env});})(v_o[L"font"_k])}, {L"size"_k, ([&](V t)->V{return bool(t) ? t : v_FS({v_env});})(v_o[L"size"_k])}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, ([&](V t)->V{return bool(t) ? t : L"left"_v;})(v_o[L"align"_k])}, {L"track"_k, ([&](V t)->V{return t.present() ? t : V(0.12);})(v_o[L"track"_k])}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_env[L"sc"_k][L"sub"_k];})(v_o[L"color"_k])}, {L"alpha"_k, ([&](V t)->V{return t.present() ? t : V(1);})(v_o[L"alpha"_k])}, {L"ghost"_k, V(false)}})});
    });
    V v_textW = formula([=](Arguments args21) mutable -> V {
        V v_text = args21[0];
        V v_font = args21[1];
        V v_size = args21[2];
        V v_track = fallback(args21[3], V(0.12));
        return root[L"measure"_k]({record({{L"text"_k, v_text}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"track"_k, v_track}})})[L"w"_k];
    });
    V v_keyChar = formula([=](Arguments args22) mutable -> V {
        V v_text = args22[0];
        V v_arr = flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text))});
        V v_k = ([&](V t)->V{return bool(t) ? t : v_arr.invoke(L"find"_k, {formula([&](Arguments args25) mutable -> V {
            V v_c = args25[0];
            return V(!v_isSp({v_c}));
        })});})(([&](V t)->V{return bool(t) ? t : v_arr.invoke(L"find"_k, {formula([&](Arguments args24) mutable -> V {
            V v_c = args24[0];
            return ([&](V t)->V{return bool(t) ? V(!root[L"isSmallKana"_k]({v_c})) : t;})(([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_c})) : t;})(V(!v_isSp({v_c}))));
        })});})(v_arr.invoke(L"find"_k, {formula([&](Arguments args23) mutable -> V {
            V v_c = args23[0];
            return root[L"isKanji"_k]({v_c});
        })})));
        return ([&](V t)->V{return bool(t) ? t : V(nullptr);})(v_k);
    });
    V v_glyphEdges = formula([=](Arguments args26) mutable -> V {
        V v_env = args26[0];
        V v_bb = args26[1];
        V v_out = list({});
        if(([&](V t)->V{return bool(t) ? V(v_bb[L"boxes"_k][L"length"_k] <= V(40)) : t;})(([&](V t)->V{return bool(t) ? V((v_bb[L"cx"_k]).present()) : t;})(([&](V t)->V{return bool(t) ? v_bb[L"boxes"_k][L"length"_k] : t;})(v_bb[L"boxes"_k])))){
            V sourceentry27 = v_bb[L"boxes"_k];
            for(V entry27 : sourceentry27.each()){
                verifyBudget();
                V v_b = entry27;
                V v_x0 = ((v_bb[L"cx"_k] + v_b[L"x"_k]) - (v_b[L"w"_k] / V(2)));
                V v_x1 = ((v_bb[L"cx"_k] + v_b[L"x"_k]) + (v_b[L"w"_k] / V(2)));
                if(([&](V t)->V{return bool(t) ? V(v_x1 < (v_bb[L"x1"_k] + V(4))) : t;})(V(v_x0 > (v_bb[L"x0"_k] - V(4))))){
                    v_out.invoke(L"push"_k, {v_x0, v_x1});
                }
            }
        }
        if(V(v_out[L"length"_k] < V(2))){
            V v_n = maximum({V(1), minimum({V(16), root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k]))})})});
            for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
                verifyBudget();
                v_out.invoke(L"push"_k, {v_lerp({v_bb[L"x0"_k], v_bb[L"x1"_k], (v_i / v_n)})});
            }
        }
        v_out.invoke(L"sort"_k, {formula([&](Arguments args28) mutable -> V {
            V v_a = args28[0];
            V v_b = args28[1];
            return (v_a - v_b);
        })});
        V v_ded = list({});
        V sourceentry29 = v_out;
        for(V entry29 : sourceentry29.each()){
            verifyBudget();
            V v_x = entry29;
            if(([&](V t)->V{return bool(t) ? t : V((v_x - v_ded[(v_ded[L"length"_k] - V(1))]) > V(3));})(V(!v_ded[L"length"_k]))){
                v_ded.invoke(L"push"_k, {v_x});
            }
        }
        return v_ded.invoke(L"slice"_k, {V(0), V(34)});
    });
    v_reg({L"decor"_v, L"tyColophon"_v, record({
        {L"name"_k, L"奥付"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"graphic"_v})},
        {L"ae"_k, L"leaders"_v},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args30) mutable -> V {
            V v_env = args30[0];
            V v_bb0 = args30[1];
            V v_Pd = args30[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item31 = v_env;
            V v_sc = item31[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_fs = (v_FS({v_env}) * V(1.1));
            V v_lead = (v_fs * V(1.7));
            V v_txt = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_cut[L"text"_k])).invoke(L"trim"_k);
            V v_raw = v_txt.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_rj = root[L"romaji"_k]({v_raw});
            V v_rom = (([&](V t)->V{return bool(t) ? regex(L"[ぁ-ヿ]", L"").invoke(L"test"_k, {v_raw}) : t;})(v_rj) ? v_rj.invoke(L"toUpperCase"_k) : V(nullptr));
            V v_lt = string(([&](V t)->V{return bool(t) ? t : v_txt;})(v_cut[L"lineText"_k])).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k);
            V v_lines = list({list({(V(v_lt[L"length"_k] > V(18)) ? (flatten({v_lt}).invoke(L"slice"_k, {V(0), V(17)}).invoke(L"join"_k, {L""_v}) + L"…"_v) : v_lt), v_bodyF({v_env}), v_sc[L"fg"_k]}), list({(L"No."_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))})) + L"  "_v + string(root[L"fmtTime"_k]({v_cut[L"start"_k]})) + L" – "_v + string(root[L"fmtTime"_k]({v_cut[L"end"_k]}))), v_monoF({v_env}), v_sc[L"sub"_k]}), list({(L""_v + string(root[L"glyphCount"_k]({v_txt})) + L" CHARS"_v + string((v_rom ? (L"  /  "_v + (V(v_rom[L"length"_k] > V(16)) ? (v_rom.invoke(L"slice"_k, {V(0), V(15)}) + L"…"_v) : v_rom)) : L""_v))), v_monoF({v_env}), v_sc[L"sub"_k]})});
            V v_w = V(0);
            V sourceentry32 = v_lines;
            for(V entry32 : sourceentry32.each()){
                verifyBudget();
                V item33 = entry32;
                V v_t = item33[0u];
                V v_f = item33[1u];
                (v_w = maximum({v_w, v_textW({v_t, v_f, v_fs})}));
            }
            V v_h = (v_lead * v_lines[L"length"_k]);
            V v_sp = v_cornerSpot({v_env, v_bb, (v_w + (v_fs * V(1.4))), v_h, assign({record(), v_Pd, record({{L"low"_k, V(v_Pd[L"low"_k] != V(false))}})})});
            if(V(!v_sp[L"ok"_k])){
                return V{};
            }
            V v_x = (v_sp[L"x"_k] + (v_fs * V(1.4)));
            V v_e = (v_inE({v_env, V(0.6)}) * v_o);
            v_env.invoke(L"line"_k, {list({list({v_sp[L"x"_k], v_sp[L"y"_k]}), list({v_sp[L"x"_k], (v_sp[L"y"_k] + (v_h * v_e))})}), v_accentOf({v_sc}), maximum({V(1.5), (V(2) * v_u)}), v_o, V(false)});
            v_lines.invoke(L"forEach"_k, {formula([&](Arguments args34) mutable -> V {
                V item35 = args34[0];
                V v_t = item35[0u];
                V v_f = item35[1u];
                V v_c = item35[2u];
                V v_i = args34[1];
                V v_arr = flatten({v_t});
                V v_k = V(std::floor(((v_arr[L"length"_k] * v_clamp({(((v_env[L"lt"_k] - V(0.1)) - (v_i * V(0.14))) / V(0.45))}))).number()));
                if(V(v_k > V(0))){
                    v_label({v_env, v_arr.invoke(L"slice"_k, {V(0), v_k}).invoke(L"join"_k, {L""_v}), v_x, (v_sp[L"y"_k] + (v_lead * (v_i + V(0.5)))), record({{L"font"_k, v_f}, {L"size"_k, v_fs}, {L"color"_k, v_c}, {L"alpha"_k, (v_o * (v_i ? V(0.85) : V(1)))}})});
                }
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"tyRunningHead"_v, record({
        {L"name"_k, L"柱とノンブル"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v})},
        {L"ae"_k, L"timecodeBar"_v},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args36) mutable -> V {
            V v_env = args36[0];
            V v_bb0 = args36[1];
            V v_Pd = args36[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item37 = v_env;
            V v_W = item37[L"W"_k];
            V v_H = item37[L"H"_k];
            V v_sc = item37[L"sc"_k];
            V v_cut = v_env[L"cut"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_fs = (v_FS({v_env}) * V(0.9));
            V v_e = (v_inE({v_env, V(0.7)}) * v_o);
            V v_lw = maximum({V(1), v_u});
            V v_yH = (v_m + (v_fs * V(0.6)));
            if(V(!v_hitBB({V(0), (v_yH - v_fs), v_W, (v_yH + v_fs), v_bb, (V(8) * v_u)}))){
                V v_head = (L""_v + string(v_pad2({((v_cut[L"line"_k] | V(0)) + V(1))})) + L"　"_v + string(string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k]))).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k)));
                V v_hs = flatten({v_head}).invoke(L"slice"_k, {V(0), V(30)}).invoke(L"join"_k, {L""_v});
                V v_tw = v_textW({v_hs, v_bodyF({v_env}), v_fs, V(0.2)});
                V v_right = V(!V(!v_Pd[L"right"_k]));
                V v_x0 = (v_right ? ((v_W - v_m) - v_tw) : v_m);
                v_label({v_env, v_hs, v_x0, v_yH, record({{L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_fs}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_e}, {L"track"_k, V(0.2)}})});
                V v_a0 = (v_right ? (v_x0 - v_fs) : ((v_x0 + v_tw) + v_fs));
                V v_a1 = (v_right ? v_m : (v_W - v_m));
                if(V(((v_a1 - v_a0) * (v_right ? (-V(1)) : V(1))) > V(20))){
                    v_env.invoke(L"line"_k, {list({list({v_a0, v_yH}), list({v_lerp({v_a0, v_a1, v_e}), v_yH})}), v_sc[L"sub"_k], v_lw, (V(0.6) * v_o), V(false)});
                }
            }
            V v_yF = ((v_H - v_m) - (v_fs * V(0.2)));
            V v_folio = string(((v_cut[L"index"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(3), L"0"_v});
            V v_fw = v_textW({v_folio, v_monoF({v_env}), (v_fs * V(1.3)), V(0.2)});
            V v_xF = (v_Pd[L"right"_k] ? (v_m + (v_fw / V(2))) : ((v_W - v_m) - (v_fw / V(2))));
            if(V(!v_hitBB({(v_xF - v_fw), (v_yF - (v_fs * V(1.2))), (v_xF + v_fw), (v_yF + v_fs), v_bb, (V(8) * v_u)}))){
                V v_a = (v_E[L"outCubic"_k]({v_clamp({((v_env[L"lt"_k] - V(0.2)) / V(0.4))})}) * v_o);
                v_label({v_env, v_folio, v_xF, v_yF, record({{L"size"_k, (v_fs * V(1.3))}, {L"align"_k, L"center"_v}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_a}, {L"track"_k, V(0.2)}})});
                v_env.invoke(L"line"_k, {list({list({(v_xF - (v_fw * V(0.9))), (v_yF - (v_fs * V(1.1)))}), list({(v_xF + (v_fw * V(0.9))), (v_yF - (v_fs * V(1.1)))})}), v_accentOf({v_sc}), maximum({V(1.5), (V(2) * v_u)}), v_a, V(false)});
            }
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"tyGlyphBody"_v, record({
        {L"name"_k, L"字割り線"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"guides"_v},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args38) mutable -> V {
            V v_env = args38[0];
            V v_bb0 = args38[1];
            V v_Pd = args38[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item39 = v_env;
            V v_W = item39[L"W"_k];
            V v_H = item39[L"H"_k];
            V v_sc = item39[L"sc"_k];
            V v_u = v_U({v_env});
            V v_m = (v_MG({v_env}) * V(0.6));
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            if(V(v_bh({v_bb}) > (v_bw({v_bb}) * V(1.3)))){
                return V{};
            }
            V v_xs = v_glyphEdges({v_env, v_bb});
            V v_gap = ((V(10) * v_u) + (v_bh({v_bb}) * V(0.06)));
            V v_lw = maximum({V(1), (V(0.9) * v_u)});
            V v_col = v_sc[L"sub"_k];
            V v_a = (V(0.45) * v_o);
            v_xs.invoke(L"forEach"_k, {formula([&](Arguments args40) mutable -> V {
                V v_x = args40[0];
                V v_i = args40[1];
                V v_e = v_E[L"outExpo"_k]({v_clamp({((v_env[L"lt"_k] - (v_i * V(0.015))) / V(0.7))})});
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_t0 = (v_bb[L"y0"_k] - v_gap);
                V v_t1 = (v_t0 - ((v_t0 - v_m) * v_e));
                V v_b0 = (v_bb[L"y1"_k] + v_gap);
                V v_b1 = (v_b0 + (((v_H - v_m) - v_b0) * v_e));
                if(V(v_t0 > v_m)){
                    v_env.invoke(L"line"_k, {list({list({v_x, v_t0}), list({v_x, v_t1})}), v_col, v_lw, v_a, V(false)});
                }
                if(V(v_b0 < (v_H - v_m))){
                    v_env.invoke(L"line"_k, {list({list({v_x, v_b0}), list({v_x, v_b1})}), v_col, v_lw, v_a, V(false)});
                }
                return {};
            })});
            V v_e = (v_inE({v_env, V(0.8), V(0.1)}) * v_o);
            V v_ac = v_accentOf({v_sc});
            V sourceentry41 = list({v_bb[L"y0"_k], v_bb[L"y1"_k]});
            for(V entry41 : sourceentry41.each()){
                verifyBudget();
                V v_y = entry41;
                v_env.invoke(L"line"_k, {list({list({(v_bb[L"x0"_k] - v_gap), v_y}), list({((v_bb[L"x0"_k] - v_gap) - (((v_bb[L"x0"_k] - v_gap) - v_m) * v_e)), v_y})}), v_col, v_lw, v_a, V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_bb[L"x1"_k] + v_gap), v_y}), list({((v_bb[L"x1"_k] + v_gap) + ((((v_W - v_m) - v_bb[L"x1"_k]) - v_gap) * v_e)), v_y})}), v_col, v_lw, v_a, V(false)});
            }
            V v_fs = (v_FS({v_env}) * V(0.75));
            if(V((v_bb[L"y0"_k] - v_gap) > (v_m + (v_fs * V(2))))){
                v_label({v_env, (L""_v + string(v_pad2({root[L"glyphCount"_k]({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"text"_k]))})})) + L" / W"_v + string(round((v_bw({v_bb}) / v_u)))), (v_xs[V(0)] + (V(4) * v_u)), ((v_bb[L"y0"_k] - v_gap) - (v_fs * V(0.8))), record({{L"size"_k, v_fs}, {L"color"_k, v_ac}, {L"alpha"_k, v_e}})});
            }
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"tyTextRule"_v, record({
        {L"name"_k, L"文字罫"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"verticalStrip"_v},
        {L"w"_k, V(1)},
        {L"layer"_k, L"front"_v},
        {L"subtle"_k, V(true)},
        {L"draw"_k, formula([=](Arguments args42) mutable -> V {
            V v_env = args42[0];
            V v_bb0 = args42[1];
            V v_Pd = args42[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item43 = v_env;
            V v_W = item43[L"W"_k];
            V v_H = item43[L"H"_k];
            V v_sc = item43[L"sc"_k];
            V v_ctx = item43[L"ctx"_k];
            V v_cut = v_env[L"cut"_k];
            V v_u = v_U({v_env});
            V v_m = v_MG({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_fs = (v_FS({v_env}) * V(0.72));
            V v_font = (((v_Pd[L"v"_k] | V(0)) % V(2)) ? v_monoF({v_env}) : v_bodyF({v_env}));
            V v_unit = (string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : v_cut[L"text"_k];})(v_cut[L"lineText"_k]))).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}).invoke(L"trim"_k) + L"　／　"_v);
            V v_per = v_textW({v_unit, v_font, v_fs, V(0.18)});
            if(V(v_per < V(4))){
                return V{};
            }
            V v_rows = (V(v_Pd[L"n"_k] >= V(2)) ? list({(v_m * V(0.75)), (v_H - (v_m * V(0.75)))}) : list({(v_Pd[L"low"_k] ? (v_H - (v_m * V(0.75))) : (v_m * V(0.75)))}));
            v_rows.invoke(L"forEach"_k, {formula([&](Arguments args44) mutable -> V {
                V v_y = args44[0];
                V v_k = args44[1];
                if(v_hitBB({V(0), (v_y - v_fs), v_W, (v_y + v_fs), v_bb, (V(6) * v_u)})){
                    return V{};
                }
                V v_e = v_E[L"outExpo"_k]({v_clamp({((v_env[L"lt"_k] - (v_k * V(0.1))) / V(0.8))})});
                V v_dir = ((v_k % V(2)) ? V(1) : (-V(1)));
                V v_off = ((((((v_env[L"ltb"_k] * V(26)) * v_u) * v_dir) % v_per) + v_per) % v_per);
                V v_L = ((v_W - (v_m * V(1.2))) * v_e);
                V v_x0 = ((v_W - v_L) / V(2));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_x0, (v_y - v_fs), v_L, (v_fs * V(2))});
                v_ctx.invoke(L"clip"_k);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_unit.invoke(L"repeat"_k, {minimum({V(30), (V(std::ceil((((v_W * V(1.2)) / v_per)).number())) + V(2))})})}, {L"font"_k, v_font}, {L"size"_k, v_fs}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.18)}, {L"x"_k, ((v_x0 - v_per) + v_off)}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (V(0.8) * v_o)}, {L"ghost"_k, V(false)}})});
                v_ctx.invoke(L"restore"_k);
                V v_ry = (v_y + (((([&](V t)->V{return bool(t) ? t : v_Pd[L"low"_k];})(v_k) ? (-V(1)) : V(1)) * v_fs) * V(1.05)));
                v_env.invoke(L"line"_k, {list({list({v_x0, v_ry}), list({(v_x0 + v_L), v_ry})}), v_sc[L"sub"_k], maximum({V(1), (V(0.8) * v_u)}), (V(0.5) * v_o), V(false)});
                return {};
            })});
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"tyTypeScale"_v, record({
        {L"name"_k, L"級数見本"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v})},
        {L"ae"_k, L"indexNum"_v},
        {L"w"_k, V(0.8)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args45) mutable -> V {
            V v_env = args45[0];
            V v_bb0 = args45[1];
            V v_Pd = args45[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item46 = v_env;
            V v_sc = item46[L"sc"_k];
            V v_u = v_U({v_env});
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_ch = v_keyChar({v_env[L"cut"_k][L"text"_k]});
            if(V(!v_ch)){
                return V{};
            }
            V v_S0 = (minimum({v_env[L"W"_k], v_env[L"H"_k]}) * V(0.085));
            V v_ks = list({V(1), V(0.72), V(0.52), V(0.37), V(0.26)});
            V v_font = (((v_Pd[L"v"_k] | V(0)) % V(2)) ? ([&](V t)->V{return bool(t) ? t : L"mincho"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"serif"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"serif"_k])) : v_env[L"st"_k][L"fonts"_k][L"display"_k][V(0)]);
            V v_gapK = V(0.18);
            V v_w = V(0);
            v_ks.invoke(L"forEach"_k, {formula([&](Arguments args47) mutable -> V {
                V v_k = args47[0];
                (v_w += ((v_S0 * v_k) * (V(1) + v_gapK)));
                return {};
            })});
            V v_fs = (v_FS({v_env}) * V(0.7));
            V v_h = (v_S0 + (v_fs * V(2.2)));
            V v_sp = v_cornerSpot({v_env, v_bb, v_w, v_h, v_Pd});
            if(V(!v_sp[L"ok"_k])){
                return V{};
            }
            V v_yb = (v_sp[L"y"_k] + (v_S0 * V(0.95)));
            V v_x = v_sp[L"x"_k];
            v_ks.invoke(L"forEach"_k, {formula([&](Arguments args48) mutable -> V {
                V v_k = args48[0];
                V v_i = args48[1];
                V v_s = (v_S0 * v_k);
                V v_a = (v_E[L"outCubic"_k]({v_clamp({(((v_env[L"lt"_k] - V(0.1)) - (v_i * V(0.07))) / V(0.3))})}) * v_o);
                if(V(v_a > V(0))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_font}, {L"size"_k, v_s}, {L"x"_k, (v_x + (v_s / V(2)))}, {L"y"_k, (v_yb - (v_s * V(0.46)))}, {L"color"_k, (v_i ? v_sc[L"sub"_k] : v_sc[L"fg"_k])}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    v_label({v_env, string(round(((v_s / v_u) * V(0.75)))), (v_x + (v_s / V(2))), (v_yb + (v_fs * V(1.1))), record({{L"size"_k, v_fs}, {L"align"_k, L"center"_v}, {L"alpha"_k, (v_a * V(0.9))}, {L"track"_k, V(0.05)}})});
                }
                (v_x += (v_s * (V(1) + v_gapK)));
                return {};
            })});
            V v_e = (v_inE({v_env, V(0.6)}) * v_o);
            v_env.invoke(L"line"_k, {list({list({v_sp[L"x"_k], (v_yb + (v_fs * V(0.25)))}), list({(v_sp[L"x"_k] + ((v_x - v_sp[L"x"_k]) * v_e)), (v_yb + (v_fs * V(0.25)))})}), v_accentOf({v_sc}), maximum({V(1), v_u}), (V(0.8) * v_o), V(false)});
            return {};
        })}
    })});
    v_reg({L"decor"_v, L"tyBigPunct"_v, record({
        {L"name"_k, L"大きな約物"_v},
        {L"tags"_k, list({L"editorial"_v, L"emotional"_v, L"graphic"_v})},
        {L"ae"_k, L"bracketsJP"_v},
        {L"w"_k, V(0.9)},
        {L"layer"_k, L"front"_v},
        {L"draw"_k, formula([=](Arguments args49) mutable -> V {
            V v_env = args49[0];
            V v_bb0 = args49[1];
            V v_Pd = args49[2];
            if(V(v_env[L"pass"_k] != L"main"_v)){
                return V{};
            }
            V v_bb = v_getBB({v_env, v_bb0});
            V item50 = v_env;
            V v_W = item50[L"W"_k];
            V v_H = item50[L"H"_k];
            V v_sc = item50[L"sc"_k];
            V v_o = v_outE({v_env});
            if(([&](V t)->V{return bool(t) ? t : V(v_env[L"lt"_k] < V(0));})(V(v_o <= V(0.003)))){
                return V{};
            }
            V v_pairs = list({list({L"「"_v, L"」"_v}), list({L"『"_v, L"』"_v}), list({L"“"_v, L"”"_v})});
            V item51 = v_pairs[((v_Pd[L"v"_k] | V(0)) % V(3))];
            V v_a0 = item51[0u];
            V v_a1 = item51[1u];
            V v_quote = V(((v_Pd[L"v"_k] | V(0)) % V(3)) == V(2));
            V v_S = v_clamp({(v_bh({v_bb}) * (v_quote ? V(1.6) : V(2.1))), (minimum({v_W, v_H}) * V(0.22)), (minimum({v_W, v_H}) * V(0.55))});
            V v_gap = (v_S * V(0.04));
            V v_e = v_E[L"outCubic"_k]({v_clamp({(v_env[L"lt"_k] / V(0.7))})});
            V v_sl = (((V(1) - v_e) * v_S) * V(0.25));
            V v_font = ([&](V t)->V{return bool(t) ? t : L"mincho"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"serif"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"serif"_k]));
            V v_col = (v_Pd[L"accent"_k] ? root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], V(0.42)}) : root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.2)}));
            V v_xl;
            V v_yt;
            V v_xr;
            V v_yb;
            if(V(!v_quote)){
                (v_xl = ((v_bb[L"x0"_k] - v_gap) - (V(0.2) * v_S)));
                (v_yt = ((v_bb[L"y0"_k] - v_gap) + (V(0.4) * v_S)));
                (v_xr = ((v_bb[L"x1"_k] + v_gap) + (V(0.2) * v_S)));
                (v_yb = ((v_bb[L"y1"_k] + v_gap) - (V(0.4) * v_S)));
            }else{
                (v_xl = ((v_bb[L"x0"_k] - v_gap) - (V(0.22) * v_S)));
                (v_yt = (v_bb[L"y0"_k] + (V(0.42) * v_S)));
                (v_xr = ((v_bb[L"x1"_k] + v_gap) + (V(0.22) * v_S)));
                (v_yb = (v_bb[L"y1"_k] + (V(0.12) * v_S)));
            }
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_a0}, {L"font"_k, v_font}, {L"size"_k, v_S}, {L"x"_k, (v_xl - v_sl)}, {L"y"_k, (v_yt - v_sl)}, {L"color"_k, v_col}, {L"alpha"_k, (v_e * v_o)}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_a1}, {L"font"_k, v_font}, {L"size"_k, v_S}, {L"x"_k, (v_xr + v_sl)}, {L"y"_k, (v_yb + v_sl)}, {L"color"_k, v_col}, {L"alpha"_k, (v_e * v_o)}, {L"ghost"_k, V(false)}})});
            return {};
        })}
    })});
    V v_alive = formula([=](Arguments args52) mutable -> V {
        V v_it = args52[0];
        V v_amin = fallback(args52[1], V(0.9));
        return ([&](V t)->V{return bool(t) ? V(v_it[L"size"_k] > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(!V(!v_it[L"text"_k])) : t;})(([&](V t)->V{return bool(t) ? V(([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) >= v_amin) : t;})(V(v_it[L"fill"_k] != V(false)))));
    });
    V v_addPost = formula([=](Arguments args53) mutable -> V {
        V v_it = args53[0];
        V v_f = args53[1];
        V v_p = v_it[L"post"_k];
        (v_it.at(L"post"_k) = (v_p ? formula([=](Arguments args54) mutable -> V {
            V v_e = args54[0];
            V v_i = args54[1];
            V v_b = args54[2];
            v_p({v_e, v_i, v_b});
            v_f({v_e, v_i, v_b});
            return {};
        }) : v_f));
        return {};
    });
    V v_nonSp = formula([=](Arguments args55) mutable -> V {
        V v_it = args55[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_it[L"text"_k]))}).invoke(L"filter"_k, {formula([&](Arguments args56) mutable -> V {
            V v_c = args56[0];
            return V(!regex(L"\\s", L"").invoke(L"test"_k, {v_c}));
        })})[L"length"_k];
    });
    V v_lineSpans = formula([=](Arguments args57) mutable -> V {
        V v_it = args57[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_map = cache();
        V sourceentry58 = v_lay;
        for(V entry58 : sourceentry58.each()){
            verifyBudget();
            V v_g = entry58;
            if(v_isSp({v_g[L"ch"_k]})){
                continue;
            }
            if(v_it[L"charFn"_k]){
                V v_c = v_it.invoke(L"charFn"_k, {v_g[L"i"_k], v_g, v_lay[L"N"_k]});
                if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(v_c[L"a"_k] < V(0.05)) : t;})(V((v_c[L"a"_k]).present()));})(v_c[L"hide"_k]) : t;})(v_c)){
                    continue;
                }
            }
            V v_a0 = (v_it[L"vertical"_k] ? ((v_g[L"y"_k] - (v_g[L"h"_k] / V(2))) * v_sy) : ((v_g[L"x"_k] - (v_g[L"w"_k] / V(2))) * v_sx));
            V v_a1 = (v_it[L"vertical"_k] ? ((v_g[L"y"_k] + (v_g[L"h"_k] / V(2))) * v_sy) : ((v_g[L"x"_k] + (v_g[L"w"_k] / V(2))) * v_sx));
            V v_L = v_map.invoke(L"get"_k, {v_g[L"li"_k]});
            if(V(!v_L)){
                v_map.invoke(L"set"_k, {v_g[L"li"_k], record({{L"li"_k, v_g[L"li"_k]}, {L"a0"_k, v_a0}, {L"a1"_k, v_a1}, {L"c"_k, (v_it[L"vertical"_k] ? (v_g[L"x"_k] * v_sx) : (v_g[L"y"_k] * v_sy))}})});
            }else{
                (v_L.at(L"a0"_k) = minimum({v_L[L"a0"_k], v_a0}));
                (v_L.at(L"a1"_k) = maximum({v_L[L"a1"_k], v_a1}));
            }
        }
        return flatten({v_map.invoke(L"values"_k)});
    });
    V v_itemSpace = formula([=](Arguments args59) mutable -> V {
        V v_env = args59[0];
        V v_it = args59[1];
        V v_fn = args59[2];
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        if(v_it[L"clip"_k]){
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {v_it[L"clip"_k][V(0)], (-v_env[L"H"_k]), (v_it[L"clip"_k][V(1)] - v_it[L"clip"_k][V(0)]), (v_env[L"H"_k] * V(3))});
            v_ctx.invoke(L"clip"_k);
        }
        if(v_it[L"clipY"_k]){
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(-v_env[L"W"_k]), v_it[L"clipY"_k][V(0)], (v_env[L"W"_k] * V(3)), (v_it[L"clipY"_k][V(1)] - v_it[L"clipY"_k][V(0)])});
            v_ctx.invoke(L"clip"_k);
        }
        v_ctx.invoke(L"translate"_k, {v_it[L"x"_k], v_it[L"y"_k]});
        if(v_it[L"rot"_k]){
            v_ctx.invoke(L"rotate"_k, {(v_it[L"rot"_k] * v_DEG)});
        }
        if(v_it[L"skew"_k]){
            v_ctx.invoke(L"transform"_k, {V(1), V(0), V(std::tan(((v_it[L"skew"_k] * v_DEG)).number())), V(1), V(0), V(0)});
        }
        {OnExit cleanup60{[&](){
            v_ctx.invoke(L"restore"_k);
        }}; {
            v_fn({});
        }}
        return {};
    });
    v_reg({L"treat"_v, L"tyHollowKey"_v, record({
        {L"name"_k, L"一字抜き"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"ae"_k, L"spotChar"_v},
        {L"w"_k, V(0.9)},
        {L"safe"_k, V(true)},
        {L"plan"_k, formula([=](Arguments args61) mutable -> V {
            V v_rng = args61[0];
            return record({{L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}});
        })},
        {L"apply"_k, formula([=](Arguments args62) mutable -> V {
            V v_env = args62[0];
            V v_it = args62[1];
            V v_Pt = args62[2];
            if(V(!v_alive({v_it, V(0.5)}))){
                return V{};
            }
            V v_lay = root[L"layoutText"_k]({v_it});
            V v_plain = v_lay.invoke(L"filter"_k, {formula([&](Arguments args63) mutable -> V {
                V v_g = args63[0];
                return V(!v_isSp({v_g[L"ch"_k]}));
            })});
            if(V(!v_plain[L"length"_k])){
                return V{};
            }
            V v_ki = (-V(1));
            if(V(v_plain[L"length"_k] == V(1))){
                V v_kc = v_keyChar({v_env[L"cut"_k][L"text"_k]});
                if(V(v_plain[V(0)][L"ch"_k] != v_kc)){
                    return V{};
                }
                if(V(!v_Pt[L"rev"_k])){
                    v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments ) mutable -> V {
                        return record({{L"outline"_k, V(true)}});
                    })});
                }
                return V{};
            }
            V v_kc = v_keyChar({v_it[L"text"_k]});
            V v_g = v_plain.invoke(L"find"_k, {formula([&](Arguments args65) mutable -> V {
                V v_q = args65[0];
                return V(v_q[L"ch"_k] == v_kc);
            })});
            (v_ki = (v_g ? v_g[L"i"_k] : v_plain[V(0)][L"i"_k]));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args66) mutable -> V {
                V v_i = args66[0];
                return (V(V(v_i == v_ki) != V(!V(!v_Pt[L"rev"_k]))) ? record({{L"outline"_k, V(true)}}) : V(nullptr));
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"tyHeadRules"_v, record({
        {L"name"_k, L"天地罫"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"underline"_v},
        {L"w"_k, V(0.8)},
        {L"plan"_k, formula([=](Arguments args67) mutable -> V {
            V v_rng = args67[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(0.06), V(0.09)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"apply"_k, formula([=](Arguments args68) mutable -> V {
            V v_env = args68[0];
            V v_it = args68[1];
            V v_Pt = args68[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_nonSp({v_it}) < V(2));})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = (v_Pt[L"acc"_k] ? v_accentOf({v_sc}) : ([&](V t)->V{return bool(t) ? t : v_sc[L"fg"_k];})(v_it[L"color"_k]));
            v_addPost({v_it, formula([=](Arguments args69) mutable -> V {
                V v_e = args69[0];
                V v_i = args69[1];
                return v_itemSpace({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_s = v_i[L"size"_k];
                    V v_a = ([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]);
                    V v_o = v_E[L"inCubic"_k]({v_e[L"pOut"_k]});
                    V v_V = V(!V(!v_i[L"vertical"_k]));
                    V v_cross = (v_s * (v_V ? ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]) : ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k])));
                    v_lineSpans({v_i}).invoke(L"forEach"_k, {formula([&](Arguments args71) mutable -> V {
                        V v_L = args71[0];
                        V v_k = args71[1];
                        V v_q = v_E[L"outExpo"_k]({v_clamp({((((v_e[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_i[L"delay"_k])) - V(0.05)) - (v_k * V(0.08))) / V(0.5))})});
                        if(([&](V t)->V{return bool(t) ? t : V(v_o >= V(1));})(V(v_q <= V(0)))){
                            return V{};
                        }
                        V v_pad = (v_s * V(0.12));
                        V v_a0 = (v_L[L"a0"_k] - v_pad);
                        V v_a1 = (v_L[L"a1"_k] + v_pad);
                        V v_len = (v_a1 - v_a0);
                        V v_p0 = (v_a0 + (v_len * v_o));
                        V v_p1 = (v_a0 + (v_len * v_q));
                        if(V((v_p1 - v_p0) < V(1))){
                            return V{};
                        }
                        V v_thick = maximum({V(3), (v_s * v_Pt[L"k"_k])});
                        V v_thin = maximum({V(1), (v_s * V(0.018))});
                        V v_top = (v_L[L"c"_k] + (((v_V ? V(1) : (-V(1))) * v_cross) * V(0.66)));
                        V v_bot = (v_L[L"c"_k] + (((v_V ? (-V(1)) : V(1)) * v_cross) * V(0.66)));
                        V v_pt = formula([=](Arguments args72) mutable -> V {
                            V v_u = args72[0];
                            V v_d = args72[1];
                            return (v_V ? list({v_d, v_u}) : list({v_u, v_d}));
                        });
                        v_e.invoke(L"line"_k, {list({v_pt({v_p0, v_top}), v_pt({v_p1, v_top})}), v_col, v_thick, v_a, V(false)});
                        v_e.invoke(L"line"_k, {list({v_pt({(v_a1 - (v_p1 - v_a0)), v_bot}), v_pt({(v_a1 - (v_p0 - v_a0)), v_bot})}), v_col, v_thin, v_a, V(false)});
                        return {};
                    })});
                    return {};
                })});
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"tyHeadBig"_v, record({
        {L"name"_k, L"頭字強調"_v},
        {L"tags"_k, list({L"editorial"_v, L"pop"_v, L"emotional"_v})},
        {L"ae"_k, L"sizeWave"_v},
        {L"w"_k, V(0.9)},
        {L"plan"_k, formula([=](Arguments args73) mutable -> V {
            V v_rng = args73[0];
            return record({{L"k"_k, v_rng.invoke(L"range"_k, {V(1.35), V(1.6)})}, {L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"apply"_k, formula([=](Arguments args74) mutable -> V {
            V v_env = args74[0];
            V v_it = args74[1];
            V v_Pt = args74[2];
            if(([&](V t)->V{return bool(t) ? t : V(v_nonSp({v_it}) < V(2));})(V(!v_alive({v_it})))){
                return V{};
            }
            V v_lay = root[L"layoutText"_k]({v_it});
            V v_g0 = v_lay.invoke(L"find"_k, {formula([&](Arguments args75) mutable -> V {
                V v_g = args75[0];
                return ([&](V t)->V{return bool(t) ? V(!root[L"isPunct"_k]({v_g[L"ch"_k]})) : t;})(V(!v_isSp({v_g[L"ch"_k]})));
            })});
            if(V(!v_g0)){
                return V{};
            }
            V v_k = v_Pt[L"k"_k];
            V v_V = V(!V(!v_it[L"vertical"_k]));
            V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
            V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
            V v_ac = (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_env[L"sc"_k][L"accent"_k], v_env[L"sc"_k][L"bg"_k]}) >= V(1.8)) : t;})(v_Pt[L"acc"_k]) ? v_env[L"sc"_k][L"accent"_k] : V(nullptr));
            V v_extra = ((v_k - V(1)) * (v_V ? (v_g0[L"h"_k] * v_sy) : (v_g0[L"w"_k] * v_sx)));
            V v_center = ([&](V t)->V{return bool(t) ? V(v_it[L"align"_k] != L"right"_v) : t;})(V(v_it[L"align"_k] != L"left"_v));
            v_it[L"charFns"_k].invoke(L"push"_k, {formula([=](Arguments args76) mutable -> V {
                V v_i = args76[0];
                V v_g = args76[1];
                if(V(v_g[L"li"_k] != v_g0[L"li"_k])){
                    return V(nullptr);
                }
                V v_sh = (v_center ? ((-v_extra) / V(2)) : (V(v_it[L"align"_k] == L"right"_v) ? (-v_extra) : V(0)));
                if(V(v_i == v_g0[L"i"_k])){
                    V v_o = record({{L"s"_k, v_k}});
                    if(v_V){
                        (v_o.at(L"dy"_k) = (v_sh + (v_extra / V(2))));
                        (v_o.at(L"dx"_k) = V(0));
                    }else{
                        (v_o.at(L"dx"_k) = (v_sh + (v_extra / V(2))));
                        (v_o.at(L"dy"_k) = ((((-(v_k - V(1))) * v_g[L"h"_k]) * v_sy) * V(0.36)));
                    }
                    if(v_ac){
                        (v_o.at(L"color"_k) = v_ac);
                    }
                    return v_o;
                }
                if(V(v_g[L"ci"_k] < v_g0[L"ci"_k])){
                    return (v_V ? record({{L"dy"_k, v_sh}}) : record({{L"dx"_k, v_sh}}));
                }
                return (v_V ? record({{L"dy"_k, (v_sh + v_extra)}}) : record({{L"dx"_k, (v_sh + v_extra)}}));
            })});
            return {};
        })}
    })});
    v_reg({L"treat"_v, L"tyIndexSup"_v, record({
        {L"name"_k, L"字番号"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v})},
        {L"ae"_k, L"emphasisDots"_v},
        {L"w"_k, V(0.7)},
        {L"plan"_k, formula([=](Arguments args77) mutable -> V {
            V v_rng = args77[0];
            return record({{L"acc"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"apply"_k, formula([=](Arguments args78) mutable -> V {
            V v_env = args78[0];
            V v_it = args78[1];
            V v_Pt = args78[2];
            if(V(!v_alive({v_it}))){
                return V{};
            }
            V v_sc = v_env[L"sc"_k];
            V v_col = (v_Pt[L"acc"_k] ? v_accentOf({v_sc}) : v_sc[L"sub"_k]);
            V v_single = V(v_nonSp({v_it}) == V(1));
            V v_base = (v_single ? round(([&](V t)->V{return bool(t) ? t : V(0);})((+v_it[L"mi"_k]))) : V(0));
            v_addPost({v_it, formula([=](Arguments args79) mutable -> V {
                V v_e = args79[0];
                V v_i = args79[1];
                if(V(v_e[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_itemSpace({v_e, v_i, formula([=](Arguments ) mutable -> V {
                    V v_lay = root[L"layoutText"_k]({v_i});
                    V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sx"_k]);
                    V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_i[L"sy"_k]);
                    V v_a = ((([&](V t)->V{return t.present() ? t : V(1);})(v_i[L"alpha"_k]) * v_clamp({(((v_e[L"lt"_k] - ([&](V t)->V{return bool(t) ? t : V(0);})(v_i[L"delay"_k])) - V(0.15)) / V(0.3))})) * (V(1) - v_E[L"inCubic"_k]({v_e[L"pOut"_k]})));
                    if(V(v_a <= V(0.01))){
                        return V{};
                    }
                    V v_fs = maximum({V(10), (v_i[L"size"_k] * V(0.26))});
                    V v_mono = v_monoF({v_e});
                    V v_n = v_base;
                    V sourceentry81 = v_lay;
                    for(V entry81 : sourceentry81.each()){
                        verifyBudget();
                        V v_g = entry81;
                        if(v_isSp({v_g[L"ch"_k]})){
                            continue;
                        }
                        (v_n++);
                        if(V(v_n > V(40))){
                            break;
                        }
                        V v_c = (v_i[L"charFn"_k] ? v_i.invoke(L"charFn"_k, {v_g[L"i"_k], v_g, v_lay[L"N"_k]}) : V(nullptr));
                        if(([&](V t)->V{return bool(t) ? v_c[L"hide"_k] : t;})(v_c)){
                            continue;
                        }
                        V v_s = (([&](V t)->V{return bool(t) ? V((v_c[L"s"_k]).present()) : t;})(v_c) ? v_c[L"s"_k] : V(1));
                        V v_x = ((v_g[L"x"_k] * v_sx) + (v_c ? ([&](V t)->V{return bool(t) ? t : V(0);})(v_c[L"dx"_k]) : V(0)));
                        V v_y = ((v_g[L"y"_k] * v_sy) + (v_c ? ([&](V t)->V{return bool(t) ? t : V(0);})(v_c[L"dy"_k]) : V(0)));
                        V v_ox = (v_i[L"vertical"_k] ? (((v_g[L"w"_k] * v_sx) * V(0.55)) * v_s) : (((v_g[L"w"_k] * v_sx) * V(0.52)) * v_s));
                        V v_oy = (v_i[L"vertical"_k] ? ((((-v_g[L"h"_k]) * v_sy) * V(0.3)) * v_s) : ((((-v_g[L"h"_k]) * v_sy) * V(0.42)) * v_s));
                        v_e.invoke(L"draw"_k, {record({{L"text"_k, string(v_n)}, {L"font"_k, v_mono}, {L"size"_k, v_fs}, {L"x"_k, (v_x + v_ox)}, {L"y"_k, (v_y + v_oy)}, {L"align"_k, L"left"_v}, {L"color"_k, v_col}, {L"alpha"_k, (v_a * (([&](V t)->V{return bool(t) ? V((v_c[L"a"_k]).present()) : t;})(v_c) ? v_c[L"a"_k] : V(1)))}, {L"ghost"_k, V(false)}})});
                    }
                    return {};
                })});
                return {};
            })});
            return {};
        })}
    })});
    V v_bell = formula([=](Arguments args82) mutable -> V {
        V v_k = args82[0];
        return V(std::sin(((V(3.141592653589793) * v_clamp({v_k}))).number()));
    });
    V v_part = formula([=](Arguments args83) mutable -> V {
        V v_ctx = args83[0];
        V v_C = args83[1];
        V v_x = args83[2];
        V v_y = args83[3];
        V v_w = args83[4];
        V v_h = args83[5];
        V v_x0 = maximum({V(0), V(std::floor((v_x).number()))});
        V v_y0 = maximum({V(0), V(std::floor((v_y).number()))});
        V v_x1 = minimum({v_C[L"width"_k], V(std::ceil(((v_x + v_w)).number()))});
        V v_y1 = minimum({v_C[L"height"_k], V(std::ceil(((v_y + v_h)).number()))});
        if(([&](V t)->V{return bool(t) ? t : V((v_y1 - v_y0) < V(1));})(V((v_x1 - v_x0) < V(1)))){
            return V{};
        }
        v_ctx.invoke(L"drawImage"_k, {v_C, v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0), v_x0, v_y0, (v_x1 - v_x0), (v_y1 - v_y0)});
        return {};
    });
    V v_tAcc = formula([=](Arguments args84) mutable -> V {
        V v_I = args84[0];
        V v_sc = v_I[L"sc"_k];
        V v_pb = ([&](V t)->V{return bool(t) ? t : v_sc;})(v_I[L"scPrev"_k])[L"bg"_k];
        V sourceentry85 = list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]});
        for(V entry85 : sourceentry85.each()){
            verifyBudget();
            V v_c = entry85;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_pb}) >= V(1.4)) : t;})(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.8)) : t;})(v_c))){
                return v_c;
            }
        }
        return v_sc[L"fg"_k];
    });
    V v_trReg = formula([=](Arguments args86) mutable -> V {
        V v_k = args86[0];
        V v_d = args86[1];
        return v_reg({L"trans"_v, v_k, assign({record(), v_d, record({
            {L"draw"_k, formula([=](Arguments args87) mutable -> V {
                V v_ctx = args87[0];
                V v_A = args87[1];
                V v_B = args87[2];
                V v_p = args87[3];
                V v_I = args87[4];
                v_ctx.invoke(L"save"_k);
                {OnExit cleanup88{[&](){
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
    v_trReg({L"tyRuleWipe"_v, record({
        {L"name"_k, L"罫線ワイプ"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"ae"_k, L"blinds"_v},
        {L"w"_k, V(0.9)},
        {L"dur"_k, V(0.45)},
        {L"plan"_k, formula([=](Arguments args89) mutable -> V {
            V v_rng = args89[0];
            return record({{L"n"_k, v_rng.invoke(L"int"_k, {V(7), V(12)})}, {L"rtl"_k, v_rng.invoke(L"chance"_k, {V(0.25)})}});
        })},
        {L"draw"_k, formula([=](Arguments args90) mutable -> V {
            V v_ctx = args90[0];
            V v_A = args90[1];
            V v_B = args90[2];
            V v_p = args90[3];
            V v_I = args90[4];
            V v_Pt = args90[5];
            V item91 = v_I;
            V v_cw = item91[L"cw"_k];
            V v_ch = item91[L"ch"_k];
            V v_n = ([&](V t)->V{return bool(t) ? t : V(9);})(v_Pt[L"n"_k]);
            V v_bh = (v_ch / v_n);
            V v_ac = v_tAcc({v_I});
            V v_lw = maximum({V(1), (minimum({v_cw, v_ch}) * V(0.0015))});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            V v_st = (V(0.5) / v_n);
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_q = v_E[L"inOutCubic"_k]({v_clamp({((v_p - (v_i * v_st)) / (V(1) - ((v_n - V(1)) * v_st)))})});
                V v_y0 = round((v_i * v_bh));
                V v_y1 = round(((v_i + V(1)) * v_bh));
                V v_x = (v_cw * v_q);
                if(V(v_q > V(0))){
                    if(v_Pt[L"rtl"_k]){
                        v_part({v_ctx, v_B, (v_cw - v_x), v_y0, v_x, (v_y1 - v_y0)});
                    }else{
                        v_part({v_ctx, v_B, V(0), v_y0, v_x, (v_y1 - v_y0)});
                    }
                }
                if(([&](V t)->V{return bool(t) ? V(v_q < V(1)) : t;})(V(v_q > V(0)))){
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                    (v_ctx.at(L"fillStyle"_k) = v_ac);
                    V v_cwid = maximum({V(3), (v_bh * V(0.14))});
                    V v_xc = (v_Pt[L"rtl"_k] ? ((v_cw - v_x) - v_cwid) : v_x);
                    v_ctx.invoke(L"fillRect"_k, {v_xc, (v_y0 + (v_bh * V(0.2))), v_cwid, (v_bh * V(0.6))});
                }
            }
            (v_ctx.at(L"globalAlpha"_k) = (V(0.6) * v_bell({v_p})));
            (v_ctx.at(L"fillStyle"_k) = v_ac);
            for(V v_i = V(1); V(v_i < v_n); (v_i++)){
                verifyBudget();
                v_ctx.invoke(L"fillRect"_k, {V(0), (round((v_i * v_bh)) - (v_lw / V(2))), v_cw, v_lw});
            }
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            return {};
        })}
    })});
    v_trReg({L"tyGridCells"_v, record({
        {L"name"_k, L"升目送り"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v})},
        {L"ae"_k, L"checker"_v},
        {L"w"_k, V(0.8)},
        {L"dur"_k, V(0.5)},
        {L"plan"_k, formula([=](Arguments args92) mutable -> V {
            V v_rng = args92[0];
            return record({{L"rows"_k, v_rng.invoke(L"int"_k, {V(4), V(6)})}, {L"tate"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"draw"_k, formula([=](Arguments args93) mutable -> V {
            V v_ctx = args93[0];
            V v_A = args93[1];
            V v_B = args93[2];
            V v_p = args93[3];
            V v_I = args93[4];
            V v_Pt = args93[5];
            V item94 = v_I;
            V v_cw = item94[L"cw"_k];
            V v_ch = item94[L"ch"_k];
            V v_rows = ([&](V t)->V{return bool(t) ? t : V(5);})(v_Pt[L"rows"_k]);
            V v_cell = (v_ch / v_rows);
            V v_cols = V(std::ceil(((v_cw / v_cell)).number()));
            V v_ox = ((v_cw - (v_cols * v_cell)) / V(2));
            V v_N = (v_rows * v_cols);
            V v_ac = v_tAcc({v_I});
            V v_lw = maximum({V(1), (minimum({v_cw, v_ch}) * V(0.0016))});
            v_ctx.invoke(L"drawImage"_k, {v_A, V(0), V(0)});
            V v_k = (v_E[L"inOutCubic"_k]({v_clamp({(v_p / V(0.92))})}) * v_N);
            for(V v_j = V(0); V(v_j < v_N); (v_j++)){
                verifyBudget();
                V v_c;
                V v_r;
                if(v_Pt[L"tate"_k]){
                    (v_c = ((v_cols - V(1)) - V(std::floor(((v_j / v_rows)).number()))));
                    (v_r = (v_j % v_rows));
                }else{
                    (v_r = V(std::floor(((v_j / v_cols)).number())));
                    (v_c = (v_j % v_cols));
                }
                V v_x = (v_ox + (v_c * v_cell));
                V v_y = (v_r * v_cell);
                if(V(v_j < V(std::floor((v_k).number())))){
                    v_part({v_ctx, v_B, v_x, v_y, (v_cell + V(1)), (v_cell + V(1))});
                }else{
                    if(V(v_j == V(std::floor((v_k).number())))){
                        V v_f = (v_k - v_j);
                        v_ctx.invoke(L"save"_k);
                        (v_ctx.at(L"globalAlpha"_k) = v_f);
                        v_part({v_ctx, v_B, v_x, v_y, (v_cell + V(1)), (v_cell + V(1))});
                        v_ctx.invoke(L"restore"_k);
                        (v_ctx.at(L"globalAlpha"_k) = V(1));
                        (v_ctx.at(L"strokeStyle"_k) = v_ac);
                        (v_ctx.at(L"lineWidth"_k) = (v_lw * V(3)));
                        v_ctx.invoke(L"strokeRect"_k, {(v_x + (v_lw * V(1.5))), (v_y + (v_lw * V(1.5))), (v_cell - (v_lw * V(3))), (v_cell - (v_lw * V(3)))});
                    }
                }
            }
            (v_ctx.at(L"globalAlpha"_k) = (V(0.5) * v_bell({v_p})));
            (v_ctx.at(L"fillStyle"_k) = v_ac);
            for(V v_c = V(0); V(v_c <= v_cols); (v_c++)){
                verifyBudget();
                v_ctx.invoke(L"fillRect"_k, {(round((v_ox + (v_c * v_cell))) - (v_lw / V(2))), V(0), v_lw, v_ch});
            }
            for(V v_r = V(1); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                v_ctx.invoke(L"fillRect"_k, {V(0), (round((v_r * v_cell)) - (v_lw / V(2))), v_cw, v_lw});
            }
            (v_ctx.at(L"globalAlpha"_k) = V(1));
            return {};
        })}
    })});
}
}
