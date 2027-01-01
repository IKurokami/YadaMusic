// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"

namespace pm::studioIcons {
// Matches src/plugins/studio_icons.cjs, using the Zed Material Icon Theme.
enum Icon {
    File,Cpp,H,Hpp,Lua,
    Json,Markdown,Readme,Html,Css,
    JavaScript,Image,Project,Source,SourceOpen,
    Images,ImagesOpen,Docs,DocsOpen,Config,
    ConfigOpen,Search,Console,FolderOpen,Folder
};
constexpr int columns=5,rows=5,cell=64;
static_assert(Folder+1==columns*rows);
constexpr Icon file(View name){
    if(name==L"README.md"||name==L"readme.md")return Readme;
    if(name.ends_with(L".cpp"))return Cpp;
    if(name.ends_with(L".h"))return H;
    if(name.ends_with(L".hpp")||name.ends_with(L".inl"))return Hpp;
    if(name.ends_with(L".lua"))return Lua;
    if(name.ends_with(L".json"))return Json;
    if(name.ends_with(L".md"))return Markdown;
    if(name.ends_with(L".html"))return Html;
    if(name.ends_with(L".css"))return Css;
    if(name.ends_with(L".js"))return JavaScript;
    if(name.ends_with(L".png"))return Image;
    return File;
}
constexpr View language(View name){
    switch(file(name)){
    case Lua:return L"Lua";
    case Json:return L"JSON";
    case Markdown:case Readme:return L"Markdown";
    case JavaScript:return L"JavaScript";
    case Html:return L"HTML";
    case Css:return L"CSS";
    case Image:return L"PNG";
    case Cpp:case H:case Hpp:return L"C++";
    default:return name==L"CMakeLists.txt"?L"CMake":L"Text";
    }
}
constexpr Icon group(int index,bool open){
    constexpr Icon groups[]={Source,Images,Docs,Config};
    return Icon(groups[index]+int(open));
}
inline std::string_view png(){
    auto resource=FindResourceW(nullptr,MAKEINTRESOURCEW(541),RT_RCDATA);
    auto data=resource?LoadResource(nullptr,resource):nullptr;
    auto bytes=data?static_cast<const char*>(LockResource(data)):nullptr;
    if(!bytes)return {};
    return {bytes,SizeofResource(nullptr,resource)};
}
}
