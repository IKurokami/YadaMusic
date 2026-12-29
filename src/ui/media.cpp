#include "ui/windows.h.inl"
#include "taskbar/style.h"
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Storage.Streams.h>
#include <systemmediatransportcontrolsinterop.h>
namespace pm {
using namespace winrt::Windows::Media;
struct MediaKeys::Impl {
    // Construct and release the controls in one WinRT apartment. The
    // callbacks only post commands to the window that owns playback.
    struct Apartment {
        Apartment(){winrt::init_apartment(winrt::apartment_type::multi_threaded);}
        ~Apartment(){winrt::uninit_apartment();}
    } apartment;
    SystemMediaTransportControls controls{nullptr};
    winrt::event_token buttons{},seek{};
    winrt::Windows::Storage::Streams::InMemoryRandomAccessStream sleeve{nullptr};
    Info last;
    bool playing{};
    double rate{};
    ~Impl(){
        if(controls)try{
            controls.ButtonPressed(buttons);controls.PlaybackPositionChangeRequested(seek);
            controls.IsEnabled(false);
        }catch(...){}
    }
};
MediaKeys::~MediaKeys()=default;
MediaKeys::MediaKeys(HWND hwnd,UINT message):impl(std::make_unique<Impl>()){
    auto factory=winrt::get_activation_factory<SystemMediaTransportControls,ISystemMediaTransportControlsInterop>();
    auto& c=impl->controls;
    winrt::check_hresult(factory->GetForWindow(hwnd,winrt::guid_of<SystemMediaTransportControls>(),winrt::put_abi(c)));
    c.IsPlayEnabled(true);c.IsPauseEnabled(true);c.IsNextEnabled(true);c.IsPreviousEnabled(true);
    c.IsStopEnabled(true);
    impl->buttons=c.ButtonPressed([hwnd,message](auto&&,const SystemMediaTransportControlsButtonPressedEventArgs& args){
        using B=SystemMediaTransportControlsButton;
        WPARAM action=0;
        switch(args.Button()){
        case B::Play:action=1;break;case B::Pause:action=2;break;
        case B::Next:action=3;break;case B::Previous:action=4;break;case B::Stop:action=5;break;
        default:return;
        }PostMessageW(hwnd,message,action,0);
    });
    impl->seek=c.PlaybackPositionChangeRequested([hwnd,message](auto&&,const PlaybackPositionChangeRequestedEventArgs& args){
        PostMessageW(hwnd,message,6,LPARAM(args.RequestedPlaybackPosition().count()/10000));
    });
}
void MediaKeys::update(Info info,bool play,double position,double length,double speed){
    auto& c=impl->controls;
    if(!info.id){c.IsEnabled(false);impl->last={};impl->sleeve=nullptr;return;}
    if(!impl->last.id)c.IsEnabled(true);
    if(!impl->last.id||play!=impl->playing){
        c.PlaybackStatus(play?MediaPlaybackStatus::Playing:MediaPlaybackStatus::Paused);
        impl->playing=play;
    }
    if(!impl->last.id||speed!=impl->rate){c.PlaybackRate(speed);impl->rate=speed;}
    if(info!=impl->last){
        auto display=c.DisplayUpdater();display.Type(MediaPlaybackType::Music);
        auto song=display.MusicProperties();song.Title(info.title);song.Artist(info.artist);song.AlbumTitle(info.album);
        if(info.id!=impl->last.id||info.cover!=impl->last.cover){
            using namespace winrt::Windows::Storage::Streams;
            // The media worker is MTA. Keep the stream alive for the shell,
            // including while the app is hidden or the old file is removed.
            display.Thumbnail(nullptr);
            impl->sleeve=nullptr;
            if(info.cover)try{
                InMemoryRandomAccessStream stream;
                DataWriter writer(stream);
                auto data=reinterpret_cast<const uint8_t*>(info.cover->data());
                writer.WriteBytes({data,data+info.cover->size()});
                writer.StoreAsync().get();
                writer.DetachStream();
                stream.Seek(0);
                display.Thumbnail(RandomAccessStreamReference::CreateFromStream(stream));
                impl->sleeve=std::move(stream);
            }catch(...){/* Keep transport controls usable without artwork. */}
        }
        display.Update();impl->last=std::move(info);
    }
    if(length>0){
        SystemMediaTransportControlsTimelineProperties timeline;
        using Span=winrt::Windows::Foundation::TimeSpan;
        Span end(int64_t(length*1e7));
        timeline.StartTime(Span(0));timeline.MinSeekTime(Span(0));timeline.EndTime(end);timeline.MaxSeekTime(end);
        timeline.Position(Span(int64_t(std::clamp(position,0.,length)*1e7)));
        c.UpdateTimelineProperties(timeline);
    }
}
void App::mediaArtwork(const Track* track){
    const auto id=track?track->id:Id{};
    const bool online=track&&track->music();
    Str source=online?Str(track->links().image):track?track->path:Str{};
    bool background=false;
#if YADA_FULL
    if(auto found=pulse.maps.find(id);found!=pulse.maps.end()){
        for(const auto& map:found->second)if(!map.background.empty()){
            background=true;source=map.background;break;
        }
    }
#endif
    if(mediaArtId==id&&mediaArtSource==source)return;
    mediaArtRequest.request_stop();mediaArtRequest=std::stop_source{};
    mediaArtId=id;mediaArtSource=source;mediaCover.reset();
    if(!id)return;
    if(together.guest()&&requestRoomArt(id,false))return;
    if(source.empty())return;
    auto lane=size_t(std::ranges::min_element(artworkLoads)-artworkLoads.begin());
    ++artworkLoads[lane];
    artworkWorkers[lane].enqueueInteractive([this,id,lane,online,background,source=std::move(source),
                                            token=mediaArtRequest.get_token()]{
        std::string jpeg;
        Pixels image;
        try{
            if(!token.stop_requested()){
                if(background)image=artworkFile(source,512);
                else if(online)image=fetchSharedArtwork(source,512,token,[&](View url){
                    return provider->sharedArtwork(url,token);
                });
                else{Track t;t.path=source;image=artwork(t,512);}
            }
            if(!token.stop_requested()&&image.width)jpeg=roomJpeg(image,false);
        }catch(...){}
        post([this,id,lane,token,hasImage=image.width!=0,pigment=image.seed,jpeg=std::move(jpeg)]()mutable{
            --artworkLoads[lane];
            if(token.stop_requested()||id!=current)return;
            if(!jpeg.empty())mediaCover=std::make_shared<const std::string>(std::move(jpeg));
            // While in the tray there may be no visible cover requesting a palette.
            // Prefer the UI's existing seed if its artwork finished first.
            if(taskbarEnabled&&hasImage&&seeds.try_emplace(id,pigment).second&&dynamic&&seed!=pigment)
                updateTheme();
            if(mediaCover)mediaUpdate();
        });
    },true);
}
void App::publishTaskbar(){
    if(!taskbarEnabled||cfg.hidden||cfg.preview)return;
    auto t=active();
    taskbar::Song snapshot;
    if(t){
        snapshot.title=t->title;snapshot.artist=t->artist;
        if(!snapshot.artist.empty()&&extensions.artistFirst())snapshot.title.swap(snapshot.artist);
        if(t->id==mediaArtId)snapshot.cover=mediaCover;
        snapshot.playing=playing||playPending;
    }
    snapshot.reduce=reduce;
    snapshot.bigSur=canvas.bigSur;
    snapshot.transport=taskbar::transportColors(desired.accent.a?desired:theme,snapshot.playing);
    taskbarPlayer.publish(std::move(snapshot));
}
void App::mediaUpdate()try{
    if(pluginHost||nativeEnabled)pluginEvent("playback");
    updateProgressTimer(!IsIconic(hwnd)&&(cfg.hidden||IsWindowVisible(hwnd)));
    mediaRate=together.guest()?together.status.music.rate:playing?audio->playbackRate.load():resolveSpeed(fx,mixState).ratio();
    if(cfg.hidden)return;
    auto t=active();
    if(!t&&!mediaRequested){publishTaskbar();return;}
    mediaArtwork(t);
    if(trayActive&&playing&&!together.guest()&&audio->current==current)position=audio->position.load();
    publishTaskbar();
    MediaKeys::Info info;
    if(t)info={t->id,t->title,t->artist,t->album,mediaCover};
    // Full snapshots can replace one another during seeks and rate drags.
    // Never pass pointers into the UI's mutable library to the worker.
    mediaWorker.enqueueLatest([this,window=hwnd,info=std::move(info),play=playing,at=position,
                               duration=length,rate=mediaRate]()mutable{
        if(closing)return;
        try{
            if(!media&&info.id)media=std::make_unique<MediaKeys>(window,mediaMessage);
            if(media)media->update(std::move(info),play,at,duration,rate);
        }catch(...){media.reset();} // Retry when the next snapshot arrives.
    });
    mediaRequested=true;
}catch(...){/* System media controls are optional. */}
}
