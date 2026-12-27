// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"
#include <stop_token>
#include <d2d1_1.h>

namespace pm::sb {
struct Entry {
    Str title,artist,creator,path;
    uint64_t track{};
    int set{},offset{};
};
struct Cue {float start,end,a,b;int ease;};
enum Channel {X,Y,Alpha,Scale,VX,VY,Rotation,Red,Green,Blue,Add,FlipH,FlipV,Channels};
struct Sprite {
    Str path;
    float x=320,y=240,start=1e12f,end=-1e12f,delay=0;
    int layer=0,origin=1,frames=1;
    bool once=false,cover=false;
    std::array<std::vector<Cue>,Channels> keys;
    float value(Channel,float time,float fallback)const;
    int frame(float time)const;
};
struct Image {
    unsigned width{},height{};
    std::vector<uint32_t> pixels;
    ComPtr<ID2D1Bitmap1> bitmap;
};
struct Scene {
    Entry info;
    bool wideScreen=true;
    unsigned missing{},skipped{};
    std::vector<Sprite> sprites;
    std::unordered_map<Str,Image> images;
    ComPtr<ID2D1DeviceContext> context;
    ComPtr<ID2D1Effect> tint;
    void draw(ID2D1DeviceContext*,float width,float height,float ms);
};
float ease(int id,float time);
void parse(Scene&,View text,std::stop_token stop={});
std::shared_ptr<Scene> load(const fs::path&,std::stop_token);
std::vector<Entry> search(View query,std::stop_token);
std::vector<Entry> browse(std::stop_token);
std::string thumbnail(int set,std::stop_token);
Str searchURL(View);
Str encode(const std::vector<Entry>&);
std::vector<Entry> decode(View);
}
