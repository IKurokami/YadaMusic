#pragma once
#include "models/track.h"
#include <random>

namespace pm {
using TrackLookup=std::function<const Track*(Id)>;
void shuffleSongs(Ids&,size_t first,std::mt19937&,const TrackLookup&,Id before=0);
}
