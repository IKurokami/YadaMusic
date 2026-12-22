#include "ui/windows.h.inl"
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.h>
#include <systemmediatransportcontrolsinterop.h>
namespace pm {
using namespace winrt::Windows::Media;
struct MediaKeys::Impl {
    SystemMediaTransportControls controls{nullptr};
    winrt::event_token buttons{},seek{};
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
void MediaKeys::update(Track* t,bool play,double position,double length,double speed){
    auto& c=impl->controls;c.IsEnabled(t!=nullptr);
    if(!t)return;
    c.PlaybackStatus(play?MediaPlaybackStatus::Playing:MediaPlaybackStatus::Paused);
    c.PlaybackRate(speed);
    auto display=c.DisplayUpdater();display.Type(MediaPlaybackType::Music);
    auto song=display.MusicProperties();song.Title(t->title);song.Artist(t->artist);song.AlbumTitle(t->album);
    display.Update();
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
    mediaRate=together.guest()?together.status.music.rate:playing?audio->playbackRate.load():resolveSpeed(fx.speed,mixState).ratio();
    if(cfg.hidden)return;
    if(!media&&active())media=std::make_unique<MediaKeys>(hwnd,mediaMessage);
    if(media)media->update(active(),playing,position,length,mediaRate);
}catch(...){media.reset();}
}
