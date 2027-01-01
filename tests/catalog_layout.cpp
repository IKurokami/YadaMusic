// SPDX-License-Identifier: GPL-3.0-only
// Real search layout with synthetic responses, no user profile, input or network.
#include "ui/app.h"
#include "season.h"
#include "ui/catalog_client.h"
#include <cstdio>

namespace pm::spotifyui {
void beginFeedRace(int domain,bool keepCachedYtm,bool keepCachedSp);
void markFeedArrived(int domain,int source,bool ok);
}

namespace pm {
#define CHECK(expr) do{if(!(expr))throw std::runtime_error(std::string(#expr)+" at "+std::to_string(__LINE__));}while(false)
struct CatalogLayoutTest {
    struct Snapshot {
        float bottom,maximum,scroll;
        std::vector<std::tuple<size_t,float,float,float,float>> controls;
        bool operator==(const Snapshot&)const=default;
    };
    static void run(HWND window){
        Config cfg;cfg.hidden=true;
        auto player=std::make_unique<App>(std::move(cfg),now());
        auto& a=*player;
        a.canvas.init(window);
        a.reduce=true;
        a.pageEntry=1;
        a.nav.jump(1);
        a.arrival.jump(1);
        for(auto& item:a.arrivals)item.jump(1);
        a.dest.page=Page::Search;
        a.island.submitted=L"Sample";
        auto& page=*(a.dest.music=std::make_shared<CatalogPage>());
        page.query={yt::Page::Search,L"Sample"};
        page.received=true;
        page.query.filter=yt::Filter::Songs;
        for(int i=0;i<48;++i){
            page.result->rows.push_back({yt::Kind::Song,std::format(L"t{:010}",i),std::format(L"Sample {}",i),L"Local fixture"});
        }
        page.index();
        auto mod=std::make_shared<plugins::Module>();
        mod->request=[](const YadaRequestV1* r){
            if(std::string_view(r->operation)!="auth")return 0;
            ::yada::spotify::AuthSummary auth;auth.signedIn=true;
            auto raw=nlohmann::json(auth).dump();
            return r->reply(r->context,raw.data(),uint32_t(raw.size()));
        };
        mod->cancel=[](const YadaRequestV1*){};
        auto& entry=a.extensions.entries.emplace_back();
        entry.installed.id="native-spotify";entry.installed.edition="both";entry.installed.api=2;
        entry.module=mod;entry.enabled=true;
        a.spotify.client=std::make_shared<spotifyui::Client>(mod,std::stop_token{});
        a.spotify.lastSearchQuery="Sample";
        a.spotify.searchLoaded=true;
        a.spotify.search.tab=::yada::spotify::SearchTab::All;
        CHECK(a.spotifySignedIn());
        a.spotify.homeLoaded=true;
        auto render=[&](int busy,double advance=0.){
            const bool home=a.dest.page==Page::Home;
            page.busy=(busy&1)!=0;
            a.spotify.searchBusy=!home&&(busy&2);
            a.spotify.homeBusy=home&&(busy&2);
            a.providerNotice={};
            a.paintStart();
            a.clock+=advance;
            a.canvas.begin(a.theme.bg);
            a.mainRect=a.pageBounds(0);
            a.hitClip=a.mainRect;
            a.scope=2;
            a.translate(0,-a.scroll.get());
            a.musicView();
            Snapshot state{a.contentBottom,a.maxScroll,a.scroll.get()};
            for(auto* n:a.visible){
                auto r=n->bounds;
                state.controls.emplace_back(n->key,r.x,r.y,r.w,r.h);
            }
            CHECK(!state.controls.empty());
            CHECK(a.providerNotice.pending==bool(busy));
            if(busy)CHECK(int(a.providerNotice.source)==busy);
            a.providerNotice.draw(a.canvas,a.theme,a.pageContent(),a.clock,a.reduce,false);
            check(a.canvas.end());
            return state;
        };
        int runs=0;
        for(int mode=0;mode<2+YADA_NEW_YEAR;++mode){
            const bool home=mode!=0;
            season::active=mode==2;
            const int domain=home?0:1;
            if(mode==1){
                a.dest.page=Page::Home;
                page.query={yt::Page::Discover};
                for(size_t i=0;i<6;++i)page.result->shelves.push_back({L"Picks",8*i,8});
                page.index();
            }
            for(bool apple:{false,true})for(float dpi:{96.f,144.f}){
                a.canvas.bigSur=apple;
                a.canvas.resize(1050,720,dpi);
                a.theme=Theme::make(0x3485cb,apple);
                a.reduce=true;
                a.scroll.jump(0);
                render(0);
                CHECK(a.maxScroll>100);
                for(float offset:{0.f,103.f}){
                    a.scroll.jump(offset);
                    for(bool reduced:{true,false}){
                        a.reduce=reduced;
                        spotifyui::beginFeedRace(domain,true,false);
                        auto original=render(0);
                        auto compare=[&](int busy,double advance=0.){
                            auto current=render(busy,advance);
                            if(current==original)return;
                            std::fprintf(stderr,"mode=%d apple=%d dpi=%g offset=%g reduced=%d busy=%d advance=%g n=%zu/%zu bottom=%g/%g max=%g/%g scroll=%g/%g\n",
                                mode,apple,dpi,offset,reduced,busy,advance,original.controls.size(),current.controls.size(),
                                original.bottom,current.bottom,original.maximum,current.maximum,original.scroll,current.scroll);
                            for(size_t i=0;i<std::min(original.controls.size(),current.controls.size());++i){
                                if(original.controls[i]==current.controls[i])continue;
                                for(auto [key,x,y,w,h]:{original.controls[i],current.controls[i]})
                                    std::fprintf(stderr,"[%zu] %zu %g,%g %gx%g\n",i,key,x,y,w,h);
                                break;
                            }
                            CHECK(current==original);
                        };
                        compare(0);
                        for(int busy:{1,3,2,0,2,3,1,0}){
                            compare(busy);
                            ++runs;
                        }
                        spotifyui::markFeedArrived(domain,2,true);
                        compare(0,.4);
                        CHECK(a.providerNotice.label.empty()==reduced);
                        compare(0,3.);
                        CHECK(a.providerNotice.label.empty());
                        runs+=2;
                    }
                }
            }
        }
        a.spotify={};a.extensions.entries.clear();
        std::printf("%d Home/search transitions, unchanged control rectangles, scroll offsets and bounds\n",runs);
    }
};
}
int main()try{
    pm::check(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
    auto window=CreateWindowW(L"STATIC",L"",WS_POPUP,0,0,1050,720,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    CHECK(window);
    pm::CatalogLayoutTest::run(window);
    DestroyWindow(window);
    CoUninitialize();
    return 0;
}catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}
