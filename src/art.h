#pragma once
#include "library.h"
#include "canvas.h"
#include <stop_token>
namespace pm {
// Quantised by physical pixels to avoid a new request on every motion frame.
int artworkSize(float longestEdgePx,bool player);
Str artworkVariant(View url,int size);
Pixels fetchArtwork(View url,int size,std::stop_token,const std::function<std::string(View)>& read);
Pixels fetchSharedArtwork(View url,int size,std::stop_token,const std::function<std::shared_ptr<const std::string>(View)>& read);
Pixels profileArtwork(View url,int size,std::stop_token);
Pixels artwork(const Track& track,int size);
Pixels artworkFile(const fs::path& file,int size);
Pixels decodeArtwork(std::string_view encoded,int size);
std::string roomJpeg(const Pixels&,bool full);
uint32_t dominant(std::span<const uint32_t> data);
}
