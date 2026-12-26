#pragma once
#include <cstddef>

namespace pm::residency {
inline constexpr std::size_t missingCovers=4096, paletteKeys=2048;

// These are hints, never library records. The UI admits at most 32 pending
// requests. Retire a batch after presentation without a second key index
// or a full-map sweep on each insertion. Protected keys take precedence.
template<class Entries,class Keep>
void pruneHints(Entries& hints,std::size_t limit,Keep keep){
    if(hints.size()<=limit)return;
    std::size_t removed=0,visited=0;
    for(auto i=hints.begin();i!=hints.end()&&removed<64&&visited<512;){
        ++visited;
        if(keep(*i))++i;
        else{i=hints.erase(i);++removed;}
    }
}
}
