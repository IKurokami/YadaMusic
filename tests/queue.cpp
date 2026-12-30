#include "models/playback_queue.h"
#include "models/library_order.h"
#include "models/music_references.h"
#include "models/bookmarks.h"
#include "models/ordering.h"
#include "models/grouping.h"
#include "models/folder_sources.h"
#include "models/station.h"
#include "models/room_queue.h"
#include "models/room_picker.h"
#include "ui/queue_slice.h"
#include "ui/beat_strip.h"
#include "models/playback_recovery.h"
#include <cstdio>

using namespace pm;
#define VERIFY(test) do{if(!(test)){printf("Failed line %d: %s\n",__LINE__,#test);return 1;}}while(false)

int main(){
    {
        PlaybackQueue queue;
        queue.queue={1,3,3,5};
        const auto start=queue.orderVersion;
        queue.select(1);
        VERIFY(queue.orderVersion==start);
        VERIFY(queue.move(0,3)&&queue.orderVersion!=start);
        const auto moved=queue.orderVersion;
        queue.erase(1);
        VERIFY(queue.orderVersion!=moved);
    }
    {
        MusicUpdates waiting,changes;
        Track a;a.id=1;a.plays=3;a.last=42;
        Track b=a;b.id=2;b.liked=true;
        changes.remember(a);changes.remember(b);
        Ids other(90003,7);
        VERIFY(waiting.select(changes.take(),other,0).empty()&&waiting.size()==2&&changes.empty());
        a.title=L"Updated";a.historyRevision=1;a.plays=1;
        changes.remember(a);
        other.push_back(a.id);other.push_back(a.id);
        auto selected=waiting.select(changes.take(),other,1);
        VERIFY(selected.size()==1&&selected[0].title==a.title&&selected[0].plays==1);
        selected=waiting.select({},{1,2,2},1);
        VERIFY(selected.size()==1&&selected[0].id==2&&!selected[0].plays&&!selected[0].last&&selected[0].liked);
        waiting.remember(a);waiting.erase(a.id);
        VERIFY(waiting.select({},{1,2},1).empty());
        // A new snapshot of a retired ID can arrive on an unrelated
        // reorder. The eventual write must use the latest duration.
        a.duration=72;changes.remember(a);
        VERIFY(waiting.select(changes.take(),{2},1).empty());
        a.duration=73;changes.remember(a);
        selected=waiting.select(changes.take(),{1},1);
        VERIFY(selected.size()==1&&selected[0].duration==73);
        waiting.restore(std::move(selected));
        selected=waiting.select({},{1,1},1);
        VERIFY(selected.size()==1&&selected[0].duration==73&&waiting.empty());
    }
    {
        MusicReferences plan;
        plan.records={3,4,5,7};
        plan.index({{1,2,3,3},{7,7}},{{1,4,7},{3}});
        using enum MusicReferences::Use;
        VERIFY((plan.uses==std::vector<MusicReferences::Use>{Stored,Borrowed,Unused,Stored}));
        plan.index({},{{5}});
        VERIFY((plan.uses==std::vector<MusicReferences::Use>{Unused,Unused,Borrowed,Unused}));
    }
    {
        LibraryOrder list;
        Track local;local.id=1;local.path=L"one.flac";
        Track a;a.id=2;a.path=L"ytm:test_000002";a.plays=1;
        Track b=a;b.id=3;b.liked=true;
        Track c=a;c.id=4;c.plays=0;
        list.append(a);list.append(local);list.append(b);list.append(c);
        VERIFY((list.ids()==Ids{2,1,3}));
        VERIFY(list.firstFile(0)==1&&!list.firstFile(1));
        b.liked=false;VERIFY(!list.updateMusic(b));
        a.liked=true;VERIFY(!list.updateMusic(a));
        c.liked=true;VERIFY(list.updateMusic(c));
        list.clearHistory();
        VERIFY((list.ids()==Ids{2,1,4}));
        c.liked=false;VERIFY(list.updateMusic(c));
        list.remove(2);list.remove(99);
        VERIFY(list.updateMusic(b));
        list.clearHistory();list.clearHistory();
        VERIFY((list.ids()==Ids{1}));
        Track other;other.id=5;other.path=L"https://example.invalid/stream";list.append(other);
        list.append(b);other.id=6;other.path=L"two.flac";list.append(other);
        VERIFY(list.firstFile(1)==6);
        auto retained=list;
        retained.removeIf([](Id id){return id==1||id==5;});
        VERIFY(retained.firstFile(0)==6);
        retained.clearHistory();
        VERIFY((retained.ids()==Ids{6}));
        list.clearHistory();list.remove(1);
        VERIFY(list.firstFile(0)==6&&!list.firstFile(6));
        list.clear();VERIFY(!list.firstFile(0));
    }
    {
        Track t;t.last=1700000000;t.plays=5;t.liked=true;
        t.syncHistory(0);
        VERIFY(t.plays==5&&t.last==1700000000);
        t.syncHistory(1);
        VERIFY(!t.plays&&!t.last&&t.liked);
        ++t.plays;t.last=1700000001;t.syncHistory(1);
        VERIFY(t.plays==1&&t.last==1700000001);
        t.syncHistory(2);
        VERIFY(!t.plays&&!t.last&&t.liked);
    }
    {
        int probes=0;
        auto available=[&](Id id){++probes;return id!=9;};
        Ids order{9,1,2,9,2,1,3};
        VERIFY(filterPlayable(order,5,available)==3&&probes==7);
        VERIFY((order==Ids{1,2,2,1,3}));
        order={1,9,2,9};
        VERIFY(filterPlayable(order,1,available)==1);
        VERIFY((order==Ids{1,2}));
        order={9,9,7,8,7};
        VERIFY(!filterPlayable(order,0,available));
        VERIFY((order==Ids{7,8,7}));
        order={1,9,9,2,3,1};
        VERIFY(filterPlayable(order,2,available)==1);
        VERIFY((order==Ids{1,2,3,1}));
        order={3,2,9};
        VERIFY(filterPlayable(order,2,available)==1);
        order={9,9};
        VERIFY(!filterPlayable(order,0,available)&&order.empty());
    }
    {
        int probes=0;
        auto available=[&](Id id){++probes;return id!=9;};
        Ids full(30000,1);full[1]=2;
        auto visible=full;
        VERIFY(movePlaylistEntry(full,visible,0,1,available)&&!probes&&full[0]==2&&full[1]==1);
        VERIFY(!movePlaylistEntry(full,visible,0,1,available));
        Ids partial{9,1,9,2,1,3,9,4};
        visible={1,2,1,3,4};
        VERIFY(movePlaylistEntry(partial,visible,2,1,available)&&probes==5);
        VERIFY((partial==Ids{9,1,9,1,2,3,9,4}));
        visible={1,1,2,3,4};
        VERIFY(movePlaylistEntry(partial,visible,1,4,available));
        VERIFY((partial==Ids{9,1,9,2,3,9,4,1}));
        VERIFY(!movePlaylistEntry(partial,visible,0,visible.size(),available));
    }
    {
        Bookmarks marks;
        Bookmarks::BySong saved;
        for(Id i=1;i<=30000;++i)saved[i]={1.5};
        marks.load(std::move(saved));
        marks.add(2,1.5);marks.add(2,.25);marks.add(2,8.);
        auto& rows=marks.rows();
        VERIFY(rows.size()==30003&&rows[0].id==1&&rows[5].id==3);
        VERIFY(rows[1].time==.25&&rows[2].time==1.5&&rows[3].time==1.5&&rows[4].time==8.);
        VERIFY(marks.remove(2,1)&&rows[3].slot==2&&rows[3].time==8.);
        VERIFY(!marks.remove(2,3)&&!marks.remove(99999,0));
        marks.available(2,false);
        VERIFY(rows.size()==29999&&rows[1].id==3&&marks.times(2).size()==3);
        marks.available(2,true);
        VERIFY(rows.size()==30002&&rows[1].id==2&&rows[3].time==8.);
        VERIFY(marks.remove(1,0)&&marks.times(1).empty()&&rows.front().id==2);
        std::map<Id,int> temporary{{2,1},{30000,2}};
        marks.forgetTemporary(temporary);
        VERIFY(rows.size()==29997&&rows.front().id==3&&rows.back().id==29999);
        VERIFY(marks.times(2).empty()&&marks.times(30000).empty());
        marks.load({{2,{11.}}});
        marks.forgetTemporary(temporary);
        VERIFY(rows.empty());
    }
    {
        Track t{42,L"local",L"Đường về nhà",L"An Bình",L"Hà Nội"};
        t.prepare();
        for(auto query:{L"",L"ĐƯỜNG",L"binh",L"ha noi",L"ve nha an binh",L"nha a",L"nha binh",L"ve ha noi"}){
            auto key=searchKey(query);
            VERIFY(roomMatch(t,key)==(t.folded.contains(key)||searchKey(t.title+L" "+t.artist).contains(key)));
        }
        t.path=L"https://example.org/stream";
        VERIFY(!roomMatch(t,{}));
        RoomRecents recent;
        for(int i=0;i<2000;++i){
            Track item;item.id=i+1;item.last=(i*317)%2000;
            item.path=L"ytm:abc012345_6";item.plays=1;
            recent.add(item);
        }
        t.last=9999;t.liked=true;recent.add(t);
        t.path=L"ytm:abc012345_7";t.liked=false;recent.add(t);
        auto top=recent.finish();
        VERIFY(top.size()==20);
        for(size_t i=0;i<top.size();++i)VERIFY((top[i]-1)*317%2000==1999-i);
    }
    RoomQueue room;
    VERIFY(room.sync({8,9},L"Host"));
    VERIFY(room.edit({8,9,9},-1,2,L"Minh"));
    unsigned added=room.rows[2].key;
    VERIFY(room.edit({8,9,9},2,1,L"Mai"));
    VERIFY(room.find(added)==1&&room.rows[1].addedBy==L"Minh"&&room.rows[1].editedBy==L"Mai");
    VERIFY(!room.sync({8,9,9},L"Host"));
    VERIFY(room.sync({9,8,9,12},L"Host")&&room.find(added)==0);
    VERIFY(room.edit({8,9,12},0,-1,L"Minh")&&!room.find(added));
    VERIFY(room.rows[1].addedBy==L"Host");
    VERIFY(!room.edit({8,9,12},-1,1,L"Minh"));
    auto prior=room.rows[1].key;
    room.insert(1,{9,8,9},L"An");
    VERIFY(!room.sync({8,9,8,9,9,12},L"Host")&&room.find(prior)==4);
    VERIFY(room.rows[1].addedBy==L"An"&&room.rows[3].addedBy==L"An"&&room.rows[1].key!=room.rows[3].key);
    {
        RoomQueue large;
        Ids ids(30001);
        for(size_t i=0;i<ids.size();++i)ids[i]=i+1;
        ids[3]=ids[1];
        auto started=now();
        VERIFY(large.sync(ids,Str(L"Host with a long name")));
        auto built=now();
        auto current=large.rows[3].key;
        auto first=large.rows[4].key;
        for(unsigned i=0;i<2000;++i){
            std::swap(ids[4],ids[5]);
            VERIFY(large.edit(ids,4,5,L"Listener"));
        }
        printf("30k room ledger %.3f ms, 2000 adjacent moves %.3f ms\n",(built-started)*1000,(now()-built)*1000);
        VERIFY(large.rows[4].key==first&&large.rows[4].editedBy==L"Listener");
        for(unsigned i=0;i<150;++i){
            ids.push_back(30002+i);
            VERIFY(large.edit(ids,-1,int(ids.size()-1),std::to_wstring(i)));
        }
        std::reverse(ids.begin()+4,ids.end());
        VERIFY(large.sync(ids,L"Host"));
        RoomQueue moved=std::move(large);
        VERIFY(moved.find(current)==3&&moved.find(first)==ids.size()-1);
        VERIFY(moved.rows[4].addedBy==L"149"&&moved.rows[3].addedBy==L"Host with a long name");
        VERIFY(moved.rows.back().editedBy==L"Listener"&&!moved.find(0));
        ids.resize(5);VERIFY(moved.sync(ids,L"Host")&&!moved.find(first));
    }
    std::mt19937 rng(54321);
    std::vector<Track> tracks(2501);
    for(size_t i=1;i<tracks.size();++i){
        tracks[i].id=i;
        tracks[i].artist=std::to_wstring((i-1)/6);
        tracks[i].album=std::to_wstring(i%3);
    }
    {
        // Folder removal drops all matching occurrences while retaining the
        // selected occurrence and the boundary before automatic tracks.
        PlaybackQueue batch;
        batch.queue={9,1,9,2,3,2,4,5};
        batch.original={4,1,2,2,3,5,9,9};
        batch.shuffled=true;batch.cursor=2;batch.manualEnd=6;
        batch.eraseTracks([](Id id){return id==1||id==2;});
        VERIFY((batch.queue==Ids{9,9,3,4,5}));
        VERIFY((batch.original==Ids{4,3,5,9,9}));
        VERIFY(batch.cursor==1&&batch.manualEnd==3);
        batch.eraseTracks([](Id){return true;});
        VERIFY(batch.queue.empty()&&batch.original.empty()&&!batch.cursor&&!batch.manualEnd);
    }
    PlaybackQueue order;
    {
        // Grouping on a worker must use only the captured columns, preserve
        // library order for ties and keep duets in each artist's collection.
        using K=GroupRows::Kind;
        Str parent;
        for(View path:{L"C:\\test\\a.wav",L"C:\\a.wav",L"C:/Music/track.flac",L"test.wav",
                       L"\\\\server\\share\\track.mp3",L"C:\\\\a.wav",L"test\\track.mp3"})
            VERIFY(parentFolder(path,parent)==fs::path(path).parent_path().native());
        GroupRows many(K::Folders,50000);
        Track song;song.path=L"C:\\test\\track.flac";
        for(int i=1;i<=50000;++i){song.id=i;many.add(song);}
        auto all=many.finish(false);
        VERIFY(all.groups.size()==1&&all.groups[0].ids.size()==50000&&
               all.groups[0].ids.front()==1&&all.groups[0].ids.back()==50000);
        Track first,second,third;
        first.id=11;first.artist=L"Artist";first.title=L"Song";first.album=L"Set";
        first.path=L"C:\\test\\a.wav";first.credits={{L"A"},{L"B"},{L"A"}};
        second=first;second.id=12;second.title=L"song";second.path=L"https://example.org/stream";
        third.id=13;third.title=L"Other";third.artist=L"C";third.plays=9;third.path=L"ytm:abc012345_6";
        auto group=[&](K kind,bool preview=false){
            GroupRows rows(kind,3);
            for(auto track:{first,second,third})rows.add(track);
            if(kind==K::Tuner)rows.add(first);
            return rows.finish(preview);
        };
        auto artists=group(K::Artists).groups;
        VERIFY(artists.size()==3&&artists[0].title==L"A"&&artists[1].title==L"B");
        VERIFY(artists[0].ids==Ids({11,12})&&artists[1].ids==artists[0].ids);
        auto tuner=group(K::Tuner);
        VERIFY(tuner.items==Ids({11,12,13})&&tuner.groups[0].title==L"C"&&tuner.groups[1].ids==Ids({11,12}));
        VERIFY(findArtist(tuner.groups,tuner.byName,L"A")==&tuner.groups[1]);
        VERIFY(findArtist(tuner.groups,tuner.byName,L"C")==&tuner.groups[0]);
        VERIFY(!findArtist(tuner.groups,tuner.byName,L"missing"));
        std::mt19937 stationRng(82);
        Ids pool;
        for(Id id=1;id<=200;++id)pool.push_back(id);
        for(int trial=0;trial<50;++trial){
            for(int mode=0;mode<3;++mode){
                auto station=makeStation({{1,2},{1,3}},pool,mode,stationRng);
                VERIFY(station.size()==(mode==0?3:mode==1?6:20));
                VERIFY(station.front()<=3);
                VERIFY(std::unordered_set<Id>(station.begin(),station.end()).size()==station.size());
                for(Id id:{1,2,3})VERIFY(std::ranges::count(station,id)==1);
                if(mode)VERIFY(station[1]>3);
                if(mode==2)VERIFY(station[2]>3);
            }
        }
        VERIFY(makeStation({},pool,2,stationRng).empty());
        VERIFY(makeStation({pool},pool,2,stationRng).size()==60);
        VERIFY(makeStation({{2}},Ids{2},2,stationRng)==Ids{2});
        auto albums=group(K::Albums,true).groups;
        VERIFY(albums.size()==2&&albums.front().title==L"Unknown"&&albums.back().title==L"Set");
        auto folders=group(K::Folders).groups;
        VERIFY(folders.size()==2&&folders[0].title==L"C:\\test"&&folders[1].title==L"Streams"&&folders[1].ids==Ids({12,13}));
        folders.push_back({L"C:\\Test\\Album",{14}});
        folders.push_back({L"C:\\Test2",{15}});
        includeFolderSources(folders,L"C:\\Test\\\nC:\\Empty\\\nC:\\test\\\nC:\\Test\\Album\\\n");
        VERIFY(folders.size()==5&&folders[0].title==L"C:\\Test"&&folders[0].ids==Ids({11,14}));
        VERIFY(folders[1].title==L"C:\\Empty"&&folders[1].ids.empty());
        VERIFY(folders[2].ids==Ids({14})&&folders[3].title==L"Streams"&&folders[4].ids==Ids({15}));
        VERIFY(group(K::Duplicates).items==Ids({11,12}));
        auto duplicates=group(K::Duplicates,true).groups;
        VERIFY(duplicates.size()==1&&duplicates[0].title==L"Song"&&duplicates[0].ids==Ids({11,12}));
    }
    {
        Ids input{9,1,8,1,7,2,30,125,77,12,12};
        for(size_t i=0;i<3000;++i)input.push_back(1+rng()%2500);
        for(size_t i=1;i<tracks.size();++i){
            auto& t=tracks[i];
            t.title=i%4==1?L"Bài hát":i%4==2?L"bÀI HÁT":i%4==3?L"":L"A";
            t.plays=unsigned(i%8);t.last=int64_t(i%23);t.duration=double(i%37)*.75;
        }
        for(int by=0;by<=5;++by)for(bool reverse:{false,true}){
            OrderRows snapshot(by,reverse,input.size());
            for(auto id:input)snapshot.add(tracks[id]);
            auto expected=input;
            std::stable_sort(expected.begin(),expected.end(),[&](Id a,Id b){
                auto& x=tracks[reverse?b:a];auto& y=tracks[reverse?a:b];
                if(by==3)return x.duration<y.duration;
                if(by==4)return x.plays>y.plays;
                if(by==5)return x.last>y.last;
                auto& left=by==1?x.artist:by==2?x.album:x.title;
                auto& right=by==1?y.artist:by==2?y.album:y.title;
                return CompareStringOrdinal(left.data(),int(left.size()),right.data(),int(right.size()),TRUE)==CSTR_LESS_THAN;
            });
            VERIFY(snapshot.sorted()==expected);
        }
        TrackLookup find=[&](Id id){return &tracks.at(id);};
        OrderRows snapshot(OrderRows::shuffle,false,input.size());
        for(auto id:input)snapshot.add(tracks[id]);
        for(auto first:{0u,1u,32u,1500u}){
            auto expected=input,actual=input;
            std::mt19937 a(743),b(a);
            shuffleSongs(expected,first,a,find,9);
            snapshot.randomize(actual,first,9,b);
            VERIFY(actual==expected);
        }
    }
    // Every drop must have the same effect as moving the visible row,
    // including a pinned song and a room that wraps under repeat-all.
    for(size_t n=0;n<=9;++n)for(size_t cursor=0;cursor<=n;++cursor){
        for(bool inRoom:{false,true})for(int repeat:{0,1,2}){
            QueueSlice slice{n,cursor,inRoom,repeat};
            VERIFY(slice.displayed()==slice.count()+(cursor<n&&inRoom&&repeat!=0));
            if(slice.displayed()>slice.count())VERIFY(slice.index(slice.count())==cursor);
            if(cursor==n||(inRoom&&repeat==2)){VERIFY(!slice.count());continue;}
            Ids entries,shown;
            for(size_t i=0;i<n;++i)entries.push_back(i+1);
            for(size_t i=0;i<slice.count();++i){
                VERIFY(slice.index(i)<n&&slice.index(i)!=cursor);
                shown.push_back(entries[slice.index(i)]);
            }
            for(size_t from=0;from<shown.size();++from)for(size_t to=0;to<shown.size();++to){
                order.reset(entries,cursor,false,rng);
                auto expected=shown;
                VERIFY(order.move(slice.index(from),slice.target(from,to))==moveEntry(expected,from,to));
                VERIFY(order.queue[order.cursor]==entries[cursor]);
                QueueSlice after{n,order.cursor,inRoom,repeat};
                VERIFY(after.count()==expected.size());
                for(size_t i=0;i<after.count();++i)VERIFY(order.queue[after.index(i)]==expected[i]);
            }
        }
    }
    order.reset({4,5,4,2,3},2,false,rng);
    VERIFY(order.move(0,4)&&order.queue==Ids({5,4,2,3,4})&&order.cursor==1);
    VERIFY(order.move(4,1)&&order.queue==Ids({5,4,4,2,3})&&order.cursor==2);
    VERIFY(order.move(2,0)&&order.queue==Ids({4,5,4,2,3})&&order.cursor==0);
    VERIFY(!order.move(3,3)&&!order.move(5,1)&&!order.move(1,9));
    // A command from a queue row moves that occurrence, including a
    // duplicate on either side of the currently playing occurrence.
    for(size_t cursor=0;cursor<5;++cursor)for(size_t from=0;from<5;++from){
        Ids entries={1,2,3,2,4};
        order.reset(entries,cursor,false,rng);
        VERIFY(!order.nextPosition(entries.size()));
        auto target=order.nextPosition(from);
        if(from==cursor){VERIFY(!target);continue;}
        VERIFY(target&&*target<entries.size());
        VERIFY(order.move(from,*target)==(from!=*target));
        VERIFY(order.cursor==cursor-(from<cursor));
        VERIFY(order.queue[order.cursor]==entries[cursor]);
        VERIFY(order.next()==target&&order.queue[*target]==entries[from]);
        auto sorted=order.queue;
        std::sort(sorted.begin(),sorted.end());
        VERIFY(sorted==Ids({1,2,2,3,4}));
    }
    for(size_t from=0;from<5;++from)for(size_t to=0;to<5;++to){
        Ids sample={1,2,3,4,5};
        moveEntry(sample,from,to);
        for(size_t i=0;i<5;++i)VERIFY(sample[movedIndex(i,from,to)]==i+1);
    }
    order.lookup=[&](Id id){return id<tracks.size()?&tracks[id]:nullptr;};
    Ids ids;
    for(Id i=1;i<=24;++i)ids.push_back(i);
    for(int round=0;round<150;++round){
        order.reset(ids,1,false,rng);
        order.toggle(rng);
        VERIFY(order.shuffled&&order.queue[0]==1&&order.queue[1]==2&&order.cursor==1);
        std::unordered_map<Str,Str> albums;
        for(size_t i=2;i<order.queue.size();++i){
            auto& t=tracks[order.queue[i]];
            VERIFY(t.artist!=tracks[order.queue[i-1]].artist);
            VERIFY(t.album!=albums[t.artist]);
            albums[t.artist]=t.album;
        }
        auto sorted=order.queue;std::sort(sorted.begin(),sorted.end());
        VERIFY(sorted==ids);
        order.toggle(rng);VERIFY(!order.shuffled&&order.queue==ids&&order.cursor==1);
    }
    order.reset({},0,false,rng);
    order.reset({1,2,3,4,5,6,7,8},0,true,rng);
    int run=0;
    for(Id id:order.queue){run=id<=6?run+1:0;VERIFY(run<=2);}
    order.reset({2,2,3,4,5,6,7,8,9,10,11,12},1,false,rng);
    VERIFY(order.appendRadio({1,2,13,14,13,12,15,1},rng,2500,1)==3);
    VERIFY(order.queue.size()==15&&order.queue[12]==13&&order.queue[14]==15);
    order.toggle(rng);
    order.insert(18,true);order.insert(19,false);
    VERIFY(order.shuffled&&order.next()==2&&order.queue[2]==18&&order.queue[3]==19);
    VERIFY(!order.erase(3)&&order.shuffled&&order.pending()==1);
    order.toggle(rng);
    VERIFY(order.cursor==1&&order.queue[2]==18&&order.queue[3]==3&&order.queue.back()==15);
    order.toggle(rng);
    auto current=order.queue[order.cursor];
    VERIFY(order.move(order.cursor,order.cursor+1)&&order.queue[order.cursor]==current);
    order.toggle(rng);VERIFY(order.queue[order.cursor]==current);
    order.reset({2,2,3,4,5},2,false,rng);
    VERIFY(order.tuneRadio({0,1,2,3},rng,1)==0);
    VERIFY(order.queue==Ids({2,2,3,4,5}));
    VERIFY(order.tuneRadio({1,2,6,7,6},rng,1)==2);
    VERIFY(order.cursor==2&&order.queue==Ids({2,2,3,6,7}));
    order.toggle(rng);
    VERIFY(order.tuneRadio({2,8,7,6},rng,1)==3&&order.shuffled);
    order.toggle(rng);
    VERIFY(order.queue==Ids({2,2,3,8,7,6})&&order.cursor==2);
    {
        Ids batch={6,4,6,2};
        order.reset({},0,false,rng);
        VERIFY(order.insertRange(batch,true)==0&&order.queue==batch&&order.cursor==0);
        order.reset({2,2,3,4,5},1,false,rng);
        order.toggle(rng);
        VERIFY(order.insertRange(batch,true)==2&&order.insertRange(batch,false)==6);
        VERIFY(order.shuffled&&order.cursor==1&&order.next()==2);
        VERIFY(std::equal(batch.begin(),batch.end(),order.queue.begin()+2));
        VERIFY(std::equal(batch.begin(),batch.end(),order.queue.begin()+6));
        order.toggle(rng);
        VERIFY(order.cursor==1&&order.queue==Ids({2,2,6,4,6,2,6,4,6,2,3,4,5})&&order.pending()==8);
    }
    {
        order.reset({1,2,3,4,5},1,false,rng);
        order.insert(8,false);order.insert(9,false);
        auto seed=order.pickSeed(7);
        order.select(seed);
        VERIFY(seed==2&&order.queue==Ids({1,2,7,8,9})&&order.pending()==2);
        VERIFY(order.tuneRadio({1,2,7,8,10,11},rng,7)==2);
        VERIFY(order.queue==Ids({1,2,7,8,9,10,11})&&order.sourceStart()==5);
        order.select(3);
        VERIFY(order.tuneRadio({7,8,9,12,13},rng,8)==2);
        VERIFY(order.queue==Ids({1,2,7,8,9,12,13})&&order.cursor==3&&order.pending()==1);
        order.reset({1,2,3,4,5},1,false,rng);
        VERIFY(order.pending()==0&&order.sourceStart()==2);
        VERIFY(order.insert(7,false)==2&&order.insert(8,false)==3&&order.insert(9,true)==2);
        VERIFY(order.queue==Ids({1,2,9,7,8,3,4,5})&&order.pending()==3);
        order.toggle(rng);
        VERIFY(order.advance(9)&&order.pending()==2&&order.queue[3]==7&&order.queue[4]==8);
        order.toggle(rng);
        VERIFY(order.advance(7)&&order.advance(8)&&!order.pending()&&order.advance(3));
        VERIFY(order.insert(6,false)==6&&order.advance(6)&&order.advance(4));
        VERIFY(order.insert(7,false)==8&&order.tuneRadio({7,8,10,11},rng,0)==2);
        VERIFY(order.pending()==1&&order.advance(7)&&order.advance(10)&&order.advance(11));
        order.reset({1,2,3,4},0,false,rng);
        order.insert(5,false);
        VERIFY(order.move(4,1)&&order.pending()==2);
        VERIFY(order.move(2,4)&&order.pending()==1);
        VERIFY(order.insert(6,false,true)==5&&order.pending()==1);
        VERIFY(order.erase(0)&&!order.pending()&&order.queue[order.cursor]==4);
        order.reset({2,1,3,4,5,6},1,false,rng);
        order.insert(2,false);order.insert(8,false);
        order.toggle(rng);
        auto moved=order.queue.back();
        VERIFY(order.move(order.queue.size()-1,2)&&order.pending()==3);
        order.toggle(rng);
        VERIFY(order.queue[2]==moved&&order.queue[3]==2&&order.queue[4]==8);
        order.eraseTrack(2);
        VERIFY(order.cursor==0&&order.pending()==2&&order.advance(moved)&&order.advance(8));
        for(float stride:{62.f,68.f}){
            QueueSections sections{3};
            for(int i=0;i<10;++i)VERIFY(int(sections.contentY(sections.top(i,stride)+30,stride)/stride)==i);
        }
        BeatLane a{10,1,120,0},b{7.5,1.25,96,.025};
        VERIFY(a.period()==b.period()&&a.at(.5)==10.5&&b.at(.5)==8.125);
        VERIFY(std::abs(b.nearest()-.02)<1.e-8&&std::abs(b.lag(a)-.02)<1.e-8);
        b.time=b.at(b.lag(a));
        VERIFY(std::abs(b.lag(a))<1.e-8);
    }
    Ids large;
    for(Id i=1;i<=2500;++i)large.push_back(i);
    auto start=now();
    order.reset(large,0,true,rng);
    printf("Shuffled 2500 songs in %.2f ms\n",1000*(now()-start));
    for(size_t i=1;i<order.queue.size();++i)
        VERIFY(tracks[order.queue[i]].artist!=tracks[order.queue[i-1]].artist);
    VERIFY(!order.appendRadio({1,2501},rng));
    order.toggle(rng);VERIFY(order.queue==large);
    using Fault=PlaybackRecovery::Fault;
    using Step=PlaybackRecovery::Step;
    PlaybackRecovery retry;
    order.reset({3,3,5,6,7},0,false,rng);
    retry.plan(41,3,14.25,Fault::Temporary,10.);
    VERIFY(retry.step==Step::Retry&&retry.valid(41,true)&&!retry.valid(41,false)&&!retry.valid(42,true));
    VERIFY(retry.due>10.&&retry.due<11.);
    retry.plan(42,3,14.25,Fault::Temporary,12.);
    VERIFY(retry.step==Step::Retry&&retry.due>13.);
    retry.plan(43,3,14.26,Fault::Temporary,16.);
    VERIFY(retry.step==Step::Advance&&retry.next(order)==2);
    VERIFY(order.move(3,2)&&order.queue[*retry.next(order)]==6);
    order.cursor=2;
    retry.plan(44,6,0,Fault::Unavailable,17.);
    VERIFY(retry.next(order)==3&&order.queue[*retry.next(order)]==5);
    order.repeat=2;VERIFY(retry.next(order)==3);
    order.cursor=4;order.repeat=1;
    retry.plan(45,7,0,Fault::Unavailable,18.);
    VERIFY(retry.next(order)==3);
    order.cursor=3;
    retry.plan(46,5,0,Fault::Unavailable,19.);
    VERIFY(!retry.next(order));
    order.repeat=0;
    VERIFY(!retry.next(order));
    VERIFY(order.appendRadio({8,9},rng)==2&&retry.next(order)==5);
    order.cursor=5;
    retry.plan(47,8,.1,Fault::Temporary,20.);
    VERIFY(retry.step==Step::Retry&&retry.attempts==1&&retry.skipped.size()==4);
    retry.plan(48,8,10.,Fault::Temporary,30.);
    VERIFY(retry.skipped.empty()&&retry.attempts==1);
    retry={};
    retry.plan(1,3,28.,Fault::Temporary,1.);
    retry.plan(2,3,28.,Fault::Temporary,2.);
    retry.plan(3,3,38.,Fault::Temporary,12.);
    VERIFY(retry.step==Step::Retry&&retry.attempts==1);
    retry={};
    retry.plan(4,3,38.,Fault::Throttled,31.,161.);
    VERIFY(retry.step==Step::Retry&&retry.due>=161.);
    retry.plan(5,3,38.,Fault::Throttled,162.);
    VERIFY(retry.due>=222.);
    retry.plan(6,3,38.,Fault::Throttled,223.);
    VERIFY(retry.step==Step::Idle&&retry.skipped.empty());
    retry={};
    for(unsigned i=0;i<7;++i){
        retry.plan(i,2,0,Fault::Output,1.);
        VERIFY(retry.step!=Step::Advance);
    }
    VERIFY(retry.step==Step::Idle&&retry.skipped.empty());
    retry={};
    for(unsigned i=1;i<=6;++i)retry.plan(i,i,0,Fault::Unavailable,1.);
    VERIFY(retry.step==Step::Idle&&retry.skipped.size()==5);
    puts("Playback recovery, retry limits, stale loads, queue edits, late radio and repeat passed");
    puts("Artist spacing, album spacing, radio deduplication and queue restoration passed");
}
