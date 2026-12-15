#include "online.h"
#include "vault.h"
#include "art.h"
#include "audio/decoder.h"
#include <cstdio>
#include <fstream>
using namespace pm;
#define VERIFY(cond) do{if(!(cond)){printf("Failure at line %d: %s\n",__LINE__,#cond);return 1;}}while(false)
int wmain()try{
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));check(MFStartup(MF_VERSION));
    const auto dir=exeDir()/std::format(L"test-{}-{}",GetCurrentProcessId(),GetTickCount64());
    fs::create_directories(dir);
    auto art=artwork(Track{},128);
    VERIFY(art.width==128&&art.seed!=0);
    {
        constexpr View thumb=L"https://lh3.googleusercontent.com/album=w120-h120-l90-rj";
        VERIFY(artworkSize(48,false)==128&&artworkSize(173,false)==384);
        VERIFY(artworkSize(355,false)==512&&artworkSize(625,true)>=1024);
        VERIFY(artworkSize(1275,true)==2048);
        VERIFY(artworkVariant(thumb,128)==thumb);
        VERIFY(artworkVariant(L"https://lh3.googleusercontent.com/p=w48-h48",128)==
            L"https://lh3.googleusercontent.com/p=w128-h128");
        VERIFY(artworkVariant(thumb,1280)==L"https://lh3.googleusercontent.com/album=w1280-h1280-l90-rj");
        VERIFY(artworkVariant(L"https://yt3.ggpht.com/artist=s288-c-k?foo=1",512)==
            L"https://yt3.ggpht.com/artist=s512-c-k?foo=1");
        VERIFY(artworkVariant(L"https://yt3.googleusercontent.com/p=w320-h180-rj",768)==
            L"https://yt3.googleusercontent.com/p=w768-h432-rj");
        VERIFY(artworkVariant(L"https://i.ytimg.com/vi/1234567890a/hqdefault.jpg?x=3",512)==
            L"https://i.ytimg.com/vi/1234567890a/maxresdefault.jpg");
        for(View unchanged:{L"https://example.org/album=w120-h120",L"https://yt3.ggpht.com/a?w=w120-h120",
            L"https://lh3.googleusercontent.com/p=w99999999999999999-h10",L"https://yt3.ggpht.com/a=w2048-h2048",
            L"https://i.ytimg.com/vi/1234567890a/other.jpg",L"https://yt3.ggpht.com/a=w88-h0"}){
            VERIFY(artworkVariant(unchanged,768)==unchanged);
        }
        auto brand=exeDir()/L"assets"/L"Brand.png";
        std::ifstream file(brand,std::ios::binary);
        std::string bytes{std::istreambuf_iterator<char>(file),std::istreambuf_iterator<char>()};
        auto original=decodeArtwork(bytes,2048);
        VERIFY(original.width>=512&&original.width==original.height);
        auto logo=artwork(Track{},384);
        VERIFY(logo.width==384&&logo.height==384);
        VERIFY((logo.data.front()>>24)==0&&(logo.data.back()>>24)==0);
        VERIFY((logo.data[192*384+192]>>24)>200);
        VERIFY(logo.data==decodeArtwork(bytes,384).data);
        VERIFY(decodeArtwork(bytes,384).width==384&&decodeArtwork(bytes,2049).width==0);
        VERIFY(decodeArtwork("not a picture",512).width==0);
        int requests=0;
        auto fallback=fetchArtwork(thumb,384,{},[&](View url){
            ++requests;
            if(url!=thumb)throw std::runtime_error("Higher resolution unavailable");
            return bytes;
        });
        VERIFY(requests==2&&fallback.width==384);
        requests=0;
        auto preferred=fetchArtwork(thumb,1280,{},[&](View url){
            ++requests;return url!=thumb?bytes:std::string();
        });
        VERIFY(requests==1&&preferred.width==std::min(1280u,original.width));
        requests=0;
        std::stop_source stop;
        auto cancelled=fetchArtwork(thumb,384,stop.get_token(),[&](View){
            ++requests;stop.request_stop();return bytes;
        });
        VERIFY(requests==1&&cancelled.width==0);
        Track local;local.path=(dir/L"With cover.mp3").wstring();
        fs::copy_file(brand,dir/L"With cover.png");
        VERIFY(artwork(local,1280).width==preferred.width&&artwork(local,256).width==256);
    }
    Track fixture;fixture.path=(dir/L"Nhạc.m4a").wstring();
    writeText(dir/L"Nhạc.lrc",L"[00:01]one\n[00:15]two\n");
    auto lyrics=readLyrics(fixture,dir);
    VERIFY(lyrics.timed&&lyrics.lines.size()==2&&lyrics.index(20)==1);
    auto lrc=parseLyrics(L"[offset:-200]\n[00:01.55][00:23.6]Một ngày\n[00:13]Second");
    VERIFY(lrc.index(1.7)==-1&&lrc.index(1.8)==0&&lrc.index(23.8)==2);
    auto enhanced=parseLyrics(L"[00:01.0]<00:01.00>Đêm <00:02.00>nay<00:03.00>\n[00:07]End");
    VERIFY(enhanced.lines.size()==2&&enhanced.lines[0].text==L"Đêm nay");
    VERIFY(enhanced.lines[0].words.size()==2&&enhanced.lines[0].end==3);
    VERIFY(enhanced.lines[0].progress(1.5,7)==2&&enhanced.lines[0].progress(4,7)==7);
    auto ttml=parseLyrics(LR"(<tt xmlns="http://www.w3.org/ns/ttml"><body><div>
        <p begin="00:01.200" end="3s"><span begin="1200ms" end="2s">Ánh</span> <span begin="2.5s" end="3s">trăng</span></p>
        <p begin="00:00:04.000">Second</p>
        </div></body></tt>)");
    VERIFY(ttml.timed&&ttml.lines.size()==2&&ttml.index(1.25)==0&&ttml.index(4)==1);
    VERIFY(ttml.lines[0].text==L"Ánh trăng"&&ttml.lines[0].words.size()==2&&ttml.lines[0].progress(2.3,4)==4);
    VERIFY(!parseLyrics(L"<tt><p begin=\"1s\">invalid").timed);
    VERIFY(matchLyrics(R"([{"duration":40,"syncedLyrics":"[00:01]wrong"},{"duration":80,"syncedLyrics":null},
        {"duration":82.1,"syncedLyrics":"[00:01]good"},{"duration":80,"instrumental":true,"syncedLyrics":"[00:01]wrong"}])",80)==L"[00:01]good");
    VERIFY(matchLyrics(R"([{"duration":93.1,"syncedLyrics":"[00:03]wrong"}])",90).empty());
    VERIFY(urlEncode(L"thử #") == L"th%E1%BB%AD%20%23");
    fs::copy_file(exeDir()/L"test-signals"/L"Pulse.m4a",dir/L"Nhạc.m4a");
    writeText(dir/L"Chill.m3u8",L"#EXTM3U\nNhạc.m4a\nNhạc.m4a\n");
    {
        Store db;db.open(dir);
        VERIFY(db.read().tracks.empty());
        db.scan({dir/L"Chill.m3u8"},[](Batch){},[]{return false;});
        auto r=db.read();VERIFY(r.tracks.size()==1);VERIFY(r.lists[L"Chill"].size()==2);
        auto t=r.tracks.back();printf("Imported %s, %s, %.2fs\n",utf8(t.title).c_str(),utf8(t.artist).c_str(),t.duration);
        VERIFY(t.title==L"Pulse"&&t.duration>78);
        t.liked=true;t.plays=24;db.put({t});db.save({{L"test",L"Nhạc"}});db.playlist(L"",{t.id,1});
    }
    {
        Store db;db.open(dir);auto r=db.read();VERIFY(r.queue.size()==2&&r.settings[L"test"]==L"Nhạc");
        VERIFY(r.tracks.back().liked&&r.tracks.back().plays==24);db.remove(r.tracks.back().id);
        VERIFY(db.read().queue.size()==1);
        Track t;
        t.path=L"https://example.org/sample.mp3?signature=sensitive-sample";
        t.id=stableId(t.path);db.put({t});
        VERIFY(db.read().tracks.back().path==t.path);
        auto secret=vault::protectLink(t.path);
        VERIFY(secret.starts_with(L"dpapi:")&&!secret.contains(L"sensitive-sample"));
        VERIFY(vault::recoverLink(secret)==t.path);
        VERIFY(searchKey(L"Điện Biên Phủ")==L"dien bien phu");
        VERIFY(searchKey(L"a\x0306\x0301")==searchKey(L"ắ"));
        auto binary=vault::seal("sample",L"One");
        VERIFY(vault::open(binary,L"One")=="sample");
        bool rejected=false;
        try{vault::open(binary,L"Two");}catch(...){rejected=true;}
        VERIFY(rejected);
        auto remote=[](View video){
            Track s;s.path=L"ytm:"+Str(video);s.id=stableId(s.path);s.title=L"Bài hát";
            s.image=L"https://i.ytimg.com/vi/"+Str(video)+L"/mqdefault.jpg";
            s.artistId=L"UC1234567890123456789012";s.albumId=L"MPREabcdef";
            s.format=L"YouTube Music";return s;
        };
        auto a=remote(L"abcdefghijk"),b=remote(L"1234567890A"),c=remote(L"1234567890B");
        auto d=remote(L"1234567890C"),e=remote(L"1234567890D");
        b.liked=true;c.plays=1;d.image=L"https://unapproved.invalid/image";
        db.playlist(L"",{a.id,a.id,b.id,c.id,d.id,e.id},false,{a,b,c,d,e});
        auto queued=db.read();
        VERIFY(queued.queue.size()==6&&queued.queue[0]==queued.queue[1]);
        auto find=[](Library& lib,Id id){return std::ranges::find(lib.tracks,id,&Track::id);};
        auto stored=find(queued,a.id);
        VERIFY(stored!=queued.tracks.end()&&stored->music()&&stored->path==a.path&&stored->image==a.image);
        VERIFY(stored->artistId==a.artistId&&stored->albumId==a.albumId&&stored->title==a.title);
        VERIFY(find(queued,d.id)!=queued.tracks.end()&&find(queued,d.id)->image.empty());
        db.playlist(L"Keep",{d.id});db.save({{L"marks"+std::to_wstring(e.id),L"6.2 "}});
        db.playlist(L"",{});
        auto after=db.read();
        VERIFY(find(after,a.id)==after.tracks.end());
        for(auto id:{b.id,c.id,d.id,e.id})VERIFY(find(after,id)!=after.tracks.end());
        db.playlist(L"Keep",{},true);
        after=db.read();VERIFY(find(after,d.id)==after.tracks.end());
        VERIFY(find(after,e.id)!=after.tracks.end());
    }
    fs::remove_all(dir);
    MFShutdown();CoUninitialize();return 0;
}catch(const std::exception& e){puts(e.what());return 1;}
