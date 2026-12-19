// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 03_text
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_text(V root){
    V v_isParticle=deferred();
    V v_vAdv=deferred();
    (root.at(L"PID"_k) = record({{L"dx"_k, V(0)}, {L"dy"_k, V(0)}, {L"rot"_k, V(0)}, {L"s"_k, V(1)}, {L"st"_k, V(1)}, {L"sdir"_k, V(0)}, {L"a"_k, V(1)}}));
    (root.at(L"PT"_k) = formula([=](Arguments args1) mutable -> V {
        V v_dx = fallback(args1[0], V(0));
        V v_dy = fallback(args1[1], V(0));
        V v_rot = fallback(args1[2], V(0));
        V v_s = fallback(args1[3], V(1));
        V v_st = fallback(args1[4], V(1));
        V v_sdir = fallback(args1[5], V(0));
        V v_a = fallback(args1[6], V(1));
        return record({{L"dx"_k, v_dx}, {L"dy"_k, v_dy}, {L"rot"_k, v_rot}, {L"s"_k, v_s}, {L"st"_k, v_st}, {L"sdir"_k, v_sdir}, {L"a"_k, v_a}});
    }));
    (root.at(L"TYPESET"_k) = V(false));
    (root.at(L"setTypeset"_k) = formula([=](Arguments args2) mutable -> V {
        V v_on = args2[0];
        (root.at(L"TYPESET"_k) = V(!V(!v_on)));
        return {};
    }));
    V v_HIRA = regex(L"[ぁ-ゟ]", L"");
    V v_KATA = regex(L"[゠-ヿㇰ-ㇿ]", L"");
    V v_KANJI = regex(L"[㐀-鿿豈-﫿々〆]", L"");
    V v_LATIN = regex(L"[A-Za-z0-9]", L"");
    V v_PARTICLES = L"はがをにでとのへも"_v;
    V v_cls = formula([=](Arguments args3) mutable -> V {
        V v_ch = args3[0];
        return (V(!v_ch) ? L""_v : (v_LATIN.invoke(L"test"_k, {v_ch}) ? L"L"_v : (v_KANJI.invoke(L"test"_k, {v_ch}) ? L"K"_v : (v_KATA.invoke(L"test"_k, {v_ch}) ? L"T"_v : (v_HIRA.invoke(L"test"_k, {v_ch}) ? L"H"_v : (regex(L"\\s", L"").invoke(L"test"_k, {v_ch}) ? L"S"_v : L"P"_v))))));
    });
    bindFormula(v_isParticle, [=](Arguments args4) mutable -> V {
        V v_arr = args4[0];
        V v_i = args4[1];
        V v_ch = v_arr[v_i];
        V v_prev = v_arr[(v_i - V(1))];
        V v_next = v_arr[(v_i + V(1))];
        if(([&](V t)->V{return bool(t) ? t : V(v_prev == L"ー"_v);})(([&](V t)->V{return bool(t) ? t : V(v_prev == L"ッ"_v);})(([&](V t)->V{return bool(t) ? t : V(v_prev == L"っ"_v);})(([&](V t)->V{return bool(t) ? t : V(v_PARTICLES.invoke(L"indexOf"_k, {v_ch}) < V(0));})(V(!v_prev)))))){
            return V(false);
        }
        if(V(v_ch == L"を"_v)){
            return V(true);
        }
        V v_cp = v_cls({v_prev});
        V v_cn = v_cls({v_next});
        V v_nextOK = ([&](V t)->V{return bool(t) ? t : V(v_cn == L"P"_v);})(([&](V t)->V{return bool(t) ? t : V(v_cn == L"S"_v);})(([&](V t)->V{return bool(t) ? t : V(v_cn == L"L"_v);})(([&](V t)->V{return bool(t) ? t : V(v_cn == L"T"_v);})(([&](V t)->V{return bool(t) ? t : V(v_cn == L"K"_v);})(V(!v_next))))));
        return ([&](V t)->V{return bool(t) ? V(!([&](V t)->V{return bool(t) ? V(v_cn == L"H"_v) : t;})(V(v_cp == L"H"_v))) : t;})(([&](V t)->V{return bool(t) ? V(v_cp != L"P"_v) : t;})(([&](V t)->V{return bool(t) ? V(v_cp != L"S"_v) : t;})(v_nextOK)));
    });
    (root.at(L"typesetLine"_k) = formula([=](Arguments args5) mutable -> V {
        V v_arr = args5[0];
        V v_out = v_arr.invoke(L"map"_k, {formula([&](Arguments ) mutable -> V {
            return record({{L"f"_k, V(1)}, {L"gap"_k, V(0)}, {L"adv"_k, V(1)}});
        })});
        if(V(!root[L"TYPESET"_k])){
            return v_out;
        }
        V v_content = v_arr.invoke(L"filter"_k, {formula([&](Arguments args7) mutable -> V {
            V v_c = args7[0];
            return V(!regex(L"\\s", L"").invoke(L"test"_k, {v_c}));
        })})[L"length"_k];
        V v_first = V(true);
        v_arr.invoke(L"forEach"_k, {formula([&](Arguments args8) mutable -> V {
            V v_ch = args8[0];
            V v_i = args8[1];
            V v_c = v_cls({v_ch});
            V v_o = v_out[v_i];
            if(V(v_c == L"S"_v)){
                return V{};
            }
            if(([&](V t)->V{return bool(t) ? t : V(v_c == L"T"_v);})(V(v_c == L"H"_v))){
                (v_o.at(L"adv"_k) = (root[L"isSmallKana"_k]({v_ch}) ? V(0.86) : (V(v_ch == L"ー"_v) ? V(0.94) : V(0.9))));
            }
            if(V(v_c == L"L"_v)){
                (v_o.at(L"f"_k) = V(1.08));
            }
            if(([&](V t)->V{return bool(t) ? v_isParticle({v_arr, v_i}) : t;})(([&](V t)->V{return bool(t) ? V(v_content >= V(3)) : t;})(([&](V t)->V{return bool(t) ? t : V(v_c == L"T"_v);})(V(v_c == L"H"_v))))){
                (v_o.at(L"f"_k) = V(0.78));
            }
            if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : V(v_c == L"T"_v);})(([&](V t)->V{return bool(t) ? t : V(v_c == L"H"_v);})(V(v_c == L"K"_v))) : t;})(([&](V t)->V{return bool(t) ? V(v_content >= V(3)) : t;})(v_first))){
                (v_o.at(L"f"_k) = V(1.18));
            }
            (v_first = V(false));
            V v_pc = (V(v_i > V(0)) ? v_cls({v_arr[(v_i - V(1))]}) : L""_v);
            if(([&](V t)->V{return bool(t) ? V(v_c != L"P"_v) : t;})(([&](V t)->V{return bool(t) ? V(v_pc != L"P"_v) : t;})(([&](V t)->V{return bool(t) ? v_pc : t;})(([&](V t)->V{return bool(t) ? V(V(v_c == L"L"_v) != V(v_pc == L"L"_v)) : t;})(([&](V t)->V{return bool(t) ? V(v_pc != L"S"_v) : t;})(V(v_i > V(0)))))))){
                (v_o.at(L"gap"_k) = V(0.2));
            }
            return {};
        })});
        return v_out;
    }));
    (root.at(L"layoutText"_k) = formula([=](Arguments args9) mutable -> V {
        V v_it = args9[0];
        V v_text = string(([&](V t)->V{return t.present() ? t : L""_v;})(v_it[L"text"_k]));
        V v_size = v_it[L"size"_k];
        V v_track = ([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"track"_k]);
        V v_sx = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]);
        V v_sy = ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]);
        V v_lines = v_text.invoke(L"split"_k, {L"\n"_v});
        V v_out = list({});
        V v_vertical = V(!V(!v_it[L"vertical"_k]));
        V v_lead = (([&](V t)->V{return bool(t) ? t : V(1.3);})(v_it[L"lead"_k]) * v_size);
        V v_gi = V(0);
        if(V(!v_vertical)){
            V v_sets = v_lines.invoke(L"map"_k, {formula([&](Arguments args10) mutable -> V {
                V v_line = args10[0];
                V v_arr = flatten({v_line});
                return record({{L"arr"_k, v_arr}, {L"ts"_k, root[L"typesetLine"_k]({v_arr})}});
            })});
            V v_widths = v_sets.invoke(L"map"_k, {formula([&](Arguments args11) mutable -> V {
                V item12 = args11[0];
                V v_arr = item12[L"arr"_k];
                V v_ts = item12[L"ts"_k];
                V v_w = V(0);
                v_arr.invoke(L"forEach"_k, {formula([&](Arguments args13) mutable -> V {
                    V v_ch = args13[0];
                    V v_i = args13[1];
                    (v_w += (((((root[L"metrics"_k].invoke(L"adv"_k, {v_it[L"font"_k], v_ch}) * v_ts[v_i][L"adv"_k]) * v_ts[v_i][L"f"_k]) + v_ts[v_i][L"gap"_k]) * v_size) + (V(v_i < (v_arr[L"length"_k] - V(1))) ? (v_track * v_size) : V(0))));
                    return {};
                })});
                return v_w;
            })});
            V v_maxW = maximum(flatten({list({V(1)}), v_widths}).items());
            v_sets.invoke(L"forEach"_k, {formula([&](Arguments args14) mutable -> V {
                V item15 = args14[0];
                V v_arr = item15[L"arr"_k];
                V v_ts = item15[L"ts"_k];
                V v_li = args14[1];
                V v_x = (V(v_it[L"align"_k] == L"left"_v) ? V(0) : (V(v_it[L"align"_k] == L"right"_v) ? (-v_widths[v_li]) : ((-v_widths[v_li]) / V(2))));
                V v_y = ((v_li - ((v_lines[L"length"_k] - V(1)) / V(2))) * v_lead);
                v_arr.invoke(L"forEach"_k, {formula([&](Arguments args16) mutable -> V {
                    V v_ch = args16[0];
                    V v_ci = args16[1];
                    V v_t = v_ts[v_ci];
                    V v_a = (((root[L"metrics"_k].invoke(L"adv"_k, {v_it[L"font"_k], v_ch}) * v_size) * v_t[L"adv"_k]) * v_t[L"f"_k]);
                    (v_x += (v_t[L"gap"_k] * v_size));
                    v_out.invoke(L"push"_k, {record({{L"ch"_k, v_ch}, {L"i"_k, (v_gi++)}, {L"li"_k, v_li}, {L"ci"_k, v_ci}, {L"n"_k, v_arr[L"length"_k]}, {L"x"_k, (v_x + (v_a / V(2)))}, {L"y"_k, (v_y + (((V(1) - v_t[L"f"_k]) * v_size) * V(0.36)))}, {L"w"_k, v_a}, {L"h"_k, (v_size * v_t[L"f"_k])}, {L"r90"_k, V(false)}, {L"vx"_k, V(0)}, {L"vy"_k, V(0)}, {L"fs"_k, v_t[L"f"_k]}})});
                    (v_x += (v_a + (v_track * v_size)));
                    return {};
                })});
                return {};
            })});
            (v_out.at(L"W"_k) = v_maxW);
            (v_out.at(L"H"_k) = ((v_lines[L"length"_k] * v_lead) - (v_lead - v_size)));
        }else{
            V v_sets = v_lines.invoke(L"map"_k, {formula([&](Arguments args17) mutable -> V {
                V v_line = args17[0];
                V v_arr = flatten({v_line});
                return record({{L"arr"_k, v_arr}, {L"ts"_k, root[L"typesetLine"_k]({v_arr})}});
            })});
            V v_heights = v_sets.invoke(L"map"_k, {formula([&](Arguments args18) mutable -> V {
                V item19 = args18[0];
                V v_arr = item19[L"arr"_k];
                V v_ts = item19[L"ts"_k];
                return (v_arr.invoke(L"reduce"_k, {formula([&](Arguments args20) mutable -> V {
                    V v_h = args20[0];
                    V v_ch = args20[1];
                    V v_i = args20[2];
                    return ((v_h + (((v_vAdv({v_it[L"font"_k], v_ch, v_size}) * v_ts[v_i][L"adv"_k]) * v_ts[v_i][L"f"_k]) + (v_ts[v_i][L"gap"_k] * v_size))) + (v_track * v_size));
                }), V(0)}) - (v_track * v_size));
            })});
            V v_maxH = maximum(flatten({list({V(1)}), v_heights}).items());
            v_sets.invoke(L"forEach"_k, {formula([&](Arguments args21) mutable -> V {
                V item22 = args21[0];
                V v_arr = item22[L"arr"_k];
                V v_ts = item22[L"ts"_k];
                V v_li = args21[1];
                V v_y = (V(v_it[L"align"_k] == L"left"_v) ? V(0) : ((-v_heights[v_li]) / V(2)));
                V v_x = ((-(v_li - ((v_lines[L"length"_k] - V(1)) / V(2)))) * v_lead);
                v_arr.invoke(L"forEach"_k, {formula([&](Arguments args23) mutable -> V {
                    V v_ch = args23[0];
                    V v_ci = args23[1];
                    V v_t = v_ts[v_ci];
                    V v_a = ((v_vAdv({v_it[L"font"_k], v_ch, v_size}) * v_t[L"adv"_k]) * v_t[L"f"_k]);
                    (v_y += (v_t[L"gap"_k] * v_size));
                    V v_r90 = ([&](V t)->V{return bool(t) ? t : regex(L"[A-Za-z0-9]", L"").invoke(L"test"_k, {v_ch});})(root[L"VERT_ROTATE"_k].invoke(L"includes"_k, {v_ch}));
                    V v_vx = V(0);
                    V v_vy = V(0);
                    if(root[L"isSmallKana"_k]({v_ch})){
                        (v_vx = (V(0.11) * v_size));
                        (v_vy = ((-V(0.11)) * v_size));
                    }
                    if(L"、。，．"_v.invoke(L"includes"_k, {v_ch})){
                        (v_vx = (V(0.3) * v_size));
                        (v_vy = ((-V(0.3)) * v_size));
                    }
                    v_out.invoke(L"push"_k, {record({{L"ch"_k, v_ch}, {L"i"_k, (v_gi++)}, {L"li"_k, v_li}, {L"ci"_k, v_ci}, {L"n"_k, v_arr[L"length"_k]}, {L"x"_k, v_x}, {L"y"_k, (v_y + (v_a / V(2)))}, {L"w"_k, (v_size * v_t[L"f"_k])}, {L"h"_k, v_a}, {L"r90"_k, v_r90}, {L"vx"_k, v_vx}, {L"vy"_k, v_vy}, {L"fs"_k, v_t[L"f"_k]}})});
                    (v_y += (v_a + (v_track * v_size)));
                    return {};
                })});
                return {};
            })});
            (v_out.at(L"W"_k) = ((v_lines[L"length"_k] * v_lead) - (v_lead - v_size)));
            (v_out.at(L"H"_k) = v_maxH);
        }
        (v_out.at(L"N"_k) = v_gi);
        return v_out;
    }));
    bindFormula(v_vAdv, [=](Arguments args24) mutable -> V {
        V v_font = args24[0];
        V v_ch = args24[1];
        V v_size = args24[2];
        return (regex(L"[A-Za-z0-9]", L"").invoke(L"test"_k, {v_ch}) ? (root[L"metrics"_k].invoke(L"adv"_k, {v_font, v_ch}) * v_size) : v_size);
    });
    V v_CJK = regex(L"[\\u3040-\\u30ff\\u3400-\\u9fff\\uf900-\\ufaff\\uac00-\\ud7af]", L"");
    (root.at(L"decoTextKind"_k) = formula([=](Arguments args25) mutable -> V {
        V v_t = args25[0];
        (v_t = string(([&](V t)->V{return bool(t) ? t : L""_v;})(v_t)).invoke(L"trim"_k));
        if(([&](V t)->V{return bool(t) ? t : v_CJK.invoke(L"test"_k, {v_t});})(([&](V t)->V{return bool(t) ? t : V(!regex(L"\\d", L"").invoke(L"test"_k, {v_t}));})(V(!v_t)))){
            return V(nullptr);
        }
        if(([&](V t)->V{return bool(t) ? regex(L"^[A-Za-z]{0,4}[\\s.#]*[\\d:：.;'\"\\s\\/\\-–—+]+[A-Za-z]{0,3}$", L"").invoke(L"test"_k, {v_t}) : t;})(regex(L"\\d{1,2}[:：]\\d{2}", L"").invoke(L"test"_k, {v_t}))){
            return L"time"_v;
        }
        if(([&](V t)->V{return bool(t) ? regex(L"^[A-Za-z#№.\\s\\d\\/\\-–—+×x%:,'°]+$", L"").invoke(L"test"_k, {v_t}) : t;})(V(([&](V t)->V{return bool(t) ? t : list({});})(v_t.invoke(L"match"_k, {regex(L"[A-Za-z]", L"g")}))[L"length"_k] <= V(5)))){
            return L"no"_v;
        }
        return V(nullptr);
    }));
    (root.at(L"hideDecoText"_k) = formula([=](Arguments args26) mutable -> V {
        V v_env = args26[0];
        V v_text = args26[1];
        V v_fx = ([&](V t)->V{return bool(t) ? t : record();})(v_env[L"fx"_k]);
        if(([&](V t)->V{return bool(t) ? V(!v_fx[L"hideTime"_k]) : t;})(V(!v_fx[L"hideNo"_k]))){
            return V(false);
        }
        V v_k = root[L"decoTextKind"_k]({v_text});
        if(([&](V t)->V{return bool(t) ? t : V(!(V(v_k == L"no"_v) ? v_fx[L"hideNo"_k] : v_fx[L"hideTime"_k]));})(V(!v_k))){
            return V(false);
        }
        V v_lyr = (v_env[L"cut"_k] ? string(([&](V t)->V{return bool(t) ? t : L""_v;})(([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"text"_k];})(v_env[L"cut"_k][L"lineText"_k]))) : L""_v);
        return V(!v_lyr.invoke(L"includes"_k, {string(v_text).invoke(L"trim"_k)}));
    }));
    V v_patCache = cache();
    (root.at(L"textPattern"_k) = formula([=](Arguments args27) mutable -> V {
        V v_ctx = args27[0];
        V v_kind = args27[1];
        V v_color = args27[2];
        V v_bg = args27[3];
        V v_size = args27[4];
        V v_scale = args27[5];
        V v_cell = maximum({V(3), round((v_size * (V(v_kind == L"dots"_v) ? V(0.075) : V(0.06))))});
        V v_px = maximum({V(2), round((v_cell * v_scale))});
        V v_key = (((v_kind + v_color) + ([&](V t)->V{return bool(t) ? t : L""_v;})(v_bg)) + v_px);
        V v_cv = v_patCache.invoke(L"get"_k, {v_key});
        if(V(!v_cv)){
            (v_cv = makeCanvas());
            (v_cv.at(L"width"_k) = (v_cv.at(L"height"_k) = v_px));
            V v_x = v_cv.invoke(L"getContext"_k, {L"2d"_v});
            if(v_bg){
                (v_x.at(L"fillStyle"_k) = v_bg);
                v_x.invoke(L"fillRect"_k, {V(0), V(0), v_px, v_px});
            }
            (v_x.at(L"fillStyle"_k) = v_color);
            (v_x.at(L"strokeStyle"_k) = v_color);
            if(V(v_kind == L"dots"_v)){
                v_x.invoke(L"beginPath"_k);
                v_x.invoke(L"arc"_k, {(v_px / V(2)), (v_px / V(2)), (v_px * V(0.34)), V(0), root[L"TAU"_k]});
                v_x.invoke(L"fill"_k);
            }else{
                if(V(v_kind == L"stripes"_v)){
                    (v_x.at(L"lineWidth"_k) = (v_px * V(0.38)));
                    v_x.invoke(L"beginPath"_k);
                    v_x.invoke(L"moveTo"_k, {(-v_px), (v_px * V(2))});
                    v_x.invoke(L"lineTo"_k, {(v_px * V(2)), (-v_px)});
                    v_x.invoke(L"moveTo"_k, {(-v_px), v_px});
                    v_x.invoke(L"lineTo"_k, {v_px, (-v_px)});
                    v_x.invoke(L"moveTo"_k, {V(0), (v_px * V(2))});
                    v_x.invoke(L"lineTo"_k, {(v_px * V(2)), V(0)});
                    v_x.invoke(L"stroke"_k);
                }else{
                    if(V(v_kind == L"hatch"_v)){
                        (v_x.at(L"lineWidth"_k) = maximum({V(1), (v_px * V(0.16))}));
                        v_x.invoke(L"beginPath"_k);
                        v_x.invoke(L"moveTo"_k, {V(0), V(0)});
                        v_x.invoke(L"lineTo"_k, {v_px, v_px});
                        v_x.invoke(L"moveTo"_k, {v_px, V(0)});
                        v_x.invoke(L"lineTo"_k, {V(0), v_px});
                        v_x.invoke(L"stroke"_k);
                    }else{
                        if(V(v_kind == L"grid"_v)){
                            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_px, maximum({V(1), (v_px * V(0.18))})});
                            v_x.invoke(L"fillRect"_k, {V(0), V(0), maximum({V(1), (v_px * V(0.18))}), v_px});
                        }else{
                            v_x.invoke(L"fillRect"_k, {V(0), V(0), v_px, maximum({V(1), (v_px * V(0.45))})});
                        }
                    }
                }
            }
            if(V(v_patCache[L"size"_k] > V(80))){
                v_patCache.invoke(L"clear"_k);
            }
            v_patCache.invoke(L"set"_k, {v_key, v_cv});
        }
        V v_pat = v_ctx.invoke(L"createPattern"_k, {v_cv, L"repeat"_v});
        try{
            if(([&](V t)->V{return bool(t) ? V(v_scale != V(1)) : t;})(v_pat[L"setTransform"_k])){
                v_pat.invoke(L"setTransform"_k, {makeMatrix(V{}).invoke(L"scale"_k, {(V(1) / v_scale)})});
            }
        }catch(const std::exception&){
        }
        return v_pat;
    }));
    (root.at(L"measure"_k) = formula([=](Arguments args28) mutable -> V {
        V v_it = args28[0];
        V v_l = root[L"layoutText"_k]({v_it});
        return record({{L"w"_k, (v_l[L"W"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sx"_k]))}, {L"h"_k, (v_l[L"H"_k] * ([&](V t)->V{return bool(t) ? t : V(1);})(v_it[L"sy"_k]))}, {L"lay"_k, v_l}});
    }));
    (root.at(L"fitSize"_k) = formula([=](Arguments args29) mutable -> V {
        V v_text = args29[0];
        V v_font = args29[1];
        V v_maxW = args29[2];
        V v_maxH = args29[3];
        V v_opt = fallback(args29[4], record());
        V v_probe = assign({record({{L"text"_k, v_text}, {L"font"_k, v_font}, {L"size"_k, V(100)}, {L"track"_k, V(0)}}), v_opt});
        V v_m = root[L"measure"_k]({v_probe});
        V v_k = minimum({(v_maxW / maximum({V(1), v_m[L"w"_k]})), (v_maxH / maximum({V(1), v_m[L"h"_k]}))});
        return (V(100) * v_k);
    }));
}
}
