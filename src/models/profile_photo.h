#pragma once
#include "platform.h"

namespace pm::yt {
// Only allow public, displayable profile images. Never follow a login or
// arbitrary app URL as an image, and do not store query strings.
inline bool profilePhotoUrl(View url){
    if(url.size()>2048||!(url.starts_with(L"https://lh3.googleusercontent.com/")||
        url.starts_with(L"https://yt3.googleusercontent.com/")||url.starts_with(L"https://yt3.ggpht.com/")))return false;
    if(url.find(L'/',8)+1>=url.size())return false;
    return std::ranges::all_of(url,[](wchar_t c){
        return c>32&&c<127&&c!=L'\\'&&c!=L'"'&&c!=L'?'&&c!=L'#'&&c!=L'@';
    });
}
inline Str profilePhoto(View candidate){
    return profilePhotoUrl(candidate)?Str(candidate):Str{};
}
}
