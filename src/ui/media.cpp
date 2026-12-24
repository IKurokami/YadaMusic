#include "ui/windows.h.inl"
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.h>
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
    if(!info.id){c.IsEnabled(false);impl->last={};return;}
    if(!impl->last.id)c.IsEnabled(true);
    if(!impl->last.id||play!=impl->playing){
        c.PlaybackStatus(play?MediaPlaybackStatus::Playing:MediaPlaybackStatus::Paused);
        impl->playing=play;
    }
    if(!impl->last.id||speed!=impl->rate){c.PlaybackRate(speed);impl->rate=speed;}
    if(info!=impl->last){
        auto display=c.DisplayUpdater();display.Type(MediaPlaybackType::Music);
        auto song=display.MusicProperties();song.Title(info.title);song.Artist(info.artist);song.AlbumTitle(info.album);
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
void App::mediaUpdate()try{
    if(playing&&reduce)SetTimer(hwnd,3,300,nullptr);
    mediaRate=together.guest()?together.status.music.rate:playing?audio->playbackRate.load():resolveSpeed(fx,mixState).ratio();
    if(cfg.hidden)return;
    auto t=active();
    if(!t&&!mediaRequested)return;
    MediaKeys::Info info;
    if(t)info={t->id,t->title,t->artist,t->album};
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
