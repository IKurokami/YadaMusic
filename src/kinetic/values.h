// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <concepts>
#include <cstring>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Small native parameter blocks for the JIZURA expression packs. A block can
// carry named fields, a list of points or a compiled callback (for example the
// movement of a single glyph). Each thread owns its drawing scratch storage.
namespace pm::kinetic::expr {
using Text=std::wstring_view;
struct Key {
    Text text;
    uint32_t hash=2166136261u;
    constexpr explicit Key(Text s):text(s){
        for(auto c:s)hash=(hash^uint32_t(c))*16777619u;
    }
};
consteval Key operator""_k(const wchar_t* p,size_t n){return Key(Text(p,n));}

class Pool {
    struct Page{std::unique_ptr<std::byte[]> memory;size_t size;};
    std::vector<Page> pages;
    size_t page{},used{},allocated{};
    void* next(size_t bytes);
public:
    uint64_t sequence{};
    size_t footprint()const{return allocated;}
    void clear();
    void* reserve(size_t bytes){
        bytes=(bytes+15)&~size_t(15);
        if(page>=pages.size()||used+bytes>pages[page].size)return next(bytes);
        auto p=pages[page].memory.get()+used;used+=bytes;return p;
    }
    template<class T> T* make(T item){
        static_assert(std::is_trivially_destructible_v<T>);
        return ::new(reserve(sizeof(T))) T(std::move(item));
    }
    Text copy(Text text);
};
inline thread_local Pool* pool{};
struct Scope {
    Pool* saved;
    explicit Scope(Pool& current):saved(std::exchange(pool,&current)){}
    ~Scope(){pool=saved;}
    Scope(const Scope&)=delete;
};

struct Arguments;
struct Fields;
struct Entry;
struct V {
    enum Kind:uint8_t {Missing,Empty,Flag,Number,Label,Pattern,Group,List,Formula,Cache,Native};
    Kind kind=Missing;
    uint32_t count{};
    union {double scalar=0.;const wchar_t* chars;Fields* data;};
    constexpr V()=default;
    constexpr V(std::nullptr_t):kind(Empty){}
    constexpr V(bool b):kind(Flag),scalar(b?1.:0.){}
    template<class T> requires std::is_arithmetic_v<T>
    constexpr V(T n):kind(Number),scalar(double(n)){}
    explicit constexpr V(Text s):kind(Label),count(uint32_t(s.size())),chars(s.data()){}
    constexpr V(Kind k,Fields* f):kind(k),data(f){}
    constexpr bool present()const{return kind>Empty;}
    explicit operator bool()const{
        if(kind==Missing||kind==Empty)return false;
        if(kind==Number||kind==Flag)return scalar!=0&&!std::isnan(scalar);
        return kind!=Label||count!=0;
    }
    double number()const;
    double number(double fallback)const{return present()?number():fallback;}
    int integer()const;
    Text text()const;
    Text label()const{return kind==Label||kind==Pattern?Text(chars,count):Text{};}
    unsigned size()const;
    V get(Key k)const;
    V get(V key)const;
    V get(unsigned index)const;
    V& at(Key k)const;
    V& at(V key)const;
    V& at(unsigned index)const;
    V operator[](Key k)const{return get(k);}
    V operator[](V key)const{return get(key);}
    V operator[](unsigned index)const{return get(index);}
    V operator()(std::initializer_list<V> args={})const;
    V run(std::span<const V> args)const;
    V invoke(Key k,std::initializer_list<V> args={})const;
    V call(Key k,std::span<const V> args)const;
    bool has(Key k)const;
    void setSize(unsigned n)const;
    void push(V value)const;
    std::span<V> items()const;
    std::span<V> each()const;
    V& operator+=(V b);
    V& operator-=(V b);
    V& operator*=(V b);
    V& operator/=(V b);
    V& operator^=(V b);
    V operator++(int){auto v=*this;*this+=1;return v;}
    V operator--(int){auto v=*this;*this-=1;return v;}
    V operator++(){return *this+=1;}
    V operator--(){return *this-=1;}
};
static_assert(sizeof(V)==16&&std::is_trivially_copyable_v<V>);
constexpr V operator""_v(const wchar_t* p,size_t n){return V(Text(p,n));}
struct Arguments {
    std::span<const V> values;
    V operator[](size_t i)const{return i<values.size()?values[i]:V{};}
    size_t size()const{return values.size();}
};
template<class F>struct OnExit {F f;~OnExit(){f();}};
struct Entry {Key key;V value;};
struct Fields {
    Entry* fields{};
    uint32_t length{},space{};
    V* list{};
    uint32_t used{},capacity{};
    void* pointer{};
    V (*apply)(void*,Arguments){};
    V (*method)(V,Key,Arguments){};
    uint64_t sequence{};
};
V record(std::initializer_list<Entry> fields={});
V list(std::initializer_list<V> init={});
V array(V size);
V cache();
V collection(V initial);
inline V mapOf(V init){
    auto result=cache();
    for(auto pair:init.each())result.invoke(L"set"_k,{pair[0u],pair[1u]});
    return result;
}
inline V argsList(Arguments args,size_t first){
    auto result=list();for(size_t i=first;i<args.size();++i)result.push(args[i]);return result;
}
V copy(V value);
V assign(std::initializer_list<V>);
V flatten(std::initializer_list<V>);
V values(V obj);
V keys(V obj);
V entries(V obj);
V regex(Text pattern,Text flags);
V makePath();
V makeCanvas();
V makeMatrix(V value);
V nativeFunction(V(*fun)(void*,Arguments),void* ptr);
template<class F> void bindFormula(V fn,F f){
    static_assert(std::is_trivially_copyable_v<F>);
    fn.data->pointer=pool->make(f);
    fn.data->apply=[](void* object,Arguments a)->V{return (*static_cast<F*>(object))(a);};
}
inline V deferred(){return {V::Formula,pool->make(Fields{})};}
template<class F> V formula(F f){
    auto out=deferred();bindFormula(out,f);return out;
}
inline V V::run(std::span<const V> args)const{
    return kind==Formula&&data->apply?data->apply(data->pointer,Arguments{args}):V{};
}
inline V V::operator()(std::initializer_list<V> args)const{return run(args);}
inline V V::invoke(Key k,std::initializer_list<V> args)const{return call(k,args);}
inline double V::number()const{
    if(kind==Number||kind==Flag)return scalar;
    if(kind==Empty)return 0;
    if(kind==Label&&count<96){
        wchar_t buf[96]{};
        label().copy(buf,count);
        return std::wcstod(buf,nullptr);
    }
    return std::numeric_limits<double>::quiet_NaN();
}
inline int V::integer()const{
    double n=number();
    return n>=-9.e18&&n<9.e18?int(int64_t(n)):0;
}
inline unsigned V::size()const{
    if(kind==Label)return count;
    return kind>=Group?data->used:0;
}
inline std::span<V> V::items()const{
    return kind>=Group?std::span<V>(data->list,data->used):std::span<V>{};
}
inline V string(V v){return V(v.text());}
inline V own(Text s){return V(pool->copy(s));}
inline V join(Text a,Text b){
    auto n=a.size()+b.size();
    if(n>1048576)throw std::length_error("Lyric field");
    auto dst=static_cast<wchar_t*>(pool->reserve((n+1)*sizeof(wchar_t)));
    if(!a.empty())a.copy(dst,a.size());
    if(!b.empty())b.copy(dst+a.size(),b.size());
    dst[n]=0;return V(Text(dst,n));
}
inline V operator+(V a,V b){return a.kind==V::Label||b.kind==V::Label?join(a.text(),b.text()):V(a.number()+b.number());}
inline V operator-(V a,V b){return a.number()-b.number();}
inline V operator*(V a,V b){return a.number()*b.number();}
inline V operator/(V a,V b){return a.number()/b.number();}
inline V operator%(V a,V b){return std::fmod(a.number(),b.number());}
inline V operator-(V a){return -a.number();}
inline V operator+(V a){return a.number();}
inline V operator|(V a,V b){return a.integer()|b.integer();}
inline V operator&(V a,V b){return a.integer()&b.integer();}
inline V operator^(V a,V b){return a.integer()^b.integer();}
inline V operator>>(V a,V b){return a.integer()>>(b.integer()&31);}
inline V operator<<(V a,V b){return int(unsigned(a.integer())<<(b.integer()&31));}
inline V shift(V a,V b){return unsigned(a.integer())>>(b.integer()&31);}
inline V& V::operator+=(V b){return *this=*this+b;}
inline V& V::operator-=(V b){return *this=*this-b;}
inline V& V::operator*=(V b){return *this=*this*b;}
inline V& V::operator/=(V b){return *this=*this/b;}
inline V& V::operator^=(V b){return *this=*this^b;}
inline bool operator==(V a,V b){
    if(a.kind!=b.kind)return false;
    if(a.kind==V::Label||a.kind==V::Pattern)return a.label()==b.label();
    if(a.kind>=V::Group)return a.data==b.data;
    return a.scalar==b.scalar;
}
inline bool operator<(V a,V b){return a.number()<b.number();}
inline bool operator>(V a,V b){return a.number()>b.number();}
inline bool operator<=(V a,V b){return a.number()<=b.number();}
inline bool operator>=(V a,V b){return a.number()>=b.number();}
inline V fallback(V a,V b){return a.present()?a:b;}
inline V minimum(std::span<const V> vals){
    double r=INFINITY;for(auto v:vals)r=std::min(r,v.number());return r;
}
inline V maximum(std::span<const V> vals){
    double r=-INFINITY;for(auto v:vals)r=std::max(r,v.number());return r;
}
inline V minimum(std::initializer_list<V> a){return minimum(std::span<const V>(a));}
inline V maximum(std::initializer_list<V> a){return maximum(std::span<const V>(a));}
inline V sign(V a){return (a.number()>0)-(a.number()<0);}
inline V round(V a){return std::floor(a.number()+.5);}
inline V imul(V a,V b){return int(unsigned(a.integer())*unsigned(b.integer()));}
inline V fromCode(V c){wchar_t a=wchar_t(c.integer());return own({&a,1});}
inline V kindOf(V v){
    switch(v.kind){
    case V::Number:return L"number"_v;
    case V::Flag:return L"boolean"_v;
    case V::Formula:return L"function"_v;
    case V::Label:return L"string"_v;
    case V::Missing:return L"undefined"_v;
    default:return L"object"_v;
    }
}
V from(V obj,V transform={});
V parseInt(V input,V base=10);
void registerPacks(V root);
void installBase(V root);
void verifyBudget();
}
