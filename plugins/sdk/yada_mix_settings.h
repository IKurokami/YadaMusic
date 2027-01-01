// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <nlohmann/json.hpp>
#include <set>
#include <ctime>
#include "models/track.h"

namespace pm::smartMix {
using Json=nlohmann::json;
constexpr size_t maxLists=16,maxRules=6;
enum Field {Liked,Unliked,Plays,AtMost,Idle,Recent,Added,Night,Year,Artist,Genre,Album,Title,Unplayed};
constexpr View fields[]={L"Liked",L"Not liked",L"At least this many plays",L"At most this many plays",
    L"Not played for",L"Played within",L"Imported within",L"Night plays at least",L"Last year plays at least",
    L"Artist contains",L"Genre contains",L"Album contains",L"Title contains",L"Never played"};
enum Order {Most,Least,Latest,Oldest,Imported,AfterDark,PreviousYear,Library};
constexpr View orders[]={L"Most played",L"Least played",L"Recently played",L"Longest ago",L"Newest imports",L"Night plays",L"Last year plays",L"Library order"};
constexpr int limits[]={10,25,50,100,200,500};
constexpr View modes[]={L"All rules",L"Any rule"};
constexpr View templates[]={L"Rediscover",L"After Hours",L"New Arrivals",L"On Repeat",L"Last Year"};
constexpr View hints[]={L"Liked · 30 days away",L"3+ night plays",L"Last 7 days",L"5+ plays · Not liked",L"5+ plays last year"};
inline bool textField(int k){return k>=Artist&&k<=Title;}
inline bool numeric(int k){return k>=Plays&&k<=Year;}
inline bool days(int k){return k>=Idle&&k<=Added;}
struct Rule {
    int kind{};
    Str value;
    bool valid()const{
        if(kind<0||kind>=int(std::size(fields))||value.size()>64)return false;
        if(textField(kind))return !trim(value).empty();
        if(!numeric(kind))return true;
        return !value.empty()&&value.size()<=5&&value.find_first_not_of(L"0123456789")==Str::npos&&
            (kind==AtMost||_wtoi(value.c_str())>0);
    }
};
inline Rule initial(int k){
    return {k,days(k)?L"30":numeric(k)?L"3":L""};
}
struct Spec {
    unsigned id{};
    Str name;
    bool any{};
    int order{},limit=2;
    std::vector<Rule> rules;
    bool valid()const{
        return !trim(name).empty()&&name.size()<=48&&order>=0&&order<int(std::size(orders))&&
            limit>=0&&limit<int(std::size(limits))&&!rules.empty()&&rules.size()<=maxRules&&
            std::ranges::all_of(rules,&Rule::valid);
    }
};
inline Spec preset(int i){
    Spec s;
    s.name=i>=0&&i<5?templates[i]:L"My Smart Mix";
    switch(i){
    case 0:s.rules={{Liked},{Idle,L"30"}};s.order=Oldest;break;
    case 1:s.rules={{Night,L"3"}};s.order=AfterDark;break;
    case 2:s.rules={{Added,L"7"}};s.order=Imported;break;
    case 3:s.rules={{Unliked},{Plays,L"5"}};break;
    case 4:s.rules={{Year,L"5"}};s.order=PreviousYear;break;
    default:s.rules={{Liked}};break;
    }
    return s;
}
inline std::string encode(const std::vector<Spec>& mixes){
    auto data=Json::array();
    for(auto& s:mixes){
        auto rules=Json::array();
        for(auto& r:s.rules)rules.push_back(Json::array({r.kind,utf8(r.value)}));
        data.push_back(Json::array({s.id,utf8(s.name),s.any,s.order,s.limit,std::move(rules)}));
    }
    return data.dump();
}
inline std::vector<Spec> decode(std::string_view raw){
    std::vector<Spec> out;
    if(raw.empty())return out;
    auto data=Json::parse(raw);
    auto check=[](bool ok){if(!ok)throw std::runtime_error("Invalid Smart Mix rules");};
    check(data.is_array()&&data.size()<=maxLists);
    for(auto& row:data){
        check(row.is_array()&&row.size()==6&&row.at(5).is_array()&&row.at(5).size()<=maxRules);
        Spec s{row.at(0).get<unsigned>(),wide(row.at(1).get<std::string>()),row.at(2).get<bool>(),
               row.at(3).get<int>(),row.at(4).get<int>()};
        for(auto& pair:row.at(5))s.rules.push_back({pair.at(0).get<int>(),wide(pair.at(1).get<std::string>())});
        check(s.id&&s.valid()&&std::ranges::find(out,s.id,&Spec::id)==out.end());
        out.push_back(std::move(s));
    }
    return out;
}
}
