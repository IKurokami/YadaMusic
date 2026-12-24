#pragma once
#include "models/track.h"
#include <random>

namespace pm {
using TrackLookup=std::function<const Track*(Id)>;
struct ShuffleNames {
    View artist,album;
    bool music{};
};
using ShuffleLookup=std::function<ShuffleNames(Id)>;
void shuffleByName(Ids&,size_t first,std::mt19937&,const ShuffleLookup&,Id before=0);
void shuffleSongs(Ids&,size_t first,std::mt19937&,const TrackLookup&,Id before=0);
}
