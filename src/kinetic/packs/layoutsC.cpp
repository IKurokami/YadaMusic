// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 11p_layoutsC
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_layoutsC(V root){
    V v_segBounds=deferred();
    V v_split2=deferred();
    V v_splitK=deferred();
    V v_memo=deferred();
    V v_fitBlock=deferred();
    V v_fastRow=deferred();
    V v_bodyRows=deferred();
    V v_vbody=deferred();
    V v_greek=deferred();
    V v_halftone=deferred();
    V v_segsPartial=deferred();
    V v_penEllipse=deferred();
    V v_arcText=deferred();
    V v_leader=deferred();
    V v_leaderV=deferred();
    V v_stripes=deferred();
    V v_tombo=deferred();
    V v_ls0=deferred();
    V v_disc=deferred();
    V v_perfRect=deferred();
    V v_lantern=deferred();
    V v_shojiPanel=deferred();
    V v_warnTri=deferred();
    V v_E = root[L"E"_k];
    V v_P = L"layoutsC"_v;
    V v_reg = formula([=](Arguments args1) mutable -> V {
        V v_key = args1[0];
        V v_def = args1[1];
        return root[L"register"_k]({L"layout"_v, v_key, v_def, v_P});
    });
    V v_U = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        return minimum({v_env[L"W"_k], v_env[L"H"_k]});
    });
    V v_isPort = formula([=](Arguments args3) mutable -> V {
        V v_env = args3[0];
        return V(v_env[L"H"_k] > (v_env[L"W"_k] * V(1.08)));
    });
    V v_portOf = formula([=](Arguments args4) mutable -> V {
        V v_cut = args4[0];
        return V(v_cut[L"H"_k] > (v_cut[L"W"_k] * V(1.08)));
    });
    V v_strip = formula([=](Arguments args5) mutable -> V {
        V v_t = args5[0];
        return string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
    });
    V v_pad2 = formula([=](Arguments args6) mutable -> V {
        V v_n = args6[0];
        return string(v_n).invoke(L"padStart"_k, {V(2), L"0"_v});
    });
    V v_pad3 = formula([=](Arguments args7) mutable -> V {
        V v_n = args7[0];
        return string(v_n).invoke(L"padStart"_k, {V(3), L"0"_v});
    });
    V v_lineN = formula([=](Arguments args8) mutable -> V {
        V v_env = args8[0];
        return (maximum({V(0), (v_env[L"cut"_k][L"line"_k] | V(0))}) + V(1));
    });
    V v_lineNo = formula([=](Arguments args9) mutable -> V {
        V v_env = args9[0];
        return v_pad2({v_lineN({v_env})});
    });
    V v_bodyF = formula([=](Arguments args10) mutable -> V {
        V v_env = args10[0];
        return ([&](V t)->V{return bool(t) ? t : L"gothic_med"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"body"_k]));
    });
    V v_monoF = formula([=](Arguments args11) mutable -> V {
        V v_env = args11[0];
        return ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k]));
    });
    V v_serifF = formula([=](Arguments args12) mutable -> V {
        V v_env = args12[0];
        return ([&](V t)->V{return bool(t) ? t : L"mincho"_v;})(([&](V t)->V{return bool(t) ? v_env[L"st"_k][L"fonts"_k][L"serif"_k][V(0)] : t;})(v_env[L"st"_k][L"fonts"_k][L"serif"_k]));
    });
    V v_fontsOf = formula([=](Arguments args13) mutable -> V {
        V v_st = args13[0];
        V v_roles = args13[1];
        return root[L"fontsOf"_k]({v_st, v_roles});
    });
    V v_tin = formula([=](Arguments args14) mutable -> V {
        V v_env = args14[0];
        V v_d = fallback(args14[1], V(0));
        V v_len = fallback(args14[2], V(0.4));
        V v_ease = fallback(args14[3], v_E[L"outExpo"_k]);
        return v_ease({root[L"clamp"_k]({((v_env[L"lt"_k] - v_d) / maximum({V(0.01), v_len}))})});
    });
    V v_tout = formula([=](Arguments args15) mutable -> V {
        V v_env = args15[0];
        return (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
    });
    V v_meas = formula([=](Arguments args16) mutable -> V {
        V v_text = args16[0];
        V v_font = args16[1];
        V v_size = args16[2];
        V v_o = args16[3];
        return root[L"measure"_k]({assign({record({{L"text"_k, v_text}, {L"font"_k, v_font}, {L"size"_k, v_size}}), ([&](V t)->V{return bool(t) ? t : record();})(v_o)})});
    });
    V v_box = formula([=](Arguments args17) mutable -> V {
        V v_x0 = args17[0];
        V v_y0 = args17[1];
        V v_x1 = args17[2];
        V v_y1 = args17[3];
        return record({{L"x0"_k, v_x0}, {L"y0"_k, v_y0}, {L"x1"_k, v_x1}, {L"y1"_k, v_y1}, {L"cx"_k, ((v_x0 + v_x1) / V(2))}, {L"cy"_k, ((v_y0 + v_y1) / V(2))}, {L"boxes"_k, list({})}});
    });
    V v_smallSize = formula([=](Arguments args18) mutable -> V {
        V v_env = args18[0];
        return root[L"clamp"_k]({(v_U({v_env}) * V(0.024)), V(14), V(34)});
    });
    V v_hasLatin = formula([=](Arguments args19) mutable -> V {
        V v_t = args19[0];
        return regex(L"[A-Za-z]", L"").invoke(L"test"_k, {v_t});
    });
    V v_flat = formula([=](Arguments args20) mutable -> V {
        V v_t = args20[0];
        return (v_hasLatin({v_t}) ? string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}) : v_strip({v_t}));
    });
    V v_vtext = formula([=](Arguments args21) mutable -> V {
        V v_t = args21[0];
        return (v_hasLatin({v_t}) ? v_flat({v_t}) : v_strip({v_t}));
    });
    V v_romaOfText = formula([=](Arguments args22) mutable -> V {
        V v_t = args22[0];
        if(([&](V t)->V{return bool(t) ? t : V(!v_t);})(v_hasLatin({v_t}))){
            return V(nullptr);
        }
        V v_r = root[L"romaji"_k]({v_strip({v_t})});
        return (v_r ? v_r.invoke(L"toUpperCase"_k) : V(nullptr));
    });
    V v_romajiOf = formula([=](Arguments args23) mutable -> V {
        V v_env = args23[0];
        return v_romaOfText({v_env[L"cut"_k][L"text"_k]});
    });
    V v_altCopy = formula([=](Arguments args24) mutable -> V {
        V v_env = args24[0];
        V v_c = v_env[L"cut"_k];
        if(([&](V t)->V{return bool(t) ? V(v_strip({v_c[L"lineText"_k]}) != v_strip({v_c[L"text"_k]})) : t;})(v_c[L"lineText"_k])){
            return v_flat({v_c[L"lineText"_k]});
        }
        return ([&](V t)->V{return bool(t) ? t : (L"No."_v + v_lineNo({v_env}));})(([&](V t)->V{return bool(t) ? t : v_romajiOf({v_env});})(v_c[L"note"_k]));
    });
    V v_deckCopy = formula([=](Arguments args25) mutable -> V {
        V v_env = args25[0];
        V v_c = v_env[L"cut"_k];
        if(([&](V t)->V{return bool(t) ? V(v_strip({v_c[L"lineText"_k]}) != v_strip({v_c[L"text"_k]})) : t;})(v_c[L"lineText"_k])){
            return v_flat({v_c[L"lineText"_k]});
        }
        return ([&](V t)->V{return bool(t) ? t : V(nullptr);})(([&](V t)->V{return bool(t) ? t : v_romajiOf({v_env});})(v_c[L"note"_k]));
    });
    V v_metaLine = formula([=](Arguments args26) mutable -> V {
        V v_env = args26[0];
        return ((((((L"No."_v + v_lineNo({v_env})) + L"  ／  "_v) + root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})) + L"  ／  "_v) + root[L"glyphCount"_k]({v_env[L"cut"_k][L"text"_k]})) + (v_hasLatin({v_env[L"cut"_k][L"text"_k]}) ? L" CHARS"_v : L"字"_v));
    });
    V v_isBad = formula([=](Arguments args27) mutable -> V {
        V v_c = args27[0];
        return ([&](V t)->V{return bool(t) ? t : V(v_c == L" "_v);})(([&](V t)->V{return bool(t) ? t : V(v_c == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : root[L"isPunct"_k]({v_c});})(root[L"isSmallKana"_k]({v_c}))));
    });
    V v_KNUM = L"〇一二三四五六七八九"_v;
    V v_kanjiNum = formula([=](Arguments args28) mutable -> V {
        V v_n = args28[0];
        (v_n = maximum({V(0), (v_n | V(0))}));
        if(V(v_n < V(10))){
            return v_KNUM[v_n];
        }
        if(V(v_n < V(20))){
            return (L"十"_v + ((v_n % V(10)) ? v_KNUM[(v_n % V(10))] : L""_v));
        }
        if(V(v_n < V(100))){
            return ((v_KNUM[V(std::floor(((v_n / V(10))).number()))] + L"十"_v) + ((v_n % V(10)) ? v_KNUM[(v_n % V(10))] : L""_v));
        }
        return string(v_n);
    });
    V v_ltU = formula([=](Arguments args29) mutable -> V {
        V v_env = args29[0];
        return v_env[L"ltb"_k];
    });
    V v_pOutU = formula([=](Arguments args30) mutable -> V {
        V v_env = args30[0];
        V v_c = v_env[L"cut"_k];
        return (V(v_c[L"outDur"_k] > V(0)) ? root[L"clamp"_k]({((v_env[L"ltb"_k] - (v_c[L"dur"_k] - v_c[L"outDur"_k])) / v_c[L"outDur"_k])}) : V(0));
    });
    V v_gIn = formula([=](Arguments args31) mutable -> V {
        V v_env = args31[0];
        return ([&](V t)->V{return bool(t) ? V(v_env[L"pOut"_k] <= V(0)) : t;})(V(v_env[L"lt"_k] < V(0.6)));
    });
    V v_plateHold = formula([=](Arguments args32) mutable -> V {
        V v_env = args32[0];
        return V(!list({L"still"_v, L"jitter"_v, L"breathe"_v, L"glitchtick"_v}).invoke(L"includes"_k, {v_env[L"cut"_k][L"hold"_k]}));
    });
    V v_miAt = formula([=](Arguments args33) mutable -> V {
        V v_env = args33[0];
        V v_t = args33[1];
        return (maximum({V(0), v_t}) / maximum({V(0.005), ([&](V t)->V{return bool(t) ? t : V(0.04);})(v_env[L"cut"_k][L"stagger"_k])}));
    });
    V v_PAL = formula([=](Arguments args34) mutable -> V {
        V v_sc = args34[0];
        return list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"sub"_k], v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"dim"_k]}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
    });
    V v_lightest = formula([=](Arguments args35) mutable -> V {
        V v_sc = args35[0];
        return v_PAL({v_sc}).invoke(L"reduce"_k, {formula([&](Arguments args36) mutable -> V {
            V v_a = args36[0];
            V v_c = args36[1];
            return (V(root[L"lum"_k]({v_c}) > root[L"lum"_k]({v_a})) ? v_c : v_a);
        })});
    });
    V v_darkest = formula([=](Arguments args37) mutable -> V {
        V v_sc = args37[0];
        return v_PAL({v_sc}).invoke(L"reduce"_k, {formula([&](Arguments args38) mutable -> V {
            V v_a = args38[0];
            V v_c = args38[1];
            return (V(root[L"lum"_k]({v_c}) < root[L"lum"_k]({v_a})) ? v_c : v_a);
        })});
    });
    V v__onc = cache();
    V v_onCol = formula([=](Arguments args39) mutable -> V {
        V v_sc = args39[0];
        V v_fill = args39[1];
        V v_key = (((((v_fill + v_sc[L"bg"_k]) + v_sc[L"fg"_k]) + v_sc[L"ink"_k]) + v_sc[L"accent"_k]) + v_sc[L"sub"_k]);
        V v_v = v__onc.invoke(L"get"_k, {v_key});
        if(v_v){
            return v_v;
        }
        V v_best = V(nullptr);
        V v_bv = V(0);
        V sourceentry40 = list({v_sc[L"bg"_k], v_sc[L"fg"_k], v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"sub"_k]});
        for(V entry40 : sourceentry40.each()){
            verifyBudget();
            V v_c = entry40;
            if(([&](V t)->V{return bool(t) ? t : V(v_c == v_fill);})(V(!v_c))){
                continue;
            }
            V v_k = root[L"contrast"_k]({v_c, v_fill});
            if(V(v_k > v_bv)){
                (v_bv = v_k);
                (v_best = v_c);
            }
        }
        (v_v = (V(v_bv >= V(2.4)) ? v_best : (V(root[L"lum"_k]({v_fill}) > V(0.5)) ? L"#111111"_v : L"#FFFFFF"_v)));
        if(V(v__onc[L"size"_k] > V(300))){
            v__onc.invoke(L"clear"_k);
        }
        v__onc.invoke(L"set"_k, {v_key, v_v});
        return v_v;
    });
    V v_plateCol = formula([=](Arguments args41) mutable -> V {
        V v_sc = args41[0];
        V v_pref = args41[1];
        V v_against = args41[2];
        V v_min = fallback(args41[3], V(1.6));
        V v_bgc = ([&](V t)->V{return bool(t) ? t : v_sc[L"bg"_k];})(v_against);
        V sourceentry42 = v_pref;
        for(V entry42 : sourceentry42.each()){
            verifyBudget();
            V v_c = entry42;
            if(([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_bgc}) >= v_min) : t;})(v_c)){
                return v_c;
            }
        }
        return (V(root[L"contrast"_k]({v_sc[L"fg"_k], v_bgc}) >= root[L"contrast"_k]({v_sc[L"bg"_k], v_bgc})) ? v_sc[L"fg"_k] : v_sc[L"bg"_k]);
    });
    V v_card = formula([=](Arguments args43) mutable -> V {
        V v_sc = args43[0];
        V v_fill = v_lightest({v_sc});
        V v_edge = V(root[L"contrast"_k]({v_fill, v_sc[L"bg"_k]}) < V(1.4));
        V v_text = v_onCol({v_sc, v_fill});
        V v_acc = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k]}), v_fill, V(2)});
        V v_faint = root[L"mix"_k]({v_fill, v_text, V(0.22)});
        return record({{L"fill"_k, v_fill}, {L"edge"_k, v_edge}, {L"text"_k, v_text}, {L"acc"_k, v_acc}, {L"faint"_k, v_faint}, {L"line"_k, root[L"mix"_k]({v_fill, v_text, V(0.35)})}});
    });
    V v_shadowR = formula([=](Arguments args44) mutable -> V {
        V v_env = args44[0];
        V v_x = args44[1];
        V v_y = args44[2];
        V v_w = args44[3];
        V v_h = args44[4];
        V v_r = args44[5];
        V v_a = fallback(args44[6], V(1));
        V v_d = args44[7];
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v))){
            return V{};
        }
        V v_k = (V((v_d).present()) ? v_d : (v_U({v_env}) * V(0.012)));
        v_env.invoke(L"rrect"_k, {(v_x + (v_k * V(0.6))), (v_y + v_k), v_w, v_h, v_r, root[L"rgba"_k]({v_darkest({v_env[L"sc"_k]}), (V(root[L"lum"_k]({v_env[L"sc"_k][L"bg"_k]}) > V(0.5)) ? V(0.22) : V(0.5))}), v_a, V(false)});
        return {};
    });
    V v_paper = formula([=](Arguments args45) mutable -> V {
        V v_env = args45[0];
        V v_x = args45[1];
        V v_y = args45[2];
        V v_w = args45[3];
        V v_h = args45[4];
        V v_r = args45[5];
        V v_fill = args45[6];
        V v_a = fallback(args45[7], V(1));
        V v_edge = fallback(args45[8], V(false));
        V v_ghost = fallback(args45[9], V(false));
        if(([&](V t)->V{return bool(t) ? t : V(v_h <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_w <= V(0));})(V(v_a <= V(0.01))))){
            return V{};
        }
        v_shadowR({v_env, v_x, v_y, v_w, v_h, v_r, v_a});
        v_env.invoke(L"rrect"_k, {v_x, v_y, v_w, v_h, v_r, v_fill, v_a, v_ghost, (v_edge ? root[L"mix"_k]({v_env[L"sc"_k][L"fg"_k], v_fill, V(0.35)}) : V(nullptr)), maximum({V(1), (v_U({v_env}) * V(0.0016))})});
        return {};
    });
    bindFormula(v_segBounds, [=](Arguments args46) mutable -> V {
        V v_t = args46[0];
        V v_out = collection(V{});
        V v_i = V(0);
        try{
            V sourceentry47 = (root[L"segments"_k] ? root[L"segments"_k]({v_t}) : list({v_t}));
            for(V entry47 : sourceentry47.each()){
                verifyBudget();
                V v_sg = entry47;
                (v_i += flatten({v_sg})[L"length"_k]);
                v_out.invoke(L"add"_k, {v_i});
            }
        }catch(const std::exception&){
        }
        return v_out;
    });
    bindFormula(v_split2, [=](Arguments args48) mutable -> V {
        V v_word = args48[0];
        V v_force = args48[1];
        V v_chars = flatten({v_word});
        V v_n = v_chars[L"length"_k];
        V v_sb = v_segBounds({v_word});
        V v_best = maximum({V(1), V(std::floor(((v_n / V(2))).number()))});
        V v_bs = (-V(1000000000));
        for(V v_c = V(1); V(v_c < v_n); (v_c++)){
            verifyBudget();
            V v_a = v_chars[(v_c - V(1))];
            V v_b = v_chars[v_c];
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(!root[L"isKanji"_k]({v_b})) : t;})(V(v_c == (v_n - V(1))));})(([&](V t)->V{return bool(t) ? V(!root[L"isKanji"_k]({v_a})) : t;})(V(v_c == V(1)))) : t;})(V(!v_force))){
                continue;
            }
            V v_s = ((-V(std::abs(((v_c - (v_n / V(2)))).number()))) * V(0.9));
            if(([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(!([&](V t)->V{return bool(t) ? root[L"isOpenPunct"_k]({v_a}) : t;})(root[L"isOpenPunct"_k])) : t;})(([&](V t)->V{return bool(t) ? V(v_a != L"ー"_v) : t;})(root[L"isPunct"_k]({v_a})));})(([&](V t)->V{return bool(t) ? t : V(v_a == L"　"_v);})(V(v_a == L" "_v)))){
                (v_s += V(5));
            }
            if(([&](V t)->V{return bool(t) ? V(!v_isBad({v_b})) : t;})(([&](V t)->V{return bool(t) ? V(!root[L"isHira"_k]({v_b})) : t;})(root[L"isHira"_k]({v_a})))){
                (v_s += V(3));
            }
            if(v_sb.invoke(L"has"_k, {v_c})){
                (v_s += V(2));
            }
            if(v_isBad({v_b})){
                (v_s -= V(6));
            }
            if(([&](V t)->V{return bool(t) ? root[L"isKanji"_k]({v_b}) : t;})(root[L"isKanji"_k]({v_a}))){
                (v_s -= V(2));
            }
            if(([&](V t)->V{return bool(t) ? root[L"isHira"_k]({v_b}) : t;})(root[L"isKanji"_k]({v_a}))){
                (v_s -= (v_sb.invoke(L"has"_k, {v_c}) ? V(0.5) : V(2.5)));
            }
            if(([&](V t)->V{return bool(t) ? V(!v_sb.invoke(L"has"_k, {v_c})) : t;})(([&](V t)->V{return bool(t) ? root[L"isHira"_k]({v_b}) : t;})(root[L"isHira"_k]({v_a})))){
                (v_s -= V(2.5));
            }
            if(V(v_s > v_bs)){
                (v_bs = v_s);
                (v_best = v_c);
            }
        }
        if(([&](V t)->V{return bool(t) ? V(!v_hasLatin({v_word})) : t;})(([&](V t)->V{return bool(t) ? V(v_bs < (-V(1.5))) : t;})(V(!v_force)))){
            return list({v_word});
        }
        return list({v_chars.invoke(L"slice"_k, {V(0), v_best}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k), v_chars.invoke(L"slice"_k, {v_best}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k)}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
    });
    bindFormula(v_splitK, [=](Arguments args49) mutable -> V {
        V v_text = args49[0];
        V v_k = args49[1];
        V v_force = args49[2];
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        if(V(!v_t)){
            return list({L""_v});
        }
        V v_latin = v_hasLatin({v_t});
        V v_words = (v_latin ? v_t.invoke(L"split"_k, {regex(L"\\s+", L"")}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}) : (root[L"chunkText"_k] ? root[L"chunkText"_k]({v_t}) : list({v_t})).invoke(L"map"_k, {formula([&](Arguments args50) mutable -> V {
            V v_w = args50[0];
            return v_w.invoke(L"trim"_k);
        })}).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}));
        if(V(!v_words[L"length"_k])){
            (v_words = list({v_t}));
        }
        (v_k = maximum({V(1), minimum({v_k, root[L"glyphCount"_k]({v_t})})}));
        V v_hard = collection(V{});
        for(V v_guard = V(0); ([&](V t)->V{return bool(t) ? V(v_guard < V(16)) : t;})(V(v_words[L"length"_k] < v_k)); (v_guard++)){
            verifyBudget();
            V v_bi = (-V(1));
            V v_bl = V(1);
            v_words.invoke(L"forEach"_k, {formula([&](Arguments args51) mutable -> V {
                V v_w = args51[0];
                V v_i = args51[1];
                V v_l = root[L"glyphCount"_k]({v_w});
                if(([&](V t)->V{return bool(t) ? V(!v_hard.invoke(L"has"_k, {v_w})) : t;})(V(v_l > v_bl))){
                    (v_bl = v_l);
                    (v_bi = v_i);
                }
                return {};
            })});
            if(V(v_bi < V(0))){
                break;
            }
            V v_parts = (v_latin ? list({v_words[v_bi]}) : v_split2({v_words[v_bi]}));
            if(([&](V t)->V{return bool(t) ? V(!v_latin) : t;})(([&](V t)->V{return bool(t) ? V(v_words[L"length"_k] < v_force) : t;})(([&](V t)->V{return bool(t) ? v_force : t;})(V(v_parts[L"length"_k] < V(2)))))){
                (v_parts = v_split2({v_words[v_bi], V(true)}));
            }
            if(V(v_parts[L"length"_k] < V(2))){
                v_hard.invoke(L"add"_k, {v_words[v_bi]});
                continue;
            }
            v_words.call(L"splice"_k, flatten({list({v_bi}), list({V(1)}), v_parts}).items());
        }
        if(V(v_k <= V(1))){
            return list({v_words.invoke(L"join"_k, {(v_latin ? L" "_v : L""_v)})});
        }
        if(V(v_words[L"length"_k] <= v_k)){
            return v_words;
        }
        V v_part = formula([=](Arguments args52) mutable -> V {
            V v_ws = args52[0];
            V v_lens = v_ws.invoke(L"map"_k, {formula([&](Arguments args53) mutable -> V {
                V v_w = args53[0];
                return (root[L"glyphCount"_k]({v_w}) + V(0.5));
            })});
            V v_pre = list({V(0)});
            v_lens.invoke(L"forEach"_k, {formula([&](Arguments args54) mutable -> V {
                V v_l = args54[0];
                return v_pre.invoke(L"push"_k, {(v_pre[(v_pre[L"length"_k] - V(1))] + v_l)});
            })});
            V v_n = v_ws[L"length"_k];
            V v_tgt = (v_pre[v_n] / v_k);
            auto* state_v_best_1 = pool->make(V{});
            (*state_v_best_1) = V(nullptr);
            auto* state_v_bestS_2 = pool->make(V{});
            (*state_v_bestS_2) = V(INFINITY);
            auto* state_v_guard_3 = pool->make(V{});
            (*state_v_guard_3) = V(0);
            auto* state_v_rec_4 = pool->make(V{});
            (*state_v_rec_4) = formula([=](Arguments args55) mutable -> V {
                V v_start = args55[0];
                V v_g = args55[1];
                V v_cuts = args55[2];
                if(V((++(*state_v_guard_3)) > V(5000))){
                    return V{};
                }
                if(V(v_g == (v_k - V(1)))){
                    V v_s = V(0);
                    V v_prev = V(0);
                    V sourceentry56 = flatten({v_cuts, list({v_n})});
                    for(V entry56 : sourceentry56.each()){
                        verifyBudget();
                        V v_c = entry56;
                        V v_d = ((v_pre[v_c] - v_pre[v_prev]) - v_tgt);
                        (v_s += (v_d * v_d));
                        (v_prev = v_c);
                    }
                    if(V(v_s < (*state_v_bestS_2))){
                        ((*state_v_bestS_2) = v_s);
                        ((*state_v_best_1) = flatten({v_cuts, list({v_n})}));
                    }
                    return V{};
                }
                for(V v_c = (v_start + V(1)); V(v_c <= (v_n - ((v_k - V(1)) - v_g))); (v_c++)){
                    verifyBudget();
                    (*state_v_rec_4)({v_c, (v_g + V(1)), flatten({v_cuts, list({v_c})})});
                }
                return {};
            });
            (*state_v_rec_4)({V(0), V(0), list({})});
            if(V(!(*state_v_best_1))){
                return v_ws.invoke(L"map"_k, {formula([&](Arguments args57) mutable -> V {
                    V v_w = args57[0];
                    return list({v_w});
                })});
            }
            V v_out = list({});
            V v_prev = V(0);
            V sourceentry58 = (*state_v_best_1);
            for(V entry58 : sourceentry58.each()){
                verifyBudget();
                V v_c = entry58;
                v_out.invoke(L"push"_k, {v_ws.invoke(L"slice"_k, {v_prev, v_c})});
                (v_prev = v_c);
            }
            return v_out;
        });
        V v_groups = v_part({v_words});
        for(V v_it = V(0); V(v_it < V(3)); (v_it++)){
            verifyBudget();
            V v_gl = v_groups.invoke(L"map"_k, {formula([&](Arguments args59) mutable -> V {
                V v_g = args59[0];
                return v_g.invoke(L"reduce"_k, {formula([&](Arguments args60) mutable -> V {
                    V v_a = args60[0];
                    V v_w = args60[1];
                    return (v_a + root[L"glyphCount"_k]({v_w}));
                }), V(0)});
            })});
            V v_mx = maximum(flatten({v_gl}).items());
            V v_mn = minimum(flatten({v_gl}).items());
            if(V(v_mx <= ((v_mn * V(1.7)) + V(1)))){
                break;
            }
            V v_g = v_groups[v_gl.invoke(L"indexOf"_k, {v_mx})];
            V v_bw = V(nullptr);
            v_g.invoke(L"forEach"_k, {formula([&](Arguments args61) mutable -> V {
                V v_w = args61[0];
                if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(root[L"glyphCount"_k]({v_w}) > root[L"glyphCount"_k]({v_bw}));})(V(!v_bw)) : t;})(([&](V t)->V{return bool(t) ? V(root[L"glyphCount"_k]({v_w}) >= V(3)) : t;})(V(!v_hard.invoke(L"has"_k, {v_w}))))){
                    (v_bw = v_w);
                }
                return {};
            })});
            if(V(!v_bw)){
                break;
            }
            V v_parts = (v_latin ? list({v_bw}) : v_split2({v_bw}));
            if(V(v_parts[L"length"_k] < V(2))){
                v_hard.invoke(L"add"_k, {v_bw});
                continue;
            }
            V v_wi = v_words.invoke(L"indexOf"_k, {v_bw});
            v_words.call(L"splice"_k, flatten({list({v_wi}), list({V(1)}), v_parts}).items());
            (v_groups = v_part({v_words}));
        }
        return v_groups.invoke(L"map"_k, {formula([&](Arguments args62) mutable -> V {
            V v_g = args62[0];
            return v_g.invoke(L"join"_k, {(v_latin ? L" "_v : L""_v)});
        })});
    });
    V v_charUnits = formula([=](Arguments args63) mutable -> V {
        V v_text = args63[0];
        V v_out = list({});
        V v_pending = L""_v;
        V sourceentry64 = v_strip({v_text});
        for(V entry64 : sourceentry64.each()){
            verifyBudget();
            V v_ch = entry64;
            if(([&](V t)->V{return bool(t) ? root[L"isOpenPunct"_k]({v_ch}) : t;})(root[L"isOpenPunct"_k])){
                (v_pending += v_ch);
                continue;
            }
            if(([&](V t)->V{return bool(t) ? v_isBad({v_ch}) : t;})(v_out[L"length"_k])){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_ch);
            }else{
                v_out.invoke(L"push"_k, {(v_pending + v_ch)});
                (v_pending = L""_v);
            }
        }
        if(v_pending){
            if(v_out[L"length"_k]){
                (v_out.at((v_out[L"length"_k] - V(1))) += v_pending);
            }else{
                v_out.invoke(L"push"_k, {v_pending});
            }
        }
        return v_out;
    });
    V v_brk = formula([=](Arguments args65) mutable -> V {
        V v_text = args65[0];
        V v_maxPer = args65[1];
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        V v_n = root[L"glyphCount"_k]({v_t});
        if(V(v_n <= v_maxPer)){
            return v_t;
        }
        return v_splitK({v_t, V(std::ceil(((v_n / v_maxPer)).number()))}).invoke(L"join"_k, {L"\n"_v});
    });
    V v_MEMO = cache();
    V v_SENT = L"\u0001layoutsC"_v;
    bindFormula(v_memo, [=](Arguments args66) mutable -> V {
        V v_key = args66[0];
        V v_fn = args66[1];
        V v_mm = ([&](V t)->V{return bool(t) ? root[L"metrics"_k][L"m"_k] : t;})(root[L"metrics"_k]);
        if(([&](V t)->V{return bool(t) ? V(!v_mm.invoke(L"has"_k, {v_SENT})) : t;})(v_mm)){
            v_MEMO.invoke(L"clear"_k);
            v_mm.invoke(L"set"_k, {v_SENT, V(1)});
        }
        V v_v = v_MEMO.invoke(L"get"_k, {v_key});
        if(V(v_v == V{})){
            (v_v = v_fn({}));
            if(V(v_MEMO[L"size"_k] > V(600))){
                v_MEMO.invoke(L"clear"_k);
            }
            v_MEMO.invoke(L"set"_k, {v_key, v_v});
        }
        return v_v;
    });
    bindFormula(v_fitBlock, [=](Arguments args67) mutable -> V {
        V v_text = args67[0];
        V v_font = args67[1];
        V v_aw = args67[2];
        V v_ah = args67[3];
        V v_o = fallback(args67[4], record());
        V v_maxLines = fallback(args67[5], V(4));
        V v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_text)).invoke(L"trim"_k);
        V v_key = list({L"fb"_v, v_t, v_font, (v_aw | V(0)), (v_ah | V(0)), ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"lead"_k]), ([&](V t)->V{return bool(t) ? t : V(0);})(v_o[L"track"_k]), (v_o[L"vertical"_k] ? V(1) : V(0)), ([&](V t)->V{return bool(t) ? t : V(1);})(v_o[L"sx"_k]), v_maxLines}).invoke(L"join"_k, {L"|"_v});
        return v_memo({v_key, formula([=](Arguments ) mutable -> V {
            V v_n = maximum({V(1), root[L"glyphCount"_k]({v_t})});
            V v_best = V(nullptr);
            V v_seen = collection(V{});
            for(V v_L = V(1); V(v_L <= minimum({v_maxLines, v_n})); (v_L++)){
                verifyBudget();
                V v_s = (V(v_L == V(1)) ? v_t : v_brk({v_t, V(std::ceil(((v_n / v_L)).number()))}));
                if(v_seen.invoke(L"has"_k, {v_s})){
                    continue;
                }
                v_seen.invoke(L"add"_k, {v_s});
                V v_lines = v_s.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
                if(V(v_lines > v_maxLines)){
                    continue;
                }
                V v_size = root[L"fitSize"_k]({v_s, v_font, v_aw, v_ah, v_o});
                V v_lone = ([&](V t)->V{return bool(t) ? v_s.invoke(L"split"_k, {L"\n"_v}).invoke(L"some"_k, {formula([&](Arguments args69) mutable -> V {
                    V v_l = args69[0];
                    return V(root[L"glyphCount"_k]({v_l}) < V(2));
                })}) : t;})(([&](V t)->V{return bool(t) ? V(v_n > V(2)) : t;})(V(v_lines > V(1))));
                V v_score = ((v_size * (V(1) - (V(0.06) * (v_lines - V(1))))) * (v_lone ? V(0.8) : V(1)));
                if(([&](V t)->V{return bool(t) ? t : V(v_score > v_best[L"score"_k]);})(V(!v_best))){
                    (v_best = record({{L"text"_k, v_s}, {L"size"_k, v_size}, {L"lines"_k, v_lines}, {L"score"_k, v_score}}));
                }
            }
            return ([&](V t)->V{return bool(t) ? t : record({{L"text"_k, v_t}, {L"size"_k, root[L"fitSize"_k]({v_t, v_font, v_aw, v_ah, v_o})}, {L"lines"_k, V(1)}, {L"score"_k, V(0)}});})(v_best);
        })});
    });
    V v_rowW = formula([=](Arguments args70) mutable -> V {
        V v_text = args70[0];
        V v_font = args70[1];
        V v_size = args70[2];
        V v_w = V(0);
        V sourceentry71 = v_text;
        for(V entry71 : sourceentry71.each()){
            verifyBudget();
            V v_ch = entry71;
            (v_w += (root[L"metrics"_k].invoke(L"adv"_k, {v_font, v_ch}) * v_size));
        }
        return v_w;
    });
    bindFormula(v_fastRow, [=](Arguments args72) mutable -> V {
        V v_env = args72[0];
        V v_text = args72[1];
        V v_font = args72[2];
        V v_size = args72[3];
        V v_x = args72[4];
        V v_y = args72[5];
        V v_sp = args72[6];
        V v_color = args72[7];
        V v_alpha = args72[8];
        V v_align = fallback(args72[9], L"left"_v);
        if(([&](V t)->V{return bool(t) ? t : root[L"hideDecoText"_k]({v_env, v_text});})(([&](V t)->V{return bool(t) ? t : V(!v_text);})(([&](V t)->V{return bool(t) ? t : V(v_alpha <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        if(V(!V(v_ctx.has(Key((L"letterSpacing"_v).text()))))){
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_text}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, v_align}, {L"track"_k, (v_sp / v_size)}, {L"color"_k, v_color}, {L"alpha"_k, v_alpha}, {L"ghost"_k, V(false)}})});
            return V{};
        }
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"font"_k) = root[L"fontCSS"_k]({v_font, v_size}));
        (v_ctx.at(L"letterSpacing"_k) = (v_sp.invoke(L"toFixed"_k, {V(2)}) + L"px"_v));
        (v_ctx.at(L"textAlign"_k) = v_align);
        (v_ctx.at(L"textBaseline"_k) = L"middle"_v);
        (v_ctx.at(L"fillStyle"_k) = v_color);
        (v_ctx.at(L"globalAlpha"_k) = v_alpha);
        v_ctx.invoke(L"fillText"_k, {v_text, v_x, v_y});
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_bodyRows, [=](Arguments args73) mutable -> V {
        V v_env = args73[0];
        V v_src = args73[1];
        V v_font = args73[2];
        V v_fs = args73[3];
        V v_x = args73[4];
        V v_y = args73[5];
        V v_w = args73[6];
        V v_rows = args73[7];
        V v_lh = args73[8];
        V v_color = args73[9];
        V v_alpha = args73[10];
        V v_seed = args73[11];
        V v_reveal = fallback(args73[12], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_w < (v_fs * V(2)));})(([&](V t)->V{return bool(t) ? t : V(v_rows <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_alpha <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v))))){
            return V{};
        }
        V v_chars = flatten({v_src});
        if(V(!v_chars[L"length"_k])){
            return V{};
        }
        V v_adv = ([&](V t)->V{return bool(t) ? t : V(1);})(root[L"metrics"_k].invoke(L"adv"_k, {v_font, L"あ"_v}));
        V v_cpr = maximum({V(2), V(std::floor(((v_w / ((v_fs * v_adv) * V(1.04)))).number()))});
        V v_off = ((v_seed | V(0)) % v_chars[L"length"_k]);
        for(V v_r = V(0); ([&](V t)->V{return bool(t) ? V(v_r < V(80)) : t;})(V(v_r < v_rows)); (v_r++)){
            verifyBudget();
            V v_vis = root[L"clamp"_k]({(((v_reveal * v_rows) * V(1.2)) - v_r)});
            if(V(v_vis <= V(0))){
                break;
            }
            V v_last = ([&](V t)->V{return bool(t) ? t : V(root[L"r"_k]({v_seed, v_r, V(5)}) < V(0.14));})(V(v_r == (v_rows - V(1))));
            V v_m = (v_last ? maximum({V(2), V(std::floor(((v_cpr * root[L"rr"_k]({V(0.3), V(0.8), v_seed, v_r, V(6)}))).number()))}) : v_cpr);
            V v_row = L""_v;
            for(V v_j = V(0); V(v_j < v_m); (v_j++)){
                verifyBudget();
                (v_row += v_chars[((v_off + v_j) % v_chars[L"length"_k])]);
            }
            (v_off += v_m);
            V v_sp = (v_last ? (v_fs * V(0.04)) : ((v_w - v_rowW({v_row, v_font, v_fs})) / maximum({V(1), (v_m - V(1))})));
            v_fastRow({v_env, v_row, v_font, v_fs, v_x, (v_y + (v_r * v_lh)), v_sp, v_color, (v_alpha * v_vis)});
        }
        return {};
    });
    bindFormula(v_vbody, [=](Arguments args74) mutable -> V {
        V v_env = args74[0];
        V v_src = args74[1];
        V v_font = args74[2];
        V v_fs = args74[3];
        V v_xR = args74[4];
        V v_y = args74[5];
        V v_h = args74[6];
        V v_cols = args74[7];
        V v_pitch = args74[8];
        V v_color = args74[9];
        V v_alpha = args74[10];
        V v_seed = args74[11];
        V v_reveal = fallback(args74[12], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_cols <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_alpha <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v)))){
            return V{};
        }
        V v_chars = flatten({v_strip({v_src})}).invoke(L"filter"_k, {formula([&](Arguments args75) mutable -> V {
            V v_c = args75[0];
            return V(!root[L"isLatin"_k]({v_c}));
        })});
        if(V(!v_chars[L"length"_k])){
            return V{};
        }
        V v_per = maximum({V(2), V(std::floor(((v_h / (v_fs * V(1.02)))).number()))});
        (v_cols = minimum({v_cols, maximum({V(1), V(std::floor(((V(260) / v_per)).number()))})}));
        V v_off = ((v_seed | V(0)) % v_chars[L"length"_k]);
        for(V v_c = V(0); V(v_c < v_cols); (v_c++)){
            verifyBudget();
            V v_vis = root[L"clamp"_k]({(((v_reveal * v_cols) * V(1.2)) - v_c)});
            if(V(v_vis <= V(0))){
                break;
            }
            V v_last = ([&](V t)->V{return bool(t) ? t : V(root[L"r"_k]({v_seed, v_c, V(5)}) < V(0.14));})(V(v_c == (v_cols - V(1))));
            V v_m = (v_last ? maximum({V(2), V(std::floor(((v_per * root[L"rr"_k]({V(0.3), V(0.8), v_seed, v_c, V(6)}))).number()))}) : v_per);
            V v_t = L""_v;
            for(V v_j = V(0); V(v_j < v_m); (v_j++)){
                verifyBudget();
                (v_t += v_chars[((v_off + v_j) % v_chars[L"length"_k])]);
            }
            (v_off += v_m);
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_t}, {L"font"_k, v_font}, {L"size"_k, v_fs}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_xR - ((v_c + V(0.5)) * v_pitch))}, {L"y"_k, ((v_y + (v_fs * V(0.5))) - (v_fs * V(0.5)))}, {L"color"_k, v_color}, {L"alpha"_k, (v_alpha * v_vis)}, {L"ghost"_k, V(false)}})});
        }
        return {};
    });
    bindFormula(v_greek, [=](Arguments args76) mutable -> V {
        V v_env = args76[0];
        V v_x = args76[1];
        V v_y = args76[2];
        V v_w = args76[3];
        V v_h = args76[4];
        V v_lh = args76[5];
        V v_col = args76[6];
        V v_a = args76[7];
        V v_seed = args76[8];
        V v_vertical = fallback(args76[9], V(false));
        V v_reveal = fallback(args76[10], V(1));
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        (v_ctx.at(L"strokeStyle"_k) = v_col);
        V v_g = (v_lh / V(1.45));
        (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_g * V(0.72))}));
        v_ctx.invoke(L"setLineDash"_k, {list({(v_g * V(0.78)), (v_g * V(0.24))})});
        V v_n = minimum({V(160), V(std::floor((((v_vertical ? v_w : v_h) / v_lh)).number()))});
        V v_span = (v_vertical ? v_h : v_w);
        v_ctx.invoke(L"beginPath"_k);
        for(V v_r = V(0); V(v_r < v_n); (v_r++)){
            verifyBudget();
            if(V(v_r >= ((v_n * v_reveal) * V(1.1)))){
                break;
            }
            V v_endP = V(root[L"r"_k]({v_seed, v_r, V(3)}) < V(0.12));
            V v_ind = (([&](V t)->V{return bool(t) ? t : V(root[L"r"_k]({v_seed, (v_r - V(1)), V(3)}) < V(0.12));})(V(v_r == V(0))) ? (v_g * V(1.02)) : V(0));
            V v_len = ((v_endP ? (v_span * root[L"rr"_k]({V(0.2), V(0.75), v_seed, v_r, V(4)})) : v_span) - v_ind);
            if(V(v_len <= v_g)){
                continue;
            }
            if(v_vertical){
                V v_xx = ((v_x + v_w) - ((v_r + V(0.5)) * v_lh));
                v_ctx.invoke(L"moveTo"_k, {v_xx, (v_y + v_ind)});
                v_ctx.invoke(L"lineTo"_k, {v_xx, ((v_y + v_ind) + v_len)});
            }else{
                V v_yy = (v_y + ((v_r + V(0.5)) * v_lh));
                v_ctx.invoke(L"moveTo"_k, {(v_x + v_ind), v_yy});
                v_ctx.invoke(L"lineTo"_k, {((v_x + v_ind) + v_len), v_yy});
            }
        }
        v_ctx.invoke(L"stroke"_k);
        v_ctx.invoke(L"setLineDash"_k, {list({})});
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_halftone, [=](Arguments args77) mutable -> V {
        V v_env = args77[0];
        V v_x = args77[1];
        V v_y = args77[2];
        V v_w = args77[3];
        V v_h = args77[4];
        V v_col = args77[5];
        V v_bgc = args77[6];
        V v_a = args77[7];
        V v_seed = args77[8];
        V v_kind = fallback(args77[9], V(0));
        if(([&](V t)->V{return bool(t) ? t : V(v_h < V(4));})(([&](V t)->V{return bool(t) ? t : V(v_w < V(4));})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        (v_ctx.at(L"fillStyle"_k) = v_bgc);
        v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_w, v_h});
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"rect"_k, {v_x, v_y, v_w, v_h});
        v_ctx.invoke(L"clip"_k);
        V v_d = maximum({V(4), (minimum({v_w, v_h}) / V(22))});
        V v_cols = minimum({V(60), V(std::ceil(((v_w / v_d)).number()))});
        V v_rows = minimum({V(60), V(std::ceil(((v_h / v_d)).number()))});
        V v_hx = (V(0.35) + (V(0.3) * root[L"r"_k]({v_seed, V(1)})));
        V v_hy = V(0.36);
        (v_ctx.at(L"fillStyle"_k) = v_col);
        v_ctx.invoke(L"beginPath"_k);
        for(V v_j = V(0); V(v_j <= v_rows); (v_j++)){
            verifyBudget();
            for(V v_i = V(0); V(v_i <= v_cols); (v_i++)){
                verifyBudget();
                V v_px = ((v_i + ((v_j % V(2)) * V(0.5))) / v_cols);
                V v_py = (v_j / v_rows);
                V v_v;
                if(V(v_kind == V(0))){
                    V v_dh = (V(std::hypot(((((v_px - v_hx) * v_w) / v_h)).number(), ((v_py - v_hy)).number())) / V(0.2));
                    V v_ds = (V(std::hypot((((((v_px - v_hx) * v_w) / v_h) * V(0.55))).number(), (((v_py - V(1.05)) / V(0.9))).number())) / V(0.36));
                    (v_v = ((maximum({V(0), (V(1) - (minimum({v_dh, v_ds}) * V(0.85)))}) * V(0.9)) + (V(0.12) * (V(1) - v_py))));
                }else{
                    (v_v = (V(v_py > V(0.62)) ? (V(0.75) - (v_py - V(0.62))) : (V(0.18) + (V(0.5) * maximum({V(0), (V(1) - (V(std::hypot(((v_px - v_hx)).number(), ((v_py - V(0.4))).number())) / V(0.18)))})))));
                }
                V v_r = ((v_d * V(0.5)) * V(std::sqrt((root[L"clamp"_k]({v_v})).number())));
                if(V(v_r < V(0.4))){
                    continue;
                }
                V v_cx = (v_x + (v_px * v_w));
                V v_cy = (v_y + (v_py * v_h));
                v_ctx.invoke(L"moveTo"_k, {(v_cx + v_r), v_cy});
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), root[L"TAU"_k]});
            }
        }
        v_ctx.invoke(L"fill"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_segsPartial, [=](Arguments args78) mutable -> V {
        V v_env = args78[0];
        V v_segs = args78[1];
        V v_e = args78[2];
        V v_col = args78[3];
        V v_lw = args78[4];
        V v_a = fallback(args78[5], V(1));
        V v_ghost = fallback(args78[6], V(false));
        if(V(v_e <= V(0))){
            return V{};
        }
        V v_lens = v_segs.invoke(L"map"_k, {formula([&](Arguments args79) mutable -> V {
            V v_s = args79[0];
            V v_L = V(0);
            for(V v_i = V(1); V(v_i < v_s[L"length"_k]); (v_i++)){
                verifyBudget();
                (v_L += V(std::hypot(((v_s[v_i][V(0)] - v_s[(v_i - V(1))][V(0)])).number(), ((v_s[v_i][V(1)] - v_s[(v_i - V(1))][V(1)])).number())));
            }
            return v_L;
        })});
        V v_tot = ([&](V t)->V{return bool(t) ? t : V(1);})(v_lens.invoke(L"reduce"_k, {formula([&](Arguments args80) mutable -> V {
            V v_x = args80[0];
            V v_y = args80[1];
            return (v_x + v_y);
        }), V(0)}));
        V v_rem = (v_tot * root[L"clamp"_k]({v_e}));
        for(V v_i = V(0); ([&](V t)->V{return bool(t) ? V(v_rem > V(0)) : t;})(V(v_i < v_segs[L"length"_k])); (v_i++)){
            verifyBudget();
            V v_k = minimum({V(1), (v_rem / maximum({V(0.000001), v_lens[v_i]}))});
            v_env.invoke(L"polyPartial"_k, {v_segs[v_i], v_k, v_col, v_lw, v_a, v_ghost});
            (v_rem -= v_lens[v_i]);
        }
        return {};
    });
    V v_closeLoop = formula([=](Arguments args81) mutable -> V {
        V v_pts = args81[0];
        return v_pts.invoke(L"concat"_k, {list({v_pts[V(0)], v_pts[V(1)]})});
    });
    bindFormula(v_penEllipse, [=](Arguments args82) mutable -> V {
        V v_cx = args82[0];
        V v_cy = args82[1];
        V v_rx = args82[2];
        V v_ry = args82[3];
        V v_seed = args82[4];
        V v_turns = fallback(args82[5], V(1.12));
        V v_a0 = fallback(args82[6], (-V(2.2)));
        V v_pts = list({});
        V v_M = V(40);
        for(V v_i = V(0); V(v_i <= v_M); (v_i++)){
            verifyBudget();
            V v_u = (v_i / v_M);
            V v_a = (v_a0 + ((v_u * root[L"TAU"_k]) * v_turns));
            V v_k = ((V(1) + (root[L"rs"_k]({v_seed, (v_i >> V(2)), V(7)}) * V(0.05))) + (v_u * V(0.06)));
            v_pts.invoke(L"push"_k, {list({(v_cx + ((V(std::cos((v_a).number())) * v_rx) * v_k)), (v_cy + ((V(std::sin((v_a).number())) * v_ry) * v_k))})});
        }
        return v_pts;
    });
    V v_rrPath = formula([=](Arguments args83) mutable -> V {
        V v_ctx = args83[0];
        V v_x = args83[1];
        V v_y = args83[2];
        V v_w = args83[3];
        V v_h = args83[4];
        V v_r = args83[5];
        (v_r = maximum({V(0), minimum({v_r, (v_w / V(2)), (v_h / V(2))})}));
        v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), v_y, (v_x + v_w), (v_y + v_h), v_r});
        v_ctx.invoke(L"arcTo"_k, {(v_x + v_w), (v_y + v_h), v_x, (v_y + v_h), v_r});
        v_ctx.invoke(L"arcTo"_k, {v_x, (v_y + v_h), v_x, v_y, v_r});
        v_ctx.invoke(L"arcTo"_k, {v_x, v_y, (v_x + v_w), v_y, v_r});
        v_ctx.invoke(L"closePath"_k);
        return {};
    });
    V v_glyphPts = formula([=](Arguments args84) mutable -> V {
        V v_it = args84[0];
        V v_lay = root[L"layoutText"_k]({v_it});
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_out = list({});
        V sourceentry85 = v_lay;
        for(V entry85 : sourceentry85.each()){
            verifyBudget();
            V v_g = entry85;
            if(([&](V t)->V{return bool(t) ? t : V(v_g[L"ch"_k] == L"　"_v);})(V(v_g[L"ch"_k] == L" "_v))){
                continue;
            }
            v_out.invoke(L"push"_k, {record({{L"ch"_k, v_g[L"ch"_k]}, {L"x"_k, (v_it[L"x"_k] + ((v_g[L"x"_k] + v_g[L"vx"_k]) * v_sx))}, {L"y"_k, (v_it[L"y"_k] + ((v_g[L"y"_k] + v_g[L"vy"_k]) * v_sy))}, {L"w"_k, (v_g[L"w"_k] * v_sx)}, {L"h"_k, (v_g[L"h"_k] * v_sy)}, {L"li"_k, v_g[L"li"_k]}, {L"i"_k, v_out[L"length"_k]}})});
        }
        return v_out;
    });
    bindFormula(v_arcText, [=](Arguments args86) mutable -> V {
        V v_env = args86[0];
        V v_text = args86[1];
        V v_font = args86[2];
        V v_size = args86[3];
        V v_cx = args86[4];
        V v_cy = args86[5];
        V v_R = args86[6];
        V v_midDeg = args86[7];
        V v_color = args86[8];
        V v_alpha = args86[9];
        V v_track = fallback(args86[10], V(0.1));
        V v_inward = fallback(args86[11], V(false));
        if(([&](V t)->V{return bool(t) ? t : V(v_alpha <= V(0.01));})(V(!v_text))){
            return V{};
        }
        V v_it = record({{L"text"_k, v_text}, {L"font"_k, v_font}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"track"_k, v_track}, {L"ghost"_k, V(false)}, {L"color"_k, v_color}, {L"alpha"_k, v_alpha}});
        V v_lay = root[L"layoutText"_k]({v_it});
        (v_it.at(L"_lay"_k) = v_lay);
        V v_total = v_lay[L"W"_k];
        (v_it.at(L"charFn"_k) = formula([=](Arguments args87) mutable -> V {
            V v_i = args87[0];
            V v_g = args87[1];
            V v_s = ((v_g[L"x"_k] + (v_total / V(2))) - (v_total / V(2)));
            V v_ang = ((v_midDeg * root[L"DEG"_k]) + ((v_inward ? (-v_s) : v_s) / v_R));
            V v_x = (v_cx + (V(std::cos((v_ang).number())) * v_R));
            V v_y = (v_cy + (V(std::sin((v_ang).number())) * v_R));
            return record({{L"dx"_k, (v_x - v_g[L"x"_k])}, {L"dy"_k, (v_y - v_g[L"y"_k])}, {L"rot"_k, ((v_ang / root[L"DEG"_k]) + (v_inward ? (-V(90)) : V(90)))}});
        }));
        v_env.invoke(L"draw"_k, {v_it});
        return {};
    });
    bindFormula(v_leader, [=](Arguments args88) mutable -> V {
        V v_env = args88[0];
        V v_x0 = args88[1];
        V v_x1 = args88[2];
        V v_y = args88[3];
        V v_col = args88[4];
        V v_a = args88[5];
        V v_step = args88[6];
        V v_r = args88[7];
        if(([&](V t)->V{return bool(t) ? t : V((v_x1 - v_x0) < v_step);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        (v_ctx.at(L"fillStyle"_k) = v_col);
        v_ctx.invoke(L"beginPath"_k);
        V v_n = minimum({V(200), V(std::floor((((v_x1 - v_x0) / v_step)).number()))});
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_x = (v_x0 + ((v_x1 - v_x0) * (v_n ? (v_i / v_n) : V(0))));
            v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
            v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), root[L"TAU"_k]});
        }
        v_ctx.invoke(L"fill"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_leaderV, [=](Arguments args89) mutable -> V {
        V v_env = args89[0];
        V v_x = args89[1];
        V v_y0 = args89[2];
        V v_y1 = args89[3];
        V v_col = args89[4];
        V v_a = args89[5];
        V v_step = args89[6];
        V v_r = args89[7];
        if(([&](V t)->V{return bool(t) ? t : V((v_y1 - v_y0) < v_step);})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v)))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        (v_ctx.at(L"fillStyle"_k) = v_col);
        v_ctx.invoke(L"beginPath"_k);
        V v_n = minimum({V(200), V(std::floor((((v_y1 - v_y0) / v_step)).number()))});
        for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
            verifyBudget();
            V v_y = (v_y0 + ((v_y1 - v_y0) * (v_n ? (v_i / v_n) : V(0))));
            v_ctx.invoke(L"moveTo"_k, {(v_x + v_r), v_y});
            v_ctx.invoke(L"arc"_k, {v_x, v_y, v_r, V(0), root[L"TAU"_k]});
        }
        v_ctx.invoke(L"fill"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_stripes, [=](Arguments args90) mutable -> V {
        V v_env = args90[0];
        V v_x = args90[1];
        V v_y = args90[2];
        V v_w = args90[3];
        V v_h = args90[4];
        V v_c1 = args90[5];
        V v_c2 = args90[6];
        V v_sw = args90[7];
        V v_ang = fallback(args90[8], V(45));
        V v_a = fallback(args90[9], V(1));
        V v_off = fallback(args90[10], V(0));
        if(([&](V t)->V{return bool(t) ? t : V(v_h <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_w <= V(0));})(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v))))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"beginPath"_k);
        v_ctx.invoke(L"rect"_k, {v_x, v_y, v_w, v_h});
        v_ctx.invoke(L"clip"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        if(v_c1){
            (v_ctx.at(L"fillStyle"_k) = v_c1);
            v_ctx.invoke(L"fillRect"_k, {v_x, v_y, v_w, v_h});
        }
        (v_ctx.at(L"fillStyle"_k) = v_c2);
        V v_t = V(std::tan(((v_ang * root[L"DEG"_k])).number()));
        V v_n = minimum({V(160), (V(std::ceil((((v_w + (v_h * V(std::abs((v_t).number())))) / (v_sw * V(2)))).number())) + V(2))});
        V v_o = (((v_off % (v_sw * V(2))) + (v_sw * V(2))) % (v_sw * V(2)));
        v_ctx.invoke(L"beginPath"_k);
        for(V v_i = (-V(1)); V(v_i < v_n); (v_i++)){
            verifyBudget();
            V v_x0 = (((v_x - (v_h * V(std::abs((v_t).number())))) + ((v_i * v_sw) * V(2))) + v_o);
            v_ctx.invoke(L"moveTo"_k, {v_x0, (v_y + v_h)});
            v_ctx.invoke(L"lineTo"_k, {(v_x0 + v_sw), (v_y + v_h)});
            v_ctx.invoke(L"lineTo"_k, {((v_x0 + v_sw) + (v_h * v_t)), v_y});
            v_ctx.invoke(L"lineTo"_k, {(v_x0 + (v_h * v_t)), v_y});
            v_ctx.invoke(L"closePath"_k);
        }
        v_ctx.invoke(L"fill"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    bindFormula(v_tombo, [=](Arguments args91) mutable -> V {
        V v_env = args91[0];
        V v_x0 = args91[1];
        V v_y0 = args91[2];
        V v_x1 = args91[3];
        V v_y1 = args91[4];
        V v_g = args91[5];
        V v_L = args91[6];
        V v_col = args91[7];
        V v_lw = args91[8];
        V v_a = args91[9];
        if(V(v_a <= V(0.01))){
            return V{};
        }
        list({list({v_x0, v_y0, (-V(1)), (-V(1))}), list({v_x1, v_y0, V(1), (-V(1))}), list({v_x0, v_y1, (-V(1)), V(1)}), list({v_x1, v_y1, V(1), V(1)})}).invoke(L"forEach"_k, {formula([&](Arguments args92) mutable -> V {
            V item93 = args92[0];
            V v_x = item93[0u];
            V v_y = item93[1u];
            V v_dx = item93[2u];
            V v_dy = item93[3u];
            v_env.invoke(L"line"_k, {list({list({(v_x + (v_dx * v_g)), v_y}), list({(v_x + (v_dx * (v_g + v_L))), v_y})}), v_col, v_lw, v_a, V(false)});
            v_env.invoke(L"line"_k, {list({list({(v_x + ((v_dx * v_g) * V(1.8))), (v_y + ((v_dy * v_g) * V(0.8)))}), list({(v_x + (v_dx * (v_g + v_L))), (v_y + ((v_dy * v_g) * V(0.8)))})}), v_col, v_lw, v_a, V(false)});
            v_env.invoke(L"line"_k, {list({list({v_x, (v_y + (v_dy * v_g))}), list({v_x, (v_y + (v_dy * (v_g + v_L)))})}), v_col, v_lw, v_a, V(false)});
            v_env.invoke(L"line"_k, {list({list({(v_x + ((v_dx * v_g) * V(0.8))), (v_y + ((v_dy * v_g) * V(1.8)))}), list({(v_x + ((v_dx * v_g) * V(0.8))), (v_y + (v_dy * (v_g + v_L)))})}), v_col, v_lw, v_a, V(false)});
            return {};
        })});
        V v_cx = ((v_x0 + v_x1) / V(2));
        V v_cy = ((v_y0 + v_y1) / V(2));
        list({list({v_cx, ((v_y0 - v_g) - (v_L / V(2))), V(0)}), list({v_cx, ((v_y1 + v_g) + (v_L / V(2))), V(0)}), list({((v_x0 - v_g) - (v_L / V(2))), v_cy, V(1)}), list({((v_x1 + v_g) + (v_L / V(2))), v_cy, V(1)})}).invoke(L"forEach"_k, {formula([&](Arguments args94) mutable -> V {
            V item95 = args94[0];
            V v_x = item95[0u];
            V v_y = item95[1u];
            V v_v = item95[2u];
            if(v_v){
                v_env.invoke(L"line"_k, {list({list({(v_x - (v_L / V(2))), v_y}), list({(v_x + (v_L / V(2))), v_y})}), v_col, v_lw, v_a, V(false)});
                v_env.invoke(L"line"_k, {list({list({v_x, (v_y - (v_L * V(0.9)))}), list({v_x, (v_y + (v_L * V(0.9)))})}), v_col, v_lw, v_a, V(false)});
            }else{
                v_env.invoke(L"line"_k, {list({list({(v_x - (v_L * V(0.9))), v_y}), list({(v_x + (v_L * V(0.9))), v_y})}), v_col, v_lw, v_a, V(false)});
                v_env.invoke(L"line"_k, {list({list({v_x, (v_y - (v_L / V(2)))}), list({v_x, (v_y + (v_L / V(2)))})}), v_col, v_lw, v_a, V(false)});
            }
            return {};
        })});
        return {};
    });
    v_reg({L"magazine"_v, record({
        {L"name"_k, L"見開き"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"gloss"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args96) mutable -> V {
            V v_n = args96[0];
            return V(v_n <= V(18));
        })},
        {L"enterBias"_k, record({{L"blur"_k, V(1.3)}, {L"wipe"_k, V(1.3)}, {L"type"_k, V(1.2)}, {L"cut"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args97) mutable -> V {
            V v_rng = args97[0];
            V v_cut = args97[1];
            V v_st = args97[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"serif"_v})})})}, {L"qf"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v})})})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"headline"_v, L"vertical"_v, L"plate"_v})})}, {L"folio"_k, (V(2) * v_rng.invoke(L"int"_k, {V(6), V(90)}))}, {L"kicker"_k, v_rng.invoke(L"pick"_k, {list({L"FEATURE"_v, L"ESSAY"_v, L"INTERVIEW"_v, L"COLUMN"_v, L"STORY"_v})})}, {L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(9999)})}, {L"img"_k, v_rng.invoke(L"pick"_k, {list({L"sun"_v, L"bars"_v, L"arc"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args98) mutable -> V {
            V v_env = args98[0];
            V item99 = v_env;
            V v_W = item99[L"W"_k];
            V v_H = item99[L"H"_k];
            V v_sc = item99[L"sc"_k];
            V v_ctx = item99[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_C = v_card({v_sc});
            V v_pw;
            V v_ph;
            if(V(!v_port)){
                (v_ph = minimum({(v_H * V(0.84)), ((v_W * V(0.44)) / V(0.72))}));
                (v_pw = (v_ph * V(0.72)));
            }else{
                (v_pw = (v_W * V(0.88)));
                (v_ph = minimum({(v_H * V(0.445)), (v_pw * V(1.02))}));
            }
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_vert = ([&](V t)->V{return bool(t) ? V(!v_hasLatin({v_env[L"cut"_k][L"text"_k]})) : t;})(V(v_p[L"variant"_k] == L"vertical"_v));
            V v_A = (v_port ? record({{L"x"_k, (v_cx - (v_pw / V(2)))}, {L"y"_k, (v_cy - v_ph)}}) : (v_vert ? record({{L"x"_k, v_cx}, {L"y"_k, (v_cy - (v_ph / V(2)))}}) : record({{L"x"_k, (v_cx - v_pw)}, {L"y"_k, (v_cy - (v_ph / V(2)))}})));
            V v_sideB = (v_port ? V(1) : (v_vert ? (-V(1)) : V(1)));
            V v_out = (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.72)) / V(0.28))}));
            V v_aA = (v_tin({v_env, V(0), V(0.28), v_E[L"outCubic"_k]}) * v_out);
            V v_uf = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.06)) / V(0.5))})});
            V v_fold = v_E[L"inOutCubic"_k]({v_env[L"pOut"_k]});
            V v_q = (v_uf * (V(1) - (V(2) * v_fold)));
            V v_ls = root[L"clamp"_k]({(v_pw * V(0.03)), V(11), V(26)});
            V v_mx = (v_pw * V(0.1));
            V v_my = (v_ph * V(0.075));
            V v_lw = maximum({V(1), (v_u * V(0.0014))});
            if(V(v_aA > V(0.01))){
                V v_sAx = (v_port ? v_pw : (v_pw * (V(1) + maximum({V(0), v_q}))));
                V v_sx0 = (v_port ? v_A[L"x"_k] : (V(v_sideB > V(0)) ? v_A[L"x"_k] : (v_A[L"x"_k] - (v_pw * maximum({V(0), v_q})))));
                V v_sh0 = (v_port ? (v_ph * (V(1) + maximum({V(0), v_q}))) : v_ph);
                v_shadowR({v_env, v_sx0, v_A[L"y"_k], v_sAx, v_sh0, V(0), v_aA, (v_u * V(0.016))});
                v_env.invoke(L"rect"_k, {v_A[L"x"_k], v_A[L"y"_k], v_pw, v_ph, v_C[L"fill"_k], v_aA, V(false)});
                if(v_C[L"edge"_k]){
                    v_env.invoke(L"line"_k, {list({list({v_A[L"x"_k], v_A[L"y"_k]}), list({(v_A[L"x"_k] + v_pw), v_A[L"y"_k]}), list({(v_A[L"x"_k] + v_pw), (v_A[L"y"_k] + v_ph)}), list({v_A[L"x"_k], (v_A[L"y"_k] + v_ph)}), list({v_A[L"x"_k], v_A[L"y"_k]})}), v_C[L"line"_k], v_lw, (v_aA * V(0.7)), V(false)});
                }
            }
            V v_gx = (v_port ? v_cx : v_cx);
            V v_gy = v_cy;
            if(([&](V t)->V{return bool(t) ? V(v_aA > V(0.01)) : t;})(V(v_q > V(0.002)))){
                v_ctx.invoke(L"save"_k);
                if(v_port){
                    v_ctx.invoke(L"translate"_k, {v_A[L"x"_k], v_gy});
                    v_ctx.invoke(L"scale"_k, {V(1), v_q});
                }else{
                    v_ctx.invoke(L"translate"_k, {v_gx, v_A[L"y"_k]});
                    v_ctx.invoke(L"scale"_k, {(v_q * v_sideB), V(1)});
                }
                V v_bw = v_pw;
                V v_bh = v_ph;
                v_env.invoke(L"rect"_k, {V(0), V(0), v_bw, v_bh, v_C[L"fill"_k], v_aA, V(false)});
                if(v_C[L"edge"_k]){
                    v_env.invoke(L"line"_k, {list({list({V(0), V(0)}), list({v_bw, V(0)}), list({v_bw, v_bh}), list({V(0), v_bh})}), v_C[L"line"_k], v_lw, (v_aA * V(0.7)), V(false)});
                }
                if(([&](V t)->V{return bool(t) ? V(v_sideB < V(0)) : t;})(V(!v_port))){
                    v_ctx.invoke(L"scale"_k, {(-V(1)), V(1)});
                    v_ctx.invoke(L"translate"_k, {(-v_bw), V(0)});
                }
                V v_ca = (v_aA * root[L"clamp"_k]({((v_q - V(0.3)) / V(0.5))}));
                if(V(v_ca > V(0.01))){
                    V v_bx = v_mx;
                    V v_by = v_my;
                    V v_iw = (v_bw - (v_mx * V(2)));
                    V v_ih = (v_bh - (v_my * V(2)));
                    V v_imgH = (v_ih * (V(v_p[L"variant"_k] == L"plate"_v) ? V(0.3) : V(0.46)));
                    V v_imgC = v_plateCol({v_sc, list({(V(v_p[L"img"_k] == L"sun"_v) ? v_darkest({v_sc}) : v_sc[L"accent"_k]), v_sc[L"ink"_k], v_sc[L"fg"_k]}), v_C[L"fill"_k], V(1.8)});
                    V v_iy = (V(v_p[L"variant"_k] == L"plate"_v) ? ((v_by + v_ih) - v_imgH) : v_by);
                    v_env.invoke(L"rect"_k, {v_bx, v_iy, v_iw, v_imgH, v_imgC, v_ca, V(false)});
                    V v_oc = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_C[L"fill"_k]}), v_imgC, V(1.6)});
                    if(V(v_p[L"img"_k] == L"sun"_v)){
                        v_env.invoke(L"circle"_k, {(v_bx + (v_iw * V(0.62))), (v_iy + (v_imgH * V(0.52))), (minimum({v_iw, v_imgH}) * V(0.3)), v_oc, V(nullptr), V(0), v_ca, V(false)});
                    }else{
                        if(V(v_p[L"img"_k] == L"bars"_v)){
                            for(V v_i = V(0); V(v_i < V(5)); (v_i++)){
                                verifyBudget();
                                v_env.invoke(L"rect"_k, {(v_bx + (v_iw * (V(0.12) + (v_i * V(0.16))))), (v_iy + (v_imgH * (V(0.25) + (V(0.5) * root[L"r"_k]({v_p[L"seed"_k], v_i, V(9)}))))), (v_iw * V(0.08)), ((v_imgH * V(0.75)) * (V(1) - (V(0.5) * root[L"r"_k]({v_p[L"seed"_k], v_i, V(9)})))), v_oc, v_ca, V(false)});
                            }
                        }else{
                            v_env.invoke(L"arc"_k, {(v_bx + (v_iw * V(0.5))), (v_iy + (v_imgH * V(1.02))), (v_imgH * V(0.7)), V(180), V(360), v_oc, maximum({V(3), (v_imgH * V(0.09))}), v_ca, V(false)});
                        }
                    }
                    V v_fs = root[L"clamp"_k]({(v_pw * V(0.022)), V(9), V(20)});
                    V v_lh = (v_fs * V(1.75));
                    V v_src = (v_flat({([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"text"_k];})(v_env[L"cut"_k][L"lineText"_k])}) + (v_hasLatin({v_env[L"cut"_k][L"text"_k]}) ? L". "_v : L"。"_v));
                    V v_colW = ((v_iw - (v_fs * V(1.5))) / V(2));
                    V v_ty = (V(v_p[L"variant"_k] == L"plate"_v) ? (v_by + (v_ls * V(2))) : ((v_iy + v_imgH) + (v_fs * V(2))));
                    V v_tAvail = (V(v_p[L"variant"_k] == L"plate"_v) ? ((v_ih - v_imgH) - (v_ls * V(3))) : ((v_ih - v_imgH) - (v_fs * V(2))));
                    V v_qc = v_deckCopy({v_env});
                    if(([&](V t)->V{return bool(t) ? v_qc : t;})(V(v_p[L"variant"_k] == L"plate"_v))){
                        V v_qt = ((L"「"_v + v_qc) + L"」"_v);
                        V v_qb = v_fitBlock({v_qt, v_p[L"qf"_k], v_iw, (v_tAvail * V(0.42)), record({{L"lead"_k, V(1.3)}}), V(3)});
                        V v_qs = minimum({v_qb[L"size"_k], (v_pw * V(0.07))});
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_qb[L"text"_k]}, {L"font"_k, v_p[L"qf"_k]}, {L"size"_k, v_qs}, {L"lead"_k, V(1.3)}, {L"align"_k, L"left"_v}, {L"x"_k, v_bx}, {L"y"_k, (v_ty + ((v_qs * v_qb[L"lines"_k]) * V(0.65)))}, {L"color"_k, v_C[L"acc"_k]}, {L"alpha"_k, v_ca}, {L"ghost"_k, V(false)}})});
                        V v_r0 = (v_ty + (v_qs * ((v_qb[L"lines"_k] * V(1.3)) + V(0.8))));
                        V v_rows = maximum({V(0), V(std::floor(((((((v_by + v_ih) - v_imgH) - v_fs) - v_r0) / v_lh)).number()))});
                        v_bodyRows({v_env, v_src, v_bodyF({v_env}), v_fs, v_bx, v_r0, v_colW, v_rows, v_lh, v_C[L"text"_k], (v_ca * V(0.55)), v_p[L"seed"_k], v_uf});
                        v_bodyRows({v_env, v_src, v_bodyF({v_env}), v_fs, ((v_bx + v_colW) + (v_fs * V(1.5))), v_r0, v_colW, v_rows, v_lh, v_C[L"text"_k], (v_ca * V(0.55)), (v_p[L"seed"_k] + V(77)), v_uf});
                    }else{
                        V v_rows = maximum({V(0), V(std::floor((((V(v_p[L"variant"_k] == L"plate"_v) ? ((v_ih - v_imgH) - (v_fs * V(2))) : v_tAvail) / v_lh)).number()))});
                        v_bodyRows({v_env, v_src, v_bodyF({v_env}), v_fs, v_bx, v_ty, v_colW, v_rows, v_lh, v_C[L"text"_k], (v_ca * V(0.55)), v_p[L"seed"_k], v_uf});
                        v_bodyRows({v_env, v_src, v_bodyF({v_env}), v_fs, ((v_bx + v_colW) + (v_fs * V(1.5))), v_ty, v_colW, v_rows, v_lh, v_C[L"text"_k], (v_ca * V(0.55)), (v_p[L"seed"_k] + V(77)), v_uf});
                    }
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad3({(v_p[L"folio"_k] + V(1))})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.85))}, {L"align"_k, L"right"_v}, {L"x"_k, (v_bw - (v_mx * V(0.5)))}, {L"y"_k, (v_bh - (v_my * V(0.45)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_ca * V(0.8))}, {L"ghost"_k, V(false)}})});
                }
                if(V(v_q < V(0.98))){
                    v_env.invoke(L"rect"_k, {V(0), V(0), v_bw, v_bh, v_darkest({v_sc}), ((v_aA * (V(1) - v_q)) * V(0.35)), V(false)});
                }
                v_ctx.invoke(L"restore"_k);
            }
            if(([&](V t)->V{return bool(t) ? V(v_aA > V(0.01)) : t;})(V(v_env[L"pass"_k] == L"main"_v))){
                V v_gw = (v_pw * V(0.07));
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = (v_aA * V(0.5)));
                V v_g = (v_port ? v_ctx.invoke(L"createLinearGradient"_k, {V(0), (v_gy - v_gw), V(0), (v_gy + v_gw)}) : v_ctx.invoke(L"createLinearGradient"_k, {(v_gx - v_gw), V(0), (v_gx + v_gw), V(0)}));
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_C[L"text"_k], V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_C[L"text"_k], V(0.28)})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_C[L"text"_k], V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                if(v_port){
                    v_ctx.invoke(L"fillRect"_k, {v_A[L"x"_k], (v_gy - v_gw), v_pw, (v_gw * V(2))});
                }else{
                    v_ctx.invoke(L"fillRect"_k, {(v_gx - v_gw), v_A[L"y"_k], (v_gw * V(2)), v_ph});
                }
                v_ctx.invoke(L"restore"_k);
            }
            V v_drawA = formula([=](Arguments ) mutable -> V {
                V v_fa = (v_tin({v_env, V(0.12), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                V v_ax = (v_A[L"x"_k] + v_mx);
                V v_ay = (v_A[L"y"_k] + v_my);
                V v_aw = (v_pw - (v_mx * V(2)));
                V v_ah = (v_ph - (v_my * V(2)));
                V v_bb = V(nullptr);
                V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
                if(V(v_p[L"variant"_k] == L"plate"_v)){
                    V v_plate = v_plateCol({v_sc, list({v_darkest({v_sc}), v_sc[L"accent"_k], v_sc[L"ink"_k]}), v_C[L"fill"_k], V(2.2)});
                    V v_pe = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))})}) * v_out);
                    if(V(v_pe > V(0))){
                        v_env.invoke(L"rect"_k, {v_A[L"x"_k], (v_A[L"y"_k] + (v_ph * (V(1) - v_pe))), v_pw, (v_ph * v_pe), v_plate, v_aA, V(false)});
                    }
                    V v_tc = v_onCol({v_sc, v_plate});
                    V v_big = ([&](V t)->V{return bool(t) ? t : L""_v;})(v_strip({v_t0})[V(0)]);
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_big}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_ph * V(0.7))}, {L"x"_k, (v_A[L"x"_k] + (v_pw * V(0.62)))}, {L"y"_k, (v_A[L"y"_k] + (v_ph * V(0.36)))}, {L"color"_k, v_tc}, {L"alpha"_k, (V(0.07) * v_pe)}, {L"ghost"_k, V(false)}})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_p[L"kicker"_k] + L"  —  No."_v) + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, v_ax}, {L"y"_k, (v_ay + (v_ls * V(0.5)))}, {L"color"_k, v_tc}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
                    V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], v_aw, (v_ah * V(0.5)), record({{L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}}), V(4)});
                    V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.15))});
                    V v_m = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}})});
                    (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_ax}, {L"y"_k, ((((v_A[L"y"_k] + v_ph) - v_my) - (v_ls * V(2))) - (v_m[L"h"_k] / V(2)))}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.12)}, {L"track"_k, V(0.02)}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}})}));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad3({v_p[L"folio"_k]})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.85))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_A[L"x"_k] + (v_mx * V(0.5)))}, {L"y"_k, ((v_A[L"y"_k] + v_ph) - (v_my * V(0.45)))}, {L"color"_k, v_tc}, {L"alpha"_k, (v_fa * V(0.8))}, {L"ghost"_k, V(false)}})});
                    return ([&](V t)->V{return bool(t) ? t : v_box({v_ax, (v_A[L"y"_k] + (v_ph * V(0.5))), (v_ax + v_aw), ((v_A[L"y"_k] + v_ph) - v_my)});})(v_bb);
                }
                if(v_vert){
                    V v_fb = v_fitBlock({v_strip({v_t0}), v_p[L"font"_k], (v_aw * (v_port ? V(0.6) : V(0.55))), (v_ah * V(0.86)), record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.25)}, {L"track"_k, V(0.04)}}), V(3)});
                    V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.15))});
                    V v_m = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.25)}, {L"track"_k, V(0.04)}})});
                    V v_x = ((v_ax + v_aw) - (v_m[L"w"_k] / V(2)));
                    V v_top = (v_ay + (v_ls * V(2.2)));
                    (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_top}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.25)}, {L"track"_k, V(0.04)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}})}));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"kicker"_k]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.2)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_ax + v_aw)}, {L"y"_k, (v_ay + (v_ls * V(0.5)))}, {L"color"_k, v_C[L"acc"_k]}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
                    V v_gw2 = ((v_aw - v_m[L"w"_k]) - (v_size * V(0.8)));
                    V v_gh = (v_ah * V(0.55));
                    V v_vfs = root[L"clamp"_k]({(v_pw * V(0.024)), V(9), V(20)});
                    if(V(v_gw2 > (v_ls * V(3)))){
                        v_vbody({v_env, ([&](V t)->V{return bool(t) ? t : v_t0;})(v_env[L"cut"_k][L"lineText"_k]), v_bodyF({v_env}), v_vfs, (v_ax + v_gw2), ((v_ay + v_ah) - v_gh), v_gh, V(std::floor(((v_gw2 / (v_vfs * V(1.7)))).number())), (v_vfs * V(1.7)), v_C[L"text"_k], (v_fa * V(0.55)), v_p[L"seed"_k], v_fa});
                    }
                    v_env.invoke(L"line"_k, {list({list({v_ax, (((v_ay + v_ah) - v_gh) - v_ls)}), list({(v_ax + (v_gw2 * v_fa)), (((v_ay + v_ah) - v_gh) - v_ls)})}), v_C[L"acc"_k], maximum({V(2), (v_lw * V(2))}), v_fa, V(false)});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad3({v_p[L"folio"_k]})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.85))}, {L"align"_k, L"right"_v}, {L"x"_k, ((v_A[L"x"_k] + v_pw) - (v_mx * V(0.5)))}, {L"y"_k, ((v_A[L"y"_k] + v_ph) - (v_my * V(0.45)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_fa * V(0.8))}, {L"ghost"_k, V(false)}})});
                    return ([&](V t)->V{return bool(t) ? t : v_box({(v_x - (v_m[L"w"_k] / V(2))), v_top, (v_x + (v_m[L"w"_k] / V(2))), (v_top + v_m[L"h"_k])});})(v_bb);
                }
                v_env.invoke(L"rect"_k, {v_ax, (v_ay + (v_ls * V(0.1))), (v_ls * V(0.8)), (v_ls * V(0.8)), v_C[L"acc"_k], v_fa, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_p[L"kicker"_k] + L"  No."_v) + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_ax + (v_ls * V(1.4)))}, {L"y"_k, (v_ay + (v_ls * V(0.5)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], v_aw, (v_ah * V(0.52)), record({{L"lead"_k, V(1.1)}, {L"track"_k, V(0.01)}}), V(4)});
                V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.15))});
                V v_m = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"lead"_k, V(1.1)}, {L"track"_k, V(0.01)}})});
                V v_hy = ((v_ay + (v_ls * V(2.4))) + (v_m[L"h"_k] / V(2)));
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_ax}, {L"y"_k, v_hy}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.1)}, {L"track"_k, V(0.01)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}})}));
                V v_ry = ((v_hy + (v_m[L"h"_k] / V(2))) + (v_size * V(0.35)));
                V v_re = (v_tin({v_env, V(0.15), V(0.6), v_E[L"inOutCubic"_k]}) * v_out);
                v_env.invoke(L"line"_k, {list({list({v_ax, v_ry}), list({(v_ax + (v_aw * v_re)), v_ry})}), v_C[L"text"_k], maximum({V(2), (v_lw * V(2))}), (V(0.9) * v_aA), V(false)});
                V v_deck = ([&](V t)->V{return bool(t) ? t : v_metaLine({v_env});})(v_deckCopy({v_env}));
                V v_ds = root[L"clamp"_k]({(v_pw * V(0.034)), V(11), V(30)});
                V v_dper = maximum({V(4), V(std::floor(((v_aw / (v_ds * V(1.05)))).number()))});
                V v_dt = root[L"splitLines"_k]({v_deck, v_dper}).invoke(L"split"_k, {L"\n"_v}).invoke(L"slice"_k, {V(0), V(3)}).invoke(L"join"_k, {L"\n"_v});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_dt}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, v_ds}, {L"lead"_k, V(1.55)}, {L"align"_k, L"left"_v}, {L"x"_k, v_ax}, {L"y"_k, ((v_ry + (v_ds * V(1.2))) + (((v_dt.invoke(L"split"_k, {L"\n"_v})[L"length"_k] - V(1)) * v_ds) * V(0.78)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_fa * V(0.75))}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_pad3({v_p[L"folio"_k]}) + L"   "_v) + ([&](V t)->V{return bool(t) ? t : L"JIZURA"_v;})(v_romajiOf({v_env})).invoke(L"slice"_k, {V(0), V(18)}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.85))}, {L"track"_k, V(0.1)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_A[L"x"_k] + (v_mx * V(0.5)))}, {L"y"_k, ((v_A[L"y"_k] + v_ph) - (v_my * V(0.45)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_fa * V(0.8))}, {L"ghost"_k, V(false)}})});
                return ([&](V t)->V{return bool(t) ? t : v_box({v_ax, (v_hy - (v_m[L"h"_k] / V(2))), (v_ax + v_m[L"w"_k]), (v_hy + (v_m[L"h"_k] / V(2)))});})(v_bb);
            });
            V v_res = v_drawA({});
            if(([&](V t)->V{return bool(t) ? V(v_aA > V(0.01)) : t;})(V(v_q < (-V(0.002))))){
                V v_k = (-v_q);
                v_ctx.invoke(L"save"_k);
                if(v_port){
                    v_ctx.invoke(L"translate"_k, {v_A[L"x"_k], v_gy});
                    v_ctx.invoke(L"scale"_k, {V(1), (-v_k)});
                }else{
                    v_ctx.invoke(L"translate"_k, {v_gx, v_A[L"y"_k]});
                    v_ctx.invoke(L"scale"_k, {((-v_k) * v_sideB), V(1)});
                }
                v_env.invoke(L"rect"_k, {V(0), V(0), v_pw, v_ph, v_C[L"fill"_k], v_aA, V(false)});
                if(v_C[L"edge"_k]){
                    v_env.invoke(L"line"_k, {list({list({V(0), V(0)}), list({v_pw, V(0)}), list({v_pw, v_ph}), list({V(0), v_ph})}), v_C[L"line"_k], v_lw, (v_aA * V(0.7)), V(false)});
                }
                v_env.invoke(L"rect"_k, {V(0), V(0), v_pw, v_ph, v_darkest({v_sc}), ((v_aA * (V(1) - v_k)) * V(0.3)), V(false)});
                v_ctx.invoke(L"restore"_k);
            }
            return v_res;
        })}
    })});
    v_reg({L"headlineDeck"_v, record({
        {L"name"_k, L"見出しとリード"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(1.1)},
        {L"ae"_k, L"center"_v},
        {L"fits"_k, formula([=](Arguments args101) mutable -> V {
            V v_n = args101[0];
            return V(v_n <= V(22));
        })},
        {L"enterBias"_k, record({{L"wipe"_k, V(1.4)}, {L"slice"_k, V(1.2)}, {L"stretch"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args102) mutable -> V {
            V v_rng = args102[0];
            V v_cut = args102[1];
            V v_st = args102[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"display"_v, L"serif"_v})})})}, {L"variant"_k, (v_portOf({v_cut}) ? v_rng.invoke(L"pick"_k, {list({L"top"_v, L"bottom"_v})}) : v_rng.invoke(L"pick"_k, {list({L"top"_v, L"bottom"_v, L"split"_v})}))}, {L"kicker"_k, v_rng.invoke(L"pick"_k, {list({L"特集"_v, L"FEATURE"_v, L"COVER STORY"_v, L"ESSAY"_v, L"連載"_v, L"REPORT"_v})})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"none"_v, L"bar"_v, L"none"_v, L"dot"_v})})}, {L"dbl"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args103) mutable -> V {
            V v_env = args103[0];
            V item104 = v_env;
            V v_W = item104[L"W"_k];
            V v_H = item104[L"H"_k];
            V v_sc = item104[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_mx = (v_W * (v_port ? V(0.08) : V(0.075)));
            V v_aw = (v_W - (v_mx * V(2)));
            V v_split = ([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_p[L"variant"_k] == L"split"_v));
            V v_hw = (v_split ? (v_aw * V(0.6)) : v_aw);
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], v_hw, (v_H * (v_split ? V(0.62) : V(0.46))), record({{L"lead"_k, V(1.02)}, {L"track"_k, (-V(0.01))}}), (v_port ? V(5) : V(3))});
            V v_size = minimum({v_fb[L"size"_k], (v_u * (v_port ? V(0.27) : V(0.24)))});
            V v_m = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"lead"_k, V(1.02)}, {L"track"_k, (-V(0.01))}})});
            V v_ls = (v_smallSize({v_env}) * V(1.1));
            V v_ds = root[L"clamp"_k]({(v_u * V(0.032)), V(16), V(44)});
            V v_dc = v_deckCopy({v_env});
            V v_dw = (v_split ? (v_aw * V(0.32)) : minimum({v_aw, (v_port ? v_aw : (v_aw * V(0.62)))}));
            V v_dper = maximum({V(5), V(std::floor(((v_dw / (v_ds * (v_hasLatin({([&](V t)->V{return bool(t) ? t : L""_v;})(v_dc)}) ? V(0.55) : V(1.02))))).number()))});
            V v_dlines = (v_dc ? root[L"splitLines"_k]({v_dc, v_dper}).invoke(L"split"_k, {L"\n"_v}).invoke(L"slice"_k, {V(0), V(4)}) : list({v_metaLine({v_env})}));
            V v_dfont = (v_dc ? v_serifF({v_env}) : v_monoF({v_env}));
            V v_dsz = (v_dc ? v_ds : v_ls);
            V v_deckH = ((v_dlines[L"length"_k] * v_ds) * V(1.6));
            V v_kickH = (v_ls * V(2.2));
            V v_lw = maximum({V(2), (v_u * V(0.003))});
            V v_top;
            V v_hy;
            V v_ry;
            V v_dy;
            if(v_split){
                (v_top = ((v_H / V(2)) - (v_m[L"h"_k] / V(2))));
                (v_hy = (v_H / V(2)));
                (v_ry = V(nullptr));
                (v_dy = ((v_H / V(2)) - (v_deckH / V(2))));
            }else{
                if(V(v_p[L"variant"_k] == L"bottom"_v)){
                    V v_tot = (((v_deckH + (v_ls * V(1.6))) + v_m[L"h"_k]) + v_kickH);
                    (v_top = maximum({(v_H * V(0.08)), ((v_H * V(0.9)) - v_tot)}));
                    (v_dy = v_top);
                    (v_ry = ((v_top + v_deckH) + (v_ls * V(0.6))));
                    (v_hy = (((v_ry + v_ls) + v_kickH) + (v_m[L"h"_k] / V(2))));
                }else{
                    V v_tot = ((((v_kickH + v_m[L"h"_k]) + (v_size * V(0.3))) + v_ls) + v_deckH);
                    (v_top = maximum({(v_H * V(0.07)), (((v_H - v_tot) / V(2)) - (v_H * V(0.03)))}));
                    (v_hy = ((v_top + v_kickH) + (v_m[L"h"_k] / V(2))));
                    (v_ry = ((v_hy + (v_m[L"h"_k] / V(2))) + (v_size * V(0.22))));
                    (v_dy = (v_ry + (v_ls * V(1.2))));
                }
            }
            V v_ka = (v_tin({v_env, V(0.05), V(0.4)}) * v_out);
            V v_ky = ((v_hy - (v_m[L"h"_k] / V(2))) - (v_ls * V(1.1)));
            V v_kt = ((v_p[L"kicker"_k] + L"  "_v) + v_lineNo({v_env}));
            V v_km = v_meas({v_kt, v_monoF({v_env}), v_ls, record({{L"track"_k, V(0.2)}})});
            if(V(v_ka > V(0.01))){
                v_env.invoke(L"rect"_k, {v_mx, (v_ky - (v_ls * V(0.8))), ((v_km[L"w"_k] + (v_ls * V(1.2))) * v_ka), (v_ls * V(1.6)), v_sc[L"accent"_k], v_out, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_kt}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_mx + (v_ls * V(0.6)))}, {L"y"_k, v_ky}, {L"color"_k, v_onCol({v_sc, v_sc[L"accent"_k]})}, {L"alpha"_k, root[L"clamp"_k]({((v_ka * V(2)) - V(1))})}, {L"ghost"_k, V(false)}})});
            }
            V v_hx = v_mx;
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_hx}, {L"y"_k, v_hy}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.02)}, {L"track"_k, (-V(0.01))}, {L"color"_k, v_sc[L"fg"_k]}})});
            if(([&](V t)->V{return bool(t) ? v_bb : t;})(V(v_p[L"mark"_k] != L"none"_v))){
                V v_nL = v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v})[L"length"_k];
                V v_lastW = v_rowW({v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v})[(v_nL - V(1))], v_p[L"font"_k], v_size});
                V v_e = (v_tin({v_env, (v_env[L"cut"_k][L"inDur"_k] * V(0.8)), V(0.45), v_E[L"inOutCubic"_k]}) * v_out);
                V v_ly = (v_hy + ((((v_nL - V(1)) / V(2)) * v_size) * V(1.02)));
                if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(V(v_p[L"mark"_k] == L"bar"_v))){
                    v_env.invoke(L"rect"_k, {v_hx, (v_ly + (v_size * V(0.5))), (v_lastW * v_e), maximum({V(4), (v_size * V(0.07))}), v_sc[L"accent"_k], V(1), V(false)});
                }
                if(([&](V t)->V{return bool(t) ? V(v_e > V(0)) : t;})(V(v_p[L"mark"_k] == L"dot"_v))){
                    v_env.invoke(L"circle"_k, {((v_hx + v_lastW) + (v_size * V(0.25))), (v_ly + (v_size * V(0.3))), ((v_size * V(0.09)) * v_E[L"outBack"_k]({v_e, V(2)})), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(false)});
                }
            }
            V v_re = (v_tin({v_env, V(0.1), V(0.7), v_E[L"inOutCubic"_k]}) * v_out);
            if(v_split){
                V v_vx = (v_mx + (v_aw * V(0.64)));
                v_env.invoke(L"line"_k, {list({list({v_vx, ((v_H / V(2)) - ((maximum({v_m[L"h"_k], v_deckH}) / V(2)) * v_re))}), list({v_vx, ((v_H / V(2)) + ((maximum({v_m[L"h"_k], v_deckH}) / V(2)) * v_re))})}), v_sc[L"fg"_k], (v_lw * V(0.6)), V(0.8), V(false)});
                if(v_p[L"dbl"_k]){
                    v_env.invoke(L"line"_k, {list({list({v_mx, (v_H * V(0.1))}), list({(v_mx + (v_aw * v_re)), (v_H * V(0.1))})}), v_sc[L"fg"_k], v_lw, V(1), V(false)});
                }
            }else{
                v_env.invoke(L"line"_k, {list({list({v_mx, v_ry}), list({(v_mx + (v_aw * v_re)), v_ry})}), v_sc[L"fg"_k], v_lw, V(1), V(false)});
                if(v_p[L"dbl"_k]){
                    v_env.invoke(L"line"_k, {list({list({v_mx, (v_ry + (v_lw * V(2.5)))}), list({(v_mx + (v_aw * v_re)), (v_ry + (v_lw * V(2.5)))})}), v_sc[L"fg"_k], (v_lw * V(0.4)), V(0.8), V(false)});
                }
            }
            V v_dx = (v_split ? (v_mx + (v_aw * V(0.68))) : v_mx);
            v_dlines.invoke(L"forEach"_k, {formula([&](Arguments args105) mutable -> V {
                V v_l = args105[0];
                V v_i = args105[1];
                V v_a = (v_tin({v_env, ((v_env[L"cut"_k][L"inDur"_k] * V(0.6)) + (V(0.08) * v_i)), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_l}, {L"font"_k, v_dfont}, {L"size"_k, v_dsz}, {L"track"_k, (v_dc ? V(0) : V(0.12))}, {L"align"_k, L"left"_v}, {L"x"_k, v_dx}, {L"y"_k, (((v_dy + (v_ds * V(0.8))) + ((v_i * v_ds) * V(1.6))) + (((V(1) - v_a) * v_ds) * V(0.5)))}, {L"color"_k, (([&](V t)->V{return bool(t) ? v_dc : t;})(V(v_i == V(0))) ? v_sc[L"fg"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                return {};
            })});
            V v_by = (v_split ? ((v_dy + v_deckH) + (v_ls * V(1.5))) : (V(v_p[L"variant"_k] == L"bottom"_v) ? (v_top - (v_ls * V(1.4))) : ((v_dy + v_deckH) + (v_ls * V(0.8)))));
            V v_ba = (v_tin({v_env, (v_env[L"cut"_k][L"inDur"_k] + V(0.15)), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            if(([&](V t)->V{return bool(t) ? V(v_by > (v_H * V(0.04))) : t;})(([&](V t)->V{return bool(t) ? V(v_by < (v_H * V(0.95))) : t;})(v_dc))){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (((L"— "_v + root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})) + L"  /  "_v) + ([&](V t)->V{return bool(t) ? t : (L"No."_v + v_lineNo({v_env}));})(v_romajiOf({v_env})).invoke(L"slice"_k, {V(0), V(22)}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.85))}, {L"track"_k, V(0.12)}, {L"align"_k, (v_split ? L"left"_v : L"right"_v)}, {L"x"_k, (v_split ? v_dx : (v_mx + v_aw))}, {L"y"_k, v_by}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ba}, {L"ghost"_k, V(false)}})});
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({v_hx, (v_hy - (v_m[L"h"_k] / V(2))), (v_hx + v_m[L"w"_k]), (v_hy + (v_m[L"h"_k] / V(2)))});})(v_bb);
        })}
    })});
    v_reg({L"contents"_v, record({
        {L"name"_k, L"目次"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"stack"_v},
        {L"fits"_k, formula([=](Arguments args106) mutable -> V {
            V v_n = args106[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(20)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"wipe"_k, V(1.5)}, {L"type"_k, V(1.3)}, {L"slice"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args107) mutable -> V {
            V v_rng = args107[0];
            V v_cut = args107[1];
            V v_st = args107[2];
            V v_n = v_cut[L"n"_k];
            V v_port = v_portOf({v_cut});
            V v_k = (V(v_n <= V(4)) ? V(1) : (V(v_n <= V(9)) ? V(2) : (V(v_n <= V(14)) ? V(3) : V(4))));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"chunks"_k, v_splitK({v_cut[L"text"_k], v_k, v_k})}, {L"variant"_k, (([&](V t)->V{return bool(t) ? t : v_hasLatin({v_cut[L"text"_k]});})(v_port) ? L"rows"_v : v_rng.invoke(L"pick"_k, {list({L"rows"_v, L"rows"_v, L"tate"_v})}))}, {L"page0"_k, v_rng.invoke(L"int"_k, {V(3), V(40)})}, {L"step"_k, v_rng.invoke(L"int"_k, {V(6), V(22)})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"bar"_v, L"tri"_v, L"dot"_v})})}, {L"ctx"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args108) mutable -> V {
            V v_env = args108[0];
            V item109 = v_env;
            V v_W = item109[L"W"_k];
            V v_H = item109[L"H"_k];
            V v_sc = item109[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_chunks = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k] : list({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_k = v_chunks[L"length"_k];
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_lw = maximum({V(1.2), (v_u * V(0.0016))});
            V v_cur = minimum({(v_k - V(1)), V(std::floor(((root[L"clamp"_k]({(v_env[L"lt"_k] / maximum({V(0.3), (v_env[L"cut"_k][L"dur"_k] * V(0.92))}))}) * v_k)).number()))});
            V v_pages = v_chunks.invoke(L"map"_k, {formula([&](Arguments args110) mutable -> V {
                V v_c = args110[0];
                V v_i = args110[1];
                return v_pad3({(v_p[L"page0"_k] + (v_i * v_p[L"step"_k]))});
            })});
            V v_ctxRows = (v_p[L"ctx"_k] ? list({list({L"序"_v, L"000"_v}), list({L"終"_v, v_pad3({((v_p[L"page0"_k] + (v_k * v_p[L"step"_k])) + V(14))})})}) : V(nullptr));
            V v_bb = V(nullptr);
            if(V(v_p[L"variant"_k] == L"tate"_v)){
                V v_cols = (v_k + (v_ctxRows ? V(2) : V(0)));
                V v_colW = minimum({((v_W * V(0.86)) / (v_cols + V(1))), (v_u * V(0.22))});
                V v_hTop = (v_H * V(0.14));
                V v_hBot = (v_H * V(0.86));
                V v_x0 = ((v_W / V(2)) + (((v_cols + V(1.2)) * v_colW) / V(2)));
                V v_size = minimum(flatten({list({(v_colW * V(0.7))}), v_chunks.invoke(L"map"_k, {formula([&](Arguments args111) mutable -> V {
                    V v_c = args111[0];
                    return ((((v_hBot - v_hTop) * V(0.62)) / maximum({V(1), root[L"glyphCount"_k]({v_c})})) / V(1.03));
                })})}).items());
                V v_ta = (v_tin({v_env, V(0), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"目次"_v}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_colW * V(0.5))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.6)}, {L"x"_k, (v_x0 - (v_colW * V(0.45)))}, {L"y"_k, v_hTop}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_ta}, {L"ghost"_k, V(false)}})});
                V v_le = (v_tin({v_env, V(0.05), V(0.6), v_E[L"inOutCubic"_k]}) * v_out);
                v_env.invoke(L"line"_k, {list({list({(v_x0 - (v_colW * V(1.05))), v_hTop}), list({(v_x0 - (v_colW * V(1.05))), (v_hTop + ((v_hBot - v_hTop) * v_le))})}), v_sc[L"fg"_k], v_lw, V(1), V(false)});
                V v_ci = V(0);
                V v_colX = formula([=](Arguments args112) mutable -> V {
                    V v_c = args112[0];
                    return ((v_x0 - (v_colW * V(1.2))) - ((v_c + V(0.5)) * v_colW));
                });
                V v_drawCtx = formula([=](Arguments args113) mutable -> V {
                    V v_lab = args113[0];
                    V v_pg = args113[1];
                    V v_c = args113[2];
                    V v_d = args113[3];
                    V v_a = ((v_tin({v_env, v_d, V(0.4), v_E[L"outCubic"_k]}) * v_out) * V(0.5));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_lab}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_size * V(0.6))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"x"_k, v_colX({v_c})}, {L"y"_k, v_hTop}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    v_leaderV({v_env, v_colX({v_c}), (v_hTop + (v_size * V(1.2))), (v_hBot - (v_ls * V(3.5))), v_sc[L"sub"_k], v_a, (v_ls * V(0.6)), maximum({V(1), (v_ls * V(0.07))})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pg}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.9))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"x"_k, v_colX({v_c})}, {L"y"_k, (v_hBot - (v_ls * V(2.7)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    return {};
                });
                if(v_ctxRows){
                    v_drawCtx({v_ctxRows[V(0)][V(0)], v_ctxRows[V(0)][V(1)], (v_ci++), V(0.05)});
                }
                v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args114) mutable -> V {
                    V v_c = args114[0];
                    V v_i = args114[1];
                    V v_x = v_colX({(v_ci++)});
                    V v_txt = v_strip({v_c});
                    V v_isCur = V(v_i == v_cur);
                    V v_it = record({{L"text"_k, v_txt}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_hTop}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(3))}});
                    V v_r = root[L"mainDraw"_k]({v_env, v_it});
                    (v_bb = root[L"unionBB"_k]({v_bb, v_r}));
                    V v_endY = (v_hTop + ((root[L"glyphCount"_k]({v_txt}) * v_size) * V(1.03)));
                    V v_a = (v_tin({v_env, (V(0.15) + (v_i * V(0.1))), V(0.5), v_E[L"outCubic"_k]}) * v_out);
                    V v_ly = (v_endY + (v_size * V(0.4)));
                    V v_py = (v_hBot - (v_ls * V(2.7)));
                    v_leaderV({v_env, v_x, v_ly, root[L"lerp"_k]({v_ly, (v_py - (v_ls * V(0.9))), v_a}), (v_isCur ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), v_a, (v_ls * V(0.6)), maximum({V(1.2), (v_ls * V(0.08))})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pages[v_i]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"x"_k, v_x}, {L"y"_k, v_py}, {L"color"_k, (v_isCur ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    if(v_isCur){
                        V v_ma = root[L"clamp"_k]({((v_a * V(2)) - V(0.5))});
                        v_env.invoke(L"rect"_k, {(v_x - (v_colW * V(0.5))), (v_hTop - (v_ls * V(1.6))), v_colW, (v_ls * V(0.35)), v_sc[L"accent"_k], v_ma, V(false)});
                    }
                    return {};
                })});
                if(v_ctxRows){
                    v_drawCtx({v_ctxRows[V(1)][V(0)], v_ctxRows[V(1)][V(1)], (v_ci++), (V(0.1) + (v_k * V(0.1)))});
                }
                return ([&](V t)->V{return bool(t) ? t : v_box({(v_colX({(v_cols - V(1))}) - (v_colW / V(2))), v_hTop, v_x0, v_hBot});})(v_bb);
            }
            V v_nRows = (v_k + (v_ctxRows ? V(2) : V(0)));
            V v_bw = (v_W * (v_port ? V(0.84) : V(0.66)));
            V v_bx = ((v_W - v_bw) / V(2));
            V v_numW = (v_ls * V(3.4));
            V v_pgW = (v_ls * V(5));
            V v_tw = (((v_bw - v_numW) - v_pgW) - (v_ls * V(2)));
            V v_cxH = (v_ls * V(2.6));
            V v_rowH0 = minimum({(((v_H * V(0.66)) - (v_ctxRows ? (v_cxH * V(2)) : V(0))) / v_k), (v_u * V(0.26))});
            V v_size = minimum(flatten({list({(v_rowH0 * V(0.64))}), v_chunks.invoke(L"map"_k, {formula([&](Arguments args115) mutable -> V {
                V v_c = args115[0];
                return root[L"fitSize"_k]({v_c, v_p[L"font"_k], (v_tw * V(0.92)), (v_rowH0 * V(0.7)), record({{L"track"_k, V(0.03)}})});
            })})}).items());
            V v_rowH = maximum({(v_size * V(1.62)), (v_ls * V(2.4))});
            V v_blockH = ((v_k * v_rowH) + (v_ctxRows ? (v_cxH * V(2)) : V(0)));
            V v_y0 = (((v_H / V(2)) - (v_blockH / V(2))) + (v_ls * V(1.8)));
            V v_ha = (v_tin({v_env, V(0), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            V v_hy = (v_y0 - (v_ls * V(2.8)));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, L"目次"_v}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_ls * V(2.1))}, {L"track"_k, V(0.5)}, {L"align"_k, L"left"_v}, {L"x"_k, v_bx}, {L"y"_k, (v_hy - (v_ls * V(0.2)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_ha}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, L"CONTENTS"_v}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.85))}, {L"track"_k, V(0.3)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_bx + v_bw)}, {L"y"_k, v_hy}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ha}, {L"ghost"_k, V(false)}})});
            V v_le = (v_tin({v_env, V(0.05), V(0.6), v_E[L"inOutCubic"_k]}) * v_out);
            v_env.invoke(L"line"_k, {list({list({v_bx, (v_hy + (v_ls * V(1.4)))}), list({(v_bx + (v_bw * v_le)), (v_hy + (v_ls * V(1.4)))})}), v_sc[L"fg"_k], (v_lw * V(1.6)), V(1), V(false)});
            v_env.invoke(L"line"_k, {list({list({(v_bx + v_bw), ((v_y0 + v_blockH) + (v_ls * V(0.2)))}), list({((v_bx + v_bw) - (v_bw * v_le)), ((v_y0 + v_blockH) + (v_ls * V(0.2)))})}), v_sc[L"fg"_k], v_lw, V(0.7), V(false)});
            V v_off0 = (v_ctxRows ? v_cxH : V(0));
            V v_rowY = formula([=](Arguments args116) mutable -> V {
                V v_i = args116[0];
                return ((v_y0 + v_off0) + ((v_i + V(0.5)) * v_rowH));
            });
            V v_drawCtx = formula([=](Arguments args117) mutable -> V {
                V v_lab = args117[0];
                V v_pg = args117[1];
                V v_y = args117[2];
                V v_d = args117[3];
                V v_a = ((v_tin({v_env, v_d, V(0.4), v_E[L"outCubic"_k]}) * v_out) * V(0.45));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (v_lab + L"章"_v)}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_ls * V(1.1))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_bx + v_numW)}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_leader({v_env, ((v_bx + v_numW) + (v_ls * V(3.4))), ((v_bx + v_bw) - v_pgW), (v_y + (v_ls * V(0.3))), v_sc[L"sub"_k], v_a, (v_ls * V(0.55)), maximum({V(1), (v_ls * V(0.07))})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pg}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"align"_k, L"right"_v}, {L"x"_k, (v_bx + v_bw)}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                return {};
            });
            if(v_ctxRows){
                v_drawCtx({v_ctxRows[V(0)][V(0)], v_ctxRows[V(0)][V(1)], (v_y0 + (v_cxH * V(0.5))), V(0.05)});
            }
            v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args118) mutable -> V {
                V v_c = args118[0];
                V v_i = args118[1];
                V v_y = v_rowY({v_i});
                V v_isCur = V(v_i == v_cur);
                V v_a = (v_tin({v_env, (V(0.1) + (v_i * V(0.1))), V(0.5), v_E[L"outCubic"_k]}) * v_out);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad2({(v_i + V(1))})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(1.2))}, {L"align"_k, L"left"_v}, {L"x"_k, v_bx}, {L"y"_k, v_y}, {L"color"_k, (v_isCur ? v_sc[L"accent"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_r = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_bx + v_numW)}, {L"y"_k, v_y}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(3))}})});
                (v_bb = root[L"unionBB"_k]({v_bb, v_r}));
                V v_tx1 = (((v_bx + v_numW) + v_meas({v_c, v_p[L"font"_k], v_size, record({{L"track"_k, V(0.03)}})})[L"w"_k]) + (v_ls * V(0.8)));
                V v_lx1 = ((v_bx + v_bw) - v_pgW);
                v_leader({v_env, v_tx1, root[L"lerp"_k]({v_tx1, v_lx1, v_a}), (v_y + (v_size * V(0.3))), (v_isCur ? v_sc[L"accent"_k] : v_sc[L"sub"_k]), v_a, (v_ls * V(0.55)), maximum({V(1.2), (v_ls * V(0.08))})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pages[v_i]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(1.4))}, {L"align"_k, L"right"_v}, {L"x"_k, (v_bx + v_bw)}, {L"y"_k, v_y}, {L"color"_k, (v_isCur ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                if(v_isCur){
                    V v_ma = root[L"clamp"_k]({((v_a * V(2)) - V(0.4))});
                    if(V(v_p[L"mark"_k] == L"bar"_v)){
                        v_env.invoke(L"rect"_k, {(v_bx - (v_ls * V(1.1))), (v_y - (v_size * V(0.45))), (v_ls * V(0.35)), (v_size * V(0.9)), v_sc[L"accent"_k], v_ma, V(false)});
                    }else{
                        if(V(v_p[L"mark"_k] == L"tri"_v)){
                            v_env.invoke(L"poly"_k, {list({list({(v_bx - (v_ls * V(1.3))), (v_y - (v_ls * V(0.5)))}), list({(v_bx - (v_ls * V(0.4))), v_y}), list({(v_bx - (v_ls * V(1.3))), (v_y + (v_ls * V(0.5)))})}), v_sc[L"accent"_k], v_ma, V(false)});
                        }else{
                            v_env.invoke(L"circle"_k, {(v_bx - (v_ls * V(0.9))), v_y, (v_ls * V(0.3)), v_sc[L"accent"_k], V(nullptr), V(0), v_ma, V(false)});
                        }
                    }
                }
                return {};
            })});
            if(v_ctxRows){
                v_drawCtx({v_ctxRows[V(1)][V(0)], v_ctxRows[V(1)][V(1)], (((v_y0 + v_off0) + (v_k * v_rowH)) + (v_cxH * V(0.5))), (V(0.1) + (v_k * V(0.1)))});
            }
            return ([&](V t)->V{return bool(t) ? t : v_box({v_bx, v_y0, (v_bx + v_bw), (v_y0 + v_blockH)});})(v_bb);
        })}
    })});
    v_reg({L"footnote"_v, record({
        {L"name"_k, L"脚注"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"gloss"_v},
        {L"fits"_k, formula([=](Arguments args119) mutable -> V {
            V v_n = args119[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(22)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"blur"_k, V(1.3)}, {L"type"_k, V(1.3)}, {L"wipe"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args120) mutable -> V {
            V v_rng = args120[0];
            V v_cut = args120[1];
            V v_st = args120[2];
            V v_n = v_cut[L"n"_k];
            V v_k = (V(v_n <= V(3)) ? V(1) : (V(v_n <= V(8)) ? V(2) : V(3)));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v, L"serif"_v})})})}, {L"chunks"_k, v_splitK({v_cut[L"text"_k], v_k})}, {L"marks"_k, v_rng.invoke(L"pick"_k, {list({L"num"_v, L"kome"_v, L"star"_v})})}, {L"align"_k, v_rng.invoke(L"pick"_k, {list({L"left"_v, L"center"_v, L"left"_v})})}, {L"top"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args121) mutable -> V {
            V v_env = args121[0];
            V item122 = v_env;
            V v_W = item122[L"W"_k];
            V v_H = item122[L"H"_k];
            V v_sc = item122[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_chunks = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k] : list({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_k = v_chunks[L"length"_k];
            V v_latin = v_hasLatin({v_env[L"cut"_k][L"text"_k]});
            V v_t0 = v_chunks.invoke(L"join"_k, {(v_latin ? L" "_v : L""_v)});
            V v_mx = (v_W * V(0.09));
            V v_aw = (v_W - (v_mx * V(2)));
            V v_ls = v_smallSize({v_env});
            V v_notesH = (((v_k * v_ls) * V(1.95)) + (v_ls * V(2.2)));
            V v_areaTop = (v_H * V(0.12));
            V v_areaBot = ((v_H - v_notesH) - (v_H * V(0.1)));
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_aw * (v_port ? V(0.95) : V(0.88))), ((v_areaBot - v_areaTop) * V(0.8)), record({{L"lead"_k, V(1.25)}, {L"track"_k, V(0.03)}}), (v_port ? V(5) : V(3))});
            V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.17))});
            V v_left = V(v_p[L"align"_k] == L"left"_v);
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_left ? v_mx : (v_W / V(2)))}, {L"y"_k, ((v_areaTop + v_areaBot) / V(2))}, {L"align"_k, (v_left ? L"left"_v : L"center"_v)}, {L"lead"_k, V(1.25)}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            V v_gl = v_glyphPts({v_it});
            V v_markOf = formula([=](Arguments args123) mutable -> V {
                V v_i = args123[0];
                return (V(v_p[L"marks"_k] == L"num"_v) ? string((v_i + V(1))) : (V(v_p[L"marks"_k] == L"kome"_v) ? (L"※"_v + (v_i + V(1))) : (L"*"_v + (v_i + V(1)))));
            });
            V v_acc = V(0);
            V v_ms = maximum({(v_ls * V(1.05)), (v_size * V(0.3))});
            v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args124) mutable -> V {
                V v_c = args124[0];
                V v_i = args124[1];
                (v_acc += root[L"glyphCount"_k]({v_c}));
                V v_g = v_gl[minimum({(v_gl[L"length"_k] - V(1)), (v_acc - V(1))})];
                if(V(!v_g)){
                    return V{};
                }
                V v_t = (((v_env[L"cut"_k][L"inDur"_k] * V(0.7)) + V(0.12)) + (v_i * V(0.14)));
                V v_e = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_t) / V(0.25))}), V(2.2)}) * v_out);
                if(V(v_e <= V(0.01))){
                    return V{};
                }
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_markOf({v_i})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ms * v_e)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_g[L"x"_k] + (v_g[L"w"_k] * V(0.5)))}, {L"y"_k, (v_g[L"y"_k] - (v_size * V(0.42)))}, {L"color"_k, v_sc[L"accent"_k]}, {L"ghost"_k, V(false)}})});
                return {};
            })});
            V v_ny = (((v_H - v_notesH) - (v_H * V(0.04))) + v_ls);
            V v_re = (v_tin({v_env, (v_env[L"cut"_k][L"inDur"_k] * V(0.6)), V(0.5), v_E[L"inOutCubic"_k]}) * v_out);
            V v_rw = minimum({(v_aw * V(0.32)), (v_u * V(0.5))});
            v_env.invoke(L"line"_k, {list({list({v_mx, v_ny}), list({(v_mx + (v_rw * v_re)), v_ny})}), v_sc[L"fg"_k], maximum({V(1.2), (v_u * V(0.0018))}), V(0.9), V(false)});
            V v_nfs = (v_ls * V(1.15));
            v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args125) mutable -> V {
                V v_c = args125[0];
                V v_i = args125[1];
                V v_a = (v_tin({v_env, (((v_env[L"cut"_k][L"inDur"_k] * V(0.7)) + V(0.2)) + (v_i * V(0.12))), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_y = ((v_ny + (v_ls * V(1.5))) + ((v_i * v_ls) * V(1.95)));
                V v_rom = v_romaOfText({v_c});
                V v_note = (((v_flat({v_c}) + L"　"_v) + (v_rom ? v_rom : root[L"fmtTime"_k]({(v_env[L"cut"_k][L"start"_k] + ((v_env[L"cut"_k][L"dur"_k] * v_i) / v_k))}))) + (([&](V t)->V{return bool(t) ? V(v_strip({v_env[L"cut"_k][L"lineText"_k]}) != v_strip({v_env[L"cut"_k][L"text"_k]})) : t;})(([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"lineText"_k] : t;})(V(v_i == (v_k - V(1))))) ? (L"　／　"_v + v_flat({v_env[L"cut"_k][L"lineText"_k]}).invoke(L"slice"_k, {V(0), V(24)})) : L""_v));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_markOf({v_i})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_nfs}, {L"align"_k, L"left"_v}, {L"x"_k, (v_mx + ((V(1) - v_a) * v_ls))}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_note}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, v_nfs}, {L"track"_k, V(0.05)}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_mx + (v_ls * V(2.4))) + ((V(1) - v_a) * v_ls))}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                return {};
            })});
            V v_fa = (v_tin({v_env, V(0.2), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ((L"— "_v + v_pad3({((v_lineN({v_env}) * V(7)) + V(3))})) + L" —"_v)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.8))}, {L"track"_k, V(0.2)}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H - (v_H * V(0.045)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_fa * V(0.7))}, {L"ghost"_k, V(false)}})});
            if(v_p[L"top"_k]){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"NOTES  "_v + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.8))}, {L"track"_k, V(0.3)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_W - v_mx)}, {L"y"_k, (v_H * V(0.06))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_fa * V(0.7))}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"line"_k, {list({list({(v_W - v_mx), ((v_H * V(0.06)) + v_ls)}), list({((v_W - v_mx) - (v_rw * v_re)), ((v_H * V(0.06)) + v_ls)})}), v_sc[L"sub"_k], V(1), V(0.6), V(false)});
            }
            return v_bb;
        })}
    })});
    V v_PROOF_NOTES = record({{L"circle"_k, L"ママ"_v}, {L"wave"_k, L"強調"_v}, {L"box"_k, L"太字"_v}, {L"dots"_k, L"イキ"_v}});
    v_reg({L"proofread"_v, record({
        {L"name"_k, L"校正刷り"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"gloss"_v},
        {L"fits"_k, formula([=](Arguments args126) mutable -> V {
            V v_n = args126[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(20)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"type"_k, V(1.4)}, {L"blur"_k, V(1.2)}, {L"cut"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args127) mutable -> V {
            V v_rng = args127[0];
            V v_cut = args127[1];
            V v_st = args127[2];
            V v_all = list({L"circle"_v, L"wave"_v, L"box"_v, L"dots"_v});
            V v_first = v_rng.invoke(L"pick"_k, {list({L"circle"_v, L"circle"_v, L"box"_v})});
            V v_rest = v_all.invoke(L"filter"_k, {formula([&](Arguments args128) mutable -> V {
                V v_m = args128[0];
                return V(v_m != v_first);
            })});
            V v_marks = list({v_first, v_rng.invoke(L"pick"_k, {v_rest})});
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"serif"_v, L"display"_v})})})}, {L"pen"_k, (v_rng.invoke(L"chance"_k, {V(0.6)}) ? L"klee"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v})})}))}, {L"marks"_k, v_marks}, {L"stamp"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}, {L"tombo"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}, {L"g1"_k, v_rng.invoke(L"int"_k, {V(0), V(99)})}, {L"g2"_k, v_rng.invoke(L"int"_k, {V(0), V(99)})}, {L"rot"_k, v_rng.invoke(L"range"_k, {(-V(8)), V(8)})}});
        })},
        {L"render"_k, formula([=](Arguments args129) mutable -> V {
            V v_env = args129[0];
            V item130 = v_env;
            V v_W = item130[L"W"_k];
            V v_H = item130[L"H"_k];
            V v_sc = item130[L"sc"_k];
            V v_ctx = item130[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = (V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"pOut"_k] * V(1.15))})}));
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_aw = (v_W * (v_port ? V(0.7) : V(0.62)));
            V v_ah = (v_H * (v_port ? V(0.34) : V(0.4)));
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], v_aw, v_ah, record({{L"lead"_k, V(1.45)}, {L"track"_k, V(0.06)}}), (v_port ? V(5) : V(3))});
            V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.14))});
            V v_cx = ((v_W / V(2)) - (v_port ? V(0) : (v_W * V(0.06))));
            V v_cy = ((v_H / V(2)) + (v_port ? (v_H * V(0.02)) : V(0)));
            V v_it = record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"lead"_k, V(1.45)}, {L"track"_k, V(0.06)}, {L"color"_k, v_sc[L"fg"_k]}});
            V v_m = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"lead"_k, V(1.45)}, {L"track"_k, V(0.06)}})});
            V v_lw = maximum({V(1), (v_u * V(0.0014))});
            V v_pad = (v_size * V(0.75));
            V v_x0 = ((v_cx - (v_m[L"w"_k] / V(2))) - v_pad);
            V v_x1 = ((v_cx + (v_m[L"w"_k] / V(2))) + v_pad);
            V v_y0 = ((v_cy - (v_m[L"h"_k] / V(2))) - v_pad);
            V v_y1 = ((v_cy + (v_m[L"h"_k] / V(2))) + v_pad);
            if(v_p[L"tombo"_k]){
                V v_te = (v_tin({v_env, V(0), V(0.5), v_E[L"outCubic"_k]}) * v_out);
                v_tombo({v_env, v_x0, v_y0, v_x1, v_y1, (v_size * V(0.18)), ((v_size * V(0.55)) * v_te), v_sc[L"sub"_k], v_lw, (V(0.8) * v_te)});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, v_it});
            V v_pen = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]})});
            V v_gl = v_glyphPts({v_it});
            if(V(!v_gl[L"length"_k])){
                return v_bb;
            }
            V v_pw = maximum({V(2), (v_size * V(0.035))});
            V v_ns = maximum({(v_ls0({v_env}) * V(1.5)), (v_size * V(0.42))});
            V v_t1 = ((v_env[L"cut"_k][L"inDur"_k] * V(0.8)) + V(0.1));
            V v_nChunks = (([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"words"_k][L"length"_k] : t;})(v_env[L"cut"_k][L"words"_k]) ? v_env[L"cut"_k][L"words"_k] : list({v_t0}));
            V v_used = collection(V{});
            V v_pickGlyph = formula([=](Arguments args131) mutable -> V {
                V v_seed = args131[0];
                V v_pred = args131[1];
                V v_cand = v_gl.invoke(L"filter"_k, {formula([&](Arguments args132) mutable -> V {
                    V v_g = args132[0];
                    return ([&](V t)->V{return bool(t) ? V(!v_used.invoke(L"has"_k, {v_g[L"i"_k]})) : t;})(v_pred({v_g[L"ch"_k]}));
                })});
                V v_list = (v_cand[L"length"_k] ? v_cand : v_gl.invoke(L"filter"_k, {formula([&](Arguments args133) mutable -> V {
                    V v_g = args133[0];
                    return V(!v_used.invoke(L"has"_k, {v_g[L"i"_k]}));
                })}));
                V v_g = (v_list[L"length"_k] ? v_list[(v_seed % v_list[L"length"_k])] : v_gl[V(0)]);
                v_used.invoke(L"add"_k, {v_g[L"i"_k]});
                return v_g;
            });
            V v_noteSide = (v_port ? L"top"_v : L"right"_v);
            V v_marks = (V(v_gl[L"length"_k] <= V(4)) ? v_p[L"marks"_k].invoke(L"slice"_k, {V(0), V(1)}) : v_p[L"marks"_k]);
            v_marks.invoke(L"forEach"_k, {formula([&](Arguments args134) mutable -> V {
                V v_mk = args134[0];
                V v_mi = args134[1];
                V v_e = root[L"clamp"_k]({(((v_env[L"lt"_k] - v_t1) - (v_mi * V(0.35))) / V(0.45))});
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_a = v_out;
                V v_seed = (v_mi ? v_p[L"g2"_k] : v_p[L"g1"_k]);
                V v_anchor;
                if(V(v_mk == L"circle"_v)){
                    V v_g = v_pickGlyph({v_seed, formula([=](Arguments args135) mutable -> V {
                        V v_c = args135[0];
                        return ([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_c});})(root[L"isKanji"_k]({v_c}));
                    })});
                    V v_pts = v_penEllipse({v_g[L"x"_k], v_g[L"y"_k], (v_g[L"w"_k] * V(0.72)), (v_g[L"h"_k] * V(0.66)), v_seed});
                    v_env.invoke(L"polyPartial"_k, {v_pts, v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_e * V(1.6))})}), v_pen, v_pw, v_a, V(false)});
                    (v_anchor = list({(v_g[L"x"_k] + (v_g[L"w"_k] * V(0.5))), (v_g[L"y"_k] - (v_g[L"h"_k] * V(0.55)))}));
                }else{
                    if(([&](V t)->V{return bool(t) ? t : V(v_mk == L"dots"_v);})(([&](V t)->V{return bool(t) ? t : V(v_mk == L"wave"_v);})(V(v_mk == L"box"_v)))){
                        V v_g0 = v_pickGlyph({v_seed, formula([=](Arguments args136) mutable -> V {
                            V v_c = args136[0];
                            return V(!root[L"isPunct"_k]({v_c}));
                        })});
                        V v_want = maximum({V(2), minimum({V(4), root[L"glyphCount"_k]({([&](V t)->V{return bool(t) ? t : L""_v;})(v_nChunks[V(0)])})})});
                        V v_run = list({v_g0});
                        V sourceentry137 = v_gl;
                        for(V entry137 : sourceentry137.each()){
                            verifyBudget();
                            V v_g = entry137;
                            if(V(v_run[L"length"_k] >= v_want)){
                                break;
                            }
                            if(([&](V t)->V{return bool(t) ? V(v_g[L"i"_k] == (v_run[(v_run[L"length"_k] - V(1))][L"i"_k] + V(1))) : t;})(([&](V t)->V{return bool(t) ? V(!v_used.invoke(L"has"_k, {v_g[L"i"_k]})) : t;})(([&](V t)->V{return bool(t) ? V(v_g[L"li"_k] == v_g0[L"li"_k]) : t;})(V(v_g[L"i"_k] > v_run[(v_run[L"length"_k] - V(1))][L"i"_k]))))){
                                v_run.invoke(L"push"_k, {v_g});
                            }
                        }
                        v_run.invoke(L"forEach"_k, {formula([&](Arguments args138) mutable -> V {
                            V v_g = args138[0];
                            return v_used.invoke(L"add"_k, {v_g[L"i"_k]});
                        })});
                        V v_rx0 = minimum(flatten({v_run.invoke(L"map"_k, {formula([&](Arguments args139) mutable -> V {
                            V v_g = args139[0];
                            return (v_g[L"x"_k] - (v_g[L"w"_k] / V(2)));
                        })})}).items());
                        V v_rx1 = maximum(flatten({v_run.invoke(L"map"_k, {formula([&](Arguments args140) mutable -> V {
                            V v_g = args140[0];
                            return (v_g[L"x"_k] + (v_g[L"w"_k] / V(2)));
                        })})}).items());
                        V v_ry = v_g0[L"y"_k];
                        if(V(v_mk == L"box"_v)){
                            V v_q = (v_size * V(0.14));
                            v_env.invoke(L"polyPartial"_k, {list({list({(v_rx0 - v_q), (v_ry - (v_size * V(0.62)))}), list({(v_rx1 + v_q), (v_ry - (v_size * V(0.6)))}), list({(v_rx1 + (v_q * V(0.8))), (v_ry + (v_size * V(0.6)))}), list({(v_rx0 - (v_q * V(1.1))), (v_ry + (v_size * V(0.62)))}), list({(v_rx0 - v_q), (v_ry - (v_size * V(0.7)))})}), v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_e * V(1.5))})}), v_pen, v_pw, v_a, V(false)});
                            (v_anchor = list({(v_rx1 + v_q), (v_ry - (v_size * V(0.6)))}));
                        }else{
                            if(V(v_mk == L"wave"_v)){
                                V v_pts = list({});
                                V v_M = V(30);
                                V v_yy = (v_ry + (v_size * V(0.66)));
                                for(V v_i = V(0); V(v_i <= v_M); (v_i++)){
                                    verifyBudget();
                                    V v_xx = root[L"lerp"_k]({v_rx0, v_rx1, (v_i / v_M)});
                                    v_pts.invoke(L"push"_k, {list({v_xx, (v_yy + ((V(std::sin(((((v_i / v_M) * (v_rx1 - v_rx0)) / (v_size * V(0.18)))).number())) * v_size) * V(0.06)))})});
                                }
                                v_env.invoke(L"polyPartial"_k, {v_pts, v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_e * V(1.5))})}), v_pen, v_pw, v_a, V(false)});
                                (v_anchor = list({v_rx1, v_yy}));
                            }else{
                                V v_n2 = v_run[L"length"_k];
                                v_run.invoke(L"forEach"_k, {formula([&](Arguments args141) mutable -> V {
                                    V v_g = args141[0];
                                    V v_j = args141[1];
                                    V v_d = root[L"clamp"_k]({(((v_e * V(1.6)) * v_n2) - v_j)});
                                    if(V(v_d > V(0))){
                                        v_env.invoke(L"circle"_k, {v_g[L"x"_k], (v_ry + (v_size * V(0.7))), ((v_pw * V(1.2)) * v_d), v_pen, V(nullptr), V(0), v_a, V(false)});
                                    }
                                    return {};
                                })});
                                (v_anchor = list({v_rx1, (v_ry + (v_size * V(0.7)))}));
                            }
                        }
                    }
                }
                V v_note = ([&](V t)->V{return bool(t) ? t : L"ママ"_v;})(v_PROOF_NOTES[v_mk]);
                V v_le = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_e * V(1.4)) - V(0.4))})});
                if(([&](V t)->V{return bool(t) ? t : V(!v_anchor);})(V(v_le <= V(0)))){
                    return V{};
                }
                V v_nx;
                V v_ny;
                if(V(v_noteSide == L"right"_v)){
                    (v_nx = minimum({((v_W * V(0.93)) - (v_ns * V(2.2))), ((v_x1 + (v_size * V(0.7))) + ((v_mi * v_ns) * V(0.4)))}));
                    (v_ny = (v_y0 + (v_mi ? (v_m[L"h"_k] * V(0.7)) : (v_m[L"h"_k] * V(0.15)))));
                }else{
                    (v_nx = root[L"clamp"_k]({(v_anchor[V(0)] + (v_mi ? (v_ns * V(2)) : ((-v_ns) * V(2)))), (v_W * V(0.1)), (v_W * V(0.85))}));
                    (v_ny = ((v_y0 - (v_size * V(0.9))) - ((v_mi * v_ns) * V(1.6))));
                }
                V v_mxp = (V(v_noteSide == L"right"_v) ? list({root[L"lerp"_k]({v_anchor[V(0)], v_nx, V(0.5)}), (v_anchor[V(1)] - (v_size * V(0.25)))}) : list({v_anchor[V(0)], root[L"lerp"_k]({v_anchor[V(1)], v_ny, V(0.5)})}));
                V v_pts = list({v_anchor, v_mxp, list({(v_nx - (v_ns * V(0.2))), v_ny})});
                v_env.invoke(L"polyPartial"_k, {v_pts, v_le, v_pen, (v_pw * V(0.7)), v_a, V(false)});
                V v_na = root[L"clamp"_k]({((v_le - V(0.6)) / V(0.4))});
                if(V(v_na > V(0))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_note}, {L"font"_k, v_p[L"pen"_k]}, {L"size"_k, v_ns}, {L"align"_k, L"left"_v}, {L"x"_k, v_nx}, {L"y"_k, v_ny}, {L"rot"_k, (-V(4))}, {L"color"_k, v_pen}, {L"alpha"_k, (v_na * v_a)}, {L"ghost"_k, V(false)}})});
                }
                return {};
            })});
            if(v_p[L"stamp"_k]){
                V v_ts = ((v_env[L"cut"_k][L"inDur"_k] + V(0.55)) + (v_marks[L"length"_k] * V(0.25)));
                V v_x = ((v_env[L"lt"_k] - v_ts) / V(0.18));
                if(V(v_x > V(0))){
                    V v_S = maximum({(v_ls0({v_env}) * V(4.2)), (v_size * V(1.05))});
                    V v_sx = (v_port ? (v_W * V(0.78)) : minimum({((v_W * V(0.9)) - (v_S * V(0.6))), (v_x1 + (v_S * V(0.5)))}));
                    V v_sy = (v_port ? minimum({(v_H * V(0.88)), (v_y1 + (v_S * V(0.9)))}) : (v_y1 - (v_S * V(0.1))));
                    V v_k2 = root[L"lerp"_k]({V(1.5), V(1), v_E[L"outBack"_k]({root[L"clamp"_k]({v_x}), V(1.4)})});
                    V v_a = (root[L"clamp"_k]({(v_x * V(3))}) * v_out);
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_sx, v_sy});
                    v_ctx.invoke(L"rotate"_k, {(v_p[L"rot"_k] * root[L"DEG"_k])});
                    v_ctx.invoke(L"scale"_k, {v_k2, v_k2});
                    V v_w2 = (v_S * V(1.25));
                    V v_h2 = (v_S * V(0.72));
                    v_env.invoke(L"rrect"_k, {((-v_w2) / V(2)), ((-v_h2) / V(2)), v_w2, v_h2, (v_S * V(0.08)), V(nullptr), (v_a * V(0.9)), V(false), v_pen, maximum({V(2), (v_S * V(0.05))})});
                    v_env.invoke(L"rrect"_k, {(((-v_w2) / V(2)) + (v_S * V(0.07))), (((-v_h2) / V(2)) + (v_S * V(0.07))), (v_w2 - (v_S * V(0.14))), (v_h2 - (v_S * V(0.14))), (v_S * V(0.05)), V(nullptr), (v_a * V(0.9)), V(false), v_pen, maximum({V(1), (v_S * V(0.02))})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, L"校了"_v}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_S * V(0.36))}, {L"track"_k, V(0.2)}, {L"x"_k, V(0)}, {L"y"_k, ((-v_S) * V(0.06))}, {L"color"_k, v_pen}, {L"alpha"_k, (v_a * V(0.9))}, {L"ghost"_k, V(false)}})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_S * V(0.12))}, {L"x"_k, V(0)}, {L"y"_k, (v_S * V(0.2))}, {L"color"_k, v_pen}, {L"alpha"_k, (v_a * V(0.9))}, {L"ghost"_k, V(false)}})});
                    v_ctx.invoke(L"restore"_k);
                }
            }
            return v_bb;
        })}
    })});
    bindFormula(v_ls0, [=](Arguments args142) mutable -> V {
        V v_env = args142[0];
        return v_smallSize({v_env});
    });
    v_reg({L"numbered"_v, record({
        {L"name"_k, L"番号付き"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"pop"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"mixed"_v},
        {L"fits"_k, formula([=](Arguments args143) mutable -> V {
            V v_n = args143[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"slice"_k, V(1.3)}, {L"wipe"_k, V(1.3)}, {L"drop"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args144) mutable -> V {
            V v_rng = args144[0];
            V v_cut = args144[1];
            V v_st = args144[2];
            V v_n = v_cut[L"n"_k];
            V v_port = v_portOf({v_cut});
            V v_k = (V(v_n <= V(3)) ? minimum({V(3), v_n}) : (V(v_n <= V(7)) ? V(2) : (V(v_n <= V(12)) ? V(3) : V(4))));
            V v_chunks = (V(v_n <= V(3)) ? v_charUnits({v_cut[L"text"_k]}).invoke(L"slice"_k, {V(0), V(3)}) : v_splitK({v_cut[L"text"_k], v_k, v_k}));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"numFont"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"chunks"_k, v_chunks}, {L"variant"_k, (v_port ? v_rng.invoke(L"pick"_k, {list({L"rows"_v, L"rows"_v, L"behind"_v})}) : v_rng.invoke(L"pick"_k, {list({L"cols"_v, L"rows"_v, L"behind"_v})}))}, {L"num"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"accent"_v, L"dim"_v})})}, {L"label"_k, v_rng.invoke(L"pick"_k, {list({L"STEP"_v, L"PART"_v, L"No."_v, L"SCENE"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args145) mutable -> V {
            V v_env = args145[0];
            V item146 = v_env;
            V v_W = item146[L"W"_k];
            V v_H = item146[L"H"_k];
            V v_sc = item146[L"sc"_k];
            V v_ctx = item146[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_chunks = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k] : list({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_k = v_chunks[L"length"_k];
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_lw = maximum({V(1.2), (v_u * V(0.0018))});
            V v_numItem = formula([=](Arguments args147) mutable -> V {
                V v_i = args147[0];
                V v_size = args147[1];
                V v_x = args147[2];
                V v_y = args147[3];
                V v_align = args147[4];
                V v_big = args147[5];
                V v_it = record({{L"text"_k, v_pad2({(v_i + V(1))})}, {L"font"_k, v_p[L"numFont"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, v_align}, {L"track"_k, (-V(0.02))}, {L"ghost"_k, V(false)}});
                if(([&](V t)->V{return bool(t) ? t : v_big;})(V(v_p[L"num"_k] == L"outline"_v))){
                    assign({v_it, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.5), (v_size * (v_big ? V(0.008) : V(0.012)))})}, {L"strokeColor"_k, (V(v_p[L"num"_k] == L"accent"_v) ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_big ? V(0.55) : V(1))}})});
                }else{
                    if(V(v_p[L"num"_k] == L"accent"_v)){
                        (v_it.at(L"color"_k) = v_sc[L"accent"_k]);
                    }else{
                        (v_it.at(L"color"_k) = v_sc[L"sub"_k]);
                        (v_it.at(L"alpha"_k) = V(0.45));
                    }
                }
                return v_it;
            });
            V v_drawNum = formula([=](Arguments args148) mutable -> V {
                V v_it = args148[0];
                V v_i = args148[1];
                V v_clipBox = args148[2];
                V v_e = v_tin({v_env, (V(0.04) + (v_i * V(0.1))), V(0.55), v_E[L"outExpo"_k]});
                V v_o = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
                if(([&](V t)->V{return bool(t) ? t : V(v_o >= V(1));})(V(v_e <= V(0)))){
                    return V{};
                }
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_clipBox[V(0)], v_clipBox[V(1)], v_clipBox[V(2)], v_clipBox[V(3)]});
                v_ctx.invoke(L"clip"_k);
                v_env.invoke(L"draw"_k, {assign({record(), v_it, record({{L"y"_k, ((v_it[L"y"_k] + (((V(1) - v_e) * v_it[L"size"_k]) * V(1.1))) + ((v_o * v_it[L"size"_k]) * V(1.1)))}})})});
                v_ctx.invoke(L"restore"_k);
                return {};
            });
            V v_lab = formula([=](Arguments args149) mutable -> V {
                V v_i = args149[0];
                V v_x = args149[1];
                V v_y = args149[2];
                V v_align = args149[3];
                V v_a = args149[4];
                return v_env.invoke(L"draw"_k, {record({{L"text"_k, (V(v_p[L"label"_k] == L"No."_v) ? L"No."_v : v_p[L"label"_k])}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.85))}, {L"track"_k, V(0.3)}, {L"align"_k, v_align}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, (V(v_i == V(0)) ? v_sc[L"accent"_k] : v_sc[L"sub"_k])}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            });
            V v_bb = V(nullptr);
            if(([&](V t)->V{return bool(t) ? V(v_k <= V(3)) : t;})(([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_p[L"variant"_k] == L"cols"_v)))){
                V v_cw = ((v_W * V(0.86)) / v_k);
                V v_x0 = (v_W * V(0.07));
                V v_csize = minimum(flatten({v_chunks.invoke(L"map"_k, {formula([&](Arguments args150) mutable -> V {
                    V v_c = args150[0];
                    return root[L"fitSize"_k]({v_c, v_p[L"font"_k], (v_cw * V(0.86)), (v_H * V(0.3)), record({{L"track"_k, V(0.02)}})});
                })}), list({(v_u * V(0.2))})}).items());
                V v_nsz = minimum({(v_cw * V(0.42)), maximum({(v_csize * V(1.5)), (v_u * V(0.14))}), (v_H * V(0.3))});
                V v_top = (((v_H / V(2)) - (((v_nsz * V(1.05)) + (v_csize * V(1.4))) / V(2))) + v_ls);
                v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args151) mutable -> V {
                    V v_c = args151[0];
                    V v_i = args151[1];
                    V v_x = (v_x0 + (v_i * v_cw));
                    V v_re = (v_tin({v_env, (V(0.1) + (v_i * V(0.08))), V(0.6), v_E[L"inOutCubic"_k]}) * v_out);
                    if(V(v_i > V(0))){
                        v_env.invoke(L"line"_k, {list({list({v_x, ((v_H / V(2)) - ((v_H * V(0.28)) * v_re))}), list({v_x, ((v_H / V(2)) + ((v_H * V(0.28)) * v_re))})}), v_sc[L"sub"_k], v_lw, V(0.7), V(false)});
                    }
                    V v_xl = (v_x + (v_cw * V(0.07)));
                    v_lab({v_i, v_xl, (v_top - (v_ls * V(0.9))), L"left"_v, (v_tin({v_env, (V(0.1) + (v_i * V(0.1))), V(0.4), v_E[L"outCubic"_k]}) * v_out)});
                    v_drawNum({v_numItem({v_i, v_nsz, v_xl, (v_top + (v_nsz * V(0.5))), L"left"_v}), v_i, list({v_x, v_top, v_cw, (v_nsz * V(1.02))})});
                    v_env.invoke(L"line"_k, {list({list({v_xl, (v_top + (v_nsz * V(1.05)))}), list({(v_xl + ((v_cw * V(0.82)) * v_re)), (v_top + (v_nsz * V(1.05)))})}), v_sc[L"fg"_k], (v_lw * V(1.4)), V(1), V(false)});
                    (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_csize}, {L"x"_k, v_xl}, {L"y"_k, ((v_top + (v_nsz * V(1.05))) + (v_csize * V(0.85)))}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(3))}})})}));
                    return {};
                })});
                return v_bb;
            }
            if(V(v_p[L"variant"_k] == L"behind"_v)){
                V v_bw = (v_W * (v_port ? V(0.8) : V(0.66)));
                V v_rowH = ((v_H * (v_port ? V(0.66) : V(0.72))) / v_k);
                V v_csize = minimum(flatten({v_chunks.invoke(L"map"_k, {formula([&](Arguments args152) mutable -> V {
                    V v_c = args152[0];
                    return root[L"fitSize"_k]({v_c, v_p[L"font"_k], (v_bw * V(0.8)), (v_rowH * V(0.62)), record({{L"track"_k, V(0.02)}})});
                })}), list({(v_u * V(0.2))})}).items());
                v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args153) mutable -> V {
                    V v_c = args153[0];
                    V v_i = args153[1];
                    V v_y = ((v_H / V(2)) + ((v_i - ((v_k - V(1)) / V(2))) * v_rowH));
                    V v_sh = (V(v_k > V(1)) ? ((((v_i / (v_k - V(1))) - V(0.5)) * v_bw) * V(0.2)) : V(0));
                    V v_cm = v_meas({v_c, v_p[L"font"_k], v_csize, record({{L"track"_k, V(0.02)}})});
                    V v_x = (((v_W / V(2)) + v_sh) - (v_cm[L"w"_k] / V(2)));
                    V v_nsz = minimum({(v_rowH * V(1.02)), (v_u * V(0.5))});
                    V v_nw = v_meas({L"00"_v, v_p[L"numFont"_k], v_nsz})[L"w"_k];
                    V v_nx = root[L"clamp"_k]({(v_x + (minimum({v_cm[L"w"_k], v_nw}) * V(0.3))), ((v_W * V(0.04)) + (v_nw / V(2))), ((v_W * V(0.96)) - (v_nw / V(2)))});
                    v_drawNum({v_numItem({v_i, v_nsz, v_nx, v_y, L"center"_v, V(true)}), v_i, list({V(0), (v_y - (v_rowH * V(0.75))), v_W, (v_rowH * V(1.5))})});
                    (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_csize}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(3))}})})}));
                    return {};
                })});
                return v_bb;
            }
            V v_bw = (v_W * (v_port ? V(0.86) : V(0.7)));
            V v_bx = ((v_W - v_bw) / V(2));
            V v_rowH = minimum({((v_H * (v_port ? V(0.62) : V(0.72))) / v_k), (v_u * (v_port ? V(0.3) : V(0.34)))});
            V v_nsz = (v_rowH * (v_port ? V(0.56) : V(0.72)));
            V v_nW = (v_meas({L"00"_v, v_p[L"numFont"_k], v_nsz})[L"w"_k] + (v_nsz * V(0.3)));
            V v_csize = minimum(flatten({v_chunks.invoke(L"map"_k, {formula([&](Arguments args154) mutable -> V {
                V v_c = args154[0];
                return root[L"fitSize"_k]({v_c, v_p[L"font"_k], ((v_bw - v_nW) * V(0.96)), (v_rowH * V(0.6)), record({{L"track"_k, V(0.02)}})});
            })}), list({(v_u * V(0.2))})}).items());
            V v_y0 = ((v_H / V(2)) - ((v_k * v_rowH) / V(2)));
            v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args155) mutable -> V {
                V v_c = args155[0];
                V v_i = args155[1];
                V v_y = (v_y0 + ((v_i + V(0.5)) * v_rowH));
                V v_re = (v_tin({v_env, (V(0.06) + (v_i * V(0.08))), V(0.6), v_E[L"inOutCubic"_k]}) * v_out);
                v_env.invoke(L"line"_k, {list({list({v_bx, (v_y0 + ((v_i + V(1)) * v_rowH))}), list({(v_bx + (v_bw * v_re)), (v_y0 + ((v_i + V(1)) * v_rowH))})}), v_sc[L"sub"_k], v_lw, V(0.8), V(false)});
                if(V(v_i == V(0))){
                    v_env.invoke(L"line"_k, {list({list({(v_bx + v_bw), v_y0}), list({((v_bx + v_bw) - (v_bw * v_re)), v_y0})}), v_sc[L"fg"_k], (v_lw * V(1.6)), V(1), V(false)});
                }
                if(V(v_i == V(0))){
                    v_lab({V(0), (v_bx + v_bw), (v_y0 - (v_ls * V(0.9))), L"right"_v, (v_tin({v_env, V(0.1), V(0.4), v_E[L"outCubic"_k]}) * v_out)});
                }
                v_drawNum({v_numItem({v_i, v_nsz, v_bx, (v_y + (v_nsz * V(0.02))), L"left"_v}), v_i, list({(v_bx - V(2)), ((v_y - (v_rowH / V(2))) + V(2)), v_nW, (v_rowH - V(4))})});
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_csize}, {L"x"_k, (v_bx + v_nW)}, {L"y"_k, v_y}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(3))}})})}));
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"poster"_v, record({
        {L"name"_k, L"ポスター"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"huge"_v},
        {L"emph"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args156) mutable -> V {
            V v_n = args156[0];
            return V(v_n <= V(16));
        })},
        {L"enterBias"_k, record({{L"slice"_k, V(1.4)}, {L"stretch"_k, V(1.3)}, {L"wipe"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args157) mutable -> V {
            V v_rng = args157[0];
            V v_cut = args157[1];
            V v_st = args157[2];
            V v_n = v_cut[L"n"_k];
            V v_port = v_portOf({v_cut});
            V v_L = (V(v_n <= V(3)) ? V(1) : minimum({V(4), V(std::ceil(((v_n / (v_port ? V(3.2) : V(4.6)))).number()))}));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"lines"_k, v_splitK({v_cut[L"text"_k], v_L, v_L})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"stack"_v, L"stack"_v, L"block"_v, L"tate"_v})})}, {L"dot"_k, v_rng.invoke(L"chance"_k, {V(0.55)})}, {L"head"_k, v_rng.invoke(L"pick"_k, {list({L"LYRIC"_v, L"SIDE A"_v, L"VOL."_v, L"LIVE"_v, L"TOUR"_v})})}, {L"ang"_k, v_rng.invoke(L"pick"_k, {list({V(0), V(0), (-V(90))})})}});
        })},
        {L"render"_k, formula([=](Arguments args158) mutable -> V {
            V v_env = args158[0];
            V item159 = v_env;
            V v_W = item159[L"W"_k];
            V v_H = item159[L"H"_k];
            V v_sc = item159[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_mx = (v_W * V(0.07));
            V v_my = (v_H * V(0.07));
            V v_aw = (v_W - (v_mx * V(2)));
            V v_lines = (([&](V t)->V{return bool(t) ? v_p[L"lines"_k][L"length"_k] : t;})(v_p[L"lines"_k]) ? v_p[L"lines"_k] : list({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_latin = v_hasLatin({v_env[L"cut"_k][L"text"_k]});
            V v_credH = (v_ls * V(4.2));
            V v_topH = (v_ls * V(2));
            V v_y0 = ((v_my + v_topH) + (v_ls * V(0.6)));
            V v_y1 = (((v_H - v_my) - v_credH) - (v_ls * V(0.8)));
            V v_avH = (v_y1 - v_y0);
            V v_block = V(v_p[L"variant"_k] == L"block"_v);
            V v_tate = ([&](V t)->V{return bool(t) ? V(!v_latin) : t;})(V(v_p[L"variant"_k] == L"tate"_v));
            V v_plate = (v_block ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})}) : V(nullptr));
            V v_tc = (v_block ? v_onCol({v_sc, v_plate}) : v_sc[L"fg"_k]);
            V v_lw = maximum({V(1.2), (v_u * V(0.0016))});
            if(v_block){
                V v_e = (v_tin({v_env, V(0), V(0.5), v_E[L"inOutExpo"_k]}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                v_env.invoke(L"rect"_k, {V(0), V(0), v_W, ((v_y1 + (v_ls * V(0.4))) * v_e), v_plate, V(1), v_gIn({v_env})});
            }
            V v_ha = (v_tin({v_env, V(0.1), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_p[L"head"_k] + L"  "_v) + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.3)}, {L"align"_k, L"left"_v}, {L"x"_k, v_mx}, {L"y"_k, (v_my + (v_ls * V(0.5)))}, {L"color"_k, v_tc}, {L"alpha"_k, v_ha}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.2)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_mx + v_aw)}, {L"y"_k, (v_my + (v_ls * V(0.5)))}, {L"color"_k, v_tc}, {L"alpha"_k, v_ha}, {L"ghost"_k, V(false)}})});
            V v_re = (v_tin({v_env, V(0.05), V(0.6), v_E[L"inOutCubic"_k]}) * v_out);
            v_env.invoke(L"line"_k, {list({list({v_mx, (v_my + (v_ls * V(1.5)))}), list({(v_mx + (v_aw * v_re)), (v_my + (v_ls * V(1.5)))})}), v_tc, v_lw, V(0.8), V(false)});
            if(v_tate){
                if(V(!v_block)){
                    V v_t = v_strip({v_env[L"cut"_k][L"text"_k]});
                    V v_n = root[L"glyphCount"_k]({v_t});
                    V v_per = (v_port ? V(6) : V(5));
                    V v_kc = V(std::ceil(((v_n / v_per)).number()));
                    V v_mxG = minimum({v_per, V(std::ceil(((v_n / v_kc)).number()))});
                    V v_sz = minimum({(v_avH / (v_mxG * V(0.98))), ((v_aw * V(0.8)) / (v_kc * V(1.14)))});
                    V v_free = (v_aw - ((v_kc * v_sz) * V(1.14)));
                    V v_r = minimum({(v_avH * V(0.36)), (v_free * V(0.42))});
                    V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.05)) / V(0.45))}), V(1.3)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                    if(V(v_r > (v_u * V(0.06)))){
                        v_env.invoke(L"circle"_k, {(v_mx + (v_free * V(0.48))), (v_y0 + (v_avH / V(2))), (v_r * v_q), v_sc[L"accent"_k], V(nullptr), V(0), V(1), v_gIn({v_env})});
                    }
                }
            }else{
                if(([&](V t)->V{return bool(t) ? V(!v_block) : t;})(v_p[L"dot"_k])){
                    V v_r = (minimum({v_aw, v_avH}) * (v_port ? V(0.34) : V(0.3)));
                    V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.05)) / V(0.45))}), V(1.3)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                    v_env.invoke(L"circle"_k, {((v_mx + v_aw) - (v_r * V(0.9))), (v_y0 + (v_r * V(0.95))), (v_r * v_q), v_sc[L"accent"_k], V(nullptr), V(0), V(1), v_gIn({v_env})});
                }
            }
            V v_bb = V(nullptr);
            if(v_tate){
                V v_t = v_strip({v_env[L"cut"_k][L"text"_k]});
                V v_n = root[L"glyphCount"_k]({v_t});
                V v_per = (v_port ? V(6) : V(5));
                V v_cols = v_memo({((L"pt|"_v + v_t) + v_per), formula([=](Arguments ) mutable -> V {
                    return v_splitK({v_t, V(std::ceil(((v_n / v_per)).number())), V(std::ceil(((v_n / v_per)).number()))}).invoke(L"map"_k, {v_strip});
                })});
                V v_mxG = maximum(flatten({v_cols.invoke(L"map"_k, {formula([&](Arguments args161) mutable -> V {
                    V v_c = args161[0];
                    return root[L"glyphCount"_k]({v_c});
                })})}).items());
                V v_gap = V(0.14);
                V v_sz = minimum({(v_avH / (v_mxG * V(0.98))), ((v_aw * V(0.8)) / (v_cols[L"length"_k] * (V(1) + v_gap)))});
                V v_x = ((v_mx + v_aw) - (v_sz / V(2)));
                v_cols.invoke(L"forEach"_k, {formula([&](Arguments args162) mutable -> V {
                    V v_c = args162[0];
                    V v_i = args162[1];
                    (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_sz}, {L"x"_k, v_x}, {L"y"_k, (v_y0 + ((v_avH - ((v_mxG * v_sz) * V(0.98))) / V(2)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"track"_k, (-V(0.02))}, {L"color"_k, v_tc}, {L"mi"_k, (v_i * V(3))}})})}));
                    (v_x -= (v_sz * (V(1) + v_gap)));
                    return {};
                })});
            }else{
                V v_w1 = v_lines.invoke(L"map"_k, {formula([&](Arguments args163) mutable -> V {
                    V v_l = args163[0];
                    return (v_meas({v_l, v_p[L"font"_k], V(100), record({{L"track"_k, (-V(0.02))}})})[L"w"_k] / V(100));
                })});
                V v_sz = v_w1.invoke(L"map"_k, {formula([&](Arguments args164) mutable -> V {
                    V v_w = args164[0];
                    return (v_aw / maximum({V(0.5), v_w}));
                })});
                V v_tot = v_sz.invoke(L"reduce"_k, {formula([&](Arguments args165) mutable -> V {
                    V v_a = args165[0];
                    V v_b = args165[1];
                    return (v_a + (v_b * V(0.98)));
                }), V(0)});
                V v_f = minimum({V(1), (v_avH / v_tot)});
                (v_sz = v_sz.invoke(L"map"_k, {formula([&](Arguments args166) mutable -> V {
                    V v_v = args166[0];
                    return (v_v * v_f);
                })}));
                V v_th = v_sz.invoke(L"reduce"_k, {formula([&](Arguments args167) mutable -> V {
                    V v_a = args167[0];
                    V v_b = args167[1];
                    return (v_a + (v_b * V(0.98)));
                }), V(0)});
                V v_y = (v_y0 + ((v_avH - v_th) * (v_block ? V(1) : V(0.5))));
                v_lines.invoke(L"forEach"_k, {formula([&](Arguments args168) mutable -> V {
                    V v_l = args168[0];
                    V v_i = args168[1];
                    (v_y += (v_sz[v_i] * V(0.49)));
                    (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_l}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_sz[v_i]}, {L"x"_k, v_mx}, {L"y"_k, v_y}, {L"align"_k, L"left"_v}, {L"track"_k, (-V(0.02))}, {L"color"_k, v_tc}, {L"mi"_k, (v_i * V(3))}})})}));
                    (v_y += (v_sz[v_i] * V(0.49)));
                    return {};
                })});
            }
            V v_cy = ((v_H - v_my) - v_credH);
            V v_lw2 = maximum({V(4), (v_u * V(0.008))});
            v_env.invoke(L"rect"_k, {v_mx, v_cy, (v_aw * v_re), v_lw2, v_sc[L"fg"_k], V(1), V(false)});
            V v_cols3 = list({list({L"DATE"_v, root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})}), list({L"No."_v, ((v_lineNo({v_env}) + L" / "_v) + v_pad2({root[L"glyphCount"_k]({v_env[L"cut"_k][L"text"_k]})}))}), list({L"WORDS"_v, ([&](V t)->V{return bool(t) ? t : v_flat({v_env[L"cut"_k][L"text"_k]});})(([&](V t)->V{return bool(t) ? t : v_romajiOf({v_env});})(v_deckCopy({v_env})))})});
            V v_cw3 = (v_aw / V(3));
            v_cols3.invoke(L"forEach"_k, {formula([&](Arguments args169) mutable -> V {
                V item170 = args169[0];
                V v_k2 = item170[0u];
                V v_v = item170[1u];
                V v_i = args169[1];
                V v_a = (v_tin({v_env, (V(0.2) + (v_i * V(0.08))), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_x = (v_mx + (v_i * v_cw3));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_k2}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.8))}, {L"track"_k, V(0.3)}, {L"align"_k, L"left"_v}, {L"x"_k, v_x}, {L"y"_k, ((v_cy + v_lw2) + (v_ls * V(0.9)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_maxC = maximum({V(3), V(std::floor((((v_cw3 * V(0.9)) / (v_ls * (v_hasLatin({v_v}) ? V(0.62) : V(1.05))))).number()))});
                V v_vv = (V(flatten({v_v})[L"length"_k] > v_maxC) ? (flatten({v_v}).invoke(L"slice"_k, {V(0), (v_maxC - V(1))}).invoke(L"join"_k, {L""_v}) + L"…"_v) : v_v);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_vv}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_ls * V(1.05))}, {L"align"_k, L"left"_v}, {L"x"_k, v_x}, {L"y"_k, ((v_cy + v_lw2) + (v_ls * V(2.4)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                if(V(v_i > V(0))){
                    v_env.invoke(L"line"_k, {list({list({(v_x - (v_ls * V(0.5))), ((v_cy + v_lw2) + (v_ls * V(0.4)))}), list({(v_x - (v_ls * V(0.5))), ((v_cy + v_credH) - (v_ls * V(0.3)))})}), v_sc[L"sub"_k], v_lw, (V(0.6) * v_a), V(false)});
                }
                return {};
            })});
            return ([&](V t)->V{return bool(t) ? t : v_box({v_mx, v_y0, (v_mx + v_aw), v_y1});})(v_bb);
        })}
    })});
    v_reg({L"swissGrid"_v, record({
        {L"name"_k, L"スイスグリッド"_v},
        {L"tags"_k, list({L"graphic"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(1)},
        {L"ae"_k, L"mixed"_v},
        {L"fits"_k, formula([=](Arguments args171) mutable -> V {
            V v_n = args171[0];
            return V(v_n <= V(18));
        })},
        {L"enterBias"_k, record({{L"wipe"_k, V(1.4)}, {L"slice"_k, V(1.3)}, {L"cut"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args172) mutable -> V {
            V v_rng = args172[0];
            V v_cut = args172[1];
            V v_st = args172[2];
            V v_n = v_cut[L"n"_k];
            V v_k = (V(v_n <= V(4)) ? V(1) : (V(v_n <= V(9)) ? V(2) : V(3)));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"chunks"_k, v_splitK({v_cut[L"text"_k], v_k, v_k})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"a"_v, L"b"_v})})}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"circle"_v, L"square"_v, L"circle"_v, L"bar"_v})})}, {L"label"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args173) mutable -> V {
            V v_env = args173[0];
            V item174 = v_env;
            V v_W = item174[L"W"_k];
            V v_H = item174[L"H"_k];
            V v_sc = item174[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_cols = (v_port ? V(4) : V(6));
            V v_rows = (v_port ? V(8) : V(6));
            V v_m = (v_u * V(0.07));
            V v_gx0 = (v_m * V(1.35));
            V v_gx1 = (v_W - v_m);
            V v_gy0 = v_m;
            V v_gy1 = (v_H - v_m);
            V v_cw = ((v_gx1 - v_gx0) / v_cols);
            V v_rh = ((v_gy1 - v_gy0) / v_rows);
            V v_X = formula([=](Arguments args175) mutable -> V {
                V v_c = args175[0];
                return (v_gx0 + (v_c * v_cw));
            });
            V v_Y = formula([=](Arguments args176) mutable -> V {
                V v_r = args176[0];
                return (v_gy0 + (v_r * v_rh));
            });
            V v_lw = maximum({V(1), (v_u * V(0.0012))});
            for(V v_c = V(0); V(v_c <= v_cols); (v_c++)){
                verifyBudget();
                V v_e = (v_tin({v_env, (v_c * V(0.035)), V(0.55), v_E[L"inOutCubic"_k]}) * v_out);
                if(V(v_e > V(0))){
                    v_env.invoke(L"line"_k, {list({list({v_X({v_c}), v_gy0}), list({v_X({v_c}), (v_gy0 + ((v_gy1 - v_gy0) * v_e))})}), v_sc[L"sub"_k], v_lw, V(0.38), V(false)});
                }
            }
            for(V v_r = V(0); V(v_r <= v_rows); (v_r++)){
                verifyBudget();
                V v_e = (v_tin({v_env, (V(0.05) + (v_r * V(0.035))), V(0.55), v_E[L"inOutCubic"_k]}) * v_out);
                if(V(v_e > V(0))){
                    v_env.invoke(L"line"_k, {list({list({v_gx0, v_Y({v_r})}), list({(v_gx0 + ((v_gx1 - v_gx0) * v_e)), v_Y({v_r})})}), v_sc[L"sub"_k], v_lw, V(0.38), V(false)});
                }
            }
            V v_na = (v_tin({v_env, V(0.2), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            for(V v_c = V(0); V(v_c < v_cols); (v_c++)){
                verifyBudget();
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad2({(v_c + V(1))})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.7))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_X({v_c}) + (v_ls * V(0.3)))}, {L"y"_k, (v_gy0 - (v_ls * V(0.6)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_na * V(0.8))}, {L"ghost"_k, V(false)}})});
            }
            V v_chunks = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k] : list({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_k = v_chunks[L"length"_k];
            V v_half = V(std::ceil(((v_cols / V(2))).number()));
            V v_pl;
            if(V(v_k == V(1))){
                (v_pl = list({record({{L"c"_k, V(0)}, {L"r"_k, (v_port ? V(2) : V(1))}, {L"span"_k, v_cols}, {L"hr"_k, (v_port ? V(2.4) : V(2.6))}})}));
            }else{
                if(V(v_p[L"variant"_k] == L"a"_v)){
                    (v_pl = list({record({{L"c"_k, V(0)}, {L"r"_k, V(1)}, {L"span"_k, v_cols}, {L"hr"_k, (v_port ? V(2) : V(2.2))}}), record({{L"c"_k, (v_port ? V(1) : v_half)}, {L"r"_k, (v_rows - (V(v_k > V(2)) ? V(3) : V(2)))}, {L"span"_k, (v_cols - (v_port ? V(1) : v_half))}, {L"hr"_k, V(1)}}), record({{L"c"_k, (v_port ? V(1) : v_half)}, {L"r"_k, ((v_rows - V(2)) + (v_port ? V(0.2) : V(0.1)))}, {L"span"_k, (v_cols - (v_port ? V(1) : v_half))}, {L"hr"_k, V(1)}})}));
                }else{
                    (v_pl = list({V(0), V(1), V(2)}).invoke(L"map"_k, {formula([&](Arguments args177) mutable -> V {
                        V v_i = args177[0];
                        V v_c = round(((v_i * v_cols) / (v_k + (v_port ? V(1.5) : V(0.8)))));
                        return record({{L"c"_k, v_c}, {L"r"_k, ((v_port ? V(1) : V(0.6)) + ((v_i * (v_rows - V(1.6))) / v_k))}, {L"span"_k, (v_cols - v_c)}, {L"hr"_k, (v_port ? V(1.6) : V(1.4))}});
                    })}));
                }
            }
            V v_sizes = v_chunks.invoke(L"map"_k, {formula([&](Arguments args178) mutable -> V {
                V v_ch = args178[0];
                V v_i = args178[1];
                V v_q = v_pl[v_i];
                return minimum({root[L"fitSize"_k]({v_ch, v_p[L"font"_k], ((v_q[L"span"_k] * v_cw) - (v_cw * V(0.12))), ((v_q[L"hr"_k] * v_rh) * V(0.9)), record({{L"track"_k, (-V(0.01))}})}), (v_u * V(0.28))});
            })});
            if(([&](V t)->V{return bool(t) ? V(v_p[L"variant"_k] == L"a"_v) : t;})(V(v_k > V(1)))){
                for(V v_i = V(1); V(v_i < v_k); (v_i++)){
                    verifyBudget();
                    (v_sizes.at(v_i) = minimum({v_sizes[v_i], (v_sizes[V(0)] * V(0.6)), minimum(flatten({v_sizes.invoke(L"slice"_k, {V(1)})}).items())}));
                }
            }
            V v_boxes = list({});
            V v_bb = V(nullptr);
            v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args179) mutable -> V {
                V v_ch = args179[0];
                V v_i = args179[1];
                V v_q = v_pl[v_i];
                V v_sz = v_sizes[v_i];
                V v_x = (v_X({v_q[L"c"_k]}) + (v_cw * V(0.06)));
                V v_y = (v_Y({v_q[L"r"_k]}) + (v_sz * V(0.56)));
                V v_w = v_meas({v_ch, v_p[L"font"_k], v_sz, record({{L"track"_k, (-V(0.01))}})})[L"w"_k];
                v_boxes.invoke(L"push"_k, {list({v_x, v_Y({v_q[L"r"_k]}), (v_x + v_w), (v_Y({v_q[L"r"_k]}) + (v_sz * V(1.12)))})});
                V v_e = (v_tin({v_env, (V(0.12) + (v_i * V(0.1))), V(0.5), v_E[L"inOutCubic"_k]}) * v_out);
                v_env.invoke(L"rect"_k, {v_X({v_q[L"c"_k]}), (v_Y({v_q[L"r"_k]}) - maximum({V(3), (v_u * V(0.005))})), (minimum({(v_q[L"span"_k] * v_cw), (v_w + (v_cw * V(0.12)))}) * v_e), maximum({V(3), (v_u * V(0.005))}), v_sc[L"fg"_k], V(1), V(false)});
                (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_sz}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"align"_k, L"left"_v}, {L"track"_k, (-V(0.01))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(3))}})})}));
                return {};
            })});
            V v_cands = list({list({(v_cols - V(2)), (v_rows - V(2)), V(2)}), list({V(0), (v_rows - V(2)), V(2)}), list({(v_cols - V(2)), V(0), V(2)}), list({(v_cols - V(1)), (v_rows - V(1)), V(1)}), list({V(0), (v_rows - V(1)), V(1)}), list({(v_cols - V(1)), V(0), V(1)})});
            V v_free = v_cands.invoke(L"find"_k, {formula([&](Arguments args180) mutable -> V {
                V item181 = args180[0];
                V v_c = item181[0u];
                V v_r = item181[1u];
                V v_s2 = item181[2u];
                return V(!v_boxes.invoke(L"some"_k, {formula([&](Arguments args182) mutable -> V {
                    V v_b = args182[0];
                    return ([&](V t)->V{return bool(t) ? V(v_b[V(3)] > v_Y({v_r})) : t;})(([&](V t)->V{return bool(t) ? V(v_b[V(1)] < v_Y({(v_r + v_s2)})) : t;})(([&](V t)->V{return bool(t) ? V(v_b[V(2)] > v_X({v_c})) : t;})(V(v_b[V(0)] < v_X({(v_c + v_s2)})))));
                })}));
            })});
            if(v_free){
                V item183 = v_free;
                V v_c = item183[0u];
                V v_r = item183[1u];
                V v_s2 = item183[2u];
                V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.25)) / V(0.45))}), V(1.2)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                V v_bw2 = (v_s2 * v_cw);
                V v_bh2 = (v_s2 * v_rh);
                V v_cxs = (v_X({v_c}) + (v_bw2 / V(2)));
                V v_cys = (v_Y({v_r}) + (v_bh2 / V(2)));
                V v_R = (minimum({v_bw2, v_bh2}) * V(0.46));
                if(V(v_q > V(0))){
                    if(V(v_p[L"shape"_k] == L"circle"_v)){
                        v_env.invoke(L"circle"_k, {v_cxs, v_cys, (v_R * v_q), v_sc[L"accent"_k], V(nullptr), V(0), V(1), v_gIn({v_env})});
                    }else{
                        if(V(v_p[L"shape"_k] == L"square"_v)){
                            v_env.invoke(L"rect"_k, {(v_cxs - (v_R * v_q)), (v_cys - (v_R * v_q)), ((v_R * V(2)) * v_q), ((v_R * V(2)) * v_q), v_sc[L"accent"_k], V(1), v_gIn({v_env})});
                        }else{
                            v_env.invoke(L"rect"_k, {(v_X({v_c}) + (v_cw * V(0.06))), (v_cys - (v_rh * V(0.12))), ((v_bw2 - (v_cw * V(0.12))) * v_q), (v_rh * V(0.24)), v_sc[L"accent"_k], V(1), v_gIn({v_env})});
                        }
                    }
                }
            }
            if(v_p[L"label"_k]){
                V v_a = (v_tin({v_env, V(0.3), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (((L"JIZURA  ／  No."_v + v_lineNo({v_env})) + L"  ／  "_v) + root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.8))}, {L"track"_k, V(0.25)}, {L"x"_k, (v_m * V(0.62))}, {L"y"_k, ((v_gy0 + v_gy1) / V(2))}, {L"rot"_k, (-V(90))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"dictionary"_v, record({
        {L"name"_k, L"辞書"_v},
        {L"tags"_k, list({L"editorial"_v, L"calm"_v, L"emotional"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"gloss"_v},
        {L"fits"_k, formula([=](Arguments args184) mutable -> V {
            V v_n = args184[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"blur"_k, V(1.3)}, {L"type"_k, V(1.3)}, {L"wipe"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args185) mutable -> V {
            V v_rng = args185[0];
            V v_cut = args185[1];
            V v_st = args185[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"entry"_v, L"page"_v, L"page"_v})})}, {L"pos"_k, v_rng.invoke(L"pick"_k, {list({L"名"_v, L"連語"_v, L"感"_v, L"形動"_v, L"副"_v})})}, {L"page"_k, v_rng.invoke(L"int"_k, {V(120), V(1480)})}, {L"tabY"_k, v_rng.invoke(L"range"_k, {V(0.2), V(0.75)})}, {L"mark"_k, v_rng.invoke(L"pick"_k, {list({L"◆"_v, L"▼"_v, L"■"_v})})}, {L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(9999)})}});
        })},
        {L"render"_k, formula([=](Arguments args186) mutable -> V {
            V v_env = args186[0];
            V item187 = v_env;
            V v_W = item187[L"W"_k];
            V v_H = item187[L"H"_k];
            V v_sc = item187[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_page = V(v_p[L"variant"_k] == L"page"_v);
            V v_mx = (v_W * (v_port ? V(0.08) : V(0.1)));
            V v_aw = ((v_W - (v_mx * V(2))) - (v_port ? (v_W * V(0.04)) : (v_W * V(0.03))));
            V v_lw = maximum({V(1), (v_u * V(0.0014))});
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_aw * (v_port ? V(0.84) : V(0.72))), (v_H * (v_port ? V(0.26) : V(0.3))), record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.1)}}), (v_port ? V(3) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.17))});
            V v_m = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"track"_k, V(0.02)}, {L"lead"_k, V(1.1)}})});
            V v_hx = (v_mx + (v_size * V(0.62)));
            V v_hy = (v_H * (v_page ? V(0.44) : V(0.4)));
            V v_fs = root[L"clamp"_k]({(v_u * V(0.02)), V(11), V(24)});
            V v_lh = (v_fs * V(1.8));
            V v_src = (v_flat({([&](V t)->V{return bool(t) ? t : v_t0;})(v_env[L"cut"_k][L"lineText"_k])}) + (v_hasLatin({v_t0}) ? L" — "_v : L"。"_v));
            V v_ca = (v_tin({v_env, V(0), V(0.5), v_E[L"outCubic"_k]}) * v_out);
            V v_top = (((v_hy - (v_m[L"h"_k] / V(2))) - (v_size * V(0.55))) - (v_ls * V(1.6)));
            V v_defs = list({([&](V t)->V{return bool(t) ? t : ((L"歌詞 第"_v + v_kanjiNum({v_lineN({v_env})})) + L"行。"_v);})(v_deckCopy({v_env})), (((((root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]}) + L" ─ "_v) + root[L"fmtTime"_k]({v_env[L"cut"_k][L"end"_k]})) + L"　"_v) + root[L"glyphCount"_k]({v_t0})) + (v_hasLatin({v_t0}) ? L" chars"_v : L"字"_v))});
            V v_dfs = root[L"clamp"_k]({(v_u * V(0.028)), V(14), V(36)});
            V v_defTop = ((v_hy + (v_m[L"h"_k] / V(2))) + (v_size * V(0.45)));
            V v_defBot = ((v_defTop + ((v_defs[L"length"_k] * v_dfs) * V(1.7))) + v_dfs);
            if(v_page){
                V v_rowsA = maximum({V(0), V(std::floor((((v_top - (v_H * V(0.1))) / v_lh)).number()))});
                v_bodyRows({v_env, v_src, v_bodyF({v_env}), v_fs, v_mx, (v_top - (v_rowsA * v_lh)), v_aw, v_rowsA, v_lh, v_sc[L"sub"_k], (v_ca * V(0.4)), v_p[L"seed"_k], v_ca});
                V v_rowsB = maximum({V(0), V(std::floor(((((v_H * V(0.9)) - v_defBot) / v_lh)).number()))});
                v_bodyRows({v_env, v_src, v_bodyF({v_env}), v_fs, v_mx, (v_defBot + (v_lh * V(0.5))), v_aw, v_rowsB, v_lh, v_sc[L"sub"_k], (v_ca * V(0.4)), (v_p[L"seed"_k] + V(31)), v_ca});
                V v_he = (v_tin({v_env, (v_env[L"cut"_k][L"inDur"_k] * V(0.6)), V(0.5), v_E[L"inOutCubic"_k]}) * (V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"pOut"_k] * V(1.15))})})));
                if(V(v_he > V(0))){
                    V v_nL = v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v});
                    v_nL.invoke(L"forEach"_k, {formula([&](Arguments args188) mutable -> V {
                        V v_l = args188[0];
                        V v_i = args188[1];
                        V v_w = v_meas({v_l, v_p[L"font"_k], v_size, record({{L"track"_k, V(0.02)}})})[L"w"_k];
                        V v_ly = (v_hy + (((v_i - ((v_nL[L"length"_k] - V(1)) / V(2))) * v_size) * V(1.1)));
                        v_env.invoke(L"rect"_k, {(v_hx - (v_size * V(0.1))), (v_ly - (v_size * V(0.05))), ((v_w + (v_size * V(0.2))) * root[L"clamp"_k]({((v_he * v_nL[L"length"_k]) - v_i)})), (v_size * V(0.5)), v_sc[L"accent"_k], V(0.45), V(false)});
                        return {};
                    })});
                }
            }
            V v_ga = (v_tin({v_env, V(0.1), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad3({(v_p[L"page"_k] % V(1000))})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"align"_k, L"left"_v}, {L"x"_k, v_mx}, {L"y"_k, (v_H * V(0.055))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ga}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ((([&](V t)->V{return bool(t) ? t : L""_v;})(v_strip({v_t0})[V(0)]) + L"  ─  "_v) + ([&](V t)->V{return bool(t) ? t : v_flat({v_t0});})(v_romajiOf({v_env})).invoke(L"slice"_k, {V(0), V(14)}))}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, v_ls}, {L"align"_k, L"right"_v}, {L"x"_k, (v_mx + v_aw)}, {L"y"_k, (v_H * V(0.055))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ga}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"line"_k, {list({list({v_mx, ((v_H * V(0.055)) + (v_ls * V(0.9)))}), list({(v_mx + (v_aw * v_ga)), ((v_H * V(0.055)) + (v_ls * V(0.9)))})}), v_sc[L"sub"_k], v_lw, V(0.6), V(false)});
            V v_fa = (v_tin({v_env, V(0.05), V(0.35), v_E[L"outCubic"_k]}) * v_out);
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"mark"_k]}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_size * V(0.32))}, {L"x"_k, v_mx}, {L"y"_k, ((v_hy - (v_m[L"h"_k] / V(2))) + (v_size * V(0.5)))}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
            V v_rom = v_romajiOf({v_env});
            if(v_rom){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_rom.invoke(L"toLowerCase"_k)}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_ls * V(1.2))}, {L"track"_k, V(0.15)}, {L"align"_k, L"left"_v}, {L"x"_k, v_hx}, {L"y"_k, ((v_hy - (v_m[L"h"_k] / V(2))) - (v_ls * V(1.2)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_hx}, {L"y"_k, v_hy}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.02)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_sc[L"fg"_k]}})});
            V v_lastL = v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v}).invoke(L"pop"_k);
            V v_lastW = v_meas({v_lastL, v_p[L"font"_k], v_size, record({{L"track"_k, V(0.02)}})})[L"w"_k];
            V v_ly = (v_hy + ((((v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v})[L"length"_k] - V(1)) / V(2)) * v_size) * V(1.1)));
            V v_pa = (v_tin({v_env, (v_env[L"cut"_k][L"inDur"_k] * V(0.7)), V(0.35), v_E[L"outBack"_k]}) * v_out);
            if(V(v_pa > V(0.01))){
                V v_pw = (v_ls * ((v_p[L"pos"_k][L"length"_k] * V(1.25)) + V(0.9)));
                V v_px = minimum({((v_hx + v_lastW) + (v_size * V(0.3))), ((v_W - v_mx) - v_pw)});
                V v_pyy = (v_ly + (V(((v_hx + v_lastW) + (v_size * V(0.3))) > ((v_W - v_mx) - v_pw)) ? (v_size * V(0.75)) : V(0)));
                v_env.invoke(L"rrect"_k, {v_px, (v_pyy - (v_ls * V(0.85))), v_pw, (v_ls * V(1.7)), (v_ls * V(0.3)), V(nullptr), root[L"clamp"_k]({v_pa}), V(false), v_sc[L"fg"_k], (v_lw * V(1.4))});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"pos"_k]}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_ls * V(1.1))}, {L"x"_k, (v_px + (v_pw / V(2)))}, {L"y"_k, v_pyy}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, root[L"clamp"_k]({v_pa})}, {L"ghost"_k, V(false)}})});
            }
            v_defs.invoke(L"forEach"_k, {formula([&](Arguments args189) mutable -> V {
                V v_d = args189[0];
                V v_i = args189[1];
                V v_a = (v_tin({v_env, (((v_env[L"cut"_k][L"inDur"_k] * V(0.8)) + V(0.1)) + (v_i * V(0.12))), V(0.4), v_E[L"outCubic"_k]}) * v_out);
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_y = ((v_defTop + (v_dfs * V(0.8))) + ((v_i * v_dfs) * V(1.7)));
                v_env.invoke(L"circle"_k, {(v_hx + (v_dfs * V(0.45))), v_y, (v_dfs * V(0.48)), v_sc[L"fg"_k], V(nullptr), V(0), v_a, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, string((v_i + V(1)))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_dfs * V(0.62))}, {L"x"_k, (v_hx + (v_dfs * V(0.45)))}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"bg"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_maxC = maximum({V(4), V(std::floor((((v_aw - (v_dfs * V(2))) / (v_dfs * (v_hasLatin({v_d}) ? V(0.55) : V(1.02))))).number()))});
                V v_dd = (V(flatten({v_d})[L"length"_k] > v_maxC) ? (flatten({v_d}).invoke(L"slice"_k, {V(0), (v_maxC - V(1))}).invoke(L"join"_k, {L""_v}) + L"…"_v) : v_d);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_dd}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, v_dfs}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_hx + (v_dfs * V(1.4))) + ((V(1) - v_a) * v_dfs))}, {L"y"_k, v_y}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                return {};
            })});
            V v_tq = (v_tin({v_env, V(0.15), V(0.5), v_E[L"outExpo"_k]}) * v_out);
            if(V(v_tq > V(0.01))){
                V v_tw = (v_u * V(0.075));
                V v_th = (v_u * V(0.16));
                V v_ty = ((v_H * V(0.1)) + (((v_H * V(0.8)) - v_th) * v_p[L"tabY"_k]));
                V v_tabC = v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})});
                v_env.invoke(L"line"_k, {list({list({(v_W - (v_tw * V(1.05))), (v_H * V(0.04))}), list({(v_W - (v_tw * V(1.05))), (v_H * V(0.96))})}), v_sc[L"sub"_k], v_lw, (V(0.35) * v_tq), V(false)});
                v_env.invoke(L"rect"_k, {(v_W - (v_tw * v_tq)), v_ty, (v_tw + V(2)), v_th, v_tabC, V(1), V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ([&](V t)->V{return bool(t) ? t : L""_v;})(v_strip({v_t0})[V(0)])}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_tw * V(0.62))}, {L"x"_k, ((v_W - (v_tw * v_tq)) + (v_tw * V(0.5)))}, {L"y"_k, (v_ty + (v_th / V(2)))}, {L"color"_k, v_onCol({v_sc, v_tabC})}, {L"ghost"_k, V(false)}})});
            }
            return v_bb;
        })}
    })});
    V v_slotsOf = formula([=](Arguments args190) mutable -> V {
        V v_t = args190[0];
        return flatten({string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"[\\s　]+", L"g"), L" "_v})});
    });
    V v_emaPts = formula([=](Arguments args191) mutable -> V {
        V v_w = args191[0];
        V v_h = args191[1];
        V v_r = (v_h * V(0.26));
        return list({list({((-v_w) / V(2)), (((-v_h) / V(2)) + v_r)}), list({V(0), ((-v_h) / V(2))}), list({(v_w / V(2)), (((-v_h) / V(2)) + v_r)}), list({(v_w / V(2)), (v_h / V(2))}), list({((-v_w) / V(2)), (v_h / V(2))})});
    });
    v_reg({L"ema"_v, record({
        {L"name"_k, L"絵馬"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"labels"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args192) mutable -> V {
            V v_n = args192[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"blur"_k, V(1.3)}, {L"cut"_k, V(1.3)}, {L"type"_k, V(1.3)}, {L"slice"_k, V(0.5)}, {L"stretch"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args193) mutable -> V {
            V v_rng = args193[0];
            V v_cut = args193[1];
            V v_st = args193[2];
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.55)}) ? v_rng.invoke(L"pick"_k, {list({L"klee"_v, L"brush"_v})}) : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})}))}, {L"vert"_k, ([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.5)}) : t;})(V(!v_hasLatin({v_cut[L"text"_k]})))}, {L"emblem"_k, v_rng.invoke(L"pick"_k, {list({L"sun"_v, L"wave"_v, L"mount"_v, L"knot"_v})})}, {L"swing"_k, ([&]()->V{V before81884=v_rng.invoke(L"range"_k, {V(12), V(20)});return before81884 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"back"_k, from(record({{L"length"_k, V(7)}}), formula([=](Arguments ) mutable -> V {
                return list({v_rng.invoke(L"range"_k, {(-V(1)), V(1)}), v_rng.invoke(L"range"_k, {(-V(8)), V(8)}), v_rng.invoke(L"range"_k, {V(0.8), V(1.05)}), v_rng.invoke(L"int"_k, {V(0), V(99)})});
            }))}});
        })},
        {L"render"_k, formula([=](Arguments args195) mutable -> V {
            V v_env = args195[0];
            V item196 = v_env;
            V v_W = item196[L"W"_k];
            V v_H = item196[L"H"_k];
            V v_sc = item196[L"sc"_k];
            V v_ctx = item196[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_C = v_card({v_sc});
            V v_wood = root[L"mix"_k]({v_C[L"fill"_k], v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"sub"_k]}), v_C[L"fill"_k], V(1.3)}), V(0.16)});
            V v_woodD = root[L"mix"_k]({v_wood, v_darkest({v_sc}), V(0.35)});
            V v_ink = v_onCol({v_sc, v_wood});
            V v_cord = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}), v_wood, V(1.6)});
            V v_hw = (v_port ? (v_W * V(0.8)) : minimum({(v_W * V(0.52)), (v_H * V(0.9))}));
            V v_hh = (v_hw * V(0.7));
            V v_cordL = (v_H * (v_port ? V(0.06) : V(0.08)));
            V v_rackY = (v_port ? (((v_H / V(2)) - v_cordL) - (v_hh * V(0.55))) : (v_H * V(0.13)));
            V v_re = (v_tin({v_env, V(0), V(0.45), v_E[L"outCubic"_k]}) * v_out);
            v_env.invoke(L"rect"_k, {(v_W * V(0.04)), (v_rackY - (v_u * V(0.012))), ((v_W * V(0.92)) * v_re), (v_u * V(0.024)), v_woodD, V(1), V(false)});
            V v_nb = (v_port ? V(4) : V(7));
            V v_bw = (v_port ? (v_W * V(0.22)) : minimum({(v_W * V(0.12)), (v_H * V(0.22))}));
            V v_bh = (v_bw * V(0.72));
            for(V v_i = V(0); V(v_i < v_nb); (v_i++)){
                verifyBudget();
                V v_b = v_p[L"back"_k][(v_i % v_p[L"back"_k][L"length"_k])];
                V v_x = ((v_W * (V(0.08) + ((V(0.84) * (v_i + V(0.5))) / v_nb))) + ((v_b[V(0)] * v_bw) * V(0.12)));
                V v_t1 = (V(0.02) + (v_i * V(0.03)));
                V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_t1) / V(0.4))}), V(1.2)});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_sw = (v_b[V(1)] + (V(std::sin((((v_env[L"ltb"_k] * V(1.1)) + v_i)).number())) * V(1.2)));
                V v_k2 = v_b[V(2)];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_rackY});
                v_ctx.invoke(L"rotate"_k, {(v_sw * root[L"DEG"_k])});
                v_ctx.invoke(L"translate"_k, {V(0), (((v_bh * V(0.55)) * v_k2) + (v_bh * V(0.2)))});
                V v_a = ((root[L"clamp"_k]({(v_e * V(2))}) * v_out) * V(0.8));
                v_env.invoke(L"line"_k, {list({list({((-v_bw) * V(0.08)), (((((-v_bh) * V(0.55)) * v_k2) - (v_bh * V(0.2))) + V(2))}), list({V(0), (((-v_bh) * V(0.3)) * v_k2)}), list({(v_bw * V(0.08)), (((((-v_bh) * V(0.55)) * v_k2) - (v_bh * V(0.2))) + V(2))})}), v_cord, maximum({V(1.5), (v_u * V(0.002))}), v_a, V(false)});
                V v_pts = v_emaPts({(v_bw * v_k2), (v_bh * v_k2)});
                v_env.invoke(L"poly"_k, {v_pts, root[L"mix"_k]({v_wood, v_sc[L"bg"_k], V(0.35)}), v_a, V(false)});
                v_env.invoke(L"line"_k, {v_closeLoop({v_pts}), v_woodD, maximum({V(1), (v_u * V(0.0016))}), v_a, V(false)});
                v_greek({v_env, (((-v_bw) * v_k2) * V(0.34)), (((-v_bh) * v_k2) * V(0.05)), ((v_bw * v_k2) * V(0.68)), ((v_bh * v_k2) * V(0.4)), ((v_bh * v_k2) * V(0.13)), v_ink, (v_a * V(0.35)), v_b[V(3)]});
                v_ctx.invoke(L"restore"_k);
            }
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_hx = (v_W / V(2));
            V v_td = maximum({V(0), (v_env[L"lt"_k] - V(0.08))});
            V v_drop = (((V(1) - v_E[L"outBack"_k]({root[L"clamp"_k]({(v_td / V(0.45))}), V(1.3)})) * (-v_H)) * V(0.5));
            V v_ang = (((((v_p[L"swing"_k] * V(std::exp((((-v_td) * V(2.6))).number()))) * V(std::cos(((v_td * V(6))).number()))) * root[L"clamp"_k]({(v_td / V(0.1))})) + (V(std::sin(((v_env[L"ltb"_k] * V(0.9))).number())) * V(0.8))) + (v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * v_p[L"swing"_k]));
            V v_ha = (root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.12))}) * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.5)) / V(0.5))})));
            if(V(v_ha <= V(0.01))){
                return V(nullptr);
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_hx, (v_rackY + v_drop)});
            v_ctx.invoke(L"rotate"_k, {(v_ang * root[L"DEG"_k])});
            v_env.invoke(L"line"_k, {list({list({V(0), V(0)}), list({((-v_hw) * V(0.06)), v_cordL}), list({V(0), (v_cordL + (v_hh * V(0.1)))}), list({(v_hw * V(0.06)), v_cordL}), list({V(0), V(0)})}), v_cord, maximum({V(2), (v_u * V(0.003))}), v_ha, V(false)});
            v_ctx.invoke(L"translate"_k, {V(0), (v_cordL + (v_hh * V(0.5)))});
            V v_pts = v_emaPts({v_hw, v_hh});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_u * V(0.01)), (v_u * V(0.014))});
                v_env.invoke(L"poly"_k, {v_pts, root[L"rgba"_k]({v_darkest({v_sc}), (V(root[L"lum"_k]({v_sc[L"bg"_k]}) > V(0.5)) ? V(0.22) : V(0.5))}), v_ha, V(false)});
                v_ctx.invoke(L"restore"_k);
            }
            v_env.invoke(L"poly"_k, {v_pts, v_wood, v_ha, V(false)});
            V v_r = (v_hh * V(0.26));
            v_env.invoke(L"line"_k, {list({list({((-v_hw) / V(2)), (((-v_hh) / V(2)) + v_r)}), list({V(0), ((-v_hh) / V(2))}), list({(v_hw / V(2)), (((-v_hh) / V(2)) + v_r)})}), v_woodD, maximum({V(4), (v_hh * V(0.05))}), v_ha, V(false)});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = (v_ha * V(0.12)));
                (v_ctx.at(L"strokeStyle"_k) = v_woodD);
                (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_u * V(0.0015))}));
                v_ctx.invoke(L"beginPath"_k);
                for(V v_i = V(0); V(v_i < V(7)); (v_i++)){
                    verifyBudget();
                    V v_y = ((((-v_hh) / V(2)) + v_r) + (((v_hh - v_r) * (v_i + V(0.5))) / V(7)));
                    v_ctx.invoke(L"moveTo"_k, {(((-v_hw) / V(2)) + V(4)), v_y});
                    v_ctx.invoke(L"bezierCurveTo"_k, {((-v_hw) * V(0.2)), (v_y + ((v_hh * V(0.02)) * V(std::sin((v_i).number())))), (v_hw * V(0.2)), (v_y - (v_hh * V(0.02))), ((v_hw / V(2)) - V(4)), (v_y + (v_hh * V(0.01)))});
                }
                v_ctx.invoke(L"stroke"_k);
                v_ctx.invoke(L"restore"_k);
            }
            v_env.invoke(L"circle"_k, {V(0), (((-v_hh) / V(2)) + (v_hh * V(0.1))), (v_hh * V(0.035)), v_sc[L"bg"_k], v_woodD, V(1.5), v_ha, V(false)});
            V v_ey = (((-v_hh) / V(2)) + (v_r * V(1.05)));
            V v_es = (v_hh * V(0.1));
            V v_emb = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_ink}), v_wood, V(1.8)});
            if(V(v_p[L"emblem"_k] == L"sun"_v)){
                v_env.invoke(L"circle"_k, {((-v_hw) * V(0.3)), v_ey, v_es, v_emb, V(nullptr), V(0), v_ha, V(false)});
            }else{
                if(V(v_p[L"emblem"_k] == L"wave"_v)){
                    for(V v_j = V(0); V(v_j < V(2)); (v_j++)){
                        verifyBudget();
                        V v_pp = list({});
                        for(V v_i = V(0); V(v_i <= V(12)); (v_i++)){
                            verifyBudget();
                            v_pp.invoke(L"push"_k, {list({(((-v_hw) * V(0.38)) + (((v_hw * V(0.16)) * v_i) / V(12))), ((v_ey + ((v_j * v_es) * V(0.7))) + ((V(std::sin((((v_i / V(12)) * root[L"TAU"_k])).number())) * v_es) * V(0.25)))})});
                        }
                        v_env.invoke(L"line"_k, {v_pp, v_emb, maximum({V(2), (v_es * V(0.18))}), v_ha, V(false)});
                    }
                }else{
                    if(V(v_p[L"emblem"_k] == L"mount"_v)){
                        v_env.invoke(L"poly"_k, {list({list({((-v_hw) * V(0.4)), (v_ey + (v_es * V(0.7)))}), list({((-v_hw) * V(0.3)), (v_ey - (v_es * V(0.8)))}), list({((-v_hw) * V(0.2)), (v_ey + (v_es * V(0.7)))})}), v_emb, v_ha, V(false)});
                    }else{
                        v_env.invoke(L"circle"_k, {((-v_hw) * V(0.32)), v_ey, (v_es * V(0.6)), V(nullptr), v_emb, maximum({V(2), (v_es * V(0.2))}), v_ha, V(false)});
                        v_env.invoke(L"circle"_k, {((-v_hw) * V(0.26)), v_ey, (v_es * V(0.6)), V(nullptr), v_emb, maximum({V(2), (v_es * V(0.2))}), v_ha, V(false)});
                    }
                }
            }
            v_env.invoke(L"draw"_k, {record({{L"text"_k, L"奉納"_v}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_es * V(1.1))}, {L"track"_k, V(0.3)}, {L"x"_k, (v_hw * V(0.3))}, {L"y"_k, v_ey}, {L"color"_k, v_ink}, {L"alpha"_k, (v_ha * V(0.8))}, {L"ghost"_k, V(false)}})});
            V v_ax = ((-v_hw) * V(0.42));
            V v_aw = (v_hw * V(0.84));
            V v_ay = (((-v_hh) / V(2)) + (v_r * V(1.6)));
            V v_ah = (((v_hh / V(2)) - v_ay) - (v_hh * V(0.14)));
            V v_bb;
            if(v_p[L"vert"_k]){
                V v_fb = v_fitBlock({v_vtext({v_t0}), v_p[L"font"_k], v_aw, v_ah, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.04)}}), V(3)});
                V v_size = minimum({v_fb[L"size"_k], (v_hh * V(0.34))});
                V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.04)}})});
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, (v_ay + ((v_ah - v_mm[L"h"_k]) / V(2)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.04)}, {L"rot"_k, V(1.5)}, {L"color"_k, v_ink}, {L"noHold"_k, V(true)}, {L"plain"_k, V(true)}, {L"mi"_k, v_miAt({v_env, V(0.35)})}})}));
            }else{
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], v_aw, v_ah, record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), V(3)});
                V v_size = minimum({v_fb[L"size"_k], (v_hh * V(0.3))});
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, (v_ay + (v_ah / V(2)))}, {L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}, {L"rot"_k, (-V(1.5))}, {L"color"_k, v_ink}, {L"noHold"_k, V(true)}, {L"plain"_k, V(true)}, {L"mi"_k, v_miAt({v_env, V(0.35)})}})}));
            }
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (((L"No."_v + v_lineNo({v_env})) + L"  "_v) + root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.8))}, {L"track"_k, V(0.15)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_hw * V(0.44))}, {L"y"_k, (v_hh * V(0.42))}, {L"color"_k, v_ink}, {L"alpha"_k, (v_ha * V(0.6))}, {L"ghost"_k, V(false)}})});
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({(v_hx - (v_hw / V(2))), (v_rackY + v_cordL), (v_hx + (v_hw / V(2))), ((v_rackY + v_cordL) + v_hh)}) : V(nullptr));
        })}
    })});
    v_reg({L"ransom"_v, record({
        {L"name"_k, L"切り抜き文字"_v},
        {L"tags"_k, list({L"pop"_v, L"glitch"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"labels"_v},
        {L"treat"_k, V(false)},
        {L"fits"_k, formula([=](Arguments args197) mutable -> V {
            V v_n = args197[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(2)}, {L"pop"_k, V(1.5)}, {L"drop"_k, V(1.3)}, {L"blur"_k, V(0.4)}, {L"wipe"_k, V(0.4)}, {L"slice"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args198) mutable -> V {
            V v_rng = args198[0];
            V v_cut = args198[1];
            V v_st = args198[2];
            V v_fonts = flatten({collection(v_fontsOf({v_st, list({L"display"_v, L"serif"_v, L"body"_v})}).invoke(L"concat"_k, {v_fontsOf({v_st, list({L"mono"_v})}), list({L"mincho_black"_v, L"gothic_black"_v, L"pop"_v, L"dot"_v, L"brush"_v}).invoke(L"filter"_k, {formula([&](Arguments args199) mutable -> V {
                V v_f = args199[0];
                return ([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.35)}) : t;})(root[L"FONTS"_k][v_f]);
            })})}))});
            V v_units = v_slotsOf({v_cut[L"text"_k]});
            return record({{L"fonts"_k, v_fonts}, {L"look"_k, v_units.invoke(L"map"_k, {formula([&](Arguments ) mutable -> V {
                return list({v_rng.invoke(L"int"_k, {V(0), (v_fonts[L"length"_k] - V(1))}), v_rng.invoke(L"int"_k, {V(0), V(5)}), v_rng.invoke(L"range"_k, {(-V(9)), V(9)}), v_rng.invoke(L"range"_k, {V(0.84), V(1.16)}), v_rng.invoke(L"range"_k, {(-V(0.1)), V(0.1)}), v_rng.invoke(L"int"_k, {V(0), V(999)})});
            })})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(3)), V(3)})}, {L"shadow"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args201) mutable -> V {
            V v_env = args201[0];
            V item202 = v_env;
            V v_W = item202[L"W"_k];
            V v_H = item202[L"H"_k];
            V v_sc = item202[L"sc"_k];
            V v_ctx = item202[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = v_slotsOf({v_env[L"cut"_k][L"text"_k]});
            V v_n = v_units[L"length"_k];
            if(V(!v_n)){
                return V(nullptr);
            }
            V v_out = (V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"pOut"_k] * V(1.1))})}));
            V v_perRow = (v_port ? minimum({v_n, (V(v_n <= V(4)) ? V(4) : V(std::ceil(((v_n / V(std::ceil(((v_n / V(4))).number())))).number())))}) : minimum({v_n, (V(v_n <= V(8)) ? V(8) : V(std::ceil(((v_n / V(2))).number())))}));
            V v_rowsA = list({});
            if(v_hasLatin({v_env[L"cut"_k][L"text"_k]})){
                V v_cur = list({});
                V v_len = V(0);
                V v_i0 = V(0);
                V v_words = list({});
                for(V v_i = V(0); V(v_i <= v_n); (v_i++)){
                    verifyBudget();
                    if(([&](V t)->V{return bool(t) ? t : V(v_units[v_i] == L" "_v);})(V(v_i == v_n))){
                        if(V(v_i > v_i0)){
                            v_words.invoke(L"push"_k, {list({v_i0, v_i})});
                        }
                        (v_i0 = (v_i + V(1)));
                    }
                }
                V v_target = maximum(flatten({list({v_perRow}), v_words.invoke(L"map"_k, {formula([&](Arguments args203) mutable -> V {
                    V v_w = args203[0];
                    return (v_w[V(1)] - v_w[V(0)]);
                })})}).items());
                V sourceentry204 = v_words;
                for(V entry204 : sourceentry204.each()){
                    verifyBudget();
                    V item205 = entry204;
                    V v_a0 = item205[0u];
                    V v_a1 = item205[1u];
                    V v_wl = (v_a1 - v_a0);
                    if(([&](V t)->V{return bool(t) ? V(((v_len + V(1)) + v_wl) > v_target) : t;})(v_cur[L"length"_k])){
                        v_rowsA.invoke(L"push"_k, {v_cur});
                        (v_cur = list({}));
                        (v_len = V(0));
                    }
                    if(v_cur[L"length"_k]){
                        v_cur.invoke(L"push"_k, {(-V(1))});
                        (v_len++);
                    }
                    for(V v_i = v_a0; V(v_i < v_a1); (v_i++)){
                        verifyBudget();
                        v_cur.invoke(L"push"_k, {v_i});
                    }
                    (v_len += v_wl);
                }
                if(v_cur[L"length"_k]){
                    v_rowsA.invoke(L"push"_k, {v_cur});
                }
            }else{
                for(V v_i = V(0); V(v_i < v_n); (v_i += v_perRow)){
                    verifyBudget();
                    v_rowsA.invoke(L"push"_k, {from(record({{L"length"_k, minimum({v_perRow, (v_n - v_i)})}}), formula([=](Arguments args206) mutable -> V {
                        V v__ = args206[0];
                        V v_j = args206[1];
                        return (v_i + v_j);
                    }))});
                }
            }
            (v_perRow = maximum(flatten({v_rowsA.invoke(L"map"_k, {formula([&](Arguments args207) mutable -> V {
                V v_r = args207[0];
                return v_r[L"length"_k];
            })})}).items()));
            V v_rowsN = v_rowsA[L"length"_k];
            V v_base = minimum({((v_W * V(0.84)) / (v_perRow * V(1.18))), ((v_H * V(0.64)) / (v_rowsN * V(1.35))), (v_u * V(0.26))});
            V v_place = cache();
            v_rowsA.invoke(L"forEach"_k, {formula([&](Arguments args208) mutable -> V {
                V v_r = args208[0];
                V v_ri = args208[1];
                return v_r.invoke(L"forEach"_k, {formula([&](Arguments args209) mutable -> V {
                    V v_idx = args209[0];
                    V v_j = args209[1];
                    if(V(v_idx >= V(0))){
                        v_place.invoke(L"set"_k, {v_idx, list({v_ri, v_j, v_r[L"length"_k]})});
                    }
                    return {};
                })});
            })});
            V v_C = v_card({v_sc});
            V v_pal = list({list({v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})}), V(nullptr)}), list({v_C[L"fill"_k], V(nullptr)}), list({v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})}), V(nullptr)}), list({v_plateCol({v_sc, list({v_sc[L"accent2"_k], v_sc[L"sub"_k], v_sc[L"accent"_k]})}), V(nullptr)}), list({v_darkest({v_sc}), V(nullptr)}), list({v_C[L"fill"_k], L"line"_v})});
            V v_bb = V(nullptr);
            V v_fonts = (([&](V t)->V{return bool(t) ? v_p[L"fonts"_k][L"length"_k] : t;})(v_p[L"fonts"_k]) ? v_p[L"fonts"_k] : list({L"gothic_black"_v}));
            for(V v_i = V(0); V(v_i < v_n); (v_i++)){
                verifyBudget();
                V v_ch = v_units[v_i];
                if(V(v_ch == L" "_v)){
                    continue;
                }
                V v_lk = ([&](V t)->V{return bool(t) ? t : list({V(0), V(0), V(0), V(1), V(0), v_i});})(([&](V t)->V{return bool(t) ? v_p[L"look"_k][v_i] : t;})(v_p[L"look"_k]));
                V v_pl = v_place.invoke(L"get"_k, {v_i});
                if(V(!v_pl)){
                    continue;
                }
                V item210 = v_pl;
                V v_row = item210[0u];
                V v_j = item210[1u];
                V v_cnt = item210[2u];
                V v_sz = (v_base * v_lk[V(3)]);
                V v_x = (((v_W / V(2)) + (((v_j - ((v_cnt - V(1)) / V(2))) * v_base) * V(1.18))) + ((root[L"rs"_k]({v_lk[V(5)], V(1)}) * v_base) * V(0.05)));
                V v_y = (((v_H / V(2)) + (((v_row - ((v_rowsN - V(1)) / V(2))) * v_base) * V(1.35))) + (v_lk[V(4)] * v_base));
                V v_font = v_fonts[(v_lk[V(0)] % v_fonts[L"length"_k])];
                V item211 = v_pal[(v_lk[V(1)] % v_pal[L"length"_k])];
                V v_fill = item211[0u];
                V v_mode = item211[1u];
                if(([&](V t)->V{return bool(t) ? V(v_mode != L"line"_v) : t;})(V(root[L"contrast"_k]({v_fill, v_sc[L"bg"_k]}) < V(1.25)))){
                    (v_mode = L"edge"_v);
                }
                V v_tc = v_onCol({v_sc, v_fill});
                V v_rot = (v_lk[V(2)] + v_p[L"tilt"_k]);
                V v_t0 = (V(0.03) + (v_i * root[L"clamp"_k]({(V(0.4) / v_n), V(0.025), V(0.07)})));
                V v_q = root[L"clamp"_k]({((v_env[L"lt"_k] - v_t0) / V(0.16))});
                if(V(v_q <= V(0))){
                    continue;
                }
                V v_k = (root[L"lerp"_k]({V(1.5), V(1), v_E[L"outCubic"_k]({v_q})}) * (V(1) - (v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * V(0.25))));
                V v_a = (root[L"clamp"_k]({(v_q * V(2.5))}) * v_out);
                V v_adv = maximum({V(0.55), root[L"metrics"_k].invoke(L"adv"_k, {v_font, v_ch})});
                V v_w = (v_sz * ((v_adv + V(0.26)) + (V(0.14) * root[L"r"_k]({v_lk[V(5)], V(11)}))));
                V v_h = (v_sz * (V(1.2) + (V(0.18) * root[L"r"_k]({v_lk[V(5)], V(12)}))));
                V v_pts = list({});
                V v_M = V(4);
                for(V v_s2 = V(0); V(v_s2 < V(4)); (v_s2++)){
                    verifyBudget();
                    for(V v_m = V(0); V(v_m < v_M); (v_m++)){
                        verifyBudget();
                        V v_f = (v_m / v_M);
                        V v_jit = ((root[L"rs"_k]({v_lk[V(5)], v_s2, v_m}) * v_sz) * V(0.045));
                        if(V(v_s2 == V(0))){
                            v_pts.invoke(L"push"_k, {list({(((-v_w) / V(2)) + (v_w * v_f)), (((-v_h) / V(2)) + v_jit)})});
                        }else{
                            if(V(v_s2 == V(1))){
                                v_pts.invoke(L"push"_k, {list({((v_w / V(2)) + v_jit), (((-v_h) / V(2)) + (v_h * v_f))})});
                            }else{
                                if(V(v_s2 == V(2))){
                                    v_pts.invoke(L"push"_k, {list({((v_w / V(2)) - (v_w * v_f)), ((v_h / V(2)) + v_jit)})});
                                }else{
                                    v_pts.invoke(L"push"_k, {list({(((-v_w) / V(2)) + v_jit), ((v_h / V(2)) - (v_h * v_f))})});
                                }
                            }
                        }
                    }
                }
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_y});
                v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
                v_ctx.invoke(L"scale"_k, {v_k, v_k});
                if(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(v_p[L"shadow"_k])){
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {(v_sz * V(0.05)), (v_sz * V(0.07))});
                    v_env.invoke(L"poly"_k, {v_pts, root[L"rgba"_k]({v_darkest({v_sc}), V(0.45)}), v_a, V(false)});
                    v_ctx.invoke(L"restore"_k);
                }
                if(V(v_mode == L"line"_v)){
                    v_env.invoke(L"poly"_k, {v_pts, v_sc[L"bg"_k], v_a, V(false)});
                    v_env.invoke(L"line"_k, {v_closeLoop({v_pts}), v_sc[L"fg"_k], maximum({V(1.5), (v_sz * V(0.02))}), v_a, V(false)});
                }else{
                    v_env.invoke(L"poly"_k, {v_pts, v_fill, v_a, V(false)});
                    if(V(v_mode == L"edge"_v)){
                        v_env.invoke(L"line"_k, {v_closeLoop({v_pts}), root[L"mix"_k]({v_sc[L"fg"_k], v_fill, V(0.4)}), maximum({V(1), (v_sz * V(0.012))}), v_a, V(false)});
                    }
                }
                V v_r = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_font}, {L"size"_k, v_sz}, {L"x"_k, V(0)}, {L"y"_k, (v_sz * V(0.02))}, {L"color"_k, (V(v_mode == L"line"_v) ? v_sc[L"fg"_k] : v_tc)}, {L"plain"_k, V(true)}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, v_t0})}})});
                v_ctx.invoke(L"restore"_k);
                if(v_r){
                    (v_bb = root[L"unionBB"_k]({v_bb, v_box({(v_x - (v_w / V(2))), (v_y - (v_h / V(2))), (v_x + (v_w / V(2))), (v_y + (v_h / V(2)))})}));
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"newspaper"_v, record({
        {L"name"_k, L"新聞"_v},
        {L"tags"_k, list({L"editorial"_v, L"graphic"_v, L"pop"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"tile"_v},
        {L"busy"_k, V(true)},
        {L"treat"_k, L"safe"_v},
        {L"emph"_k, V(1.3)},
        {L"fits"_k, formula([=](Arguments args212) mutable -> V {
            V v_n = args212[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.4)}, {L"zoom"_k, V(1.3)}, {L"slice"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args213) mutable -> V {
            V v_rng = args213[0];
            V v_cut = args213[1];
            V v_st = args213[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"variant"_k, (v_hasLatin({v_cut[L"text"_k]}) ? L"yoko"_v : v_rng.invoke(L"pick"_k, {list({L"yoko"_v, L"tate"_v, L"tate"_v})}))}, {L"spin"_k, v_rng.invoke(L"chance"_k, {V(0.45)})}, {L"rev"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"seed"_k, v_rng.invoke(L"int"_k, {V(1), V(9999)})}, {L"mast"_k, v_rng.invoke(L"pick"_k, {list({L"字面新聞"_v, L"歌詞新報"_v, L"夜更新聞"_v})})}, {L"issue"_k, v_rng.invoke(L"int"_k, {V(1000), V(29999)})}});
        })},
        {L"render"_k, formula([=](Arguments args214) mutable -> V {
            V v_env = args214[0];
            V item215 = v_env;
            V v_W = item215[L"W"_k];
            V v_H = item215[L"H"_k];
            V v_sc = item215[L"sc"_k];
            V v_ctx = item215[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_C = v_card({v_sc});
            V v_ls = v_smallSize({v_env});
            V v_pw = (v_W * (v_port ? V(0.92) : V(0.9)));
            V v_ph = (v_H * (v_port ? V(0.9) : V(0.9)));
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_rot = V(0);
            V v_k = V(1);
            V v_dy = V(0);
            V v_e = root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.6))});
            if(v_p[L"spin"_k]){
                V v_q = v_E[L"outCubic"_k]({v_e});
                (v_rot = ((V(1) - v_q) * V(720)));
                (v_k = maximum({V(0.001), v_q}));
            }else{
                (v_dy = (((V(1) - v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))})})) * v_H) * V(0.9)));
            }
            V v_o = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            (v_dy += ((v_o * v_H) * V(0.08)));
            V v_a = (V(1) - v_o);
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, (v_cy + v_dy)});
            if(v_rot){
                v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
            }
            v_ctx.invoke(L"scale"_k, {v_k, v_k});
            v_ctx.invoke(L"translate"_k, {((-v_pw) / V(2)), ((-v_ph) / V(2))});
            v_shadowR({v_env, V(0), V(0), v_pw, v_ph, V(0), v_a, (v_u * V(0.02))});
            v_env.invoke(L"rect"_k, {V(0), V(0), v_pw, v_ph, v_C[L"fill"_k], v_a, V(false)});
            if(v_C[L"edge"_k]){
                v_env.invoke(L"line"_k, {list({list({V(0), V(0)}), list({v_pw, V(0)}), list({v_pw, v_ph}), list({V(0), v_ph}), list({V(0), V(0)})}), v_C[L"line"_k], V(1), (v_a * V(0.8)), V(false)});
            }
            V v_m = (v_pw * V(0.035));
            V v_tx = v_C[L"text"_k];
            V v_lw = maximum({V(1), (v_u * V(0.0013))});
            V v_inner = list({v_m, v_m, (v_pw - (v_m * V(2))), (v_ph - (v_m * V(2)))});
            V v_hl = (V(v_plateCol({v_sc, list({v_sc[L"accent"_k]}), v_C[L"fill"_k], V(2)}) == v_sc[L"accent"_k]) ? v_sc[L"accent"_k] : v_tx);
            V v_mw = minimum({(v_pw * V(0.13)), (v_ph * V(0.12))});
            V v_mh = minimum({(v_ph * V(0.34)), (v_mw * V(2.6))});
            V v_mX = ((v_pw - v_m) - v_mw);
            V v_mY = v_m;
            v_env.invoke(L"rect"_k, {v_mX, v_mY, v_mw, v_mh, v_hl, v_a, V(false)});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"mast"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, minimum({(v_mw * V(0.62)), ((v_mh * V(0.9)) / v_p[L"mast"_k][L"length"_k])})}, {L"vertical"_k, V(true)}, {L"x"_k, (v_mX + (v_mw / V(2)))}, {L"y"_k, (v_mY + (v_mh / V(2)))}, {L"track"_k, V(0.05)}, {L"color"_k, v_onCol({v_sc, v_hl})}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ((L"第"_v + v_p[L"issue"_k]) + L"号"_v)}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_ls * V(0.7))}, {L"x"_k, (v_mX + (v_mw / V(2)))}, {L"y"_k, ((v_mY + v_mh) + (v_ls * V(0.8)))}, {L"color"_k, v_tx}, {L"alpha"_k, (v_a * V(0.8))}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.7))}, {L"x"_k, (v_mX + (v_mw / V(2)))}, {L"y"_k, ((v_mY + v_mh) + (v_ls * V(1.8)))}, {L"color"_k, v_tx}, {L"alpha"_k, (v_a * V(0.8))}, {L"ghost"_k, V(false)}})});
            V v_bodyX0 = v_m;
            V v_bodyX1 = (v_mX - (v_m * V(0.6)));
            V v_fs = root[L"clamp"_k]({(v_u * V(0.012)), V(7), V(15)});
            V v_lh = (v_fs * V(1.45));
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_bb = V(nullptr);
            V v_reveal = v_tin({v_env, V(0.2), V(0.9), ([&](V t)->V{return bool(t) ? t : v_E[L"lin"_k];})(v_E[L"linear"_k])});
            V v_tier = formula([=](Arguments args216) mutable -> V {
                V v_x0 = args216[0];
                V v_y0 = args216[1];
                V v_x1 = args216[2];
                V v_y1 = args216[3];
                V v_seed = args216[4];
                v_greek({v_env, v_x0, (v_y0 + (v_fs * V(0.4))), (v_x1 - v_x0), ((v_y1 - v_y0) - (v_fs * V(0.8))), v_lh, v_tx, (v_a * V(0.42)), v_seed, V(true), v_reveal});
                return {};
            });
            V v_photo = formula([=](Arguments args217) mutable -> V {
                V v_x0 = args217[0];
                V v_y0 = args217[1];
                V v_w = args217[2];
                V v_h = args217[3];
                V v_kind = args217[4];
                v_halftone({v_env, v_x0, v_y0, v_w, v_h, v_tx, root[L"mix"_k]({v_C[L"fill"_k], v_tx, V(0.12)}), (v_a * v_reveal), v_p[L"seed"_k], v_kind});
                v_env.invoke(L"line"_k, {list({list({v_x0, ((v_y0 + v_h) + (v_fs * V(0.6)))}), list({(v_x0 + (v_w * V(0.7))), ((v_y0 + v_h) + (v_fs * V(0.6)))})}), v_tx, (v_fs * V(0.5)), (v_a * V(0.35)), V(false)});
                return {};
            });
            V v_rule = formula([=](Arguments args218) mutable -> V {
                V v_x0 = args218[0];
                V v_y = args218[1];
                V v_x1 = args218[2];
                return v_env.invoke(L"line"_k, {list({list({v_x0, v_y}), list({v_x1, v_y})}), v_tx, v_lw, (v_a * V(0.7)), V(false)});
            });
            if(V(v_p[L"variant"_k] == L"tate"_v)){
                V v_hw = (v_pw * (v_port ? V(0.34) : V(0.26)));
                V v_hh = (v_ph - (v_m * V(2)));
                V v_hX1 = (v_mX - (v_m * V(0.8)));
                V v_hX0 = (v_hX1 - v_hw);
                V v_fb = v_fitBlock({v_strip({v_t0}), v_p[L"font"_k], (v_hw * V(0.92)), (v_hh * V(0.94)), record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.1)}, {L"track"_k, (-V(0.02))}}), V(2)});
                V v_size = v_fb[L"size"_k];
                V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.1)}, {L"track"_k, (-V(0.02))}})});
                V v_rev = v_p[L"rev"_k];
                if(v_rev){
                    v_env.invoke(L"rect"_k, {((v_hX1 - v_mm[L"w"_k]) - (v_size * V(0.3))), v_m, (v_mm[L"w"_k] + (v_size * V(0.3))), (v_mm[L"h"_k] + (v_size * V(0.4))), v_tx, v_a, V(false)});
                }
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_hX1 - (v_size * V(0.15))) - (v_mm[L"w"_k] / V(2)))}, {L"y"_k, (v_m + (v_size * V(0.2)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.1)}, {L"track"_k, (-V(0.02))}, {L"color"_k, (v_rev ? v_C[L"fill"_k] : v_tx)}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_p[L"spin"_k] ? V(0.45) : V(0.3))})}})}));
                V v_bx1 = ((v_hX1 - v_mm[L"w"_k]) - (v_size * V(0.5)));
                V v_sub = v_deckCopy({v_env});
                if(v_sub){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, flatten({v_strip({v_sub})}).invoke(L"slice"_k, {V(0), V(14)}).invoke(L"join"_k, {L""_v})}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, minimum({(v_size * V(0.3)), ((v_ph - (v_m * V(2))) / V(15))})}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_bx1 - (v_size * V(0.2)))}, {L"y"_k, (v_m + (v_size * V(0.2)))}, {L"color"_k, v_tx}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                }
                V v_gx1 = (v_bx1 - (v_sub ? (v_size * V(0.5)) : V(0)));
                V v_tiers = (v_port ? V(5) : V(4));
                V v_th2 = ((v_ph - (v_m * V(2))) / v_tiers);
                for(V v_i = V(0); V(v_i < v_tiers); (v_i++)){
                    verifyBudget();
                    V v_y0 = (v_m + (v_i * v_th2));
                    if(V(v_i > V(0))){
                        v_rule({v_m, v_y0, v_gx1});
                    }
                    if(([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_i == V(1)))){
                        V v_iw = ((v_gx1 - v_m) * V(0.42));
                        v_photo({v_m, (v_y0 + v_fs), v_iw, ((v_th2 * V(2)) - (v_fs * V(3))), V(0)});
                        v_tier({((v_m + v_iw) + v_fs), v_y0, v_gx1, (v_y0 + v_th2), (v_p[L"seed"_k] + v_i)});
                        continue;
                    }
                    if(([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_i == V(2)))){
                        v_tier({((v_m + ((v_gx1 - v_m) * V(0.42))) + v_fs), v_y0, v_gx1, (v_y0 + v_th2), (v_p[L"seed"_k] + v_i)});
                        continue;
                    }
                    v_tier({v_m, v_y0, v_gx1, (v_y0 + v_th2), (v_p[L"seed"_k] + v_i)});
                }
                v_rule({(v_bodyX1 + (v_m * V(0.3))), ((v_m + v_mh) + (v_ls * V(2.6))), (v_pw - v_m)});
                v_tier({v_mX, ((v_m + v_mh) + (v_ls * V(2.8))), (v_pw - v_m), (v_ph - v_m), (v_p[L"seed"_k] + V(9))});
            }else{
                V v_hbw = (v_bodyX1 - v_m);
                V v_hbh = (v_ph * (v_port ? V(0.3) : V(0.32)));
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_hbw * V(0.94)), (v_hbh * V(0.84)), record({{L"lead"_k, V(1.05)}, {L"track"_k, (-V(0.02))}}), (v_port ? V(3) : V(2))});
                V v_size = v_fb[L"size"_k];
                V v_rev = v_p[L"rev"_k];
                if(v_rev){
                    v_env.invoke(L"rect"_k, {v_m, v_m, v_hbw, v_hbh, v_tx, v_a, V(false)});
                }
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_m + (v_hbw / V(2)))}, {L"y"_k, (v_m + (v_hbh / V(2)))}, {L"lead"_k, V(1.05)}, {L"track"_k, (-V(0.02))}, {L"color"_k, (v_rev ? v_C[L"fill"_k] : v_tx)}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_p[L"spin"_k] ? V(0.45) : V(0.3))})}})}));
                V v_yb = ((v_m + v_hbh) + v_fs);
                v_rule({v_m, v_yb, v_bodyX1});
                V v_tiers = (v_port ? V(5) : V(3));
                V v_th2 = (((v_ph - v_m) - v_yb) / v_tiers);
                for(V v_i = V(0); V(v_i < v_tiers); (v_i++)){
                    verifyBudget();
                    V v_y0 = (v_yb + (v_i * v_th2));
                    if(V(v_i > V(0))){
                        v_rule({v_m, v_y0, (v_pw - v_m)});
                    }
                    V v_x1 = (V(v_i == V(0)) ? v_bodyX1 : (v_pw - v_m));
                    if(V(v_i == V(1))){
                        V v_iw = ((v_x1 - v_m) * (v_port ? V(0.5) : V(0.3)));
                        v_photo({(v_x1 - v_iw), (v_y0 + v_fs), v_iw, (v_th2 - (v_fs * V(3))), V(1)});
                        v_tier({v_m, v_y0, ((v_x1 - v_iw) - v_fs), (v_y0 + v_th2), (v_p[L"seed"_k] + v_i)});
                        continue;
                    }
                    v_tier({v_m, v_y0, v_x1, (v_y0 + v_th2), (v_p[L"seed"_k] + v_i)});
                }
                v_tier({v_mX, ((v_m + v_mh) + (v_ls * V(2.8))), (v_pw - v_m), v_yb, (v_p[L"seed"_k] + V(9))});
            }
            v_ctx.invoke(L"restore"_k);
            V v_pb = v_box({(v_cx - (v_pw / V(2))), ((v_cy - (v_ph / V(2))) + v_dy), (v_cx + (v_pw / V(2))), ((v_cy + (v_ph / V(2))) + v_dy)});
            return (v_bb ? v_pb : V(nullptr));
        })}
    })});
    bindFormula(v_disc, [=](Arguments args219) mutable -> V {
        V v_env = args219[0];
        V v_cx = args219[1];
        V v_cy = args219[2];
        V v_R = args219[3];
        V v_ang = args219[4];
        V v_labC = args219[5];
        V v_a = args219[6];
        V v_txt = args219[7];
        V v_seed = args219[8];
        V v_big = fallback(args219[9], V(false));
        V item220 = v_env;
        V v_sc = item220[L"sc"_k];
        V v_ctx = item220[L"ctx"_k];
        V v_vin = (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.3)) ? root[L"mix"_k]({v_darkest({v_sc}), v_lightest({v_sc}), V(0.1)}) : v_darkest({v_sc}));
        v_env.invoke(L"circle"_k, {v_cx, v_cy, v_R, v_vin, V(nullptr), V(0), v_a, V(false)});
        if(V(v_env[L"pass"_k] == L"main"_v)){
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"strokeStyle"_k) = root[L"rgba"_k]({v_lightest({v_sc}), V(0.1)}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_R * V(0.004))}));
            v_ctx.invoke(L"beginPath"_k);
            for(V v_i = V(0); V(v_i < V(16)); (v_i++)){
                verifyBudget();
                V v_r = (v_R * (V(0.42) + ((V(0.55) * v_i) / V(15))));
                v_ctx.invoke(L"moveTo"_k, {(v_cx + v_r), v_cy});
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, v_r, V(0), root[L"TAU"_k]});
            }
            v_ctx.invoke(L"stroke"_k);
            V v_g = (v_ctx[L"createConicGradient"_k] ? v_ctx.invoke(L"createConicGradient"_k, {(-V(0.6)), v_cx, v_cy}) : V(nullptr));
            if(v_g){
                v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_lightest({v_sc}), V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(0.08), root[L"rgba"_k]({v_lightest({v_sc}), V(0.16)})});
                v_g.invoke(L"addColorStop"_k, {V(0.16), root[L"rgba"_k]({v_lightest({v_sc}), V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_lightest({v_sc}), V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(0.58), root[L"rgba"_k]({v_lightest({v_sc}), V(0.12)})});
                v_g.invoke(L"addColorStop"_k, {V(0.66), root[L"rgba"_k]({v_lightest({v_sc}), V(0)})});
                v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_lightest({v_sc}), V(0)})});
                (v_ctx.at(L"fillStyle"_k) = v_g);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, (v_R * V(0.98)), V(0), root[L"TAU"_k]});
                v_ctx.invoke(L"arc"_k, {v_cx, v_cy, (v_R * V(0.4)), V(0), root[L"TAU"_k], V(true)});
                v_ctx.invoke(L"fill"_k);
            }
            v_ctx.invoke(L"restore"_k);
        }
        V v_LR = (v_R * (v_big ? V(0.5) : V(0.36)));
        v_env.invoke(L"circle"_k, {v_cx, v_cy, v_LR, v_labC, V(nullptr), V(0), v_a, V(false)});
        V v_lc = v_onCol({v_sc, v_labC});
        v_ctx.invoke(L"save"_k);
        v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
        v_ctx.invoke(L"rotate"_k, {(v_ang * root[L"DEG"_k])});
        if(v_txt){
            v_arcText({v_env, v_txt, v_monoF({v_env}), (v_R * V(0.034)), V(0), V(0), (v_LR * V(0.84)), (-V(90)), v_lc, (v_a * V(0.9)), V(0.25)});
        }
        v_env.invoke(L"arc"_k, {V(0), V(0), (v_LR * V(0.7)), V(20), V(160), v_lc, maximum({V(1), (v_R * V(0.004))}), (v_a * V(0.6)), V(false)});
        v_ctx.invoke(L"restore"_k);
        v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R * V(0.022)), v_sc[L"bg"_k], V(nullptr), V(0), v_a, V(false)});
        return {};
    });
    v_reg({L"vinyl"_v, record({
        {L"name"_k, L"レコード"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"ring"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args221) mutable -> V {
            V v_n = args221[0];
            return V(v_n <= V(16));
        })},
        {L"enterBias"_k, record({{L"blur"_k, V(1.3)}, {L"zoom"_k, V(1.2)}, {L"spin"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args222) mutable -> V {
            V v_rng = args222[0];
            V v_cut = args222[1];
            V v_st = args222[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"variant"_k, (V(v_cut[L"n"_k] <= V(6)) ? v_rng.invoke(L"pick"_k, {list({L"sleeve"_v, L"label"_v})}) : L"sleeve"_v)}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"A"_v, L"B"_v})})}, {L"rpm"_k, v_rng.invoke(L"pick"_k, {list({L"33⅓"_v, L"45"_v})})}, {L"sleeve"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"card"_v})})}, {L"cat"_k, v_rng.invoke(L"int"_k, {V(100), V(9999)})}, {L"arm"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args223) mutable -> V {
            V v_env = args223[0];
            V item224 = v_env;
            V v_W = item224[L"W"_k];
            V v_H = item224[L"H"_k];
            V v_sc = item224[L"sc"_k];
            V v_ctx = item224[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_labC = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]}), v_darkest({v_sc}), V(1.5)});
            V v_arc = ((((((L"SIDE "_v + v_p[L"side"_k]) + L"  ·  "_v) + v_p[L"rpm"_k]) + L" RPM  ·  No."_v) + v_lineNo({v_env})) + L"  ·  "_v);
            if(V(v_p[L"variant"_k] == L"label"_v)){
                V v_R = minimum({(v_H * V(0.44)), (v_W * V(0.44))});
                V v_cx = (v_W / V(2));
                V v_cy = (v_H / V(2));
                V v_a = (v_tin({v_env, V(0), V(0.3), v_E[L"outCubic"_k]}) * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.6)) / V(0.4))})));
                V v_T = maximum({V(0.5), (v_env[L"cut"_k][L"inDur"_k] + V(0.35))});
                V v_ang = ((V(540) * (V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / v_T)})}))) - (V(300) * v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                V v_k = root[L"lerp"_k]({V(0.9), V(1), v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.4))})})});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
                v_ctx.invoke(L"scale"_k, {v_k, v_k});
                v_ctx.invoke(L"translate"_k, {(-v_cx), (-v_cy)});
                v_disc({v_env, v_cx, v_cy, v_R, v_ang, v_labC, v_a, v_arc.invoke(L"repeat"_k, {V(2)}), v_p[L"cat"_k], V(true)});
                if(v_p[L"arm"_k]){
                    V v_q = (v_tin({v_env, V(0.2), V(0.7), v_E[L"inOutCubic"_k]}) * v_out);
                    V v_px = (v_cx + (v_R * V(1.02)));
                    V v_py = (v_cy - (v_R * V(0.92)));
                    V v_L = (v_R * V(1.05));
                    V v_th = ((((-V(58)) + (v_q * V(30))) * root[L"DEG"_k]) + (V(3.141592653589793) / V(2)));
                    V v_ex = (v_px + (V(std::cos((v_th).number())) * v_L));
                    V v_ey = (v_py + (V(std::sin((v_th).number())) * v_L));
                    v_env.invoke(L"line"_k, {list({list({v_px, v_py}), list({v_ex, v_ey})}), v_sc[L"sub"_k], maximum({V(3), (v_R * V(0.02))}), v_a, V(false)});
                    v_env.invoke(L"rect"_k, {(v_ex - (v_R * V(0.035))), (v_ey - (v_R * V(0.035))), (v_R * V(0.07)), (v_R * V(0.07)), v_sc[L"fg"_k], v_a, V(false)});
                    v_env.invoke(L"circle"_k, {v_px, v_py, (v_R * V(0.06)), v_sc[L"sub"_k], V(nullptr), V(0), v_a, V(false)});
                }
                V v_lab = (v_R * V(0.5));
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_lab * V(1.3)), (v_lab * V(0.8)), record({{L"lead"_k, V(1.1)}}), V(2)});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
                v_ctx.invoke(L"rotate"_k, {(v_ang * root[L"DEG"_k])});
                V v_bb0 = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, minimum({v_fb[L"size"_k], (v_lab * V(0.55))})}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"lead"_k, V(1.1)}, {L"color"_k, v_onCol({v_sc, v_labC})}, {L"noHold"_k, V(true)}, {L"plain"_k, V(true)}})});
                v_ctx.invoke(L"restore"_k);
                v_ctx.invoke(L"restore"_k);
                return (v_bb0 ? v_box({(v_cx - v_lab), (v_cy - v_lab), (v_cx + v_lab), (v_cy + v_lab)}) : V(nullptr));
            }
            V v_S = (v_port ? minimum({(v_W * V(0.74)), (v_H * V(0.4))}) : minimum({(v_H * V(0.74)), (v_W * V(0.42))}));
            V v_sx = (v_port ? (v_W / V(2)) : ((v_W / V(2)) - (v_S * V(0.28))));
            V v_sy = (v_port ? ((v_H / V(2)) - (v_S * V(0.28))) : (v_H / V(2)));
            V v_ein = v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))})});
            V v_slide = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.25)) / V(0.7))})}) * (V(1) - v_E[L"inOutCubic"_k]({v_env[L"pOut"_k]})));
            V v_a = (root[L"clamp"_k]({(v_ein * V(2))}) * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.5)) / V(0.5))})));
            V v_off = (((V(1) - v_ein) * v_S) * V(0.25));
            V v_R = (v_S * V(0.47));
            V v_dcx = (v_port ? v_sx : (v_sx + ((v_slide * v_S) * V(0.56))));
            V v_dcy = (v_port ? (v_sy + ((v_slide * v_S) * V(0.56))) : v_sy);
            v_disc({v_env, (v_dcx + (v_port ? V(0) : v_off)), (v_dcy + (v_port ? v_off : V(0))), v_R, (v_env[L"ltb"_k] * V(120)), v_labC, v_a, v_arc.invoke(L"repeat"_k, {V(2)}), v_p[L"cat"_k]});
            V v_slC = (V(v_p[L"sleeve"_k] == L"card"_v) ? v_card({v_sc})[L"fill"_k] : v_plateCol({v_sc, (V(v_p[L"sleeve"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"fg"_k]}))}));
            V v_tc = v_onCol({v_sc, v_slC});
            V v_x0 = ((v_sx - (v_S / V(2))) + (v_port ? V(0) : v_off));
            V v_y0 = ((v_sy - (v_S / V(2))) + (v_port ? v_off : V(0)));
            v_shadowR({v_env, v_x0, v_y0, v_S, v_S, V(0), v_a, (v_u * V(0.015))});
            v_env.invoke(L"rect"_k, {v_x0, v_y0, v_S, v_S, v_slC, v_a, V(false)});
            if(V(root[L"contrast"_k]({v_slC, v_sc[L"bg"_k]}) < V(1.4))){
                v_env.invoke(L"line"_k, {list({list({v_x0, v_y0}), list({(v_x0 + v_S), v_y0}), list({(v_x0 + v_S), (v_y0 + v_S)}), list({v_x0, (v_y0 + v_S)}), list({v_x0, v_y0})}), root[L"mix"_k]({v_sc[L"fg"_k], v_slC, V(0.4)}), V(1.5), v_a, V(false)});
            }
            V v_m = (v_S * V(0.07));
            V v_fa = (v_tin({v_env, V(0.15), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"JZR-"_v + v_p[L"cat"_k])}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.9))}, {L"track"_k, V(0.2)}, {L"align"_k, L"right"_v}, {L"x"_k, ((v_x0 + v_S) - v_m)}, {L"y"_k, ((v_y0 + v_m) + (v_ls * V(0.3)))}, {L"color"_k, v_tc}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"SIDE "_v + v_p[L"side"_k])}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.9))}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + v_m)}, {L"y"_k, ((v_y0 + v_m) + (v_ls * V(0.3)))}, {L"color"_k, v_tc}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"line"_k, {list({list({(v_x0 + v_m), ((v_y0 + v_m) + (v_ls * V(1.3)))}), list({((v_x0 + v_m) + ((v_S - (v_m * V(2))) * v_fa)), ((v_y0 + v_m) + (v_ls * V(1.3)))})}), v_tc, maximum({V(1), (v_u * V(0.0015))}), V(0.8), V(false)});
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_S - (v_m * V(2))), (v_S * V(0.52)), record({{L"lead"_k, V(1.05)}, {L"track"_k, V(0.01)}}), V(4)});
            V v_size = minimum({v_fb[L"size"_k], (v_S * V(0.3))});
            V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"lead"_k, V(1.05)}, {L"track"_k, V(0.01)}})});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_x0 + v_m)}, {L"y"_k, ((((v_y0 + v_S) - v_m) - (v_ls * V(1.6))) - (v_mm[L"h"_k] / V(2)))}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.05)}, {L"track"_k, V(0.01)}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.22)})}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ([&](V t)->V{return bool(t) ? t : root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]});})(v_romajiOf({v_env})).invoke(L"slice"_k, {V(0), V(26)})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.8))}, {L"track"_k, V(0.15)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + v_m)}, {L"y"_k, ((v_y0 + v_S) - v_m)}, {L"color"_k, v_tc}, {L"alpha"_k, (v_fa * V(0.8))}, {L"ghost"_k, V(false)}})});
            return ([&](V t)->V{return bool(t) ? t : v_box({v_x0, v_y0, (v_x0 + v_S), (v_y0 + v_S)});})(v_bb);
        })}
    })});
    v_reg({L"cassette"_v, record({
        {L"name"_k, L"カセット"_v},
        {L"tags"_k, list({L"emotional"_v, L"pop"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"pill"_v},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.7)},
        {L"fits"_k, formula([=](Arguments args225) mutable -> V {
            V v_n = args225[0];
            return V(v_n <= V(16));
        })},
        {L"enterBias"_k, record({{L"type"_k, V(1.6)}, {L"wipe"_k, V(1.3)}, {L"cut"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args226) mutable -> V {
            V v_rng = args226[0];
            V v_cut = args226[1];
            V v_st = args226[2];
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.55)}) ? L"klee"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"display"_v})})}))}, {L"shell"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"clear"_v})})}, {L"band"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"stripe"_v})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"A"_v, L"B"_v})})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(4)), V(4)})}, {L"len"_k, v_rng.invoke(L"pick"_k, {list({L"C-46"_v, L"C-60"_v, L"C-90"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args227) mutable -> V {
            V v_env = args227[0];
            V item228 = v_env;
            V v_W = item228[L"W"_k];
            V v_H = item228[L"H"_k];
            V v_sc = item228[L"sc"_k];
            V v_ctx = item228[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_cw = (v_port ? (v_W * V(0.92)) : minimum({(v_W * V(0.66)), ((v_H * V(0.8)) * V(1.58))}));
            V v_ch = (v_cw / V(1.58));
            V v_ein = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
            V v_eo = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_a = (root[L"clamp"_k]({(v_ein * V(2))}) * (V(1) - v_eo));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_cx = (v_W / V(2));
            V v_cy = (((v_H / V(2)) + (((V(1) - v_ein) * v_H) * V(0.6))) + ((v_eo * v_H) * V(0.15)));
            V v_rot = ((v_p[L"tilt"_k] * (V(1) - v_eo)) + ((V(1) - v_ein) * V(12)));
            V v_clear = V(v_p[L"shell"_k] == L"clear"_v);
            V v_shellC = (v_clear ? v_sc[L"bg"_k] : v_plateCol({v_sc, (V(v_p[L"shell"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"fg"_k]}))}));
            V v_lineC = (v_clear ? v_sc[L"fg"_k] : root[L"mix"_k]({v_shellC, v_onCol({v_sc, v_shellC}), V(0.3)}));
            V v_C = v_card({v_sc});
            V v_labF = (V(root[L"contrast"_k]({v_C[L"fill"_k], v_shellC}) > V(1.3)) ? v_C[L"fill"_k] : v_plateCol({v_sc, list({v_sc[L"bg"_k], v_sc[L"fg"_k]}), v_shellC, V(1.5)}));
            V v_labT = v_onCol({v_sc, v_labF});
            V v_bandC = (V(v_p[L"band"_k] == L"ink"_v) ? v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]}), v_labF, V(2)}) : v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k]}), v_labF, V(1.6)}));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
            V v_x0 = ((-v_cw) / V(2));
            V v_y0 = ((-v_ch) / V(2));
            V v_r = (v_ch * V(0.05));
            v_shadowR({v_env, v_x0, v_y0, v_cw, v_ch, v_r, v_a, (v_u * V(0.015))});
            v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_cw, v_ch, v_r, v_shellC, v_a, V(false), (v_clear ? v_sc[L"fg"_k] : V(nullptr)), maximum({V(2), (v_u * V(0.003))})});
            list({list({(v_x0 + (v_ch * V(0.07))), (v_y0 + (v_ch * V(0.07)))}), list({((v_x0 + v_cw) - (v_ch * V(0.07))), (v_y0 + (v_ch * V(0.07)))}), list({(v_x0 + (v_ch * V(0.07))), ((v_y0 + v_ch) - (v_ch * V(0.07)))}), list({((v_x0 + v_cw) - (v_ch * V(0.07))), ((v_y0 + v_ch) - (v_ch * V(0.07)))}), list({V(0), (v_y0 + (v_ch * V(0.9)))})}).invoke(L"forEach"_k, {formula([&](Arguments args229) mutable -> V {
                V item230 = args229[0];
                V v_sx2 = item230[0u];
                V v_sy2 = item230[1u];
                return v_env.invoke(L"circle"_k, {v_sx2, v_sy2, (v_ch * V(0.022)), V(nullptr), v_lineC, maximum({V(1), (v_u * V(0.0015))}), v_a, V(false)});
            })});
            V v_lx = (v_x0 + (v_cw * V(0.06)));
            V v_ly = (v_y0 + (v_ch * V(0.08)));
            V v_lw2 = (v_cw * V(0.88));
            V v_lh2 = (v_ch * V(0.62));
            v_env.invoke(L"rrect"_k, {v_lx, v_ly, v_lw2, v_lh2, (v_ch * V(0.02)), v_labF, v_a, V(false)});
            if(V(v_p[L"band"_k] == L"stripe"_v)){
                v_env.invoke(L"rect"_k, {v_lx, (v_ly + (v_lh2 * V(0.62))), v_lw2, (v_lh2 * V(0.06)), v_plateCol({v_sc, list({v_sc[L"accent"_k]}), v_labF, V(1.4)}), v_a, V(false)});
                v_env.invoke(L"rect"_k, {v_lx, (v_ly + (v_lh2 * V(0.7))), v_lw2, (v_lh2 * V(0.06)), v_plateCol({v_sc, list({v_sc[L"accent2"_k], v_sc[L"ink"_k]}), v_labF, V(1.4)}), v_a, V(false)});
            }else{
                v_env.invoke(L"rect"_k, {v_lx, (v_ly + (v_lh2 * V(0.62))), v_lw2, (v_lh2 * V(0.12)), v_bandC, v_a, V(false)});
            }
            V v_sb = (v_lh2 * V(0.3));
            v_env.invoke(L"rect"_k, {(v_lx + (v_lw2 * V(0.03))), (v_ly + (v_lh2 * V(0.08))), v_sb, v_sb, v_labT, v_a, V(false)});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"side"_k]}, {L"font"_k, L"gothic_black"_v}, {L"size"_k, (v_sb * V(0.78))}, {L"x"_k, ((v_lx + (v_lw2 * V(0.03))) + (v_sb / V(2)))}, {L"y"_k, ((v_ly + (v_lh2 * V(0.08))) + (v_sb / V(2)))}, {L"color"_k, v_labF}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_p[L"len"_k] + L"  ·  NR  ·  No."_v) + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.75))}, {L"track"_k, V(0.2)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_lx + (v_lw2 * V(0.97)))}, {L"y"_k, (v_ly + (v_lh2 * V(0.9)))}, {L"color"_k, v_labT}, {L"alpha"_k, (v_a * V(0.8))}, {L"ghost"_k, V(false)}})});
            V v_tx0 = ((v_lx + (v_lw2 * V(0.06))) + v_sb);
            V v_tw = ((v_lw2 * V(0.9)) - v_sb);
            V v_rl = (v_ly + (v_lh2 * V(0.5)));
            v_env.invoke(L"line"_k, {list({list({v_tx0, v_rl}), list({(v_tx0 + v_tw), v_rl})}), v_labT, maximum({V(1), (v_u * V(0.0012))}), (v_a * V(0.35)), V(false)});
            V v_wy0 = (v_y0 + (v_ch * V(0.44)));
            v_env.invoke(L"rrect"_k, {((-v_cw) * V(0.3)), v_wy0, (v_cw * V(0.6)), (v_ch * V(0.24)), (v_ch * V(0.12)), root[L"mix"_k]({v_shellC, v_darkest({v_sc}), V(0.35)}), v_a, V(false)});
            V v_rr = (v_ch * V(0.1));
            V v_rxs = list({((-v_cw) * V(0.19)), (v_cw * V(0.19))});
            V v_ry = (v_wy0 + (v_ch * V(0.12)));
            V v_spin = ((v_env[L"ltb"_k] * V(200)) * (V(1) + (v_eo * V(3))));
            v_rxs.invoke(L"forEach"_k, {formula([&](Arguments args231) mutable -> V {
                V v_rx = args231[0];
                V v_i = args231[1];
                v_env.invoke(L"circle"_k, {v_rx, v_ry, (v_rr * (v_i ? V(0.75) : V(1.05))), root[L"mix"_k]({v_darkest({v_sc}), v_shellC, V(0.2)}), V(nullptr), V(0), v_a, V(false)});
                v_env.invoke(L"circle"_k, {v_rx, v_ry, (v_rr * V(0.5)), v_labF, V(nullptr), V(0), v_a, V(false)});
                for(V v_k = V(0); V(v_k < V(6)); (v_k++)){
                    verifyBudget();
                    V v_an = ((v_spin + (v_k * V(60))) * root[L"DEG"_k]);
                    v_env.invoke(L"line"_k, {list({list({(v_rx + ((V(std::cos((v_an).number())) * v_rr) * V(0.2))), (v_ry + ((V(std::sin((v_an).number())) * v_rr) * V(0.2)))}), list({(v_rx + ((V(std::cos((v_an).number())) * v_rr) * V(0.46))), (v_ry + ((V(std::sin((v_an).number())) * v_rr) * V(0.46)))})}), v_labT, maximum({V(2), (v_rr * V(0.08))}), v_a, V(false)});
                }
                return {};
            })});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], v_tw, (v_lh2 * V(0.46)), record({{L"lead"_k, V(1.05)}}), V(2)});
            V v_size = minimum({v_fb[L"size"_k], (v_lh2 * V(0.32))});
            V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"lead"_k, V(1.05)}})});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_tx0 + (v_size * V(0.1)))}, {L"y"_k, ((v_rl - (v_mm[L"h"_k] / V(2))) - (v_size * V(0.08)))}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.05)}, {L"rot"_k, (-V(1.2))}, {L"color"_k, v_labT}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.28)})}})});
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({(v_cx - (v_cw / V(2))), (v_cy - (v_ch / V(2))), (v_cx + (v_cw / V(2))), (v_cy + (v_ch / V(2)))}) : V(nullptr));
        })}
    })});
    v_reg({L"bookSpine"_v, record({
        {L"name"_k, L"背表紙"_v},
        {L"tags"_k, list({L"calm"_v, L"editorial"_v, L"emotional"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"vcols"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args232) mutable -> V {
            V v_n = args232[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"portrait"_k, V(1.1)},
        {L"enterBias"_k, record({{L"wipe"_k, V(1.3)}, {L"blur"_k, V(1.2)}, {L"cut"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args233) mutable -> V {
            V v_rng = args233[0];
            V v_cut = args233[1];
            V v_st = args233[2];
            V v_port = v_portOf({v_cut});
            V v_nb = (v_port ? v_rng.invoke(L"int"_k, {V(5), V(7)}) : v_rng.invoke(L"int"_k, {V(8), V(12)}));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"variant"_k, (v_hasLatin({v_cut[L"text"_k]}) ? L"pile"_v : v_rng.invoke(L"pick"_k, {list({L"shelf"_v, L"shelf"_v, L"pile"_v})}))}, {L"books"_k, from(record({{L"length"_k, v_nb}}), formula([=](Arguments ) mutable -> V {
                return list({v_rng.invoke(L"range"_k, {V(0.5), V(1)}), v_rng.invoke(L"range"_k, {V(0.62), V(0.92)}), v_rng.invoke(L"int"_k, {V(0), V(5)}), v_rng.invoke(L"int"_k, {V(0), V(3)})});
            }))}, {L"hero"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v})})}, {L"vol"_k, v_rng.invoke(L"int"_k, {V(1), V(24)})}});
        })},
        {L"render"_k, formula([=](Arguments args235) mutable -> V {
            V v_env = args235[0];
            V item236 = v_env;
            V v_W = item236[L"W"_k];
            V v_H = item236[L"H"_k];
            V v_sc = item236[L"sc"_k];
            V v_ctx = item236[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_heroC = v_plateCol({v_sc, (V(v_p[L"hero"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k]}))});
            V v_htc = v_onCol({v_sc, v_heroC});
            V v_pal = list({root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.18)}), root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"sub"_k], V(0.45)}), root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], V(0.35)}), v_sc[L"dim"_k], root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"fg"_k], V(0.32)}), root[L"mix"_k]({v_sc[L"bg"_k], ([&](V t)->V{return bool(t) ? t : v_sc[L"sub"_k];})(v_sc[L"accent2"_k]), V(0.3)})});
            V v_eo = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_bb = V(nullptr);
            if(V(v_p[L"variant"_k] == L"pile"_v)){
                V v_bw = (v_port ? (v_W * V(0.84)) : minimum({(v_W * V(0.62)), (v_H * V(1.1))}));
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_bw * V(0.78)), (v_H * V(0.16)), record({{L"track"_k, V(0.04)}}), V(1)});
                V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.12))});
                V v_hh = (v_size * V(1.7));
                V v_nb = minimum({V(6), v_p[L"books"_k][L"length"_k]});
                V v_hi = V(std::floor(((v_nb / V(2))).number()));
                V v_hs = v_p[L"books"_k].invoke(L"slice"_k, {V(0), v_nb}).invoke(L"map"_k, {formula([&](Arguments args237) mutable -> V {
                    V v_b = args237[0];
                    V v_i = args237[1];
                    return (V(v_i == v_hi) ? v_hh : ((v_H * V(0.045)) + ((v_b[V(0)] * v_H) * V(0.05))));
                })});
                V v_total = v_hs.invoke(L"reduce"_k, {formula([&](Arguments args238) mutable -> V {
                    V v_q = args238[0];
                    V v_h = args238[1];
                    return (v_q + v_h);
                }), V(0)});
                V v_y = (((v_H / V(2)) + (v_total / V(2))) + (v_H * V(0.03)));
                V v_floor = v_y;
                v_env.invoke(L"line"_k, {list({list({(v_W * V(0.08)), v_floor}), list({(v_W * V(0.92)), v_floor})}), v_sc[L"sub"_k], maximum({V(2), (v_u * V(0.003))}), (v_tin({v_env, V(0), V(0.4)}) * v_out), V(false)});
                for(V v_i = V(0); V(v_i < v_nb); (v_i++)){
                    verifyBudget();
                    V v_b = v_p[L"books"_k][v_i];
                    V v_h = v_hs[v_i];
                    V v_w = (V(v_i == v_hi) ? v_bw : (v_bw * (V(0.72) + (V(0.26) * v_b[V(1)]))));
                    V v_xo = ((root[L"rs"_k]({v_b[V(2)], v_i, V(3)}) * v_bw) * V(0.05));
                    V v_t = (V(0.04) + (v_i * V(0.09)));
                    V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_t) / V(0.3))})});
                    (v_y -= v_h);
                    if(V(v_e <= V(0))){
                        continue;
                    }
                    V v_yy = ((v_y - (((V(1) - v_e) * v_H) * V(0.6))) - (((v_eo * (v_nb - v_i)) * v_H) * V(0.02)));
                    V v_col = (V(v_i == v_hi) ? v_heroC : v_pal[(v_b[V(2)] % v_pal[L"length"_k])]);
                    V v_a = (root[L"clamp"_k]({(v_e * V(3))}) * (V(1) - v_eo));
                    v_env.invoke(L"rect"_k, {(((v_W / V(2)) - (v_w / V(2))) + v_xo), v_yy, v_w, (v_h - V(2)), v_col, v_a, V(false)});
                    V v_bc = (V(v_i == v_hi) ? v_htc : root[L"mix"_k]({v_col, v_sc[L"fg"_k], V(0.35)}));
                    v_env.invoke(L"rect"_k, {((((v_W / V(2)) - (v_w / V(2))) + v_xo) + (v_w * V(0.06))), v_yy, maximum({V(2), (v_w * V(0.008))}), (v_h - V(2)), v_bc, (v_a * V(0.7)), V(false)});
                    v_env.invoke(L"rect"_k, {((((v_W / V(2)) + (v_w / V(2))) + v_xo) - (v_w * V(0.07))), v_yy, maximum({V(2), (v_w * V(0.008))}), (v_h - V(2)), v_bc, (v_a * V(0.7)), V(false)});
                    if(V(v_i == v_hi)){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad2({v_p[L"vol"_k]})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_h * V(0.24))}, {L"x"_k, ((((v_W / V(2)) + (v_w / V(2))) + v_xo) - (v_w * V(0.035)))}, {L"y"_k, (v_yy + (v_h / V(2)))}, {L"rot"_k, (-V(90))}, {L"color"_k, v_htc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                        (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (((v_W / V(2)) + v_xo) - (v_w * V(0.02)))}, {L"y"_k, (v_yy + (v_h / V(2)))}, {L"track"_k, V(0.04)}, {L"color"_k, v_htc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, ((V(0.1) + (v_hi * V(0.09))) + V(0.2))})}})}));
                    }else{
                        if(V(v_h > (v_H * V(0.05)))){
                            v_env.invoke(L"rect"_k, {(((v_W / V(2)) - (v_w * V(0.22))) + v_xo), (v_yy + (v_h * V(0.42))), ((v_w * V(0.3)) * v_b[V(1)]), (v_h * V(0.16)), root[L"mix"_k]({v_col, v_sc[L"fg"_k], V(0.3)}), (v_a * V(0.7)), V(false)});
                        }
                    }
                }
                return v_bb;
            }
            V v_n = root[L"glyphCount"_k]({v_t0});
            V v_cols = (V(v_n > (v_port ? V(12) : V(10))) ? V(2) : V(1));
            V v_vt = (V(v_cols > V(1)) ? v_brk({v_strip({v_t0}), V(std::ceil(((v_n / V(2))).number()))}) : v_strip({v_t0}));
            V v_per = maximum(flatten({v_vt.invoke(L"split"_k, {L"\n"_v}).invoke(L"map"_k, {formula([&](Arguments args239) mutable -> V {
                V v_l = args239[0];
                return root[L"glyphCount"_k]({v_l});
            })})}).items());
            V v_shelfY = (v_H * (v_port ? V(0.84) : V(0.88)));
            V v_maxH = (v_H * (v_port ? V(0.7) : V(0.78)));
            V v_size = minimum({((v_maxH * V(0.76)) / ((maximum({v_per, V(3)}) * V(1.02)) + V(1.9))), (v_u * (V(v_cols > V(1)) ? V(0.09) : (v_port ? V(0.14) : V(0.115))))});
            V v_hw = (v_size * (V(v_cols > V(1)) ? V(2.9) : V(1.75)));
            V v_hh = minimum({v_maxH, ((((v_per * v_size) * V(1.02)) + (v_size * V(1.9))) / V(0.76))});
            V v_nb = v_p[L"books"_k][L"length"_k];
            V v_hi = V(std::floor(((v_nb / V(2))).number()));
            V v_ws = v_p[L"books"_k].invoke(L"map"_k, {formula([&](Arguments args240) mutable -> V {
                V v_b = args240[0];
                V v_i = args240[1];
                return (V(v_i == v_hi) ? v_hw : (v_size * (V(0.9) + (V(0.8) * v_b[V(0)]))));
            })});
            V v_tot = (v_ws.invoke(L"reduce"_k, {formula([&](Arguments args241) mutable -> V {
                V v_q = args241[0];
                V v_w = args241[1];
                return (v_q + v_w);
            }), V(0)}) + (v_nb * V(2)));
            V v_x = ((v_W / V(2)) - (v_tot / V(2)));
            V v_shA = (v_tin({v_env, V(0), V(0.4)}) * v_out);
            v_env.invoke(L"rect"_k, {(v_W * V(0.03)), v_shelfY, ((v_W * V(0.94)) * v_shA), maximum({V(4), (v_u * V(0.008))}), v_sc[L"sub"_k], V(1), V(false)});
            for(V v_i = V(0); V(v_i < v_nb); (v_i++)){
                verifyBudget();
                V v_b = v_p[L"books"_k][v_i];
                V v_w = v_ws[v_i];
                V v_h = (V(v_i == v_hi) ? v_hh : minimum({v_maxH, (v_hh * (V(0.7) + (V(0.3) * v_b[V(1)])))}));
                V v_t = (V(0.03) + (V(std::abs(((v_i - v_hi)).number())) * V(0.05)));
                V v_e = v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_t) / V(0.4))})});
                V v_bx = v_x;
                (v_x += (v_w + V(2)));
                if(([&](V t)->V{return bool(t) ? t : V(v_bx > v_W);})(([&](V t)->V{return bool(t) ? t : V((v_bx + v_w) < V(0));})(V(v_e <= V(0))))){
                    continue;
                }
                V v_lift = (V(v_i == v_hi) ? (((v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.35)) / V(0.4))})}) * v_size) * V(0.6)) * (V(1) - v_eo)) : V(0));
                V v_yy = (((v_shelfY - (v_h * v_e)) - v_lift) + ((v_eo * v_h) * V(1.05)));
                V v_a = (V(1) - (v_eo * V(0.4)));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(-v_W), (-v_H), (v_W * V(3)), ((v_shelfY + v_H) - V(1))});
                v_ctx.invoke(L"clip"_k);
                V v_col = (V(v_i == v_hi) ? v_heroC : v_pal[(v_b[V(2)] % v_pal[L"length"_k])]);
                v_env.invoke(L"rect"_k, {v_bx, v_yy, v_w, v_h, v_col, v_a, V(false)});
                V v_bc = (V(v_i == v_hi) ? v_htc : root[L"mix"_k]({v_col, v_sc[L"fg"_k], V(0.3)}));
                V v_bandH = maximum({V(2), (v_h * V(0.012))});
                list({V(0.06), V(0.08), V(0.92), V(0.94)}).invoke(L"forEach"_k, {formula([&](Arguments args242) mutable -> V {
                    V v_f = args242[0];
                    return v_env.invoke(L"rect"_k, {v_bx, (v_yy + (v_h * v_f)), v_w, v_bandH, v_bc, (v_a * V(0.75)), V(false)});
                })});
                if(V(v_i == v_hi)){
                    v_env.invoke(L"rect"_k, {(v_bx + (v_w * V(0.2))), (v_yy + (v_h * V(0.11))), (v_w * V(0.6)), (v_size * V(0.8)), v_htc, v_a, V(false)});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_kanjiNum({v_p[L"vol"_k]})}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_size * V(0.46))}, {L"x"_k, (v_bx + (v_w / V(2)))}, {L"y"_k, ((v_yy + (v_h * V(0.11))) + (v_size * V(0.4)))}, {L"color"_k, v_heroC}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    v_env.invoke(L"circle"_k, {(v_bx + (v_w / V(2))), ((v_yy + (v_h * V(0.87))) - (v_size * V(0.3))), (v_size * V(0.26)), V(nullptr), v_htc, maximum({V(1.5), (v_size * V(0.04))}), v_a, V(false)});
                    (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_vt}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_bx + (v_w / V(2)))}, {L"y"_k, ((v_yy + (v_h * V(0.11))) + (v_size * V(1.2)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.24)}, {L"track"_k, V(0.02)}, {L"color"_k, v_htc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.3)})}})}));
                }else{
                    V v_tl = (v_h * (V(0.25) + (V(0.3) * v_b[V(1)])));
                    if(V(v_b[V(3)] > V(0))){
                        v_env.invoke(L"rect"_k, {(v_bx + (v_w * V(0.38))), (v_yy + (v_h * V(0.16))), (v_w * V(0.24)), v_tl, v_bc, (v_a * V(0.55)), V(false)});
                    }
                    if(V(v_b[V(3)] == V(2))){
                        v_env.invoke(L"circle"_k, {(v_bx + (v_w / V(2))), (v_yy + (v_h * V(0.84))), (v_w * V(0.14)), v_bc, V(nullptr), V(0), (v_a * V(0.55)), V(false)});
                    }
                }
                v_ctx.invoke(L"restore"_k);
            }
            return v_bb;
        })}
    })});
    v_reg({L"polaroid"_v, record({
        {L"name"_k, L"ポラロイド"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"labels"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args243) mutable -> V {
            V v_n = args243[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"blur"_k, V(1.6)}, {L"cut"_k, V(1.2)}, {L"drop"_k, V(1.2)}, {L"slice"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args244) mutable -> V {
            V v_rng = args244[0];
            V v_cut = args244[1];
            V v_st = args244[2];
            V v_n = v_cut[L"n"_k];
            V v_k = (V(v_n <= V(5)) ? V(1) : (V(v_n <= V(10)) ? V(2) : V(3)));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"pen"_k, (v_rng.invoke(L"chance"_k, {V(0.6)}) ? L"klee"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v})})}))}, {L"chunks"_k, v_splitK({v_cut[L"text"_k], v_k, v_k})}, {L"tilts"_k, list({v_rng.invoke(L"range"_k, {(-V(7)), V(7)}), v_rng.invoke(L"range"_k, {(-V(7)), V(7)}), v_rng.invoke(L"range"_k, {(-V(7)), V(7)})})}, {L"img"_k, v_rng.invoke(L"pick"_k, {list({L"dark"_v, L"accent"_v, L"dusk"_v})})}, {L"tape"_k, v_rng.invoke(L"chance"_k, {V(0.5)})}});
        })},
        {L"render"_k, formula([=](Arguments args245) mutable -> V {
            V v_env = args245[0];
            V item246 = v_env;
            V v_W = item246[L"W"_k];
            V v_H = item246[L"H"_k];
            V v_sc = item246[L"sc"_k];
            V v_ctx = item246[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_chunks = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k] : list({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_k = v_chunks[L"length"_k];
            V v_C = v_card({v_sc});
            V v_eo = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_fw;
            if(v_port){
                (v_fw = minimum({(v_W * (V(v_k == V(1)) ? V(0.78) : V(0.62))), (((v_H * V(0.78)) / (V(v_k == V(1)) ? V(1.2) : (V(1) + ((v_k - V(1)) * V(0.72))))) / V(1.2))}));
            }else{
                (v_fw = minimum({((v_H * V(0.8)) / V(1.2)), ((v_W * V(0.86)) / (V(v_k == V(1)) ? V(1) : (v_k * V(0.92))))}));
            }
            V v_fh = (v_fw * V(1.2));
            V v_iw = (v_fw * V(0.88));
            V v_pos = formula([=](Arguments args247) mutable -> V {
                V v_i = args247[0];
                if(V(v_k == V(1))){
                    return list({(v_W / V(2)), (v_H / V(2))});
                }
                if(v_port){
                    return list({((v_W / V(2)) + ((((v_i % V(2)) ? V(1) : (-V(1))) * v_W) * V(0.07))), ((v_H / V(2)) + (((v_i - ((v_k - V(1)) / V(2))) * v_fh) * V(0.72)))});
                }
                return list({((v_W / V(2)) + (((v_i - ((v_k - V(1)) / V(2))) * v_fw) * V(0.92))), ((v_H / V(2)) + ((((v_i % V(2)) ? V(1) : (-V(1))) * v_H) * V(0.025)))});
            });
            V v_imgC = (V(v_p[L"img"_k] == L"accent"_v) ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]}), v_C[L"fill"_k], V(1.8)}) : (V(v_p[L"img"_k] == L"dusk"_v) ? root[L"mix"_k]({v_darkest({v_sc}), v_sc[L"accent"_k], V(0.35)}) : v_darkest({v_sc})));
            V v_tc = v_onCol({v_sc, v_imgC});
            V v_bb = V(nullptr);
            v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args248) mutable -> V {
                V v_ch = args248[0];
                V v_i = args248[1];
                V item249 = v_pos({v_i});
                V v_x = item249[0u];
                V v_y = item249[1u];
                V v_t = (V(0.02) + (v_i * V(0.16)));
                V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_t) / V(0.4))})});
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_rot = ((v_p[L"tilts"_k][(v_i % V(3))] * (V(v_k == V(1)) ? V(0.6) : V(1))) + ((V(1) - v_e) * V(14)));
                V v_yy = ((v_y - (((V(1) - v_e) * v_H) * V(0.15))) + (((v_eo * v_H) * V(0.1)) * (v_i + V(1))));
                V v_a = (root[L"clamp"_k]({(v_e * V(2.5))}) * (V(1) - v_eo));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_yy});
                v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
                v_shadowR({v_env, ((-v_fw) / V(2)), ((-v_fh) / V(2)), v_fw, v_fh, (v_fw * V(0.01)), v_a, (v_u * V(0.014))});
                v_env.invoke(L"rect"_k, {((-v_fw) / V(2)), ((-v_fh) / V(2)), v_fw, v_fh, v_C[L"fill"_k], v_a, V(false)});
                if(v_C[L"edge"_k]){
                    v_env.invoke(L"line"_k, {list({list({((-v_fw) / V(2)), ((-v_fh) / V(2))}), list({(v_fw / V(2)), ((-v_fh) / V(2))}), list({(v_fw / V(2)), (v_fh / V(2))}), list({((-v_fw) / V(2)), (v_fh / V(2))}), list({((-v_fw) / V(2)), ((-v_fh) / V(2))})}), v_C[L"line"_k], V(1.2), v_a, V(false)});
                }
                V v_ix = ((-v_iw) / V(2));
                V v_iy = (((-v_fh) / V(2)) + (v_fw * V(0.06)));
                V v_dev = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - v_t) - V(0.1)) / V(0.9))})});
                v_env.invoke(L"rect"_k, {v_ix, v_iy, v_iw, v_iw, root[L"mix"_k]({root[L"mix"_k]({v_C[L"fill"_k], v_sc[L"sub"_k], V(0.35)}), v_imgC, v_dev}), v_a, V(false)});
                v_env.invoke(L"circle"_k, {(v_ix + (v_iw * V(0.72))), (v_iy + (v_iw * V(0.26))), (v_iw * V(0.3)), root[L"rgba"_k]({v_lightest({v_sc}), (V(0.07) * v_dev)}), V(nullptr), V(0), v_a, V(false)});
                v_env.invoke(L"circle"_k, {(v_ix + (v_iw * V(0.72))), (v_iy + (v_iw * V(0.26))), (v_iw * V(0.16)), root[L"rgba"_k]({v_lightest({v_sc}), (V(0.08) * v_dev)}), V(nullptr), V(0), v_a, V(false)});
                if(v_p[L"tape"_k]){
                    v_env.invoke(L"rect"_k, {((-v_fw) * V(0.16)), (((-v_fh) / V(2)) - (v_fw * V(0.05))), (v_fw * V(0.32)), (v_fw * V(0.1)), root[L"rgba"_k]({v_lightest({v_sc}), V(0.55)}), v_a, V(false)});
                }
                V v_fb = v_fitBlock({v_ch, v_p[L"font"_k], (v_iw * V(0.84)), (v_iw * V(0.7)), record({{L"lead"_k, V(1.1)}}), V(3)});
                V v_r = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, minimum({v_fb[L"size"_k], (v_iw * V(0.34))})}, {L"x"_k, V(0)}, {L"y"_k, (v_iy + (v_iw / V(2)))}, {L"lead"_k, V(1.1)}, {L"color"_k, v_tc}, {L"alpha"_k, (V(0.25) + (V(0.75) * v_dev))}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_t + V(0.15))})}})});
                V v_capA = (root[L"clamp"_k]({(((v_env[L"lt"_k] - v_t) - V(0.5)) / V(0.4))}) * v_a);
                V v_cap = (V(v_i == (v_k - V(1))) ? ([&](V t)->V{return bool(t) ? t : root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]});})(v_romajiOf({v_env})) : (((L"No."_v + v_lineNo({v_env})) + L"-"_v) + (v_i + V(1))));
                if(V(v_capA > V(0.01))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_cap.invoke(L"slice"_k, {V(0), V(20)})}, {L"font"_k, v_p[L"pen"_k]}, {L"size"_k, minimum({(v_fw * V(0.07)), ((v_fw * V(0.84)) / maximum({V(6), (v_cap[L"length"_k] * V(0.62))}))})}, {L"x"_k, V(0)}, {L"y"_k, ((v_iy + v_iw) + ((((v_fh / V(2)) - v_iy) - v_iw) * V(0.5)))}, {L"rot"_k, (-V(2))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_capA * V(0.85))}, {L"ghost"_k, V(false)}})});
                }
                v_ctx.invoke(L"restore"_k);
                if(v_r){
                    (v_bb = root[L"unionBB"_k]({v_bb, v_box({(v_x - (v_fw / V(2))), (v_yy - (v_fh / V(2))), (v_x + (v_fw / V(2))), (v_yy + (v_fh / V(2)))})}));
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    bindFormula(v_perfRect, [=](Arguments args250) mutable -> V {
        V v_env = args250[0];
        V v_x = args250[1];
        V v_y = args250[2];
        V v_w = args250[3];
        V v_h = args250[4];
        V v_hole = args250[5];
        V v_col = args250[6];
        V v_a = args250[7];
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v))){
            return V{};
        }
        V v_ctx = v_env[L"ctx"_k];
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        (v_ctx.at(L"fillStyle"_k) = v_col);
        v_ctx.invoke(L"beginPath"_k);
        V v_nx = maximum({V(2), round((v_w / (v_hole * V(3.2))))});
        V v_ny = maximum({V(2), round((v_h / (v_hole * V(3.2))))});
        for(V v_i = V(0); V(v_i <= v_nx); (v_i++)){
            verifyBudget();
            V v_xx = (v_x + ((v_w * v_i) / v_nx));
            v_ctx.invoke(L"moveTo"_k, {(v_xx + v_hole), v_y});
            v_ctx.invoke(L"arc"_k, {v_xx, v_y, v_hole, V(0), root[L"TAU"_k]});
            v_ctx.invoke(L"moveTo"_k, {(v_xx + v_hole), (v_y + v_h)});
            v_ctx.invoke(L"arc"_k, {v_xx, (v_y + v_h), v_hole, V(0), root[L"TAU"_k]});
        }
        for(V v_j = V(1); V(v_j < v_ny); (v_j++)){
            verifyBudget();
            V v_yy = (v_y + ((v_h * v_j) / v_ny));
            v_ctx.invoke(L"moveTo"_k, {(v_x + v_hole), v_yy});
            v_ctx.invoke(L"arc"_k, {v_x, v_yy, v_hole, V(0), root[L"TAU"_k]});
            v_ctx.invoke(L"moveTo"_k, {((v_x + v_w) + v_hole), v_yy});
            v_ctx.invoke(L"arc"_k, {(v_x + v_w), v_yy, v_hole, V(0), root[L"TAU"_k]});
        }
        v_ctx.invoke(L"fill"_k);
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    v_reg({L"stampSheet"_v, record({
        {L"name"_k, L"切手シート"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"tile"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args251) mutable -> V {
            V v_n = args251[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"pop"_k, V(1.4)}, {L"cut"_k, V(1.3)}, {L"blur"_k, V(1.1)}})},
        {L"plan"_k, formula([=](Arguments args252) mutable -> V {
            V v_rng = args252[0];
            V v_cut = args252[1];
            V v_st = args252[2];
            V v_port = v_portOf({v_cut});
            V v_cols = (v_port ? V(3) : V(5));
            V v_rows = (v_port ? V(5) : V(3));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"cols"_k, v_cols}, {L"rows"_k, v_rows}, {L"hc"_k, (v_port ? v_rng.invoke(L"int"_k, {V(0), V(1)}) : V(1))}, {L"hr"_k, (v_port ? V(1) : v_rng.invoke(L"int"_k, {V(0), V(1)}))}, {L"val"_k, v_rng.invoke(L"pick"_k, {list({V(63), V(84), V(94), V(110), V(120), V(140)})})}, {L"motif"_k, v_rng.invoke(L"pick"_k, {list({L"circle"_v, L"wave"_v, L"char"_v})})}, {L"tear"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args253) mutable -> V {
            V v_env = args253[0];
            V item254 = v_env;
            V v_W = item254[L"W"_k];
            V v_H = item254[L"H"_k];
            V v_sc = item254[L"sc"_k];
            V v_ctx = item254[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_cols = v_p[L"cols"_k];
            V v_rows = v_p[L"rows"_k];
            V v_C = v_card({v_sc});
            V v_cell = minimum({((v_W * V(0.86)) / (v_cols + V(0.4))), ((v_H * V(0.84)) / (v_rows + V(0.6)))});
            V v_sw = (v_cols * v_cell);
            V v_sh = (v_rows * v_cell);
            V v_sx = ((v_W / V(2)) - (v_sw / V(2)));
            V v_sy = (((v_H / V(2)) - (v_sh / V(2))) + (v_cell * V(0.1)));
            V v_m = (v_cell * V(0.2));
            V v_sa = (v_tin({v_env, V(0), V(0.35), v_E[L"outCubic"_k]}) * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.5)) / V(0.5))})));
            if(V(v_sa <= V(0.01))){
                return V(nullptr);
            }
            v_shadowR({v_env, (v_sx - v_m), (v_sy - (v_m * V(1.8))), (v_sw + (v_m * V(2))), (v_sh + (v_m * V(2.8))), V(0), v_sa, (v_u * V(0.012))});
            v_env.invoke(L"rect"_k, {(v_sx - v_m), (v_sy - (v_m * V(1.8))), (v_sw + (v_m * V(2))), (v_sh + (v_m * V(2.8))), v_C[L"fill"_k], v_sa, V(false)});
            if(v_C[L"edge"_k]){
                v_env.invoke(L"line"_k, {list({list({(v_sx - v_m), (v_sy - (v_m * V(1.8)))}), list({((v_sx + v_sw) + v_m), (v_sy - (v_m * V(1.8)))}), list({((v_sx + v_sw) + v_m), ((v_sy + v_sh) + v_m)}), list({(v_sx - v_m), ((v_sy + v_sh) + v_m)}), list({(v_sx - v_m), (v_sy - (v_m * V(1.8)))})}), v_C[L"line"_k], V(1.2), v_sa, V(false)});
            }
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (((((L"JIZURA POST  ·  "_v + v_p[L"val"_k]) + L" × "_v) + ((v_cols * v_rows) - V(3))) + L"  ·  No."_v) + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, minimum({(v_ls * V(0.8)), (v_m * V(0.7))})}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, v_sx}, {L"y"_k, (v_sy - (v_m * V(0.9)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_sa * V(0.7))}, {L"ghost"_k, V(false)}})});
            V v_port2 = V(v_rows > v_cols);
            V v_spc = (v_port2 ? V(2) : V(3));
            V v_spr = (v_port2 ? V(3) : V(2));
            V v_hc = minimum({v_p[L"hc"_k], (v_cols - v_spc)});
            V v_hr = minimum({v_p[L"hr"_k], (v_rows - v_spr)});
            V v_tones = list({v_plateCol({v_sc, list({v_sc[L"accent"_k]}), v_C[L"fill"_k], V(1.3)}), root[L"mix"_k]({v_C[L"fill"_k], v_C[L"text"_k], V(0.18)}), v_plateCol({v_sc, list({v_sc[L"accent2"_k], v_sc[L"sub"_k]}), v_C[L"fill"_k], V(1.3)}), root[L"mix"_k]({v_C[L"fill"_k], v_sc[L"accent"_k], V(0.45)})});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_first = ([&](V t)->V{return bool(t) ? t : L""_v;})(v_strip({v_t0})[V(0)]);
            V v_hole = (v_cell * V(0.035));
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                for(V v_c = V(0); V(v_c < v_cols); (v_c++)){
                    verifyBudget();
                    V v_hero = ([&](V t)->V{return bool(t) ? V(v_r < (v_hr + v_spr)) : t;})(([&](V t)->V{return bool(t) ? V(v_r >= v_hr) : t;})(([&](V t)->V{return bool(t) ? V(v_c < (v_hc + v_spc)) : t;})(V(v_c >= v_hc))));
                    if(v_hero){
                        continue;
                    }
                    V v_e = (v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.05)) - ((v_c + v_r) * V(0.03))) / V(0.3))}), V(1.5)}) * v_out);
                    if(V(v_e <= V(0.01))){
                        continue;
                    }
                    V v_x = (v_sx + (v_c * v_cell));
                    V v_y = (v_sy + (v_r * v_cell));
                    V v_pad = (v_cell * V(0.1));
                    V v_tone = v_tones[((v_c + (v_r * V(2))) % v_tones[L"length"_k])];
                    V v_tt = v_onCol({v_sc, v_tone});
                    V v_q = ((v_cell - (v_pad * V(2))) * v_e);
                    V v_ox = ((v_x + (v_cell / V(2))) - (v_q / V(2)));
                    V v_oy = ((v_y + (v_cell / V(2))) - (v_q / V(2)));
                    v_env.invoke(L"rect"_k, {v_ox, v_oy, v_q, v_q, v_tone, V(1), V(false)});
                    if(V(v_e > V(0.6))){
                        V v_cxm = (v_x + (v_cell / V(2)));
                        V v_cym = (v_y + (v_cell / V(2)));
                        if(V(v_p[L"motif"_k] == L"circle"_v)){
                            v_env.invoke(L"circle"_k, {v_cxm, (v_cym + (v_q * V(0.08))), (v_q * V(0.24)), V(nullptr), v_tt, maximum({V(1.5), (v_q * V(0.03))}), V(0.6), V(false)});
                        }else{
                            if(V(v_p[L"motif"_k] == L"wave"_v)){
                                V v_pts = list({});
                                for(V v_i = V(0); V(v_i <= V(16)); (v_i++)){
                                    verifyBudget();
                                    v_pts.invoke(L"push"_k, {list({((v_ox + (v_q * V(0.15))) + (((v_q * V(0.7)) * v_i) / V(16))), ((v_cym + (v_q * V(0.1))) + ((V(std::sin(((((v_i / V(16)) * root[L"TAU"_k]) * V(1.5))).number())) * v_q) * V(0.08)))})});
                                }
                                v_env.invoke(L"line"_k, {v_pts, v_tt, maximum({V(1.5), (v_q * V(0.03))}), V(0.6), V(false)});
                            }else{
                                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_first}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_q * V(0.45))}, {L"x"_k, v_cxm}, {L"y"_k, (v_cym + (v_q * V(0.08)))}, {L"color"_k, v_tt}, {L"alpha"_k, V(0.5)}, {L"ghost"_k, V(false)}})});
                            }
                        }
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_p[L"val"_k])}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_q * V(0.16))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_ox + (v_q * V(0.08)))}, {L"y"_k, (v_oy + (v_q * V(0.13)))}, {L"color"_k, v_tt}, {L"alpha"_k, V(0.9)}, {L"ghost"_k, V(false)}})});
                    }
                }
            }
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                for(V v_c = V(0); V(v_c < v_cols); (v_c++)){
                    verifyBudget();
                    v_perfRect({v_env, (v_sx + (v_c * v_cell)), (v_sy + (v_r * v_cell)), v_cell, v_cell, v_hole, (V(v_sc[L"bg"_k] == v_C[L"fill"_k]) ? root[L"mix"_k]({v_C[L"fill"_k], v_C[L"text"_k], V(0.2)}) : v_sc[L"bg"_k]), (v_sa * V(0.9))});
                }
            }
            V v_hx = (v_sx + (v_hc * v_cell));
            V v_hy = (v_sy + (v_hr * v_cell));
            V v_hw = (v_cell * v_spc);
            V v_hh = (v_cell * v_spr);
            V v_hs = minimum({v_hw, v_hh});
            V v_he = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.12)) / V(0.35))}), V(1.3)});
            V v_tear = (v_p[L"tear"_k] ? v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) : V(0));
            V v_ha = (root[L"clamp"_k]({(v_he * V(2))}) * (v_p[L"tear"_k] ? (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.6)) / V(0.4))})) : v_out));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {((v_hx + (v_hw / V(2))) + ((v_tear * v_cell) * V(0.4))), ((v_hy + (v_hh / V(2))) - ((v_tear * v_cell) * V(0.8)))});
            v_ctx.invoke(L"rotate"_k, {(((v_tear * V(14)) + ((V(1) - v_he) * (-V(6)))) * root[L"DEG"_k])});
            v_ctx.invoke(L"scale"_k, {((V(0.9) + (V(0.1) * v_he)) + (v_tear * V(0.06))), ((V(0.9) + (V(0.1) * v_he)) + (v_tear * V(0.06)))});
            if(V(v_tear > V(0))){
                v_shadowR({v_env, ((-v_hw) / V(2)), ((-v_hh) / V(2)), v_hw, v_hh, V(0), v_ha, ((v_u * V(0.02)) * (V(1) + (v_tear * V(2))))});
            }
            v_env.invoke(L"rect"_k, {((-v_hw) / V(2)), ((-v_hh) / V(2)), v_hw, v_hh, v_C[L"fill"_k], v_ha, V(false)});
            v_perfRect({v_env, ((-v_hw) / V(2)), ((-v_hh) / V(2)), v_hw, v_hh, (v_hole * V(1.2)), (V(v_sc[L"bg"_k] == v_C[L"fill"_k]) ? root[L"mix"_k]({v_C[L"fill"_k], v_C[L"text"_k], V(0.2)}) : v_sc[L"bg"_k]), v_ha});
            V v_ip = (v_hs * V(0.07));
            V v_heroC = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]}), v_C[L"fill"_k], V(1.8)});
            v_env.invoke(L"rect"_k, {(((-v_hw) / V(2)) + v_ip), (((-v_hh) / V(2)) + v_ip), (v_hw - (v_ip * V(2))), (v_hh - (v_ip * V(2))), v_heroC, v_ha, V(false)});
            V v_htc = v_onCol({v_sc, v_heroC});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_p[L"val"_k])}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_hs * V(0.1))}, {L"align"_k, L"left"_v}, {L"x"_k, (((-v_hw) / V(2)) + (v_ip * V(1.8)))}, {L"y"_k, (((-v_hh) / V(2)) + (v_ip * V(2.4)))}, {L"color"_k, v_htc}, {L"alpha"_k, v_ha}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"LYRIC  "_v + v_lineNo({v_env}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_hs * V(0.045))}, {L"track"_k, V(0.3)}, {L"align"_k, L"right"_v}, {L"x"_k, ((v_hw / V(2)) - (v_ip * V(1.8)))}, {L"y"_k, ((v_hh / V(2)) - (v_ip * V(1.9)))}, {L"color"_k, v_htc}, {L"alpha"_k, (v_ha * V(0.8))}, {L"ghost"_k, V(false)}})});
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_hw * V(0.76)), (v_hh * V(0.56)), record({{L"lead"_k, V(1.08)}}), V(3)});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, minimum({v_fb[L"size"_k], (v_hs * V(0.34))})}, {L"x"_k, V(0)}, {L"y"_k, (v_hs * V(0.03))}, {L"lead"_k, V(1.08)}, {L"color"_k, v_htc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.15)})}})});
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({v_hx, v_hy, (v_hx + v_hw), (v_hy + v_hh)}) : V(nullptr));
        })}
    })});
    v_reg({L"postcard"_v, record({
        {L"name"_k, L"はがき"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"vcols"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args255) mutable -> V {
            V v_n = args255[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"blur"_k, V(1.3)}, {L"type"_k, V(1.3)}, {L"wipe"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args256) mutable -> V {
            V v_rng = args256[0];
            V v_cut = args256[1];
            V v_st = args256[2];
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.4)}) ? L"klee"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})}))}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(5)), V(5)})}, {L"val"_k, v_rng.invoke(L"pick"_k, {list({V(63), V(85), V(110)})})}, {L"zip"_k, from(record({{L"length"_k, V(7)}}), formula([=](Arguments ) mutable -> V {
                return v_rng.invoke(L"int"_k, {V(0), V(9)});
            })).invoke(L"join"_k, {L""_v})}, {L"mark"_k, v_rng.invoke(L"range"_k, {(-V(18)), V(18)})}, {L"stamp"_k, v_rng.invoke(L"pick"_k, {list({L"circle"_v, L"mount"_v, L"wave"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args258) mutable -> V {
            V v_env = args258[0];
            V item259 = v_env;
            V v_W = item259[L"W"_k];
            V v_H = item259[L"H"_k];
            V v_sc = item259[L"sc"_k];
            V v_ctx = item259[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_C = v_card({v_sc});
            V v_vertCard = v_port;
            V v_cw = (v_vertCard ? minimum({(v_W * V(0.8)), ((v_H * V(0.8)) / V(1.48))}) : minimum({(v_W * V(0.66)), ((v_H * V(0.84)) * V(1.48))}));
            V v_ch = (v_vertCard ? (v_cw * V(1.48)) : (v_cw / V(1.48)));
            V v_ein = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.55))})});
            V v_eo = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_a = (root[L"clamp"_k]({(v_ein * V(2))}) * (V(1) - v_eo));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_cx = (((v_W / V(2)) - (((V(1) - v_ein) * v_W) * V(0.4))) + ((v_eo * v_W) * V(0.3)));
            V v_cy = ((v_H / V(2)) + (((V(1) - v_ein) * v_H) * V(0.05)));
            V v_rot = ((v_p[L"tilt"_k] + ((V(1) - v_ein) * (-V(18)))) + (v_eo * V(10)));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
            V v_x0 = ((-v_cw) / V(2));
            V v_y0 = ((-v_ch) / V(2));
            v_shadowR({v_env, v_x0, v_y0, v_cw, v_ch, (v_cw * V(0.012)), v_a, (v_u * V(0.016))});
            v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_cw, v_ch, (v_cw * V(0.012)), v_C[L"fill"_k], v_a, V(false), (v_C[L"edge"_k] ? v_C[L"line"_k] : V(nullptr)), V(1.2)});
            V v_red = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_C[L"text"_k]}), v_C[L"fill"_k], V(1.8)});
            V v_m = (minimum({v_cw, v_ch}) * V(0.07));
            V v_stw = (minimum({v_cw, v_ch}) * V(0.2));
            V v_sth = (v_stw * V(1.2));
            V v_stx = (v_x0 + v_m);
            V v_sty = (v_y0 + v_m);
            V v_stC = v_plateCol({v_sc, list({v_sc[L"accent2"_k], v_sc[L"accent"_k], v_sc[L"ink"_k]}), v_C[L"fill"_k], V(1.5)});
            v_env.invoke(L"rect"_k, {v_stx, v_sty, v_stw, v_sth, v_stC, v_a, V(false)});
            v_perfRect({v_env, v_stx, v_sty, v_stw, v_sth, (v_stw * V(0.035)), v_C[L"fill"_k], v_a});
            V v_stt = v_onCol({v_sc, v_stC});
            if(V(v_p[L"stamp"_k] == L"circle"_v)){
                v_env.invoke(L"circle"_k, {(v_stx + (v_stw / V(2))), (v_sty + (v_sth * V(0.56))), (v_stw * V(0.26)), v_stt, V(nullptr), V(0), (v_a * V(0.8)), V(false)});
            }else{
                if(V(v_p[L"stamp"_k] == L"mount"_v)){
                    v_env.invoke(L"poly"_k, {list({list({(v_stx + (v_stw * V(0.12))), (v_sty + (v_sth * V(0.78)))}), list({(v_stx + (v_stw * V(0.5))), (v_sty + (v_sth * V(0.3)))}), list({(v_stx + (v_stw * V(0.88))), (v_sty + (v_sth * V(0.78)))})}), v_stt, (v_a * V(0.8)), V(false)});
                }else{
                    V v_pts = list({});
                    for(V v_i = V(0); V(v_i <= V(12)); (v_i++)){
                        verifyBudget();
                        v_pts.invoke(L"push"_k, {list({(v_stx + (v_stw * (V(0.12) + ((V(0.76) * v_i) / V(12))))), ((v_sty + (v_sth * V(0.6))) + ((V(std::sin((((v_i / V(12)) * root[L"TAU"_k])).number())) * v_sth) * V(0.08)))})});
                    }
                    v_env.invoke(L"line"_k, {v_pts, v_stt, maximum({V(2), (v_stw * V(0.05))}), v_a, V(false)});
                }
            }
            v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_p[L"val"_k])}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_stw * V(0.2))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_stx + (v_stw * V(0.1)))}, {L"y"_k, (v_sty + (v_sth * V(0.14)))}, {L"color"_k, v_stt}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            V v_bs = (minimum({v_cw, v_ch}) * V(0.062));
            V v_gap = (v_bs * V(0.22));
            V v_zx1 = ((v_x0 + v_cw) - v_m);
            V v_zy = (v_y0 + (v_m * V(0.9)));
            V v_za = (v_tin({v_env, V(0.25), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            for(V v_i = V(0); V(v_i < V(7)); (v_i++)){
                verifyBudget();
                V v_bx = ((v_zx1 - ((V(7) - v_i) * (v_bs + v_gap))) - (V(v_i < V(3)) ? (v_gap * V(1.5)) : V(0)));
                v_env.invoke(L"rrect"_k, {v_bx, v_zy, v_bs, (v_bs * V(1.25)), (v_bs * V(0.08)), V(nullptr), v_za, V(false), v_red, maximum({V(1.2), (v_bs * V(0.06))})});
                if(V(v_i == V(3))){
                    v_env.invoke(L"line"_k, {list({list({(v_bx - (v_gap * V(2.2))), (v_zy + (v_bs * V(0.62)))}), list({(v_bx - (v_gap * V(0.6))), (v_zy + (v_bs * V(0.62)))})}), v_red, maximum({V(1.2), (v_bs * V(0.06))}), v_za, V(false)});
                }
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"zip"_k][v_i]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_bs * V(0.8))}, {L"x"_k, (v_bx + (v_bs / V(2)))}, {L"y"_k, (v_zy + (v_bs * V(0.66)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_za * V(0.9))}, {L"ghost"_k, V(false)}})});
            }
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (v_vertCard ? L"郵便はがき"_v : L"POST CARD"_v)}, {L"font"_k, (v_vertCard ? v_serifF({v_env}) : v_monoF({v_env}))}, {L"size"_k, (v_ls * (v_vertCard ? V(1.2) : V(0.9)))}, {L"track"_k, V(0.5)}, {L"x"_k, (v_vertCard ? V(0) : (v_x0 + (v_cw * V(0.46))))}, {L"y"_k, (v_vertCard ? (((v_y0 + v_m) + v_sth) + (v_ls * V(0.9))) : (v_y0 + (v_m * V(0.75))))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_a * V(0.75))}, {L"ghost"_k, V(false)}})});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_bb;
            V v_la = (v_tin({v_env, V(0.2), V(0.5), v_E[L"outCubic"_k]}) * v_out);
            if(([&](V t)->V{return bool(t) ? V(!v_hasLatin({v_t0})) : t;})(v_vertCard)){
                V v_top = (((v_y0 + v_m) + v_sth) + (v_ls * V(2.4)));
                V v_bot = ((v_y0 + v_ch) - (v_m * V(1.4)));
                V v_fb = v_fitBlock({v_strip({v_t0}), v_p[L"font"_k], (v_cw * V(0.5)), ((v_bot - v_top) * V(0.84)), record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.06)}}), V(2)});
                V v_size = minimum({v_fb[L"size"_k], (v_cw * V(0.2))});
                V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.06)}})});
                V v_lx = (v_x0 + (v_cw * V(0.62)));
                for(V v_i = V(0); V(v_i < V(4)); (v_i++)){
                    verifyBudget();
                    V v_xx = (v_x0 + (v_cw * (V(0.84) - (v_i * V(0.2)))));
                    v_leaderV({v_env, v_xx, v_top, v_bot, v_C[L"text"_k], (v_la * V(0.3)), (v_ls * V(0.45)), maximum({V(1), (v_ls * V(0.05))})});
                }
                V v_ty = (v_top + (maximum({V(0), (((v_bot - v_top) - v_mm[L"h"_k]) - (v_size * V(1.3)))}) * V(0.3)));
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_lx}, {L"y"_k, v_ty}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.06)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.3)})}})}));
                V v_lastLen = root[L"glyphCount"_k]({v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v}).invoke(L"pop"_k)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"様"_v}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_size * V(0.7))}, {L"x"_k, (v_lx - (((v_fb[L"lines"_k] - V(1)) * v_size) * V(0.65)))}, {L"y"_k, ((v_ty + ((v_lastLen * v_size) * V(1.06))) + (v_size * V(0.75)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, v_la}, {L"ghost"_k, V(false)}})});
            }else{
                V v_top = (((v_y0 + v_m) + v_sth) + (v_ls * V(1.8)));
                V v_bot = ((v_y0 + v_ch) - v_m);
                V v_lines = V(4);
                V v_lh = ((v_bot - v_top) / v_lines);
                for(V v_i = V(1); V(v_i <= v_lines); (v_i++)){
                    verifyBudget();
                    v_leader({v_env, (v_x0 + v_m), ((v_x0 + v_cw) - v_m), (v_top + (v_lh * v_i)), v_C[L"text"_k], (v_la * V(0.3)), (v_ls * V(0.45)), maximum({V(1), (v_ls * V(0.05))})});
                }
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_cw - (v_m * V(2.4))), (v_lh * V(2.4)), record({{L"lead"_k, V(1.2)}, {L"track"_k, V(0.02)}}), V(2)});
                V v_size = minimum({v_fb[L"size"_k], (v_lh * V(1.05))});
                V v_nL = v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v})[L"length"_k];
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_x0 + (v_m * V(1.2)))}, {L"y"_k, ((v_top + (v_lh * (V(v_nL > V(1)) ? V(2.5) : V(2)))) - (v_size * V(0.3)))}, {L"align"_k, L"left"_v}, {L"lead"_k, (v_lh / v_size)}, {L"track"_k, V(0.02)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.3)})}})}));
            }
            V v_pt = (((v_env[L"lt"_k] - v_env[L"cut"_k][L"inDur"_k]) - V(0.2)) / V(0.18));
            if(V(v_pt > V(0))){
                V v_q = root[L"lerp"_k]({V(1.4), V(1), v_E[L"outBack"_k]({root[L"clamp"_k]({v_pt}), V(1.3)})});
                V v_pa = ((root[L"clamp"_k]({(v_pt * V(3))}) * v_out) * V(0.85));
                V v_R = (v_stw * V(0.62));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_stx + (v_stw * V(0.95))), (v_sty + (v_sth * V(0.62)))});
                v_ctx.invoke(L"rotate"_k, {(v_p[L"mark"_k] * root[L"DEG"_k])});
                v_ctx.invoke(L"scale"_k, {v_q, v_q});
                v_env.invoke(L"circle"_k, {V(0), V(0), v_R, V(nullptr), v_C[L"text"_k], maximum({V(1.5), (v_R * V(0.05))}), v_pa, V(false)});
                v_env.invoke(L"circle"_k, {V(0), V(0), (v_R * V(0.8)), V(nullptr), v_C[L"text"_k], maximum({V(1), (v_R * V(0.025))}), v_pa, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_R * V(0.26))}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, v_pa}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"line"_k, {list({list({((-v_R) * V(0.8)), ((-v_R) * V(0.36))}), list({(v_R * V(0.8)), ((-v_R) * V(0.36))})}), v_C[L"text"_k], maximum({V(1), (v_R * V(0.025))}), v_pa, V(false)});
                v_env.invoke(L"line"_k, {list({list({((-v_R) * V(0.8)), (v_R * V(0.36))}), list({(v_R * V(0.8)), (v_R * V(0.36))})}), v_C[L"text"_k], maximum({V(1), (v_R * V(0.025))}), v_pa, V(false)});
                for(V v_k2 = V(0); V(v_k2 < V(3)); (v_k2++)){
                    verifyBudget();
                    V v_pts = list({});
                    for(V v_i = V(0); V(v_i <= V(20)); (v_i++)){
                        verifyBudget();
                        v_pts.invoke(L"push"_k, {list({((v_R * V(1.15)) + ((v_i * v_R) * V(0.1))), ((((v_k2 - V(1)) * v_R) * V(0.32)) + ((V(std::sin(((v_i * V(0.9))).number())) * v_R) * V(0.08)))})});
                    }
                    v_env.invoke(L"line"_k, {v_pts, v_C[L"text"_k], maximum({V(1.5), (v_R * V(0.04))}), v_pa, V(false)});
                }
                v_ctx.invoke(L"restore"_k);
            }
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({(v_cx - (v_cw / V(2))), (v_cy - (v_ch / V(2))), (v_cx + (v_cw / V(2))), (v_cy + (v_ch / V(2)))}) : V(nullptr));
        })}
    })});
    v_reg({L"letterPaper"_v, record({
        {L"name"_k, L"便箋"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.9)},
        {L"ae"_k, L"vcols"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args260) mutable -> V {
            V v_n = args260[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(22)) : t;})(V(v_n >= V(1)));
        })},
        {L"portrait"_k, V(1.1)},
        {L"enterBias"_k, record({{L"type"_k, V(1.8)}, {L"wipe"_k, V(1.5)}, {L"blur"_k, V(1.3)}, {L"slice"_k, V(0.4)}, {L"stretch"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args261) mutable -> V {
            V v_rng = args261[0];
            V v_cut = args261[1];
            V v_st = args261[2];
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.5)}) ? L"klee"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v})})}))}, {L"variant"_k, (v_hasLatin({v_cut[L"text"_k]}) ? L"yoko"_v : v_rng.invoke(L"pick"_k, {list({L"tate"_v, L"tate"_v, L"yoko"_v})}))}, {L"rule"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"accent"_v, L"sub"_v})})}, {L"sign"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args262) mutable -> V {
            V v_env = args262[0];
            V item263 = v_env;
            V v_W = item263[L"W"_k];
            V v_H = item263[L"H"_k];
            V v_sc = item263[L"sc"_k];
            V v_ctx = item263[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_C = v_card({v_sc});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_tate = V(v_p[L"variant"_k] == L"tate"_v);
            V v_pw;
            V v_ph;
            if(v_tate){
                (v_pw = (v_port ? (v_W * V(0.88)) : minimum({(v_W * V(0.8)), ((v_H * V(0.86)) * V(1.45))})));
                (v_ph = (v_port ? minimum({(v_H * V(0.74)), (v_pw * V(1.5))}) : (v_pw / V(1.45))));
            }else{
                (v_ph = (v_port ? minimum({(v_H * V(0.8)), ((v_W * V(0.9)) * V(1.35))}) : (v_H * V(0.86))));
                (v_pw = (v_port ? (v_ph / V(1.35)) : minimum({(v_W * V(0.8)), (v_ph * V(1.1))})));
            }
            V v_x0 = ((v_W / V(2)) - (v_pw / V(2)));
            V v_y0 = (((v_H / V(2)) - (v_ph / V(2))) + (v_port ? ((((V(1) - v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))})})) * v_H) * V(0.25)) + ((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * v_H) * V(0.05))) : V(0)));
            V v_ruleC = (V(v_p[L"rule"_k] == L"accent"_v) ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), v_C[L"fill"_k], V(1.6)}) : root[L"mix"_k]({v_C[L"fill"_k], v_C[L"text"_k], V(0.4)}));
            V v_lw = maximum({V(1.5), (v_u * V(0.002))});
            V v_fadeOut = (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.55)) / V(0.45))}));
            V v_uf = (v_port ? V(1) : v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_ltU({v_env}) - V(0.05)) / V(0.45))})}));
            V v_fold = (v_port ? V(0) : v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_pOutU({v_env}) / V(0.7))})}));
            V v_k = (v_uf * (V(1) - v_fold));
            V v_a0 = (v_tin({v_env, V(0), V(0.2), v_E[L"outCubic"_k]}) * v_fadeOut);
            if(V(v_a0 <= V(0.01))){
                return V(nullptr);
            }
            V v_third = (v_port ? (v_ph / V(3)) : (v_tate ? (v_pw / V(3)) : (v_ph / V(3))));
            V v_vis = list({list({(v_x0 + (v_third * (v_tate ? (V(1) - v_k) : V(0)))), (v_y0 + (v_tate ? V(0) : (v_third * (V(1) - v_k))))}), list({(v_tate ? (v_third * (V(1) + (V(2) * v_k))) : v_pw), (v_tate ? v_ph : (v_third * (V(1) + (V(2) * v_k))))})});
            v_shadowR({v_env, v_vis[V(0)][V(0)], v_vis[V(0)][V(1)], v_vis[V(1)][V(0)], v_vis[V(1)][V(1)], V(0), v_a0, (v_u * V(0.014))});
            v_env.invoke(L"rect"_k, {v_vis[V(0)][V(0)], v_vis[V(0)][V(1)], v_vis[V(1)][V(0)], v_vis[V(1)][V(1)], v_C[L"fill"_k], v_a0, V(false)});
            if(v_C[L"edge"_k]){
                v_env.invoke(L"line"_k, {list({list({v_vis[V(0)][V(0)], v_vis[V(0)][V(1)]}), list({(v_vis[V(0)][V(0)] + v_vis[V(1)][V(0)]), v_vis[V(0)][V(1)]}), list({(v_vis[V(0)][V(0)] + v_vis[V(1)][V(0)]), (v_vis[V(0)][V(1)] + v_vis[V(1)][V(1)])}), list({v_vis[V(0)][V(0)], (v_vis[V(0)][V(1)] + v_vis[V(1)][V(1)])}), list({v_vis[V(0)][V(0)], v_vis[V(0)][V(1)]})}), v_C[L"line"_k], V(1.2), v_a0, V(false)});
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {v_vis[V(0)][V(0)], v_vis[V(0)][V(1)], v_vis[V(1)][V(0)], v_vis[V(1)][V(1)]});
            v_ctx.invoke(L"clip"_k);
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_bb = V(nullptr);
            V v_mT = (v_ph * V(0.1));
            V v_mS = (v_pw * V(0.06));
            if(v_tate){
                V v_top = (v_y0 + v_mT);
                V v_bot = ((v_y0 + v_ph) - v_mT);
                v_env.invoke(L"rect"_k, {(v_x0 + v_mS), (v_top - (v_lw * V(4))), (v_pw - (v_mS * V(2))), (v_lw * V(2.5)), v_ruleC, v_a0, V(false)});
                v_env.invoke(L"rect"_k, {(v_x0 + v_mS), (v_bot + (v_lw * V(1.5))), (v_pw - (v_mS * V(2))), (v_lw * V(2.5)), v_ruleC, v_a0, V(false)});
                V v_fb = v_fitBlock({v_strip({v_t0}), v_p[L"font"_k], (v_port ? (v_pw * V(0.6)) : (v_third * V(0.9))), ((v_bot - v_top) * V(0.92)), record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.55)}, {L"track"_k, V(0.08)}}), V(3)});
                V v_size = minimum({v_fb[L"size"_k], (v_u * (v_port ? V(0.17) : V(0.13)))});
                V v_pitch = (v_size * V(1.55));
                V v_nl = v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v})[L"length"_k];
                V v_base = ((v_W / V(2)) - ((v_nl / V(2)) * v_pitch));
                V v_iMin = V(std::ceil(((((v_x0 + v_mS) - v_base) / v_pitch)).number()));
                V v_iMax = V(std::floor((((((v_x0 + v_pw) - v_mS) - v_base) / v_pitch)).number()));
                for(V v_i = v_iMin; V(v_i <= v_iMax); (v_i++)){
                    verifyBudget();
                    v_env.invoke(L"line"_k, {list({list({(v_base + (v_i * v_pitch)), v_top}), list({(v_base + (v_i * v_pitch)), v_bot})}), v_ruleC, v_lw, (v_a0 * V(0.75)), V(false)});
                }
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_top + (v_size * V(0.35)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.55)}, {L"track"_k, V(0.08)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}})}));
                V v_a2 = (root[L"clamp"_k]({((v_k - V(0.6)) / V(0.4))}) * v_out);
                V v_ctxT = v_deckCopy({v_env});
                V v_cs = (v_size * V(0.62));
                if(([&](V t)->V{return bool(t) ? V((v_base + ((v_nl + V(1.5)) * v_pitch)) < ((v_x0 + v_pw) - v_mS)) : t;})(([&](V t)->V{return bool(t) ? V(v_a2 > V(0.01)) : t;})(v_ctxT))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, flatten({v_strip({v_ctxT})}).invoke(L"slice"_k, {V(0), V(std::floor((((v_bot - v_top) / (v_cs * V(1.1)))).number()))}).invoke(L"join"_k, {L""_v})}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_cs}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.08)}, {L"x"_k, (v_base + ((v_nl + V(1.5)) * v_pitch))}, {L"y"_k, (v_top + (v_cs * V(0.4)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_a2 * V(0.5))}, {L"ghost"_k, V(false)}})});
                }
                if(([&](V t)->V{return bool(t) ? V((v_base - (V(1.5) * v_pitch)) > (v_x0 + v_mS)) : t;})(([&](V t)->V{return bool(t) ? V(v_a2 > V(0.01)) : t;})(v_p[L"sign"_k]))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"No."_v + v_lineNo({v_env}))}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_ls}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_base - (V(1.5) * v_pitch))}, {L"y"_k, (v_bot - (v_ls * V(5)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_a2 * V(0.7))}, {L"ghost"_k, V(false)}})});
                }
            }else{
                V v_left = (v_x0 + (v_pw * V(0.1)));
                V v_right = (v_x0 + (v_pw * V(0.9)));
                V v_top = (v_y0 + (v_ph * V(0.1)));
                V v_bot = (v_y0 + (v_ph * V(0.92)));
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_right - v_left), ((v_bot - v_top) * V(0.46)), record({{L"lead"_k, V(1.7)}, {L"track"_k, V(0.04)}}), (v_port ? V(3) : V(2))});
                V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.15))});
                V v_pitch = (v_size * V(1.7));
                V v_nRow = maximum({V(3), V(std::floor((((v_bot - v_top) / v_pitch)).number()))});
                for(V v_i = V(0); V(v_i <= v_nRow); (v_i++)){
                    verifyBudget();
                    v_env.invoke(L"line"_k, {list({list({(v_left - (v_pw * V(0.03))), (v_top + (v_i * v_pitch))}), list({(v_right + (v_pw * V(0.03))), (v_top + (v_i * v_pitch))})}), v_ruleC, v_lw, (v_a0 * V(0.75)), V(false)});
                }
                v_env.invoke(L"line"_k, {list({list({(v_left - (v_pw * V(0.03))), (v_top - (v_lw * V(5)))}), list({(v_right + (v_pw * V(0.03))), (v_top - (v_lw * V(5)))})}), v_ruleC, (v_lw * V(2.5)), v_a0, V(false)});
                V v_nl = v_fb[L"text"_k].invoke(L"split"_k, {L"\n"_v})[L"length"_k];
                V v_r0 = maximum({V(0), V(std::floor((((v_nRow / V(2)) - (v_nl / V(2)))).number()))});
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_left}, {L"y"_k, ((v_top + ((v_r0 + (v_nl / V(2))) * v_pitch)) - (v_size * V(0.12)))}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.7)}, {L"track"_k, V(0.04)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}})}));
                V v_a2 = (root[L"clamp"_k]({((v_k - V(0.6)) / V(0.4))}) * v_out);
                V v_ctxT = v_deckCopy({v_env});
                if(([&](V t)->V{return bool(t) ? V(v_r0 > V(0)) : t;})(([&](V t)->V{return bool(t) ? V(v_a2 > V(0.01)) : t;})(v_ctxT))){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ctxT}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_size * V(0.6))}, {L"align"_k, L"left"_v}, {L"x"_k, v_left}, {L"y"_k, ((v_top + ((v_r0 - V(0.5)) * v_pitch)) - (v_size * V(0.1)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_a2 * V(0.45))}, {L"ghost"_k, V(false)}})});
                }
                if(([&](V t)->V{return bool(t) ? V(v_a2 > V(0.01)) : t;})(v_p[L"sign"_k])){
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"— No."_v + v_lineNo({v_env}))}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_ls}, {L"align"_k, L"right"_v}, {L"x"_k, v_right}, {L"y"_k, ((v_top + ((v_nRow - V(0.5)) * v_pitch)) - (v_ls * V(0.2)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_a2 * V(0.7))}, {L"ghost"_k, V(false)}})});
                }
            }
            v_ctx.invoke(L"restore"_k);
            V v_shade = ((V(1) - v_k) * V(0.35));
            list({V(0), V(2)}).invoke(L"forEach"_k, {formula([&](Arguments args264) mutable -> V {
                V v_i = args264[0];
                V v_cx2 = (v_tate ? (V(v_i == V(0)) ? (v_x0 + (v_third * (V(1) - v_k))) : (v_x0 + (v_third * V(2)))) : v_x0);
                V v_cy2 = (v_tate ? v_y0 : (V(v_i == V(0)) ? (v_y0 + (v_third * (V(1) - v_k))) : (v_y0 + (v_third * V(2)))));
                if(V(v_shade > V(0.01))){
                    v_env.invoke(L"rect"_k, {v_cx2, v_cy2, (v_tate ? (v_third * v_k) : v_pw), (v_tate ? v_ph : (v_third * v_k)), v_darkest({v_sc}), (v_a0 * v_shade), V(false)});
                }
                return {};
            })});
            V v_cr = root[L"mix"_k]({v_C[L"fill"_k], v_C[L"text"_k], V(0.12)});
            if(v_tate){
                v_env.invoke(L"line"_k, {list({list({(v_x0 + v_third), v_y0}), list({(v_x0 + v_third), (v_y0 + v_ph)})}), v_cr, v_lw, (v_a0 * V(0.8)), V(false)});
                v_env.invoke(L"line"_k, {list({list({(v_x0 + (v_third * V(2))), v_y0}), list({(v_x0 + (v_third * V(2))), (v_y0 + v_ph)})}), v_cr, v_lw, ((v_a0 * V(0.8)) * v_k), V(false)});
            }else{
                v_env.invoke(L"line"_k, {list({list({v_x0, (v_y0 + v_third)}), list({(v_x0 + v_pw), (v_y0 + v_third)})}), v_cr, v_lw, ((v_a0 * V(0.8)) * v_k), V(false)});
                v_env.invoke(L"line"_k, {list({list({v_x0, (v_y0 + (v_third * V(2)))}), list({(v_x0 + v_pw), (v_y0 + (v_third * V(2)))})}), v_cr, v_lw, ((v_a0 * V(0.8)) * v_k), V(false)});
            }
            return v_bb;
        })}
    })});
    V v_WD_J = L"日月火水木金土"_v;
    V v_WD_E = list({L"SUN"_v, L"MON"_v, L"TUE"_v, L"WED"_v, L"THU"_v, L"FRI"_v, L"SAT"_v});
    V v_MON_E = list({L"JANUARY"_v, L"FEBRUARY"_v, L"MARCH"_v, L"APRIL"_v, L"MAY"_v, L"JUNE"_v, L"JULY"_v, L"AUGUST"_v, L"SEPTEMBER"_v, L"OCTOBER"_v, L"NOVEMBER"_v, L"DECEMBER"_v});
    V v_ROKUYO = list({L"大安"_v, L"赤口"_v, L"先勝"_v, L"友引"_v, L"先負"_v, L"仏滅"_v});
    v_reg({L"calendar"_v, record({
        {L"name"_k, L"カレンダー"_v},
        {L"tags"_k, list({L"pop"_v, L"editorial"_v, L"calm"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"center"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args265) mutable -> V {
            V v_n = args265[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"pop"_k, V(1.3)}, {L"cut"_k, V(1.3)}, {L"zoom"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args266) mutable -> V {
            V v_rng = args266[0];
            V v_cut = args266[1];
            V v_st = args266[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"month"_v, L"himekuri"_v})})}, {L"month"_k, v_rng.invoke(L"int"_k, {V(0), V(11)})}, {L"off"_k, v_rng.invoke(L"int"_k, {V(0), V(6)})}, {L"day"_k, v_rng.invoke(L"int"_k, {V(3), V(27)})}, {L"days"_k, v_rng.invoke(L"pick"_k, {list({V(30), V(31)})})}});
        })},
        {L"render"_k, formula([=](Arguments args267) mutable -> V {
            V v_env = args267[0];
            V item268 = v_env;
            V v_W = item268[L"W"_k];
            V v_H = item268[L"H"_k];
            V v_sc = item268[L"sc"_k];
            V v_ctx = item268[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_C = v_card({v_sc});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_day = (((v_p[L"day"_k] + (v_env[L"cut"_k][L"line"_k] | V(0))) % v_p[L"days"_k]) + V(1));
            V v_wd = (((v_p[L"off"_k] + v_day) - V(1)) % V(7));
            V v_red = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), v_C[L"fill"_k], V(2.2)});
            V v_blue = v_plateCol({v_sc, list({v_sc[L"accent2"_k], v_sc[L"accent"_k]}), v_C[L"fill"_k], V(2.2)});
            V v_dayCol = formula([=](Arguments args269) mutable -> V {
                V v_w = args269[0];
                return (V(v_w == V(0)) ? v_red : (V(v_w == V(6)) ? v_blue : v_C[L"text"_k]));
            });
            if(V(v_p[L"variant"_k] == L"himekuri"_v)){
                V v_pw = (v_port ? (v_W * V(0.84)) : minimum({(v_W * V(0.6)), ((v_H * V(0.86)) * V(0.95))}));
                V v_ph = (v_port ? minimum({(v_H * V(0.7)), (v_pw * V(1.3))}) : (v_H * V(0.84)));
                V v_x0 = ((v_W / V(2)) - (v_pw / V(2)));
                V v_y0 = (((v_H / V(2)) - (v_ph / V(2))) + (v_ph * V(0.03)));
                V v_a = v_tin({v_env, V(0), V(0.3), v_E[L"outCubic"_k]});
                V v_bindH = (v_ph * V(0.08));
                V v_bindC = ([&](V t)->V{return bool(t) ? t : v_sc[L"sub"_k];})(list({v_darkest({v_sc}), v_sc[L"ink"_k], v_sc[L"accent"_k], v_sc[L"sub"_k]}).invoke(L"find"_k, {formula([&](Arguments args270) mutable -> V {
                    V v_c = args270[0];
                    return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_C[L"fill"_k]}) >= V(1.8)) : t;})(V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.5)));
                })}));
                for(V v_i = V(3); V(v_i >= V(1)); (v_i--)){
                    verifyBudget();
                    v_env.invoke(L"rect"_k, {(v_x0 + (v_i * V(2))), (v_y0 + v_bindH), v_pw, ((v_ph - v_bindH) + ((v_i * v_u) * V(0.006))), root[L"mix"_k]({v_C[L"fill"_k], v_C[L"text"_k], (V(0.08) * v_i)}), v_a, V(false)});
                }
                v_shadowR({v_env, v_x0, v_y0, v_pw, v_ph, V(0), v_a, (v_u * V(0.012))});
                v_env.invoke(L"rect"_k, {v_x0, (v_y0 + v_bindH), v_pw, (v_ph - v_bindH), v_C[L"fill"_k], v_a, V(false)});
                V v_tear = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, string(((v_day % v_p[L"days"_k]) + V(1)))}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_ph * V(0.3))}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_y0 + (v_ph * V(0.55)))}, {L"color"_k, v_dayCol({((v_wd + V(1)) % V(7))})}, {L"alpha"_k, (v_a * V(0.18))}, {L"ghost"_k, V(false)}})});
                v_ctx.invoke(L"save"_k);
                V v_hx = (v_x0 + (v_pw * ((v_p[L"day"_k] % V(2)) ? V(0.1) : V(0.9))));
                V v_hy = (v_y0 + v_bindH);
                v_ctx.invoke(L"translate"_k, {v_hx, v_hy});
                v_ctx.invoke(L"rotate"_k, {(((((v_p[L"day"_k] % V(2)) ? V(1) : (-V(1))) * v_tear) * V(28)) * root[L"DEG"_k])});
                v_ctx.invoke(L"translate"_k, {(-v_hx), ((-v_hy) + (((v_tear * v_tear) * v_ph) * V(0.6)))});
                V v_pa = (v_a * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.7)) / V(0.3))})));
                v_env.invoke(L"rect"_k, {v_x0, (v_y0 + v_bindH), v_pw, (v_ph - v_bindH), v_C[L"fill"_k], v_pa, V(false)});
                if(v_C[L"edge"_k]){
                    v_env.invoke(L"line"_k, {list({list({v_x0, (v_y0 + v_bindH)}), list({(v_x0 + v_pw), (v_y0 + v_bindH)}), list({(v_x0 + v_pw), (v_y0 + v_ph)}), list({v_x0, (v_y0 + v_ph)}), list({v_x0, (v_y0 + v_bindH)})}), v_C[L"line"_k], V(1.2), v_pa, V(false)});
                }
                V v_fa = (v_tin({v_env, V(0.1), V(0.4), v_E[L"outCubic"_k]}) * v_pa);
                V v_m = (v_pw * V(0.07));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, string((v_p[L"month"_k] + V(1)))}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_ph * V(0.1))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + v_m)}, {L"y"_k, ((v_y0 + v_bindH) + (v_ph * V(0.09)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_MON_E[v_p[L"month"_k]]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.9))}, {L"track"_k, V(0.3)}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_x0 + v_m) + ((v_ph * V(0.1)) * V(0.9)))}, {L"y"_k, ((v_y0 + v_bindH) + (v_ph * V(0.1)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, (v_fa * V(0.8))}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"rrect"_k, {(((v_x0 + v_pw) - v_m) - (v_ls * V(3.2))), ((v_y0 + v_bindH) + (v_ph * V(0.06))), (v_ls * V(3.2)), (v_ls * V(1.6)), (v_ls * V(0.2)), V(nullptr), v_fa, V(false), v_red, maximum({V(1.5), (v_ls * V(0.08))})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ROKUYO[((v_day + v_p[L"month"_k]) % V(6))]}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_ls * V(1.05))}, {L"x"_k, (((v_x0 + v_pw) - v_m) - (v_ls * V(1.6)))}, {L"y"_k, (((v_y0 + v_bindH) + (v_ph * V(0.06))) + (v_ls * V(0.8)))}, {L"color"_k, v_red}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
                V v_dcol0 = v_dayCol({v_wd});
                V v_dcol = (V(root[L"contrast"_k]({v_dcol0, v_C[L"fill"_k]}) >= V(3)) ? v_dcol0 : v_C[L"text"_k]);
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_pw - (v_m * V(2))), (v_ph * V(0.46)), record({{L"lead"_k, V(1.08)}, {L"track"_k, V(0.02)}}), V(3)});
                V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.24))});
                V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_y0 + v_bindH) + (v_ph * V(0.47)))}, {L"lead"_k, V(1.08)}, {L"track"_k, V(0.02)}, {L"color"_k, (V(v_dcol == v_C[L"text"_k]) ? v_C[L"text"_k] : v_dcol)}, {L"noHold"_k, v_plateHold({v_env})}})});
                v_env.invoke(L"line"_k, {list({list({(v_x0 + v_m), (v_y0 + (v_ph * V(0.8)))}), list({((v_x0 + v_pw) - v_m), (v_y0 + (v_ph * V(0.8)))})}), v_C[L"text"_k], maximum({V(1), (v_u * V(0.0015))}), (v_fa * V(0.5)), V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (v_WD_J[v_wd] + L"曜日"_v)}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_ls * V(1.5))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + v_m)}, {L"y"_k, (v_y0 + (v_ph * V(0.88)))}, {L"color"_k, v_dcol}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_day + L"  "_v) + v_WD_E[v_wd])}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(1.1))}, {L"track"_k, V(0.2)}, {L"align"_k, L"right"_v}, {L"x"_k, ((v_x0 + v_pw) - v_m)}, {L"y"_k, (v_y0 + (v_ph * V(0.88)))}, {L"color"_k, v_dcol}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
                v_ctx.invoke(L"restore"_k);
                v_env.invoke(L"rect"_k, {(v_x0 - (v_pw * V(0.02))), v_y0, (v_pw * V(1.04)), v_bindH, v_bindC, v_a, V(false)});
                list({V(0.3), V(0.7)}).invoke(L"forEach"_k, {formula([&](Arguments args271) mutable -> V {
                    V v_f = args271[0];
                    return v_env.invoke(L"circle"_k, {(v_x0 + (v_pw * v_f)), (v_y0 + (v_bindH * V(0.5))), (v_bindH * V(0.22)), v_sc[L"bg"_k], V(nullptr), V(0), v_a, V(false)});
                })});
                return v_bb;
            }
            V v_cols = V(7);
            V v_rows = V(5);
            V v_gw = (v_port ? (v_W * V(0.9)) : minimum({(v_W * V(0.84)), (v_H * V(1.5))}));
            V v_cell = (v_gw / v_cols);
            V v_gh = ((v_cell * v_rows) * (v_port ? V(1) : V(0.72)));
            V v_rh = (v_gh / v_rows);
            V v_hdrH = (v_ls * V(2.2));
            V v_gx = ((v_W / V(2)) - (v_gw / V(2)));
            V v_gy = ((((v_H / V(2)) - (((v_gh + v_hdrH) + (v_ls * V(3))) / V(2))) + (v_ls * V(3))) + v_hdrH);
            V v_ga = (v_tin({v_env, V(0), V(0.3), v_E[L"outCubic"_k]}) * v_out);
            v_env.invoke(L"draw"_k, {record({{L"text"_k, string((v_p[L"month"_k] + V(1)))}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_ls * V(2.6))}, {L"align"_k, L"left"_v}, {L"x"_k, v_gx}, {L"y"_k, ((v_gy - v_hdrH) - (v_ls * V(1.7)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_ga}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_MON_E[v_p[L"month"_k]]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ls}, {L"track"_k, V(0.4)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_gx + (v_ls * V(2.6)))}, {L"y"_k, ((v_gy - v_hdrH) - (v_ls * V(1.3)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_ga}, {L"ghost"_k, V(false)}})});
            V v_gridC = v_sc[L"sub"_k];
            for(V v_c = V(0); V(v_c < V(7)); (v_c++)){
                verifyBudget();
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_WD_E[v_c]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.8))}, {L"track"_k, V(0.2)}, {L"x"_k, (v_gx + ((v_c + V(0.5)) * v_cell))}, {L"y"_k, (v_gy - (v_hdrH * V(0.45)))}, {L"color"_k, (V(v_c == V(0)) ? v_sc[L"accent"_k] : (V(v_c == V(6)) ? (V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_sc[L"bg"_k]}) > V(1.6)) ? v_sc[L"accent2"_k] : v_sc[L"sub"_k]) : v_sc[L"sub"_k]))}, {L"alpha"_k, v_ga}, {L"ghost"_k, V(false)}})});
            }
            V v_zoom = v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.12)) / V(0.35))})});
            V v_dim = (V(1) - (v_zoom * V(0.55)));
            for(V v_r = V(0); V(v_r <= v_rows); (v_r++)){
                verifyBudget();
                V v_e = (v_tin({v_env, (v_r * V(0.03)), V(0.4), v_E[L"inOutCubic"_k]}) * v_out);
                v_env.invoke(L"line"_k, {list({list({v_gx, (v_gy + (v_r * v_rh))}), list({(v_gx + (v_gw * v_e)), (v_gy + (v_r * v_rh))})}), v_gridC, V(1), (V(0.45) * v_dim), V(false)});
            }
            V v_tcx = V(0);
            V v_tcy = V(0);
            for(V v_d = V(1); V(v_d <= v_p[L"days"_k]); (v_d++)){
                verifyBudget();
                V v_idx = ((v_p[L"off"_k] + v_d) - V(1));
                V v_c = (v_idx % V(7));
                V v_r = (V(std::floor(((v_idx / V(7))).number())) % v_rows);
                V v_x = (v_gx + (v_c * v_cell));
                V v_y = (v_gy + (v_r * v_rh));
                if(V(v_d == v_day)){
                    (v_tcx = v_x);
                    (v_tcy = v_y);
                }
                V v_a = ((root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.02)) - (v_idx * V(0.006))) / V(0.15))}) * v_out) * v_dim);
                if(([&](V t)->V{return bool(t) ? t : V(v_d == v_day);})(V(v_a <= V(0.01)))){
                    continue;
                }
                v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_d)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, minimum({(v_rh * V(0.28)), (v_cell * V(0.24))})}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x + (v_cell * V(0.08)))}, {L"y"_k, (v_y + (v_rh * V(0.22)))}, {L"color"_k, (V(v_c == V(0)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"alpha"_k, (v_a * V(0.8))}, {L"ghost"_k, V(false)}})});
            }
            V v_PW = (v_port ? (v_W * V(0.84)) : minimum({(v_W * V(0.7)), (v_gw * V(0.9))}));
            V v_PH = (v_port ? (v_H * V(0.34)) : (v_H * V(0.5)));
            V v_X1 = ((v_W / V(2)) - (v_PW / V(2)));
            V v_Y1 = ((v_gy + (v_gh / V(2))) - (v_PH / V(2)));
            V v_bx = root[L"lerp"_k]({v_tcx, v_X1, v_zoom});
            V v_by = root[L"lerp"_k]({v_tcy, v_Y1, v_zoom});
            V v_bw = root[L"lerp"_k]({v_cell, v_PW, v_zoom});
            V v_bh = root[L"lerp"_k]({v_rh, v_PH, v_zoom});
            V v_plate = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})});
            V v_pa = (root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.12))}) * v_out);
            v_shadowR({v_env, v_bx, v_by, v_bw, v_bh, V(0), (v_pa * v_zoom), (v_u * V(0.015))});
            v_env.invoke(L"rect"_k, {v_bx, v_by, v_bw, v_bh, v_plate, v_pa, V(false)});
            V v_tc = v_onCol({v_sc, v_plate});
            V v_k = (v_bw / v_PW);
            v_env.invoke(L"draw"_k, {record({{L"text"_k, string(v_day)}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, maximum({(v_rh * V(0.28)), ((v_PH * V(0.12)) * v_k)})}, {L"align"_k, L"left"_v}, {L"x"_k, (v_bx + (v_bw * V(0.04)))}, {L"y"_k, (v_by + (v_bh * V(0.13)))}, {L"color"_k, v_tc}, {L"alpha"_k, v_pa}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_WD_E[v_wd]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, maximum({V(6), ((v_PH * V(0.06)) * v_k)})}, {L"track"_k, V(0.3)}, {L"align"_k, L"right"_v}, {L"x"_k, (v_bx + (v_bw * V(0.96)))}, {L"y"_k, (v_by + (v_bh * V(0.12)))}, {L"color"_k, v_tc}, {L"alpha"_k, (v_pa * v_zoom)}, {L"ghost"_k, V(false)}})});
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_PW * V(0.88)), (v_PH * V(0.62)), record({{L"lead"_k, V(1.08)}, {L"track"_k, V(0.02)}}), V(3)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_bx, v_by});
            v_ctx.invoke(L"scale"_k, {maximum({V(0.01), v_k}), maximum({V(0.01), (v_bh / v_PH)})});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, minimum({v_fb[L"size"_k], (v_u * V(0.2))})}, {L"x"_k, (v_PW / V(2))}, {L"y"_k, (v_PH * V(0.57))}, {L"lead"_k, V(1.08)}, {L"track"_k, V(0.02)}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.2)})}})});
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({v_X1, v_Y1, (v_X1 + v_PW), (v_Y1 + v_PH)}) : V(nullptr));
        })}
    })});
    bindFormula(v_lantern, [=](Arguments args272) mutable -> V {
        V v_env = args272[0];
        V v_cx = args272[1];
        V v_top = args272[2];
        V v_lw = args272[3];
        V v_lh = args272[4];
        V v_bodyC = args272[5];
        V v_a = args272[6];
        V v_glow = args272[7];
        V v_flick = args272[8];
        V item273 = v_env;
        V v_sc = item273[L"sc"_k];
        V v_ctx = item273[L"ctx"_k];
        V v_capH = (v_lh * V(0.07));
        V v_capC = v_plateCol({v_sc, list({v_darkest({v_sc}), v_sc[L"ink"_k]}), v_bodyC, V(1.6)});
        V v_hw = formula([=](Arguments args274) mutable -> V {
            V v_t = args274[0];
            return ((v_lw / V(2)) * (V(0.62) + (V(0.38) * V(std::sin(((V(3.141592653589793) * v_t)).number())))));
        });
        V v_y0 = (v_top + v_capH);
        V v_y1 = ((v_top + v_lh) - v_capH);
        V v_bh = (v_y1 - v_y0);
        if(([&](V t)->V{return bool(t) ? V(v_a > V(0.01)) : t;})(([&](V t)->V{return bool(t) ? V(v_env[L"pass"_k] == L"main"_v) : t;})(v_glow))){
            V v_g = v_ctx.invoke(L"createRadialGradient"_k, {v_cx, (v_top + (v_lh / V(2))), V(0), v_cx, (v_top + (v_lh / V(2))), (v_lw * V(1.3))});
            v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_bodyC, (V(0.35) * v_flick)})});
            v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_bodyC, V(0)})});
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"globalAlpha"_k) = v_a);
            (v_ctx.at(L"fillStyle"_k) = v_g);
            v_ctx.invoke(L"fillRect"_k, {(v_cx - (v_lw * V(1.4))), (v_top - (v_lw * V(0.4))), (v_lw * V(2.8)), (v_lh + (v_lw * V(0.8)))});
            v_ctx.invoke(L"restore"_k);
        }
        V v_pts = list({});
        V v_M = V(24);
        for(V v_i = V(0); V(v_i <= v_M); (v_i++)){
            verifyBudget();
            V v_t = (v_i / v_M);
            v_pts.invoke(L"push"_k, {list({(v_cx + v_hw({v_t})), (v_y0 + (v_bh * v_t))})});
        }
        for(V v_i = v_M; V(v_i >= V(0)); (v_i--)){
            verifyBudget();
            V v_t = (v_i / v_M);
            v_pts.invoke(L"push"_k, {list({(v_cx - v_hw({v_t})), (v_y0 + (v_bh * v_t))})});
        }
        v_env.invoke(L"poly"_k, {v_pts, v_bodyC, v_a, V(false)});
        if(V(v_env[L"pass"_k] == L"main"_v)){
            v_ctx.invoke(L"save"_k);
            (v_ctx.at(L"globalAlpha"_k) = (v_a * V(0.22)));
            (v_ctx.at(L"strokeStyle"_k) = v_onCol({v_sc, v_bodyC}));
            (v_ctx.at(L"lineWidth"_k) = maximum({V(1), (v_lw * V(0.006))}));
            v_ctx.invoke(L"beginPath"_k);
            V v_R = V(13);
            for(V v_k = V(1); V(v_k < v_R); (v_k++)){
                verifyBudget();
                V v_t = (v_k / v_R);
                V v_y = (v_y0 + (v_bh * v_t));
                V v_w2 = v_hw({v_t});
                v_ctx.invoke(L"moveTo"_k, {(v_cx - v_w2), v_y});
                v_ctx.invoke(L"quadraticCurveTo"_k, {v_cx, (v_y + (v_bh * V(0.035))), (v_cx + v_w2), v_y});
            }
            v_ctx.invoke(L"stroke"_k);
            v_ctx.invoke(L"restore"_k);
        }
        v_env.invoke(L"rrect"_k, {(v_cx - (v_lw * V(0.33))), v_top, (v_lw * V(0.66)), (v_capH * V(1.05)), (v_capH * V(0.2)), v_capC, v_a, V(false)});
        v_env.invoke(L"rrect"_k, {(v_cx - (v_lw * V(0.33))), (v_y1 - (v_capH * V(0.05))), (v_lw * V(0.66)), (v_capH * V(1.05)), (v_capH * V(0.2)), v_capC, v_a, V(false)});
        return record({{L"y0"_k, v_y0}, {L"y1"_k, v_y1}, {L"bh"_k, v_bh}, {L"hw"_k, v_hw}});
    });
    v_reg({L"chochin"_v, record({
        {L"name"_k, L"提灯"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"circle"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args275) mutable -> V {
            V v_n = args275[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"portrait"_k, V(1.1)},
        {L"enterBias"_k, record({{L"blur"_k, V(1.4)}, {L"flicker"_k, V(1.4)}, {L"cut"_k, V(1.2)}, {L"slice"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args276) mutable -> V {
            V v_rng = args276[0];
            V v_cut = args276[1];
            V v_st = args276[2];
            V v_n = v_cut[L"n"_k];
            V v_variant = (([&](V t)->V{return bool(t) ? V(!v_hasLatin({v_cut[L"text"_k]})) : t;})(V(v_n <= V(6))) ? v_rng.invoke(L"pick"_k, {list({L"single"_v, L"single"_v, L"row"_v})}) : L"row"_v);
            V v_units = (V(v_variant == L"row"_v) ? (v_hasLatin({v_cut[L"text"_k]}) ? v_splitK({v_cut[L"text"_k], V(6)}) : (V(v_n <= V(6)) ? v_charUnits({v_cut[L"text"_k]}) : v_splitK({v_cut[L"text"_k], minimum({V(6), V(std::ceil(((v_n / V(2))).number()))}), minimum({V(6), V(std::ceil(((v_n / V(2))).number()))})}))) : list({(v_hasLatin({v_cut[L"text"_k]}) ? v_flat({v_cut[L"text"_k]}) : v_strip({v_cut[L"text"_k]}))}));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"variant"_k, v_variant}, {L"units"_k, v_units}, {L"body"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent"_v, L"paper"_v})})}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}});
        })},
        {L"render"_k, formula([=](Arguments args277) mutable -> V {
            V v_env = args277[0];
            V item278 = v_env;
            V v_W = item278[L"W"_k];
            V v_H = item278[L"H"_k];
            V v_sc = item278[L"sc"_k];
            V v_ctx = item278[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_C = v_card({v_sc});
            V v_paperB = ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_C[L"fill"_k], v_sc[L"bg"_k]}) >= V(1.5)) : t;})(V(v_p[L"body"_k] == L"paper"_v));
            V v_bodyC = (v_paperB ? v_C[L"fill"_k] : v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]}), v_sc[L"bg"_k], V(1.3)}));
            V v_tc = (v_paperB ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_darkest({v_sc})}), v_C[L"fill"_k], V(2.2)}) : v_onCol({v_sc, v_bodyC}));
            V v_units = (([&](V t)->V{return bool(t) ? v_p[L"units"_k][L"length"_k] : t;})(v_p[L"units"_k]) ? v_p[L"units"_k] : list({v_strip({v_env[L"cut"_k][L"text"_k]})})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_flick = (V(0.8) + (V(0.2) * root[L"noise1"_k]({(v_env[L"ltb"_k] * V(3)), v_env[L"cut"_k][L"seed"_k]})));
            V v_ein = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))})});
            V v_a = (root[L"clamp"_k]({(v_ein * V(2))}) * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.4)) / V(0.6))})));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_bb = V(nullptr);
            if(V(v_p[L"variant"_k] == L"single"_v)){
                V v_t = v_units[V(0)];
                V v_n = root[L"glyphCount"_k]({v_t});
                V v_lw = (v_port ? (v_W * V(0.56)) : minimum({(v_W * V(0.34)), (v_H * V(0.56))}));
                V v_lh = minimum({(v_lw * V(1.45)), (v_H * V(0.8))});
                V v_top = ((((v_H / V(2)) - (v_lh / V(2))) + (v_H * V(0.03))) - (((V(1) - v_ein) * v_H) * V(0.3)));
                V v_sw = ((V(std::sin((((v_env[L"ltb"_k] * V(1.3)) + v_p[L"ph"_k])).number())) * V(2.2)) + ((V(1) - v_ein) * V(6)));
                v_env.invoke(L"line"_k, {list({list({(v_W / V(2)), (-V(5))}), list({(v_W / V(2)), v_top})}), v_sc[L"sub"_k], maximum({V(2), (v_u * V(0.003))}), v_a, V(false)});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_W / V(2)), v_top});
                v_ctx.invoke(L"rotate"_k, {(v_sw * root[L"DEG"_k])});
                v_ctx.invoke(L"translate"_k, {((-v_W) / V(2)), (-v_top)});
                V v_L = v_lantern({v_env, (v_W / V(2)), v_top, v_lw, v_lh, v_bodyC, v_a, V(true), v_flick});
                V v_cols = (V(v_n > V(5)) ? V(2) : V(1));
                V v_vt = (V(v_cols > V(1)) ? v_brk({v_t, V(std::ceil(((v_n / V(2))).number()))}) : v_t);
                V v_per = maximum(flatten({v_vt.invoke(L"split"_k, {L"\n"_v}).invoke(L"map"_k, {formula([&](Arguments args279) mutable -> V {
                    V v_l = args279[0];
                    return root[L"glyphCount"_k]({v_l});
                })})}).items());
                V v_size = minimum({((v_L[L"bh"_k] * V(0.8)) / v_per), (v_lw * (V(v_cols > V(1)) ? V(0.3) : V(0.46)))});
                V v_r = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_vt}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_L[L"y0"_k] + (v_L[L"bh"_k] / V(2))) - ((v_per * v_size) * V(0.5)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.15)}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.2)})}})});
                v_ctx.invoke(L"restore"_k);
                if(v_r){
                    (v_bb = v_box({((v_W / V(2)) - (v_lw / V(2))), v_top, ((v_W / V(2)) + (v_lw / V(2))), (v_top + v_lh)}));
                }
                return v_bb;
            }
            V v_k = v_units[L"length"_k];
            V v_rowsN = (([&](V t)->V{return bool(t) ? V(v_k > V(3)) : t;})(v_port) ? V(2) : V(1));
            V v_per = V(std::ceil(((v_k / v_rowsN)).number()));
            V v_sp = ((v_W * V(0.88)) / v_per);
            V v_lw = minimum({(v_sp * V(0.78)), (v_H * (V(v_rowsN > V(1)) ? V(0.2) : V(0.3)))});
            V v_lh = (v_lw * V(1.4));
            for(V v_r = V(0); V(v_r < v_rowsN); (v_r++)){
                verifyBudget();
                V v_cnt = minimum({v_per, (v_k - (v_r * v_per))});
                V v_wireY = (V(v_rowsN > V(1)) ? (v_H * (v_r ? V(0.55) : V(0.14))) : (v_H * V(0.22)));
                V v_x0 = ((v_W / V(2)) - (((v_cnt - V(1)) / V(2)) * v_sp));
                V v_sag = (v_H * V(0.05));
                V v_wy = formula([=](Arguments args280) mutable -> V {
                    V v_x = args280[0];
                    return (v_wireY + (v_sag * (V(1) - V(std::pow((((v_x - (v_W / V(2))) / (v_W * V(0.5)))).number(), (V(2)).number())))));
                });
                V v_we = (v_tin({v_env, V(0), V(0.5), v_E[L"inOutCubic"_k]}) * v_out);
                V v_pts = list({});
                for(V v_i = V(0); V(v_i <= V(30)); (v_i++)){
                    verifyBudget();
                    V v_x = root[L"lerp"_k]({(-V(10)), (v_W + V(10)), (v_i / V(30))});
                    v_pts.invoke(L"push"_k, {list({v_x, v_wy({v_x})})});
                }
                v_env.invoke(L"polyPartial"_k, {v_pts, v_we, v_sc[L"sub"_k], maximum({V(1.5), (v_u * V(0.0025))}), V(0.8), V(false)});
                for(V v_j = V(0); V(v_j < v_cnt); (v_j++)){
                    verifyBudget();
                    V v_i = ((v_r * v_per) + v_j);
                    V v_t = v_units[v_i];
                    V v_x = (v_x0 + (v_j * v_sp));
                    V v_ty = (v_wy({v_x}) + (v_lw * V(0.1)));
                    V v_t1 = (V(0.08) + (v_i * V(0.07)));
                    V v_e = v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_t1) / V(0.35))}), V(1.4)});
                    if(V(v_e <= V(0))){
                        continue;
                    }
                    V v_sw = ((V(std::sin(((((v_env[L"ltb"_k] * V(1.6)) + (v_i * V(1.1))) + v_p[L"ph"_k])).number())) * V(3)) + (((V(1) - v_e) * V(10)) * ((v_i % V(2)) ? V(1) : (-V(1)))));
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"translate"_k, {v_x, v_ty});
                    v_ctx.invoke(L"rotate"_k, {(v_sw * root[L"DEG"_k])});
                    v_ctx.invoke(L"scale"_k, {v_e, v_e});
                    v_ctx.invoke(L"translate"_k, {(-v_x), (-v_ty)});
                    v_env.invoke(L"line"_k, {list({list({v_x, (v_ty - (v_lw * V(0.1)))}), list({v_x, v_ty})}), v_sc[L"sub"_k], maximum({V(1.5), (v_u * V(0.002))}), v_a, V(false)});
                    V v_L = v_lantern({v_env, v_x, v_ty, v_lw, v_lh, v_bodyC, v_a, V(true), (v_flick * (V(0.85) + (V(0.15) * root[L"noise1"_k]({((v_env[L"ltb"_k] * V(4)) + v_i), V(3)}))))});
                    V v_n = root[L"glyphCount"_k]({v_t});
                    V v_lat = v_hasLatin({v_t});
                    V v_size = (v_lat ? minimum({root[L"fitSize"_k]({v_t, v_p[L"font"_k], (v_lw * V(0.8)), (v_L[L"bh"_k] * V(0.5))}), (v_lw * V(0.4))}) : minimum({((v_L[L"bh"_k] * V(0.78)) / maximum({V(1), v_n})), (v_lw * V(0.5))}));
                    V v_rr = root[L"mainDraw"_k]({v_env, (v_lat ? record({{L"text"_k, v_t}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, (v_L[L"y0"_k] + (v_L[L"bh"_k] / V(2)))}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_t1 + V(0.12))})}}) : record({{L"text"_k, v_strip({v_t})}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, ((v_L[L"y0"_k] + (v_L[L"bh"_k] / V(2))) - ((v_n * v_size) * V(0.5)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_t1 + V(0.12))})}}))});
                    v_ctx.invoke(L"restore"_k);
                    if(v_rr){
                        (v_bb = root[L"unionBB"_k]({v_bb, v_box({(v_x - (v_lw / V(2))), v_ty, (v_x + (v_lw / V(2))), (v_ty + v_lh)})}));
                    }
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"routeMap"_v, record({
        {L"name"_k, L"路線図"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"labels"_v},
        {L"fits"_k, formula([=](Arguments args281) mutable -> V {
            V v_n = args281[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(2)));
        })},
        {L"enterBias"_k, record({{L"wipe"_k, V(1.4)}, {L"pop"_k, V(1.3)}, {L"type"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args282) mutable -> V {
            V v_rng = args282[0];
            V v_cut = args282[1];
            V v_st = args282[2];
            V v_n = v_cut[L"n"_k];
            V v_k = (V(v_n <= V(6)) ? V(2) : (V(v_n <= V(10)) ? V(3) : V(4)));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"chunks"_k, (V(v_n <= V(3)) ? v_charUnits({v_cut[L"text"_k]}) : v_splitK({v_cut[L"text"_k], v_k}))}, {L"shape"_k, v_rng.invoke(L"pick"_k, {list({L"straight"_v, L"bend"_v, L"straight"_v})})}, {L"letter"_k, v_rng.invoke(L"pick"_k, {list({L"Z"_v, L"J"_v, L"M"_v, L"K"_v, L"S"_v})})}, {L"num0"_k, v_rng.invoke(L"int"_k, {V(1), V(14)})}});
        })},
        {L"render"_k, formula([=](Arguments args283) mutable -> V {
            V v_env = args283[0];
            V item284 = v_env;
            V v_W = item284[L"W"_k];
            V v_H = item284[L"H"_k];
            V v_sc = item284[L"sc"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_chunks = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k] : list({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_k = v_chunks[L"length"_k];
            V v_lineC = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"fg"_k]})});
            V v_lw = maximum({V(8), (v_u * V(0.024))});
            V v_bend = ([&](V t)->V{return bool(t) ? V(v_k >= V(2)) : t;})(([&](V t)->V{return bool(t) ? V(v_p[L"shape"_k] == L"bend"_v) : t;})(V(!v_port)));
            V v_pts;
            if(v_port){
                (v_pts = list({list({(v_W * V(0.22)), (v_H * V(0.07))}), list({(v_W * V(0.22)), (v_H * V(0.93))})}));
            }else{
                if(v_bend){
                    (v_pts = list({list({(v_W * V(0.04)), (v_H * V(0.36))}), list({(v_W * V(0.42)), (v_H * V(0.36))}), list({(v_W * V(0.58)), (v_H * V(0.64))}), list({(v_W * V(0.96)), (v_H * V(0.64))})}));
                }else{
                    (v_pts = list({list({(v_W * V(0.04)), (v_H * V(0.54))}), list({(v_W * V(0.96)), (v_H * V(0.54))})}));
                }
            }
            V v_segL = list({});
            V v_tot = V(0);
            for(V v_i = V(1); V(v_i < v_pts[L"length"_k]); (v_i++)){
                verifyBudget();
                V v_d = V(std::hypot(((v_pts[v_i][V(0)] - v_pts[(v_i - V(1))][V(0)])).number(), ((v_pts[v_i][V(1)] - v_pts[(v_i - V(1))][V(1)])).number()));
                v_segL.invoke(L"push"_k, {v_d});
                (v_tot += v_d);
            }
            V v_at = formula([=](Arguments args285) mutable -> V {
                V v_f = args285[0];
                V v_d = (v_f * v_tot);
                for(V v_i = V(0); V(v_i < v_segL[L"length"_k]); (v_i++)){
                    verifyBudget();
                    if(([&](V t)->V{return bool(t) ? t : V(v_i == (v_segL[L"length"_k] - V(1)));})(V(v_d <= v_segL[v_i]))){
                        V v_q = root[L"clamp"_k]({(v_d / v_segL[v_i])});
                        return list({root[L"lerp"_k]({v_pts[v_i][V(0)], v_pts[(v_i + V(1))][V(0)], v_q}), root[L"lerp"_k]({v_pts[v_i][V(1)], v_pts[(v_i + V(1))][V(1)], v_q})});
                    }
                    (v_d -= v_segL[v_i]);
                }
                return v_pts[(v_pts[L"length"_k] - V(1))];
            });
            V v_st = list({});
            V v_spread = formula([=](Arguments args286) mutable -> V {
                V v_a0 = args286[0];
                V v_a1 = args286[1];
                V v_m = args286[2];
                V v_i = args286[3];
                return (V(v_m > V(1)) ? root[L"lerp"_k]({v_a0, v_a1, (v_i / (v_m - V(1)))}) : ((v_a0 + v_a1) / V(2)));
            });
            if(v_port){
                v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args287) mutable -> V {
                    V v_c = args287[0];
                    V v_i = args287[1];
                    V v_y = v_spread({(v_H * V(0.15)), (v_H * V(0.85)), v_k, v_i});
                    v_st.invoke(L"push"_k, {record({{L"x"_k, v_pts[V(0)][V(0)]}, {L"y"_k, v_y}, {L"f"_k, ((v_y - v_pts[V(0)][V(1)]) / v_tot)}, {L"side"_k, V(1)}, {L"maxW"_k, (v_W * V(0.66))}})});
                    return {};
                })});
            }else{
                if(v_bend){
                    V v_cu = V(std::ceil(((v_k / V(2))).number()));
                    V v_cl = (v_k - v_cu);
                    v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args288) mutable -> V {
                        V v_c = args288[0];
                        V v_i = args288[1];
                        V v_up = V(v_i < v_cu);
                        V v_j = (v_up ? v_i : (v_i - v_cu));
                        V v_m = (v_up ? v_cu : v_cl);
                        V v_x = (v_up ? v_spread({(v_W * V(0.09)), (v_W * V(0.38)), v_m, v_j}) : v_spread({(v_W * V(0.63)), (v_W * V(0.92)), v_m, v_j}));
                        V v_f = (v_up ? ((v_x - v_pts[V(0)][V(0)]) / v_tot) : ((((v_segL[V(0)] + v_segL[V(1)]) + v_x) - v_pts[V(2)][V(0)]) / v_tot));
                        v_st.invoke(L"push"_k, {record({{L"x"_k, v_x}, {L"y"_k, (v_up ? v_pts[V(0)][V(1)] : v_pts[V(2)][V(1)])}, {L"f"_k, v_f}, {L"side"_k, (v_up ? (-V(1)) : V(1))}, {L"maxW"_k, (V(v_m > V(1)) ? ((v_W * V(0.29)) * V(0.84)) : (v_W * V(0.34)))}})});
                        return {};
                    })});
                }else{
                    V v_alt = V(v_k >= V(3));
                    V v_gap = ((v_W * V(0.76)) / maximum({V(1), (v_k - V(1))}));
                    v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args289) mutable -> V {
                        V v_c = args289[0];
                        V v_i = args289[1];
                        V v_x = v_spread({(v_W * V(0.12)), (v_W * V(0.88)), v_k, v_i});
                        v_st.invoke(L"push"_k, {record({{L"x"_k, v_x}, {L"y"_k, v_pts[V(0)][V(1)]}, {L"f"_k, ((v_x - v_pts[V(0)][V(0)]) / v_tot)}, {L"side"_k, (([&](V t)->V{return bool(t) ? (v_i % V(2)) : t;})(v_alt) ? V(1) : (-V(1)))}, {L"maxW"_k, minimum({(v_W * V(0.42)), ((v_alt ? (v_gap * V(2)) : v_gap) * V(0.88))})}})});
                        return {};
                    })});
                }
            }
            V v_maxH = (v_port ? minimum({(((v_H * V(0.7)) / v_k) * V(0.45)), (v_H * V(0.1))}) : (v_H * V(0.13)));
            V v_size = minimum(flatten({v_chunks.invoke(L"map"_k, {formula([&](Arguments args290) mutable -> V {
                V v_c = args290[0];
                V v_i = args290[1];
                return root[L"fitSize"_k]({v_c, v_p[L"font"_k], v_st[v_i][L"maxW"_k], v_maxH, record({{L"track"_k, V(0.02)}})});
            })}), list({(v_u * (v_port ? V(0.15) : V(0.13)))})}).items());
            V v_le = (v_tin({v_env, V(0), V(0.6), v_E[L"inOutCubic"_k]}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            v_env.invoke(L"polyPartial"_k, {v_pts, v_le, v_lineC, v_lw, V(1), V(false)});
            V v_prog = root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.3)) / maximum({V(0.4), (v_env[L"cut"_k][L"dur"_k] * V(0.7))}))});
            V v_cur = minimum({(v_k - V(1)), V(std::floor(((v_prog * v_k)).number()))});
            if(V(v_le > V(0.9))){
                V v_f1 = v_st[v_cur][L"f"_k];
                V v_f0 = (V(v_cur > V(0)) ? v_st[(v_cur - V(1))][L"f"_k] : maximum({V(0), (v_f1 - V(0.08))}));
                V v_f = root[L"lerp"_k]({v_f0, v_f1, v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_prog * v_k) - v_cur)})})});
                V item291 = v_at({v_f});
                V v_tx = item291[0u];
                V v_ty = item291[1u];
                V v_tw = (v_lw * (v_port ? V(1.3) : V(2.6)));
                V v_th = (v_lw * (v_port ? V(2.6) : V(1.3)));
                v_env.invoke(L"rrect"_k, {(v_tx - (v_tw / V(2))), (v_ty - (v_th / V(2))), v_tw, v_th, (minimum({v_tw, v_th}) * V(0.45)), v_sc[L"fg"_k], v_out, V(false), v_sc[L"bg"_k], maximum({V(2), (v_lw * V(0.18))})});
            }
            V v_bb = V(nullptr);
            V v_bs = (v_ls * V(0.9));
            v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args292) mutable -> V {
                V v_c = args292[0];
                V v_i = args292[1];
                V v_S = v_st[v_i];
                V v_ta = root[L"clamp"_k]({(((v_le * V(1.05)) - v_S[L"f"_k]) * V(6))});
                if(V(v_ta <= V(0))){
                    return V{};
                }
                V v_isCur = V(v_i == v_cur);
                V v_r = (v_lw * (v_isCur ? V(1.05) : V(0.8)));
                if(v_isCur){
                    if(v_port){
                        v_env.invoke(L"rrect"_k, {(v_S[L"x"_k] - (v_r * V(1.05))), (v_S[L"y"_k] - (v_r * V(1.5))), (v_r * V(2.1)), (v_r * V(3)), v_r, v_sc[L"bg"_k], V(1), V(false), v_sc[L"fg"_k], maximum({V(3), (v_lw * V(0.35))})});
                    }else{
                        v_env.invoke(L"rrect"_k, {(v_S[L"x"_k] - (v_r * V(1.5))), (v_S[L"y"_k] - (v_r * V(1.05))), (v_r * V(3)), (v_r * V(2.1)), v_r, v_sc[L"bg"_k], V(1), V(false), v_sc[L"fg"_k], maximum({V(3), (v_lw * V(0.35))})});
                    }
                }else{
                    v_env.invoke(L"circle"_k, {v_S[L"x"_k], v_S[L"y"_k], (v_r * v_ta), v_sc[L"bg"_k], v_sc[L"fg"_k], maximum({V(3), (v_lw * V(0.32))}), V(1), V(false)});
                }
                V v_code = (v_p[L"letter"_k] + v_pad2({(v_p[L"num0"_k] + v_i)}));
                V v_rom = v_romaOfText({v_c});
                if(v_port){
                    V v_lx = (v_S[L"x"_k] + (v_lw * V(1.8)));
                    v_env.invoke(L"rrect"_k, {((v_S[L"x"_k] - (v_lw * V(1.4))) - (v_bs * V(2.8))), (v_S[L"y"_k] - (v_bs * V(0.9))), (v_bs * V(2.8)), (v_bs * V(1.8)), (v_bs * V(0.3)), V(nullptr), (v_ta * v_out), V(false), v_lineC, maximum({V(2), (v_bs * V(0.12))})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_code}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_bs * V(0.8))}, {L"x"_k, ((v_S[L"x"_k] - (v_lw * V(1.4))) - (v_bs * V(1.4)))}, {L"y"_k, v_S[L"y"_k]}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_ta * v_out)}, {L"ghost"_k, V(false)}})});
                    (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_lx}, {L"y"_k, (v_S[L"y"_k] - (v_rom ? (v_ls * V(0.4)) : V(0)))}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miAt({v_env, (V(0.1) + (v_i * V(0.12)))})}})})}));
                    if(v_rom){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_rom}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.8))}, {L"track"_k, V(0.15)}, {L"align"_k, L"left"_v}, {L"x"_k, v_lx}, {L"y"_k, (v_S[L"y"_k] + (v_size * V(0.55)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_ta * v_out)}, {L"ghost"_k, V(false)}})});
                    }
                }else{
                    V v_d = v_S[L"side"_k];
                    V v_w = v_meas({v_c, v_p[L"font"_k], v_size, record({{L"track"_k, V(0.02)}})})[L"w"_k];
                    V v_lx = root[L"clamp"_k]({v_S[L"x"_k], ((v_W * V(0.04)) + (v_w / V(2))), ((v_W * V(0.96)) - (v_w / V(2)))});
                    V v_by = ((v_S[L"y"_k] + (v_d * (v_lw * V(1.25)))) + (V(v_d < V(0)) ? ((-v_bs) * V(1.8)) : V(0)));
                    v_env.invoke(L"rrect"_k, {(v_S[L"x"_k] - (v_bs * V(1.4))), v_by, (v_bs * V(2.8)), (v_bs * V(1.8)), (v_bs * V(0.3)), V(nullptr), (v_ta * v_out), V(false), v_lineC, maximum({V(2), (v_bs * V(0.12))})});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_code}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_bs * V(0.8))}, {L"x"_k, v_S[L"x"_k]}, {L"y"_k, (v_by + (v_bs * V(0.9)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_ta * v_out)}, {L"ghost"_k, V(false)}})});
                    V v_ny = (v_S[L"y"_k] + (v_d * ((((v_lw * V(1.25)) + (v_bs * V(2.2))) + (v_size * V(0.5))) + (([&](V t)->V{return bool(t) ? v_rom : t;})(V(v_d < V(0))) ? (v_ls * V(1.2)) : V(0)))));
                    (v_bb = root[L"unionBB"_k]({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_c}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_lx}, {L"y"_k, v_ny}, {L"track"_k, V(0.02)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miAt({v_env, (V(0.1) + (v_i * V(0.12)))})}})})}));
                    if(v_rom){
                        v_env.invoke(L"draw"_k, {record({{L"text"_k, v_rom}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.75))}, {L"track"_k, V(0.15)}, {L"x"_k, v_lx}, {L"y"_k, (V(v_d < V(0)) ? ((v_ny + (v_size * V(0.5))) + (v_ls * V(0.7))) : ((v_ny + (v_size * V(0.5))) + (v_ls * V(0.9))))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_ta * v_out)}, {L"ghost"_k, V(false)}})});
                    }
                }
                return {};
            })});
            V v_ba = (v_tin({v_env, V(0.05), V(0.4), v_E[L"outBack"_k]}) * v_out);
            if(V(v_ba > V(0.01))){
                V v_R = (v_lw * V(1.7));
                V v_cx2 = (v_port ? v_pts[V(0)][V(0)] : (v_pts[V(0)][V(0)] + (v_R * V(0.2))));
                V v_cy2 = (v_port ? (v_pts[V(0)][V(1)] + (v_R * V(0.1))) : (v_pts[V(0)][V(1)] + (((V(v_st[V(0)][L"side"_k] < V(0)) ? V(1) : (-V(1))) * v_R) * V(2))));
                v_env.invoke(L"circle"_k, {v_cx2, v_cy2, (v_R * v_ba), v_sc[L"bg"_k], v_lineC, maximum({V(3), (v_lw * V(0.5))}), V(1), V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"letter"_k]}, {L"font"_k, L"gothic_black"_v}, {L"size"_k, ((v_R * V(1.1)) * v_ba)}, {L"x"_k, v_cx2}, {L"y"_k, v_cy2}, {L"color"_k, v_sc[L"fg"_k]}, {L"ghost"_k, V(false)}})});
            }
            return v_bb;
        })}
    })});
    v_reg({L"stationSign"_v, record({
        {L"name"_k, L"駅名標"_v},
        {L"tags"_k, list({L"graphic"_v, L"pop"_v, L"editorial"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"center"_v},
        {L"treat"_k, L"safe"_v},
        {L"portrait"_k, V(0.6)},
        {L"fits"_k, formula([=](Arguments args293) mutable -> V {
            V v_n = args293[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.4)}, {L"wipe"_k, V(1.3)}, {L"slice"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args294) mutable -> V {
            V v_rng = args294[0];
            V v_cut = args294[1];
            V v_st = args294[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"letter"_k, v_rng.invoke(L"pick"_k, {list({L"JZ"_v, L"LY"_v, L"KT"_v, L"SN"_v})})}, {L"num"_k, v_rng.invoke(L"int"_k, {V(1), V(36)})}, {L"band"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"accent2"_v, L"ink"_v})})}, {L"posts"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args295) mutable -> V {
            V v_env = args295[0];
            V item296 = v_env;
            V v_W = item296[L"W"_k];
            V v_H = item296[L"H"_k];
            V v_sc = item296[L"sc"_k];
            V v_ctx = item296[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_C = v_card({v_sc});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_bw = (v_port ? (v_W * V(0.92)) : minimum({(v_W * V(0.86)), (v_H * V(2.2))}));
            V v_bh = (v_port ? (v_bw * V(0.62)) : (v_bw * V(0.36)));
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))})});
            V v_eo = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_a = (root[L"clamp"_k]({(v_e * V(2))}) * (V(1) - v_eo));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_x0 = ((v_W / V(2)) - (v_bw / V(2)));
            V v_y0 = (((((v_H / V(2)) - (v_bh / V(2))) - (v_port ? (v_H * V(0.04)) : (v_H * V(0.03)))) - (((V(1) - v_e) * v_H) * V(0.2))) + ((v_eo * v_H) * V(0.05)));
            V v_boardC = (V(root[L"contrast"_k]({v_C[L"fill"_k], v_sc[L"bg"_k]}) >= V(1.4)) ? v_C[L"fill"_k] : v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})}));
            V v_txC = v_onCol({v_sc, v_boardC});
            V v_bandC = v_plateCol({v_sc, (V(v_p[L"band"_k] == L"accent2"_v) ? list({v_sc[L"accent2"_k], v_sc[L"accent"_k]}) : (V(v_p[L"band"_k] == L"ink"_v) ? list({v_sc[L"ink"_k], v_sc[L"accent"_k]}) : list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}))), v_boardC, V(1.4)});
            if(v_p[L"posts"_k]){
                V v_pw = (v_bw * V(0.018));
                list({V(0.12), V(0.88)}).invoke(L"forEach"_k, {formula([&](Arguments args297) mutable -> V {
                    V v_f = args297[0];
                    return v_env.invoke(L"rect"_k, {((v_x0 + (v_bw * v_f)) - (v_pw / V(2))), (v_y0 + v_bh), v_pw, (((v_H - v_y0) - v_bh) + V(10)), v_sc[L"sub"_k], v_a, V(false)});
                })});
            }
            v_shadowR({v_env, v_x0, v_y0, v_bw, v_bh, (v_bh * V(0.04)), v_a, (v_u * V(0.012))});
            v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_bw, v_bh, (v_bh * V(0.04)), v_boardC, v_a, V(false), V(nullptr), V(1.5)});
            V v_L = v_flat({([&](V t)->V{return bool(t) ? t : L""_v;})(v_env[L"cut"_k][L"lineText"_k])});
            V v_T = v_flat({v_t0});
            V v_idx = v_L.invoke(L"indexOf"_k, {v_T});
            V v_cutS = formula([=](Arguments args298) mutable -> V {
                V v_s2 = args298[0];
                V v_n2 = args298[1];
                V v_fromEnd = args298[2];
                V v_arr = flatten({v_s2.invoke(L"trim"_k)});
                return (v_fromEnd ? v_arr.invoke(L"slice"_k, {(-v_n2)}) : v_arr.invoke(L"slice"_k, {V(0), v_n2})).invoke(L"join"_k, {L""_v});
            });
            V v_prev = (V(v_idx > V(0)) ? v_cutS({v_L.invoke(L"slice"_k, {V(0), v_idx}), V(6), V(true)}) : L""_v);
            V v_next = (([&](V t)->V{return bool(t) ? V((v_idx + v_T[L"length"_k]) < v_L[L"length"_k]) : t;})(V(v_idx >= V(0))) ? v_cutS({v_L.invoke(L"slice"_k, {(v_idx + v_T[L"length"_k])}), V(6), V(false)}) : L""_v);
            V v_bandY = (v_y0 + (v_bh * (v_port ? V(0.66) : V(0.64))));
            V v_bandH = (v_bh * (v_port ? V(0.075) : V(0.1)));
            V v_be = (v_tin({v_env, V(0.15), V(0.5), v_E[L"inOutCubic"_k]}) * v_out);
            v_env.invoke(L"rect"_k, {v_x0, v_bandY, (v_bw * v_be), v_bandH, v_bandC, v_a, V(false)});
            V v_cx = (v_W / V(2));
            V v_bxW = (v_bw * V(0.28));
            if(V(v_be > V(0.5))){
                v_env.invoke(L"rect"_k, {(v_cx - (v_bxW / V(2))), (v_bandY - (v_bandH * V(0.25))), v_bxW, (v_bandH * V(1.5)), v_bandC, v_a, V(false)});
                v_env.invoke(L"poly"_k, {list({list({(v_x0 + (v_bw * V(0.97))), (v_bandY - (v_bandH * V(0.4)))}), list({(v_x0 + v_bw), (v_bandY + (v_bandH / V(2)))}), list({(v_x0 + (v_bw * V(0.97))), (v_bandY + (v_bandH * V(1.4)))})}), v_bandC, (v_a * root[L"clamp"_k]({((v_be - V(0.5)) * V(2))})), V(false)});
            }
            V v_bs = (v_bh * (v_port ? V(0.16) : V(0.2)));
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_bw - (((v_bw * V(0.06)) + (v_bs * V(1.4))) * V(2))), (v_bh * (v_port ? V(0.42) : V(0.4))), record({{L"track"_k, V(0.12)}, {L"lead"_k, V(1.05)}}), (v_port ? V(2) : V(1))});
            V v_size = minimum({v_fb[L"size"_k], (v_bh * V(0.36))});
            V v_ny = (v_y0 + (v_bh * (v_port ? V(0.3) : V(0.3))));
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_ny}, {L"track"_k, V(0.12)}, {L"lead"_k, V(1.05)}, {L"color"_k, v_txC}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.15)})}})});
            V v_fa = (v_tin({v_env, V(0.25), V(0.4), v_E[L"outCubic"_k]}) * v_out);
            V v_rom = v_romajiOf({v_env});
            V v_sub2 = (v_rom ? (v_rom.invoke(L"charAt"_k, {V(0)}) + v_rom.invoke(L"slice"_k, {V(1)}).invoke(L"toLowerCase"_k)) : (L"No."_v + v_lineNo({v_env})));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_sub2}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_ls * (v_port ? V(1.1) : V(1.2)))}, {L"track"_k, V(0.1)}, {L"x"_k, v_cx}, {L"y"_k, ((v_bandY - (v_bandH * V(0.25))) - (v_ls * V(1.3)))}, {L"color"_k, v_txC}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
            V v_bx2 = (v_x0 + (v_bw * V(0.06)));
            V v_by2 = (v_ny - (v_bs / V(2)));
            v_env.invoke(L"rrect"_k, {v_bx2, v_by2, v_bs, (v_bs * V(1.1)), (v_bs * V(0.12)), v_boardC, v_fa, V(false), v_bandC, maximum({V(2), (v_bs * V(0.08))})});
            v_env.invoke(L"rect"_k, {v_bx2, v_by2, v_bs, (v_bs * V(0.34)), v_bandC, v_fa, V(false)});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"letter"_k]}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_bs * V(0.24))}, {L"x"_k, (v_bx2 + (v_bs / V(2)))}, {L"y"_k, (v_by2 + (v_bs * V(0.17)))}, {L"color"_k, v_onCol({v_sc, v_bandC})}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pad2({v_p[L"num"_k]})}, {L"font"_k, L"gothic_black"_v}, {L"size"_k, (v_bs * V(0.5))}, {L"x"_k, (v_bx2 + (v_bs / V(2)))}, {L"y"_k, (v_by2 + (v_bs * V(0.72)))}, {L"color"_k, v_txC}, {L"alpha"_k, v_fa}, {L"ghost"_k, V(false)}})});
            V v_py = ((v_bandY + v_bandH) + (((v_bh - (v_bandY - v_y0)) - v_bandH) * V(0.5)));
            V v_pv = ([&](V t)->V{return bool(t) ? t : ((L"← "_v + v_p[L"letter"_k]) + v_pad2({maximum({V(0), (v_p[L"num"_k] - V(1))})}));})(v_prev);
            V v_nx = ([&](V t)->V{return bool(t) ? t : ((v_p[L"letter"_k] + v_pad2({(v_p[L"num"_k] + V(1))})) + L" →"_v);})(v_next);
            V v_pf = (v_prev ? v_p[L"font"_k] : v_monoF({v_env}));
            V v_nf = (v_next ? v_p[L"font"_k] : v_monoF({v_env}));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_pv}, {L"font"_k, v_pf}, {L"size"_k, (v_ls * V(1.25))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + (v_bw * V(0.04)))}, {L"y"_k, v_py}, {L"color"_k, v_txC}, {L"alpha"_k, (v_fa * (v_prev ? V(1) : V(0.7)))}, {L"ghost"_k, V(false)}})});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_nx}, {L"font"_k, v_nf}, {L"size"_k, (v_ls * V(1.25))}, {L"align"_k, L"right"_v}, {L"x"_k, (v_x0 + (v_bw * V(0.96)))}, {L"y"_k, v_py}, {L"color"_k, v_txC}, {L"alpha"_k, (v_fa * (v_next ? V(1) : V(0.7)))}, {L"ghost"_k, V(false)}})});
            V{};
            return (v_bb ? v_box({v_x0, v_y0, (v_x0 + v_bw), (v_y0 + v_bh)}) : V(nullptr));
        })}
    })});
    v_reg({L"noren"_v, record({
        {L"name"_k, L"暖簾"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"vcols"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args299) mutable -> V {
            V v_n = args299[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(12)) : t;})(V(v_n >= V(1)));
        })},
        {L"portrait"_k, V(1.1)},
        {L"enterBias"_k, record({{L"wipe"_k, V(1.5)}, {L"blur"_k, V(1.3)}, {L"cut"_k, V(1.2)}, {L"slice"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args300) mutable -> V {
            V v_rng = args300[0];
            V v_cut = args300[1];
            V v_st = args300[2];
            V v_n = v_cut[L"n"_k];
            V v_units = (V(v_n <= V(4)) ? v_charUnits({v_cut[L"text"_k]}) : v_splitK({v_cut[L"text"_k], minimum({V(4), V(std::ceil(((v_n / V(3))).number()))}), minimum({V(4), V(std::ceil(((v_n / V(3))).number()))})}));
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"units"_k, v_units}, {L"cloth"_k, v_rng.invoke(L"pick"_k, {list({L"ink"_v, L"accent"_v, L"ink"_v})})}, {L"mon"_k, v_rng.invoke(L"chance"_k, {V(0.35)})}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}, {L"wind"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args301) mutable -> V {
            V v_env = args301[0];
            V item302 = v_env;
            V v_W = item302[L"W"_k];
            V v_H = item302[L"H"_k];
            V v_sc = item302[L"sc"_k];
            V v_ctx = item302[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_units = (([&](V t)->V{return bool(t) ? v_p[L"units"_k][L"length"_k] : t;})(v_p[L"units"_k]) ? v_p[L"units"_k] : list({v_vtext({v_env[L"cut"_k][L"text"_k]})})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}).invoke(L"map"_k, {v_vtext});
            if(V(v_units[L"length"_k] == V(1))){
                (v_units = list({L""_v, v_units[V(0)], L""_v}));
            }
            V v_k = v_units[L"length"_k];
            V v_clothC = v_plateCol({v_sc, (V(v_p[L"cloth"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : list({v_sc[L"ink"_k], v_sc[L"accent"_k]}))});
            V v_tc = v_onCol({v_sc, v_clothC});
            V v_nw = (v_port ? (v_W * V(0.88)) : minimum({(v_W * V(0.74)), (v_H * V(1.3))}));
            V v_nh = (v_port ? (v_H * V(0.56)) : (v_H * V(0.7)));
            V v_rodY = (v_H * (v_port ? V(0.18) : V(0.12)));
            V v_x0 = ((v_W / V(2)) - (v_nw / V(2)));
            V v_gap = (v_nw * V(0.012));
            V v_pw = ((v_nw - (v_gap * (v_k - V(1)))) / v_k);
            V v_rodE = v_tin({v_env, V(0), V(0.4), v_E[L"outCubic"_k]});
            V v_fadeO = (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.55)) / V(0.45))}));
            V v_lw = maximum({V(4), (v_u * V(0.012))});
            v_env.invoke(L"rrect"_k, {(v_x0 - (v_nw * V(0.06))), (v_rodY - (v_lw / V(2))), ((v_nw * V(1.12)) * v_rodE), v_lw, (v_lw / V(2)), v_sc[L"sub"_k], v_fadeO, V(false)});
            V v_part = v_E[L"inOutCubic"_k]({v_env[L"pOut"_k]});
            V v_bb = V(nullptr);
            V v_maxG = maximum(flatten({v_units.invoke(L"map"_k, {formula([&](Arguments args303) mutable -> V {
                V v_t = args303[0];
                return root[L"glyphCount"_k]({v_t});
            })})}).items());
            V v_hem = (v_nh * V(0.08));
            V v_size = minimum({(((v_nh - (v_hem * V(1.6))) * V(0.84)) / maximum({v_maxG, V(1.6)})), (v_pw * V(0.66))});
            for(V v_i = V(0); V(v_i < v_k); (v_i++)){
                verifyBudget();
                V v_t1 = (V(0.04) + (v_i * V(0.06)));
                V v_drop = v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - v_t1) / V(0.45))})});
                if(V(v_drop <= V(0))){
                    continue;
                }
                V v_px = (v_x0 + (v_i * (v_pw + v_gap)));
                V v_side = (((v_i + V(0.5)) / v_k) - V(0.5));
                V v_sway = (((V(std::sin(((((v_env[L"ltb"_k] * V(1.2)) + (v_i * V(0.8))) + v_p[L"ph"_k])).number())) * V(1.1)) * v_p[L"wind"_k]) + (((v_part * sign(([&](V t)->V{return bool(t) ? t : V(0.001);})(v_side))) * V(26)) * (V(0.4) + (V(std::abs((v_side).number())) * V(1.4)))));
                V v_hh = (v_nh * v_drop);
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_px + (v_pw / V(2))), v_rodY});
                v_ctx.invoke(L"rotate"_k, {(v_sway * root[L"DEG"_k])});
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {(((-v_pw) / V(2)) - V(2)), (-v_lw), (v_pw + V(4)), (v_hh + v_lw)});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"clip"_k);
                v_env.invoke(L"rect"_k, {((-v_pw) / V(2)), ((-v_lw) * V(0.2)), v_pw, v_nh, v_clothC, v_fadeO, V(false)});
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    v_env.invoke(L"rect"_k, {((-v_pw) / V(2)), ((-v_lw) * V(0.2)), v_pw, v_hem, root[L"mix"_k]({v_clothC, v_darkest({v_sc}), V(0.25)}), v_fadeO, V(false)});
                    V v_g = v_ctx.invoke(L"createLinearGradient"_k, {((-v_pw) / V(2)), V(0), (v_pw / V(2)), V(0)});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_darkest({v_sc}), V(0.18)})});
                    v_g.invoke(L"addColorStop"_k, {V(0.5), root[L"rgba"_k]({v_darkest({v_sc}), V(0)})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_darkest({v_sc}), V(0.12)})});
                    (v_ctx.at(L"globalAlpha"_k) = v_fadeO);
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"fillRect"_k, {((-v_pw) / V(2)), v_hem, v_pw, (v_nh - v_hem)});
                    (v_ctx.at(L"globalAlpha"_k) = V(1));
                }
                if(([&](V t)->V{return bool(t) ? V(v_k > V(1)) : t;})(([&](V t)->V{return bool(t) ? V(v_i == (V(std::floor(((v_k / V(2))).number())) - ((v_k % V(2)) ? V(0) : V(1)))) : t;})(v_p[L"mon"_k]))){
                    V v_mx0 = ((v_k % V(2)) ? V(0) : ((v_pw / V(2)) + (v_gap / V(2))));
                    V v_my0 = (v_hem + (v_pw * V(0.2)));
                    V v_mr = (v_pw * V(0.1));
                    v_env.invoke(L"circle"_k, {v_mx0, v_my0, v_mr, v_tc, V(nullptr), V(0), v_fadeO, V(false)});
                    v_env.invoke(L"circle"_k, {v_mx0, v_my0, (v_mr * V(0.62)), v_clothC, V(nullptr), V(0), v_fadeO, V(false)});
                    v_env.invoke(L"circle"_k, {v_mx0, v_my0, (v_mr * V(0.3)), v_tc, V(nullptr), V(0), v_fadeO, V(false)});
                }
                V v_t = ([&](V t)->V{return bool(t) ? t : L""_v;})(v_units[v_i]);
                if(v_t){
                    V v_g2 = root[L"glyphCount"_k]({v_t});
                    V v_r = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_t}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, (((v_hem + ((v_nh - v_hem) * V(0.5))) - ((v_g2 * v_size) * V(0.52))) + (v_p[L"mon"_k] ? (v_pw * V(0.12)) : V(0)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.04)}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_t1 + V(0.15))})}})});
                    if(v_r){
                        (v_bb = root[L"unionBB"_k]({v_bb, v_box({v_px, v_rodY, (v_px + v_pw), (v_rodY + v_nh)})}));
                    }
                }
                v_ctx.invoke(L"restore"_k);
                v_ctx.invoke(L"restore"_k);
            }
            return v_bb;
        })}
    })});
    v_reg({L"tanzaku"_v, record({
        {L"name"_k, L"短冊"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"vcols"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args304) mutable -> V {
            V v_n = args304[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"portrait"_k, V(1.2)},
        {L"enterBias"_k, record({{L"blur"_k, V(1.3)}, {L"drop"_k, V(1.3)}, {L"cut"_k, V(1.2)}, {L"slice"_k, V(0.4)}, {L"stretch"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args305) mutable -> V {
            V v_rng = args305[0];
            V v_cut = args305[1];
            V v_st = args305[2];
            V v_n = v_cut[L"n"_k];
            V v_k = (V(v_n <= V(6)) ? V(1) : (V(v_n <= V(11)) ? V(2) : V(3)));
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.4)}) ? L"brush"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})}))}, {L"chunks"_k, (v_hasLatin({v_cut[L"text"_k]}) ? v_splitK({v_cut[L"text"_k], v_k}) : v_splitK({v_strip({v_cut[L"text"_k]}), v_k, v_k}))}, {L"extra"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}, {L"cols"_k, list({v_rng.invoke(L"int"_k, {V(0), V(4)}), v_rng.invoke(L"int"_k, {V(0), V(4)}), v_rng.invoke(L"int"_k, {V(0), V(4)}), v_rng.invoke(L"int"_k, {V(0), V(4)}), v_rng.invoke(L"int"_k, {V(0), V(4)}), v_rng.invoke(L"int"_k, {V(0), V(4)})})}, {L"ph"_k, v_rng.invoke(L"range"_k, {V(0), V(6)})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}});
        })},
        {L"render"_k, formula([=](Arguments args306) mutable -> V {
            V v_env = args306[0];
            V item307 = v_env;
            V v_W = item307[L"W"_k];
            V v_H = item307[L"H"_k];
            V v_sc = item307[L"sc"_k];
            V v_ctx = item307[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_C = v_card({v_sc});
            V v_chunks = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k] : list({v_vtext({v_env[L"cut"_k][L"text"_k]})})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})}).invoke(L"map"_k, {v_vtext});
            V v_k = v_chunks[L"length"_k];
            V v_pal = list({v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})}), v_C[L"fill"_k], v_plateCol({v_sc, list({v_sc[L"accent2"_k], v_sc[L"sub"_k], v_sc[L"accent"_k]})}), root[L"mix"_k]({v_sc[L"bg"_k], v_sc[L"accent"_k], V(0.55)}), v_plateCol({v_sc, list({v_sc[L"ink"_k], v_sc[L"fg"_k]})})});
            V v_by = formula([=](Arguments args308) mutable -> V {
                V v_x = args308[0];
                return (((v_H * V(0.1)) + ((((v_x / v_W) * v_H) * V(0.06)) * v_p[L"dir"_k])) + ((V(std::sin((((v_x / v_W) * V(3))).number())) * v_H) * V(0.012)));
            });
            V v_be = (v_tin({v_env, V(0), V(0.5), v_E[L"inOutCubic"_k]}) * v_out);
            V v_bpts = list({});
            for(V v_i = V(0); V(v_i <= V(24)); (v_i++)){
                verifyBudget();
                V v_x = root[L"lerp"_k]({(-V(20)), (v_W + V(20)), (v_i / V(24))});
                v_bpts.invoke(L"push"_k, {list({v_x, v_by({v_x})})});
            }
            V v_stemC = root[L"mix"_k]({v_plateCol({v_sc, list({v_sc[L"accent2"_k], v_sc[L"sub"_k]})}), v_sc[L"sub"_k], V(0.3)});
            v_env.invoke(L"polyPartial"_k, {v_bpts, v_be, v_stemC, maximum({V(5), (v_u * V(0.01))}), V(1), V(false)});
            for(V v_i = V(1); V(v_i < V(8)); (v_i++)){
                verifyBudget();
                V v_nx = ((v_W * v_i) / V(8));
                if(V((v_nx / v_W) < v_be)){
                    v_env.invoke(L"line"_k, {list({list({v_nx, (v_by({v_nx}) - (v_u * V(0.009)))}), list({v_nx, (v_by({v_nx}) + (v_u * V(0.009)))})}), root[L"mix"_k]({v_stemC, v_darkest({v_sc}), V(0.4)}), maximum({V(3), (v_u * V(0.005))}), v_out, V(false)});
                }
            }
            for(V v_i = V(0); V(v_i < V(9)); (v_i++)){
                verifyBudget();
                V v_lx = (v_W * (V(0.05) + (v_i * V(0.115))));
                V v_la = (root[L"clamp"_k]({((v_be * V(9)) - v_i)}) * v_out);
                if(V(v_la <= V(0))){
                    continue;
                }
                V v_ang = ((((v_i % V(2)) ? V(1) : (-V(1))) * V(35)) + (V(std::sin((((v_env[L"ltb"_k] * V(1.4)) + v_i)).number())) * V(6)));
                V v_L = (v_u * V(0.07));
                V v_wdt = (v_u * V(0.018));
                V v_ly = v_by({v_lx});
                V v_ca = V(std::cos(((v_ang * root[L"DEG"_k])).number()));
                V v_sa = V(std::sin(((v_ang * root[L"DEG"_k])).number()));
                V v_pts = list({list({v_lx, v_ly}), list({((v_lx + ((v_ca * v_L) * V(0.5))) - (v_sa * v_wdt)), ((v_ly + ((v_sa * v_L) * V(0.5))) + (v_ca * v_wdt))}), list({(v_lx + (v_ca * v_L)), (v_ly + (v_sa * v_L))}), list({((v_lx + ((v_ca * v_L) * V(0.5))) + (v_sa * v_wdt)), ((v_ly + ((v_sa * v_L) * V(0.5))) - (v_ca * v_wdt))})});
                v_env.invoke(L"blob"_k, {v_pts, v_stemC, (v_la * V(0.85)), V(false)});
            }
            V v_nS = (v_k + (v_port ? V(1) : v_p[L"extra"_k]));
            V v_hero = list({});
            V v_order = list({});
            for(V v_i = V(0); V(v_i < v_nS); (v_i++)){
                verifyBudget();
                v_order.invoke(L"push"_k, {v_i});
            }
            V v_mid = V(std::floor((((v_nS - v_k) / V(2))).number()));
            V v_maxG = maximum(flatten({v_chunks.invoke(L"map"_k, {formula([&](Arguments args309) mutable -> V {
                V v_c = args309[0];
                return root[L"glyphCount"_k]({v_c});
            })})}).items());
            V v_sw = minimum({((v_W * (v_port ? V(0.9) : V(0.62))) / (v_nS * V(1.3))), (v_u * (v_port ? V(0.2) : V(0.16)))});
            V v_shMax = (v_H * (v_port ? V(0.7) : V(0.72)));
            V v_size = minimum({(v_sw * V(0.64)), ((v_shMax - (v_sw * V(0.4))) / ((maximum({v_maxG, V(2.5)}) * V(1.08)) + V(1.6)))});
            V v_bb = V(nullptr);
            for(V v_i = V(0); V(v_i < v_nS); (v_i++)){
                verifyBudget();
                V v_isL = ([&](V t)->V{return bool(t) ? V(v_i < (v_mid + v_k)) : t;})(V(v_i >= v_mid));
                V v_t = (v_isL ? v_chunks[(v_i - v_mid)] : L""_v);
                V v_x = ((v_W / V(2)) + ((((v_i - ((v_nS - V(1)) / V(2))) * v_sw) * V(1.3)) * (v_port ? V(1) : V(1.1))));
                V v_top = (v_by({v_x}) + (v_u * V(0.012)));
                V v_sh = (v_isL ? maximum({(v_sw * V(2.6)), (((root[L"glyphCount"_k]({v_t}) * v_size) * V(1.08)) + (v_size * V(1.6)))}) : (v_sw * (V(2.4) + ((v_i % V(3)) * V(0.5)))));
                V v_string = (v_u * (V(0.03) + ((v_i % V(3)) * V(0.022))));
                V v_t1 = (V(0.05) + (V(std::abs(((v_i - ((v_nS - V(1)) / V(2)))).number())) * V(0.07)));
                V v_e = root[L"clamp"_k]({((v_env[L"lt"_k] - v_t1) / V(0.5))});
                if(V(v_e <= V(0))){
                    continue;
                }
                V v_drop = (((V(1) - v_E[L"outBack"_k]({v_e, V(1.6)})) * v_H) * V(0.25));
                V v_sway = ((V(std::sin(((((v_env[L"ltb"_k] * V(1.3)) + (v_i * V(0.9))) + v_p[L"ph"_k])).number())) * V(2.5)) + ((v_E[L"inCubic"_k]({v_env[L"pOut"_k]}) * ((v_i % V(2)) ? V(1) : (-V(1)))) * V(20)));
                V v_a = (root[L"clamp"_k]({(v_e * V(3))}) * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.4)) / V(0.6))})));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_top});
                v_ctx.invoke(L"rotate"_k, {(v_sway * root[L"DEG"_k])});
                v_ctx.invoke(L"translate"_k, {V(0), (-v_drop)});
                v_env.invoke(L"line"_k, {list({list({V(0), V(0)}), list({V(0), v_string})}), v_sc[L"sub"_k], maximum({V(1), (v_u * V(0.0016))}), v_a, V(false)});
                V v_col = (v_isL ? v_pal[(V((v_p[L"cols"_k][(v_i % V(6))] % V(3)) == V(1)) ? V(1) : (V((v_p[L"cols"_k][(v_i % V(6))] % V(3)) == V(2)) ? V(2) : V(0)))] : v_pal[((v_p[L"cols"_k][(v_i % V(6))] + V(3)) % V(5))]);
                v_shadowR({v_env, ((-v_sw) / V(2)), v_string, v_sw, v_sh, V(0), v_a, (v_u * V(0.008))});
                v_env.invoke(L"rect"_k, {((-v_sw) / V(2)), v_string, v_sw, v_sh, v_col, v_a, V(false)});
                if(V(root[L"contrast"_k]({v_col, v_sc[L"bg"_k]}) < V(1.3))){
                    v_env.invoke(L"line"_k, {list({list({((-v_sw) / V(2)), v_string}), list({(v_sw / V(2)), v_string}), list({(v_sw / V(2)), (v_string + v_sh)}), list({((-v_sw) / V(2)), (v_string + v_sh)}), list({((-v_sw) / V(2)), v_string})}), root[L"mix"_k]({v_sc[L"fg"_k], v_col, V(0.5)}), V(1.2), v_a, V(false)});
                }
                v_env.invoke(L"circle"_k, {V(0), (v_string + (v_sw * V(0.18))), (v_sw * V(0.05)), v_sc[L"bg"_k], V(nullptr), V(0), v_a, V(false)});
                if(v_isL){
                    V v_r = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_t}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, (v_string + (v_size * V(0.9)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.06)}, {L"color"_k, v_onCol({v_sc, v_col})}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_t1 + V(0.25))})}})});
                    if(v_r){
                        v_hero.invoke(L"push"_k, {V(1)});
                    }
                    (v_bb = root[L"unionBB"_k]({v_bb, v_box({(v_x - (v_sw / V(2))), (v_top + v_string), (v_x + (v_sw / V(2))), ((v_top + v_string) + v_sh)})}));
                }
                v_ctx.invoke(L"restore"_k);
            }
            return v_bb;
        })}
    })});
    V v_KUJI = list({L"大吉"_v, L"吉"_v, L"中吉"_v, L"小吉"_v, L"末吉"_v, L"大吉"_v});
    V v_KUJI_CAT = list({L"願望"_v, L"待人"_v, L"失物"_v, L"旅行"_v, L"商売"_v, L"学問"_v, L"恋愛"_v, L"健康"_v});
    v_reg({L"omikuji"_v, record({
        {L"name"_k, L"おみくじ"_v},
        {L"tags"_k, list({L"emotional"_v, L"calm"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"vcols"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args310) mutable -> V {
            V v_n = args310[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"portrait"_k, V(1.1)},
        {L"enterBias"_k, record({{L"wipe"_k, V(1.5)}, {L"blur"_k, V(1.3)}, {L"type"_k, V(1.2)}})},
        {L"plan"_k, formula([=](Arguments args311) mutable -> V {
            V v_rng = args311[0];
            V v_cut = args311[1];
            V v_st = args311[2];
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.4)}) ? L"brush"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v})})}))}, {L"rank"_k, v_rng.invoke(L"pick"_k, {v_KUJI})}, {L"cats"_k, v_KUJI_CAT.invoke(L"slice"_k).invoke(L"sort"_k, {formula([&](Arguments ) mutable -> V {
                return (v_rng({}) - V(0.5));
            })}).invoke(L"slice"_k, {V(0), V(4)})}});
        })},
        {L"render"_k, formula([=](Arguments args313) mutable -> V {
            V v_env = args313[0];
            V item314 = v_env;
            V v_W = item314[L"W"_k];
            V v_H = item314[L"H"_k];
            V v_sc = item314[L"sc"_k];
            V v_ctx = item314[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_C = v_card({v_sc});
            V v_red = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_C[L"text"_k]}), v_C[L"fill"_k], V(1.7)});
            V v_t0 = v_vtext({v_env[L"cut"_k][L"text"_k]});
            V v_sw = (v_port ? (v_W * V(0.84)) : minimum({(v_W * V(0.88)), (v_H * V(1.7))}));
            V v_sh = (v_port ? minimum({(v_H * V(0.82)), (v_sw * V(1.7))}) : minimum({(v_H * V(0.66)), (v_sw * V(0.46))}));
            V v_x0 = ((v_W / V(2)) - (v_sw / V(2)));
            V v_y0 = ((v_H / V(2)) - (v_sh / V(2)));
            V v_op = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_ltU({v_env}) - V(0.03)) / V(0.55))})}) * (V(1) - v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_pOutU({v_env}) - V(0.1)) / V(0.8))})})));
            V v_a = (v_tin({v_env, V(0), V(0.2), v_E[L"outCubic"_k]}) * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.75)) / V(0.25))})));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_vis = maximum({V(0.12), v_op});
            V v_cx0 = (v_port ? v_x0 : (v_x0 + (v_sw * (V(1) - v_vis))));
            V v_cy0 = v_y0;
            V v_cw = (v_port ? v_sw : (v_sw * v_vis));
            V v_ch = (v_port ? (v_sh * v_vis) : v_sh);
            v_shadowR({v_env, v_cx0, v_cy0, v_cw, v_ch, V(0), v_a, (v_u * V(0.012))});
            v_env.invoke(L"rect"_k, {v_cx0, v_cy0, v_cw, v_ch, v_C[L"fill"_k], v_a, V(false)});
            if(v_C[L"edge"_k]){
                v_env.invoke(L"line"_k, {list({list({v_cx0, v_cy0}), list({(v_cx0 + v_cw), v_cy0}), list({(v_cx0 + v_cw), (v_cy0 + v_ch)}), list({v_cx0, (v_cy0 + v_ch)}), list({v_cx0, v_cy0})}), v_C[L"line"_k], V(1.2), v_a, V(false)});
            }
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {v_cx0, v_cy0, v_cw, v_ch});
            v_ctx.invoke(L"clip"_k);
            V v_m = (minimum({v_sw, v_sh}) * V(0.05));
            V v_lw = maximum({V(1.5), (v_u * V(0.002))});
            v_env.invoke(L"line"_k, {list({list({(v_x0 + v_m), (v_y0 + v_m)}), list({((v_x0 + v_sw) - v_m), (v_y0 + v_m)}), list({((v_x0 + v_sw) - v_m), ((v_y0 + v_sh) - v_m)}), list({(v_x0 + v_m), ((v_y0 + v_sh) - v_m)}), list({(v_x0 + v_m), (v_y0 + v_m)})}), v_red, (v_lw * V(1.8)), v_a, V(false)});
            v_env.invoke(L"line"_k, {list({list({(v_x0 + (v_m * V(1.35))), (v_y0 + (v_m * V(1.35)))}), list({((v_x0 + v_sw) - (v_m * V(1.35))), (v_y0 + (v_m * V(1.35)))}), list({((v_x0 + v_sw) - (v_m * V(1.35))), ((v_y0 + v_sh) - (v_m * V(1.35)))}), list({(v_x0 + (v_m * V(1.35))), ((v_y0 + v_sh) - (v_m * V(1.35)))}), list({(v_x0 + (v_m * V(1.35))), (v_y0 + (v_m * V(1.35)))})}), v_red, (v_lw * V(0.7)), v_a, V(false)});
            V v_ix0 = (v_x0 + (v_m * V(2)));
            V v_iy0 = (v_y0 + (v_m * V(2)));
            V v_iw = (v_sw - (v_m * V(4)));
            V v_ih = (v_sh - (v_m * V(4)));
            V v_no = ((L"第"_v + v_kanjiNum({v_lineN({v_env})})) + L"番"_v);
            V v_bb;
            if(V(!v_port)){
                V v_colW = (v_ih * V(0.14));
                V v_hx = ((v_ix0 + v_iw) - (v_colW * V(0.6)));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_no}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, minimum({(v_colW * V(0.6)), ((v_ih * V(0.8)) / v_no[L"length"_k])})}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"x"_k, v_hx}, {L"y"_k, (v_iy0 + (v_ih * V(0.06)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_rw = (v_colW * V(1.2));
                V v_rx = (((v_hx - (v_colW * V(0.5))) - v_rw) - (v_m * V(0.4)));
                v_env.invoke(L"rect"_k, {v_rx, (v_iy0 + (v_ih * V(0.04))), v_rw, (v_ih * V(0.92)), v_red, v_a, V(false)});
                V v_rt = v_p[L"rank"_k];
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_rt}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, minimum({(v_rw * V(0.7)), ((v_ih * V(0.8)) / v_rt[L"length"_k])})}, {L"vertical"_k, V(true)}, {L"x"_k, (v_rx + (v_rw / V(2)))}, {L"y"_k, (v_iy0 + (v_ih / V(2)))}, {L"track"_k, V(0.2)}, {L"color"_k, v_onCol({v_sc, v_red})}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_px1 = (v_rx - v_m);
                V v_catW = (v_iw * V(0.3));
                V v_pw = ((v_px1 - (v_ix0 + v_catW)) - v_m);
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], v_pw, (v_ih * V(0.9)), record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.35)}, {L"track"_k, V(0.06)}}), V(3)});
                V v_size = minimum({v_fb[L"size"_k], (v_ih * V(0.3))});
                V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.35)}, {L"track"_k, V(0.06)}})});
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_px1 - (v_pw / V(2)))}, {L"y"_k, (v_iy0 + ((v_ih - v_mm[L"h"_k]) / V(2)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.35)}, {L"track"_k, V(0.06)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.22)})}})}));
                v_env.invoke(L"line"_k, {list({list({((v_ix0 + v_catW) + (v_m * V(0.5))), v_iy0}), list({((v_ix0 + v_catW) + (v_m * V(0.5))), (v_iy0 + v_ih)})}), v_red, v_lw, v_a, V(false)});
                v_p[L"cats"_k].invoke(L"forEach"_k, {formula([&](Arguments args315) mutable -> V {
                    V v_c = args315[0];
                    V v_i = args315[1];
                    V v_cx = ((v_ix0 + v_catW) - ((((v_i % V(2)) + V(0.5)) * v_catW) / V(2)));
                    V v_cy = (v_iy0 + ((V(std::floor(((v_i / V(2))).number())) * v_ih) / V(2)));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_c}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_ls * V(1.05))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_cx + (v_catW * V(0.12)))}, {L"y"_k, (v_cy + (v_ls * V(0.8)))}, {L"color"_k, v_red}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    v_greek({v_env, (v_cx - (v_catW * V(0.24))), (v_cy + (v_ls * V(0.8))), (v_catW * V(0.28)), ((v_ih / V(2)) - (v_ls * V(2))), (v_ls * V(0.9)), v_C[L"text"_k], (v_a * V(0.35)), (v_i + V(7)), V(true)});
                    if(V((v_i % V(2)) == V(0))){
                        v_env.invoke(L"line"_k, {list({list({v_ix0, (v_cy + (v_ih / V(2)))}), list({(v_ix0 + v_catW), (v_cy + (v_ih / V(2)))})}), v_red, (v_lw * V(0.6)), (v_a * (V(v_i == V(0)) ? V(1) : V(0))), V(false)});
                    }
                    return {};
                })});
            }else{
                V v_hh = (v_ih * V(0.1));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_no}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_hh * V(0.5))}, {L"track"_k, V(0.3)}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_iy0 + (v_hh * V(0.45)))}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_rw = (v_iw * V(0.4));
                V v_rh = (v_hh * V(1.2));
                v_env.invoke(L"rect"_k, {((v_W / V(2)) - (v_rw / V(2))), (v_iy0 + v_hh), v_rw, v_rh, v_red, v_a, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_p[L"rank"_k]}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_rh * V(0.62))}, {L"track"_k, V(0.3)}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_iy0 + v_hh) + (v_rh / V(2)))}, {L"color"_k, v_onCol({v_sc, v_red})}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_catH = (v_ih * V(0.2));
                V v_pt = (((v_iy0 + v_hh) + v_rh) + v_m);
                V v_pb = (((v_iy0 + v_ih) - v_catH) - v_m);
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_iw * V(0.84)), (v_pb - v_pt), record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.35)}, {L"track"_k, V(0.06)}}), V(3)});
                V v_size = minimum({v_fb[L"size"_k], (v_iw * V(0.3))});
                V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.35)}, {L"track"_k, V(0.06)}})});
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_pt + (((v_pb - v_pt) - v_mm[L"h"_k]) / V(2)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.35)}, {L"track"_k, V(0.06)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.25)})}})}));
                v_env.invoke(L"line"_k, {list({list({v_ix0, (v_pb + (v_m * V(0.5)))}), list({(v_ix0 + v_iw), (v_pb + (v_m * V(0.5)))})}), v_red, v_lw, v_a, V(false)});
                v_p[L"cats"_k].invoke(L"forEach"_k, {formula([&](Arguments args316) mutable -> V {
                    V v_c = args316[0];
                    V v_i = args316[1];
                    V v_cw2 = (v_iw / V(4));
                    V v_cx = ((v_ix0 + v_iw) - ((v_i + V(0.5)) * v_cw2));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_c}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, v_ls}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_cx + (v_cw2 * V(0.22)))}, {L"y"_k, (v_pb + v_m)}, {L"color"_k, v_red}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    v_greek({v_env, (v_cx - (v_cw2 * V(0.4))), (v_pb + v_m), (v_cw2 * V(0.5)), (v_catH - v_m), (v_ls * V(0.8)), v_C[L"text"_k], (v_a * V(0.35)), (v_i + V(7)), V(true)});
                    return {};
                })});
            }
            v_ctx.invoke(L"restore"_k);
            V v_cr = root[L"mix"_k]({v_C[L"fill"_k], v_C[L"text"_k], V(0.12)});
            for(V v_i = V(1); V(v_i < V(4)); (v_i++)){
                verifyBudget();
                if(v_port){
                    V v_y = (v_y0 + ((v_sh * v_i) / V(4)));
                    if(V(v_y < (v_cy0 + v_ch))){
                        v_env.invoke(L"line"_k, {list({list({v_x0, v_y}), list({(v_x0 + v_sw), v_y})}), v_cr, V(1), (v_a * V(0.8)), V(false)});
                    }
                }else{
                    V v_x = (v_x0 + ((v_sw * v_i) / V(4)));
                    if(V(v_x > v_cx0)){
                        v_env.invoke(L"line"_k, {list({list({v_x, v_y0}), list({v_x, (v_y0 + v_sh)})}), v_cr, V(1), (v_a * V(0.8)), V(false)});
                    }
                }
            }
            return v_bb;
        })}
    })});
    v_reg({L"kakejiku"_v, record({
        {L"name"_k, L"掛け軸"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"vcols"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args317) mutable -> V {
            V v_n = args317[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"portrait"_k, V(1.3)},
        {L"enterBias"_k, record({{L"blur"_k, V(1.4)}, {L"wipe"_k, V(1.3)}, {L"cut"_k, V(1.2)}, {L"slice"_k, V(0.4)}, {L"stretch"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args318) mutable -> V {
            V v_rng = args318[0];
            V v_cut = args318[1];
            V v_st = args318[2];
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.5)}) ? L"brush"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v})})}))}, {L"variant"_k, (v_portOf({v_cut}) ? L"kake"_v : v_rng.invoke(L"pick"_k, {list({L"kake"_v, L"kake"_v, L"yoko"_v})}))}, {L"mount"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v, L"sub"_v})})}, {L"seal"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}});
        })},
        {L"render"_k, formula([=](Arguments args319) mutable -> V {
            V v_env = args319[0];
            V item320 = v_env;
            V v_W = item320[L"W"_k];
            V v_H = item320[L"H"_k];
            V v_sc = item320[L"sc"_k];
            V v_ctx = item320[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_C = v_card({v_sc});
            V v_t0 = v_vtext({v_env[L"cut"_k][L"text"_k]});
            V v_mountC = root[L"mix"_k]({v_plateCol({v_sc, (V(v_p[L"mount"_k] == L"accent"_v) ? list({v_sc[L"accent"_k], v_sc[L"ink"_k]}) : (V(v_p[L"mount"_k] == L"ink"_v) ? list({v_sc[L"ink"_k], v_sc[L"accent"_k]}) : list({v_sc[L"sub"_k], v_sc[L"ink"_k]})))}), v_darkest({v_sc}), V(0.3)});
            V v_goldC = root[L"mix"_k]({v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"sub"_k]}), v_mountC, V(1.5)}), v_mountC, V(0.25)});
            V v_rodC = root[L"mix"_k]({v_darkest({v_sc}), v_sc[L"sub"_k], V(0.35)});
            V v_seal = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k]}), v_C[L"fill"_k], V(1.6)});
            V v_open = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_ltU({v_env}) - V(0.08)) / V(0.7))})}) * (V(1) - v_E[L"inOutCubic"_k]({root[L"clamp"_k]({(v_pOutU({v_env}) / V(0.85))})})));
            V v_a = (v_tin({v_env, V(0), V(0.2), v_E[L"outCubic"_k]}) * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.8)) / V(0.2))})));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_bb = V(nullptr);
            if(([&](V t)->V{return bool(t) ? V(!v_port) : t;})(V(v_p[L"variant"_k] == L"yoko"_v))){
                V v_sw = (v_W * V(0.86));
                V v_sh = minimum({(v_H * V(0.56)), (v_sw * V(0.4))});
                V v_x1 = ((v_W / V(2)) + (v_sw / V(2)));
                V v_y0 = ((v_H / V(2)) - (v_sh / V(2)));
                V v_xr = (v_x1 - (v_sw * v_open));
                V v_rodW = (v_sh * V(0.07));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_xr, (v_y0 - v_sh), ((v_x1 - v_xr) + v_rodW), (v_sh * V(3))});
                v_ctx.invoke(L"clip"_k);
                v_env.invoke(L"rect"_k, {(v_x1 - v_sw), v_y0, v_sw, v_sh, v_mountC, v_a, V(false)});
                V v_px0 = ((v_x1 - v_sw) + (v_sw * V(0.08)));
                V v_pw = (v_sw * V(0.84));
                V v_py0 = (v_y0 + (v_sh * V(0.12)));
                V v_ph2 = (v_sh * V(0.76));
                v_env.invoke(L"rect"_k, {(v_px0 - (v_sh * V(0.02))), (v_py0 - (v_sh * V(0.02))), (v_pw + (v_sh * V(0.04))), (v_ph2 + (v_sh * V(0.04))), v_goldC, v_a, V(false)});
                v_env.invoke(L"rect"_k, {v_px0, v_py0, v_pw, v_ph2, v_C[L"fill"_k], v_a, V(false)});
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_pw * V(0.8)), (v_ph2 * V(0.86)), record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.4)}, {L"track"_k, V(0.06)}}), V(4)});
                V v_size = minimum({v_fb[L"size"_k], (v_ph2 * V(0.4))});
                V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.4)}, {L"track"_k, V(0.06)}})});
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_px0 + (v_pw / V(2))) + (v_mm[L"w"_k] * V(0.1)))}, {L"y"_k, (v_py0 + ((v_ph2 - v_mm[L"h"_k]) / V(2)))}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.4)}, {L"track"_k, V(0.06)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.25)})}})}));
                if(v_p[L"seal"_k]){
                    v_env.invoke(L"rect"_k, {(((v_px0 + (v_pw / V(2))) - (v_mm[L"w"_k] * V(0.5))) - (v_size * V(0.7))), ((v_py0 + ((v_ph2 + v_mm[L"h"_k]) / V(2))) - (v_size * V(0.55))), (v_size * V(0.45)), (v_size * V(0.45)), v_seal, (v_a * root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.6)) * V(4))})), V(false)});
                }
                v_ctx.invoke(L"restore"_k);
                v_env.invoke(L"rrect"_k, {v_x1, (v_y0 - (v_rodW * V(0.8))), v_rodW, (v_sh + (v_rodW * V(1.6))), (v_rodW * V(0.4)), v_rodC, v_a, V(false)});
                v_env.invoke(L"rrect"_k, {(v_xr - v_rodW), (v_y0 - (v_rodW * V(1.4))), (v_rodW * V(1.3)), (v_sh + (v_rodW * V(2.8))), (v_rodW * V(0.5)), v_rodC, v_a, V(false)});
                return v_bb;
            }
            V v_sw = (v_port ? (v_W * V(0.6)) : minimum({(v_W * V(0.32)), (v_H * V(0.42))}));
            V v_sh = (v_H * (v_port ? V(0.8) : V(0.86)));
            V v_cx = (v_W / V(2));
            V v_y0 = (((v_H / V(2)) - (v_sh / V(2))) + (v_H * V(0.03)));
            V v_rodH = (v_sw * V(0.06));
            v_env.invoke(L"line"_k, {list({list({(v_cx - (v_sw * V(0.28))), v_y0}), list({v_cx, (v_y0 - (v_H * V(0.06)))}), list({(v_cx + (v_sw * V(0.28))), v_y0})}), v_sc[L"sub"_k], maximum({V(1.5), (v_u * V(0.0025))}), v_a, V(false)});
            v_env.invoke(L"circle"_k, {v_cx, (v_y0 - (v_H * V(0.06))), (v_u * V(0.006)), v_sc[L"fg"_k], V(nullptr), V(0), v_a, V(false)});
            V v_yb = (v_y0 + (v_sh * maximum({V(0.03), v_open})));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(v_cx - v_sw), (v_y0 - V(2)), (v_sw * V(2)), ((v_yb - v_y0) + V(2))});
            v_ctx.invoke(L"clip"_k);
            v_env.invoke(L"rect"_k, {(v_cx - (v_sw / V(2))), v_y0, v_sw, v_sh, v_mountC, v_a, V(false)});
            V v_pt = (v_y0 + (v_sh * V(0.2)));
            V v_pb = (v_y0 + (v_sh * V(0.84)));
            V v_pw = (v_sw * V(0.78));
            v_env.invoke(L"rect"_k, {((v_cx - (v_pw / V(2))) - (v_sw * V(0.02))), (v_pt - (v_sh * V(0.03))), (v_pw + (v_sw * V(0.04))), ((v_pb - v_pt) + (v_sh * V(0.06))), v_goldC, v_a, V(false)});
            v_env.invoke(L"rect"_k, {(v_cx - (v_pw / V(2))), v_pt, v_pw, (v_pb - v_pt), v_C[L"fill"_k], v_a, V(false)});
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_pw * V(0.82)), ((v_pb - v_pt) * V(0.86)), record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.35)}, {L"track"_k, V(0.08)}}), V(2)});
            V v_size = minimum({v_fb[L"size"_k], (v_pw * V(0.5))});
            V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.35)}, {L"track"_k, V(0.08)}})});
            V v_ty = (v_pt + (((v_pb - v_pt) - v_mm[L"h"_k]) * V(0.4)));
            (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_ty}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.35)}, {L"track"_k, V(0.08)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.2)})}})}));
            if(v_p[L"seal"_k]){
                V v_ss = minimum({maximum({(v_size * V(0.42)), (v_pw * V(0.1))}), (v_pw * V(0.16))});
                V v_sxx = maximum({((v_cx - (v_pw / V(2))) + (v_ss * V(0.3))), ((v_cx - (v_mm[L"w"_k] / V(2))) - (v_ss * V(1.1)))});
                V v_syy = minimum({(v_pb - (v_ss * V(1.3))), ((v_ty + v_mm[L"h"_k]) - (v_ss * V(0.6)))});
                V v_sa = (v_a * root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.7)) * V(4))}));
                v_env.invoke(L"rect"_k, {v_sxx, v_syy, v_ss, v_ss, v_seal, v_sa, V(false)});
                v_env.invoke(L"rect"_k, {(v_sxx + (v_ss * V(0.18))), (v_syy + (v_ss * V(0.18))), (v_ss * V(0.64)), (v_ss * V(0.64)), root[L"mix"_k]({v_seal, v_C[L"fill"_k], V(0.35)}), (v_sa * V(0.5)), V(false)});
            }
            v_ctx.invoke(L"restore"_k);
            v_env.invoke(L"rrect"_k, {(v_cx - (v_sw * V(0.53))), (v_y0 - (v_rodH * V(0.5))), (v_sw * V(1.06)), v_rodH, (v_rodH * V(0.4)), v_rodC, v_a, V(false)});
            v_env.invoke(L"rrect"_k, {(v_cx - (v_sw * V(0.55))), (v_yb - (v_rodH * V(0.3))), (v_sw * V(1.1)), (v_rodH * V(1.3)), (v_rodH * V(0.5)), v_rodC, v_a, V(false)});
            v_env.invoke(L"rrect"_k, {(v_cx - (v_sw * V(0.62))), (v_yb - (v_rodH * V(0.45))), (v_sw * V(0.08)), (v_rodH * V(1.6)), (v_rodH * V(0.3)), v_goldC, v_a, V(false)});
            v_env.invoke(L"rrect"_k, {(v_cx + (v_sw * V(0.54))), (v_yb - (v_rodH * V(0.45))), (v_sw * V(0.08)), (v_rodH * V(1.6)), (v_rodH * V(0.3)), v_goldC, v_a, V(false)});
            return (v_bb ? v_box({(v_cx - (v_sw / V(2))), v_y0, (v_cx + (v_sw / V(2))), (v_y0 + v_sh)}) : V(nullptr));
        })}
    })});
    bindFormula(v_shojiPanel, [=](Arguments args321) mutable -> V {
        V v_env = args321[0];
        V v_x = args321[1];
        V v_y = args321[2];
        V v_w = args321[3];
        V v_h = args321[4];
        V v_paperC = args321[5];
        V v_woodC = args321[6];
        V v_a = args321[7];
        V v_cols = args321[8];
        V v_rows = args321[9];
        V v_glow = args321[10];
        V item322 = v_env;
        V v_ctx = item322[L"ctx"_k];
        V v_fw = maximum({V(4), (v_w * V(0.045))});
        V v_bw = maximum({V(2), (v_w * V(0.012))});
        if(v_paperC){
            v_env.invoke(L"rect"_k, {v_x, v_y, v_w, v_h, v_paperC, v_a, V(false)});
            if(([&](V t)->V{return bool(t) ? V(v_glow < V(1)) : t;})(V((v_glow).present()))){
                v_env.invoke(L"rect"_k, {v_x, v_y, v_w, v_h, v_env[L"sc"_k][L"bg"_k], ((v_a * (V(1) - v_glow)) * V(0.6)), V(false)});
            }
        }
        v_env.invoke(L"rect"_k, {v_x, v_y, v_w, v_fw, v_woodC, v_a, V(false)});
        v_env.invoke(L"rect"_k, {v_x, ((v_y + v_h) - (v_fw * V(1.6))), v_w, (v_fw * V(1.6)), v_woodC, v_a, V(false)});
        v_env.invoke(L"rect"_k, {v_x, v_y, v_fw, v_h, v_woodC, v_a, V(false)});
        v_env.invoke(L"rect"_k, {((v_x + v_w) - v_fw), v_y, v_fw, v_h, v_woodC, v_a, V(false)});
        if(([&](V t)->V{return bool(t) ? t : V(v_a <= V(0.01));})(V(v_env[L"pass"_k] != L"main"_v))){
            return V{};
        }
        v_ctx.invoke(L"save"_k);
        (v_ctx.at(L"globalAlpha"_k) = v_a);
        (v_ctx.at(L"fillStyle"_k) = v_woodC);
        for(V v_c = V(1); V(v_c < v_cols); (v_c++)){
            verifyBudget();
            v_ctx.invoke(L"fillRect"_k, {(((v_x + v_fw) + (((v_w - (v_fw * V(2))) * v_c) / v_cols)) - (v_bw / V(2))), v_y, v_bw, v_h});
        }
        for(V v_r = V(1); V(v_r < v_rows); (v_r++)){
            verifyBudget();
            v_ctx.invoke(L"fillRect"_k, {v_x, (((v_y + v_fw) + (((v_h - (v_fw * V(2.6))) * v_r) / v_rows)) - (v_bw / V(2))), v_w, v_bw});
        }
        v_ctx.invoke(L"restore"_k);
        return {};
    });
    v_reg({L"shoji"_v, record({
        {L"name"_k, L"障子"_v},
        {L"tags"_k, list({L"calm"_v, L"emotional"_v, L"graphic"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"center"_v},
        {L"busy"_k, V(true)},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args323) mutable -> V {
            V v_n = args323[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"blur"_k, V(1.6)}, {L"cut"_k, V(1.2)}, {L"wipe"_k, V(0.6)}, {L"slice"_k, V(0.4)}})},
        {L"plan"_k, formula([=](Arguments args324) mutable -> V {
            V v_rng = args324[0];
            V v_cut = args324[1];
            V v_st = args324[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"shadow"_v, L"open"_v, L"shadow"_v})})}, {L"rows"_k, v_rng.invoke(L"int"_k, {V(4), V(6)})}, {L"cols"_k, v_rng.invoke(L"int"_k, {V(2), V(3)})}});
        })},
        {L"render"_k, formula([=](Arguments args325) mutable -> V {
            V v_env = args325[0];
            V item326 = v_env;
            V v_W = item326[L"W"_k];
            V v_H = item326[L"H"_k];
            V v_sc = item326[L"sc"_k];
            V v_ctx = item326[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_C = v_card({v_sc});
            V v_paperC = (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.5)) ? root[L"mix"_k]({v_C[L"fill"_k], v_sc[L"accent"_k], V(0.08)}) : root[L"mix"_k]({v_C[L"fill"_k], v_sc[L"dim"_k], V(0.2)}));
            V v_woodC = root[L"mix"_k]({v_darkest({v_sc}), v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"sub"_k]})}), V(0.35)});
            V v_nP = (v_port ? V(2) : V(4));
            V v_pw = (v_W / v_nP);
            V v_ph = v_H;
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_glow = (V(0.92) + (V(0.08) * root[L"noise1"_k]({(v_env[L"ltb"_k] * V(0.8)), v_env[L"cut"_k][L"seed"_k]})));
            V v_bb = V(nullptr);
            if(V(v_p[L"variant"_k] == L"shadow"_v)){
                V v_a = (v_tin({v_env, V(0), V(0.3), v_E[L"outCubic"_k]}) * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.5)) / V(0.5))})));
                if(V(v_a <= V(0.01))){
                    return V(nullptr);
                }
                v_env.invoke(L"rect"_k, {V(0), V(0), v_W, v_H, v_paperC, (v_a * v_glow), V(false)});
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    V v_g = v_ctx.invoke(L"createRadialGradient"_k, {(v_W / V(2)), (v_H / V(2)), V(0), (v_W / V(2)), (v_H / V(2)), (V(std::hypot((v_W).number(), (v_H).number())) * V(0.6))});
                    v_g.invoke(L"addColorStop"_k, {V(0), root[L"rgba"_k]({v_lightest({v_sc}), V(0.25)})});
                    v_g.invoke(L"addColorStop"_k, {V(1), root[L"rgba"_k]({v_darkest({v_sc}), V(0.25)})});
                    v_ctx.invoke(L"save"_k);
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    (v_ctx.at(L"fillStyle"_k) = v_g);
                    v_ctx.invoke(L"fillRect"_k, {V(0), V(0), v_W, v_H});
                    v_ctx.invoke(L"restore"_k);
                }
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_W * V(0.8)), (v_H * V(0.5)), record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.04)}}), (v_port ? V(4) : V(2))});
                V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.26))});
                V v_near = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.9))})});
                V v_shade = root[L"mix"_k]({v_paperC, v_darkest({v_sc}), V(0.86)});
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + (((V(1) - v_near) * v_W) * V(0.03)))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.04)}, {L"color"_k, v_shade}, {L"blur"_k, (v_env[L"allowFilter"_k] ? root[L"lerp"_k]({(v_size * V(0.08)), (v_size * V(0.012)), v_near}) : V(0))}, {L"sx"_k, root[L"lerp"_k]({V(1.06), V(1), v_near})}, {L"sy"_k, root[L"lerp"_k]({V(1.06), V(1), v_near})}})}));
                for(V v_i = V(0); V(v_i < v_nP); (v_i++)){
                    verifyBudget();
                    v_shojiPanel({v_env, (v_i * v_pw), V(0), v_pw, v_ph, V(nullptr), v_woodC, v_a, v_p[L"cols"_k], v_p[L"rows"_k]});
                }
                return v_bb;
            }
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_W * (v_port ? V(0.6) : V(0.5))), (v_H * V(0.46)), record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.04)}}), (v_port ? V(4) : V(3))});
            V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.24))});
            V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"lead"_k, V(1.15)}, {L"track"_k, V(0.04)}})});
            (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.15)}, {L"track"_k, V(0.04)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, v_miAt({v_env, V(0.12)})}})}));
            V v_gapW = minimum({(v_W * (v_port ? V(0.76) : V(0.9))), (v_mm[L"w"_k] + (v_size * V(1.4)))});
            V v_op = (v_E[L"inOutCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.05)) / V(0.55))})}) * (V(1) - v_E[L"inOutCubic"_k]({v_env[L"pOut"_k]})));
            V v_half = (v_nP / V(2));
            for(V v_i = V(0); V(v_i < v_nP); (v_i++)){
                verifyBudget();
                V v_left = V(v_i < v_half);
                V v_dx = (((v_left ? (-V(1)) : V(1)) * (v_gapW / V(2))) * v_op);
                v_shojiPanel({v_env, ((v_i * v_pw) + v_dx), V(0), v_pw, v_ph, v_paperC, v_woodC, V(1), v_p[L"cols"_k], v_p[L"rows"_k], v_glow});
            }
            return v_bb;
        })}
    })});
    v_reg({L"clapper"_v, record({
        {L"name"_k, L"カチンコ"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"labels"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args327) mutable -> V {
            V v_n = args327[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.8)}, {L"pop"_k, V(1.2)}, {L"blur"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args328) mutable -> V {
            V v_rng = args328[0];
            V v_cut = args328[1];
            V v_st = args328[2];
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.5)}) ? L"klee"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})}))}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(6)), V(6)})}, {L"roll"_k, (L"A"_v + v_rng.invoke(L"int"_k, {V(1), V(9)}))}, {L"take"_k, v_rng.invoke(L"int"_k, {V(1), V(12)})}});
        })},
        {L"render"_k, formula([=](Arguments args329) mutable -> V {
            V v_env = args329[0];
            V item330 = v_env;
            V v_W = item330[L"W"_k];
            V v_H = item330[L"H"_k];
            V v_sc = item330[L"sc"_k];
            V v_ctx = item330[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_bw = (v_port ? (v_W * V(0.88)) : minimum({(v_W * V(0.56)), ((v_H * V(0.74)) * V(1.3))}));
            V v_bh = (v_bw * V(0.62));
            V v_slate = v_plateCol({v_sc, list({v_darkest({v_sc}), v_sc[L"ink"_k], v_sc[L"fg"_k]}), v_sc[L"bg"_k], V(1.4)});
            V v_chalk = v_onCol({v_sc, v_slate});
            V v_e = v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.4))})});
            V v_eo = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_a = (root[L"clamp"_k]({(v_e * V(2))}) * (V(1) - v_eo));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_cx = (v_W / V(2));
            V v_cy = ((((v_H / V(2)) + (v_bh * V(0.1))) + (((V(1) - v_e) * v_H) * V(0.5))) + ((v_eo * v_H) * V(0.2)));
            V v_tcl = V(0.42);
            V v_openA = (V(v_env[L"lt"_k] < v_tcl) ? (((-V(28)) * v_E[L"outCubic"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.25))})})) * (V(1) - v_E[L"inQuad"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.28)) / (v_tcl - V(0.28)))})}))) : V(0));
            V v_shake = (([&](V t)->V{return bool(t) ? V(v_env[L"lt"_k] < (v_tcl + V(0.15))) : t;})(V(v_env[L"lt"_k] > v_tcl)) ? (((root[L"rs"_k]({v_env[L"step"_k], V(7)}) * v_u) * V(0.006)) * (V(1) - ((v_env[L"lt"_k] - v_tcl) / V(0.15)))) : V(0));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_cx + v_shake), (v_cy + (v_shake * V(0.6)))});
            v_ctx.invoke(L"rotate"_k, {(v_p[L"tilt"_k] * root[L"DEG"_k])});
            V v_x0 = ((-v_bw) / V(2));
            V v_y0 = ((-v_bh) / V(2));
            v_shadowR({v_env, v_x0, (v_y0 - (v_bh * V(0.3))), v_bw, (v_bh * V(1.3)), (v_bh * V(0.03)), v_a, (v_u * V(0.016))});
            v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_bw, v_bh, (v_bh * V(0.03)), v_slate, v_a, V(false), (V(root[L"contrast"_k]({v_slate, v_sc[L"bg"_k]}) < V(1.5)) ? v_sc[L"fg"_k] : V(nullptr)), V(2)});
            V v_sh = (v_bh * V(0.14));
            V v_stickC1 = v_slate;
            V v_stickC2 = v_chalk;
            V v_drawStick = formula([=](Arguments args331) mutable -> V {
                V v_yy = args331[0];
                if(V(v_env[L"pass"_k] != L"main"_v)){
                    return V{};
                }
                v_stripes({v_env, v_x0, v_yy, v_bw, v_sh, v_stickC1, v_stickC2, (v_bw * V(0.055)), (-V(35)), v_a});
                v_ctx.invoke(L"save"_k);
                (v_ctx.at(L"globalAlpha"_k) = v_a);
                (v_ctx.at(L"strokeStyle"_k) = v_chalk);
                (v_ctx.at(L"lineWidth"_k) = V(1.5));
                v_ctx.invoke(L"strokeRect"_k, {v_x0, v_yy, v_bw, v_sh});
                v_ctx.invoke(L"restore"_k);
                return {};
            });
            v_drawStick({((v_y0 - v_sh) - (v_bh * V(0.01)))});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_x0, ((v_y0 - v_sh) - (v_bh * V(0.01)))});
            v_ctx.invoke(L"rotate"_k, {(v_openA * root[L"DEG"_k])});
            v_ctx.invoke(L"translate"_k, {(-v_x0), (-((v_y0 - v_sh) - (v_bh * V(0.01))))});
            v_drawStick({((v_y0 - (v_sh * V(2))) - (v_bh * V(0.02)))});
            v_ctx.invoke(L"restore"_k);
            v_env.invoke(L"circle"_k, {(v_x0 + (v_sh * V(0.5))), (v_y0 - (v_sh * V(1.05))), (v_sh * V(0.22)), v_chalk, V(nullptr), V(0), v_a, V(false)});
            V v_lw = maximum({V(1.5), (v_u * V(0.0022))});
            V v_r1 = (v_y0 + (v_bh * V(0.5)));
            V v_r2 = (v_y0 + (v_bh * V(0.76)));
            v_env.invoke(L"line"_k, {list({list({v_x0, v_r1}), list({(v_x0 + v_bw), v_r1})}), v_chalk, v_lw, (v_a * V(0.8)), V(false)});
            v_env.invoke(L"line"_k, {list({list({v_x0, v_r2}), list({(v_x0 + v_bw), v_r2})}), v_chalk, v_lw, (v_a * V(0.8)), V(false)});
            list({(V(1) / V(3)), (V(2) / V(3))}).invoke(L"forEach"_k, {formula([&](Arguments args332) mutable -> V {
                V v_f = args332[0];
                return v_env.invoke(L"line"_k, {list({list({(v_x0 + (v_bw * v_f)), v_r1}), list({(v_x0 + (v_bw * v_f)), (v_y0 + v_bh)})}), v_chalk, v_lw, (v_a * V(0.8)), V(false)});
            })});
            V v_lab = formula([=](Arguments args333) mutable -> V {
                V v_t = args333[0];
                V v_x = args333[1];
                V v_y = args333[2];
                return v_env.invoke(L"draw"_k, {record({{L"text"_k, v_t}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.72))}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_chalk}, {L"alpha"_k, (v_a * V(0.75))}, {L"ghost"_k, V(false)}})});
            });
            V v_val = formula([=](Arguments args334) mutable -> V {
                V v_t = args334[0];
                V v_x = args334[1];
                V v_y = args334[2];
                V v_s2 = args334[3];
                return v_env.invoke(L"draw"_k, {record({{L"text"_k, v_t}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_s2}, {L"align"_k, L"left"_v}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"color"_k, v_chalk}, {L"alpha"_k, (v_a * root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.2)) * V(4))}))}, {L"ghost"_k, V(false)}})});
            });
            V v_pad = (v_bw * V(0.025));
            v_lab({L"PROD."_v, (v_x0 + v_pad), ((v_y0 + v_pad) + (v_ls * V(0.4)))});
            V v_rowH = (v_r2 - v_r1);
            list({list({L"SCENE"_v, v_lineNo({v_env})}), list({L"TAKE"_v, string(v_p[L"take"_k])}), list({L"ROLL"_v, v_p[L"roll"_k]})}).invoke(L"forEach"_k, {formula([&](Arguments args335) mutable -> V {
                V item336 = args335[0];
                V v_k2 = item336[0u];
                V v_v = item336[1u];
                V v_i = args335[1];
                v_lab({v_k2, ((v_x0 + ((v_bw * v_i) / V(3))) + v_pad), (v_r1 + (v_ls * V(0.6)))});
                v_val({v_v, ((v_x0 + ((v_bw * v_i) / V(3))) + v_pad), (v_r1 + (v_rowH * V(0.62))), (v_rowH * V(0.46))});
                return {};
            })});
            list({list({L"DATE"_v, root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})}), list({L"DIR."_v, L"JIZURA"_v}), list({L"CAM."_v, L"A"_v})}).invoke(L"forEach"_k, {formula([&](Arguments args337) mutable -> V {
                V item338 = args337[0];
                V v_k2 = item338[0u];
                V v_v = item338[1u];
                V v_i = args337[1];
                v_lab({v_k2, ((v_x0 + ((v_bw * v_i) / V(3))) + v_pad), (v_r2 + (v_ls * V(0.6)))});
                v_val({v_v, (((v_x0 + ((v_bw * v_i) / V(3))) + v_pad) + (v_ls * V(3.2))), (v_r2 + (((v_y0 + v_bh) - v_r2) * V(0.55))), minimum({(((v_y0 + v_bh) - v_r2) * V(0.42)), (v_ls * V(1.3))})});
                return {};
            })});
            V v_fb = v_fitBlock({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k), v_p[L"font"_k], (v_bw - (v_pad * V(2))), ((v_r1 - v_y0) - (v_ls * V(1.6))), record({{L"lead"_k, V(1.08)}}), V(2)});
            V v_size = minimum({v_fb[L"size"_k], (v_bh * V(0.3))});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_x0 + (v_pad * V(1.4)))}, {L"y"_k, ((v_y0 + (v_ls * V(1.2))) + (((v_r1 - v_y0) - (v_ls * V(1.2))) / V(2)))}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.08)}, {L"color"_k, v_chalk}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.25)})}})});
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({(v_cx - (v_bw / V(2))), (v_cy - (v_bh / V(2))), (v_cx + (v_bw / V(2))), (v_cy + (v_bh / V(2)))}) : V(nullptr));
        })}
    })});
    V v_WARN = list({list({L"WARNING"_v, L"警告"_v}), list({L"CAUTION"_v, L"注意"_v}), list({L"DANGER"_v, L"危険"_v}), list({L"NOTICE"_v, L"お知らせ"_v})});
    bindFormula(v_warnTri, [=](Arguments args339) mutable -> V {
        V v_env = args339[0];
        V v_cx = args339[1];
        V v_cy = args339[2];
        V v_s = args339[3];
        V v_fill = args339[4];
        V v_mark = args339[5];
        V v_a = args339[6];
        V v_flash = args339[7];
        V v_pts = list({list({v_cx, (v_cy - (v_s * V(0.52)))}), list({(v_cx + (v_s * V(0.58))), (v_cy + (v_s * V(0.46)))}), list({(v_cx - (v_s * V(0.58))), (v_cy + (v_s * V(0.46)))})});
        v_env.invoke(L"poly"_k, {v_pts, v_fill, v_a, V(false)});
        v_env.invoke(L"line"_k, {v_closeLoop({v_pts}), v_fill, maximum({V(2), (v_s * V(0.1))}), v_a, V(false)});
        V v_ma = (v_a * v_flash);
        v_env.invoke(L"rrect"_k, {(v_cx - (v_s * V(0.055))), (v_cy - (v_s * V(0.24))), (v_s * V(0.11)), (v_s * V(0.42)), (v_s * V(0.05)), v_mark, v_ma, V(false)});
        v_env.invoke(L"circle"_k, {v_cx, (v_cy + (v_s * V(0.3))), (v_s * V(0.065)), v_mark, V(nullptr), V(0), v_ma, V(false)});
        return {};
    });
    v_reg({L"warningLabel"_v, record({
        {L"name"_k, L"警告ラベル"_v},
        {L"tags"_k, list({L"graphic"_v, L"glitch"_v, L"pop"_v})},
        {L"w"_k, V(0.7)},
        {L"ae"_k, L"pill"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args340) mutable -> V {
            V v_n = args340[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.5)}, {L"flicker"_k, V(1.5)}, {L"pop"_k, V(1.3)}, {L"blur"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args341) mutable -> V {
            V v_rng = args341[0];
            V v_cut = args341[1];
            V v_st = args341[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"header"_v, L"stripe"_v, L"side"_v})})}, {L"word"_k, v_rng.invoke(L"int"_k, {V(0), V(3)})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(3)), V(3)})}});
        })},
        {L"render"_k, formula([=](Arguments args342) mutable -> V {
            V v_env = args342[0];
            V item343 = v_env;
            V v_W = item343[L"W"_k];
            V v_H = item343[L"H"_k];
            V v_sc = item343[L"sc"_k];
            V v_ctx = item343[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_C = v_card({v_sc});
            V v_lw0 = (v_port ? (v_W * V(0.9)) : minimum({(v_W * V(0.78)), (v_H * V(1.55))}));
            V v_lh0 = (v_lw0 * (v_port ? V(0.78) : V(0.5)));
            V v_q = v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.32))}), V(1.5)});
            V v_eo = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_a = (root[L"clamp"_k]({(v_q * V(3))}) * (V(1) - v_eo));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_warnC = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k]}), v_C[L"fill"_k], V(1.6)});
            V v_inkC = v_plateCol({v_sc, list({v_darkest({v_sc}), v_sc[L"ink"_k], v_sc[L"fg"_k]}), v_C[L"fill"_k], V(3)});
            V v_hazard = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_C[L"fill"_k]}), v_inkC, V(1.8)});
            V item344 = v_WARN[(v_p[L"word"_k] % v_WARN[L"length"_k])];
            V v_we = item344[0u];
            V v_wj = item344[1u];
            V v_flash = (V(v_env[L"lt"_k] < V(0.9)) ? ((V(std::floor(((v_env[L"lt"_k] / V(0.12))).number())) % V(2)) ? V(0.25) : V(1)) : V(1));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {((v_p[L"tilt"_k] + ((V(1) - v_q) * V(4))) * root[L"DEG"_k])});
            v_ctx.invoke(L"scale"_k, {(V(0.85) + (V(0.15) * v_q)), (V(0.85) + (V(0.15) * v_q))});
            V v_x0 = ((-v_lw0) / V(2));
            V v_y0 = ((-v_lh0) / V(2));
            v_shadowR({v_env, v_x0, v_y0, v_lw0, v_lh0, (v_lh0 * V(0.04)), v_a, (v_u * V(0.014))});
            v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_lw0, v_lh0, (v_lh0 * V(0.04)), v_C[L"fill"_k], v_a, V(false), v_inkC, maximum({V(3), (v_u * V(0.004))})});
            V v_ax0 = v_x0;
            V v_ay0 = v_y0;
            V v_aw = v_lw0;
            V v_ah = v_lh0;
            if(V(v_p[L"variant"_k] == L"header"_v)){
                V v_hh = (v_lh0 * V(0.26));
                V v_he = v_tin({v_env, V(0.06), V(0.35), v_E[L"outCubic"_k]});
                v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_lw0, v_hh, (v_lh0 * V(0.04)), v_warnC, v_a, V(false)});
                v_env.invoke(L"rect"_k, {v_x0, (v_y0 + (v_hh * V(0.5))), v_lw0, (v_hh * V(0.5)), v_warnC, v_a, V(false)});
                v_warnTri({v_env, (v_x0 + (v_hh * V(0.75))), (v_y0 + (v_hh * V(0.52))), (v_hh * V(0.72)), v_onCol({v_sc, v_warnC}), v_warnC, (v_a * v_he), v_flash});
                V v_ht = ((v_we + L"  "_v) + v_wj);
                V v_hs = minimum({(v_hh * V(0.46)), root[L"fitSize"_k]({v_ht, L"gothic_black"_v, (v_lw0 - (v_hh * V(1.8))), v_hh, record({{L"track"_k, V(0.12)}})})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ht}, {L"font"_k, L"gothic_black"_v}, {L"size"_k, v_hs}, {L"track"_k, V(0.12)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + (v_hh * V(1.45)))}, {L"y"_k, (v_y0 + (v_hh * V(0.52)))}, {L"color"_k, v_onCol({v_sc, v_warnC})}, {L"alpha"_k, (v_a * v_he)}, {L"ghost"_k, V(false)}})});
                (v_ay0 = (v_y0 + v_hh));
                (v_ah = (v_lh0 - v_hh));
            }else{
                if(V(v_p[L"variant"_k] == L"stripe"_v)){
                    V v_sb = (v_lh0 * V(0.11));
                    V v_off = ((v_env[L"ltb"_k] * v_sb) * V(1.2));
                    v_stripes({v_env, (v_x0 + V(2)), (v_y0 + V(2)), (v_lw0 - V(4)), v_sb, v_inkC, v_hazard, (v_sb * V(0.7)), V(45), v_a, v_off});
                    v_stripes({v_env, (v_x0 + V(2)), (((v_y0 + v_lh0) - v_sb) - V(2)), (v_lw0 - V(4)), v_sb, v_inkC, v_hazard, (v_sb * V(0.7)), V(45), v_a, (-v_off)});
                    v_warnTri({v_env, (v_x0 + (v_lw0 / V(2))), ((v_y0 + v_sb) + (v_lh0 * V(0.16))), (v_lh0 * V(0.2)), v_warnC, v_onCol({v_sc, v_warnC}), v_a, v_flash});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, ((v_wj + L"　"_v) + v_we)}, {L"font"_k, L"gothic_black"_v}, {L"size"_k, (v_lh0 * V(0.06))}, {L"track"_k, V(0.2)}, {L"x"_k, (v_x0 + (v_lw0 / V(2)))}, {L"y"_k, ((v_y0 + v_sb) + (v_lh0 * V(0.33)))}, {L"color"_k, v_inkC}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    (v_ay0 = ((v_y0 + v_sb) + (v_lh0 * V(0.38))));
                    (v_ah = ((v_lh0 - (v_sb * V(2))) - (v_lh0 * V(0.38))));
                }else{
                    V v_sw2 = (v_lw0 * (v_port ? V(0.3) : V(0.26)));
                    v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_sw2, v_lh0, (v_lh0 * V(0.04)), v_warnC, v_a, V(false)});
                    v_env.invoke(L"rect"_k, {(v_x0 + (v_sw2 * V(0.5))), v_y0, (v_sw2 * V(0.5)), v_lh0, v_warnC, v_a, V(false)});
                    v_warnTri({v_env, (v_x0 + (v_sw2 / V(2))), (v_y0 + (v_lh0 * V(0.42))), (v_sw2 * V(0.68)), v_onCol({v_sc, v_warnC}), v_warnC, v_a, v_flash});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_we}, {L"font"_k, L"gothic_black"_v}, {L"size"_k, (v_sw2 * V(0.14))}, {L"track"_k, V(0.1)}, {L"x"_k, (v_x0 + (v_sw2 / V(2)))}, {L"y"_k, (v_y0 + (v_lh0 * V(0.78)))}, {L"color"_k, v_onCol({v_sc, v_warnC})}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    (v_ax0 = (v_x0 + v_sw2));
                    (v_aw = (v_lw0 - v_sw2));
                }
            }
            V v_fb = v_fitBlock({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k), v_p[L"font"_k], (v_aw * V(0.86)), (v_ah * V(0.66)), record({{L"lead"_k, V(1.08)}, {L"track"_k, V(0.02)}}), (v_port ? V(3) : V(2))});
            V v_size = minimum({v_fb[L"size"_k], (v_u * V(0.2))});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_ax0 + (v_aw / V(2)))}, {L"y"_k, ((v_ay0 + (v_ah / V(2))) - (V(v_p[L"variant"_k] == L"stripe"_v) ? V(0) : (v_ah * V(0.04))))}, {L"lead"_k, V(1.08)}, {L"track"_k, V(0.02)}, {L"color"_k, v_inkC}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.12)})}})});
            if(V(v_p[L"variant"_k] != L"stripe"_v)){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (((L"No."_v + v_lineNo({v_env})) + L"  —  "_v) + root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]}))}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, (v_ls * V(0.8))}, {L"track"_k, V(0.2)}, {L"align"_k, L"right"_v}, {L"x"_k, ((v_ax0 + v_aw) - v_ls)}, {L"y"_k, ((v_ay0 + v_ah) - (v_ls * V(0.9)))}, {L"color"_k, v_inkC}, {L"alpha"_k, ((v_a * V(0.6)) * v_out)}, {L"ghost"_k, V(false)}})});
            }
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({((v_W / V(2)) - (v_lw0 / V(2))), ((v_H / V(2)) - (v_lh0 / V(2))), ((v_W / V(2)) + (v_lw0 / V(2))), ((v_H / V(2)) + (v_lh0 / V(2)))}) : V(nullptr));
        })}
    })});
    V v_yen = formula([=](Arguments args345) mutable -> V {
        V v_v = args345[0];
        return (L"¥"_v + string(v_v).invoke(L"replace"_k, {regex(L"\\B(?=(\\d{3})+(?!\\d))", L"g"), L","_v}));
    });
    v_reg({L"priceTag"_v, record({
        {L"name"_k, L"値札"_v},
        {L"tags"_k, list({L"pop"_v, L"graphic"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"pill"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args346) mutable -> V {
            V v_n = args346[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"pop"_k, V(1.5)}, {L"cut"_k, V(1.3)}, {L"drop"_k, V(1.2)}, {L"slice"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args347) mutable -> V {
            V v_rng = args347[0];
            V v_cut = args347[1];
            V v_st = args347[2];
            V v_price = v_rng.invoke(L"pick"_k, {list({V(980), V(1280), V(1980), V(2480), V(3300), V(4980), V(580), V(12800)})});
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"hang"_v, L"hang"_v, L"shelf"_v})})}, {L"price"_k, v_price}, {L"was"_k, (round(((v_price * v_rng.invoke(L"range"_k, {V(1.25), V(1.6)})) / V(10))) * V(10))}, {L"col"_k, v_rng.invoke(L"pick"_k, {list({L"card"_v, L"accent"_v})})}, {L"swing"_k, ([&]()->V{V before204629=v_rng.invoke(L"range"_k, {V(10), V(18)});return before204629 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}});
        })},
        {L"render"_k, formula([=](Arguments args348) mutable -> V {
            V v_env = args348[0];
            V item349 = v_env;
            V v_W = item349[L"W"_k];
            V v_H = item349[L"H"_k];
            V v_sc = item349[L"sc"_k];
            V v_ctx = item349[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_C = v_card({v_sc});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_e = root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.45))});
            V v_eo = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_a = (root[L"clamp"_k]({(v_e * V(3))}) * (V(1) - v_eo));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_tagC = (V(v_p[L"col"_k] == L"accent"_v) ? v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})}) : v_C[L"fill"_k]);
            V v_tc = v_onCol({v_sc, v_tagC});
            V v_red = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_tc}), v_tagC, V(1.8)});
            if(V(v_p[L"variant"_k] == L"shelf"_v)){
                V v_bw = (v_port ? (v_W * V(0.9)) : minimum({(v_W * V(0.8)), (v_H * V(1.8))}));
                V v_bh = (v_bw * (v_port ? V(0.5) : V(0.34)));
                V v_x0 = ((v_W / V(2)) - (v_bw / V(2)));
                V v_y0 = ((((v_H / V(2)) - (v_bh / V(2))) + (((V(1) - v_E[L"outBack"_k]({v_e, V(1.3)})) * v_H) * V(0.3))) + ((v_eo * v_H) * V(0.1)));
                v_shadowR({v_env, v_x0, v_y0, v_bw, v_bh, (v_bh * V(0.03)), v_a, (v_u * V(0.012))});
                v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_bw, v_bh, (v_bh * V(0.03)), v_tagC, v_a, V(false), (V(root[L"contrast"_k]({v_tagC, v_sc[L"bg"_k]}) < V(1.4)) ? root[L"mix"_k]({v_sc[L"fg"_k], v_tagC, V(0.4)}) : V(nullptr)), V(1.5)});
                V v_hdr = (v_bh * V(0.2));
                v_env.invoke(L"rect"_k, {v_x0, v_y0, v_bw, v_hdr, v_red, v_a, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"お買い得  ·  No."_v + v_lineNo({v_env}))}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_hdr * V(0.5))}, {L"track"_k, V(0.2)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + (v_bw * V(0.03)))}, {L"y"_k, (v_y0 + (v_hdr / V(2)))}, {L"color"_k, v_onCol({v_sc, v_red})}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_nameW = (v_bw * (v_port ? V(0.9) : V(0.62)));
                V v_nTop = (v_y0 + v_hdr);
                V v_nBot = (v_y0 + (v_bh * (v_port ? V(0.62) : V(0.8))));
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_nameW * V(0.92)), ((v_nBot - v_nTop) * V(0.86)), record({{L"lead"_k, V(1.05)}}), V(2)});
                V v_size = minimum({v_fb[L"size"_k], (v_bh * V(0.3))});
                V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_x0 + (v_bw * V(0.04)))}, {L"y"_k, ((v_nTop + v_nBot) / V(2))}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.05)}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.2)})}})});
                V v_pa = (v_tin({v_env, V(0.3), V(0.35), v_E[L"outBack"_k]}) * v_out);
                V v_px = (v_x0 + (v_bw * V(0.96)));
                V v_py = (v_port ? (v_y0 + (v_bh * V(0.76))) : ((v_y0 + v_hdr) + ((v_bh - v_hdr) * V(0.44))));
                V v_ps = minimum({((v_bh - v_hdr) * (v_port ? V(0.26) : V(0.3))), (v_size * V(0.8))});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_yen({v_p[L"price"_k]})}, {L"font"_k, L"gothic_black"_v}, {L"size"_k, (v_ps * root[L"clamp"_k]({v_pa}))}, {L"align"_k, L"right"_v}, {L"x"_k, v_px}, {L"y"_k, v_py}, {L"color"_k, v_red}, {L"alpha"_k, root[L"clamp"_k]({v_pa})}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"税込"_v}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_ls * V(0.9))}, {L"align"_k, L"right"_v}, {L"x"_k, v_px}, {L"y"_k, (v_py + (v_ps * V(0.62)))}, {L"color"_k, v_tc}, {L"alpha"_k, (root[L"clamp"_k]({v_pa}) * V(0.8))}, {L"ghost"_k, V(false)}})});
                V v_bx = (v_x0 + (v_bw * V(0.04)));
                V v_byy = (v_y0 + (v_bh * V(0.88)));
                for(V v_i = V(0), v_x = v_bx; ([&](V t)->V{return bool(t) ? V(v_x < (v_bx + (v_bw * V(0.22)))) : t;})(V(v_i < V(36))); (v_i++)){
                    verifyBudget();
                    V v_w2 = (v_bw * (V(0.002) + (V(0.004) * root[L"r"_k]({v_p[L"price"_k], v_i, V(3)}))));
                    v_env.invoke(L"rect"_k, {v_x, (v_byy - (v_bh * V(0.06))), v_w2, (v_bh * V(0.09)), v_tc, (v_a * V(0.8)), V(false)});
                    (v_x += (v_w2 + (v_bw * (V(0.002) + (V(0.003) * root[L"r"_k]({v_p[L"price"_k], v_i, V(4)}))))));
                }
                return (v_bb ? v_box({v_x0, v_y0, (v_x0 + v_bw), (v_y0 + v_bh)}) : V(nullptr));
            }
            V v_tw = (v_port ? (v_W * V(0.62)) : minimum({(v_W * V(0.34)), (v_H * V(0.46))}));
            V v_th = (v_tw * V(1.45));
            V v_hx = ((v_W / V(2)) + (v_port ? V(0) : (v_W * V(0.04))));
            V v_hy = (v_H * V(0.08));
            V v_cord = (v_H * (v_port ? V(0.12) : V(0.1)));
            V v_t = maximum({V(0), v_env[L"lt"_k]});
            V v_swing = (((((v_p[L"swing"_k] * V(std::exp((((-v_t) * V(2.2))).number()))) * V(std::cos(((v_t * V(5.2))).number()))) * (V(1) - v_eo)) + (V(std::sin(((v_env[L"ltb"_k] * V(1.1))).number())) * V(1.2))) + ((v_eo * v_p[L"swing"_k]) * V(1.5)));
            V v_drop = (((V(1) - v_E[L"outBack"_k]({v_e, V(1.4)})) * (-v_H)) * V(0.4));
            v_env.invoke(L"circle"_k, {v_hx, v_hy, (v_u * V(0.008)), v_sc[L"sub"_k], V(nullptr), V(0), v_a, V(false)});
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_hx, (v_hy + v_drop)});
            v_ctx.invoke(L"rotate"_k, {(v_swing * root[L"DEG"_k])});
            v_env.invoke(L"line"_k, {list({list({V(0), V(0)}), list({((-v_tw) * V(0.1)), v_cord}), list({V(0), (v_cord + (v_tw * V(0.12)))}), list({(v_tw * V(0.1)), v_cord}), list({V(0), V(0)})}), v_sc[L"sub"_k], maximum({V(1.5), (v_u * V(0.002))}), v_a, V(false)});
            V v_top = (v_cord + (v_tw * V(0.05)));
            V v_ch = (v_tw * V(0.22));
            V v_pts = list({list({(((-v_tw) / V(2)) + v_ch), v_top}), list({((v_tw / V(2)) - v_ch), v_top}), list({(v_tw / V(2)), (v_top + v_ch)}), list({(v_tw / V(2)), (v_top + v_th)}), list({((-v_tw) / V(2)), (v_top + v_th)}), list({((-v_tw) / V(2)), (v_top + v_ch)})});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_u * V(0.008)), (v_u * V(0.012))});
                v_env.invoke(L"poly"_k, {v_pts, root[L"rgba"_k]({v_darkest({v_sc}), (V(root[L"lum"_k]({v_sc[L"bg"_k]}) > V(0.5)) ? V(0.22) : V(0.5))}), v_a, V(false)});
                v_ctx.invoke(L"restore"_k);
            }
            v_env.invoke(L"poly"_k, {v_pts, v_tagC, v_a, V(false)});
            if(V(root[L"contrast"_k]({v_tagC, v_sc[L"bg"_k]}) < V(1.4))){
                v_env.invoke(L"line"_k, {v_closeLoop({v_pts}), root[L"mix"_k]({v_sc[L"fg"_k], v_tagC, V(0.4)}), V(1.5), v_a, V(false)});
            }
            v_env.invoke(L"circle"_k, {V(0), (v_top + (v_tw * V(0.13))), (v_tw * V(0.045)), v_sc[L"bg"_k], root[L"mix"_k]({v_tagC, v_tc, V(0.3)}), maximum({V(1.5), (v_tw * V(0.012))}), v_a, V(false)});
            V v_m = (v_tw * V(0.1));
            V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_tw - (v_m * V(2))), (v_th * V(0.4)), record({{L"lead"_k, V(1.08)}}), V(3)});
            V v_size = minimum({v_fb[L"size"_k], (v_tw * V(0.3))});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, (v_top + (v_th * V(0.36)))}, {L"lead"_k, V(1.08)}, {L"color"_k, v_tc}, {L"noHold"_k, V(true)}, {L"plain"_k, V(true)}, {L"mi"_k, v_miAt({v_env, V(0.2)})}})});
            v_env.invoke(L"line"_k, {list({list({(((-v_tw) / V(2)) + v_m), (v_top + (v_th * V(0.62)))}), list({((v_tw / V(2)) - v_m), (v_top + (v_th * V(0.62)))})}), v_tc, maximum({V(1), (v_u * V(0.0015))}), (v_a * V(0.5)), V(false)});
            V v_pa = (v_tin({v_env, V(0.35), V(0.35), v_E[L"outBack"_k]}) * v_out);
            V v_was = v_yen({v_p[L"was"_k]});
            V v_now = v_yen({v_p[L"price"_k]});
            V v_ws = (v_tw * V(0.1));
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_was}, {L"font"_k, v_monoF({v_env})}, {L"size"_k, v_ws}, {L"x"_k, V(0)}, {L"y"_k, (v_top + (v_th * V(0.71)))}, {L"color"_k, v_tc}, {L"alpha"_k, (root[L"clamp"_k]({v_pa}) * V(0.6))}, {L"ghost"_k, V(false)}})});
            V v_wm = v_meas({v_was, v_monoF({v_env}), v_ws})[L"w"_k];
            v_env.invoke(L"line"_k, {list({list({(((-v_wm) / V(2)) - (v_ws * V(0.2))), (v_top + (v_th * V(0.71)))}), list({((((-v_wm) / V(2)) - (v_ws * V(0.2))) + ((v_wm + (v_ws * V(0.4))) * root[L"clamp"_k]({v_pa}))), (v_top + (v_th * V(0.71)))})}), v_red, maximum({V(2), (v_ws * V(0.12))}), V(1), V(false)});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, v_now}, {L"font"_k, L"gothic_black"_v}, {L"size"_k, ((v_tw * V(0.17)) * root[L"clamp"_k]({v_pa}))}, {L"x"_k, V(0)}, {L"y"_k, (v_top + (v_th * V(0.86)))}, {L"color"_k, v_red}, {L"alpha"_k, root[L"clamp"_k]({v_pa})}, {L"ghost"_k, V(false)}})});
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({(v_hx - (v_tw / V(2))), (v_hy + v_cord), (v_hx + (v_tw / V(2))), ((v_hy + v_cord) + v_th)}) : V(nullptr));
        })}
    })});
    v_reg({L"nameTag"_v, record({
        {L"name"_k, L"名札"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"pill"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args350) mutable -> V {
            V v_n = args350[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.4)}, {L"type"_k, V(1.3)}, {L"pop"_k, V(1.2)}, {L"slice"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args351) mutable -> V {
            V v_rng = args351[0];
            V v_cut = args351[1];
            V v_st = args351[2];
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.6)}) ? L"klee"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})}))}, {L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"hello"_v, L"hello"_v, L"school"_v})})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(6)), V(6)})}, {L"grade"_k, v_rng.invoke(L"int"_k, {V(1), V(6)})}, {L"cls"_k, v_rng.invoke(L"int"_k, {V(1), V(4)})}});
        })},
        {L"render"_k, formula([=](Arguments args352) mutable -> V {
            V v_env = args352[0];
            V item353 = v_env;
            V v_W = item353[L"W"_k];
            V v_H = item353[L"H"_k];
            V v_sc = item353[L"sc"_k];
            V v_ctx = item353[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_C = v_card({v_sc});
            V v_t0 = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k);
            V v_e = root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.5))});
            V v_eo = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_a = (root[L"clamp"_k]({(v_e * V(3))}) * (V(1) - root[L"clamp"_k]({((v_env[L"pOut"_k] - V(0.5)) / V(0.5))})));
            if(V(v_a <= V(0.01))){
                return V(nullptr);
            }
            V v_bandC = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k]}), v_C[L"fill"_k], V(1.6)});
            V v_bw = (v_port ? (v_W * V(0.86)) : minimum({(v_W * V(0.62)), (v_H * V(1.2))}));
            V v_bh = (v_bw * (V(v_p[L"variant"_k] == L"hello"_v) ? V(0.66) : V(0.56)));
            V v_q = v_E[L"outBack"_k]({v_e, V(1.6)});
            V v_rot = (((v_p[L"tilt"_k] * v_q) + ((V(1) - v_q) * (-V(25)))) + (v_eo * V(18)));
            V v_cx = ((v_W / V(2)) + ((v_eo * v_W) * V(0.1)));
            V v_cy = (((v_H / V(2)) + (((V(1) - v_q) * (-v_H)) * V(0.35))) + ((v_eo * v_H) * V(0.5)));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {v_cx, v_cy});
            v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
            V v_x0 = ((-v_bw) / V(2));
            V v_y0 = ((-v_bh) / V(2));
            V v_r = (v_bh * V(0.08));
            v_shadowR({v_env, v_x0, v_y0, v_bw, v_bh, v_r, v_a, (v_u * V(0.014))});
            V v_bb;
            if(V(v_p[L"variant"_k] == L"hello"_v)){
                v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_bw, v_bh, v_r, v_bandC, v_a, V(false)});
                V v_hh = (v_bh * V(0.3));
                v_env.invoke(L"rect"_k, {(v_x0 + (v_bw * V(0.035))), (v_y0 + v_hh), (v_bw * V(0.93)), (v_bh * V(0.58)), v_C[L"fill"_k], v_a, V(false)});
                V v_hc = v_onCol({v_sc, v_bandC});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"HELLO"_v}, {L"font"_k, L"gothic_black"_v}, {L"size"_k, (v_hh * V(0.52))}, {L"track"_k, V(0.08)}, {L"x"_k, V(0)}, {L"y"_k, (v_y0 + (v_hh * V(0.4)))}, {L"color"_k, v_hc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"my name is"_v}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_hh * V(0.2))}, {L"track"_k, V(0.15)}, {L"x"_k, V(0)}, {L"y"_k, (v_y0 + (v_hh * V(0.82)))}, {L"color"_k, v_hc}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_bw * V(0.84)), (v_bh * V(0.46)), record({{L"lead"_k, V(1.05)}}), V(2)});
                V v_size = minimum({v_fb[L"size"_k], (v_bh * V(0.36))});
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, ((v_y0 + v_hh) + (v_bh * V(0.29)))}, {L"lead"_k, V(1.05)}, {L"rot"_k, (-V(2))}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.3)})}})}));
            }else{
                v_env.invoke(L"rrect"_k, {v_x0, v_y0, v_bw, v_bh, v_r, v_C[L"fill"_k], v_a, V(false), v_bandC, maximum({V(4), (v_bw * V(0.014))})});
                V v_pinY = (v_y0 - (v_bh * V(0.06)));
                v_env.invoke(L"line"_k, {list({list({(v_x0 + (v_bw * V(0.2))), v_pinY}), list({(v_x0 + (v_bw * V(0.8))), v_pinY})}), v_sc[L"sub"_k], maximum({V(3), (v_u * V(0.004))}), v_a, V(false)});
                v_env.invoke(L"circle"_k, {(v_x0 + (v_bw * V(0.8))), v_pinY, (v_u * V(0.008)), v_sc[L"sub"_k], V(nullptr), V(0), v_a, V(false)});
                V v_fy = (v_y0 + (v_bh * V(0.2)));
                v_env.invoke(L"draw"_k, {record({{L"text"_k, (((v_p[L"grade"_k] + L" ねん　"_v) + v_p[L"cls"_k]) + L" くみ"_v)}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_bh * V(0.1))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + (v_bw * V(0.08)))}, {L"y"_k, v_fy}, {L"color"_k, v_C[L"text"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"line"_k, {list({list({(v_x0 + (v_bw * V(0.06))), (v_fy + (v_bh * V(0.09)))}), list({(v_x0 + (v_bw * V(0.94))), (v_fy + (v_bh * V(0.09)))})}), v_bandC, maximum({V(2), (v_u * V(0.003))}), v_a, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L"なまえ"_v}, {L"font"_k, v_bodyF({v_env})}, {L"size"_k, (v_bh * V(0.07))}, {L"align"_k, L"left"_v}, {L"x"_k, (v_x0 + (v_bw * V(0.08)))}, {L"y"_k, (v_fy + (v_bh * V(0.19)))}, {L"color"_k, v_bandC}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                v_env.invoke(L"circle"_k, {(v_x0 + (v_bw * V(0.88))), (v_y0 + (v_bh * V(0.2))), (v_bh * V(0.08)), v_bandC, V(nullptr), V(0), v_a, V(false)});
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], (v_bw * V(0.84)), (v_bh * V(0.44)), record({{L"lead"_k, V(1.05)}}), V(2)});
                V v_size = minimum({v_fb[L"size"_k], (v_bh * V(0.34))});
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, (v_y0 + (v_bh * V(0.66)))}, {L"lead"_k, V(1.05)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, V(0.3)})}})}));
            }
            v_ctx.invoke(L"restore"_k);
            return (v_bb ? v_box({(v_cx - (v_bw / V(2))), (v_cy - (v_bh / V(2))), (v_cx + (v_bw / V(2))), (v_cy + (v_bh / V(2)))}) : V(nullptr));
        })}
    })});
    v_reg({L"stickyNotes"_v, record({
        {L"name"_k, L"付箋"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"calm"_v})},
        {L"w"_k, V(0.8)},
        {L"ae"_k, L"labels"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args354) mutable -> V {
            V v_n = args354[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(18)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.5)}, {L"pop"_k, V(1.4)}, {L"type"_k, V(1.2)}, {L"slice"_k, V(0.5)}, {L"stretch"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args355) mutable -> V {
            V v_rng = args355[0];
            V v_cut = args355[1];
            V v_st = args355[2];
            V v_n = v_cut[L"n"_k];
            V v_k = (V(v_n <= V(4)) ? V(1) : (V(v_n <= V(9)) ? V(2) : (V(v_n <= V(14)) ? V(3) : V(4))));
            return record({{L"font"_k, (v_rng.invoke(L"chance"_k, {V(0.6)}) ? L"klee"_v : v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})}))}, {L"chunks"_k, v_splitK({v_cut[L"text"_k], v_k, v_k})}, {L"layout"_k, v_rng.invoke(L"pick"_k, {list({L"scatter"_v, L"cascade"_v})})}, {L"rots"_k, list({V(0), V(1), V(2), V(3)}).invoke(L"map"_k, {formula([&](Arguments ) mutable -> V {
                return v_rng.invoke(L"range"_k, {(-V(7)), V(7)});
            })})}, {L"offs"_k, list({V(0), V(1), V(2), V(3)}).invoke(L"map"_k, {formula([&](Arguments ) mutable -> V {
                return v_rng.invoke(L"range"_k, {(-V(1)), V(1)});
            })})}, {L"cols"_k, list({V(0), V(1), V(2), V(3)}).invoke(L"map"_k, {formula([&](Arguments ) mutable -> V {
                return v_rng.invoke(L"int"_k, {V(0), V(3)});
            })})}, {L"pin"_k, v_rng.invoke(L"pick"_k, {list({L"glue"_v, L"tape"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args359) mutable -> V {
            V v_env = args359[0];
            V item360 = v_env;
            V v_W = item360[L"W"_k];
            V v_H = item360[L"H"_k];
            V v_sc = item360[L"sc"_k];
            V v_ctx = item360[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_C = v_card({v_sc});
            V v_chunks = (([&](V t)->V{return bool(t) ? v_p[L"chunks"_k][L"length"_k] : t;})(v_p[L"chunks"_k]) ? v_p[L"chunks"_k] : list({v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k)})).invoke(L"filter"_k, {formula([](Arguments args)->V{return bool(args[0]);})});
            V v_k = v_chunks[L"length"_k];
            V v_acc = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"ink"_k]})});
            V v_col2 = (([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_sc[L"accent2"_k], v_sc[L"bg"_k]}) > V(1.3)) : t;})(([&](V t)->V{return bool(t) ? V(root[L"lum"_k]({v_sc[L"accent2"_k]}) > V(0.3)) : t;})(v_sc[L"accent2"_k])) ? v_sc[L"accent2"_k] : root[L"mix"_k]({v_C[L"fill"_k], v_acc, V(0.2)}));
            V v_pal = list({v_acc, root[L"mix"_k]({v_C[L"fill"_k], v_acc, V(0.45)}), v_col2, v_C[L"fill"_k]});
            V v_ns;
            V v_pos;
            if(V(v_k == V(1))){
                (v_ns = (minimum({v_W, v_H}) * V(0.62)));
                (v_pos = list({list({(v_W / V(2)), (v_H / V(2))})}));
            }else{
                if(([&](V t)->V{return bool(t) ? t : v_port;})(V(v_p[L"layout"_k] == L"cascade"_v))){
                    V v_dx = (v_port ? V(0.14) : V(0.88));
                    V v_dy = (v_port ? V(0.86) : V(0.3));
                    (v_ns = minimum({((v_W * V(0.86)) / (V(1) + ((v_k - V(1)) * v_dx))), ((v_H * V(0.84)) / (V(1) + ((v_k - V(1)) * v_dy))), (minimum({v_W, v_H}) * V(0.62))}));
                    (v_pos = v_chunks.invoke(L"map"_k, {formula([&](Arguments args361) mutable -> V {
                        V v_c = args361[0];
                        V v_i = args361[1];
                        return list({((v_W / V(2)) + (((v_i - ((v_k - V(1)) / V(2))) * v_ns) * v_dx)), ((v_H / V(2)) + (((v_i - ((v_k - V(1)) / V(2))) * v_ns) * v_dy))});
                    })}));
                }else{
                    (v_ns = minimum({((v_W * V(0.84)) / (v_k * V(1.02))), (v_H * V(0.62))}));
                    (v_pos = v_chunks.invoke(L"map"_k, {formula([&](Arguments args362) mutable -> V {
                        V v_c = args362[0];
                        V v_i = args362[1];
                        return list({((v_W / V(2)) + (((v_i - ((v_k - V(1)) / V(2))) * v_ns) * V(1.02))), ((v_H / V(2)) + ((v_p[L"offs"_k][(v_i % V(4))] * v_H) * V(0.06)))});
                    })}));
                }
            }
            V v_bb = V(nullptr);
            v_chunks.invoke(L"forEach"_k, {formula([&](Arguments args363) mutable -> V {
                V v_c = args363[0];
                V v_i = args363[1];
                V item364 = v_pos[v_i];
                V v_x = item364[0u];
                V v_y = item364[1u];
                V v_t1 = (V(0.03) + (v_i * V(0.13)));
                V v_e = root[L"clamp"_k]({((v_env[L"lt"_k] - v_t1) / V(0.22))});
                if(V(v_e <= V(0))){
                    return V{};
                }
                V v_sq = root[L"lerp"_k]({V(1.18), V(1), v_E[L"outCubic"_k]({v_e})});
                V v_peel = v_E[L"inCubic"_k]({root[L"clamp"_k]({((v_env[L"pOut"_k] * V(1.3)) - (v_i * V(0.1)))})});
                V v_a = (root[L"clamp"_k]({(v_e * V(3))}) * (V(1) - root[L"clamp"_k]({((v_peel - V(0.6)) / V(0.4))})));
                if(V(v_a <= V(0.01))){
                    return V{};
                }
                V v_col = v_pal[(v_p[L"cols"_k][(v_i % V(4))] % v_pal[L"length"_k])];
                V v_tc = v_onCol({v_sc, v_col});
                V v_rot = (v_p[L"rots"_k][(v_i % V(4))] + ((v_peel * V(25)) * ((v_i % V(2)) ? V(1) : (-V(1)))));
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, ((v_y - (v_ns / V(2))) + ((v_peel * v_H) * V(0.3)))});
                v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
                v_ctx.invoke(L"scale"_k, {v_sq, (v_sq * (V(1) - (v_peel * V(0.3))))});
                v_ctx.invoke(L"translate"_k, {V(0), (v_ns / V(2))});
                V v_hs = (v_ns / V(2));
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    v_ctx.invoke(L"save"_k);
                    (v_ctx.at(L"globalAlpha"_k) = v_a);
                    (v_ctx.at(L"fillStyle"_k) = root[L"rgba"_k]({v_darkest({v_sc}), (V(root[L"lum"_k]({v_sc[L"bg"_k]}) > V(0.5)) ? V(0.22) : V(0.55))}));
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"moveTo"_k, {((-v_hs) + (v_ns * V(0.02))), ((-v_hs) + (v_ns * V(0.04)))});
                    v_ctx.invoke(L"lineTo"_k, {(v_hs + (v_ns * V(0.025))), ((-v_hs) + (v_ns * V(0.04)))});
                    v_ctx.invoke(L"lineTo"_k, {(v_hs + (v_ns * V(0.02))), (v_hs - (v_ns * V(0.02)))});
                    v_ctx.invoke(L"quadraticCurveTo"_k, {(v_hs - (v_ns * V(0.1))), (v_hs + (v_ns * V(0.05))), ((-v_hs) + (v_ns * V(0.04))), (v_hs + (v_ns * V(0.03)))});
                    v_ctx.invoke(L"closePath"_k);
                    v_ctx.invoke(L"fill"_k);
                    v_ctx.invoke(L"restore"_k);
                }
                v_env.invoke(L"poly"_k, {list({list({(-v_hs), (-v_hs)}), list({v_hs, (-v_hs)}), list({v_hs, (v_hs - (v_ns * V(0.06)))}), list({(v_hs - (v_ns * V(0.1))), v_hs}), list({(-v_hs), v_hs})}), v_col, v_a, V(false)});
                v_env.invoke(L"poly"_k, {list({list({v_hs, (v_hs - (v_ns * V(0.06)))}), list({(v_hs - (v_ns * V(0.1))), v_hs}), list({(v_hs - (v_ns * V(0.085))), (v_hs - (v_ns * V(0.075)))})}), root[L"mix"_k]({v_col, v_darkest({v_sc}), V(0.25)}), v_a, V(false)});
                if(V(root[L"contrast"_k]({v_col, v_sc[L"bg"_k]}) < V(1.3))){
                    v_env.invoke(L"line"_k, {list({list({(-v_hs), (-v_hs)}), list({v_hs, (-v_hs)}), list({v_hs, (v_hs - (v_ns * V(0.06)))}), list({(v_hs - (v_ns * V(0.1))), v_hs}), list({(-v_hs), v_hs}), list({(-v_hs), (-v_hs)})}), root[L"mix"_k]({v_sc[L"fg"_k], v_col, V(0.4)}), V(1.2), v_a, V(false)});
                }
                if(V(v_p[L"pin"_k] == L"glue"_v)){
                    v_env.invoke(L"rect"_k, {(-v_hs), (-v_hs), v_ns, (v_ns * V(0.1)), root[L"mix"_k]({v_col, v_darkest({v_sc}), V(0.08)}), v_a, V(false)});
                }else{
                    v_env.invoke(L"rect"_k, {((-v_ns) * V(0.18)), ((-v_hs) - (v_ns * V(0.05))), (v_ns * V(0.36)), (v_ns * V(0.11)), root[L"rgba"_k]({v_lightest({v_sc}), V(0.55)}), v_a, V(false)});
                }
                V v_fb = v_fitBlock({v_c, v_p[L"font"_k], (v_ns * V(0.8)), (v_ns * V(0.64)), record({{L"lead"_k, V(1.12)}}), V(3)});
                V v_r = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, minimum({v_fb[L"size"_k], (v_ns * V(0.36))})}, {L"x"_k, V(0)}, {L"y"_k, (v_ns * V(0.04))}, {L"lead"_k, V(1.12)}, {L"rot"_k, (-V(1.5))}, {L"color"_k, v_tc}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_t1 + V(0.08))})}})});
                v_ctx.invoke(L"restore"_k);
                if(v_r){
                    (v_bb = root[L"unionBB"_k]({v_bb, v_box({(v_x - v_hs), (v_y - v_hs), (v_x + v_hs), (v_y + v_hs)})}));
                }
                return {};
            })});
            return v_bb;
        })}
    })});
    v_reg({L"karuta"_v, record({
        {L"name"_k, L"かるた札"_v},
        {L"tags"_k, list({L"pop"_v, L"emotional"_v, L"editorial"_v})},
        {L"w"_k, V(0.6)},
        {L"ae"_k, L"vcols"_v},
        {L"treat"_k, L"safe"_v},
        {L"fits"_k, formula([=](Arguments args365) mutable -> V {
            V v_n = args365[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"enterBias"_k, record({{L"cut"_k, V(1.6)}, {L"pop"_k, V(1.2)}, {L"blur"_k, V(0.6)}, {L"slice"_k, V(0.5)}})},
        {L"plan"_k, formula([=](Arguments args366) mutable -> V {
            V v_rng = args366[0];
            V v_cut = args366[1];
            V v_st = args366[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"variant"_k, (v_portOf({v_cut}) ? v_rng.invoke(L"pick"_k, {list({L"single"_v, L"pair"_v})}) : v_rng.invoke(L"pick"_k, {list({L"pair"_v, L"pair"_v, L"single"_v})}))}, {L"from"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"tilt"_k, v_rng.invoke(L"range"_k, {(-V(4)), V(4)})}, {L"art"_k, v_rng.invoke(L"pick"_k, {list({L"sun"_v, L"wave"_v, L"mount"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args367) mutable -> V {
            V v_env = args367[0];
            V item368 = v_env;
            V v_W = item368[L"W"_k];
            V v_H = item368[L"H"_k];
            V v_sc = item368[L"sc"_k];
            V v_ctx = item368[L"ctx"_k];
            V v_p = v_env[L"cut"_k][L"params"_k];
            V v_u = v_U({v_env});
            V v_port = v_isPort({v_env});
            V v_out = v_tout({v_env});
            V v_ls = v_smallSize({v_env});
            V v_C = v_card({v_sc});
            V v_t0 = v_vtext({v_env[L"cut"_k][L"text"_k]});
            V v_first = ([&](V t)->V{return bool(t) ? t : L""_v;})(flatten({v_t0})[V(0)]);
            V v_frameC = ([&](V t)->V{return bool(t) ? t : v_C[L"text"_k];})(list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_sc[L"ink"_k], v_C[L"text"_k]}).invoke(L"find"_k, {formula([&](Arguments args369) mutable -> V {
                V v_c = args369[0];
                return ([&](V t)->V{return bool(t) ? V(root[L"contrast"_k]({v_c, v_sc[L"bg"_k]}) >= V(1.3)) : t;})(V(root[L"contrast"_k]({v_c, v_C[L"fill"_k]}) >= V(1.3)));
            })}));
            V v_red = v_plateCol({v_sc, list({v_sc[L"accent"_k], v_sc[L"accent2"_k], v_C[L"text"_k]}), v_C[L"fill"_k], V(1.7)});
            V v_pair = V(v_p[L"variant"_k] == L"pair"_v);
            V v_ch = (v_port ? minimum({(v_H * (v_pair ? V(0.42) : V(0.72))), ((v_W * (v_pair ? V(0.56) : V(0.8))) / V(0.72))}) : minimum({(v_H * V(0.8)), (v_pair ? (((v_W * V(0.9)) / V(2.2)) / V(0.72)) : v_H)}));
            V v_cw = (v_ch * V(0.72));
            V v_eo = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
            V v_slap = formula([=](Arguments args370) mutable -> V {
                V v_i = args370[0];
                V v_t1 = (v_i * V(0.12));
                V v_e = root[L"clamp"_k]({((v_env[L"lt"_k] - v_t1) / V(0.28))});
                V v_q = v_E[L"outCubic"_k]({v_e});
                V v_bump = (V(v_e >= V(1)) ? ((V(std::exp((((-((v_env[L"lt"_k] - v_t1) - V(0.28))) * V(14))).number())) * V(std::sin(((((v_env[L"lt"_k] - v_t1) - V(0.28)) * V(40))).number()))) * V(0.02)) : V(0));
                return record({{L"e"_k, v_e}, {L"q"_k, v_q}, {L"bump"_k, v_bump}, {L"t1"_k, v_t1}});
            });
            V v_impact = formula([=](Arguments args371) mutable -> V {
                V v_x = args371[0];
                V v_y = args371[1];
                V v_w = args371[2];
                V v_h = args371[3];
                V v_t1 = args371[4];
                V v_k = (((v_env[L"lt"_k] - v_t1) - V(0.26)) / V(0.25));
                if(([&](V t)->V{return bool(t) ? t : V(v_k >= V(1));})(V(v_k <= V(0)))){
                    return V{};
                }
                for(V v_j = V(0); V(v_j < V(10)); (v_j++)){
                    verifyBudget();
                    V v_ang = (((v_j / V(10)) * root[L"TAU"_k]) + V(0.3));
                    V v_r0 = (V(std::hypot((v_w).number(), (v_h).number())) * (V(0.55) + (v_k * V(0.1))));
                    V v_r1 = (v_r0 + ((v_u * V(0.05)) * (V(1) - v_k)));
                    v_env.invoke(L"line"_k, {list({list({(v_x + (((V(std::cos((v_ang).number())) * v_r0) * (v_w / V(std::hypot((v_w).number(), (v_h).number())))) * V(1.4))), (v_y + (((V(std::sin((v_ang).number())) * v_r0) * (v_h / V(std::hypot((v_w).number(), (v_h).number())))) * V(1.4)))}), list({(v_x + (((V(std::cos((v_ang).number())) * v_r1) * (v_w / V(std::hypot((v_w).number(), (v_h).number())))) * V(1.4))), (v_y + (((V(std::sin((v_ang).number())) * v_r1) * (v_h / V(std::hypot((v_w).number(), (v_h).number())))) * V(1.4)))})}), v_sc[L"sub"_k], maximum({V(2), (v_u * V(0.003))}), (V(1) - v_k), V(false)});
                }
                return {};
            });
            V v_cardAt = formula([=](Arguments args372) mutable -> V {
                V v_i = args372[0];
                V v_cx = args372[1];
                V v_cy = args372[2];
                V v_draw = args372[3];
                V v_S = v_slap({v_i});
                if(V(v_S[L"e"_k] <= V(0))){
                    return V(nullptr);
                }
                V v_dx = ((((V(1) - v_S[L"q"_k]) * v_W) * V(0.7)) * v_p[L"from"_k]);
                V v_rot = ((((V(1) - v_S[L"q"_k]) * V(35)) * v_p[L"from"_k]) + (v_p[L"tilt"_k] * (v_i ? (-V(0.6)) : V(1))));
                V v_a = (root[L"clamp"_k]({(v_S[L"e"_k] * V(3))}) * (V(1) - v_eo));
                v_impact({v_cx, v_cy, v_cw, v_ch, v_S[L"t1"_k]});
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {(v_cx + v_dx), (v_cy + ((v_eo * v_H) * V(0.15)))});
                v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
                v_ctx.invoke(L"scale"_k, {(V(1) + v_S[L"bump"_k]), (V(1) - v_S[L"bump"_k])});
                v_shadowR({v_env, ((-v_cw) / V(2)), ((-v_ch) / V(2)), v_cw, v_ch, (v_cw * V(0.05)), v_a, (v_u * V(0.014))});
                v_env.invoke(L"rrect"_k, {((-v_cw) / V(2)), ((-v_ch) / V(2)), v_cw, v_ch, (v_cw * V(0.05)), v_frameC, v_a, V(false)});
                v_env.invoke(L"rrect"_k, {(((-v_cw) / V(2)) + (v_cw * V(0.06))), (((-v_ch) / V(2)) + (v_cw * V(0.06))), (v_cw * V(0.88)), (v_ch - (v_cw * V(0.12))), (v_cw * V(0.03)), v_C[L"fill"_k], v_a, V(false)});
                V v_r = v_draw({v_a, v_S});
                v_ctx.invoke(L"restore"_k);
                return v_r;
            });
            V v_bb = V(nullptr);
            V v_tori = formula([=](Arguments args373) mutable -> V {
                V v_a = args373[0];
                V v_R = (v_cw * V(0.2));
                V v_ccx = (v_cw * V(0.2));
                V v_ccy = (((-v_ch) / V(2)) + (v_cw * V(0.3)));
                v_env.invoke(L"circle"_k, {v_ccx, v_ccy, v_R, v_C[L"fill"_k], v_red, maximum({V(3), (v_cw * V(0.02))}), v_a, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_first}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_R * V(1.3))}, {L"x"_k, v_ccx}, {L"y"_k, v_ccy}, {L"color"_k, v_red}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                V v_ay = (v_ch * V(0.12));
                V v_aw = (v_cw * V(0.66));
                V v_artC = v_plateCol({v_sc, list({v_sc[L"accent2"_k], v_sc[L"accent"_k], v_sc[L"sub"_k]}), v_C[L"fill"_k], V(1.3)});
                if(V(v_p[L"art"_k] == L"sun"_v)){
                    v_env.invoke(L"circle"_k, {V(0), v_ay, (v_aw * V(0.26)), v_artC, V(nullptr), V(0), (v_a * V(0.9)), V(false)});
                    v_env.invoke(L"rect"_k, {((-v_aw) / V(2)), (v_ay + (v_aw * V(0.2))), v_aw, (v_aw * V(0.05)), v_C[L"text"_k], (v_a * V(0.6)), V(false)});
                }else{
                    if(V(v_p[L"art"_k] == L"wave"_v)){
                        for(V v_j = V(0); V(v_j < V(3)); (v_j++)){
                            verifyBudget();
                            V v_pts = list({});
                            for(V v_i = V(0); V(v_i <= V(20)); (v_i++)){
                                verifyBudget();
                                v_pts.invoke(L"push"_k, {list({(((-v_aw) / V(2)) + ((v_aw * v_i) / V(20))), ((v_ay + ((v_j * v_aw) * V(0.14))) + ((V(std::sin(((((v_i / V(20)) * root[L"TAU"_k]) * V(1.5))).number())) * v_aw) * V(0.05)))})});
                            }
                            v_env.invoke(L"line"_k, {v_pts, v_artC, maximum({V(3), (v_aw * V(0.03))}), (v_a * V(0.9)), V(false)});
                        }
                    }else{
                        v_env.invoke(L"poly"_k, {list({list({((-v_aw) / V(2)), (v_ay + (v_aw * V(0.3)))}), list({((-v_aw) * V(0.1)), (v_ay - (v_aw * V(0.25)))}), list({(v_aw * V(0.1)), (v_ay + (v_aw * V(0.02)))}), list({(v_aw * V(0.25)), (v_ay - (v_aw * V(0.12)))}), list({(v_aw / V(2)), (v_ay + (v_aw * V(0.3)))})}), v_artC, (v_a * V(0.9)), V(false)});
                    }
                }
                return V(nullptr);
            });
            V v_verse = formula([=](Arguments args374) mutable -> V {
                V v_a = args374[0];
                V v_S = args374[1];
                V v_big = args374[2];
                V v_iw = (v_cw * V(0.72));
                V v_ih = (v_big ? (v_ch - (v_cw * V(0.72))) : (v_ch * V(0.8)));
                V v_fb = v_fitBlock({v_t0, v_p[L"font"_k], v_iw, v_ih, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.05)}}), V(3)});
                V v_size = minimum({v_fb[L"size"_k], (v_cw * V(0.3))});
                V v_mm = v_meas({v_fb[L"text"_k], v_p[L"font"_k], v_size, record({{L"vertical"_k, V(true)}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.05)}})});
                V v_y = (v_big ? ((((-v_ch) / V(2)) + (v_cw * V(0.58))) + ((v_ih - v_mm[L"h"_k]) * V(0.3))) : ((-v_mm[L"h"_k]) / V(2)));
                return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_fb[L"text"_k]}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, V(0)}, {L"y"_k, v_y}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"lead"_k, V(1.3)}, {L"track"_k, V(0.05)}, {L"color"_k, v_C[L"text"_k]}, {L"noHold"_k, v_plateHold({v_env})}, {L"mi"_k, v_miAt({v_env, (v_S[L"t1"_k] + V(0.2))})}})});
            });
            if(v_pair){
                V v_gap = (v_cw * V(0.18));
                V v_ax = (v_port ? (v_W / V(2)) : ((v_W / V(2)) + ((v_cw + v_gap) / V(2))));
                V v_ay = (v_port ? ((v_H / V(2)) - ((v_ch + v_gap) / V(2))) : (v_H / V(2)));
                V v_bx = (v_port ? (v_W / V(2)) : ((v_W / V(2)) - ((v_cw + v_gap) / V(2))));
                V v_by = (v_port ? ((v_H / V(2)) + ((v_ch + v_gap) / V(2))) : (v_H / V(2)));
                V v_r = v_cardAt({V(0), v_ax, v_ay, formula([=](Arguments args375) mutable -> V {
                    V v_a = args375[0];
                    V v_S = args375[1];
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, L"読"_v}, {L"font"_k, v_serifF({v_env})}, {L"size"_k, (v_cw * V(0.1))}, {L"x"_k, (v_cw * V(0.34))}, {L"y"_k, (((-v_ch) / V(2)) + (v_cw * V(0.16)))}, {L"color"_k, v_red}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                    return v_verse({v_a, v_S, V(false)});
                })});
                if(v_r){
                    (v_bb = v_box({(v_ax - (v_cw / V(2))), (v_ay - (v_ch / V(2))), (v_ax + (v_cw / V(2))), (v_ay + (v_ch / V(2)))}));
                }
                v_cardAt({V(1), v_bx, v_by, formula([=](Arguments args376) mutable -> V {
                    V v_a = args376[0];
                    return v_tori({v_a});
                })});
                return v_bb;
            }
            V v_r = v_cardAt({V(0), (v_W / V(2)), (v_H / V(2)), formula([=](Arguments args377) mutable -> V {
                V v_a = args377[0];
                V v_S = args377[1];
                V v_R = (v_cw * V(0.2));
                V v_ccx = (v_cw * V(0.2));
                V v_ccy = (((-v_ch) / V(2)) + (v_cw * V(0.3)));
                v_env.invoke(L"circle"_k, {v_ccx, v_ccy, v_R, v_C[L"fill"_k], v_red, maximum({V(3), (v_cw * V(0.02))}), v_a, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_first}, {L"font"_k, v_p[L"font"_k]}, {L"size"_k, (v_R * V(1.3))}, {L"x"_k, v_ccx}, {L"y"_k, v_ccy}, {L"color"_k, v_red}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                return v_verse({v_a, v_S, V(true)});
            })});
            return (v_r ? v_box({((v_W / V(2)) - (v_cw / V(2))), ((v_H / V(2)) - (v_ch / V(2))), ((v_W / V(2)) + (v_cw / V(2))), ((v_H / V(2)) + (v_ch / V(2)))}) : V(nullptr));
        })}
    })});
}
}
