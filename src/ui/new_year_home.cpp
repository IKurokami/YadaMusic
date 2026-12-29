#include "ui/app.h"
#include "ui/new_year.h"

namespace pm {
namespace {
constexpr size_t mixLimit=24;
bool festive(View key){
    // Local tracks already have an accent-folded search key.
    constexpr View terms[]={L"new year",L"newyear",L"nam moi",L"giao thua",
        L"auld lang syne",L"midnight countdown",L"feliz ano nuevo",L"bonne annee"};
    return std::ranges::any_of(terms,[&](View term){return key.contains(term);});
}
}

const Ids& App::yearMix()const{
    const auto& s=dest.music->season;
    return dest.music->local?s.local:s.mix;
}

void App::mergeYearMix(){
    auto& s=dest.music->season;
    std::erase_if(s.local,[&](Id id){return !available(id);});
    Ids next=s.local;
    for(auto id:s.remote){
        if(next.size()>=mixLimit)break;
        if(available(id)&&std::ranges::find(next,id)==next.end())next.push_back(id);
    }
    if(s.mix!=next){
        s.mix=std::move(next);
        s.arrived=now();
        request();
    }
}

void App::loadYearMix(){
    if(previewScope||!loaded||accountBusy||closing)return;
    auto& page=dest.music;
    auto& s=page->season;

    // Scan in the same short slices as local ordering. Never walk the
    // entire library in a paint or hold a Track reference across slices.
    if(!s.scanned||s.count!=all.size()||s.revision!=trackRevision){
        s.scanned=true;
        s.count=all.size();
        s.revision=trackRevision;
        collectInSlices([this,page,count=s.count,revision=s.revision,i=size_t{},found=Ids{}]()mutable{
            auto& mix=page->season;
            if(count!=mix.count||revision!=mix.revision)return false;
            if(!season::festive()||page!=dest.music||count!=all.size()||revision!=trackRevision){
                mix.scanned=false;
                return false;
            }
            auto stop=std::min(count,i+128);
            for(;i<stop&&found.size()<mixLimit;i++){
                auto* track=song(all[i]);
                if(track&&!track->music()&&festive(View(track->folded).substr(0,track->folded.find(L'\n'))))
                    found.push_back(track->id);
            }
            if(i<count&&found.size()<mixLimit)return true;
            mix.local=std::move(found);
            mergeYearMix();
            return false;
        });
    }
    if(s.pending&&s.request.stop_requested())s.pending=false;
    if(s.pending||s.searched||page->local||!page->received||page->busy||
       !page->error.empty()||pageRequest.stop_requested()||s.local.size()>=mixLimit)return;
    // Home and the current account have priority. Metadata only, no audio
    // prefetch and no entries in the user's search history.
    auto token=pageRequest.get_token();
    s.pending=true;s.request=token;
    catalogWorker.enqueue([this,page,token]{
        std::array<std::vector<yt::Entry>,3> batches;
        std::vector<yt::Entry> picks,versions;
        std::unordered_set<Str> titles,artists,seen;
        constexpr View queries[]={L"Happy New Year",L"Chúc mừng năm mới",L"New Year's Eve"};
        for(size_t i=0;i<batches.size();++i){
            if(token.stop_requested()||closing||!season::festive())return;
            yt::Query q{yt::Page::Search,Str(queries[i])};
            q.filter=yt::Filter::Songs;
            yt::Result results;
            try{results=provider->get(q,token);}
            catch(...){break;}
            for(auto& row:results.rows){
                if(!row.track()||!row.valid()||row.title.empty()||row.seconds>900||(row.seconds&&row.seconds<60))continue;
                auto title=searchKey(row.title);
                if(!festive(title)||!seen.insert(row.id).second)continue;
                auto artist=searchKey(row.artist);
                if(artists.contains(artist))continue;
                artists.insert(artist);
                // Put alternate recordings after distinct songs. Interleave
                // Vietnamese and international results even on small screens.
                for(auto stem:{L"happy new year",L"chuc mung nam moi",L"auld lang syne"})
                    if(title.starts_with(stem)){title=stem;break;}
                if(titles.insert(title).second)batches[i].push_back(std::move(row));
                else if(versions.size()<6)versions.push_back(std::move(row));
                if(batches[i].size()>=8)break;
            }
        }
        if(token.stop_requested()||closing||!season::festive())return;
        for(size_t rank=0;rank<8;++rank)
            for(auto& batch:batches)if(rank<batch.size())picks.push_back(std::move(batch[rank]));
        for(auto& row:versions)if(picks.size()<mixLimit)picks.push_back(std::move(row));
        post([this,page,token,picks=std::move(picks)]{
            if(token.stop_requested()||dest.music!=page||!season::festive())return;
            auto& state=page->season;
            state.pending=false;state.searched=true;
            Ids remote;
            for(auto& row:picks)if(auto id=rememberMusic(row))remote.push_back(id);
            if(!remote.empty())state.remote=std::move(remote);
            mergeYearMix();request();
        });
    });
}

void App::yearAction(Action a){
    if(!season::festive()||dest.page!=Page::Home||!dest.music)return;
    const auto& mix=yearMix();
    if(a.type==A::YearFind){submitSearch(L"Happy New Year");return;}
    if(mix.empty())return;
    if(a.type==A::YearList){
        open({Page::Collection,Tab::Songs,L"New Year Mix",mix});
        return;
    }
    if(a.type==A::YearPlay&&together.guest()&&suggestCollection(mix,false))return;
    size_t index=0;
    if(a.type==A::YearSong){
        if(size_t(a.slot)>=mix.size()||mix[a.slot]!=a.arg)return;
        index=size_t(a.slot);
        if(current==a.arg&&(readyToPlay||playing||together.guest())){play();return;}
        if(auto source=byKey(focus);source&&source->artwork.w>0){
            flyFrom=source->artwork;
            setFlight(a.arg,flyFrom);
        }
    }
    start(mix,index);
}


namespace {
float starSeed(unsigned i){
    i^=i>>16;i*=0x7feb352d;i^=i>>15;i*=0x846ca68b;i^=i>>16;
    return (i&65535)/65535.f;
}
void midnightSky(Canvas& c,Rect r,float entrance,float fire){
    auto gold=Color::rgb(0xffcf78),cream=Color::rgb(0xfff4d0),navy=Color::rgb(0x080f25);
    float h=r.h-56,w=r.w,water=r.y+h*.84f;
    c.gradient(r,0,Color::rgb(0x09112d),Color::rgb(0x275397),true);
    c.glow({r.cx()-w*.19f,water-h*.77f,w*.94f,h*1.32f},Color::rgb(0x6266c1).alpha(.68f));
    c.glow({r.x+w*.42f,water-h*.35f,w*.73f,h*.58f},Color::rgb(0xff9964).alpha(.88f));
    for(unsigned i=0;i<80;++i){
        float x=r.x+w*starSeed(i+11),y=r.y+(h*.68f)*starSeed(i+155);
        c.circle(x,y,.36f+.79f*starSeed(i+90),cream.alpha(.23f+.56f*starSeed(i+54)));
    }
    bool narrow=w<695;
    float wheel=r.x+w*(narrow?.80f:.69f);
    float midY=water-h*.23f,rad=h*.208f;
    float b=h*.39f;
    auto bloom=[&](float x,float y,float size,float delay,int rays,Color color){
        float t=flow::smooth((entrance-delay)/(1-delay));
        newyear::burst(c,x,y,size,.45f*t,color.alpha(fire),rays,delay*8);
        newyear::burst(c,x,y,size*.57f,.39f*t,cream.alpha(.72f*fire),rays/2,delay*3);
    };
    bloom(wheel-(narrow?.64f:.80f)*b,r.y+h*(narrow?.46f:.34f),b*(narrow?.60f:.93f),.02f,56,gold);
    bloom(wheel+(narrow?.94f:1.58f)*b,r.y+h*.49f,(narrow?.37f:.60f)*b,.14f,38,Color::rgb(0xffb272));
    if(!narrow)bloom(wheel-2.24f*b,r.y+h*.28f,.49f*b,.24f,32,cream);
    // Two irregular waterfront blocks with separate rooflines. Keep the
    // coordinates stable as the player moves between bottom and side.
    for(int layer=0;layer<2;layer++){
        float step=layer?18.f:11.f;
        for(unsigned i=0;i*step<w*.73f;i++){
            float x=r.r()-i*step-step;
            unsigned k=i+layer*91;
            float tall=h*((layer?.054f:.1f)+starSeed(k+42)*(layer?.15f:.205f));
            if(i%8==4)tall*=1.54f;
            float y=water-tall;
            auto ink=layer?navy:mix(Color::rgb(0x323963),Color::rgb(0x242854),starSeed(k+231));
            c.box({x,y,step+.4f,tall+1},0,ink);
            if(i%4==1)c.box({x+step*.3f,y-5,step*.4f,6},0,ink);
            if(i%8==4){
                c.line(x+step*.5f,y,x+step*.5f,y-13,1,ink);
                c.circle(x+step*.5f,y-13,1,cream);
            }
            for(int j=0;j<3;++j){
                float off=starSeed(k*3+j+30);
                c.box({x+2+(step-6)*off,y+3+(tall-5)*starSeed(k+j*51+71),2.3f,1.25f},0,
                    (j==1?cream:gold).alpha(.36f+.58f*off));
            }
        }
    }
    // Ferris wheel, lit spokes, passenger cabins and the two supports.
    constexpr float tau=6.2831853f;
    for(int side:{-1,1}){
        c.line(wheel,midY,wheel+side*rad*.46f,water,4.5f,navy);
        c.line(wheel,midY,wheel+side*rad*.46f,water,1.f,gold);
    }
    c.circle(wheel,midY,rad,navy.alpha(.29f));
    c.arc(wheel,midY,rad,0,tau,1.6f,cream);
    c.arc(wheel,midY,rad*.92f,0,tau,.8f,gold);
    for(int j=0;j<20;j++){
        float a=tau*j/20+.32f*(1-entrance);
        float vx=rad*std::cos(a),vy=rad*std::sin(a);
        c.line(wheel,midY,wheel+vx,midY+vy,.88f,gold.alpha(.84f));
        c.box({wheel+vx-2,midY+vy-1.2f,4,3.7f},1.1f,j%2?cream:gold);
    }
    c.circle(wheel,midY,rad*.105f,cream);
    c.box({r.x,water,w,r.b()-water},0,Color::rgb(0x101f40));
    for(unsigned j=0;j<95;j++){
        float t=starSeed(j+36),u=starSeed(j+121);
        float x=wheel+w*(u-.5f)*.72f,y=water+1+(r.b()-water)*t;
        c.line(x,y,x+2+9*t,y,.85f,(j%3?gold:cream).alpha((.65f-.55f*t)*starSeed(j+55)));
    }
    c.gradient(r,0,navy,navy.alpha(0),r.x+w*(narrow?.78f:.63f),r.y);
    c.gradient({r.x,water,w,r.b()-water},0,navy.alpha(0),navy,true);
}
}

float App::newYearHome(float x,float y,float w){
    loadYearMix();
    const auto& s=dest.music->season;
    const auto& mixIds=yearMix();
    bool fetching=!dest.music->local&&(dest.music->busy||accountBusy||s.pending);
    bool compact=w<695;
    float h=std::clamp(mainRect.h*.4f,220.f,263.f);
    Rect banner{x-8,y-7,w+16,h};
    float next=banner.b()+14;
    if(screen(banner).b()<scroller.y)return next;
    ThemeScope restore(theme);
    if(!dark)theme=Theme::make(seed,true);
    auto cream=Color::rgb(0xfff5dc),gold=Color::rgb(0xffd27e);
    auto blue=Color::rgb(0x152747),ink=Color::rgb(0x101933);
    float enter=reduce||canvas.bigSur?1.f:std::min(arrival.unit(),nav.unit());
    float shift=(1-enter)*19;
    float left=banner.x+(compact?18:28);
    float top=banner.y+14;
    bool signIn=!account.signedIn()&&!accountBusy;
    float tools=signIn?309.f:191.f;
    canvas.mask(banner,27);
    float sky=fullEdition&&!reduce?flow::smooth(pullRefresh.drop.unit()*1.6f):0.f;
    midnightSky(canvas,banner,enter,1-sky);
    canvas.unmask();
    SYSTEMTIME date{};GetLocalTime(&date);
    int year=date.wYear+(date.wMonth>=7);
    auto tag=std::format(L"{}   /   MIDNIGHT MIX",year);
    float tagRoom=banner.r()-tools-24-left;
    canvas.text(tagRoom>165?tag:std::to_wstring(year),{left+1,top+shift,tagRoom,36},
                12.5f,gold,760,Left,0,false,1.45f);
    if(account.signedIn()&&tagRoom>340)
        canvas.text(account.channels[account.active].name,{left+183,top+shift,tagRoom-189,36},13,cream.alpha(.85f),610);
    Rect group{banner.r()-157,top,141,42};
    if(signIn)pill(A::MusicWebSignIn,{group.x-118,top,108,42},ic::login,L"Sign in",blue,cream);
    button({A::Nav,Id(Page::Stats)},{banner.r()-tools-16,top,42,42},ic::bar_chart,
           L"Listening stats",blue,gold,21);
    musicTools(group,Tone::Surface,dest.music->busy||dest.music->local);
    float textWidth=w*(compact?.56f:.51f);
    float size=std::min({textWidth/7.9f,(h-126)*(compact?.345f:.426f),55.f});
    float lineY=banner.y+(compact?51.f:39.f)+(h-220)*.28f;
    canvas.text(L"Happy New Year",{left-1,lineY+shift,textWidth+8,size+13},size,cream,805,Left,0,false,-size*.033f);
    float buttonsY=banner.b()-122-(h-220)*.145f;
    if(!mixIds.empty()){
        pill(A::YearPlay,{left,buttonsY+shift,117,39},ic::play_arrow,L"Play mix",gold,ink);
        pill(A::YearList,{left+125,buttonsY+shift,121,39},ic::queue_music,L"All songs",blue,cream);
    }else if(fetching){
        canvas.text(L"Finding New Year songs…",{left+1,buttonsY+shift,235,39},14,gold,600);
    }else{
        pill(A::YearFind,{left,buttonsY+shift,182,39},ic::search,L"New Year songs",gold,ink);
    }

#if YADA_FULL && !defined(NDEBUG)
    if(playing||welcome.trial){
        float after=left+(!mixIds.empty()||fetching?254.f:190.f);
        auto icon=welcome.trial?ic::close:ic::instant_mix;
        if(banner.r()-after>=154)
            pill(A::YearPreview,{after,buttonsY+shift,139,39},icon,welcome.label(),blue,gold);
        else if(banner.r()-after>=51)
            button(A::YearPreview,{after,buttonsY+shift,39,39},icon,welcome.label(),blue,gold,20,20);
    }
#endif

    // Fixed space for seasonal tracks keeps Quick picks anchored as the
    // catalog arrives. Every tile starts the same queue at its own index.
    int cols=w>=990?4:w>=700?3:w>=435?2:1;
    int shown=std::min(cols,int(mixIds.size()));
    if(!shown&&!fetching){
        canvas.text(dest.music->local?L"No New Year songs on this device":L"Search for a song to start the celebration",
            {left,banner.b()-68,w-36,46},15,cream,575);
        return next;
    }
    if(shown)cols=shown;
    float pad=12,gap=groups::gap;
    float width=(banner.w-pad*2-gap*(cols-1))/cols;
    for(int i=0;i<cols;++i){
        float reveal=reduce||!shown?1.f:flow::smooth(float((clock-s.arrived-i*.035)/.26));
        moving|=reveal<1;
        Rect r{banner.x+pad+i*(width+gap),banner.b()-73+7*(1-reveal),width,60};
        auto ends=groups::ends(i,cols,20.f,groups::inner);
        if(!shown){
            canvas.box(r,groups::Corners{ends,ends},blue);
            newyear::loading(canvas,{r.x+6,r.y+6,48,48},gold,clock,i,reduce);
            canvas.box({r.x+64,r.y+16,(width-83)*.88f,9},5,cream.alpha(.16f));
            canvas.box({r.x+64,r.y+34,(width-83)*.55f,7},4,cream.alpha(.09f));
            continue;
        }
        auto id=mixIds[i];
        auto* track=song(id);
        if(!track)continue;
        auto& n=node({A::YearSong,id,i},r,track->label(),id==current);
        LiftOrigin origin(*this,n);
        auto b=r.inset(n.press.unit()*1.6f);
        bool selected=id==current;
        groupTile(b,{ends,ends},selected?Color::rgb(0x39496a):blue,n,cream);
        Rect art{b.x+7,b.cy()-23,46,46};
        albumCard(n,id,track->links().image,art,11,0,track->music());
        if(selected||n.hover.unit()>.005f){
            float a=selected?1.f:n.hover.unit();
            canvas.box(art,11,ink.alpha(a*.63f));
            canvas.play(art.center(28,28),selected?morph.unit():0,cream.alpha(a));
        }
        float tx=art.r()+11,tw=b.r()-tx-10;
        titleLine(n,track->title,{tx,b.cy()-22,tw,23},14.5f,selected?gold:cream,685);
        canvas.text(track->artist,{tx,b.cy()+1,tw,20},13,Color::rgb(0xc1d0e9),510);
    }
    return next;
}
}
