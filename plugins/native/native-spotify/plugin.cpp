// SPDX-License-Identifier: GPL-3.0-only
#include "plugin.inl"
#include "../../sdk/yada_providers.h"
#include "../../sdk/yada_catalog_json.h"
#include <map>

void YadaPluginV1(const YadaEventV1* event){yada::spotify::handle(event);}

namespace {
using namespace yada::spotify;
using Json=nlohmann::json;
std::mutex pendingMutex;
std::map<const YadaRequestV1*,std::stop_source> pending;

struct Pending {
    const YadaRequestV1* request;
    std::stop_source source;
    explicit Pending(const YadaRequestV1* r):request(r){
        std::lock_guard lock(pendingMutex);
        pending.emplace(request,source);
    }
    ~Pending(){
        std::lock_guard lock(pendingMutex);
        pending.erase(request);
    }
};

AuthSummary queryAuth() {
    auto snap = sharedBackend().snapshot();
    AuthSummary out;
    out.signedIn = (snap.stage == AuthStage::SignedIn) || snap.session.hasSession;
    out.hasProfile = snap.hasProfile;
    out.hasProduct = snap.hasProductState;
    out.busy = snap.busy;
    out.offline = snap.offline;
    out.revoked = (snap.stage == AuthStage::Revoked);
    out.displayName = snap.hasProfile && !snap.profile.displayName.empty()
        ? snap.profile.displayName
        : (!snap.session.username.empty() ? snap.session.username : "Spotify account");
    out.username = !snap.profile.username.empty() ? snap.profile.username : snap.session.username;
    out.country = snap.profile.country;
    out.product = snap.hasProductState && !snap.productState.catalogue.empty()
        ? snap.productState.catalogue : snap.profile.product;
    out.avatarUrl = snap.profile.avatarUrl;
    out.avatarRgb = snap.profile.avatarColor.value_or(0x1db954u) & 0xFFFFFFu;
    out.error = snap.errorMessage;
    if (snap.hasProductState) {
        out.allowExplicit = snap.productState.allowExplicit;
        out.explicitLocked = snap.productState.explicitLocked;
        out.autoplay = snap.productState.autoplay;
        out.shareActivity = snap.productState.shareActivity;
        out.allFollowers = snap.productState.allFollowers;
        out.topArtistsPublic = snap.productState.topArtistsPublic;
        out.newPlaylistsPublic = snap.productState.newPlaylistsPublic;
        out.privateSessionSeconds = snap.productState.privateSessionSeconds;
    }
    return out;
}

int run(const YadaRequestV1& r,std::stop_token token){
    const std::string_view op=r.operation;
    auto reply=[&](const std::string& bytes){
        if(token.stop_requested()||bytes.size()>(16u<<20))return 0;
        return r.reply(r.context,bytes.data(),uint32_t(bytes.size()));
    };
    if(op=="auth")return reply(Json(queryAuth()).dump());
    auto cli=sharedBackend().clientPtr();
    if(!cli)return 0;
    const auto in=Json::parse(r.json);
    if(op=="artwork"){
        auto url=in.at(0).get<std::string>();
        if(!isSafeSpotifyArtworkUrl(url))return 0;
        return reply(cli->fetchArtworkBytes(url,token));
    }
    ApiError error;
    auto result=[&](bool ok,const Json& data){
        if(!ok)return reply(Json{{"error",error.message}}.dump());
        return reply(Json{{"result",data}}.dump());
    };
    if(op=="fetchPlaylist"){
        SpotifyPlaylist playlist{};
        bool ok=cli->fetchPlaylist(in.at(0).get<std::string>(),in.at(1).get<uint64_t>(),in.at(2).get<uint64_t>(),token,playlist,error);
        return result(ok,Json::array({playlist}));
    }
    if(op=="fetchAlbum"){
        SpotifyAlbum album{};
        bool ok=cli->fetchAlbum(in.at(0).get<std::string>(),in.at(1).get<uint64_t>(),in.at(2).get<uint64_t>(),token,album,error);
        return result(ok,Json::array({album}));
    }
    if(op=="fetchArtist"){
        SpotifyArtist artist{};
        bool ok=cli->fetchArtist(in.at(0).get<std::string>(),token,artist,error);
        return result(ok,Json::array({artist}));
    }
    if(op=="fetchBrowsePage"){
        std::vector<SpotifyShelf> shelves{};
        std::string title{};
        bool ok=cli->fetchBrowsePage(in.at(0).get<std::string>(),token,shelves,title,error);
        return result(ok,Json::array({shelves,title}));
    }
    if(op=="fetchHome"){
        SpotifyHome home{};
        bool ok=cli->fetchHome(in.at(0).get<std::string>(),in.at(1).get<std::string>(),token,home,error);
        return result(ok,Json::array({home}));
    }
    if(op=="search"){
        SpotifySearchResults results{};
        bool ok=cli->search(in.at(0).get<std::string>(),in.at(1).get<SearchTab>(),in.at(2).get<uint64_t>(),in.at(3).get<uint64_t>(),token,results,error);
        return result(ok,Json::array({results}));
    }
    if(op=="fetchLikedSongs"){
        std::vector<SpotifyItem> songs{};
        uint64_t total{};
        bool ok=cli->fetchLikedSongs(in.at(0).get<uint64_t>(),in.at(1).get<uint64_t>(),token,songs,total,error);
        return result(ok,Json::array({songs,total}));
    }
    if(op=="fetchLibrary"){
        SpotifyLibraryPage library{};
        bool ok=cli->fetchLibrary(in.at(0).get<uint64_t>(),in.at(1).get<uint64_t>(),token,library,error);
        return result(ok,Json::array({library}));
    }
    if(op=="fetchTopContent"){
        SpotifyTopContent top{};
        bool ok=cli->fetchTopContent(in.at(0).get<TimeRange>(),in.at(1).get<uint64_t>(),token,top,error);
        return result(ok,Json::array({top}));
    }
    if(op=="fetchWhatsNew"){
        std::vector<SpotifyNewsItem> news{};
        bool ok=cli->fetchWhatsNew(in.at(0).get<NewsKind>(),token,news,error);
        return result(ok,Json::array({news}));
    }
    if(op=="fetchBrowseCategories"){
        std::vector<SpotifyCategory> categories{};
        bool ok=cli->fetchBrowseCategories(token,categories,error);
        return result(ok,Json::array({categories}));
    }
    if(op=="fetchRecentlyPlayed"){
        std::vector<SpotifyItem> items;
        bool ok=cli->fetchRecentlyPlayed(in.at(0).get<uint64_t>(),token,items,error);
        return result(ok,Json::array({items}));
    }
    if(op=="fetchRadio"){
        std::string playlist{};
        bool ok=cli->fetchRadio(in.at(0).get<std::string>(),token,playlist,error);
        return result(ok,Json::array({playlist}));
    }
    if(op=="setProductSetting"){
        bool synced{};
        bool ok=cli->setProductSetting(in.at(0).get<AccountSetting>(),in.at(1).get<bool>(),token,error);
        if(ok&&!token.stop_requested()){
            wire::ProductState state;
            ApiError syncError;
            synced=cli->fetchProductState(token,state,syncError);
            if(synced&&!token.stop_requested())sharedBackend().updateProductState(state);
        }
        return result(ok,Json::array({synced}));
    }
    if(op=="setLibrarySaved"){
        bool ok=cli->setLibrarySaved(in.at(0).get<std::vector<std::string>>(),in.at(1).get<bool>(),token,error);
        return result(ok,Json::array({}));
    }
    return 0;
}
}

extern "C" __declspec(dllexport) void YadaCancelV1(const YadaRequestV1* request){
    std::stop_source source(std::nostopstate);
    {
        std::lock_guard lock(pendingMutex);
        if(auto it=pending.find(request);it!=pending.end())source=it->second;
    }
    source.request_stop();
}

extern "C" __declspec(dllexport) int YadaCatalogV1(const YadaRequestV1* request){
    if(!request||!request->stopped||!request->reply||!request->operation||!request->json)return 0;
    try{
        Pending task(request);
        // Check after registration so a cancellation cannot be missed.
        if(request->stopped(request->context))return 0;
        return run(*request,task.source.get_token());
    }catch(...){return 0;}
}
