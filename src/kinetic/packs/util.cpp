// Native C++ adaptation of JIZURA 0.14.0, copyright 2026 hakoniwa, MIT.
// See licenses/JIZURA-MIT.txt. Source pack: 01_util
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_util(V root){
    (root.at(L"clamp"_k) = formula([=](Arguments args1) mutable -> V {
        V v_x = args1[0];
        V v_a = fallback(args1[1], V(0));
        V v_b = fallback(args1[2], V(1));
        return (V(v_x < v_a) ? v_a : (V(v_x > v_b) ? v_b : v_x));
    }));
    (root.at(L"lerp"_k) = formula([=](Arguments args2) mutable -> V {
        V v_a = args2[0];
        V v_b = args2[1];
        V v_t = args2[2];
        return (v_a + ((v_b - v_a) * v_t));
    }));
    (root.at(L"inv"_k) = formula([=](Arguments args3) mutable -> V {
        V v_a = args3[0];
        V v_b = args3[1];
        V v_x = args3[2];
        return (V(v_b == v_a) ? V(0) : ((v_x - v_a) / (v_b - v_a)));
    }));
    (root.at(L"smooth"_k) = formula([=](Arguments args4) mutable -> V {
        V v_a = args4[0];
        V v_b = args4[1];
        V v_x = args4[2];
        V v_t = root[L"clamp"_k]({root[L"inv"_k]({v_a, v_b, v_x})});
        return ((v_t * v_t) * (V(3) - (V(2) * v_t)));
    }));
    (root.at(L"TAU"_k) = (V(3.141592653589793) * V(2)));
    (root.at(L"DEG"_k) = (V(3.141592653589793) / V(180)));
    (root.at(L"E"_k) = record({
        {L"lin"_k, formula([=](Arguments args5) mutable -> V {
            V v_x = args5[0];
            return root[L"clamp"_k]({v_x});
        })},
        {L"inQuad"_k, formula([=](Arguments args6) mutable -> V {
            V v_x = args6[0];
            (v_x = root[L"clamp"_k]({v_x}));
            return (v_x * v_x);
        })},
        {L"outQuad"_k, formula([=](Arguments args7) mutable -> V {
            V v_x = args7[0];
            (v_x = root[L"clamp"_k]({v_x}));
            return (V(1) - ((V(1) - v_x) * (V(1) - v_x)));
        })},
        {L"inCubic"_k, formula([=](Arguments args8) mutable -> V {
            V v_x = args8[0];
            (v_x = root[L"clamp"_k]({v_x}));
            return ((v_x * v_x) * v_x);
        })},
        {L"outCubic"_k, formula([=](Arguments args9) mutable -> V {
            V v_x = args9[0];
            (v_x = root[L"clamp"_k]({v_x}));
            return (V(1) - V(std::pow(((V(1) - v_x)).number(), (V(3)).number())));
        })},
        {L"inOutCubic"_k, formula([=](Arguments args10) mutable -> V {
            V v_x = args10[0];
            (v_x = root[L"clamp"_k]({v_x}));
            return (V(v_x < V(0.5)) ? (((V(4) * v_x) * v_x) * v_x) : (V(1) - (V(std::pow(((((-V(2)) * v_x) + V(2))).number(), (V(3)).number())) / V(2))));
        })},
        {L"outExpo"_k, formula([=](Arguments args11) mutable -> V {
            V v_x = args11[0];
            (v_x = root[L"clamp"_k]({v_x}));
            return (V(v_x >= V(1)) ? V(1) : (V(1) - V(std::pow((V(2)).number(), (((-V(10)) * v_x)).number()))));
        })},
        {L"inExpo"_k, formula([=](Arguments args12) mutable -> V {
            V v_x = args12[0];
            (v_x = root[L"clamp"_k]({v_x}));
            return (V(v_x <= V(0)) ? V(0) : V(std::pow((V(2)).number(), (((V(10) * v_x) - V(10))).number())));
        })},
        {L"inOutExpo"_k, formula([=](Arguments args13) mutable -> V {
            V v_x = args13[0];
            (v_x = root[L"clamp"_k]({v_x}));
            if(([&](V t)->V{return bool(t) ? t : V(v_x >= V(1));})(V(v_x <= V(0)))){
                return v_x;
            }
            return (V(v_x < V(0.5)) ? (V(std::pow((V(2)).number(), (((V(20) * v_x) - V(10))).number())) / V(2)) : ((V(2) - V(std::pow((V(2)).number(), ((((-V(20)) * v_x) + V(10))).number()))) / V(2)));
        })},
        {L"outBack"_k, formula([=](Arguments args14) mutable -> V {
            V v_x = args14[0];
            V v_s = fallback(args14[1], V(1.9));
            (v_x = root[L"clamp"_k]({v_x}));
            V v_c = (v_s + V(1));
            return ((V(1) + (v_c * V(std::pow(((v_x - V(1))).number(), (V(3)).number())))) + (v_s * V(std::pow(((v_x - V(1))).number(), (V(2)).number()))));
        })},
        {L"outElastic"_k, formula([=](Arguments args15) mutable -> V {
            V v_x = args15[0];
            (v_x = root[L"clamp"_k]({v_x}));
            if(([&](V t)->V{return bool(t) ? t : V(v_x == V(1));})(V(v_x == V(0)))){
                return v_x;
            }
            return ((V(std::pow((V(2)).number(), (((-V(10)) * v_x)).number())) * V(std::sin(((((v_x * V(10)) - V(0.75)) * (root[L"TAU"_k] / V(3)))).number()))) + V(1));
        })},
        {L"inOutSine"_k, formula([=](Arguments args16) mutable -> V {
            V v_x = args16[0];
            (v_x = root[L"clamp"_k]({v_x}));
            return ((-(V(std::cos(((V(3.141592653589793) * v_x)).number())) - V(1))) / V(2));
        })}
    }));
    (root.at(L"noise1"_k) = formula([=](Arguments args17) mutable -> V {
        V v_x = args17[0];
        V v_seed = fallback(args17[1], V(0));
        V v_i = V(std::floor((v_x).number()));
        V v_f = (v_x - v_i);
        V v_u = ((v_f * v_f) * (V(3) - (V(2) * v_f)));
        return root[L"lerp"_k]({root[L"rs"_k]({v_seed, v_i}), root[L"rs"_k]({v_seed, (v_i + V(1))}), v_u});
    }));
    (root.at(L"hex"_k) = formula([=](Arguments args18) mutable -> V {
        V v_h = args18[0];
        (v_h = string(([&](V t)->V{return bool(t) ? t : L"#000"_v;})(v_h)).invoke(L"replace"_k, {L"#"_v, L""_v}));
        if(V(v_h[L"length"_k] == V(3))){
            (v_h = v_h.invoke(L"split"_k, {L""_v}).invoke(L"map"_k, {formula([&](Arguments args19) mutable -> V {
                V v_c = args19[0];
                return (v_c + v_c);
            })}).invoke(L"join"_k, {L""_v}));
        }
        V v_n = parseInt(v_h.invoke(L"slice"_k, {V(0), V(6)}), V(16));
        return list({((v_n >> V(16)) & V(255)), ((v_n >> V(8)) & V(255)), (v_n & V(255))});
    }));
    (root.at(L"rgba"_k) = formula([=](Arguments args20) mutable -> V {
        V v_h = args20[0];
        V v_a = fallback(args20[1], V(1));
        V item21 = root[L"hex"_k]({v_h});
        V v_r = item21[0u];
        V v_g = item21[1u];
        V v_b = item21[2u];
        return (L"rgba("_v + string(v_r) + L","_v + string(v_g) + L","_v + string(v_b) + L","_v + string(v_a) + L")"_v);
    }));
    (root.at(L"mix"_k) = formula([=](Arguments args22) mutable -> V {
        V v_h1 = args22[0];
        V v_h2 = args22[1];
        V v_t = args22[2];
        V v_a = root[L"hex"_k]({v_h1});
        V v_b = root[L"hex"_k]({v_h2});
        V v_c = v_a.invoke(L"map"_k, {formula([&](Arguments args23) mutable -> V {
            V v_v = args23[0];
            V v_i = args23[1];
            return round(root[L"lerp"_k]({v_v, v_b[v_i], v_t}));
        })});
        return (L"#"_v + v_c.invoke(L"map"_k, {formula([&](Arguments args24) mutable -> V {
            V v_v = args24[0];
            return v_v.invoke(L"toString"_k, {V(16)}).invoke(L"padStart"_k, {V(2), L"0"_v});
        })}).invoke(L"join"_k, {L""_v}));
    }));
    (root.at(L"lum"_k) = formula([=](Arguments args25) mutable -> V {
        V v_h = args25[0];
        V item26 = root[L"hex"_k]({v_h});
        V v_r = item26[0u];
        V v_g = item26[1u];
        V v_b = item26[2u];
        return ((((V(0.2126) * v_r) + (V(0.7152) * v_g)) + (V(0.0722) * v_b)) / V(255));
    }));
    (root.at(L"toHex"_k) = formula([=](Arguments args27) mutable -> V {
        V v_r = args27[0];
        V v_g = args27[1];
        V v_b = args27[2];
        return (L"#"_v + list({v_r, v_g, v_b}).invoke(L"map"_k, {formula([&](Arguments args28) mutable -> V {
            V v_v = args28[0];
            return round(root[L"clamp"_k]({v_v, V(0), V(255)})).invoke(L"toString"_k, {V(16)}).invoke(L"padStart"_k, {V(2), L"0"_v});
        })}).invoke(L"join"_k, {L""_v}).invoke(L"toUpperCase"_k));
    }));
    (root.at(L"hsl"_k) = formula([=](Arguments args29) mutable -> V {
        V v_h = args29[0];
        V v_s = args29[1];
        V v_l = args29[2];
        (v_h = ((((v_h % V(360)) + V(360)) % V(360)) / V(360)));
        V v_q = (V(v_l < V(0.5)) ? (v_l * (V(1) + v_s)) : ((v_l + v_s) - (v_l * v_s)));
        V v_p = ((V(2) * v_l) - v_q);
        V v_f = formula([=](Arguments args30) mutable -> V {
            V v_t = args30[0];
            (v_t = ((v_t + V(1)) % V(1)));
            return (V(v_t < (V(1) / V(6))) ? (v_p + (((v_q - v_p) * V(6)) * v_t)) : (V(v_t < (V(1) / V(2))) ? v_q : (V(v_t < (V(2) / V(3))) ? (v_p + (((v_q - v_p) * ((V(2) / V(3)) - v_t)) * V(6))) : v_p)));
        });
        return root[L"toHex"_k]({(v_f({(v_h + (V(1) / V(3)))}) * V(255)), (v_f({v_h}) * V(255)), (v_f({(v_h - (V(1) / V(3)))}) * V(255))});
    }));
    (root.at(L"toHsl"_k) = formula([=](Arguments args31) mutable -> V {
        V v_hex = args31[0];
        V item33 = root[L"hex"_k]({v_hex}).invoke(L"map"_k, {formula([&](Arguments args32) mutable -> V {
            V v_v = args32[0];
            return (v_v / V(255));
        })});
        V v_r = item33[0u];
        V v_g = item33[1u];
        V v_b = item33[2u];
        V v_mx = maximum({v_r, v_g, v_b});
        V v_mn = minimum({v_r, v_g, v_b});
        V v_l = ((v_mx + v_mn) / V(2));
        if(V(v_mx == v_mn)){
            return list({V(0), V(0), v_l});
        }
        V v_d = (v_mx - v_mn);
        V v_s = (V(v_l > V(0.5)) ? (v_d / ((V(2) - v_mx) - v_mn)) : (v_d / (v_mx + v_mn)));
        V v_h = (V(v_mx == v_r) ? (((v_g - v_b) / v_d) + (V(v_g < v_b) ? V(6) : V(0))) : (V(v_mx == v_g) ? (((v_b - v_r) / v_d) + V(2)) : (((v_r - v_g) / v_d) + V(4))));
        return list({(v_h * V(60)), v_s, v_l});
    }));
    (root.at(L"contrast"_k) = formula([=](Arguments args34) mutable -> V {
        V v_a = args34[0];
        V v_b = args34[1];
        V v_L = formula([=](Arguments args35) mutable -> V {
            V v_h = args35[0];
            V v_c = root[L"hex"_k]({v_h}).invoke(L"map"_k, {formula([&](Arguments args36) mutable -> V {
                V v_v = args36[0];
                (v_v /= V(255));
                return (V(v_v <= V(0.03928)) ? (v_v / V(12.92)) : V(std::pow((((v_v + V(0.055)) / V(1.055))).number(), (V(2.4)).number())));
            })});
            return (((V(0.2126) * v_c[V(0)]) + (V(0.7152) * v_c[V(1)])) + (V(0.0722) * v_c[V(2)]));
        });
        V v_x = v_L({v_a});
        V v_y = v_L({v_b});
        return ((maximum({v_x, v_y}) + V(0.05)) / (minimum({v_x, v_y}) + V(0.05)));
    }));
    (root.at(L"fitContrast"_k) = formula([=](Arguments args37) mutable -> V {
        V v_hex = args37[0];
        V v_bg = args37[1];
        V v_min = fallback(args37[2], V(3));
        if(V(root[L"contrast"_k]({v_hex, v_bg}) >= v_min)){
            return v_hex.invoke(L"toUpperCase"_k);
        }
        V item38 = root[L"toHsl"_k]({v_hex});
        V v_h = item38[0u];
        V v_s = item38[1u];
        V v_l = item38[2u];
        V v_dark = V(root[L"lum"_k]({v_bg}) < V(0.5));
        for(V v_i = V(0); V(v_i < V(24)); (v_i++)){
            verifyBudget();
            (v_l = (v_dark ? minimum({V(0.96), (v_l + V(0.035))}) : maximum({V(0.04), (v_l - V(0.035))})));
            V v_c = root[L"hsl"_k]({v_h, v_s, v_l});
            if(V(root[L"contrast"_k]({v_c, v_bg}) >= v_min)){
                return v_c;
            }
        }
        return (v_dark ? L"#FFFFFF"_v : L"#111111"_v);
    }));
    (root.at(L"isKanji"_k) = formula([=](Arguments args39) mutable -> V {
        V v_c = args39[0];
        return regex(L"[㐀-鿿豈-﫿々〆ヶ]", L"").invoke(L"test"_k, {v_c});
    }));
    (root.at(L"isHira"_k) = formula([=](Arguments args40) mutable -> V {
        V v_c = args40[0];
        return regex(L"[ぁ-ゟ]", L"").invoke(L"test"_k, {v_c});
    }));
    (root.at(L"isKata"_k) = formula([=](Arguments args41) mutable -> V {
        V v_c = args41[0];
        return regex(L"[゠-ヿㇰ-ㇿｦ-ﾟ]", L"").invoke(L"test"_k, {v_c});
    }));
    (root.at(L"isSmallKana"_k) = formula([=](Arguments args42) mutable -> V {
        V v_c = args42[0];
        return L"ぁぃぅぇぉっゃゅょゎァィゥェォッャュョヮヵヶ"_v.invoke(L"includes"_k, {v_c});
    }));
    (root.at(L"isPunct"_k) = formula([=](Arguments args43) mutable -> V {
        V v_c = args43[0];
        return regex(L"[、。，．,.!?！？…‥・「」『』（）()【】〈〉《》〔〕［］\\[\\]'\"“”‘’ー〜～:：;；\\-—―]", L"").invoke(L"test"_k, {v_c});
    }));
    (root.at(L"isOpenPunct"_k) = formula([=](Arguments args44) mutable -> V {
        V v_c = args44[0];
        return regex(L"[「『（(\\[【〈《〔［“‘]", L"").invoke(L"test"_k, {v_c});
    }));
    (root.at(L"isClosePunct"_k) = formula([=](Arguments args45) mutable -> V {
        V v_c = args45[0];
        return regex(L"[」』）)\\]】〉》〕］”’]", L"").invoke(L"test"_k, {v_c});
    }));
    (root.at(L"isLatin"_k) = formula([=](Arguments args46) mutable -> V {
        V v_c = args46[0];
        return regex(L"[A-Za-z0-9]", L"").invoke(L"test"_k, {v_c});
    }));
    (root.at(L"opensAt"_k) = formula([=](Arguments args47) mutable -> V {
        V v_cs = args47[0];
        V v_i = args47[1];
        V v_c = v_cs[v_i];
        if(root[L"isOpenPunct"_k]({v_c})){
            return V(true);
        }
        if(([&](V t)->V{return bool(t) ? V(v_c != L"'"_v) : t;})(V(v_c != L"\""_v))){
            return V(false);
        }
        V v_p = v_cs[(v_i - V(1))];
        V v_n = v_cs[(v_i + V(1))];
        return ([&](V t)->V{return bool(t) ? V(!regex(L"\\s", L"").invoke(L"test"_k, {v_n})) : t;})(([&](V t)->V{return bool(t) ? V((v_n).present()) : t;})(([&](V t)->V{return bool(t) ? t : root[L"isOpenPunct"_k]({v_p});})(([&](V t)->V{return bool(t) ? t : regex(L"\\s", L"").invoke(L"test"_k, {v_p});})(V(v_i == V(0))))));
    }));
    (root.at(L"noStartAt"_k) = formula([=](Arguments args48) mutable -> V {
        V v_cs = args48[0];
        V v_i = args48[1];
        return ([&](V t)->V{return bool(t) ? t : ([&](V t)->V{return bool(t) ? V(!root[L"opensAt"_k]({v_cs, v_i})) : t;})(([&](V t)->V{return bool(t) ? t : V(v_cs[v_i] == L"'"_v);})(V(v_cs[v_i] == L"\""_v)));})(([&](V t)->V{return bool(t) ? t : L"、。，．,.!?！？…‥・:：;；"_v.invoke(L"includes"_k, {v_cs[v_i]});})(root[L"isClosePunct"_k]({v_cs[v_i]})));
    }));
    (root.at(L"VERT_ROTATE"_k) = L"ー〜～…‥―—-()（）「」『』【】〈〉《》〔〕[]［］→←:：;；=＝"_v);
    V v_base = record({{L"あ"_k, L"a"_v}, {L"い"_k, L"i"_v}, {L"う"_k, L"u"_v}, {L"え"_k, L"e"_v}, {L"お"_k, L"o"_v}, {L"か"_k, L"ka"_v}, {L"き"_k, L"ki"_v}, {L"く"_k, L"ku"_v}, {L"け"_k, L"ke"_v}, {L"こ"_k, L"ko"_v}, {L"さ"_k, L"sa"_v}, {L"し"_k, L"shi"_v}, {L"す"_k, L"su"_v}, {L"せ"_k, L"se"_v}, {L"そ"_k, L"so"_v}, {L"た"_k, L"ta"_v}, {L"ち"_k, L"chi"_v}, {L"つ"_k, L"tsu"_v}, {L"て"_k, L"te"_v}, {L"と"_k, L"to"_v}, {L"な"_k, L"na"_v}, {L"に"_k, L"ni"_v}, {L"ぬ"_k, L"nu"_v}, {L"ね"_k, L"ne"_v}, {L"の"_k, L"no"_v}, {L"は"_k, L"ha"_v}, {L"ひ"_k, L"hi"_v}, {L"ふ"_k, L"fu"_v}, {L"へ"_k, L"he"_v}, {L"ほ"_k, L"ho"_v}, {L"ま"_k, L"ma"_v}, {L"み"_k, L"mi"_v}, {L"む"_k, L"mu"_v}, {L"め"_k, L"me"_v}, {L"も"_k, L"mo"_v}, {L"や"_k, L"ya"_v}, {L"ゆ"_k, L"yu"_v}, {L"よ"_k, L"yo"_v}, {L"ら"_k, L"ra"_v}, {L"り"_k, L"ri"_v}, {L"る"_k, L"ru"_v}, {L"れ"_k, L"re"_v}, {L"ろ"_k, L"ro"_v}, {L"わ"_k, L"wa"_v}, {L"を"_k, L"wo"_v}, {L"ん"_k, L"n"_v}, {L"が"_k, L"ga"_v}, {L"ぎ"_k, L"gi"_v}, {L"ぐ"_k, L"gu"_v}, {L"げ"_k, L"ge"_v}, {L"ご"_k, L"go"_v}, {L"ざ"_k, L"za"_v}, {L"じ"_k, L"ji"_v}, {L"ず"_k, L"zu"_v}, {L"ぜ"_k, L"ze"_v}, {L"ぞ"_k, L"zo"_v}, {L"だ"_k, L"da"_v}, {L"ぢ"_k, L"ji"_v}, {L"づ"_k, L"zu"_v}, {L"で"_k, L"de"_v}, {L"ど"_k, L"do"_v}, {L"ば"_k, L"ba"_v}, {L"び"_k, L"bi"_v}, {L"ぶ"_k, L"bu"_v}, {L"べ"_k, L"be"_v}, {L"ぼ"_k, L"bo"_v}, {L"ぱ"_k, L"pa"_v}, {L"ぴ"_k, L"pi"_v}, {L"ぷ"_k, L"pu"_v}, {L"ぺ"_k, L"pe"_v}, {L"ぽ"_k, L"po"_v}, {L"ぁ"_k, L"a"_v}, {L"ぃ"_k, L"i"_v}, {L"ぅ"_k, L"u"_v}, {L"ぇ"_k, L"e"_v}, {L"ぉ"_k, L"o"_v}, {L"ゔ"_k, L"vu"_v}});
    V v_yo = record({{L"ゃ"_k, L"ya"_v}, {L"ゅ"_k, L"yu"_v}, {L"ょ"_k, L"yo"_v}});
    (root.at(L"romaji"_k) = formula([=](Arguments args49) mutable -> V {
        V v_s = args49[0];
        V v_out = L""_v;
        V v_i = V(0);
        V v_toH = formula([=](Arguments args50) mutable -> V {
            V v_c = args50[0];
            return (([&](V t)->V{return bool(t) ? V(v_c != L"ー"_v) : t;})(root[L"isKata"_k]({v_c})) ? fromCode((v_c.invoke(L"charCodeAt"_k, {V(0)}) - V(96))) : v_c);
        });
        V v_arr = flatten({v_s}).invoke(L"map"_k, {v_toH});
        while(V(v_i < v_arr[L"length"_k])){
            verifyBudget();
            V v_c = v_arr[v_i];
            V v_n = v_arr[(v_i + V(1))];
            if(V(v_c == L"っ"_v)){
                V v_nx = ([&](V t)->V{return bool(t) ? t : L""_v;})(v_base[v_n]);
                (v_out += (v_nx ? v_nx[V(0)] : L""_v));
                (v_i++);
                continue;
            }
            if(V(v_c == L"ー"_v)){
                (v_out += v_out.invoke(L"slice"_k, {(-V(1))}));
                (v_i++);
                continue;
            }
            if(([&](V t)->V{return bool(t) ? v_base[v_c] : t;})(([&](V t)->V{return bool(t) ? v_yo[v_n] : t;})(v_n))){
                V v_b = v_base[v_c];
                (v_out += ((([&](V t)->V{return bool(t) ? v_b.invoke(L"endsWith"_k, {L"i"_v}) : t;})(V(v_b[L"length"_k] > V(1))) ? v_b.invoke(L"slice"_k, {V(0), (-V(1))}) : v_b) + (([&](V t)->V{return bool(t) ? t : V(v_b == L"ji"_v);})(([&](V t)->V{return bool(t) ? t : V(v_b == L"chi"_v);})(V(v_b == L"shi"_v))) ? v_yo[v_n].invoke(L"slice"_k, {V(1)}) : v_yo[v_n])));
                (v_i += V(2));
                continue;
            }
            if(v_base[v_c]){
                (v_out += v_base[v_c]);
            }else{
                if(regex(L"[A-Za-z0-9 ]", L"").invoke(L"test"_k, {v_c})){
                    (v_out += v_c);
                }else{
                    return V(nullptr);
                }
            }
            (v_i++);
        }
        return v_out;
    }));
    (root.at(L"fmtTime"_k) = formula([=](Arguments args51) mutable -> V {
        V v_t = args51[0];
        V v_fps = args51[1];
        (v_t = maximum({V(0), v_t}));
        V v_m = V(std::floor(((v_t / V(60))).number()));
        V v_s = V(std::floor(((v_t % V(60))).number()));
        V v_f = V(std::floor((((v_t % V(1)) * ([&](V t)->V{return bool(t) ? t : V(100);})(v_fps))).number()));
        return (L""_v + string(string(v_m).invoke(L"padStart"_k, {V(2), L"0"_v})) + L":"_v + string(string(v_s).invoke(L"padStart"_k, {V(2), L"0"_v})) + string((v_fps ? (L":"_v + string(v_f).invoke(L"padStart"_k, {V(2), L"0"_v})) : (L"."_v + string(v_f).invoke(L"padStart"_k, {V(2), L"0"_v})))));
    }));
}
}
