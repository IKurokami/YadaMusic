// SPDX-License-Identifier: GPL-3.0-only
#include "kinetic/values.h"
#include <charconv>
#include <cwctype>
#include <regex>
#include <unordered_map>
namespace pm::kinetic::expr {
namespace {
thread_local uint64_t serial;
thread_local unsigned operations;
constexpr unsigned maxCount=1u<<20;
void checkCount(size_t n){
    if(n>maxCount)throw std::length_error("Excessive lyric geometry");
}
template<class T> T* storage(size_t count){
    checkCount(count);
    return static_cast<T*>(pool->reserve(sizeof(T)*count));
}
void grow(Fields& d,unsigned n){
    if(n<=d.capacity)return;
    auto cap=std::max(n,std::max(4u,d.capacity+d.capacity/2));
    auto p=storage<V>(cap);
    if(d.used)std::copy_n(d.list,d.used,p);
    d.list=p;d.capacity=cap;
}
V& field(Fields& d,Key k){
    for(unsigned i=0;i<d.length;i++){
        auto& e=d.fields[i];
        if(e.key.hash==k.hash&&e.key.text==k.text)return e.value;
    }
    if(d.space==d.length){
        auto space=std::max(4u,d.space*2);
        auto fields=storage<Entry>(space);
        if(d.length)std::copy_n(d.fields,d.length,fields);
        d.fields=fields;d.space=space;
    }
    d.fields[d.length]={k,{}};
    return d.fields[d.length++].value;
}
V& discard(){
    static thread_local V ignore;
    ignore=V{};return ignore;
}
int indexOf(V v,int n,int def){
    if(!v.present())return def;
    auto i=v.integer();return i<0?std::max(0,n+i):std::min(n,i);
}
V formatNumber(double x,int digits=-1,int radix=10){
    char buf[96]{};
    auto stop=buf+sizeof buf;
    auto conversion=radix!=10?std::to_chars(buf,stop,V(x).integer(),radix):
        digits>=0?std::to_chars(buf,stop,x,std::chars_format::fixed,std::min(digits,16)):
        std::to_chars(buf,stop,x,std::chars_format::general);
    if(conversion.ec!=std::errc{})return L"0"_v;
    auto size=conversion.ptr-buf;
    auto p=storage<wchar_t>(size+1);
    for(ptrdiff_t i=0;i<size;++i)p[i]=buf[i];
    p[size]=0;return V(Text(p,size));
}
const std::wregex& expression(V v){
    static thread_local std::unordered_map<std::wstring,std::wregex> compiled;
    auto key=std::wstring(v.label());
    auto pos=compiled.find(key);
    if(pos==compiled.end()){
        auto flags=std::regex_constants::ECMAScript|std::regex_constants::optimize;
        // All patterns are constant expressions supplied by the packs.
        auto source=std::wstring(v.label());
        if(source.starts_with(L"(?i)")){source.erase(0,4);flags|=std::regex_constants::icase;}
        pos=compiled.emplace(key,std::wregex(source,flags)).first;
    }
    return pos->second;
}
bool spaces(Text re){
    return re==LR"(\s+)"||re==LR"(\s)"||re==LR"([\s　]+)"||re==LR"([\s\u3000]+)";
}
V split(Text s,V delimiter){
    auto out=list();
    auto d=delimiter.label();
    if(delimiter.kind==V::Pattern){
        if(spaces(d)){
            size_t start=0;
            for(size_t i=0;i<s.size();++i)if(std::iswspace(s[i])||s[i]==0x3000){
                out.push(V(s.substr(start,i-start)));
                while(i+1<s.size()&&(std::iswspace(s[i+1])||s[i+1]==0x3000))++i;
                start=i+1;
            }
            out.push(V(s.substr(start)));return out;
        }
        std::wcregex_token_iterator it(s.data(),s.data()+s.size(),expression(delimiter),-1),end;
        for(;it!=end;++it)out.push(V(Text(it->first,it->length())));
    }else if(!delimiter.present())out.push(V(s));
    else if(d.empty()){for(size_t i=0;i<s.size();++i)out.push(V(s.substr(i,1)));}
    else{
        for(;;){
            auto i=s.find(d);
            out.push(V(s.substr(0,i)));if(i==Text::npos)break;
            s.remove_prefix(i+d.size());
        }
    }
    return out;
}
V stringCall(V input,Text op,Arguments a){
    auto s=input.label();
    if(op==L"trim"){
        while(!s.empty()&&std::iswspace(s.front()))s.remove_prefix(1);
        while(!s.empty()&&std::iswspace(s.back()))s.remove_suffix(1);
        return V(s);
    }
    if(op==L"slice"||op==L"substring"){
        int i=indexOf(a[0],int(s.size()),0),end=indexOf(a[1],int(s.size()),int(s.size()));
        return V(s.substr(i,std::max(0,end-i)));
    }
    if(op==L"split")return split(s,a[0]);
    if(op==L"includes")return s.contains(a[0].text());
    if(op==L"startsWith")return s.starts_with(a[0].text());
    if(op==L"endsWith")return s.ends_with(a[0].text());
    if(op==L"indexOf")return int(s.find(a[0].text()));
    if(op==L"toUpperCase"||op==L"toLowerCase"){
        auto dst=storage<wchar_t>(s.size()+1);
        for(size_t i=0;i<s.size();++i)dst[i]=op==L"toUpperCase"?std::towupper(s[i]):std::towlower(s[i]);
        dst[s.size()]=0;return V(Text(dst,s.size()));
    }
    if(op==L"codePointAt"||op==L"charCodeAt"||op==L"charAt"){
        auto index=unsigned(a[0].integer());if(index>=s.size())return {};
        if(op==L"charAt")return V(s.substr(index,1));
        auto code=s[index];
        if(op==L"codePointAt"&&code>=0xd800&&code<0xdc00&&index+1<s.size())
            return 0x10000+(code-0xd800)*1024+s[index+1]-0xdc00;
        return code;
    }
    if(op==L"padStart"||op==L"repeat"){
        Text fill=op==L"repeat"?s:a[1].present()?a[1].text():L" ";
        auto n=size_t(std::max(0,a[0].integer()));
        if(fill.empty())return input;
        if(op==L"repeat"){n*=s.size();s={};}
        if(n<=s.size())return V(s);
        auto dst=storage<wchar_t>(n+1);
        for(size_t i=0;i<n-s.size();++i)dst[i]=fill[i%fill.size()];
        if(!s.empty())s.copy(dst+n-s.size(),s.size());
        dst[n]=0;return V(Text(dst,n));
    }
    if(op==L"replace"){
        auto pattern=a[0].label();
        if(a[0].kind==V::Pattern){
            if(spaces(pattern)){
                std::wstring out;bool gap=false;
                for(auto ch:s){
                    if(std::iswspace(ch)||ch==0x3000){
                        if(!gap||pattern==LR"(\s)")out+=a[1].label();
                        gap=true;
                    }else{out+=ch;gap=false;}
                }
                return own(out);
            }
            return own(std::regex_replace(std::wstring(s),expression(a[0]),std::wstring(a[1].text())));
        }
        auto at=s.find(pattern);if(at==Text::npos)return input;
        return join(join(s.substr(0,at),a[1].text()).label(),s.substr(at+pattern.size()));
    }
    if(op==L"match"){
        auto result=list();
        std::wcregex_iterator it(s.data(),s.data()+s.size(),expression(a[0])),end;
        for(;it!=end;++it)result.push(own(it->str()));
        return result.size()?result:V(nullptr);
    }
    if(op==L"toString")return input;
    return {};
}
}
void verifyBudget(){
    if(++operations>2000000)throw std::length_error("Lyric operation budget");
}
void Pool::clear(){page=used=0;sequence=++serial;operations=0;}
void* Pool::next(size_t bytes){
    if(page<pages.size())++page;
    used=0;
    while(page<pages.size()&&pages[page].size<bytes)++page;
    if(page>=pages.size()){
        auto pageSize=std::max<size_t>(262144,bytes);
        if(allocated+pageSize>96*1024*1024)throw std::bad_alloc();
        pages.push_back({std::make_unique_for_overwrite<std::byte[]>(pageSize),pageSize});
        allocated+=pageSize;
    }
    used=bytes;return pages[page].memory.get();
}
Text Pool::copy(Text text){
    if(text.empty())return {};
    auto p=storage<wchar_t>(text.size()+1);
    text.copy(p,text.size());p[text.size()]=0;return Text(p,text.size());
}
V nativeFunction(V(*fun)(void*,Arguments),void* ptr){
    auto out=deferred();out.data->pointer=ptr;out.data->apply=fun;return out;
}
V record(std::initializer_list<Entry> fields){
    V value{V::Group,pool->make(Fields{})};
    if(fields.size()){
        auto& d=*value.data;
        d.length=d.space=unsigned(fields.size());
        d.fields=storage<Entry>(d.length);std::copy(fields.begin(),fields.end(),d.fields);
    }
    return value;
}
V list(std::initializer_list<V> init){
    V value{V::List,pool->make(Fields{})};
    if(init.size()){
        value.setSize(unsigned(init.size()));
        std::copy(init.begin(),init.end(),value.data->list);
    }
    return value;
}
V array(V size){
    auto v=list();v.setSize(unsigned(std::max(0,size.integer())));return v;
}
V cache(){return {V::Cache,pool->make(Fields{})};}
V collection(V init){
    auto out=cache();out.count=1;
    for(auto v:init.each())out.invoke(L"add"_k,{v});
    return out;
}
V copy(V value){
    if(value.kind==V::List){
        V out=list();for(auto v:value.items())out.push(copy(v));return out;
    }
    if(value.kind==V::Group){
        V out=record();
        for(unsigned j=0;j<value.data->length;j++){
            auto e=value.data->fields[j];out.at(e.key)=copy(e.value);
        }
        return out;
    }
    return value;
}
V assign(std::initializer_list<V> values){
    if(!values.size())return {};
    V out=*values.begin();
    for(auto i=values.begin()+1;i!=values.end();++i)if(i->kind>=V::Group){
        for(unsigned j=0;j<i->data->length;++j){
            auto e=i->data->fields[j];out.at(e.key)=e.value;
        }
    }
    return out;
}
V flatten(std::initializer_list<V> values){
    V out=list();
    for(auto part:values)for(auto v:part.each())out.push(v);
    return out;
}
V keys(V obj){
    auto arr=list();
    if(obj.kind>=V::Group)for(unsigned i=0;i<obj.data->length;++i)arr.push(V(obj.data->fields[i].key.text));
    return arr;
}
V values(V obj){
    auto arr=list();
    if(obj.kind>=V::Group)for(unsigned i=0;i<obj.data->length;++i)arr.push(obj.data->fields[i].value);
    return arr;
}
V entries(V obj){
    auto arr=list();
    if(obj.kind>=V::Group)for(unsigned i=0;i<obj.data->length;++i){
        auto e=obj.data->fields[i];arr.push(list({V(e.key.text),e.value}));
    }
    return arr;
}
V regex(Text pattern,Text flags){
    V v(pattern);
    if(flags.contains('i'))v=join(L"(?i)",pattern);
    v.kind=V::Pattern;return v;
}
V from(V obj,V transform){
    auto out=list();
    if(obj.kind==V::Group){
        auto n=obj[L"length"_k].integer();checkCount(n);
        for(int i=0;i<n;++i)out.push(transform.present()?transform({obj[i],i}):obj[i]);
    }else{
        unsigned n=0;
        for(auto v:obj.each()){out.push(transform.present()?transform({v,n}):v);++n;}
    }
    return out;
}
V parseInt(V input,V base){
    auto text=std::wstring(input.text());
    return std::wcstol(text.c_str(),nullptr,std::clamp(base.integer(),2,36));
}
Text V::text()const{
    if(kind==Label||kind==Pattern)return label();
    if(kind==Number)return formatNumber(scalar).label();
    if(kind==Flag)return scalar?L"true":L"false";
    return {};
}
V V::get(Key k)const{
    if(k.text==L"length"&&(kind==Label||kind==List))return size();
    if(k.text==L"size"&&kind==Cache)return size()/2;
    if(kind<Group)return {};
    for(unsigned i=0;i<data->length;++i){
        auto& e=data->fields[i];
        if(e.key.hash==k.hash&&e.key.text==k.text)return e.value;
    }
    return {};
}
bool V::has(Key k)const{return get(k).kind!=Missing;}
V V::get(unsigned index)const{
    if(kind==Label)return index<count?V(Text(chars+index,1)):V{};
    return kind>=Group&&index<data->used?data->list[index]:V{};
}
V V::get(V key)const{
    if(key.kind==Number&&(kind==List||kind==Label||kind==Native))return get(unsigned(key.integer()));
    return get(Key(key.text()));
}
V& V::at(Key k)const{
    if(kind<Group)return discard();
    return field(*data,k);
}
V& V::at(unsigned index)const{
    if(kind<Group||index>=maxCount)return discard();
    if(index>=data->used)setSize(index+1);
    return data->list[index];
}
V& V::at(V key)const{
    if(key.kind==Number&&(kind==List||kind==Native))return at(unsigned(key.integer()));
    return at(Key(key.text()));
}
void V::setSize(unsigned n)const{
    if(kind<Group)return;
    grow(*data,n);
    if(n>data->used)std::fill(data->list+data->used,data->list+n,V{});
    data->used=n;
}
void V::push(V v)const{
    if(kind<Group)return;
    grow(*data,data->used+1);
    data->list[data->used++]=v;
}
std::span<V> V::each()const{
    if(kind==Cache){
        auto out=list();
        for(unsigned i=0;i+1<data->used;i+=2)
            if(data->list[i].present())out.push(count?data->list[i]:list({data->list[i],data->list[i+1]}));
        return out.items();
    }
    if(kind!=Label)return items();
    // Keep UTF-16 surrogate pairs, variation selectors and nonspacing marks
    // together when an effect iterates the letters of a lyric.
    auto out=list();
    for(unsigned i=0;i<count;){
        unsigned a=i;
        do{
            auto c=chars[i++];
            if(c>=0xd800&&c<0xdc00&&i<count&&chars[i]>=0xdc00&&chars[i]<0xe000)++i;
            if(i>=count)break;
            wchar_t next=chars[i];
            if(next==0x200d&&i+1<count){++i;continue;}
            if((next>=0x300&&next<=0x36f)||(next>=0xfe00&&next<=0xfe0f))continue;
            break;
        }while(i<count);
        out.push(V(Text(chars+a,i-a)));
    }
    return out.items();
}
V V::call(Key key,std::span<const V> args)const{
    const auto op=key.text;
    Arguments a{args};
    if(kind==Label)return stringCall(*this,op,a);
    if(kind==Number){
        if(op==L"toFixed")return formatNumber(scalar,a[0].integer());
        if(op==L"toString")return formatNumber(scalar,-1,std::clamp(a[0].present()?a[0].integer():10,2,36));
        if(op==L"toLocaleString"){
            auto decimal=formatNumber(scalar);
            if(a[0]!=L"en-US"_v||!std::isfinite(scalar)||std::abs(scalar)<1000)return decimal;
            std::wstring formatted(decimal.label());
            auto end=formatted.find(L'.');
            if(end==Text::npos)end=formatted.size();
            for(size_t i=end;i>3+unsigned(scalar<0);i-=3)formatted.insert(i-3,1,L',');
            return own(formatted);
        }
    }
    if(kind==Pattern){
        auto s=a[0].text();
        if(op==L"test"){
            if(spaces(label()))return std::ranges::any_of(s,[](wchar_t ch){return std::iswspace(ch)||ch==0x3000;});
            return !s.empty()&&std::regex_search(s.data(),s.data()+s.size(),expression(*this));
        }
        if(op==L"exec"&&!s.empty()){
            std::wcmatch match;
            if(!std::regex_search(s.data(),s.data()+s.size(),match,expression(*this)))return nullptr;
            auto result=list();for(auto& m:match)result.push(own(m.str()));return result;
        }
    }
    if(kind<Group)return {};
    if(data->method)return data->method(*this,key,a);
    if(kind==Cache){
        // A pack's intermediate paths and boxes belong to one paint pass.
        if(data->sequence!=pool->sequence){
            *data=Fields{};data->sequence=pool->sequence;
        }
        if(op==L"clear"){data->used=0;return {};}
        if(op==L"entries"){
            auto out=list();
            for(unsigned i=0;i+1<data->used;i+=2)
                if(data->list[i].present())out.push(list({data->list[i],data->list[i+1]}));
            return out;
        }
        if(op==L"keys"||op==L"values"){
            auto out=list();
            for(unsigned j=op==L"keys"?0:1;j<data->used;j+=2)out.push(data->list[j]);
            return out;
        }
        for(unsigned i=0;i+1<data->used;i+=2)if(data->list[i]==a[0]){
            if(op==L"get")return data->list[i+1];
            if(op==L"has")return true;
            if(op==L"delete"){data->list[i]=V{};data->list[i+1]=V{};return true;}
            data->list[i+1]=a[1];return *this;
        }
        if(op==L"has")return false;
        if(op==L"set"||op==L"add"){push(a[0]);push(op==L"add"?a[0]:a[1]);return *this;}
        return {};
    }
    if(kind!=List){
        if(op==L"call"&&kind==Formula)return run(args.subspan(std::min<size_t>(1,args.size())));
        return get(key).run(args);
    }
    auto n=size();
    if(op==L"push"){for(auto v:args)push(v);return size();}
    if(op==L"pop"||op==L"shift"){
        if(!n)return {};
        V v=get(op==L"pop"?n-1:0u);
        if(op==L"shift")std::move(data->list+1,data->list+n,data->list);
        --data->used;return v;
    }
    if(op==L"unshift"){
        setSize(n+unsigned(args.size()));
        std::move_backward(data->list,data->list+n,data->list+size());
        std::copy(args.begin(),args.end(),data->list);return size();
    }
    if(op==L"fill"){
        auto first=indexOf(a[1],n,0),last=indexOf(a[2],n,n);
        if(last>first)std::fill(data->list+first,data->list+last,a[0]);return *this;
    }
    if(op==L"at"){auto i=a[0].integer();return get(i<0?n+i:unsigned(i));}
    if(op==L"reverse"){std::ranges::reverse(items());return *this;}
    if(op==L"sort"){
        auto compare=a[0];
        std::ranges::stable_sort(items(),[compare](V l,V r){
            return compare?compare({l,r}).number()<0:l.text()<r.text();
        });return *this;
    }
    if(op==L"slice"||op==L"splice"){
        int start=indexOf(a[0],n,0);
        int end=op==L"slice"?indexOf(a[1],n,n):start+indexOf(a[1],n-start,n-start);
        auto sub=list();
        for(int i=start;i<end;++i)sub.push(get(unsigned(i)));
        if(op==L"splice"){
            auto add=unsigned(args.size()>2?args.size()-2:0);
            unsigned left=n-end,total=start+add+left;
            if(total>n)setSize(total);
            if(left)std::memmove(data->list+start+add,data->list+end,left*sizeof(V));
            for(unsigned i=0;i<add;++i)data->list[start+i]=a[i+2];
            data->used=total;
        }
        return sub;
    }
    if(op==L"join"){
        auto sep=a[0].present()?a[0].text():L",";
        std::wstring out;
        for(unsigned i=0;i<n;i++){
            if(i)out+=sep;
            out+=get(i).text();checkCount(out.size());
        }
        return own(out);
    }
    if(op==L"includes"||op==L"indexOf"){
        int found=-1;
        for(unsigned i=0;i<n;++i)if(get(i)==a[0]){found=i;break;}
        return op==L"includes"?V(found!=-1):V(found);
    }
    if(op==L"concat"){
        auto out=list();for(auto v:items())out.push(v);
        for(auto next:args)if(next.kind==List){for(auto v:next.items())out.push(v);}else out.push(next);
        return out;
    }
    if(op==L"reduce"){
        V acc=args.size()>1?a[1]:get(0u);
        for(unsigned i=args.size()>1?0:1;i<n;++i)acc=a[0]({acc,get(i),i,*this});
        return acc;
    }
    if(op==L"keys"||op==L"values"||op==L"entries"){
        auto out=list();
        for(unsigned i=0;i<n;++i)out.push(op==L"keys"?V(i):op==L"values"?get(i):list({i,get(i)}));
        return out;
    }
    V out=op==L"map"||op==L"filter"||op==L"flatMap"?list():V{};
    for(unsigned i=0;i<n;++i){
        auto item=get(i);auto result=a[0]({item,i,*this});
        if(op==L"every"&&!result)return false;
        if(op==L"some"&&result)return true;
        if(op==L"find"&&result)return item;
        if(op==L"findIndex"&&result)return i;
        if(op==L"map")out.push(result);
        if(op==L"filter"&&result)out.push(item);
        if(op==L"flatMap"){
            if(result.kind==List){for(auto v:result.items())out.push(v);}
            else out.push(result);
        }
    }
    if(op==L"every")return true;
    if(op==L"some")return false;
    if(op==L"findIndex")return -1;
    return out;
}
}
