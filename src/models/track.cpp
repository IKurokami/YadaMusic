#include "models/track.h"
namespace pm {
void Track::prepare(){
    folded=searchKey(title+L"\n"+artist+L"\n"+album);
    description=title+L" · "+artist;
}
Str searchKey(View text){
    if(text.empty())return {};
    auto folded=lower(text);
    int n=NormalizeString(NormalizationD,folded.data(),int(folded.size()),nullptr,0);
    if(n<=0)return folded;
    Str result(n,0);n=NormalizeString(NormalizationD,folded.data(),int(folded.size()),result.data(),n);
    if(n<=0)return folded;
    result.resize(n);
    std::erase_if(result,[](wchar_t c){return c>=0x300&&c<=0x36f;});
    std::replace(result.begin(),result.end(),L'đ',L'd');
    return result;
}
Str lower(View input){
    Str s(input);if(!s.empty())CharLowerBuffW(s.data(),DWORD(s.size()));return s;
}
Str trim(View s){
    auto a=s.find_first_not_of(L" \r\n\t\ufeff");
    if(a==View::npos)return {};
    return Str(s.substr(a,s.find_last_not_of(L" \r\n\t")-a+1));
}
Str timeText(double seconds){
    auto t=int(std::clamp(seconds,0.,3599999.));
    return t>=3600?std::format(L"{}:{:02}:{:02}",t/3600,t/60%60,t%60):std::format(L"{}:{:02}",t/60,t%60);
}
}
