// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 06_layouts
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_layouts(V root){
    V v_E = root[L"E"_k];
    (root.at(L"mainDraw"_k) = formula([=](Arguments args1) mutable -> V {
        V v_env = args1[0];
        V v_it = args1[1];
        V v_cut = v_env[L"cut"_k];
        (v_it.at(L"seed"_k) = (V((v_it[L"seed"_k]).present()) ? v_it[L"seed"_k] : root[L"h"_k]({v_cut[L"seed"_k], ((v_it[L"mi"_k] | V(0)) + V(1)), V(7)})));
        (v_it.at(L"charFns"_k) = list({}));
        (v_it.at(L"pieceFns"_k) = list({}));
        V v_stagger = ([&](V t)->V{return bool(t) ? t : V(0);})(v_cut[L"stagger"_k]);
        (v_it.at(L"delay"_k) = ((v_it[L"mi"_k] | V(0)) * v_stagger));
        V v_ctx = record({{L"dur"_k, v_cut[L"dur"_k]}, {L"inDur"_k, v_cut[L"inDur"_k]}, {L"outDur"_k, v_cut[L"outDur"_k]}});
        V v_lt0 = v_env[L"lt"_k];
        V v_ltI = (v_lt0 - v_it[L"delay"_k]);
        V v_pIn = root[L"clamp"_k]({(v_ltI / maximum({V(0.01), v_cut[L"inDur"_k]}))});
        V v_outStart = (v_cut[L"dur"_k] - v_cut[L"outDur"_k]);
        V v_pOut = (V(v_cut[L"outDur"_k] > V(0)) ? root[L"clamp"_k]({((v_lt0 - v_outStart) / v_cut[L"outDur"_k])}) : V(0));
        V v_en = ([&](V t)->V{return bool(t) ? t : root[L"ENTER"_k][L"cut"_k];})(root[L"ENTER"_k][([&](V t)->V{return bool(t) ? t : v_cut[L"enter"_k];})(v_it[L"enter"_k])]);
        V v_ex = ([&](V t)->V{return bool(t) ? t : root[L"EXIT"_k][L"cut"_k];})(root[L"EXIT"_k][([&](V t)->V{return bool(t) ? t : v_cut[L"exit"_k];})(v_it[L"exit"_k])]);
        V v_ho = ([&](V t)->V{return bool(t) ? t : root[L"HOLD"_k][L"still"_k];})(root[L"HOLD"_k][([&](V t)->V{return bool(t) ? t : v_cut[L"hold"_k];})(v_it[L"hold"_k])]);
        if(([&](V t)->V{return bool(t) ? root[L"TREAT"_k][v_cut[L"treat"_k]] : t;})(([&](V t)->V{return bool(t) ? root[L"TREAT"_k] : t;})(([&](V t)->V{return bool(t) ? V(!v_it[L"plain"_k]) : t;})(v_cut[L"treat"_k])))){
            try{
                root[L"TREAT"_k][v_cut[L"treat"_k]].invoke(L"apply"_k, {v_env, v_it, ([&](V t)->V{return bool(t) ? t : record();})(v_cut[L"treatP"_k])});
            }catch(const std::exception&){
                V{};
            }
        }
        if(([&](V t)->V{return bool(t) ? V(v_en == root[L"ENTER"_k][L"cut"_k]) : t;})(V(v_ltI < V(0)))){
            return V(nullptr);
        }
        if(([&](V t)->V{return bool(t) ? ([&](V t)->V{return bool(t) ? t : v_en[L"pieces"_k];})(V(v_pIn < V(1))) : t;})(V(v_en != root[L"ENTER"_k][L"cut"_k]))){
            (v_env.at(L"lt"_k) = v_ltI);
            v_en.invoke(L"apply"_k, {v_env, v_it, v_pIn, v_ctx});
            (v_env.at(L"lt"_k) = v_lt0);
        }
        if(([&](V t)->V{return bool(t) ? V(!v_en[L"pieces"_k]) : t;})(V(v_ltI < V(0)))){
            return V(nullptr);
        }
        V v_amt = (root[L"clamp"_k]({((v_ltI - (v_cut[L"inDur"_k] * V(0.85))) / V(0.25))}) * (V(1) - v_pOut));
        if(([&](V t)->V{return bool(t) ? V(!v_it[L"noHold"_k]) : t;})(V(v_amt > V(0)))){
            v_ho.invoke(L"apply"_k, {v_env, v_it, v_amt, v_ctx});
        }
        if(([&](V t)->V{return bool(t) ? V(v_ex != root[L"EXIT"_k][L"cut"_k]) : t;})(V(v_pOut > V(0)))){
            v_ex.invoke(L"apply"_k, {v_env, v_it, v_pOut, v_ctx});
        }
        (v_it.at(L"charFn"_k) = root[L"combineChar"_k]({v_it[L"charFns"_k]}));
        (v_it.at(L"pieceFn"_k) = root[L"combinePiece"_k]({v_it[L"pieceFns"_k]}));
        return root[L"drawFx"_k]({v_env, v_it});
    }));
    (root.at(L"drawFx"_k) = formula([=](Arguments args2) mutable -> V {
        V v_env = args2[0];
        V v_it = args2[1];
        V v_ctx = v_env[L"ctx"_k];
        auto* state_v_bb_1 = pool->make(V{});
        (*state_v_bb_1) = V(nullptr);
        V v_draw = formula([=](Arguments ) mutable -> V {
            if(([&](V t)->V{return bool(t) ? V(v_it[L"streak"_k][L"a"_k] > V(0.01)) : t;})(v_it[L"streak"_k])){
                for(V v_k = v_it[L"streak"_k][L"n"_k]; V(v_k >= V(1)); (v_k--)){
                    verifyBudget();
                    V v_c = assign({record(), v_it, record({{L"x"_k, (v_it[L"x"_k] + (v_it[L"streak"_k][L"dx"_k] * v_k))}, {L"y"_k, (v_it[L"y"_k] + (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"streak"_k][L"dy"_k]) * v_k))}, {L"alpha"_k, ((([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * v_it[L"streak"_k][L"a"_k]) * (V(1) - (v_k / (v_it[L"streak"_k][L"n"_k] + V(1)))))}, {L"pieceFn"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}})});
                    root[L"drawItem"_k]({v_env, v_c});
                }
            }
            if(([&](V t)->V{return bool(t) ? V(v_it[L"echo"_k][L"n"_k] > V(0)) : t;})(v_it[L"echo"_k])){
                V v_E0 = v_it[L"echo"_k];
                for(V v_k = v_E0[L"n"_k]; V(v_k >= V(1)); (v_k--)){
                    verifyBudget();
                    V v_c = assign({record(), v_it, record({{L"x"_k, (v_it[L"x"_k] + (([&](V t)->V{return bool(t) ? t : V(0);})(v_E0[L"dx"_k]) * v_k))}, {L"y"_k, (v_it[L"y"_k] + (([&](V t)->V{return bool(t) ? t : V(0);})(v_E0[L"dy"_k]) * v_k))}, {L"size"_k, (v_it[L"size"_k] * V(std::pow((([&](V t)->V{return bool(t) ? t : V(1);})(v_E0[L"scale"_k])).number(), (v_k).number())))}, {L"rot"_k, (([&](V t)->V{return bool(t) ? t : V(0);})(v_it[L"rot"_k]) + (([&](V t)->V{return bool(t) ? t : V(0);})(v_E0[L"rot"_k]) * v_k))}, {L"alpha"_k, ((([&](V t)->V{return t.present() ? t : V(1);})(v_it[L"alpha"_k]) * ([&](V t)->V{return t.present() ? t : V(0.5);})(v_E0[L"a"_k])) * V(std::pow((([&](V t)->V{return t.present() ? t : V(0.7);})(v_E0[L"decay"_k])).number(), ((v_k - V(1))).number())))}, {L"pieceFn"_k, V(nullptr)}, {L"streak"_k, V(nullptr)}, {L"echo"_k, V(nullptr)}, {L"pre"_k, V(nullptr)}, {L"post"_k, V(nullptr)}, {L"shadow"_k, V(nullptr)}, {L"extrude"_k, V(nullptr)}, {L"pattern"_k, V(nullptr)}, {L"gradient"_k, V(nullptr)}, {L"color"_k, ([&](V t)->V{return bool(t) ? t : v_it[L"color"_k];})(v_E0[L"color"_k])}, {L"_lay"_k, V(nullptr)}, {L"_m"_k, V(nullptr)}})});
                    if(v_E0[L"outline"_k]){
                        assign({v_c, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1), (v_it[L"size"_k] * V(0.012))})}, {L"strokeColor"_k, ([&](V t)->V{return bool(t) ? t : v_it[L"color"_k];})(v_E0[L"color"_k])}})});
                    }
                    root[L"drawItem"_k]({v_env, v_c});
                }
            }
            V v_r = root[L"drawItem"_k]({v_env, v_it});
            if(v_r){
                ((*state_v_bb_1) = v_r);
            }
            return {};
        });
        if(v_it[L"pre"_k]){
            try{
                v_it.invoke(L"pre"_k, {v_env, v_it});
            }catch(const std::exception&){
                V{};
            }
        }
        if(v_it[L"clip"_k]){
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {v_it[L"clip"_k][V(0)], (-v_env[L"H"_k]), (v_it[L"clip"_k][V(1)] - v_it[L"clip"_k][V(0)]), (v_env[L"H"_k] * V(3))});
            v_ctx.invoke(L"clip"_k);
        }
        if(v_it[L"clipY"_k]){
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {(-v_env[L"W"_k]), v_it[L"clipY"_k][V(0)], (v_env[L"W"_k] * V(3)), (v_it[L"clipY"_k][V(1)] - v_it[L"clipY"_k][V(0)])});
            v_ctx.invoke(L"clip"_k);
        }
        if(v_it[L"clipFn"_k]){
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_it.invoke(L"clipFn"_k, {v_ctx, v_env, v_it});
            v_ctx.invoke(L"clip"_k);
        }
        if(v_it[L"vbands"_k]){
            V sourceentry4 = v_it[L"vbands"_k];
            for(V entry4 : sourceentry4.each()){
                verifyBudget();
                V item5 = entry4;
                V v_x0 = item5[0u];
                V v_x1 = item5[1u];
                V v_dy = item5[2u];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {v_x0, ((-v_env[L"H"_k]) * V(2)), (v_x1 - v_x0), (v_env[L"H"_k] * V(5))});
                v_ctx.invoke(L"clip"_k);
                v_ctx.invoke(L"translate"_k, {V(0), v_dy});
                v_draw({});
                v_ctx.invoke(L"restore"_k);
            }
        }else{
            if(v_it[L"bands"_k]){
                V sourceentry6 = v_it[L"bands"_k];
                for(V entry6 : sourceentry6.each()){
                    verifyBudget();
                    V item7 = entry6;
                    V v_y0 = item7[0u];
                    V v_y1 = item7[1u];
                    V v_dx = item7[2u];
                    v_ctx.invoke(L"save"_k);
                    v_ctx.invoke(L"beginPath"_k);
                    v_ctx.invoke(L"rect"_k, {((-v_env[L"W"_k]) * V(2)), v_y0, (v_env[L"W"_k] * V(5)), (v_y1 - v_y0)});
                    v_ctx.invoke(L"clip"_k);
                    v_ctx.invoke(L"translate"_k, {v_dx, V(0)});
                    v_draw({});
                    v_ctx.invoke(L"restore"_k);
                }
                V v_lo = v_it[L"bands"_k][V(0)][V(0)];
                V v_hi = v_it[L"bands"_k][(v_it[L"bands"_k][L"length"_k] - V(1))][V(1)];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"beginPath"_k);
                v_ctx.invoke(L"rect"_k, {((-v_env[L"W"_k]) * V(2)), ((-v_env[L"H"_k]) * V(3)), (v_env[L"W"_k] * V(5)), (v_lo + (v_env[L"H"_k] * V(3)))});
                v_ctx.invoke(L"rect"_k, {((-v_env[L"W"_k]) * V(2)), v_hi, (v_env[L"W"_k] * V(5)), (v_env[L"H"_k] * V(4))});
                v_ctx.invoke(L"clip"_k);
                v_draw({});
                v_ctx.invoke(L"restore"_k);
            }else{
                v_draw({});
            }
        }
        if(v_it[L"clipFn"_k]){
            v_ctx.invoke(L"restore"_k);
        }
        if(v_it[L"clipY"_k]){
            v_ctx.invoke(L"restore"_k);
        }
        if(v_it[L"clip"_k]){
            v_ctx.invoke(L"restore"_k);
        }
        if(v_it[L"post"_k]){
            try{
                v_it.invoke(L"post"_k, {v_env, v_it, (*state_v_bb_1)});
            }catch(const std::exception&){
                V{};
            }
        }
        if(v_it[L"wipeBar"_k]){
            v_env.invoke(L"rect"_k, {(v_it[L"wipeBar"_k][L"x"_k] - maximum({V(4), (v_it[L"size"_k] * V(0.035))})), (v_it[L"y"_k] - (v_it[L"wipeBar"_k][L"h"_k] / V(2))), maximum({V(8), (v_it[L"size"_k] * V(0.07))}), v_it[L"wipeBar"_k][L"h"_k], v_env[L"sc"_k][L"accent"_k], V(1), V(false)});
        }
        if(([&](V t)->V{return bool(t) ? V(v_it[L"cursorAt"_k] >= V(0)) : t;})(V((v_it[L"cursorAt"_k]).present()))){
            V v_m = ([&](V t)->V{return bool(t) ? t : root[L"measure"_k]({v_it});})(v_it[L"_m"_k]);
            V v_blink = (V(v_it[L"cursorAt"_k] >= v_m[L"lay"_k][L"N"_k]) ? V((v_env[L"step"_k] % V(2)) == V(0)) : V(true));
            if(v_blink){
                V v_x;
                if(([&](V t)->V{return bool(t) ? (*state_v_bb_1)[L"boxes"_k][L"length"_k] : t;})((*state_v_bb_1))){
                    V v_last = (*state_v_bb_1)[L"boxes"_k][((*state_v_bb_1)[L"boxes"_k][L"length"_k] - V(1))];
                    (v_x = (((v_it[L"x"_k] + v_last[L"x"_k]) + (v_last[L"w"_k] / V(2))) + (v_it[L"size"_k] * V(0.08))));
                }else{
                    (v_x = (V(v_it[L"align"_k] == L"left"_v) ? v_it[L"x"_k] : (v_it[L"x"_k] - (v_m[L"w"_k] / V(2)))));
                }
                v_env.invoke(L"rect"_k, {v_x, (v_it[L"y"_k] - (v_it[L"size"_k] * V(0.45))), (v_it[L"size"_k] * V(0.5)), (v_it[L"size"_k] * V(0.9)), v_env[L"sc"_k][L"accent"_k], V(1)});
            }
        }
        return (*state_v_bb_1);
    }));
    V v_unionBB = formula([=](Arguments args8) mutable -> V {
        V v_a = args8[0];
        V v_b = args8[1];
        return (V(!v_a) ? v_b : (V(!v_b) ? v_a : record({{L"x0"_k, minimum({v_a[L"x0"_k], v_b[L"x0"_k]})}, {L"y0"_k, minimum({v_a[L"y0"_k], v_b[L"y0"_k]})}, {L"x1"_k, maximum({v_a[L"x1"_k], v_b[L"x1"_k]})}, {L"y1"_k, maximum({v_a[L"y1"_k], v_b[L"y1"_k]})}, {L"boxes"_k, list({})}, {L"cx"_k, ((minimum({v_a[L"x0"_k], v_b[L"x0"_k]}) + maximum({v_a[L"x1"_k], v_b[L"x1"_k]})) / V(2))}, {L"cy"_k, ((minimum({v_a[L"y0"_k], v_b[L"y0"_k]}) + maximum({v_a[L"y1"_k], v_b[L"y1"_k]})) / V(2))}})));
    });
    V v_splitWords = formula([=](Arguments args9) mutable -> V {
        V v_text = args9[0];
        V v_maxPer = args9[1];
        V v_ws = v_text.invoke(L"trim"_k).invoke(L"split"_k, {regex(L"\\s+", L"")});
        V v_n = v_ws[L"length"_k];
        V v_total = ((v_ws.invoke(L"reduce"_k, {formula([&](Arguments args10) mutable -> V {
            V v_a = args10[0];
            V v_w = args10[1];
            return (v_a + flatten({v_w})[L"length"_k]);
        }), V(0)}) + v_n) - V(1));
        V v_nLines = minimum({v_n, V(std::ceil(((v_total / v_maxPer)).number()))});
        if(V(v_nLines <= V(1))){
            return v_ws.invoke(L"join"_k, {L" "_v});
        }
        V v_len = formula([=](Arguments args11) mutable -> V {
            V v_a = args11[0];
            V v_b = args11[1];
            return (v_ws.invoke(L"slice"_k, {v_a, v_b}).invoke(L"reduce"_k, {formula([&](Arguments args12) mutable -> V {
                V v_s = args12[0];
                V v_w = args12[1];
                return (v_s + flatten({v_w})[L"length"_k]);
            }), V(0)}) + ((v_b - v_a) - V(1)));
        });
        V v_ideal = (v_total / v_nLines);
        V v_memo = cache();
        auto* state_v_best_2 = pool->make(V{});
        (*state_v_best_2) = formula([=](Arguments args13) mutable -> V {
            V v_i = args13[0];
            V v_l = args13[1];
            if(V(v_l == V(1))){
                V v_d = (v_len({v_i, v_n}) - v_ideal);
                return record({{L"c"_k, (v_d * v_d)}, {L"cuts"_k, list({})}});
            }
            V v_key = ((v_i + L","_v) + v_l);
            if(v_memo.invoke(L"has"_k, {v_key})){
                return v_memo.invoke(L"get"_k, {v_key});
            }
            V v_r = record({{L"c"_k, V(INFINITY)}, {L"cuts"_k, list({})}});
            for(V v_j = (v_i + V(1)); V(v_j <= ((v_n - v_l) + V(1))); (v_j++)){
                verifyBudget();
                V v_d = (v_len({v_i, v_j}) - v_ideal);
                V v_sub = (*state_v_best_2)({v_j, (v_l - V(1))});
                V v_c = ((v_d * v_d) + v_sub[L"c"_k]);
                if(V(v_c < v_r[L"c"_k])){
                    (v_r = record({{L"c"_k, v_c}, {L"cuts"_k, flatten({list({v_j}), v_sub[L"cuts"_k]})}}));
                }
            }
            v_memo.invoke(L"set"_k, {v_key, v_r});
            return v_r;
        });
        V v_cuts = flatten({list({V(0)}), (*state_v_best_2)({V(0), v_nLines})[L"cuts"_k], list({v_n})});
        V v_out = list({});
        for(V v_k = V(0); V(v_k < (v_cuts[L"length"_k] - V(1))); (v_k++)){
            verifyBudget();
            v_out.invoke(L"push"_k, {v_ws.invoke(L"slice"_k, {v_cuts[v_k], v_cuts[(v_k + V(1))]}).invoke(L"join"_k, {L" "_v})});
        }
        return v_out.invoke(L"join"_k, {L"\n"_v});
    });
    V v_LATINCH = regex(L"[A-Za-zÀ-ɏ0-9가-힯]", L"");
    (root.at(L"splitLines"_k) = formula([=](Arguments args14) mutable -> V {
        V v_text = args14[0];
        V v_maxPer = args14[1];
        V v_arr = flatten({v_text});
        if(V(v_arr[L"length"_k] <= v_maxPer)){
            return v_text;
        }
        if(([&](V t)->V{return bool(t) ? root[L"isLatinText"_k]({v_text}) : t;})(root[L"isLatinText"_k])){
            return (regex(L"\\s", L"").invoke(L"test"_k, {v_text.invoke(L"trim"_k)}) ? v_splitWords({v_text, v_maxPer}) : v_text);
        }
        V v_nLines = V(std::ceil(((v_arr[L"length"_k] / v_maxPer)).number()));
        V v_per = (v_arr[L"length"_k] / v_nLines);
        V v_out = list({});
        V v_start = V(0);
        for(V v_l = V(1); V(v_l < v_nLines); (v_l++)){
            verifyBudget();
            V v_target = round((v_per * v_l));
            V v_best = v_target;
            V v_bestScore = (-V(INFINITY));
            for(V v_k = maximum({(v_start + V(1)), (v_target - V(3))}); V(v_k <= minimum({(v_arr[L"length"_k] - V(1)), (v_target + V(3))})); (v_k++)){
                verifyBudget();
                V v_a = v_arr[(v_k - V(1))];
                V v_b = v_arr[v_k];
                V v_s = (V(3) - V(std::abs(((v_k - v_target)).number())));
                if(([&](V t)->V{return bool(t) ? V(!root[L"isHira"_k]({v_b})) : t;})(root[L"isHira"_k]({v_a}))){
                    (v_s += V(3));
                }
                V v_opens = root[L"opensAt"_k]({v_arr, (v_k - V(1))});
                if(([&](V t)->V{return bool(t) ? t : V(v_a == L"　"_v);})(([&](V t)->V{return bool(t) ? t : V(v_a == L" "_v);})(([&](V t)->V{return bool(t) ? V(!v_opens) : t;})(root[L"isPunct"_k]({v_a}))))){
                    (v_s += V(5));
                }
                if(v_opens){
                    (v_s -= V(8));
                }
                if(root[L"noStartAt"_k]({v_arr, v_k})){
                    (v_s -= V(8));
                }
                if(([&](V t)->V{return bool(t) ? v_LATINCH.invoke(L"test"_k, {v_b}) : t;})(v_LATINCH.invoke(L"test"_k, {v_a}))){
                    (v_s -= V(4));
                }
                if(([&](V t)->V{return bool(t) ? t : L"ーっ、。"_v.invoke(L"includes"_k, {v_b});})(root[L"isSmallKana"_k]({v_b}))){
                    (v_s -= V(6));
                }
                if(V(v_s > v_bestScore)){
                    (v_bestScore = v_s);
                    (v_best = v_k);
                }
            }
            v_out.invoke(L"push"_k, {v_arr.invoke(L"slice"_k, {v_start, v_best}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k)});
            (v_start = v_best);
        }
        v_out.invoke(L"push"_k, {v_arr.invoke(L"slice"_k, {v_start}).invoke(L"join"_k, {L""_v}).invoke(L"trim"_k)});
        return v_out.invoke(L"join"_k, {L"\n"_v});
    }));
    V v_glyphCount = formula([=](Arguments args15) mutable -> V {
        V v_t = args15[0];
        return flatten({v_t.invoke(L"replace"_k, {regex(L"\\s", L"g"), L""_v})})[L"length"_k];
    });
    V v_fontsOf = formula([=](Arguments args16) mutable -> V {
        V v_st = args16[0];
        V v_roles = args16[1];
        V v_f = v_roles.invoke(L"flatMap"_k, {formula([&](Arguments args17) mutable -> V {
            V v_r = args17[0];
            return ([&](V t)->V{return bool(t) ? t : list({});})(v_st[L"fonts"_k][v_r]);
        })}).invoke(L"filter"_k, {formula([&](Arguments args18) mutable -> V {
            V v_k = args18[0];
            return root[L"FONTS"_k][v_k];
        })});
        return (v_f[L"length"_k] ? v_f : ([&](V t)->V{return bool(t) ? t : list({L"gothic_black"_v});})(v_st[L"fonts"_k][L"display"_k]));
    });
    (root.at(L"glyphCount"_k) = v_glyphCount);
    (root.at(L"fontsOf"_k) = v_fontsOf);
    (root.at(L"unionBB"_k) = v_unionBB);
    (root.at(L"centerBB"_k) = formula([=](Arguments args19) mutable -> V {
        V v_env = args19[0];
        V v_bb = args19[1];
        return ([&](V t)->V{return bool(t) ? t : record({{L"x0"_k, (v_env[L"W"_k] * V(0.35))}, {L"x1"_k, (v_env[L"W"_k] * V(0.65))}, {L"y0"_k, (v_env[L"H"_k] * V(0.4))}, {L"y1"_k, (v_env[L"H"_k] * V(0.6))}, {L"cx"_k, (v_env[L"W"_k] / V(2))}, {L"cy"_k, (v_env[L"H"_k] / V(2))}, {L"boxes"_k, list({})}});})(v_bb);
    }));
    (root.at(L"LAYOUTS"_k) = record({{L"center"_k, record({
        {L"name"_k, L"中央"_v},
        {L"fits"_k, formula([=](Arguments args20) mutable -> V {
            V v_n = args20[0];
            return V(true);
        })},
        {L"plan"_k, formula([=](Arguments args21) mutable -> V {
            V v_rng = args21[0];
            V v_cut = args21[1];
            V v_st = args21[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, (v_rng.invoke(L"chance"_k, {V(0.7)}) ? list({L"display"_v}) : list({L"serif"_v}))})})}, {L"sx"_k, v_rng.invoke(L"pick"_k, {list({V(1), V(1), V(1), V(1.25), V(1.45), V(0.78)})})}, {L"track"_k, v_rng.invoke(L"range"_k, {V(0.02), V(0.14)})}, {L"sub"_k, v_rng.invoke(L"chance"_k, {V(0.45)})}, {L"under"_k, v_rng.invoke(L"chance"_k, {V(0.3)})}, {L"accent"_k, v_rng.invoke(L"chance"_k, {V(0.18)})}, {L"ox"_k, v_rng.invoke(L"range"_k, {(-V(0.05)), V(0.05)})}, {L"oy"_k, v_rng.invoke(L"range"_k, {(-V(0.06)), V(0.06)})}});
        })},
        {L"render"_k, formula([=](Arguments args22) mutable -> V {
            V v_env = args22[0];
            V item23 = v_env;
            V v_W = item23[L"W"_k];
            V v_H = item23[L"H"_k];
            V v_sc = item23[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = root[L"splitLines"_k]({v_env[L"cut"_k][L"text"_k], (V(v_W < v_H) ? V(5) : V(11))});
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_W * V(0.84)), (v_H * V(0.5)), record({{L"sx"_k, v_P[L"sx"_k]}, {L"track"_k, v_P[L"track"_k]}, {L"lead"_k, V(1.2)}})}), (v_H * V(0.33))});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + (v_P[L"ox"_k] * v_W))}, {L"y"_k, ((v_H / V(2)) + (v_P[L"oy"_k] * v_H))}, {L"sx"_k, v_P[L"sx"_k]}, {L"track"_k, v_P[L"track"_k]}, {L"lead"_k, V(1.2)}, {L"color"_k, (v_P[L"accent"_k] ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}})});
            if(([&](V t)->V{return bool(t) ? V(v_env[L"cut"_k][L"lineText"_k] != v_env[L"cut"_k][L"text"_k]) : t;})(([&](V t)->V{return bool(t) ? v_P[L"sub"_k] : t;})(v_bb))){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_env[L"cut"_k][L"lineText"_k]}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, root[L"clamp"_k]({(v_H * V(0.026)), V(16), V(34)})}, {L"x"_k, ((v_W / V(2)) + (v_P[L"ox"_k] * v_W))}, {L"y"_k, (v_bb[L"y1"_k] + (v_H * V(0.07)))}, {L"track"_k, V(0.22)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_E[L"outCubic"_k]({v_env[L"pIn"_k]})}, {L"ghost"_k, V(false)}})});
            }
            if(([&](V t)->V{return bool(t) ? v_P[L"under"_k] : t;})(v_bb)){
                V v_e = v_E[L"outExpo"_k]({((v_env[L"pIn"_k] * V(1.2)) - V(0.2))});
                V v_o = v_E[L"inCubic"_k]({v_env[L"pOut"_k]});
                if(([&](V t)->V{return bool(t) ? V(v_o < V(1)) : t;})(V(v_e > V(0)))){
                    v_env.invoke(L"line"_k, {list({list({root[L"lerp"_k]({v_bb[L"x0"_k], v_bb[L"x1"_k], v_o}), (v_bb[L"y1"_k] + (v_size * V(0.14)))}), list({root[L"lerp"_k]({v_bb[L"x0"_k], v_bb[L"x1"_k], v_e}), (v_bb[L"y1"_k] + (v_size * V(0.14)))})}), v_sc[L"accent"_k], maximum({V(2), (v_size * V(0.03))}), V(1)});
                }
            }
            return v_bb;
        })}
    })}, {L"mixed"_k, record({
        {L"name"_k, L"大小ミックス"_v},
        {L"fits"_k, formula([=](Arguments args24) mutable -> V {
            V v_n = args24[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args25) mutable -> V {
            V v_rng = args25[0];
            V v_cut = args25[1];
            V v_st = args25[2];
            return record({{L"fontBig"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fontSmall"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v})})})}, {L"mode"_k, v_rng.invoke(L"pick"_k, {list({L"line"_v, L"stair"_v, L"line"_v, L"wave"_v})})}, {L"rotAmp"_k, v_rng.invoke(L"range"_k, {V(2), V(10)})}, {L"smallK"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.6)})}, {L"accentIdx"_k, v_rng.invoke(L"int"_k, {V(0), V(20)})}});
        })},
        {L"render"_k, formula([=](Arguments args26) mutable -> V {
            V v_env = args26[0];
            V item27 = v_env;
            V v_W = item27[L"W"_k];
            V v_H = item27[L"H"_k];
            V v_sc = item27[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_src = v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v});
            V v_latin = ([&](V t)->V{return bool(t) ? v_src.invoke(L"includes"_k, {L" "_v}) : t;})(root[L"isLatinText"_k]({v_src}));
            V v_rowChars;
            if(v_latin){
                V v_len = flatten({v_src})[L"length"_k];
                (v_rowChars = (V(v_len > V(9)) ? root[L"splitLines"_k]({v_src, V(std::ceil(((v_len / (V(v_len > V(30)) ? V(3) : V(2)))).number()))}) : v_src).invoke(L"split"_k, {L"\n"_v}).invoke(L"map"_k, {formula([&](Arguments args28) mutable -> V {
                    V v_r = args28[0];
                    return flatten({v_r});
                })}));
            }else{
                V v_chars = flatten({v_src.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})});
                V v_perRow = V(std::ceil(((v_chars[L"length"_k] / (V(v_chars[L"length"_k] > V(9)) ? V(2) : V(1)))).number()));
                (v_rowChars = (V(v_chars[L"length"_k] > V(9)) ? list({v_chars.invoke(L"slice"_k, {V(0), v_perRow}), v_chars.invoke(L"slice"_k, {v_perRow})}) : list({v_chars})));
            }
            V v_rows = v_rowChars[L"length"_k];
            V v_n = v_rowChars.invoke(L"reduce"_k, {formula([&](Arguments args29) mutable -> V {
                V v_s = args29[0];
                V v_r = args29[1];
                return (v_s + v_r[L"length"_k]);
            }), V(0)});
            V v_item = formula([=](Arguments args30) mutable -> V {
                V v_ch = args30[0];
                V v_i = args30[1];
                if(V(v_ch == L" "_v)){
                    return record({{L"ch"_k, v_ch}, {L"k"_k, V(0.8)}, {L"font"_k, v_P[L"fontBig"_k]}, {L"w"_k, V(0.26)}});
                }
                V v_k = (root[L"isKanji"_k]({v_ch}) ? V(1) : (root[L"isKata"_k]({v_ch}) ? V(0.88) : (root[L"isLatin"_k]({v_ch}) ? V(0.8) : (root[L"isPunct"_k]({v_ch}) ? V(0.42) : (v_P[L"smallK"_k] + (root[L"r"_k]({v_env[L"cut"_k][L"seed"_k], v_i, V(3)}) * V(0.14)))))));
                if(root[L"isSmallKana"_k]({v_ch})){
                    (v_k *= V(0.8));
                }
                V v_font = (([&](V t)->V{return bool(t) ? t : root[L"isKata"_k]({v_ch});})(root[L"isKanji"_k]({v_ch})) ? v_P[L"fontBig"_k] : (V(root[L"r"_k]({v_env[L"cut"_k][L"seed"_k], v_i, V(4)}) < V(0.55)) ? v_P[L"fontSmall"_k] : v_P[L"fontBig"_k]));
                return record({{L"ch"_k, v_ch}, {L"k"_k, v_k}, {L"font"_k, v_font}, {L"w"_k, ((root[L"metrics"_k].invoke(L"adv"_k, {v_font, v_ch}) * v_k) * V(0.96))}});
            });
            V v_bbAll = V(nullptr);
            V v_first = V(0);
            for(V v_r = V(0); V(v_r < v_rows); (v_r++)){
                verifyBudget();
                V v_at = v_first;
                (v_first += v_rowChars[v_r][L"length"_k]);
                V v_row = v_rowChars[v_r].invoke(L"map"_k, {formula([&](Arguments args31) mutable -> V {
                    V v_ch = args31[0];
                    V v_j = args31[1];
                    return v_item({v_ch, (v_at + v_j)});
                })});
                V v_sumW = v_row.invoke(L"reduce"_k, {formula([&](Arguments args32) mutable -> V {
                    V v_s = args32[0];
                    V v_c = args32[1];
                    return (v_s + v_c[L"w"_k]);
                }), V(0)});
                if(V(!v_sumW)){
                    continue;
                }
                V v_base = minimum({((v_W * V(0.86)) / v_sumW), (v_H * (V(v_rows > V(2)) ? V(0.24) : (V(v_rows > V(1)) ? V(0.3) : V(0.4))))});
                V v_x = ((v_W / V(2)) - ((v_sumW * v_base) / V(2)));
                V v_baseline = (((v_H / V(2)) + (v_base * V(0.38))) + (((v_r - ((v_rows - V(1)) / V(2))) * v_base) * V(1.05)));
                v_row.invoke(L"forEach"_k, {formula([&](Arguments args33) mutable -> V {
                    V v_c = args33[0];
                    V v_j = args33[1];
                    V v_i = (v_at + v_j);
                    if(V(v_c[L"ch"_k] == L" "_v)){
                        (v_x += (v_c[L"w"_k] * v_base));
                        return V{};
                    }
                    V v_size = (v_c[L"k"_k] * v_base);
                    V v_y = ((v_baseline - (v_size / V(2))) + ((root[L"rs"_k]({v_env[L"cut"_k][L"seed"_k], v_i, V(5)}) * v_base) * V(0.06)));
                    if(V(v_P[L"mode"_k] == L"stair"_v)){
                        (v_y += (((v_j - ((v_row[L"length"_k] - V(1)) / V(2))) * v_base) * V(0.12)));
                    }
                    if(V(v_P[L"mode"_k] == L"wave"_v)){
                        (v_y += ((V(std::sin(((v_j * V(1.1))).number())) * v_base) * V(0.1)));
                    }
                    V v_it = record({{L"text"_k, v_c[L"ch"_k]}, {L"font"_k, v_c[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_x + ((v_c[L"w"_k] * v_base) / V(2)))}, {L"y"_k, v_y}, {L"rot"_k, (root[L"rs"_k]({v_env[L"cut"_k][L"seed"_k], v_i, V(6)}) * v_P[L"rotAmp"_k])}, {L"color"_k, (([&](V t)->V{return bool(t) ? V(!root[L"isKanji"_k]({v_c[L"ch"_k]})) : t;})(V(v_i == (v_P[L"accentIdx"_k] % v_n))) ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"mi"_k, v_i}});
                    (v_bbAll = v_unionBB({v_bbAll, root[L"mainDraw"_k]({v_env, v_it})}));
                    (v_x += (v_c[L"w"_k] * v_base));
                    return {};
                })});
            }
            return v_bbAll;
        })}
    })}, {L"vcols"_k, record({
        {L"name"_k, L"縦書き"_v},
        {L"fits"_k, formula([=](Arguments args34) mutable -> V {
            V v_n = args34[0];
            return V(v_n <= V(18));
        })},
        {L"plan"_k, formula([=](Arguments args35) mutable -> V {
            V v_rng = args35[0];
            V v_cut = args35[1];
            V v_st = args35[2];
            V v_n = v_glyphCount({v_cut[L"text"_k]});
            V v_variant = (V(v_n <= V(5)) ? v_rng.invoke(L"pick"_k, {list({L"repeat"_v, L"repeat"_v, L"split"_v})}) : (V(v_n <= V(9)) ? v_rng.invoke(L"pick"_k, {list({L"split"_v, L"repeat"_v})}) : L"split"_v));
            return record({{L"variant"_k, v_variant}, {L"cols"_k, (V(v_n <= V(4)) ? v_rng.invoke(L"pick"_k, {list({V(3), V(5), V(5)})}) : V(3))}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"serif"_v, L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"same"_v, L"outline"_v, L"dim"_v})})}, {L"perCol"_k, v_rng.invoke(L"int"_k, {V(3), V(6)})}});
        })},
        {L"render"_k, formula([=](Arguments args36) mutable -> V {
            V v_env = args36[0];
            V item37 = v_env;
            V v_W = item37[L"W"_k];
            V v_H = item37[L"H"_k];
            V v_sc = item37[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = v_env[L"cut"_k][L"text"_k].invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_n = v_glyphCount({v_text});
            if(([&](V t)->V{return bool(t) ? V(v_n <= V(9)) : t;})(V(v_P[L"variant"_k] == L"repeat"_v))){
                V v_cols = v_P[L"cols"_k];
                V v_size = minimum({((v_H * V(0.8)) / (v_n * V(1.04))), ((v_W * V(0.86)) / (v_cols * V(1.75)))});
                V v_bb = V(nullptr);
                V v_mid = ((v_cols - V(1)) / V(2));
                for(V v_i = V(0); V(v_i < v_cols); (v_i++)){
                    verifyBudget();
                    V v_side = V(v_i != round(v_mid));
                    V v_it = record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + (((v_i - v_mid) * v_size) * V(1.75)))}, {L"y"_k, (v_H / V(2))}, {L"vertical"_k, V(true)}, {L"track"_k, V(0.04)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (V(std::abs(((v_i - v_mid)).number())) * V(2))}});
                    if(([&](V t)->V{return bool(t) ? V(v_P[L"side"_k] == L"outline"_v) : t;})(v_side)){
                        (v_it.at(L"fill"_k) = V(false));
                        (v_it.at(L"stroke"_k) = maximum({V(1.2), (v_size * V(0.012))}));
                    }
                    if(([&](V t)->V{return bool(t) ? V(v_P[L"side"_k] == L"dim"_v) : t;})(v_side)){
                        (v_it.at(L"alpha"_k) = V(0.38));
                    }
                    V v_r = root[L"mainDraw"_k]({v_env, v_it});
                    if(V(!v_side)){
                        (v_bb = v_r);
                    }
                }
                return v_bb;
            }
            V v_per = maximum({V(2), minimum({(v_P[L"perCol"_k] + V(1)), V(std::ceil(((v_n / V(std::ceil(((v_n / V(7))).number())))).number()))})});
            V v_colsArr = list({});
            V v_arr = flatten({v_text});
            for(V v_i = V(0); V(v_i < v_arr[L"length"_k]); (v_i += v_per)){
                verifyBudget();
                v_colsArr.invoke(L"push"_k, {v_arr.invoke(L"slice"_k, {v_i, (v_i + v_per)}).invoke(L"join"_k, {L""_v})});
            }
            V v_t2 = v_colsArr.invoke(L"join"_k, {L"\n"_v});
            V v_size = minimum({((v_H * V(0.78)) / (v_per * V(1.03))), ((v_W * V(0.8)) / (v_colsArr[L"length"_k] * V(1.4)))});
            V v_colH = ((v_per * v_size) * V(1.03));
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_t2}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_H / V(2)) - (v_colH / V(2)))}, {L"vertical"_k, V(true)}, {L"lead"_k, V(1.4)}, {L"align"_k, L"left"_v}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    })}, {L"marquee"_k, record({
        {L"name"_k, L"流れる帯"_v},
        {L"fits"_k, formula([=](Arguments args38) mutable -> V {
            V v_n = args38[0];
            return V(v_n <= V(12));
        })},
        {L"plan"_k, formula([=](Arguments args39) mutable -> V {
            V v_rng = args39[0];
            V v_cut = args39[1];
            V v_st = args39[2];
            return record({{L"rows"_k, v_rng.invoke(L"pick"_k, {list({V(2), V(4), V(4), V(2)})})}, {L"rowStyle"_k, v_rng.invoke(L"pick"_k, {list({L"outline"_v, L"dim"_v, L"box"_v})})}, {L"speed"_k, v_rng.invoke(L"range"_k, {V(0.5), V(1.2)})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"sx"_k, v_rng.invoke(L"pick"_k, {list({V(1.25), V(1.45), V(1.6)})})}});
        })},
        {L"render"_k, formula([=](Arguments args40) mutable -> V {
            V v_env = args40[0];
            V item41 = v_env;
            V v_W = item41[L"W"_k];
            V v_H = item41[L"H"_k];
            V v_sc = item41[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = v_env[L"cut"_k][L"text"_k];
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_W * V(0.84)), (v_H * V(0.3)), record({{L"sx"_k, v_P[L"sx"_k]}, {L"track"_k, V(0.05)}})}), (v_H * V(0.3))});
            V v_rs = (v_size * V(0.42));
            V v_lb = v_env[L"ltb"_k];
            V v_unit = (v_text + L"　"_v);
            V v_period = (root[L"measure"_k]({record({{L"text"_k, v_unit}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_rs}, {L"sx"_k, v_P[L"sx"_k]}, {L"track"_k, V(0.05)}})})[L"w"_k] + (v_rs * V(0.05)));
            V v_reps = (V(std::ceil((((v_W * V(2.4)) / v_period)).number())) + V(1));
            V v_ys = (V(v_P[L"rows"_k] == V(2)) ? list({(-V(1)), V(1)}) : list({(-V(2)), (-V(1)), V(1), V(2)}));
            v_ys.invoke(L"forEach"_k, {formula([&](Arguments args42) mutable -> V {
                V v_k = args42[0];
                V v_r = args42[1];
                V v_y = (((v_H / V(2)) + (sign(v_k) * ((v_size * V(0.5)) + (v_rs * V(0.95))))) + ((((V(std::abs((v_k).number())) - V(1)) * sign(v_k)) * v_rs) * V(1.25)));
                V v_a = root[L"clamp"_k]({((v_lb - (V(std::abs((v_k).number())) * V(0.05))) / V(0.12))});
                if(V(v_a <= V(0))){
                    return V{};
                }
                V v_dir = ((v_r % V(2)) ? V(1) : (-V(1)));
                V v_off = (((((((((v_lb * v_P[L"speed"_k]) * v_W) * V(0.22)) * v_dir) + ((v_r * v_period) * V(0.37))) % v_period) + v_period) % v_period) - (v_period / V(2)));
                V v_row = record({{L"text"_k, v_unit.invoke(L"repeat"_k, {v_reps})}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_rs}, {L"sx"_k, v_P[L"sx"_k]}, {L"track"_k, V(0.05)}, {L"x"_k, ((v_W / V(2)) + v_off)}, {L"y"_k, v_y}, {L"ghost"_k, V(false)}, {L"alpha"_k, v_a}});
                if(V(v_P[L"rowStyle"_k] == L"outline"_v)){
                    assign({v_row, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.2), (v_rs * V(0.02))})}, {L"strokeColor"_k, v_sc[L"fg"_k]}, {L"alpha"_k, (v_a * V(0.9))}})});
                }else{
                    if(V(v_P[L"rowStyle"_k] == L"dim"_v)){
                        assign({v_row, record({{L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_a * V(0.35))}})});
                    }else{
                        v_env.invoke(L"rect"_k, {(-V(10)), (v_y - (v_rs * V(0.62))), (v_W + V(20)), (v_rs * V(1.24)), v_sc[L"ink"_k], v_a, V(false)});
                        assign({v_row, record({{L"color"_k, v_sc[L"bg"_k]}})});
                    }
                }
                v_env.invoke(L"draw"_k, {v_row});
                return {};
            })});
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"sx"_k, v_P[L"sx"_k]}, {L"track"_k, V(0.05)}, {L"color"_k, v_sc[L"fg"_k]}})});
        })}
    })}, {L"tile"_k, record({
        {L"name"_k, L"敷き詰め"_v},
        {L"fits"_k, formula([=](Arguments args43) mutable -> V {
            V v_n = args43[0];
            return V(v_n <= V(12));
        })},
        {L"plan"_k, formula([=](Arguments args44) mutable -> V {
            V v_rng = args44[0];
            V v_cut = args44[1];
            V v_st = args44[2];
            return record({{L"unit"_k, v_rng.invoke(L"pick"_k, {list({L"chunk"_v, L"line"_v, L"chunk"_v})})}, {L"knock"_k, v_rng.invoke(L"pick"_k, {list({L"stroke"_v, L"box"_v})})}, {L"flicker"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"tileFont"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"body"_v, L"display"_v})})})}, {L"rowsN"_k, v_rng.invoke(L"pick"_k, {list({V(12), V(14), V(16), V(18)})})}});
        })},
        {L"render"_k, formula([=](Arguments args45) mutable -> V {
            V v_env = args45[0];
            V item46 = v_env;
            V v_W = item46[L"W"_k];
            V v_H = item46[L"H"_k];
            V v_sc = item46[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = v_env[L"cut"_k][L"text"_k];
            V v_lb = v_env[L"ltb"_k];
            V v_unitText = ((V(v_P[L"unit"_k] == L"line"_v) ? v_env[L"cut"_k][L"lineText"_k] : v_text) + L"　"_v);
            V v_rowH = (v_H / v_P[L"rowsN"_k]);
            V v_ts = (v_rowH * V(0.72));
            V v_period = root[L"measure"_k]({record({{L"text"_k, v_unitText}, {L"font"_k, v_P[L"tileFont"_k]}, {L"size"_k, v_ts}, {L"track"_k, V(0.02)}})})[L"w"_k];
            V v_reps = (V(std::ceil((((v_W * V(1.6)) / v_period)).number())) + V(2));
            for(V v_r = V(0); V(v_r <= v_P[L"rowsN"_k]); (v_r++)){
                verifyBudget();
                V v_ap = ((root[L"r"_k]({v_env[L"cut"_k][L"seed"_k], v_r, V(91)}) * v_env[L"cut"_k][L"inDur"_k]) * V(1.6));
                if(V(v_lb < v_ap)){
                    continue;
                }
                if(([&](V t)->V{return bool(t) ? V(root[L"r"_k]({v_env[L"cut"_k][L"seed"_k], v_env[L"step"_k], v_r, V(92)}) < V(0.16)) : t;})(v_P[L"flicker"_k])){
                    continue;
                }
                V v_dir = ((v_r % V(2)) ? V(1) : (-V(1)));
                V v_off = (((((((v_r % V(2)) * v_period) * V(0.5)) + ((v_lb * V(26)) * v_dir)) % v_period) + v_period) % v_period);
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_unitText.invoke(L"repeat"_k, {v_reps})}, {L"font"_k, v_P[L"tileFont"_k]}, {L"size"_k, v_ts}, {L"track"_k, V(0.02)}, {L"align"_k, L"left"_v}, {L"x"_k, (((-v_period) + v_off) - (v_period * V(0.5)))}, {L"y"_k, ((v_r + V(0.5)) * v_rowH)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (V(0.42) * root[L"clamp"_k]({((v_lb - v_ap) / V(0.1))}))}, {L"ghost"_k, V(false)}})});
            }
            V v_mt = (V(v_W < v_H) ? root[L"splitLines"_k]({v_text, V(5)}) : v_text);
            V v_size = minimum({root[L"fitSize"_k]({v_mt, v_P[L"font"_k], (v_W * V(0.8)), (v_H * V(0.34)), record({{L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}})}), (v_H * V(0.3))});
            V v_it = record({{L"text"_k, v_mt}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.04)}, {L"lead"_k, V(1.15)}, {L"color"_k, v_sc[L"fg"_k]}});
            if(V(v_P[L"knock"_k] == L"box"_v)){
                V v_m = root[L"measure"_k]({v_it});
                V v_e = v_E[L"outExpo"_k]({(v_env[L"pIn"_k] * V(1.4))});
                v_env.invoke(L"rect"_k, {((v_W / V(2)) - (((v_m[L"w"_k] / V(2)) + (v_size * V(0.35))) * v_e)), (((v_H / V(2)) - (v_m[L"h"_k] / V(2))) - (v_size * V(0.28))), ((v_m[L"w"_k] + (v_size * V(0.7))) * v_e), (v_m[L"h"_k] + (v_size * V(0.56))), v_sc[L"bg"_k], V(1), V(false)});
            }else{
                root[L"mainDraw"_k]({v_env, assign({record(), v_it, record({{L"fill"_k, V(false)}, {L"stroke"_k, (v_size * V(0.16))}, {L"strokeColor"_k, v_sc[L"bg"_k]}, {L"ghost"_k, V(false)}})})});
            }
            return root[L"mainDraw"_k]({v_env, v_it});
        })}
    })}, {L"scatter"_k, record({
        {L"name"_k, L"散らし"_v},
        {L"fits"_k, formula([=](Arguments args47) mutable -> V {
            V v_n = args47[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(14)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args48) mutable -> V {
            V v_rng = args48[0];
            V v_cut = args48[1];
            V v_st = args48[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"fontB"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"extras"_k, v_rng.invoke(L"chance"_k, {V(0.65)})}});
        })},
        {L"render"_k, formula([=](Arguments args49) mutable -> V {
            V v_env = args49[0];
            V item50 = v_env;
            V v_W = item50[L"W"_k];
            V v_H = item50[L"H"_k];
            V v_sc = item50[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_s = v_env[L"cut"_k][L"seed"_k];
            V v_chars = flatten({v_env[L"cut"_k][L"text"_k].invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})});
            V v_n = v_chars[L"length"_k];
            if(v_P[L"extras"_k]){
                for(V v_k = V(0); V(v_k < V(9)); (v_k++)){
                    verifyBudget();
                    V v_ap = ((root[L"r"_k]({v_s, v_k, V(81)}) * v_env[L"cut"_k][L"dur"_k]) * V(0.5));
                    if(V(v_env[L"ltb"_k] < v_ap)){
                        continue;
                    }
                    V v_top = V(root[L"r"_k]({v_s, v_k, V(82)}) < V(0.5));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_env[L"cut"_k][L"text"_k]}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, root[L"rr"_k]({(v_H * V(0.022)), (v_H * V(0.045)), v_s, v_k, V(83)})}, {L"x"_k, root[L"rr"_k]({(v_W * V(0.08)), (v_W * V(0.92)), v_s, v_k, V(84)})}, {L"y"_k, (v_top ? root[L"rr"_k]({(v_H * V(0.08)), (v_H * V(0.26)), v_s, v_k, V(85)}) : root[L"rr"_k]({(v_H * V(0.74)), (v_H * V(0.92)), v_s, v_k, V(85)}))}, {L"rot"_k, (root[L"rs"_k]({v_s, v_k, V(86)}) * V(18))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, V(0.75)}, {L"ghost"_k, V(false)}})});
                }
            }
            V v_base = minimum({(v_H * V(0.3)), (((v_W * V(0.9)) / v_n) * V(1.15))});
            V v_bb = V(nullptr);
            v_chars.invoke(L"forEach"_k, {formula([&](Arguments args51) mutable -> V {
                V v_ch = args51[0];
                V v_i = args51[1];
                V v_x = ((v_W * (V(0.1) + ((V(0.8) * (v_i + V(0.5))) / v_n))) + ((root[L"rs"_k]({v_s, v_i, V(71)}) * v_W) * V(0.035)));
                V v_y = ((v_H / V(2)) + ((root[L"rs"_k]({v_s, v_i, V(72)}) * v_H) * V(0.18)));
                V v_k = (V(0.62) + ((root[L"r"_k]({v_s, v_i, V(73)}) * V(0.85)) * (root[L"isKanji"_k]({v_ch}) ? V(1) : V(0.7))));
                (v_bb = v_unionBB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, (V((v_i % V(3)) == V(1)) ? v_P[L"fontB"_k] : v_P[L"font"_k])}, {L"size"_k, (v_base * v_k)}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, (root[L"rs"_k]({v_s, v_i, V(74)}) * V(24))}, {L"color"_k, (V(root[L"r"_k]({v_s, v_i, V(75)}) < V(0.15)) ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"mi"_k, v_i}})})}));
                return {};
            })});
            return v_bb;
        })}
    })}, {L"ring"_k, record({
        {L"name"_k, L"円環"_v},
        {L"fits"_k, formula([=](Arguments args52) mutable -> V {
            V v_n = args52[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args53) mutable -> V {
            V v_rng = args53[0];
            V v_cut = args53[1];
            V v_st = args53[2];
            return record({{L"orient"_k, v_rng.invoke(L"pick"_k, {list({L"tangent"_v, L"tangent"_v, L"upright"_v})})}, {L"center"_k, v_rng.invoke(L"pick"_k, {list({L"word"_v, L"disc"_v, L"word"_v, L"none"_v})})}, {L"speed"_k, ([&]()->V{V before21087=v_rng.invoke(L"range"_k, {V(4), V(12)});return before21087 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"R"_k, v_rng.invoke(L"range"_k, {V(0.28), V(0.35)})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"fontC"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}});
        })},
        {L"render"_k, formula([=](Arguments args54) mutable -> V {
            V v_env = args54[0];
            V item55 = v_env;
            V v_W = item55[L"W"_k];
            V v_H = item55[L"H"_k];
            V v_sc = item55[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = v_env[L"cut"_k][L"text"_k].invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_R = minimum({(v_H * v_P[L"R"_k]), (v_W * V(0.4))});
            V v_cx = (v_W / V(2));
            V v_cy = (v_H / V(2));
            V v_lb = v_env[L"ltb"_k];
            V v_n = v_glyphCount({v_text});
            V v_unit = flatten({(v_text + L"・"_v)});
            V v_sizeRing = minimum({(v_H * V(0.07)), ((root[L"TAU"_k] * v_R) / ((v_n + V(1)) * V(1.25)))});
            V v_cnt = maximum({v_unit[L"length"_k], minimum({V(44), V(std::floor((((root[L"TAU"_k] * v_R) / (v_sizeRing * V(1.2)))).number()))})});
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R * V(0.86)), V(nullptr), v_sc[L"sub"_k], V(1.2), V(0.55), V(false)});
            v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R * V(1.15)), V(nullptr), v_sc[L"sub"_k], V(1.2), V(0.35), V(false)});
            V v_bb = V(nullptr);
            if(V(v_P[L"center"_k] == L"disc"_v)){
                V v_e = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / (v_env[L"cut"_k][L"inDur"_k] * V(0.9)))}), V(1.6)}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
                v_env.invoke(L"circle"_k, {v_cx, v_cy, ((v_R * V(0.72)) * v_e), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(true)});
                V v_size = root[L"fitSize"_k]({v_text, v_P[L"fontC"_k], (v_R * V(1.15)), (v_R * V(0.8))});
                (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"fontC"_k]}, {L"size"_k, minimum({v_size, (v_H * V(0.2))})}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"color"_k, v_sc[L"bg"_k]}, {L"mi"_k, V(0)}})}));
            }else{
                if(V(v_P[L"center"_k] == L"word"_v)){
                    V v_size = root[L"fitSize"_k]({v_text, v_P[L"fontC"_k], (v_R * V(1.3)), (v_R * V(0.85))});
                    (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"fontC"_k]}, {L"size"_k, minimum({v_size, (v_H * V(0.22))})}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, V(0)}})}));
                }
            }
            for(V v_i = V(0); V(v_i < v_cnt); (v_i++)){
                verifyBudget();
                V v_ch = v_unit[(v_i % v_unit[L"length"_k])];
                V v_ang = ((((v_i / v_cnt) * V(360)) + (v_lb * v_P[L"speed"_k])) - V(90));
                V v_r = (v_ang * root[L"DEG"_k]);
                V v_it = record({{L"text"_k, v_ch}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_sizeRing}, {L"x"_k, (v_cx + (V(std::cos((v_r).number())) * v_R))}, {L"y"_k, (v_cy + (V(std::sin((v_r).number())) * v_R))}, {L"rot"_k, (V(v_P[L"orient"_k] == L"tangent"_v) ? (v_ang + V(90)) : V(0))}, {L"color"_k, (V(v_ch == L"・"_v) ? v_sc[L"accent"_k] : v_sc[L"fg"_k])}, {L"mi"_k, (v_i * V(0.25))}, {L"noHold"_k, V(true)}});
                V v_b = root[L"mainDraw"_k]({v_env, v_it});
                if(V(!v_bb)){
                    (v_bb = v_unionBB({v_bb, v_b}));
                }
            }
            return ([&](V t)->V{return bool(t) ? t : record({{L"x0"_k, (v_cx - v_R)}, {L"x1"_k, (v_cx + v_R)}, {L"y0"_k, (v_cy - v_R)}, {L"y1"_k, (v_cy + v_R)}, {L"cx"_k, v_cx}, {L"cy"_k, v_cy}, {L"boxes"_k, list({})}});})(v_bb);
        })}
    })}, {L"wave"_k, record({
        {L"name"_k, L"波の軌跡"_v},
        {L"fits"_k, formula([=](Arguments args56) mutable -> V {
            V v_n = args56[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(2)));
        })},
        {L"plan"_k, formula([=](Arguments args57) mutable -> V {
            V v_rng = args57[0];
            V v_cut = args57[1];
            V v_st = args57[2];
            return record({{L"amp"_k, v_rng.invoke(L"range"_k, {V(0.08), V(0.17)})}, {L"freq"_k, v_rng.invoke(L"range"_k, {V(0.8), V(1.6)})}, {L"trail"_k, v_rng.invoke(L"pick"_k, {list({V(5), V(7), V(9)})})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"travel"_k, ([&]()->V{V before23371=v_rng.invoke(L"range"_k, {V(0.25), V(0.5)});return before23371 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}});
        })},
        {L"render"_k, formula([=](Arguments args58) mutable -> V {
            V v_env = args58[0];
            V item59 = v_env;
            V v_W = item59[L"W"_k];
            V v_H = item59[L"H"_k];
            V v_sc = item59[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = v_env[L"cut"_k][L"text"_k].invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_chars = flatten({v_text});
            V v_n = v_chars[L"length"_k];
            V v_size = minimum({(v_H * V(0.2)), ((v_W * V(0.72)) / v_n)});
            V v_du = ((v_size * V(1.05)) / v_W);
            V v_lb = v_env[L"ltb"_k];
            V v_u0 = (V(0.5) - (((v_env[L"lt"_k] / v_env[L"cut"_k][L"dur"_k]) - V(0.5)) * v_P[L"travel"_k]));
            V v_path = formula([=](Arguments args60) mutable -> V {
                V v_u = args60[0];
                return list({(v_W * v_u), ((v_H / V(2)) + ((v_H * v_P[L"amp"_k]) * V(std::sin(((((root[L"TAU"_k] * v_P[L"freq"_k]) * v_u) + (v_lb * V(1.3)))).number()))))});
            });
            V v_angAt = formula([=](Arguments args61) mutable -> V {
                V v_u = args61[0];
                V v_a = v_path({(v_u - V(0.002))});
                V v_b = v_path({(v_u + V(0.002))});
                return (V(std::atan2(((v_b[V(1)] - v_a[V(1)])).number(), ((v_b[V(0)] - v_a[V(0)])).number())) / root[L"DEG"_k]);
            });
            V v_bb = V(nullptr);
            for(V v_k = v_P[L"trail"_k]; V(v_k >= V(1)); (v_k--)){
                verifyBudget();
                v_chars.invoke(L"forEach"_k, {formula([&](Arguments args62) mutable -> V {
                    V v_ch = args62[0];
                    V v_i = args62[1];
                    V v_u = ((v_u0 + ((v_i - ((v_n - V(1)) / V(2))) * v_du)) + (((v_k * v_du) * V(0.2)) * sign(v_P[L"travel"_k])));
                    V item63 = v_path({v_u});
                    V v_x = item63[0u];
                    V v_y = item63[1u];
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_ch}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, (v_size * (V(1) - (v_k * V(0.035))))}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_angAt({v_u})}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, ((V(0.5) * (V(1) - (v_k / (v_P[L"trail"_k] + V(1))))) * v_E[L"outCubic"_k]({v_env[L"pIn"_k]}))}, {L"ghost"_k, V(false)}})});
                    return {};
                })});
            }
            v_chars.invoke(L"forEach"_k, {formula([&](Arguments args64) mutable -> V {
                V v_ch = args64[0];
                V v_i = args64[1];
                V v_u = (v_u0 + ((v_i - ((v_n - V(1)) / V(2))) * v_du));
                V item65 = v_path({v_u});
                V v_x = item65[0u];
                V v_y = item65[1u];
                (v_bb = v_unionBB({v_bb, root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_ch}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, v_y}, {L"rot"_k, v_angAt({v_u})}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_i * V(0.5))}})})}));
                return {};
            })});
            return v_bb;
        })}
    })}, {L"huge"_k, record({
        {L"name"_k, L"画面突き抜け"_v},
        {L"fits"_k, formula([=](Arguments args66) mutable -> V {
            V v_n = args66[0];
            return V(v_n <= V(8));
        })},
        {L"plan"_k, formula([=](Arguments args67) mutable -> V {
            V v_rng = args67[0];
            V v_cut = args67[1];
            V v_st = args67[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}, {L"grad"_k, ([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.75)}) : t;})(V(!V(!v_st[L"useGrad"_k])))}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"label"_k, v_rng.invoke(L"chance"_k, {V(0.8)})}});
        })},
        {L"render"_k, formula([=](Arguments args68) mutable -> V {
            V v_env = args68[0];
            V item69 = v_env;
            V v_W = item69[L"W"_k];
            V v_H = item69[L"H"_k];
            V v_sc = item69[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text0 = v_env[L"cut"_k][L"text"_k].invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_n = v_glyphCount({v_text0});
            V v_text = (V(v_n >= V(5)) ? root[L"splitLines"_k]({v_text0, V(std::ceil(((v_n / V(2))).number()))}) : v_text0);
            V v_lines = v_text.invoke(L"split"_k, {L"\n"_v})[L"length"_k];
            V v_size = (V(v_lines > V(1)) ? minimum({(v_H * V(0.56)), ((v_W * V(1.2)) / (V(std::ceil(((v_n / V(2))).number())) * V(0.98)))}) : minimum({(v_H * V(0.98)), ((v_W * V(1.3)) / (v_n * V(0.96)))}));
            V v_u = (v_env[L"lt"_k] / v_env[L"cut"_k][L"dur"_k]);
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + ((((V(0.5) - v_u) * v_W) * V(0.16)) * v_P[L"dir"_k]))}, {L"y"_k, ((v_H / V(2)) + (v_H * V(0.02)))}, {L"lead"_k, V(0.98)}, {L"track"_k, (-V(0.02))}, {L"color"_k, v_sc[L"fg"_k]}, {L"gradient"_k, (([&](V t)->V{return bool(t) ? v_sc[L"grad"_k] : t;})(v_P[L"grad"_k]) ? v_sc[L"grad"_k] : V(nullptr))}})});
            if(v_P[L"label"_k]){
                V v_ls = root[L"clamp"_k]({(v_H * V(0.028)), V(16), V(30)});
                V v_a = (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_env[L"cut"_k][L"inDur"_k] * V(0.5))) / V(0.2))})}) * (V(1) - v_env[L"pOut"_k]));
                V v_lt = root[L"measure"_k]({record({{L"text"_k, v_env[L"cut"_k][L"text"_k]}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, v_ls}, {L"track"_k, V(0.12)}})});
                v_env.invoke(L"rect"_k, {(v_W * V(0.05)), ((v_H * V(0.86)) - v_ls), (v_lt[L"w"_k] + (v_ls * V(1.4))), (v_ls * V(2)), v_sc[L"ink"_k], v_a, V(false)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_env[L"cut"_k][L"text"_k]}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, v_ls}, {L"track"_k, V(0.12)}, {L"align"_k, L"left"_v}, {L"x"_k, ((v_W * V(0.05)) + (v_ls * V(0.7)))}, {L"y"_k, (v_H * V(0.86))}, {L"color"_k, v_sc[L"bg"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
            }
            return v_bb;
        })}
    })}, {L"labels"_k, record({
        {L"name"_k, L"ラベル貼り"_v},
        {L"fits"_k, formula([=](Arguments args70) mutable -> V {
            V v_n = args70[0];
            return ([&](V t)->V{return bool(t) ? V(v_n <= V(16)) : t;})(V(v_n >= V(1)));
        })},
        {L"plan"_k, formula([=](Arguments args71) mutable -> V {
            V v_rng = args71[0];
            V v_cut = args71[1];
            V v_st = args71[2];
            return record({{L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"radial"_v, L"rows"_v, L"scatter"_v})})}, {L"unit"_k, (V(v_glyphCount({v_cut[L"text"_k]}) <= V(6)) ? L"char"_v : v_rng.invoke(L"pick"_k, {list({L"char"_v, L"word"_v})}))}, {L"center"_k, v_rng.invoke(L"pick"_k, {list({L"orb"_v, L"word"_v, L"none"_v})})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"fontC"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}});
        })},
        {L"render"_k, formula([=](Arguments args72) mutable -> V {
            V v_env = args72[0];
            V item73 = v_env;
            V v_W = item73[L"W"_k];
            V v_H = item73[L"H"_k];
            V v_sc = item73[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_s = v_env[L"cut"_k][L"seed"_k];
            V v_lb = v_env[L"ltb"_k];
            V v_text = v_env[L"cut"_k][L"text"_k].invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_units = (V(v_P[L"unit"_k] == L"char"_v) ? flatten({v_text}).invoke(L"filter"_k, {formula([&](Arguments args74) mutable -> V {
                V v_c = args74[0];
                return V(!root[L"isPunct"_k]({v_c}));
            })}) : (([&](V t)->V{return bool(t) ? v_env[L"cut"_k][L"words"_k][L"length"_k] : t;})(v_env[L"cut"_k][L"words"_k]) ? v_env[L"cut"_k][L"words"_k] : list({v_text})));
            if(V(!v_units[L"length"_k])){
                (v_units = list({v_text}));
            }
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            V v_drawLabel = formula([=](Arguments args75) mutable -> V {
                V v_u = args75[0];
                V v_x = args75[1];
                V v_y = args75[2];
                V v_rot = args75[3];
                V v_fs = args75[4];
                V v_q = args75[5];
                V v_i = args75[6];
                if(V(v_q <= V(0))){
                    return V{};
                }
                V v_m = root[L"measure"_k]({record({{L"text"_k, v_u}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_fs}, {L"track"_k, V(0.04)}})});
                V v_w = (v_m[L"w"_k] + (v_fs * V(0.7)));
                V v_h = (v_fs * V(1.36));
                V v_ctx = v_env[L"ctx"_k];
                v_ctx.invoke(L"save"_k);
                v_ctx.invoke(L"translate"_k, {v_x, v_y});
                v_ctx.invoke(L"rotate"_k, {(v_rot * root[L"DEG"_k])});
                v_ctx.invoke(L"scale"_k, {v_q, v_q});
                v_env.invoke(L"rect"_k, {((-v_w) / V(2)), ((-v_h) / V(2)), v_w, v_h, v_sc[L"ink"_k], V(1)});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_u}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_fs}, {L"track"_k, V(0.04)}, {L"x"_k, V(0)}, {L"y"_k, V(0)}, {L"color"_k, v_sc[L"bg"_k]}, {L"ghost"_k, V(false)}})});
                v_ctx.invoke(L"restore"_k);
                return {};
            });
            V v_bb = V(nullptr);
            if(V(v_P[L"variant"_k] == L"radial"_v)){
                V v_m = maximum({v_units[L"length"_k], V(10)});
                V v_R = minimum({(v_H * V(0.3)), (v_W * V(0.36))});
                V v_fs = minimum({(v_H * V(0.062)), (v_W * V(0.052))});
                if(V(v_P[L"center"_k] == L"orb"_v)){
                    V v_e = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.35))}), V(1.4)}) * v_out);
                    v_env.invoke(L"circle"_k, {(v_W / V(2)), (v_H / V(2)), ((v_R * V(0.52)) * v_e), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(true)});
                }
                for(V v_i = V(0); V(v_i < v_m); (v_i++)){
                    verifyBudget();
                    V v_ang = ((((v_i / v_m) * V(360)) + (v_lb * V(7))) - V(90));
                    V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * V(0.025))) / V(0.22))}), V(2)}) * v_out);
                    v_drawLabel({v_units[(v_i % v_units[L"length"_k])], ((v_W / V(2)) + (V(std::cos(((v_ang * root[L"DEG"_k])).number())) * v_R)), ((v_H / V(2)) + (V(std::sin(((v_ang * root[L"DEG"_k])).number())) * v_R)), v_ang, v_fs, v_q, v_i});
                }
                if(V(v_P[L"center"_k] == L"word"_v)){
                    (v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"fontC"_k]}, {L"size"_k, minimum({root[L"fitSize"_k]({v_text, v_P[L"fontC"_k], (v_R * V(1.1)), (v_R * V(0.7))}), (v_H * V(0.18))})}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}})}));
                }
                return ([&](V t)->V{return bool(t) ? t : record({{L"x0"_k, ((v_W / V(2)) - v_R)}, {L"x1"_k, ((v_W / V(2)) + v_R)}, {L"y0"_k, ((v_H / V(2)) - v_R)}, {L"y1"_k, ((v_H / V(2)) + v_R)}, {L"cx"_k, (v_W / V(2))}, {L"cy"_k, (v_H / V(2))}, {L"boxes"_k, list({})}});})(v_bb);
            }
            if(V(v_P[L"variant"_k] == L"rows"_v)){
                V v_k = v_units[L"length"_k];
                V v_fs = minimum({(v_H * V(0.1)), ((v_H * V(0.7)) / (v_k * V(1.5)))});
                v_units.invoke(L"forEach"_k, {formula([&](Arguments args76) mutable -> V {
                    V v_u = args76[0];
                    V v_i = args76[1];
                    V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * V(0.05))) / V(0.22))}), V(2)}) * v_out);
                    v_drawLabel({v_u, ((v_W / V(2)) + ((root[L"rs"_k]({v_s, v_i, V(5)}) * v_W) * V(0.12))), ((v_H / V(2)) + (((v_i - ((v_k - V(1)) / V(2))) * v_fs) * V(1.55))), (root[L"rs"_k]({v_s, v_i, V(6)}) * V(4)), v_fs, v_q, v_i});
                    return {};
                })});
                return record({{L"x0"_k, (v_W * V(0.3))}, {L"x1"_k, (v_W * V(0.7))}, {L"y0"_k, ((v_H / V(2)) - ((v_k * v_fs) * V(0.8)))}, {L"y1"_k, ((v_H / V(2)) + ((v_k * v_fs) * V(0.8)))}, {L"cx"_k, (v_W / V(2))}, {L"cy"_k, (v_H / V(2))}, {L"boxes"_k, list({})}});
            }
            V v_fs = (v_H * V(0.085));
            v_units.invoke(L"forEach"_k, {formula([&](Arguments args77) mutable -> V {
                V v_u = args77[0];
                V v_i = args77[1];
                V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_i * V(0.05))) / V(0.22))}), V(2)}) * v_out);
                v_drawLabel({v_u, ((v_W * (V(0.15) + (V(0.7) * ((v_i + V(0.5)) / v_units[L"length"_k])))) + ((root[L"rs"_k]({v_s, v_i, V(7)}) * v_W) * V(0.04))), ((v_H / V(2)) + ((root[L"rs"_k]({v_s, v_i, V(8)}) * v_H) * V(0.25))), (root[L"rs"_k]({v_s, v_i, V(9)}) * V(22)), (v_fs * (V(0.8) + (root[L"r"_k]({v_s, v_i, V(10)}) * V(0.5)))), v_q, v_i});
                return {};
            })});
            return record({{L"x0"_k, (v_W * V(0.15))}, {L"x1"_k, (v_W * V(0.85))}, {L"y0"_k, (v_H * V(0.3))}, {L"y1"_k, (v_H * V(0.7))}, {L"cx"_k, (v_W / V(2))}, {L"cy"_k, (v_H / V(2))}, {L"boxes"_k, list({})}});
        })}
    })}, {L"condensed"_k, record({
        {L"name"_k, L"縦長圧縮"_v},
        {L"fits"_k, formula([=](Arguments args78) mutable -> V {
            V v_n = args78[0];
            return V(v_n <= V(10));
        })},
        {L"plan"_k, formula([=](Arguments args79) mutable -> V {
            V v_rng = args79[0];
            V v_cut = args79[1];
            V v_st = args79[2];
            V v_n = v_glyphCount({v_cut[L"text"_k]});
            return record({{L"count"_k, (V(v_n <= V(4)) ? v_rng.invoke(L"pick"_k, {list({V(3), V(2), V(1)})}) : (V(v_n <= V(7)) ? v_rng.invoke(L"pick"_k, {list({V(2), V(1)})}) : V(1)))}, {L"sx"_k, v_rng.invoke(L"range"_k, {V(0.42), V(0.58)})}, {L"sy"_k, v_rng.invoke(L"range"_k, {V(1.1), V(1.3)})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}});
        })},
        {L"render"_k, formula([=](Arguments args80) mutable -> V {
            V v_env = args80[0];
            V item81 = v_env;
            V v_W = item81[L"W"_k];
            V v_H = item81[L"H"_k];
            V v_sc = item81[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = (root[L"isLatinText"_k]({v_env[L"cut"_k][L"text"_k]}) ? v_env[L"cut"_k][L"text"_k].invoke(L"trim"_k).invoke(L"replace"_k, {regex(L"\\s+", L"g"), L" "_v}) : v_env[L"cut"_k][L"text"_k].invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v}));
            V v_slot = ((v_W * V(0.92)) / v_P[L"count"_k]);
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_slot * V(0.94)), (v_H * V(0.8)), record({{L"sx"_k, v_P[L"sx"_k]}, {L"sy"_k, v_P[L"sy"_k]}, {L"track"_k, V(0.04)}})}), (v_H * V(0.62))});
            V v_bb = V(nullptr);
            V v_order = list({V(1), V(0), V(2), V(3)});
            for(V v_i = V(0); V(v_i < v_P[L"count"_k]); (v_i++)){
                verifyBudget();
                V v_r = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"sx"_k, v_P[L"sx"_k]}, {L"sy"_k, v_P[L"sy"_k]}, {L"track"_k, V(0.04)}, {L"x"_k, ((v_W / V(2)) + ((v_i - ((v_P[L"count"_k] - V(1)) / V(2))) * v_slot))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (V(v_P[L"count"_k] > V(1)) ? (v_order[v_i] * V(2)) : V(0))}})});
                (v_bb = v_unionBB({v_bb, v_r}));
            }
            return v_bb;
        })}
    })}, {L"gloss"_k, record({
        {L"name"_k, L"注釈"_v},
        {L"fits"_k, formula([=](Arguments args82) mutable -> V {
            V v_n = args82[0];
            return V(v_n <= V(12));
        })},
        {L"plan"_k, formula([=](Arguments args83) mutable -> V {
            V v_rng = args83[0];
            V v_cut = args83[1];
            V v_st = args83[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"serif"_v, L"display"_v})})})}, {L"side"_k, v_rng.invoke(L"pick"_k, {list({L"right"_v, L"left"_v})})}, {L"bgText"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}, {L"vertNote"_k, v_rng.invoke(L"chance"_k, {V(0.45)})}});
        })},
        {L"render"_k, formula([=](Arguments args84) mutable -> V {
            V v_env = args84[0];
            V item85 = v_env;
            V v_W = item85[L"W"_k];
            V v_H = item85[L"H"_k];
            V v_sc = item85[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = v_env[L"cut"_k][L"text"_k];
            V v_lb = v_env[L"ltb"_k];
            if(v_P[L"bgText"_k]){
                for(V v_r = V(0); V(v_r < V(3)); (v_r++)){
                    verifyBudget();
                    V v_bs = (v_H * V(0.3));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, (v_text.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v}) + L""_v).invoke(L"repeat"_k, {V(6)})}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_bs}, {L"x"_k, ((v_W / V(2)) + (((v_lb * V(20)) * ((v_r % V(2)) ? V(1) : (-V(1)))) % (v_bs * V(2))))}, {L"y"_k, (v_H * (V(0.18) + (v_r * V(0.32))))}, {L"color"_k, v_sc[L"dim"_k]}, {L"alpha"_k, V(1)}, {L"ghost"_k, V(false)}})});
                }
            }
            V v_right = V(v_P[L"side"_k] == L"right"_v);
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_W * V(0.5)), (v_H * V(0.3)), record({{L"track"_k, V(0.03)}})}), (v_H * V(0.24))});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_right ? (v_W * V(0.4)) : (v_W * V(0.6)))}, {L"y"_k, (v_H * V(0.54))}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}})});
            if(V(!v_bb)){
                return v_bb;
            }
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - (v_env[L"cut"_k][L"inDur"_k] * V(0.4))) / V(0.45))})}) * (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]})));
            if(V(v_e <= V(0))){
                return v_bb;
            }
            V v_ax = (v_right ? (v_bb[L"x1"_k] + (v_size * V(0.1))) : (v_bb[L"x0"_k] - (v_size * V(0.1))));
            V v_ay = (v_bb[L"y0"_k] + (v_size * V(0.2)));
            V v_nx = (v_right ? minimum({(v_W * V(0.9)), (v_bb[L"x1"_k] + (v_W * V(0.1)))}) : maximum({(v_W * V(0.1)), (v_bb[L"x0"_k] - (v_W * V(0.1)))}));
            V v_ny = maximum({(v_H * V(0.12)), (v_bb[L"y0"_k] - (v_H * V(0.12)))});
            V v_mx = root[L"lerp"_k]({v_ax, v_nx, V(0.45)});
            V v_pts = list({list({v_ax, v_ay}), list({v_mx, v_ay}), list({v_nx, v_ny})});
            v_env.invoke(L"polyPartial"_k, {v_pts, v_e, v_sc[L"sub"_k], V(1.3), V(1), V(false)});
            v_env.invoke(L"circle"_k, {v_ax, v_ay, V(4), v_sc[L"accent"_k], V(nullptr), V(0), v_e, V(false)});
            V v_note = ([&](V t)->V{return bool(t) ? t : v_env[L"cut"_k][L"lineText"_k];})(([&](V t)->V{return bool(t) ? t : root[L"romaji"_k]({v_text.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})});})(v_env[L"cut"_k][L"note"_k]));
            V v_ns = root[L"clamp"_k]({(v_H * V(0.024)), V(14), V(26)});
            V v_body = v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)];
            V v_serif = v_env[L"st"_k][L"fonts"_k][L"serif"_k][V(0)];
            V v_al = (v_right ? L"left"_v : L"right"_v);
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ((L"【"_v + v_text.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})) + L"】"_v)}, {L"font"_k, v_serif}, {L"size"_k, (v_ns * V(1.2))}, {L"align"_k, v_al}, {L"x"_k, v_nx}, {L"y"_k, (v_ny - (v_ns * V(1.2)))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}})});
            if(v_P[L"vertNote"_k]){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_env[L"cut"_k][L"lineText"_k]}, {L"font"_k, v_serif}, {L"size"_k, v_ns}, {L"vertical"_k, V(true)}, {L"align"_k, L"left"_v}, {L"x"_k, (v_nx + (v_right ? v_ns : (-v_ns)))}, {L"y"_k, (v_ny + (v_ns * V(0.8)))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}})});
            }else{
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_note}, {L"font"_k, v_body}, {L"size"_k, v_ns}, {L"align"_k, v_al}, {L"x"_k, v_nx}, {L"y"_k, (v_ny + (v_ns * V(0.4)))}, {L"track"_k, V(0.08)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}})});
            }
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"No."_v + string(((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v}))}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)])}, {L"size"_k, (v_ns * V(0.8))}, {L"align"_k, v_al}, {L"x"_k, v_nx}, {L"y"_k, (v_ny + (v_ns * V(2)))}, {L"color"_k, v_sc[L"accent"_k]}, {L"alpha"_k, v_e}, {L"ghost"_k, V(false)}})});
            return v_bb;
        })}
    })}, {L"type"_k, record({
        {L"name"_k, L"タイプ"_v},
        {L"fits"_k, formula([=](Arguments args86) mutable -> V {
            V v_n = args86[0];
            return V(v_n <= V(28));
        })},
        {L"plan"_k, formula([=](Arguments args87) mutable -> V {
            V v_rng = args87[0];
            V v_cut = args87[1];
            V v_st = args87[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"body"_v, L"serif"_v, L"mono"_v})})})}, {L"align"_k, v_rng.invoke(L"pick"_k, {list({L"left"_v, L"center"_v})})}, {L"prompt"_k, v_rng.invoke(L"chance"_k, {V(0.6)})}});
        })},
        {L"render"_k, formula([=](Arguments args88) mutable -> V {
            V v_env = args88[0];
            V item89 = v_env;
            V v_W = item89[L"W"_k];
            V v_H = item89[L"H"_k];
            V v_sc = item89[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = root[L"splitLines"_k]({v_env[L"cut"_k][L"text"_k], V(14)});
            V v_size = minimum({(v_H * V(0.11)), root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_W * V(0.74)), (v_H * V(0.36)), record({{L"track"_k, V(0.06)}, {L"lead"_k, V(1.35)}})})});
            V v_left = V(v_P[L"align"_k] == L"left"_v);
            V v_x = (v_left ? (v_W * V(0.13)) : (v_W / V(2)));
            if(v_P[L"prompt"_k]){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, L">"_v}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)])}, {L"size"_k, (v_size * V(0.8))}, {L"x"_k, ((v_left ? v_x : (v_x - (root[L"measure"_k]({record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.06)}})})[L"w"_k] / V(2)))) - (v_size * V(0.9)))}, {L"y"_k, ((v_H / V(2)) - (((v_text.invoke(L"split"_k, {L"\n"_v})[L"length"_k] - V(1)) * v_size) * V(0.67)))}, {L"color"_k, v_sc[L"accent"_k]}, {L"ghost"_k, V(false)}})});
            }
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_x}, {L"y"_k, (v_H / V(2))}, {L"align"_k, (v_left ? L"left"_v : L"center"_v)}, {L"track"_k, V(0.06)}, {L"lead"_k, V(1.35)}, {L"color"_k, v_sc[L"fg"_k]}, {L"enter"_k, (V(v_env[L"cut"_k][L"enter"_k] == L"cut"_v) ? L"type"_v : V{})}})});
            V v_ms = root[L"clamp"_k]({(v_H * V(0.02)), V(12), V(20)});
            v_env.invoke(L"draw"_k, {record({{L"text"_k, (L"LINE "_v + string(string(((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v})) + L" ─ "_v + string(root[L"fmtTime"_k]({v_env[L"t"_k]})))}, {L"font"_k, ([&](V t)->V{return bool(t) ? t : L"mono"_v;})(v_env[L"st"_k][L"fonts"_k][L"mono"_k][V(0)])}, {L"size"_k, v_ms}, {L"align"_k, L"left"_v}, {L"x"_k, (v_W * V(0.13))}, {L"y"_k, (v_H * V(0.8))}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, V(0.8)}, {L"ghost"_k, V(false)}})});
            return v_bb;
        })}
    })}, {L"diag"_k, record({
        {L"name"_k, L"斜め帯"_v},
        {L"fits"_k, formula([=](Arguments args90) mutable -> V {
            V v_n = args90[0];
            return V(v_n <= V(14));
        })},
        {L"plan"_k, formula([=](Arguments args91) mutable -> V {
            V v_rng = args91[0];
            V v_cut = args91[1];
            V v_st = args91[2];
            return record({{L"ang"_k, ([&]()->V{V before34690=v_rng.invoke(L"range"_k, {V(10), V(22)});return before34690 * v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})});}())}, {L"band"_k, v_rng.invoke(L"pick"_k, {list({L"accent"_v, L"ink"_v})})}, {L"second"_k, v_rng.invoke(L"chance"_k, {V(0.7)})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v})})})}});
        })},
        {L"render"_k, formula([=](Arguments args92) mutable -> V {
            V v_env = args92[0];
            V item93 = v_env;
            V v_W = item93[L"W"_k];
            V v_H = item93[L"H"_k];
            V v_sc = item93[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = v_env[L"cut"_k][L"text"_k];
            V v_lb = v_env[L"ltb"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_bandCol = (V(v_P[L"band"_k] == L"accent"_v) ? v_sc[L"accent"_k] : v_sc[L"ink"_k]);
            V v_txtCol = (V(root[L"lum"_k]({v_bandCol}) > V(0.5)) ? (V(root[L"lum"_k]({v_sc[L"bg"_k]}) < V(0.5)) ? v_sc[L"bg"_k] : L"#111111"_v) : (V(root[L"lum"_k]({v_sc[L"fg"_k]}) > V(0.5)) ? v_sc[L"fg"_k] : L"#FFFFFF"_v));
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_W * V(0.72)), (v_H * V(0.24)), record({{L"track"_k, V(0.05)}})}), (v_H * V(0.2))});
            V v_bh = (v_size * V(1.6));
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / (v_env[L"cut"_k][L"inDur"_k] * V(0.8)))})}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"translate"_k, {(v_W / V(2)), (v_H / V(2))});
            v_ctx.invoke(L"rotate"_k, {((-v_P[L"ang"_k]) * root[L"DEG"_k])});
            v_env.invoke(L"rect"_k, {((-v_W) * V(1.2)), (((-v_bh) / V(2)) * v_e), (v_W * V(2.4)), (v_bh * v_e), v_bandCol, V(1)});
            if(v_P[L"second"_k]){
                V v_y2 = (v_bh * V(0.95));
                V v_h2 = (v_bh * V(0.32));
                v_env.invoke(L"rect"_k, {((-v_W) * V(1.2)), (v_y2 - (v_h2 / V(2))), ((v_W * V(2.4)) * v_e), v_h2, v_sc[L"fg"_k], V(0.9), V(false)});
                V v_unit = (v_env[L"cut"_k][L"lineText"_k] + L"　／　"_v);
                V v_period = root[L"measure"_k]({record({{L"text"_k, v_unit}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, (v_h2 * V(0.55))}, {L"track"_k, V(0.1)}})})[L"w"_k];
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_unit.invoke(L"repeat"_k, {V(std::ceil((((v_W * V(3)) / v_period)).number()))})}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, (v_h2 * V(0.55))}, {L"track"_k, V(0.1)}, {L"x"_k, (-((v_lb * V(120)) % v_period))}, {L"y"_k, v_y2}, {L"color"_k, v_sc[L"bg"_k]}, {L"ghost"_k, V(false)}, {L"alpha"_k, v_e}})});
            }
            v_ctx.invoke(L"restore"_k);
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"rot"_k, (-v_P[L"ang"_k])}, {L"track"_k, V(0.05)}, {L"color"_k, v_txtCol}})});
        })}
    })}, {L"circle"_k, record({
        {L"name"_k, L"円窓"_v},
        {L"fits"_k, formula([=](Arguments args94) mutable -> V {
            V v_n = args94[0];
            return V(v_n <= V(10));
        })},
        {L"plan"_k, formula([=](Arguments args95) mutable -> V {
            V v_rng = args95[0];
            V v_cut = args95[1];
            V v_st = args95[2];
            return record({{L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"disc"_v, L"eclipse"_v, L"ring"_v})})}, {L"vertical"_k, ([&](V t)->V{return bool(t) ? v_rng.invoke(L"chance"_k, {V(0.5)}) : t;})(V(v_glyphCount({v_cut[L"text"_k]}) <= V(4)))}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"off"_k, v_rng.invoke(L"range"_k, {(-V(0.12)), V(0.12)})}});
        })},
        {L"render"_k, formula([=](Arguments args96) mutable -> V {
            V v_env = args96[0];
            V item97 = v_env;
            V v_W = item97[L"W"_k];
            V v_H = item97[L"H"_k];
            V v_sc = item97[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = v_env[L"cut"_k][L"text"_k].invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v});
            V v_ctx = v_env[L"ctx"_k];
            V v_cx = ((v_W / V(2)) + (v_P[L"off"_k] * v_W));
            V v_cy = (v_H / V(2));
            V v_out = (V(1) - v_E[L"inCubic"_k]({v_env[L"pOut"_k]}));
            if(V(v_P[L"variant"_k] == L"eclipse"_v)){
                V v_size = minimum({root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_W * V(0.82)), (v_H * V(0.46)), record({{L"track"_k, V(0.02)}})}), (v_H * V(0.36))});
                V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, root[L"splitLines"_k]({v_text, V(6)})}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"lead"_k, V(1.05)}, {L"color"_k, v_sc[L"fg"_k]}})});
                V v_R = (v_H * V(0.19));
                V v_u = (v_env[L"lt"_k] / v_env[L"cut"_k][L"dur"_k]);
                V v_ex = ((v_W / V(2)) + (root[L"lerp"_k]({(-V(0.08)), V(0.08), v_u}) * v_W));
                V v_ey = ((v_H / V(2)) + (v_H * V(0.12)));
                if(V(v_env[L"pass"_k] == L"main"_v)){
                    v_ctx.invoke(L"save"_k);
                    (v_ctx.at(L"shadowColor"_k) = root[L"rgba"_k]({v_sc[L"fg"_k], V(0.9)}));
                    (v_ctx.at(L"shadowBlur"_k) = (V(38) * v_env[L"scale"_k]));
                    v_env.invoke(L"circle"_k, {v_ex, v_ey, ((v_R * V(1.01)) * v_out), V(nullptr), v_sc[L"fg"_k], V(3), V(0.9), V(false)});
                    v_ctx.invoke(L"restore"_k);
                    v_env.invoke(L"circle"_k, {v_ex, v_ey, (v_R * v_out), root[L"mix"_k]({v_sc[L"bg"_k], L"#000000"_v, V(0.35)}), V(nullptr), V(0), V(1), V(false)});
                }
                return v_bb;
            }
            V v_R = minimum({(v_H * V(0.3)), (v_W * V(0.4))});
            V v_e = (v_E[L"outBack"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / (v_env[L"cut"_k][L"inDur"_k] * V(0.9)))}), V(1.5)}) * v_out);
            if(V(v_P[L"variant"_k] == L"disc"_v)){
                v_env.invoke(L"circle"_k, {v_cx, v_cy, (v_R * v_e), v_sc[L"accent"_k], V(nullptr), V(0), V(1), V(true)});
            }else{
                v_env.invoke(L"arc"_k, {v_cx, v_cy, v_R, (-V(90)), ((-V(90)) + ((V(360) * v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / (v_env[L"cut"_k][L"inDur"_k] * V(1.3)))})})) * v_out)), v_sc[L"fg"_k], V(3), V(1)});
            }
            V v_size = (v_P[L"vertical"_k] ? minimum({root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_R * V(1.1)), (v_R * V(1.35)), record({{L"vertical"_k, V(true)}})}), (v_R * V(0.9))}) : minimum({root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_R * V(1.45)), (v_R * V(0.9))}), (v_R * V(0.8))}));
            return root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, v_cx}, {L"y"_k, v_cy}, {L"vertical"_k, v_P[L"vertical"_k]}, {L"color"_k, (V(v_P[L"variant"_k] == L"disc"_v) ? v_sc[L"bg"_k] : v_sc[L"fg"_k])}})});
        })}
    })}, {L"stack"_k, record({
        {L"name"_k, L"残像スタック"_v},
        {L"fits"_k, formula([=](Arguments args98) mutable -> V {
            V v_n = args98[0];
            return V(v_n <= V(12));
        })},
        {L"plan"_k, formula([=](Arguments args99) mutable -> V {
            V v_rng = args99[0];
            V v_cut = args99[1];
            V v_st = args99[2];
            return record({{L"copies"_k, v_rng.invoke(L"pick"_k, {list({V(3), V(4), V(5)})})}, {L"dir"_k, v_rng.invoke(L"pick"_k, {list({V(1), (-V(1))})})}, {L"style"_k, v_rng.invoke(L"pick"_k, {list({L"fade"_v, L"outline"_v, L"fade"_v})})}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}, {L"gap"_k, v_rng.invoke(L"range"_k, {V(0.82), V(1.02)})}, {L"xs"_k, v_rng.invoke(L"range"_k, {(-V(0.04)), V(0.04)})}});
        })},
        {L"render"_k, formula([=](Arguments args100) mutable -> V {
            V v_env = args100[0];
            V item101 = v_env;
            V v_W = item101[L"W"_k];
            V v_H = item101[L"H"_k];
            V v_sc = item101[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = v_env[L"cut"_k][L"text"_k];
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_W * V(0.8)), (v_H * V(0.22)), record({{L"track"_k, V(0.03)}})}), (v_H * V(0.19))});
            V v_step = (v_size * v_P[L"gap"_k]);
            V v_n = v_P[L"copies"_k];
            V v_y0 = ((v_H / V(2)) - (((v_P[L"dir"_k] * (v_n - V(1))) * v_step) / V(2)));
            V v_bb = V(nullptr);
            for(V v_k = (v_n - V(1)); V(v_k >= V(0)); (v_k--)){
                verifyBudget();
                V v_it = record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, ((v_W / V(2)) + ((v_P[L"xs"_k] * v_W) * v_k))}, {L"y"_k, (v_y0 + ((v_P[L"dir"_k] * v_k) * v_step))}, {L"track"_k, V(0.03)}, {L"color"_k, v_sc[L"fg"_k]}, {L"mi"_k, (v_k * V(1.2))}});
                if(V(v_k > V(0))){
                    if(V(v_P[L"style"_k] == L"outline"_v)){
                        assign({v_it, record({{L"fill"_k, V(false)}, {L"stroke"_k, maximum({V(1.2), (v_size * V(0.014))})}, {L"alpha"_k, V(0.85)}})});
                    }else{
                        (v_it.at(L"alpha"_k) = (V(0.6) * V(std::pow((V(0.58)).number(), ((v_k - V(1))).number()))));
                    }
                }
                V v_r = root[L"mainDraw"_k]({v_env, v_it});
                if(V(v_k == V(0))){
                    (v_bb = v_r);
                }
            }
            return v_bb;
        })}
    })}, {L"pill"_k, record({
        {L"name"_k, L"カプセル"_v},
        {L"fits"_k, formula([=](Arguments args102) mutable -> V {
            V v_n = args102[0];
            return V(v_n <= V(14));
        })},
        {L"plan"_k, formula([=](Arguments args103) mutable -> V {
            V v_rng = args103[0];
            V v_cut = args103[1];
            V v_st = args103[2];
            return record({{L"grad"_k, ([&](V t)->V{return bool(t) ? t : v_rng.invoke(L"chance"_k, {V(0.35)});})(V(!V(!v_st[L"useGrad"_k])))}, {L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"body"_v})})})}, {L"smalls"_k, v_rng.invoke(L"chance"_k, {V(0.75)})}});
        })},
        {L"render"_k, formula([=](Arguments args104) mutable -> V {
            V v_env = args104[0];
            V item105 = v_env;
            V v_W = item105[L"W"_k];
            V v_H = item105[L"H"_k];
            V v_sc = item105[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_text = v_env[L"cut"_k][L"text"_k];
            V v_ctx = v_env[L"ctx"_k];
            V v_size = minimum({root[L"fitSize"_k]({v_text, v_P[L"font"_k], (v_W * V(0.62)), (v_H * V(0.2)), record({{L"track"_k, V(0.04)}})}), (v_H * V(0.17))});
            V v_m = root[L"measure"_k]({record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"track"_k, V(0.04)}})});
            V v_w = (v_m[L"w"_k] + (v_size * V(1.3)));
            V v_h = (v_size * V(1.6));
            V v_e = (v_E[L"outExpo"_k]({root[L"clamp"_k]({(v_env[L"lt"_k] / (v_env[L"cut"_k][L"inDur"_k] * V(0.9)))})}) * (V(1) - v_E[L"inExpo"_k]({v_env[L"pOut"_k]})));
            V v_fillC = (([&](V t)->V{return bool(t) ? v_sc[L"grad"_k] : t;})(v_P[L"grad"_k]) ? v_sc[L"grad"_k] : list({v_sc[L"accent"_k], v_sc[L"accent"_k]}));
            V v_ww = maximum({v_h, (v_w * v_e)});
            if(V(v_env[L"pass"_k] == L"main"_v)){
                V v_g = v_ctx.invoke(L"createLinearGradient"_k, {((v_W / V(2)) - (v_ww / V(2))), V(0), ((v_W / V(2)) + (v_ww / V(2))), V(0)});
                v_g.invoke(L"addColorStop"_k, {V(0), v_fillC[V(0)]});
                v_g.invoke(L"addColorStop"_k, {V(1), v_fillC[V(1)]});
                v_env.invoke(L"rrect"_k, {((v_W / V(2)) - (v_ww / V(2))), ((v_H / V(2)) - (v_h / V(2))), v_ww, v_h, (v_h / V(2)), v_g, V(1), V(true)});
            }else{
                v_env.invoke(L"rrect"_k, {((v_W / V(2)) - (v_ww / V(2))), ((v_H / V(2)) - (v_h / V(2))), v_ww, v_h, (v_h / V(2)), v_sc[L"accent"_k], V(1), V(true)});
            }
            V v_tc = (V(root[L"lum"_k]({v_fillC[V(0)]}) > V(0.55)) ? L"#111111"_v : L"#FFFFFF"_v);
            v_ctx.invoke(L"save"_k);
            v_ctx.invoke(L"beginPath"_k);
            v_ctx.invoke(L"rect"_k, {((v_W / V(2)) - (v_ww / V(2))), V(0), v_ww, v_H});
            v_ctx.invoke(L"clip"_k);
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_text}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.04)}, {L"color"_k, v_tc}})});
            v_ctx.invoke(L"restore"_k);
            if(v_P[L"smalls"_k]){
                V v_labs = list({([&](V t)->V{return bool(t) ? t : L"LYRIC"_v;})(root[L"romaji"_k]({v_text.invoke(L"replace"_k, {regex(L"\\s+", L"g"), L""_v})})), (L"No."_v + string(((v_env[L"cut"_k][L"line"_k] | V(0)) + V(1))).invoke(L"padStart"_k, {V(2), L"0"_v})), root[L"fmtTime"_k]({v_env[L"cut"_k][L"start"_k]})});
                V v_fs = root[L"clamp"_k]({(v_H * V(0.022)), V(13), V(24)});
                v_labs.invoke(L"forEach"_k, {formula([&](Arguments args106) mutable -> V {
                    V v_l = args106[0];
                    V v_i = args106[1];
                    V v_q = (v_E[L"outBack"_k]({root[L"clamp"_k]({(((v_env[L"lt"_k] - V(0.15)) - (v_i * V(0.06))) / V(0.25))}), V(2)}) * (V(1) - v_env[L"pOut"_k]));
                    if(V(v_q <= V(0))){
                        return V{};
                    }
                    V v_mm = root[L"measure"_k]({record({{L"text"_k, v_l}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, v_fs}, {L"track"_k, V(0.1)}})});
                    V v_px = ((v_W / V(2)) + (V(v_i == V(0)) ? ((-v_w) * V(0.3)) : (V(v_i == V(1)) ? (v_w * V(0.42)) : (v_w * V(0.1)))));
                    V v_py = ((v_H / V(2)) + (V(v_i == V(1)) ? ((-v_h) * V(0.95)) : (v_h * V(0.95))));
                    v_env.invoke(L"rrect"_k, {(v_px - (((v_mm[L"w"_k] / V(2)) + (v_fs * V(0.8))) * v_q)), (v_py - (v_fs * V(0.85))), ((v_mm[L"w"_k] + (v_fs * V(1.6))) * v_q), (v_fs * V(1.7)), (v_fs * V(0.85)), V(nullptr), V(1), V(false), v_sc[L"fg"_k], V(1.3)});
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_l}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, v_fs}, {L"track"_k, V(0.1)}, {L"x"_k, v_px}, {L"y"_k, v_py}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, v_q}, {L"ghost"_k, V(false)}})});
                    return {};
                })});
            }
            return v_bb;
        })}
    })}, {L"title"_k, record({
        {L"name"_k, L"タイトル"_v},
        {L"special"_k, V(true)},
        {L"fits"_k, formula([=](Arguments ) mutable -> V {
            return V(false);
        })},
        {L"plan"_k, formula([=](Arguments args108) mutable -> V {
            V v_rng = args108[0];
            V v_cut = args108[1];
            V v_st = args108[2];
            return record({{L"font"_k, v_rng.invoke(L"pick"_k, {v_fontsOf({v_st, list({L"display"_v, L"serif"_v})})})}});
        })},
        {L"render"_k, formula([=](Arguments args109) mutable -> V {
            V v_env = args109[0];
            V item110 = v_env;
            V v_W = item110[L"W"_k];
            V v_H = item110[L"H"_k];
            V v_sc = item110[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_size = minimum({root[L"fitSize"_k]({v_env[L"cut"_k][L"text"_k], v_P[L"font"_k], (v_W * V(0.7)), (v_H * V(0.2)), record({{L"track"_k, V(0.08)}})}), (v_H * V(0.16))});
            V v_bb = root[L"mainDraw"_k]({v_env, record({{L"text"_k, v_env[L"cut"_k][L"text"_k]}, {L"font"_k, v_P[L"font"_k]}, {L"size"_k, v_size}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"track"_k, V(0.08)}, {L"color"_k, v_sc[L"fg"_k]}})});
            if(v_env[L"cut"_k][L"note"_k]){
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_env[L"cut"_k][L"note"_k]}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, root[L"clamp"_k]({(v_H * V(0.03)), V(16), V(32)})}, {L"x"_k, (v_W / V(2))}, {L"y"_k, ((v_H / V(2)) + (v_size * V(0.95)))}, {L"track"_k, V(0.3)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, (v_E[L"outCubic"_k]({root[L"clamp"_k]({((v_env[L"lt"_k] - V(0.3)) / V(0.4))})}) * (V(1) - v_env[L"pOut"_k]))}, {L"ghost"_k, V(false)}})});
            }
            return v_bb;
        })}
    })}, {L"interlude"_k, record({
        {L"name"_k, L"間奏"_v},
        {L"special"_k, V(true)},
        {L"fits"_k, formula([=](Arguments ) mutable -> V {
            return V(false);
        })},
        {L"plan"_k, formula([=](Arguments args112) mutable -> V {
            V v_rng = args112[0];
            return record({{L"variant"_k, v_rng.invoke(L"pick"_k, {list({L"counter"_v, L"rings"_v})})}});
        })},
        {L"render"_k, formula([=](Arguments args113) mutable -> V {
            V v_env = args113[0];
            V item114 = v_env;
            V v_W = item114[L"W"_k];
            V v_H = item114[L"H"_k];
            V v_sc = item114[L"sc"_k];
            V v_P = v_env[L"cut"_k][L"params"_k];
            V v_lb = v_env[L"ltb"_k];
            V v_fs = root[L"clamp"_k]({(v_H * V(0.022)), V(12), V(22)});
            if(V(v_P[L"variant"_k] == L"quiet"_v)){
                if(([&](V t)->V{return bool(t) ? v_P[L"titleText"_k] : t;})(v_P[L"showTitle"_k])){
                    V v_a = (root[L"clamp"_k]({(v_env[L"lt"_k] / V(0.8))}) * root[L"clamp"_k]({((v_env[L"cut"_k][L"dur"_k] - v_env[L"lt"_k]) / V(0.8))}));
                    v_env.invoke(L"draw"_k, {record({{L"text"_k, v_P[L"titleText"_k]}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, (v_fs * V(1.1))}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H * V(0.88))}, {L"track"_k, V(0.3)}, {L"color"_k, v_sc[L"sub"_k]}, {L"alpha"_k, v_a}, {L"ghost"_k, V(false)}})});
                }
                return record({{L"x0"_k, (v_W * V(0.3))}, {L"x1"_k, (v_W * V(0.7))}, {L"y0"_k, (v_H * V(0.3))}, {L"y1"_k, (v_H * V(0.7))}, {L"cx"_k, (v_W / V(2))}, {L"cy"_k, (v_H / V(2))}, {L"boxes"_k, list({})}});
            }
            if(V(v_P[L"variant"_k] == L"counter"_v)){
                V v_remain = maximum({V(0), (v_env[L"cut"_k][L"dur"_k] - v_env[L"lt"_k])});
                v_env.invoke(L"draw"_k, {record({{L"text"_k, v_remain.invoke(L"toFixed"_k, {V(1)})}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"display"_k][V(0)]}, {L"size"_k, (v_H * V(0.36))}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H / V(2))}, {L"color"_k, v_sc[L"fg"_k]}, {L"alpha"_k, V(0.9)}})});
            }
            for(V v_k = V(0); V(v_k < V(3)); (v_k++)){
                verifyBudget();
                v_env.invoke(L"circle"_k, {(v_W / V(2)), (v_H / V(2)), ((v_H * (V(0.2) + (v_k * V(0.1)))) * (V(1) + (V(0.04) * V(std::sin((((v_lb * V(2)) + v_k)).number()))))), V(nullptr), v_sc[L"sub"_k], V(1.2), V(0.5), V(false)});
            }
            v_env.invoke(L"draw"_k, {record({{L"text"_k, ([&](V t)->V{return bool(t) ? t : L"— interlude —"_v;})(v_env[L"cut"_k][L"text"_k])}, {L"font"_k, v_env[L"st"_k][L"fonts"_k][L"body"_k][V(0)]}, {L"size"_k, v_fs}, {L"x"_k, (v_W / V(2))}, {L"y"_k, (v_H * V(0.82))}, {L"track"_k, V(0.4)}, {L"color"_k, v_sc[L"sub"_k]}, {L"ghost"_k, V(false)}})});
            return record({{L"x0"_k, (v_W * V(0.35))}, {L"x1"_k, (v_W * V(0.65))}, {L"y0"_k, (v_H * V(0.3))}, {L"y1"_k, (v_H * V(0.7))}, {L"cx"_k, (v_W / V(2))}, {L"cy"_k, (v_H / V(2))}, {L"boxes"_k, list({})}});
        })}
    })}}));
}
}
