#include "canvas.h"
#include "artwork_metadata.h"
#include <unordered_set>
#include <stdexcept>
using namespace pm;
static void require(bool condition){if(!condition)throw std::runtime_error("memory policy invariant");}
int main(){
    using namespace residency;
    Lifetime life;
    require(life.state==State::Uninitialized);
    life.start();life.touch(10);life.idle();
    require(!life.expire(2000,3000));
    life.touch(2900);life.idle();
    require(!life.expire(3010,3000)&&life.expire(5900,3000));
    life.release();require(life.state==State::Released);
    life.start();life.touch(8000);require(!life.expire(14000,1));

    std::unordered_set<size_t> misses;
    std::unordered_map<size_t,unsigned> palettes;
    for(size_t i=0;i<100000;i++){
        misses.insert(i);
        palettes[i]=unsigned(i);
        pruneHints(misses,missingCovers,[](auto id){return id==1;});
        pruneHints(palettes,paletteKeys,[](auto& entry){return entry.first==2;});
    }
    require(misses.size()<=missingCovers&&misses.contains(1));
    require(palettes.size()<=paletteKeys&&palettes.at(2)==2);

    Artwork jobs;
    auto big=jobs.admit(1,2048,1,false);
    require(big&&jobs.bytes()==16*MiB&&!jobs.admit(1,128,1,true));
    require(!jobs.admit(2,128,1,false));
    auto player=jobs.admit(3,2048,1,true);
    require(player&&jobs.bytes()==32*MiB&&!jobs.admit(4,128,1,true));
    jobs.seen(1,3);jobs.retire(6,3);
    require(!big->obsolete&&!player->obsolete);
    jobs.retire(7,3);
    require(big->obsolete&&!player->obsolete&&jobs.bytes()==32*MiB);
    jobs.finish(1);jobs.finish(3);require(jobs.bytes()==0);
    for(int i=1;i<=32;i++)require(bool(jobs.admit(i,128,10,false)));
    require(!jobs.admit(33,128,10,false));
    jobs.retire(10,0,true);
    for(int i=1;i<=32;i++)jobs.finish(i);
    require(jobs.bytes()==0);
    Cache<int> cache(3,100);
    cache.add(1,1,30);cache.add(2,2,30);cache.add(3,3,30);cache.find(1);
    cache.add(4,4,40);
    require(!cache.find(2)&&cache.cost()==100);
    cache.trim(1,30,[](size_t id,int){return id==3;});
    require(cache.size()==1&&cache.cost()==30&&cache.find(3));
    cache.add(3,3,17);require(cache.cost()==17);
    cache.clear();require(!cache.size()&&!cache.cost());
    // Reuse free slots with collisions, selective eviction and pinned rows.
    auto& pinned=cache.add(0,1,10);
    for(size_t i=1;i<10000;++i){
        const auto id=(i<<32)|i;
        cache.add(id,int(i),25);
        require(cache.find(0)==&pinned&&*cache.find(id)==int(i));
        cache.keepRecent(1,[](size_t key){return key!=0;});
        require(cache.cost()==35&&cache.size()==2);
    }
    cache.add(8,9,105);
    require(!cache.find(0)&&cache.cost()==105&&cache.size()==1);
    cache.add(8,10,5);
    cache.trim(0,0,[](size_t,int){return false;});
    require(!cache.size()&&!cache.find(8)&&!cache.cost());
}
