#include "models/playback_queue.h"
#include <cstdio>

using namespace pm;
#define VERIFY(test) do{if(!(test)){printf("Failed line %d: %s\n",__LINE__,#test);return 1;}}while(false)

int main(){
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
    puts("Artist spacing, album spacing, radio deduplication and queue restoration passed");
}
