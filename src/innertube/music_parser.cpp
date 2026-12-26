#include "innertube/innertube.h"
#include "models/profile_photo.h"
#include "library.h"
#include <unordered_set>

namespace pm::yt::detail {
namespace {
template<class F>
void each(Node o,const char* key,F&& use,unsigned max=1024){
    auto a=array(o,key);if(!a)return;
    for(unsigned i=0,n=std::min(max,unsigned(a->size()));i<n;++i)if(auto row=obj((*a)[i]))use(row);
}
Node first(Node o,std::initializer_list<const char*> keys){
    for(auto key:keys)if(auto value=sub(o,key))return value;
    return nullptr;
}
Str label(Node text,size_t cap=1024){
    if(!text)return {};
    auto out=str(text,"simpleText");
    if(out.empty())out=str(text,"content");
    if(out.empty())each(text,"runs",[&](Node run){
        if(out.size()<cap)out+=str(run,"text").substr(0,cap-out.size());
    },128);
    if(out.size()>cap)out.resize(cap);
    std::erase(out,L'\0');
    return trim(out);
}
Str title(Node o,const char* key="title"){
    auto val=label(sub(o,key));
    return val.empty()?str(o,key).substr(0,1024):val;
}
Str thumbnailUrl(Node root){
    if(!root)return {};
    if(auto nested=first(root,{"musicThumbnailRenderer","croppedSquareThumbnailRenderer"}))root=nested;
    if(auto inner=sub(root,"thumbnail"))root=inner;
    Str url;uint64_t best=0;
    each(root,"thumbnails",[&](Node image){
        auto href=str(image,"url");auto w=number(image,"width");
        if(href.starts_with(L"//"))href=L"https:"+href;
        if(!artworkUrl(href))return;
        if(url.empty()||(best<512?w>best:(w>=512&&w<best))){best=w;url=std::move(href);}
    },24);
    return url;
}
Str thumbnail(Node renderer,bool channel){
    // Some artist renderers provide a separate portrait over a release
    // banner. Only prefer an explicit, usable image from this channel.
    if(channel){
        for(auto key:{"foregroundThumbnail","avatar"})
            if(auto url=thumbnailUrl(sub(renderer,key));!url.empty())return url;
    }
    return thumbnailUrl(first(renderer,{"thumbnail","thumbnailRenderer","foregroundThumbnail","musicThumbnailRenderer"}));
}
int clockSeconds(View input){
    int value=0,total=0,fields=0,digits=0;
    for(auto ch:input){
        if(ch>=L'0'&&ch<=L'9'){
            if(++digits>3)return 0;
            value=value*10+int(ch-L'0');
        }else if(ch==L':'&&digits&&fields<2){
            if(fields&&value>=60)return 0;
            ++fields;total=total*60+value;value=digits=0;
        }else return 0;
    }
    if(!fields||digits!=2||value>=60||total>10080)return 0;
    return total*60+value;
}
Str pageType(Node browse){
    return str(path(browse,{"browseEndpointContextSupportedConfigs","browseEndpointContextMusicConfig"}),"pageType");
}
Str videoType(Node watch){
    return str(path(watch,{"watchEndpointMusicSupportedConfigs","watchEndpointMusicConfig"}),"musicVideoType");
}
Node column(Node row,int index,bool fixed=false){
    return path(at(row,fixed?"fixedColumns":"flexColumns",index),
        {fixed?"musicResponsiveListItemFixedColumnRenderer":"musicResponsiveListItemFlexColumnRenderer","text"});
}
Entry browseTarget(Node browse){
    Entry e;
    auto id=str(browse,"browseId"),type=pageType(browse);
    if(id.empty()||id.size()>192)return {};
    if(id.starts_with(L"MPAD")||type==L"MUSIC_PAGE_TYPE_ARTIST_DISCOGRAPHY"||
       id.starts_with(L"FEmusic_new_releases"))e.kind=Kind::Category;
    else if(id.starts_with(L"MPRE")||type==L"MUSIC_PAGE_TYPE_ALBUM"||type==L"MUSIC_PAGE_TYPE_AUDIOBOOK")e.kind=Kind::Album;
    else if(id.starts_with(L"UC")||id.starts_with(L"MPLA")||type==L"MUSIC_PAGE_TYPE_ARTIST")e.kind=Kind::Channel;
    else if(id.starts_with(L"VL")||type==L"MUSIC_PAGE_TYPE_PLAYLIST"){
        if(id.starts_with(L"VL"))id.erase(0,2);
        e.kind=Kind::Playlist;
    }else if(id.starts_with(L"RD"))e.kind=Kind::Radio;
    else if(id.starts_with(L"FE")||id.starts_with(L"MPTR")||id.starts_with(L"VM"))e.kind=Kind::Category;
    else return {};
    e.id=std::move(id);
    e.params=str(browse,"params");
    if(!e.valid()||e.params.size()>4096)return {};
    return e;
}
void byline(Entry& e,Node text){
    if(!text)return;
    auto display=label(text);
    if(!display.empty()&&e.subtitle.empty())e.subtitle=display;
    ArtistCredits artists;
    Str plain;
    bool delimiter=false;
    each(text,"runs",[&](Node part){
        auto word=trim(str(part,"text"));
        if(word.empty())return;
        auto id=str(path(part,{"navigationEndpoint","browseEndpoint"}),"browseId");
        if(auto time=clockSeconds(word)){e.seconds=time;return;}
        if(id.starts_with(L"MPRE")){
            e.album=word.substr(0,512);e.albumId=id;return;
        }
        if(id.starts_with(L"UC")||id.starts_with(L"MPLA")){
            if(!Entry{Kind::Channel,id}.valid())id.clear();
            if(!std::ranges::any_of(artists,[&](auto& credit){
                return !id.empty()?credit.channel==id:credit.name==word;
            }))artists.push_back({word.substr(0,256),std::move(id)});
            return;
        }
        if(word==L"•"||word==L"·"){delimiter=!plain.empty();return;}
        if(!delimiter&&word!=L"Song"&&word!=L"Bài hát"&&word!=L"Video"&&word!=L"Episode"&&word!=L"Podcast"&&
           word!=L"Playlist"&&word!=L"Album"&&word!=L"Artist"&&
           word!=L"Danh sách phát"&&word!=L"Nghệ sĩ"&&!word.ends_with(L" lượt phát")&&!word.ends_with(L" lượt xem")&&
           word!=L"Single"&&word!=L"EP"&&word!=L"&"&&word!=L","&&!word.ends_with(L" plays")&&
           !word.ends_with(L" views")&&!word.ends_with(L" subscribers")&&!word.ends_with(L" monthly audience")&&
           !word.ends_with(L" monthly listeners")&&plain.empty())plain=word.substr(0,256);
    },48);
    // Radio rows can contain a shortened byline and a full set of linked
    // artists. Choose one complete set, without adding album or view runs.
    if(artists.size()>e.credits.size()){
        e.credits=std::move(artists);e.channel=e.credits.front().channel;
        e.artist.clear();
        for(auto& credit:e.credits){
            if(!e.artist.empty())e.artist+=L", ";
            e.artist+=credit.name;
        }
    }
    else if(e.artist.empty()&&!plain.empty())e.artist=std::move(plain);
    if(!e.seconds)e.seconds=clockSeconds(display);
}
Entry item(Node r,Filter filter){
    if(!r||str(r,"musicItemRendererDisplayPolicy").ends_with(L"GREY_OUT")||
       str(r,"playabilityStatus")==L"UNPLAYABLE"||flag(r,"unplayable"))return {};
    auto primary=column(r,0);
    if(!primary)primary=first(r,{"title","buttonText","headline"});
    auto link=first(r,{"navigationEndpoint","onTap","clickCommand"});
    auto textLink=sub(at(primary,"runs"),"navigationEndpoint");
    auto overlay=first(r,{"overlay","thumbnailOverlay"});
    auto play=path(overlay,{"musicItemThumbnailOverlayRenderer","content","musicPlayButtonRenderer","playNavigationEndpoint"});
    auto data=sub(r,"playlistItemData");
    Str id=str(data,"videoId"),type;
    if(id.empty())id=str(r,"videoId");
    Entry e;
    for(const auto& ep:{link,textLink,play}){
        if(!ep)continue;
        if(id.empty()){
            auto dest=browseTarget(sub(ep,"browseEndpoint"));
            if(dest.valid()){e=std::move(dest);break;}
        }
        auto watch=first(ep,{"watchEndpoint","watchPlaylistEndpoint"});
        if(!watch)continue;
        if(type.empty())type=videoType(watch);
        if(id.empty())id=str(watch,"videoId");
        auto playlist=str(watch,"playlistId");
        if(id.empty()&&!playlist.empty()&&!e.valid()){
            e.kind=playlist.starts_with(L"RD")?Kind::Radio:Kind::Playlist;
            e.id=playlist;e.params=str(watch,"params");
        }
    }
    if(!id.empty()){
        e.kind=type==L"MUSIC_VIDEO_TYPE_ATV"||type==L"MUSIC_VIDEO_TYPE_PRIVATELY_OWNED_TRACK"||
            (type.empty()&&filter==Filter::Songs)?Kind::Song:Kind::Video;
        e.id=id;
        e.item=str(data,"playlistSetVideoId");
        if(e.item.empty())e.item=str(r,"setVideoId");
    }
    if(!e.valid())return {};
    e.title=label(primary);
    if(e.title.empty())e.title=title(r);
    if(e.title.empty())return {};
    e.image=thumbnail(r,e.kind==Kind::Channel);
    e.seconds=clockSeconds(title(r,"lengthText"));
    if(!e.seconds)e.seconds=clockSeconds(label(column(r,0,true)));
    byline(e,column(r,1));byline(e,column(r,2));byline(e,column(r,3));
    byline(e,first(r,{"subtitle","shortBylineText","straplineTextOne"}));
    byline(e,sub(r,"longBylineText"));
    if(e.credits.empty())byline(e,sub(r,"byline"));
    if(e.artist.empty())e.artist=title(r,"byline");
    if(e.kind==Kind::Channel)e.artist=e.title;
    if(e.seconds==0)e.seconds=int(std::min<uint64_t>(604800,number(r,"lengthSeconds")));
    return e;
}
Str tokenOf(Node node){
    auto c=at(node,"continuations");
    auto t=str(first(c,{"nextContinuationData","nextRadioContinuationData","reloadContinuationData"}),"continuation");
    if(t.empty())t=str(path(node,{"continuationEndpoint","continuationCommand"}),"token");
    if(t.size()>16384)return {};
    return t;
}
Node sectionHeader(Node r){
    auto header=sub(r,"header");
    return first(header,{"musicCarouselShelfBasicHeaderRenderer","gridHeaderRenderer",
        "musicShelfHeaderRenderer","musicCardShelfHeaderBasicRenderer","musicHeaderRenderer"});
}
Node renderer(Node wrapper){
    auto row=first(wrapper,{"musicResponsiveListItemRenderer","musicTwoRowItemRenderer","musicMultiRowListItemRenderer",
        "playlistPanelVideoRenderer","musicNavigationButtonRenderer","musicCardShelfRenderer"});
    if(!row)row=path(wrapper,{"playlistPanelVideoWrapperRenderer","primaryRenderer","playlistPanelVideoRenderer"});
    return row;
}

RadioCommand radioCommand(Node action){
    if(auto inner=path(action,{"queueUpdateCommand","fetchContentsCommand"}))action=inner;
    auto watch=first(action,{"watchEndpoint","watchPlaylistEndpoint"});
    return {str(watch,"videoId"),str(watch,"playlistId"),str(watch,"params")};
}
bool disliked(Node row){
    bool skip=str(row,"likeStatus")==L"DISLIKE";
    each(path(row,{"menu","menuRenderer"}),"topLevelButtons",[&](Node button){
        if(str(sub(button,"likeButtonRenderer"),"likeStatus")==L"DISLIKE")skip=true;
    },16);
    return skip;
}
struct CatalogParser {
    const Query& query;
    Result out;
    std::unordered_set<Str> seen;
    size_t visited{};
    bool recognized{};
    explicit CatalogParser(const Query& value):query(value){}
    void pageHeader(Node header){
        if(sub(header,"musicEditablePlaylistDetailHeaderRenderer"))out.editable=true;
        auto h=first(header,{"musicResponsiveHeaderRenderer","musicImmersiveHeaderRenderer",
            "musicVisualHeaderRenderer","musicDetailHeaderRenderer","musicHeaderRenderer",
            "musicEditablePlaylistDetailHeaderRenderer"});
        if(!h)return;
        if(auto inner=sub(h,"header")){
            if(auto content=first(inner,{"musicResponsiveHeaderRenderer","musicDetailHeaderRenderer"})){
                out.editable=true;h=content;
            }
        }
        if(auto text=title(h);!text.empty())out.title=text;
        if(auto text=title(h,"subtitle");!text.empty())out.subtitle=text;
        if(query.source.kind==Kind::Channel){
            auto audience=title(h,"monthlyListenerCount");
            auto subscription=path(h,{"subscriptionButton","subscribeButtonRenderer"});
            auto followers=title(subscription,"subscriberCountText");
            if(!followers.empty()&&followers.find(L' ')==Str::npos)
                followers+=followers==L"1"?L" subscriber":L" subscribers";
            if(!followers.empty()||!audience.empty()){
                out.subtitle=std::move(followers);
                if(!out.subtitle.empty()&&!audience.empty())out.subtitle+=L"  ·  ";
                out.subtitle+=audience;
            }
        }
        if(auto href=thumbnail(h,query.source.kind==Kind::Channel);!href.empty())out.image=href;
        if(flag(h,"isEditable"))out.editable=true;
        each(h,"buttons",[&](Node b){
            auto icon=str(path(b,{"buttonRenderer","icon"}),"iconType");
            if(icon==L"EDIT"||icon==L"EDIT_PENCIL")out.editable=true;
        },12);
    }
    void append(Node r){
        auto entry=item(r,query.page==Page::Radio?Filter::Songs:query.filter);
        if(!entry.valid())return;
        if(query.page==Page::Discover&&entry.track()&&disliked(r))return;
        if(query.page==Page::Likes&&!entry.track())return;
        if(query.page==Page::MyPlaylists){
            if(entry.kind!=Kind::Playlist)return;
            // Saved playlists can belong to other people. Only offer edits
            // for a playlist whose menu actually provides the editor.
            if(entry.id!=L"LM"&&entry.id!=L"SE")
                each(path(r,{"menu","menuRenderer"}),"items",[&](Node item){
                    auto nav=sub(item,"menuNavigationItemRenderer");
                    if(path(nav,{"navigationEndpoint","playlistEditorEndpoint"})||
                       str(sub(nav,"icon"),"iconType")==L"EDIT")entry.editable=true;
                },40);
        }
        if(query.page==Page::Details&&query.source.kind==Kind::Album&&entry.track()){
            if(entry.album.empty())entry.album=out.title;
            if(entry.albumId.empty())entry.albumId=query.source.id;
            if(entry.image.empty())entry.image=out.image.empty()?query.source.image:out.image;
            if(entry.artist.empty()){
                entry.artist=query.source.artist;entry.channel=query.source.channel;
                entry.credits=query.source.credits;
            }
        }
        if(query.page==Page::Details&&query.source.kind==Kind::Channel&&entry.track()&&entry.artist.empty()){
            entry.artist=out.title;
            if(entry.channel.empty())entry.channel=query.source.id;
            if(!entry.artist.empty())entry.credits={{entry.artist,entry.channel}};
        }
        // Two different Home shelves may legitimately feature the same song.
        const bool ordered=query.page==Page::Discover||query.page==Page::History||(query.page==Page::Details&&
            (query.source.kind==Kind::Playlist||query.source.kind==Kind::Album));
        if(!ordered&&!seen.emplace((entry.track()?L"track/":L"browse/")+entry.id+L"/"+entry.params).second)return;
        out.rows.push_back(std::move(entry));
    }
    void continuation(Node node){
        if(!out.more.empty())return;
        auto next=tokenOf(node);
        if(!next.empty()&&next!=query.token)out.more=std::move(next);
    }
    void visit(Node wrapper,unsigned depth=0){
        if(!wrapper||depth>18||visited++>=4096||out.rows.size()>=768){out.limited=true;return;}
        if(auto c=sub(wrapper,"continuationItemRenderer")){continuation(c);return;}
        if(query.page==Page::Search){
            if(auto correction=first(wrapper,{"showingResultsForRenderer","didYouMeanRenderer"})){
                out.correctedQuery=title(correction,"correctedQuery");
                out.corrected=bool(sub(wrapper,"showingResultsForRenderer"));
                recognized=true;return;
            }
        }
        if(auto tabs=first(wrapper,{"tabbedSearchResultsRenderer","singleColumnBrowseResultsRenderer","twoColumnBrowseResultsRenderer"})){
            auto tab=sub(at(tabs,"tabs"),"tabRenderer");
            each(tabs,"tabs",[&](Node entry){
                auto candidate=sub(entry,"tabRenderer");
                if(flag(candidate,"selected")&&sub(candidate,"content"))tab=candidate;
            },10);
            if(auto content=sub(tab,"content"))visit(content,depth+1);
            if(auto other=sub(tabs,"secondaryContents"))visit(other,depth+1);
            return;
        }
        if(auto watch=sub(wrapper,"singleColumnMusicWatchNextResultsRenderer")){
            auto links=watchTabs(wrapper);
            out.lyricsId=std::move(links.lyrics);out.relatedId=std::move(links.related);
            auto tabs=path(watch,{"tabbedRenderer","watchNextTabbedResultsRenderer"});
            each(tabs,"tabs",[&](Node t){
                auto tab=sub(t,"tabRenderer");
                auto queue=path(tab,{"content","musicQueueRenderer"});
                auto cloud=path(queue,{"subHeaderChipCloud","chipCloudRenderer"});
                each(cloud,"chips",[&](Node item){
                    auto chip=sub(item,"chipCloudChipRenderer");
                    auto text=label(sub(chip,"text"),80);
                    auto cmd=radioCommand(sub(chip,"navigationEndpoint"));
                    bool selected=flag(chip,"isSelected");
                    if(text.empty()||(!cmd.valid()&&!selected))return;
                    out.chips.push_back({std::move(text),std::move(cmd),selected});
                },40);
                if(auto panel=sub(queue,"content"))visit(panel,depth+1);
            },10);
            return;
        }
        auto container=first(wrapper,{"sectionListRenderer","sectionListContinuation","itemSectionRenderer","itemSectionContinuation",
            "playlistPanelRenderer","playlistPanelContinuation","musicQueueRenderer"});
        auto shelf=first(wrapper,{"musicShelfRenderer","musicCarouselShelfRenderer","musicPlaylistShelfRenderer",
            "musicCardShelfRenderer","gridRenderer","musicShelfContinuation","musicPlaylistShelfContinuation",
            "gridContinuation","musicCarouselShelfContinuation"});
        if(container||shelf){
            recognized=true;
            auto node=shelf?shelf:container;
            auto start=out.rows.size();
            bool card=bool(sub(wrapper,"musicCardShelfRenderer"));
            if(card)append(node);
            // A featured artist's card often supplies the artist only once.
            bool artistCard=card&&out.rows.size()>start&&out.rows[start].kind==Kind::Channel;
            continuation(node);
            each(node,"contents",[&](Node x){visit(x,depth+1);});
            each(node,"items",[&](Node x){visit(x,depth+1);});
            if((query.page==Page::Radio||query.source.kind==Kind::Radio)&&
               (sub(wrapper,"playlistPanelRenderer")||sub(wrapper,"playlistPanelContinuation"))){
                // Keep a video-only mix usable. In mixed panels, prefer the song rows.
                auto begin=out.rows.begin()+start;
                if(std::any_of(begin,out.rows.end(),[](const Entry& e){return e.kind==Kind::Song;}))
                    out.rows.erase(std::remove_if(begin,out.rows.end(),[](const Entry& e){return e.kind!=Kind::Song;}),out.rows.end());
            }
            if(shelf&&out.rows.size()>start){
                if(artistCard)for(size_t i=start+1;i<out.rows.size();++i){
                    auto& track=out.rows[i];
                    if(!track.track()||!track.artist.empty())continue;
                    track.artist=out.rows[start].title;
                    if(track.channel.empty())track.channel=out.rows[start].id;
                    track.credits={{track.artist,track.channel}};
                }
                auto h=sectionHeader(node);
                auto name=title(h);
                if(name.empty()&&!card)name=title(node);
                if(name.empty()&&card)name=L"Top result";
                if(name.empty()&&query.page==Page::Details&&query.source.kind==Kind::Album)name=L"Tracks";
                // The header can link to the artist, while the explicit
                // "more" command carries the discography filter.
                auto button=sub(h,"moreContentButton");
                auto more=browseTarget(path(button,{"buttonRenderer","navigationEndpoint","browseEndpoint"}));
                if(!more.valid())more=browseTarget(path(button,{"buttonRenderer","command","browseEndpoint"}));
                if(!more.valid())more=browseTarget(path(button,{"buttonViewModel","onTap","innertubeCommand","browseEndpoint"}));
                if(!more.valid())more=browseTarget(path(node,{"bottomEndpoint","browseEndpoint"}));
                if(!more.valid())more=browseTarget(path(at(sub(h,"title"),"runs"),{"navigationEndpoint","browseEndpoint"}));
                more.title=name;
                bool trackList=query.page==Page::Discover&&bool(sub(at(node,"contents"),"musicResponsiveListItemRenderer"));
                if(!name.empty())out.shelves.push_back({std::move(name),start,out.rows.size()-start,std::move(more),trackList});
            }
            return;
        }
        if(auto row=renderer(wrapper)){recognized=true;append(row);return;}
        pageHeader(wrapper);
        if(auto msg=first(wrapper,{"messageRenderer","musicMessageRenderer","backgroundPromoRenderer"})){
            recognized=true;
            if(out.rows.empty())out.subtitle=title(msg,"text");
        }
    }
    Result run(Node root){
        out.title=query.source.title;
        out.image=query.source.image;
        pageHeader(sub(root,"header"));
        if(auto contents=sub(root,"contents"))visit(contents);
        if(auto more=sub(root,"continuationContents"))visit(more);
        for(auto key:{"onResponseReceivedActions","onResponseReceivedEndpoints","onResponseReceivedCommands"})
            each(root,key,[&](Node a){
                auto cmd=first(a,{"appendContinuationItemsAction","reloadContinuationItemsCommand"});
                if(!cmd)return;
                recognized=true;
                each(cmd,"continuationItems",[&](Node row){visit(row);});
            },32);
        if(!recognized&&!out.rows.size()&&out.lyricsId.empty()&&out.relatedId.empty())
            throw UnknownCatalog{};
        if(query.source.id.starts_with(L"MPAD")&&!query.source.title.empty()&&out.title!=query.source.title){
            out.subtitle=std::move(out.title);
            out.title=query.source.title;
        }
        if(out.shelves.empty()&&!out.rows.empty()&&!out.title.empty())
            out.shelves.push_back({out.title,0,out.rows.size(),{}});
        return std::move(out);
    }
};
}
Channel accountHeader(Node response){
    Channel profile;
    each(response,"actions",[&](Node action){
        auto header=path(action,{"openPopupAction","popup","multiPageMenuRenderer","header","activeAccountHeaderRenderer"});
        if(!header||!profile.name.empty())return;
        profile.name=label(sub(header,"accountName"),160);
        each(sub(header,"accountPhoto"),"thumbnails",[&](Node image){
            if(auto url=profilePhoto(str(image,"url"));!url.empty())profile.picture=std::move(url);
        },12);
    },12);
    return profile;
}
WatchTabs watchTabs(Node root){
    WatchTabs links;
    if(auto contents=sub(root,"contents"))root=contents;
    auto tabs=path(root,{"singleColumnMusicWatchNextResultsRenderer","tabbedRenderer","watchNextTabbedResultsRenderer"});
    each(tabs,"tabs",[&](Node t){
        auto tab=sub(t,"tabRenderer");
        auto browse=path(tab,{"endpoint","browseEndpoint"});
        auto type=pageType(browse),id=str(browse,"browseId");
        if(id.empty()||id.size()>2048)return;
        if(type.ends_with(L"_LYRICS")||id.starts_with(L"MPLY"))links.lyrics=id;
        else if(type.ends_with(L"_RELATED")||id.starts_with(L"MPTR")||str(tab,"title")==L"Related")links.related=id;
    },10);
    return links;
}
Result catalog(Node root,const Query& q){return CatalogParser(q).run(root);}
Str songCounterpart(Node root,View videoId){
    auto tabs=path(root,{"contents","singleColumnMusicWatchNextResultsRenderer","tabbedRenderer","watchNextTabbedResultsRenderer"});
    auto panel=path(at(tabs,"tabs"),{"tabRenderer","content","musicQueueRenderer","content","playlistPanelRenderer"});
    Str song;
    each(panel,"contents",[&](Node wrapper){
        auto pair=sub(wrapper,"playlistPanelVideoWrapperRenderer");
        auto primary=path(pair,{"primaryRenderer","playlistPanelVideoRenderer"});
        if(!song.empty()||str(primary,"videoId")!=videoId)return;
        each(pair,"counterpart",[&](Node match){
            auto row=path(match,{"counterpartRenderer","playlistPanelVideoRenderer"});
            auto watch=path(row,{"navigationEndpoint","watchEndpoint"});
            auto id=str(row,"videoId");
            if(videoType(watch)==L"MUSIC_VIDEO_TYPE_ATV"&&id!=videoId&&Entry{Kind::Song,id}.valid())song=std::move(id);
        },5);
    },64);
    return song;
}
namespace {
bool isMovingVideoType(View t){
    if(t==L"MUSIC_VIDEO_TYPE_OMV"||t==L"MUSIC_VIDEO_TYPE_UGC"||t==L"MUSIC_VIDEO_TYPE_OFFICIAL_SOURCE_MUSIC")
        return true;
    return t.starts_with(L"MUSIC_VIDEO_TYPE_")&&t!=L"MUSIC_VIDEO_TYPE_ATV"&&
           t!=L"MUSIC_VIDEO_TYPE_PRIVATELY_OWNED_TRACK"&&t!=L"MUSIC_VIDEO_TYPE_PODCAST_EPISODE";
}
std::vector<VideoSegment> readSegmentMap(Node match){
    std::vector<VideoSegment> out;
    auto list=array(sub(match,"segmentMap"),"segment");
    if(!list)return out;
    for(unsigned i=0,n=std::min(64u,unsigned(list->size()));i<n;++i){
        auto seg=obj((*list)[i]);
        if(!seg)continue;
        auto pMs=number(seg,"primaryVideoStartTimeMilliseconds");
        auto cMs=number(seg,"counterpartVideoStartTimeMilliseconds");
        auto dMs=number(seg,"durationMilliseconds");
        if(dMs>0&&dMs<=86400000&&pMs<=86400000&&cMs<=86400000)
            out.push_back({pMs/1000.,cMs/1000.,dMs/1000.});
    }
    std::sort(out.begin(),out.end(),[](const VideoSegment& a,const VideoSegment& b){
        return a.primaryStart<b.primaryStart;
    });
    return out;
}
}
VideoInfo videoTarget(Node root,View videoId){
    VideoInfo info;
    if(!root||videoId.empty())return info;
    auto tabs=path(root,{"contents","singleColumnMusicWatchNextResultsRenderer","tabbedRenderer","watchNextTabbedResultsRenderer"});
    auto panel=path(at(tabs,"tabs"),{"tabRenderer","content","musicQueueRenderer","content","playlistPanelRenderer"});
    each(panel,"contents",[&](Node wrapper){
        if(info.hasVideo)return;
        if(auto pair=sub(wrapper,"playlistPanelVideoWrapperRenderer")){
            auto primary=path(pair,{"primaryRenderer","playlistPanelVideoRenderer"});
            if(str(primary,"videoId")!=videoId)return;
            auto ptype=videoType(path(primary,{"navigationEndpoint","watchEndpoint"}));
            if(isMovingVideoType(ptype)){
                info.hasVideo=true;info.videoId=Str(videoId);return;
            }
            each(pair,"counterpart",[&](Node match){
                if(info.hasVideo)return;
                auto row=path(match,{"counterpartRenderer","playlistPanelVideoRenderer"});
                auto watch=path(row,{"navigationEndpoint","watchEndpoint"});
                auto id=str(row,"videoId");
                if(isMovingVideoType(videoType(watch))&&id!=videoId&&Entry{Kind::Video,id}.valid()){
                    info.hasVideo=true;info.videoId=std::move(id);info.segments=readSegmentMap(match);
                }
            },5);
        }else if(auto row=sub(wrapper,"playlistPanelVideoRenderer")){
            if(str(row,"videoId")!=videoId)return;
            if(isMovingVideoType(videoType(path(row,{"navigationEndpoint","watchEndpoint"})))){
                info.hasVideo=true;info.videoId=Str(videoId);
            }
        }
    },64);
    if(!info.hasVideo){
        auto cur=path(root,{"currentVideoEndpoint","watchEndpoint"});
        if(str(cur,"videoId")==videoId&&isMovingVideoType(videoType(cur))){
            info.hasVideo=true;info.videoId=Str(videoId);
        }
    }
    return info;
}
Suggestions suggest(Node root){
    Suggestions out;
    std::unordered_set<Str> seen;
    each(root,"contents",[&](Node sec){
        each(sub(sec,"searchSuggestionsSectionRenderer"),"contents",[&](Node raw){
            if(auto r=first(raw,{"searchSuggestionRenderer","historySuggestionRenderer"})){
                auto term=label(sub(r,"suggestion"),256);
                if(term.empty())term=str(path(r,{"navigationEndpoint","searchEndpoint"}),"query").substr(0,256);
                if(!term.empty()&&out.terms.size()<12&&seen.emplace(lower(term)).second)out.terms.push_back(std::move(term));
            }else if(auto row=renderer(raw)){
                auto e=item(row,Filter::All);
                if(e.valid()&&out.matches.size()<8)out.matches.push_back(std::move(e));
            }
        },24);
    },5);
    return out;
}
Str lyricsText(Node root){
    auto contents=sub(root,"contents");
    auto timed=path(contents,{"elementRenderer","newElement","type","componentType","model","timedLyricsModel","lyricsData"});
    Str text;
    bool hasWords=false;
    each(timed,"timedLyricsData",[&](Node line){
        auto timing=sub(line,"cueRange");
        auto ms=number(timing,"startTimeMilliseconds");
        auto words=str(line,"lyricLine");
        auto start=member(timing,"startTimeMilliseconds");
        if(!start||(!ms&&*start!=0&&*start!="0")||ms>=360000000||text.size()>512*1024)return;
        auto end=number(timing,"endTimeMilliseconds");
        hasWords|=words.find_first_not_of(L" \r\n\t♪♫♬♩…・.·—-")!=Str::npos;
        text+=std::format(L"[{:02}:{:02}.{:03}]{}",ms/60000,ms/1000%60,ms%1000,words.substr(0,1024));
        if(!words.empty()&&end>ms&&end<360000000)
            text+=std::format(L"<{:02}:{:02}.{:03}>",end/60000,end/1000%60,end%1000);
        text+=L'\n';
    },5000);
    if(hasWords)return text;
    text.clear();
    each(sub(contents,"sectionListRenderer"),"contents",[&](Node raw){
        if(text.empty())text=label(path(raw,{"musicDescriptionShelfRenderer","description"}),512*1024);
    },12);
    return text;
}
}
