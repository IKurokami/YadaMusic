#pragma once
#include "library.h"
#include "canvas.h"
#include <stop_token>
namespace pm {
// Quantised by physical pixels to avoid a new request on every motion frame.
int artworkSize(float longestEdgePx,bool player);
Str artworkVariant(View url,int size);
Pixels fetchArtwork(View url,int size,std::stop_token,const std::function<std::string(View)>& read);
Pixels artwork(const Track& track,int size);
Pixels artworkFile(const fs::path& path,int size);
Pixels decodeArtwork(std::string_view encoded,int size);
uint32_t dominant(std::span<const uint32_t> data);
}
