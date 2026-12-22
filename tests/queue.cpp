#include "models/playback_queue.h"
#include "models/room_queue.h"
#include "models/playback_recovery.h"
#include <cstdio>

using namespace pm;
#define VERIFY(test) do{if(!(test)){printf("Failed line %d: %s\n",__LINE__,#test);return 1;}}while(false)

int main(){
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
    std::mt19937 rng(54321);
    std::vector<Track> tracks(2501);
    for(size_t i=1;i<tracks.size();++i){
        tracks[i].id=i;
        tracks[i].artist=std::to_wstring((i-1)/6);
        tracks[i].album=std::to_wstring(i%3);
    }
    PlaybackQueue order;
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
    VERIFY(order.shuffled&&order.next()==2&&order.queue[2]==18&&order.queue.back()==19);
    VERIFY(!order.erase(16)&&order.shuffled);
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
