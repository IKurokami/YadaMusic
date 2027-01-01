#include "online.h"
#include "models/home_picks.h"
#include "vault.h"
#include "art.h"
#include "audio/decoder.h"
#include <cstdio>
#include <fstream>
#include <semaphore>
#include <winsqlite/winsqlite3.h>
using namespace pm;
#define VERIFY(cond) do{if(!(cond)){printf("Failure at line %d: %s\n",__LINE__,#cond);return 1;}}while(false)
int wmain()try{
    {
        std::binary_semaphore started{0},resume{0};
        std::vector<int> seen;
        Worker worker(COINIT_APARTMENTTHREADED);
        worker.enqueue([&]{
            APTTYPE apt{};APTTYPEQUALIFIER qualifier{};
            if(SUCCEEDED(CoGetApartmentType(&apt,&qualifier))&&(apt==APTTYPE_STA||apt==APTTYPE_MAINSTA))
                seen.push_back(-1);
            started.release();
            if(!resume.try_acquire_for(std::chrono::seconds(5)))seen.push_back(-2);
        });
        VERIFY(started.try_acquire_for(std::chrono::seconds(5)));
        for(int i=1;i<=2000;++i)worker.enqueueLatest([&,i]{seen.push_back(i);});
        worker.enqueue([&]{seen.push_back(0);});
        worker.enqueueLatest([&]{seen.push_back(2001);});
        worker.enqueueLatest([&]{seen.push_back(2002);});
        for(int i=1;i<=2000;++i)worker.enqueueLatest([&,i]{seen.push_back(i);},L"order:",false);
        worker.enqueueLatest([&]{seen.push_back(3);},L"order:Mix",false);
        worker.enqueueLatest([&]{seen.push_back(4);},L"order:Mix",false);
        worker.enqueueLatest([&]{seen.push_back(5);});
        worker.enqueueLatest([&]{seen.push_back(6);},L"order:Mix",false);
        worker.enqueue([&]{seen.push_back(7);});
        worker.enqueueLatest([&]{seen.push_back(8);},L"order:Mix",false);
        resume.release();worker.finish();
        VERIFY((seen==std::vector<int>{-1,2000,0,2002,2000,4,5,6,7,8}));
    }
    {
        Track sample;
        sample.title=L"ABC";sample.artist=L"Artist";sample.album=L"Album";
        sample.prepare();
        VERIFY(sample.folded==L"abc\nartist\nalbum");
        sample.title=L"Điện";sample.prepare();
        VERIFY(sample.folded==L"dien\nartist\nalbum"&&sample.description==L"Điện · Artist");
        sample.artist=L"An; Bình";sample.credits.clear();sample.prepare(false);
        VERIFY(sample.description.empty()&&sample.folded==L"dien\nan; binh\nalbum");
        VERIFY(sample.label()==L"Điện · An; Bình"&&sample.hasArtist(L"Bình"));
        std::vector<Track> songs(1500);
        HomePicks picks;
        Ids dial,quick,expectedDial,expectedQuick;
        for(size_t i=0;i<songs.size();++i){
            auto& t=songs[i];
            t.id=i;t.liked=i%3==1;t.last=i%7;t.plays=unsigned(i%16);
            picks.add(t);
            if(t.liked||t.last||t.plays)expectedDial.push_back(i);
            expectedQuick.push_back(i);
        }
        picks.collect(dial,quick);
        std::stable_sort(expectedDial.begin(),expectedDial.end(),[&](Id a,Id b){
            auto& x=songs[a];auto& y=songs[b];
            if(x.last!=y.last)return x.last>y.last;
            if(x.liked!=y.liked)return x.liked;
            return x.plays>y.plays;
        });
        auto rank=[&](Id i){return 4u*songs[i].liked+std::min(songs[i].plays,10u);};
        std::stable_sort(expectedQuick.begin(),expectedQuick.end(),[&](Id a,Id b){return rank(a)>rank(b);});
        expectedDial.resize(8);expectedQuick.resize(48);
        VERIFY(dial==expectedDial&&quick==expectedQuick);
    }
    check(CoInitializeEx(nullptr,COINIT_MULTITHREADED));check(MFStartup(MF_VERSION));
    const auto dir=exeDir()/std::format(L"test-{}-{}",GetCurrentProcessId(),GetTickCount64());
    fs::create_directories(dir);
    {
        auto root=dir/L"slot-test";
        Store db;db.open(root);
        Ids ids(30001);
        for(size_t i=0;i<ids.size();++i)ids[i]=10+i;
        ids[3]=ids[1];
        auto begin=now();
        db.playlist(L"",ids);
        auto initial=now()-begin;
        sqlite3* handle=nullptr;
        VERIFY(sqlite3_open16((root/L"library.db").c_str(),&handle)==SQLITE_OK);
        // Reject full rewrites and unchanged row updates even on a fast SSD.
        VERIFY(sqlite3_exec(handle,
            "CREATE TRIGGER no_clear BEFORE DELETE ON entries BEGIN SELECT RAISE(ABORT,'full rewrite'); END;"
            "CREATE TRIGGER no_repeat BEFORE UPDATE ON entries WHEN OLD.id=NEW.id "
            "BEGIN SELECT RAISE(ABORT,'unmodified slot'); END;",nullptr,nullptr,nullptr)==SQLITE_OK);
        std::swap(ids[1],ids[2]);
        begin=now();db.playlist(L"",ids);
        printf("30k queue initial write %.3f ms, adjacent move %.3f ms on file worker path\n",
               initial*1000,(now()-begin)*1000);
        VERIFY(db.read().queue==ids);
        db.playlist(L"",ids);
        std::swap(ids.front(),ids.back());
        db.playlist(L"",ids);VERIFY(db.read().queue==ids);
        VERIFY(sqlite3_exec(handle,"DROP TRIGGER no_clear; DROP TRIGGER no_repeat;",nullptr,nullptr,nullptr)==SQLITE_OK);
        // A missing database slot requires compacting, even if all visible
        // IDs match. A bulk shuffle must still replace every changed row.
        db.remove(ids[7]);ids.erase(ids.begin()+7);db.playlist(L"",ids);
        sqlite3_stmt* st=nullptr;
        VERIFY(sqlite3_prepare_v2(handle,"SELECT id FROM entries WHERE name='' AND slot=7",-1,&st,nullptr)==SQLITE_OK);
        VERIFY(sqlite3_step(st)==SQLITE_ROW&&Id(sqlite3_column_int64(st,0))==ids[7]);
        sqlite3_finalize(st);sqlite3_close(handle);
        std::reverse(ids.begin(),ids.end());db.playlist(L"",ids);
        VERIFY(db.read().queue==ids);
    }
    {
        Pixels source{1280,853,std::vector<uint32_t>(1280*853)};
        for(unsigned y=0;y<source.height;++y)for(unsigned x=0;x<source.width;++x)
            source.data[y*source.width+x]=0xff000000u|((x%256)<<16)|((y%256)<<8)|(x+y)%256;
        auto compressed=roomJpeg(source,true);
        VERIFY(!compressed.empty()&&compressed.size()<2*1024*1024);
        auto decoded=decodeArtwork(compressed,1280);
        VERIFY(decoded.width==1280&&decoded.height==853);
        VERIFY(decodeArtwork(compressed,192).width==192);
        VERIFY(roomJpeg({},false).empty());
    }
    {
        constexpr View thumb=L"https://lh3.googleusercontent.com/album=w120-h120-l90-rj";
        VERIFY(artworkSize(48,false)==96&&artworkSize(54,false)==96);
        VERIFY(artworkSize(55,false)==128&&artworkSize(173,false)==384);
        Track remote;
        VERIFY(!remote.catalogLinks&&remote.links().image.empty());
        remote.setLinks({L"first",L"artist",L"album"});
        auto snapshot=remote;
        VERIFY(snapshot.catalogLinks==remote.catalogLinks);
        remote.setLinks({L"second",L"",L""});
        VERIFY(snapshot.links().image==L"first"&&remote.links().image==L"second");
        remote.setLinks({});
        VERIFY(!remote.catalogLinks&&snapshot.links().albumId==L"album");
        VERIFY(artworkSize(96,true)==256&&artworkSize(364,true)==640);
        VERIFY(artworkSize(448,true)==640&&artworkSize(449,true)==1024);
        VERIFY(artworkSize(960,true)==1280&&artworkSize(961,true)==2048);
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
        constexpr View videoThumb=L"https://i.ytimg.com/vi/1234567890a/hqdefault.jpg?x=3";
        VERIFY(artworkVariant(videoThumb,384)==videoThumb);
        VERIFY(artworkVariant(videoThumb,512)==
            L"https://i.ytimg.com/vi/1234567890a/maxresdefault.jpg");
        for(View unchanged:{L"https://example.org/album=w120-h120",L"https://yt3.ggpht.com/a?w=w120-h120",
            L"https://lh3.googleusercontent.com/p=w99999999999999999-h10",L"https://yt3.ggpht.com/a=w2048-h2048",
            L"https://i.ytimg.com/vi/1234567890a/other.jpg",L"https://yt3.ggpht.com/a=w88-h0"}){
            VERIFY(artworkVariant(unchanged,768)==unchanged);
        }
        auto brand=exeDir()/L"assets"/L"YadaMusic.png";
        std::ifstream file(brand,std::ios::binary);
        std::string bytes{std::istreambuf_iterator<char>(file),std::istreambuf_iterator<char>()};
        auto original=decodeArtwork(bytes,2048);
        VERIFY(original.width>=512&&original.width==original.height);
        VERIFY(!artwork(Track{},384).width);
        auto logo=decodeArtwork(bytes,384);
        VERIFY(logo.width==384&&logo.height==384);
        VERIFY((logo.data.front()>>24)==0&&(logo.data.back()>>24)==0);
        VERIFY((logo.data[192*384+192]>>24)>200);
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
        auto art=artwork(local,128);
        VERIFY(art.width==128&&art.seed!=0);
        VERIFY(artwork(local,1280).width==preferred.width&&artwork(local,256).width==256);
    }
    Track fixture;fixture.path=(dir/L"Nhạc.m4a").wstring();
    writeText(dir/L"Nhạc.lrc",L"[00:01]one\n[00:15]two\n");
    auto lyrics=readLyrics(fixture,dir);
    VERIFY(lyrics.timed&&lyrics.lines.size()==2&&lyrics.index(15)==1&&lyrics.index(20)==-1);
    writeText(dir/L"Nhạc.ttml",LR"(<tt><p begin="0s" end="11s"><span begin="3s" end="4s">Một</span></p></tt>)");
    auto sidecar=readLyrics(fixture,dir);
    VERIFY(sidecar.wordTimed()&&sidecar.index(1)==-1&&sidecar.index(3)==0&&sidecar.index(4)==-1);
    fs::create_directories(dir/L"lyrics");
    auto imported=dir/L"lyrics"/std::format(L"{}.lrc",fixture.id);
    writeText(imported,L"[00:04]My edit");
    VERIFY(readLyrics(fixture,dir).lines.front().text==L"My edit");
    Track cloudTrack;cloudTrack.id=fixture.id;cloudTrack.path=L"ytm:a1234567890";
    fs::create_directories(dir/L"cache");
    auto cache=lyricPath(dir,cloudTrack.id);
    writeText(cache,L"[00:01]Old line");
    auto manual=readLyrics(cloudTrack,dir);
    VERIFY(!manual.needsLookup()&&manual.lines.front().text==L"My edit");
    VERIFY(manual.source==L"Imported file");
    VERIFY(readLyrics(cloudTrack,dir,LyricSource::Lrclib).source==L"LRCLIB");
    VERIFY(readLyrics(cloudTrack,dir,LyricSource::Unison).lines.empty());
    VERIFY(readLyrics(cloudTrack,dir,LyricSource::YouTube).lines.empty());
    fs::remove(imported);fs::remove(dir/L"Nhạc.ttml");
    auto savedLyrics=readLyrics(cloudTrack,dir);
    VERIFY(readLyrics(cloudTrack,dir,LyricSource::Files).lines.empty());
    VERIFY(savedLyrics.timed&&savedLyrics.needsLookup()&&savedLyrics.lines.front().text==L"Old line");
    writeText(cache,L"Cached plain text");
    auto plain=readLyrics(cloudTrack,dir);
    VERIFY(!plain.timed&&plain.needsLookup()&&plain.lines.size()==1);
    writeText(cache,L"[00:01]<00:01>Đã <00:02>khớp<00:03>");
    auto precise=readLyrics(cloudTrack,dir);
    VERIFY(precise.wordTimed()&&!precise.needsLookup());
    fs::remove(cache);
    auto srt=parseLyricFile(L"1\r\n00:00:01,450 --> 00:00:03,200\r\n<i>Test</i> &amp; one\r\nTiếng Việt\r\n\r\n2\r\n00:00:12,000 --> 00:00:13,000\r\nNext",fixture);
    VERIFY(srt.lines.size()==2&&srt.index(1.44)==-1&&srt.index(1.45)==0&&srt.index(3.2)==-1&&srt.index(12)==1);
    VERIFY(srt.lines[0].text==L"Test & one Tiếng Việt");
    auto vtt=parseLyricFile(L"WEBVTT\n\nNOTE ignore this\n\nid1\n00:02.500 --> 00:04.000 align:start\n<v A>Sample</v>\n\n00:03.00 --> 00:02.00\nInvalid",fixture);
    VERIFY(vtt.lines.size()==1&&vtt.lines[0].text==L"Sample"&&vtt.index(2.499)==-1&&vtt.index(2.5)==0);
    VERIFY(parseLyricFile(L"WEBVTT\n\nbad --> bad\nIgnore me",fixture).lines.empty());
    VERIFY(parseLyricFile(L"[12000,800]Test(12000,800)",fixture).wordTimed());
    Track tagged;tagged.id=8173;tagged.path=(exeDir()/L"test-signals-beats"/L"tags.flac").wstring();
    auto tags=readLyrics(tagged,dir,LyricSource::Embedded);
    VERIFY(tags.timed&&tags.lines.size()==1&&tags.lines[0].text==L"Embedded marker"&&tags.source==L"Embedded tags");
    VERIFY(readLyrics(tagged,dir).index(1.25)==0);
    VERIFY(readLyrics(tagged,dir,LyricSource::Files).lines.empty());
    auto lrc=parseLyrics(L"[offset:-200]\n[00:01.55][00:23.6]Một ngày\n[00:13]Second");
    VERIFY(lrc.index(1.7)==-1&&lrc.index(1.8)==0&&lrc.index(23.8)==2);
    auto enhanced=parseLyrics(L"[00:01.0]<00:01.00>Đêm <00:02.00>nay<00:03.00>\n[00:07]End");
    VERIFY(enhanced.lines.size()==2&&enhanced.lines[0].text==L"Đêm nay");
    VERIFY(enhanced.lines[0].words.size()==2&&enhanced.lines[0].end==3);
    VERIFY(enhanced.lines[0].progress(1.5)==2&&enhanced.lines[0].progress(4)==7);
    auto ttml=parseLyrics(LR"(<tt xmlns="http://www.w3.org/ns/ttml"><body><div>
        <p begin="00:01.200" end="3s"><span begin="1200ms" end="2s">Ánh</span> <span begin="2.5s" end="3s">trăng</span></p>
        <p begin="00:00:04.000">Second</p>
        </div></body></tt>)");
    VERIFY(ttml.timed&&ttml.lines.size()==2&&ttml.index(1.25)==0&&ttml.index(4)==1);
    VERIFY(ttml.lines[0].text==L"Ánh trăng"&&ttml.lines[0].words.size()==2&&ttml.lines[0].progress(2.3)==4);
    // A lyric stops at the actual vocal end, never at the following verse or EOF.
    VERIFY(ttml.index(3)==-1&&enhanced.at(5).active==-1&&enhanced.at(5).anchor==0);
    auto longTrack=parseLyrics(LR"(<m:tt xmlns:m="http://www.w3.org/ns/ttml"><m:body>
        <m:p begin="385000ms">Đoạn cuối</m:p><m:p begin="385600ms"/>
        <m:p begin="395s"><m:span begin="395200ms" end="396500ms">Coda</m:span></m:p>
        </m:body></m:tt>)");
    VERIFY(longTrack.timed&&longTrack.lines.size()==2&&longTrack.wordTimed());
    VERIFY(longTrack.index(385.5)==0&&longTrack.index(385.6)==-1&&longTrack.index(395)==-1);
    VERIFY(longTrack.index(395.2)==1&&longTrack.index(396.5)==-1);
    auto phrase=parseLyrics(LR"(<tt><body><p begin="0s" end="28s">
        <span begin="1s" end="2s">♪</span> <span begin="4s" end="5s">Ngày</span>
        <span begin="5s" end="11s"> </span><span begin="11s" end="12s">mai</span>
        <span begin="12s" end="24s">♫</span></p></body></tt>)");
    VERIFY(phrase.timed&&phrase.lines[0].time==4&&phrase.lines[0].words.size()==2&&phrase.lines[0].end==12);
    VERIFY(phrase.lines[0].text==L"Ngày mai");
    VERIFY(phrase.at(2).nextVocal==4&&phrase.index(4.99)==0&&phrase.index(5)==-1);
    VERIFY(phrase.at(9).nextVocal==11&&phrase.index(11)==0&&phrase.index(12)==-1&&phrase.at(12).nextVocal==-1);
    VERIFY(phrase.at(11,-50).active==-1&&phrase.at(10.95,50).active==0&&phrase.at(8).anchor==0);
    auto nested=parseLyrics(LR"(<tt><body><p begin="0s" end="29s">
      <span begin="0s" end="28s">
        <span begin="6s" end="7s">Xin</span>
        <span begin="7s" end="8s"><span>chào</span></span>
      </span></p></body></tt>)");
    VERIFY(nested.wordTimed()&&nested.lines[0].words.size()==2&&nested.lines[0].text==L"Xin chào");
    VERIFY(nested.at(5.5).active==-1&&nested.at(6).active==0&&nested.at(8).active==-1);
    VERIFY(nested.lines[0].progress(6)==0&&nested.lines[0].progress(7)==4);
    auto untimed=parseLyrics(L"<tt><body><p>Chưa có giờ</p><p>Second line</p></body></tt>");
    VERIFY(!untimed.timed&&untimed.lines.size()==2&&untimed.lines[0].text==L"Chưa có giờ");
    auto copiedEnd=parseLyrics(L"[00:02]Oh<00:30>\n[00:30]We meet again<00:34>");
    VERIFY(copiedEnd.at(2.5).active==0&&copiedEnd.at(10).active==-1&&copiedEnd.at(10).nextVocal==30);
    VERIFY(ttml.index(2.3)==0); // A half-second breath should not flash the line off.
    auto chorus=parseLyrics(L"[offset:250]\n[00:03][00:23]rain\n[00:25]\n[00:05]\n[00:31]sun<00:36.400>");
    VERIFY(chorus.lines.size()==3&&chorus.lines[0].end==5&&chorus.lines[1].end==25);
    VERIFY(chorus.at(2.80,-50).active==0&&chorus.at(4.8,-50).active==-1);
    VERIFY(chorus.at(29).anchor==1&&chorus.at(35).active==2&&chorus.at(36.15).active==-1);
    auto gap=parseLyrics(L"[00:04]Đêm\n[00:26]♪\n[00:51]Dưới ánh trăng\n[00:55]Câu cuối");
    VERIFY(gap.lines.size()==3&&gap.lines.front().end<8&&gap.index(10)==-1&&gap.index(26)==-1&&gap.index(80)==-1);
    auto markers=parseLyrics(L"[00:01]Lời\n[00:02][…]\n[00:03]【NHẠC DẠO】\n[00:04](INSTRUMENTAL)\n[00:15]歌");
    VERIFY(markers.lines.size()==2&&markers.lines[0].end==2&&markers.at(4).nextVocal==15);
    auto spans=parseLyrics(LR"(<tt xml:lang="ja"><body><p begin="1s" end="21s"><span begin="1s" dur="1s">空</span><span begin="2s" end="4s">の星</span></p>
        <p><span begin="22s" end="23s">笑う</span></p></body></tt>)");
    VERIFY(spans.language==L"ja"&&spans.lines.size()==2&&spans.wordTimed());
    VERIFY(spans.lines[0].end==4&&spans.index(7)==-1&&spans.index(22)==1&&spans.index(23)==-1);
    auto lastWord=parseLyrics(L"[00:02]<00:02>A <00:03>song\n[00:31]B");
    VERIFY(lastWord.index(3.2)==0&&lastWord.index(6)==-1&&lastWord.lines[0].progress(6)==6);
    auto sustain=parseLyrics(L"[00:01]<00:01>Ah<00:12>\n[00:24]B");
    VERIFY(sustain.index(11)==0&&sustain.index(12)==-1&&sustain.lines[0].progress(6.5)==1);
    auto untagged=parseLyrics(L"[00:01]Say <00:02>hey<00:04>");
    VERIFY(untagged.lines[0].words.size()==2&&untagged.lines[0].progress(1.5)==2);
    auto bilingual=parseLyrics(L"[00:01]夕暮れ\n[00:01]Chạng vạng\n[00:04]夜\n[00:04]Đêm");
    VERIFY(bilingual.lines.size()==2&&bilingual.captionLanguages.size()==1&&bilingual.language==L"ja");
    VERIFY(bilingual.lines[0].caption(L"Second line")==L"Chạng vạng"&&bilingual.lines[1].text==L"夜");
    // Both translations use the leading paragraph time. The first actual
    // word starts later. None of the three texts should paint in the intro.
    auto lateStart=parseLyrics(L"[00:01]Mùa hè\n[00:01]<00:04>夏<00:05>の日<00:06>\n[00:01]Summer\n[00:14]夜");
    VERIFY(lateStart.lines.size()==2&&lateStart.lines[0].text==L"夏の日"&&lateStart.lines[0].words.size()==2);
    VERIFY(lateStart.index(1)==-1&&lateStart.at(3.99).nextVocal==4&&lateStart.index(4)==0&&lateStart.index(6)==-1);
    VERIFY(lateStart.captionLanguages.size()==2&&lateStart.lines[0].captions[0].text==L"Mùa hè"&&
        lateStart.lines[0].captions[1].text==L"Summer");
    auto translated=parseLyrics(LR"(<tt xmlns:i="urn:lyric-test" xml:lang="ja">
      <head><metadata><i:iTunesMetadata>
        <translations xml:lang="vi"><translation><text for="L1">Trời <span>xanh</span></text></translation></translations>
        <transliterations><transliteration><text for="L1">aozora</text></transliteration></transliterations>
      </i:iTunesMetadata></metadata></head>
      <body><p begin="2s" end="14s" i:key="L1"><span begin="4s" end="5s">青空</span></p>
      <p begin="15s" end="16s">星<span i:role="x-translation" xml:lang="vi">Sao</span></p></body></tt>)");
    VERIFY(translated.lines.size()==2&&translated.captionLanguages.size()==2);
    VERIFY(translated.index(2.9)==-1&&translated.index(4.1)==0&&translated.index(5)==-1);
    VERIFY(translated.lines[0].caption(L"vi")==L"Trời xanh"&&translated.lines[0].caption(L"Romanization")==L"aozora");
    VERIFY(translated.lines[1].caption(L"vi")==L"Sao"&&translated.lines[1].text==L"星");
    auto noLang=parseLyrics(LR"(<tt><p begin="1s">はな</p><p begin="6s">花</p></tt>)");
    VERIFY(noLang.language==L"ja"&&noLang.japanese(noLang.lines.back().text));
    VERIFY(!parseLyrics(L"<tt><p begin=\"1s\">invalid").timed);
    VERIFY(matchLyrics(R"([{"duration":40,"syncedLyrics":"[00:01]wrong"},{"duration":80,"syncedLyrics":null},
        {"duration":82.1,"syncedLyrics":"[00:01]good"},{"duration":80,"instrumental":true,"syncedLyrics":"[00:01]wrong"}])",80)==L"[00:01]good");
    VERIFY(matchLyrics(R"([{"duration":93.1,"syncedLyrics":"[00:03]wrong"}])",90).empty());
    auto choices=R"json([{"trackName":"Nàng Thơ (Live)","artistName":"Hoàng Dũng","duration":220,"syncedLyrics":"[00:01]live"},
        {"trackName":"Nàng Thơ","artistName":"Different singer","duration":220,"syncedLyrics":"[00:03]cover"},
        {"trackName":"Nang Tho","artistName":"Hoang Dung, Duet","duration":223,"syncedLyrics":"[00:05]studio"}])json";
    VERIFY(matchLyrics(choices,220,L"Nàng Thơ (Official MV)",L"Hoàng Dũng")==L"[00:05]studio");
    VERIFY(matchLyrics(choices,220,L"Nàng Thơ (Live)",L"Hoàng Dũng")==L"[00:01]live");
    VERIFY(matchLyrics(choices,220,L"Nàng Thơ (Remix)",L"Hoàng Dũng").empty());
    VERIFY(matchLyrics(choices,219.99,L"Nàng Thơ",L"Hoàng Dũng").empty());
    Lyrics credits;credits.unisonVideo=L"v_123";credits.curatorKey=L"a-b";
    VERIFY(credits.creditUrl(false)==L"https://unison.betterlyrics.org/song/v_123");
    VERIFY(credits.creditUrl(true)==L"https://unison.betterlyrics.org/curator/a-b");
    credits.curatorKey=L"../another-key";VERIFY(credits.creditUrl(true).empty());
    VERIFY(urlEncode(L"thử #") == L"th%E1%BB%AD%20%23");
    fs::copy_file(exeDir()/L"test-signals"/L"Pulse.m4a",dir/L"Nhạc.m4a");
    writeText(dir/L"Chill.m3u8",L"#EXTM3U\nNhạc.m4a\nNhạc.m4a\n");
    {
        Store db;db.open(dir);
        VERIFY(db.read().tracks.empty());
        VERIFY(!db.resume().track.id);
        Version item{0,~Id(10),L"  Sau nửa đêm  ",presetParams(1),0,0,true};
        auto saved=db.change(VersionOp::Save,item);
        VERIFY(saved.name==L"Sau nửa đêm"&&db.read().versions.front().pinned);
        item.name=L"SAU NỬA ĐÊM";
        bool rejected=false;
        try{db.change(VersionOp::Save,item);}catch(...){rejected=true;}
        VERIFY(rejected&&db.read().versions.size()==1);
        {
            // Name comparisons use NFC and case folding within a song.
            VersionIndex index({{11,5,L"Café"},{12,5,L"CAFÉ (2)"},{13,5,L"Café (4)"},
                {14,5,L"Café (2) (2)"},{15,6,L"Café (3)"},{16,5,L"Remix (2)"},saved});
            VERIFY(index.forSong(5).size()==5&&index.forSong(5)[1].id==12&&index.forSong(7).empty());
            VERIFY(!index.pinned(5)&&index.pinned(saved.track)&&index.pinned(saved.track)->id==saved.id);
            VERIFY(!index.find(6,11)&&!index.find(6,13)&&!index.find(5,999));
            VERIFY(index.find(5,11)&&index.find(5,12));
            VERIFY(index.duplicateName(*index.find(5,11))==L"Café (3)");
            VERIFY(index.duplicateName(*index.find(5,12))==L"CAFÉ (2) (3)");
            VERIFY(index.duplicateName({0,5,Str(54,L'x')})==L"Remix (3)");
            VERIFY(!versionError(L" Cafe\u0301 ",5,0,index).empty());
            VERIFY(versionError(L" Cafe\u0301 ",5,11,index).empty());
            VERIFY(versionError(L" Cafe\u0301 ",6,0,index).empty());
            Versions copies;
            for(Id i=2;i<=10001;++i)copies.push_back({i,9,std::format(L"Test ({})",i)});
            VersionIndex many(std::move(copies));
            VERIFY(many.duplicateName({1,9,L"Test"})==L"Test (10002)");
        }
        auto other=item;other.track=12;other.pinned=false;
        db.change(VersionOp::Save,other);
        other.id=saved.id;other.pinned=true;
        rejected=false;try{db.change(VersionOp::Pin,other);}catch(...){rejected=true;}
        VERIFY(rejected);
        // Read an actual v1 payload. Upgrade only the edited version.
        RemixParams legacy;
        VERIFY(decodeMix(L"1 1 85 0 0 25 24 0 0 65 10 0 0 0 0 900 20 -48 75 6",legacy));
        VERIFY(legacy==presetParams(1)&&!legacy.ownTone);
        auto full=studioPreset(8);full.intensity=67;full.eq.bands[2]=-7;full.eq.enhance[3]=59;
        full.bass=4;full.custom=true;
        for(int i=0;i<=studioPresetCount;++i){
            RemixParams roundtrip;
            VERIFY(decodeMix(encodeMix(studioPreset(i)),roundtrip)&&roundtrip==studioPreset(i));
        }
        // Exercise both import directions at every slider step. Old song
        // versions inherit fractional gains, which must survive a later save.
        for(int i=1;i<=studioPresetCount;++i)for(int amount=0;amount<=100;++amount){
            auto tone=studioPreset(i);tone.intensity=amount;
            RemixParams back;
            for(int j=1;j<=studioPresetCount;++j){
                auto effects=studioPreset(j);effects.intensity=amount;
                auto combined=combineStudio(effects,tone,PresetPart::EqAndBass);
                VERIFY(decodeMix(encodeMix(combined),back)&&back==combined);
                VERIFY(back==combineStudio(tone,effects,PresetPart::FxAndSpeed));
            }
            for(int j=1;j<=7;++j){
                auto upgraded=RemixSnapshot{1,1,{presetParams(j),true}}.songSettings(tone);
                VERIFY(upgraded.ownTone&&upgraded.overrideBass&&upgraded.eq==tone.rendered().eq);
                VERIFY(decodeMix(encodeMix(upgraded),back)&&back==upgraded);
            }
        }
        RemixParams decoded;
        VERIFY(decodeMix(encodeMix(full),decoded)&&decoded==full);
        auto invalid=full;invalid.eq.bands[0]=13;
        VERIFY(!decodeMix(encodeMix(invalid),decoded)&&decoded==full);
        invalid=full;invalid.intensity=101;
        VERIFY(!decodeMix(encodeMix(invalid),decoded)&&!decodeMix(encodeMix(full)+L" 0",decoded));
        invalid=full;invalid.eq.enhance[3]=-1;
        VERIFY(!decodeMix(encodeMix(invalid),decoded));
        saved.params=full;db.change(VersionOp::Update,saved);
        bool broken=false;
        auto pinned=db.versions(broken,saved.track);
        VERIFY(!broken&&pinned.size()==1&&pinned.front().params==full);
        VERIFY(db.read().versions.size()==2);
        db.change(VersionOp::Delete,saved);
        VERIFY(db.read().versions.size()==1);
        db.change(VersionOp::Restore,saved);
        VERIFY(db.versions(broken,saved.track).front().params==full&&!broken);
        VERIFY(versionError(Str(61,L'a'),12,0,{}).size());
        db.scan({dir/L"Chill.m3u8"},[](Batch){},[]{return false;});
        auto r=db.read();VERIFY(r.tracks.size()==1);VERIFY(r.lists[L"Chill"].size()==2);
        auto t=r.tracks.back();printf("Imported %s, %s, %.2fs\n",utf8(t.title).c_str(),utf8(t.artist).c_str(),t.duration);
        VERIFY(t.title==L"Pulse"&&t.duration>78);
        t.liked=true;t.plays=24;db.put({t});db.save({{L"test",L"Nhạc"}});db.playlist(L"",{t.id,1});
    }
    {
        Store db;db.open(dir);auto r=db.read();VERIFY(r.queue.size()==2&&r.settings[L"test"]==L"Nhạc");
        auto resume=db.resume();
        VERIFY(resume.track.id==r.tracks.back().id&&resume.track.plays==24&&resume.settings.at(L"test")==L"Nhạc");
        VERIFY(!db.resume(1).track.id&&!db.resume(30000).track.id);
        db.recordMix({resume.track.id},0,1700000000,false);
        db.recordMix({resume.track.id},0,1800000000,false);
        db.recordMix({resume.track.id},2025,0,true);
        db.recordMix({resume.track.id},2025,0,false);
        db.recordMix({resume.track.id},2026,0,true);
        auto facts=db.mixHistory(2026).at(resume.track.id);
        VERIFY(facts.added==1700000000&&facts.nights==2&&facts.priorYear==2);
        VERIFY(db.mixHistory(2027).at(resume.track.id).priorYear==1);
        db.clearHistory();
        auto clearedFacts=db.mixHistory(2026).at(resume.track.id);
        VERIFY(clearedFacts.added==facts.added&&!clearedFacts.nights&&!clearedFacts.priorYear);
        db.save({{L"osuMap:42",L"7"},{L"osuAudio",L"private path"},{L"osuLastSong",L"5"},
                 {L"osuOther",L"keep"},{L"ordinary",L"preserve"}});
        db.beginPluginErase("native-osu");
        db.finishPluginErase("native-osu",true); // interrupted before profile commit
        VERIFY(db.resume().settings.at(L"osuMap:42")==L"7");
        db.beginPluginErase("native-osu");db.finishPluginErase("native-osu",false);
        auto prefs=db.resume().settings;
        VERIFY(!prefs.contains(L"osuMap:42")&&!prefs.contains(L"osuLastSong")&&!prefs.contains(L"osuAudio"));
        VERIFY(!prefs.contains(L"erasePlugin.native-osu")&&prefs.at(L"osuOther")==L"keep"&&prefs.at(L"ordinary")==L"preserve");
        VERIFY(!db.mixHistory(2026).empty());
        db.beginPluginErase("native-smart-mix");db.finishPluginErase("native-smart-mix",false);
        VERIFY(db.mixHistory(2026).empty()&&!db.resume().settings.contains(L"erasePlugin.native-smart-mix"));
        auto cleared=db.resume();
        VERIFY(!cleared.track.plays&&!cleared.track.last&&cleared.track.liked&&cleared.track.title==resume.track.title);
        db.put({resume.track});
        {
            // Upgrade while the previous database still has live WAL pages.
            auto fresh=dir/L"YadaMusic";
            db.save({{L"upgrade",L"first"}});
            writeText(dir/L"lyrics"/L"123.lrc",L"[00:03]Hoàng hôn");
            writeText(dir/L"google.dat",L"test fixture");
            Store migrated;migrated.open(fresh,dir);
            auto copy=migrated.read();
            VERIFY(copy.settings.at(L"upgrade")==L"first"&&copy.queue==r.queue);
            VERIFY(copy.versions.size()==r.versions.size()&&copy.lists==r.lists);
            VERIFY(migrated.resume().track.id==resume.track.id);
            VERIFY(fs::is_regular_file(fresh/L"lyrics"/L"123.lrc")&&!fs::exists(fresh/L"google.dat"));
            db.save({{L"upgrade",L"second"}});
            Store again;again.open(fresh,dir);
            VERIFY(again.read().settings.at(L"upgrade")==L"first");
            VERIFY(db.read().settings.at(L"upgrade")==L"second");
            Store isolated;isolated.open(dir/L"isolated");
            VERIFY(isolated.read().tracks.empty());
        }
        VERIFY(r.versions.size()==2);
        VERIFY(std::ranges::any_of(r.versions,[](auto& v){return v.pinned&&v.params.ownTone&&v.params.vintage&&v.params.intensity==67&&v.params.eq.bands[2]==-7;}));
        VERIFY(r.tracks.back().liked&&r.tracks.back().plays==24);db.remove(r.tracks.back().id);
        VERIFY(db.read().queue.size()==1);
        Track t;
        t.path=L"https://example.org/sample.mp3?signature=sensitive-sample";
        t.id=stableId(t.path);db.put({t});
        VERIFY(db.read().tracks.back().path==t.path);
        db.playlist(L"",{t.id});
        LibraryIndex player;
        VERIFY(!db.resume().track.id&&db.read(&player).tracks.empty()&&player.tracks.empty());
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
            s.setLinks({L"https://i.ytimg.com/vi/"+Str(video)+L"/mqdefault.jpg",
                        L"UC1234567890123456789012",L"MPREabcdef"});
            s.format=L"YouTube Music";return s;
        };
        auto a=remote(L"abcdefghijk"),b=remote(L"1234567890A"),c=remote(L"1234567890B");
        auto d=remote(L"1234567890C"),e=remote(L"1234567890D");
        a.artist=L"First, Second";
        a.credits={{L"First",a.links().artistId},{L"Second",L"UC2234567890123456789012"}};
        b.artist=L"Single, Group";b.credits={{b.artist,b.links().artistId}};
        b.liked=true;c.plays=1;d.setLinks({L"https://unapproved.invalid/image",d.links().artistId,d.links().albumId});
        db.playlist(L"",{a.id,a.id,b.id,c.id,d.id,e.id},false,{a,b,c,d,e});
        db.save({{L"cursor",L"2"},{L"position",L"91746"},{L"marks1",L"1.25 "},{L"originalOrder",L"1 2 3 "}});
        auto mix=db.change(VersionOp::Save,{0,b.id,L"Test resume",presetParams(3),0,0,true});
        auto start=db.resume();
        VERIFY(start.track.id==b.id&&start.track.credits==b.credits&&start.track.links().image==b.links().image);
        VERIFY(start.settings.at(L"position")==L"91746"&&!start.settings.contains(L"marks1")&&!start.settings.contains(L"originalOrder"));
        VERIFY(start.pinned.size()==1&&start.pinned.front().id==mix.id&&start.pinned.front().pinned);
        auto duplicate=db.resume(1);
        VERIFY(duplicate.track.id==a.id&&duplicate.track.credits==a.credits&&duplicate.pinned.empty());
        VERIFY(db.resume(4).track.links().image.empty());
        db.change(VersionOp::Delete,mix);
        auto queued=db.read();
        LibraryIndex index;
        auto indexed=db.read(&index);
        VERIFY(indexed.queue==queued.queue&&indexed.tracks.empty()&&index.music.size()==5&&index.tracks.size()==5);
        VERIFY(index.all.size()==2&&index.tracks.at(b.id).credits==b.credits&&index.tracks.at(a.id).description.empty());
        VERIFY(indexed.settings.at(L"originalOrder")==L"1 2 3 "&&indexed.settings.at(L"marks1")==L"1.25 ");
        db.save({{L"marks2",L"4.25 8.5 "}});
        db.save({{L"marks1",L""},{L"volume",L"71"}});
        auto edited=db.read().settings;
        VERIFY(edited.at(L"marks1").empty()&&edited.at(L"marks2")==L"4.25 8.5 ");
        VERIFY(edited.at(L"originalOrder")==L"1 2 3 ");
        VERIFY(queued.queue.size()==6&&queued.queue[0]==queued.queue[1]);
        auto find=[](Library& lib,Id id){return std::ranges::find(lib.tracks,id,&Track::id);};
        auto stored=find(queued,a.id);
        VERIFY(stored!=queued.tracks.end()&&stored->music()&&stored->path==a.path&&stored->links().image==a.links().image);
        VERIFY(stored->links().artistId==a.links().artistId&&stored->links().albumId==a.links().albumId&&stored->title==a.title);
        VERIFY(stored->credits==a.credits&&stored->hasArtist(L"Second"));
        VERIFY(find(queued,b.id)->credits==b.credits);
        VERIFY(find(queued,d.id)!=queued.tracks.end()&&find(queued,d.id)->links().image.empty());
        db.playlist(L"Keep",{d.id});db.save({{L"marks"+std::to_wstring(e.id),L"6.2 "}});
        db.playlist(L"",{});
        db.save({{L"resumeTrack",std::to_wstring(c.id)}});
        VERIFY(db.resume().track.id==c.id&&!db.resume(0).track.id);
        auto after=db.read();
        VERIFY(find(after,a.id)==after.tracks.end());
        a.credits.clear();a.artist=L"Replaced";db.put({a});
        auto replaced=db.read();
        VERIFY(find(replaced,a.id)->credits.empty());
        db.remove(a.id);
        for(auto id:{b.id,c.id,d.id,e.id})VERIFY(find(after,id)!=after.tracks.end());
        db.playlist(L"Keep",{},true);
        after=db.read();VERIFY(find(after,d.id)==after.tracks.end());
        VERIFY(find(after,e.id)!=after.tracks.end());
        // A large playlist can be deleted, then one of its entries can
        // immediately be reclaimed before the UI finishes retiring rows.
        using enum Store::Cleanup;
        db.playlist(L"Temporary",{a.id,d.id},false,{a,d},Deferred);
        db.playlist(L"Temporary",{},true,{},Deferred);
        after=db.read();
        VERIFY(!after.lists.contains(L"Temporary")&&find(after,d.id)!=after.tracks.end());
        db.playlist(L"Reclaimed",{d.id,d.id},false,{},Deferred);
        // A targeted sweep ignores newly reclaimed, liked, played, marked
        // and still-borrowed rows. A full sweep after closing can release the latter.
        auto held=remote(L"test_490000");
        db.put({held});
        db.pruneMusic({a.id,b.id,c.id,d.id,e.id,a.id});
        after=db.read();
        VERIFY(find(after,a.id)==after.tracks.end()&&find(after,d.id)!=after.tracks.end());
        for(auto id:{b.id,c.id,e.id,held.id})VERIFY(find(after,id)!=after.tracks.end());
        VERIFY((after.lists.at(L"Reclaimed")==Ids{d.id,d.id}));
        db.playlist(L"Reclaimed",{},true,{},Deferred);
        db.pruneMusic();
        after=db.read();
        VERIFY(find(after,d.id)==after.tracks.end()&&find(after,e.id)!=after.tracks.end());
        VERIFY(find(after,held.id)==after.tracks.end());
    }
    {
        Store db;db.open(dir);
        sqlite3* handle=nullptr;
        VERIFY(sqlite3_open16((dir/L"library.db").c_str(),&handle)==SQLITE_OK);
        VERIFY(sqlite3_exec(handle,"UPDATE remix_versions SET params='NaN' WHERE track_id=12;"
            "CREATE TRIGGER denied BEFORE INSERT ON remix_defaults BEGIN SELECT RAISE(ABORT,'read only'); END;",
            nullptr,nullptr,nullptr)==SQLITE_OK);
        auto before=db.read();VERIFY(before.invalidMix&&before.versions.size()==1);
        bool rejected=false;
        try{db.change(VersionOp::Save,{0,99,L"Rollback",{},0,0,true});}catch(...){rejected=true;}
        VERIFY(rejected&&db.read().versions.size()==1);
        sqlite3_close(handle);
    }
    fs::remove_all(dir);
    MFShutdown();CoUninitialize();return 0;
}catch(const std::exception& e){puts(e.what());return 1;}
