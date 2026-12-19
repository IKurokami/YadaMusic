// SPDX-License-Identifier: GPL-3.0-only
// Word grouping adapted from JIZURA 0.14.0, 08_planner (MIT).
// Windows ICU supplies the same Unicode word-break operation natively.
#include "kinetic/values.h"
#include <windows.h>
#include <icu.h>

namespace pm::kinetic::expr {
namespace {
enum class Script { Space,Mark,Han,Hiragana,Katakana,Latin,Other };
bool ideograph(wchar_t c){return (c>=0x3400&&c<=0x9fff)||c==0x3005;}
bool latin(wchar_t c){
    return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||
        (c>=0xc0&&c<=0x24f)||(c>=0x1e00&&c<=0x1eff);
}
Script script(Text s){
    if(std::ranges::all_of(s,[](auto c){return u_isUWhiteSpace(c);}))return Script::Space;
    if(std::ranges::all_of(s,[](auto c){return u_ispunct(c);}))return Script::Mark;
    if(std::ranges::any_of(s,ideograph))return Script::Han;
    if(std::ranges::all_of(s,[](auto c){return (c>=0x3041&&c<=0x309f)||c==0x30fc;}))return Script::Hiragana;
    if(std::ranges::all_of(s,[](auto c){return c>=0x30a0&&c<=0x30ff;}))return Script::Katakana;
    if(std::ranges::any_of(s,latin))return Script::Latin;
    return Script::Other;
}
V segments(Text text,Text lang){
    auto out=list();
    if(text.empty()||text.size()>16384)return out;
    // Store only integer endpoints between draws. Views into a frame's
    // scratch arena must never survive a seek or a track change.
    struct Boundaries {std::wstring source;std::string locale;std::vector<int> cuts;};
    thread_local Boundaries last;
    const char* locale=lang==L"ko"?"ko":lang.starts_with(L"zh")?"zh":lang==L"ja"?"ja":"en";
    if(last.source!=text||last.locale!=locale){
        last.source=text;last.locale=locale;last.cuts.clear();
        UErrorCode error=U_ZERO_ERROR;
        static_assert(sizeof(UChar)==sizeof(wchar_t));
        std::unique_ptr<UBreakIterator,decltype(&ubrk_close)> iterator(
            ubrk_open(UBRK_WORD,locale,reinterpret_cast<const UChar*>(text.data()),int32_t(text.size()),&error),ubrk_close);
        if(U_SUCCESS(error)&&iterator){
            ubrk_first(iterator.get());
            for(auto i=ubrk_next(iterator.get());i!=UBRK_DONE;i=ubrk_next(iterator.get()))last.cuts.push_back(i);
        }
    }
    if(last.cuts.empty())return list({V(text)});
    size_t start=0;
    for(auto end:last.cuts){
        out.push(V(text.substr(start,end-start)));
        start=end;
    }
    return out;
}
V chunks(V root,V source){
    struct Unit {std::wstring text;Script script;bool kana=false,afterSpace=false,open=false;};
    std::vector<Unit> grouped;
    bool gap=false;
    auto start=[&](Text word,Script type,bool open=false){
        grouped.push_back({std::wstring(word),type,type==Script::Hiragana,gap,open});gap=false;
    };
    auto parts=segments(source.label(),root[L"lang"_k].label());
    for(auto part:parts.items()){
        auto word=part.label();if(word.empty())continue;
        auto type=script(word);
        if(type==Script::Space){gap=true;continue;}
        if(type==Script::Mark){
            for(auto ch:word){
                bool opening=Text(L"「『（［【〈《“‘([{").contains(ch)||((ch==L'"'||ch==L'\'')&&(gap||grouped.empty()));
                if(grouped.empty()||(opening&&!grouped.back().open))start(Text(&ch,1),type,opening);
                else grouped.back().text+=ch;
            }
            continue;
        }
        if(gap||grouped.empty()){start(word,type);continue;}
        auto& last=grouped.back();
        if(last.open){
            last.text+=word;last.open=false;last.script=type;last.kana=type==Script::Hiragana;
        }else if(type==Script::Hiragana&&(word.size()<=3||!last.kana||
                 (last.script==type&&last.text.size()+word.size()<=4))){
            last.text+=word;last.kana=true;
        }else if(type==last.script&&(type==Script::Katakana||type==Script::Latin||
                 (type==Script::Han&&!last.kana&&last.text.size()+word.size()<=6))){
            last.text+=word;
        }else start(word,type);
    }
    std::vector<Unit> pieces;
    for(auto& unit:grouped){
        auto& s=unit.text;
        if(s.size()<=10){pieces.push_back(std::move(unit));continue;}
        if(unit.script==Script::Latin||(s.front()>=0xac00&&s.front()<=0xd7af)){
            size_t from=0;
            for(size_t i=0;i<s.size();++i)if(Text(L"-‐–—").contains(s[i])||i+1==s.size()){
                pieces.push_back({s.substr(from,i-from+1),unit.script,false,!from&&unit.afterSpace});from=i+1;
            }
        }else{
            auto n=(s.size()+7)/8;
            auto rows=root[L"splitLines"_k]({V(s),(s.size()+n-1)/n}).invoke(L"split"_k,{L"\n"_v});
            for(auto row:rows.items())if(row)pieces.push_back({std::wstring(row.label()),unit.script});
        }
    }
    for(size_t i=pieces.size();i>1;--i){
        auto& a=pieces[i-2];auto& b=pieces[i-1];
        if(b.text.size()!=1||ideograph(b.text[0])||a.text.empty())continue;
        bool word=latin(b.text[0])||(b.text[0]>=0xac00&&b.text[0]<=0xd7af);
        if(word&&b.afterSpace&&i<pieces.size()&&Text(L".,!?;:…”’\"')]」』）").contains(a.text.back())){
            pieces[i].text=b.text+L" "+pieces[i].text;pieces[i].afterSpace=true;
        }else{
            if(word&&(b.afterSpace||latin(a.text.back()))&&!Text(L"-‐–—").contains(a.text.back()))a.text+=L' ';
            a.text+=b.text;
        }
        pieces.erase(pieces.begin()+i-1);
    }
    auto result=list();
    for(auto& part:pieces)result.push(own(part.text));
    return result.size()?result:list({source});
}
}
void installPhrasing(V root){
    root.at(L"segments"_k)=formula([root](Arguments args){return segments(args[0].label(),root[L"lang"_k].label());});
    root.at(L"chunkText"_k)=formula([root](Arguments args){return chunks(root,args[0]);});
}
}
