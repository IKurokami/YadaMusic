#include "models/track.h"
namespace pm {
ArtistCredits artistNames(View text,View firstChannel,bool legacyMusic){
    // Older Music records joined the linked runs with ", " but saved only
    // the first channel. Never copy that ID to a guest artist. A local tag
    // may contain a comma, slash or ampersand as part of a single band name.
    ArtistCredits result;
    auto folded=lower(text);
    constexpr View separators[]={L";",L" feat. ",L" feat ",L" ft. ",L" ft ",L" featuring "};
    size_t first=0;
    while(first<text.size()&&result.size()<48){
        auto end=legacyMusic?folded.find(L", ",first):Str::npos;
        size_t width=2;
        for(auto sep:separators){
            if(auto pos=folded.find(sep,first);pos<end){end=pos;width=sep.size();}
        }
        auto name=trim(text.substr(first,end-first));
        if(!name.empty()&&std::ranges::find(result,name,&ArtistCredit::name)==result.end())
            result.push_back({std::move(name),result.empty()?Str(firstChannel):Str{}});
        if(end==Str::npos)break;
        first=end+width;
    }
    return result;
}
bool Track::hasArtist(View name)const{
    return artist==name||std::ranges::find(credits,name,&ArtistCredit::name)!=credits.end();
}
static void foldSearchKey(Str& folded){
    if(folded.empty())return;
    CharLowerBuffW(folded.data(),DWORD(folded.size()));
    if(std::ranges::all_of(folded,[](wchar_t c){return c<128;}))return;
    int n=NormalizeString(NormalizationD,folded.data(),int(folded.size()),nullptr,0);
    if(n<=0)return;
    Str result(n,0);n=NormalizeString(NormalizationD,folded.data(),int(folded.size()),result.data(),n);
    if(n<=0)return;
    result.resize(n);
    std::erase_if(result,[](wchar_t c){return c>=0x300&&c<=0x36f;});
    std::replace(result.begin(),result.end(),L'đ',L'd');
    // Reuse the original string instead of retaining the normalization buffer.
    folded.assign(result);
}
void Track::prepare(bool describe){
    // A single local artist is already represented by artist. Only allocate
    // another list when the tag can contain one of the credit separators.
    constexpr View spaces=L" \r\n\t\ufeff";
    if(credits.empty()&&!artist.empty()&&(music()||artist.find_first_of(L";fF")!=Str::npos||
       spaces.contains(artist.front())||spaces.contains(artist.back()))){
        auto names=artistNames(artist,links().artistId,music());
        if(music()||names.size()!=1||names[0].name!=artist)credits=std::move(names);
    }
    folded.clear();
    folded.reserve(title.size()+artist.size()+album.size()+2);
    folded.append(title).append(L"\n").append(artist).append(L"\n").append(album);
    foldSearchKey(folded);
    description.clear();
    if(describe)label();
}
View Track::label(){
    if(description.empty()){
        description.reserve(title.size()+artist.size()+3);
        description.append(title).append(L" · ").append(artist);
    }
    return description;
}
Str searchKey(View text){
    Str key(text);
    foldSearchKey(key);
    return key;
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
