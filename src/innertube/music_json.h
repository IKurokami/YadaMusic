#pragma once
#include "platform.h"
#include <nlohmann/json.hpp>
#include <charconv>
#include <expected>

namespace pm::yt {
using Json=nlohmann::json;
// Read-only nodes borrow the owning document. Missing or mistyped renderer
// paths produce an empty view without copying a subtree or creating a key.
class Node {
    const Json* value{};
public:
    Node()=default;
    Node(std::nullptr_t){}
    Node(const Json& data):value(&data){}
    explicit operator bool()const{return value!=nullptr;}
    const Json& operator*()const{return *value;}
    const Json* operator->()const{return value;}
};
inline Node member(Node o,std::string_view key){
    if(!o||!o->is_object())return {};
    auto i=o->find(key);
    return i!=o->end()?Node(*i):Node{};
}
inline Str str(Node o,std::string_view key){
    auto v=member(o,key);
    return v&&v->is_string()?wide(v->get_ref<const std::string&>()):Str{};
}
inline Node obj(Node v){return v&&v->is_object()?v:Node{};}
inline Node sub(Node o,std::string_view key){return obj(member(o,key));}
inline Node path(Node o,std::initializer_list<std::string_view> keys){
    for(auto key:keys){o=sub(o,key);if(!o)break;}
    return o;
}
inline Node array(Node o,std::string_view key){
    auto v=member(o,key);
    return v&&v->is_array()?v:Node{};
}
inline Node at(Node o,std::string_view key,size_t index=0){
    auto a=array(o,key);
    return a&&index<a->size()?obj((*a)[index]):Node{};
}
inline bool flag(Node o,std::string_view key){
    auto v=member(o,key);
    return v&&v->is_boolean()&&v->get<bool>();
}
inline uint64_t number(Node o,std::string_view key){
    auto v=member(o,key);
    if(!v)return 0;
    constexpr uint64_t max=9007199254740991ull;
    if(v->is_number_unsigned()){
        auto n=v->get<uint64_t>();return n<=max?n:0;
    }
    if(v->is_number_integer()){
        auto n=v->get<int64_t>();return n>0&&uint64_t(n)<=max?uint64_t(n):0;
    }
    if(!v->is_string())return 0;
    auto& s=v->get_ref<const std::string&>();
    if(s.empty()||s.size()>16)return 0;
    uint64_t n{};
    auto [end,error]=std::from_chars(s.data(),s.data()+s.size(),n);
    return error==std::errc{}&&end==s.data()+s.size()&&n<=max?n:0;
}
inline void put(Json& o,const char* key,View value){o[key]=utf8(value);}
inline void boolean(Json& o,const char* key,bool value){o[key]=value;}
enum class JsonError {TooLarge,Unreadable,TooComplex};
std::expected<Json,JsonError> readDocument(std::string_view bytes);
Json parse(std::string_view bytes);
}
