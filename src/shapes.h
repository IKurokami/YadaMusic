#pragma once
#include <vector>
#include <cmath>
#include <span>
#include <utility>
namespace pm::shape {
struct P {
    float x,y;
    P operator+(P v) const {return {x+v.x,y+v.y};}
    P operator-(P v) const {return {x-v.x,y-v.y};}
    P operator*(float f) const {return {x*f,y*f};}
    float dot(P v) const {return x*v.x+y*v.y;}
    float cross(P v) const {return x*v.y-y*v.x;}
    P normal() const {return {-y,x};}
    float len() const {return std::sqrt(dot(*this));}
    P unit() const {float n=len();return n>1e-7f?*this*(1/n):P{};}
};
struct Cubic {
    P p,a,b,q;
    std::pair<Cubic,Cubic> split(float t) const;
    float length() const;
};
struct Vertex {P p; float r=0, smooth=0;};
using Path=std::vector<Cubic>;
Path polygon(std::span<const Vertex> points);
Path star(int n,float inner,float radius);
struct Morph {
    std::vector<std::pair<Cubic,Cubic>> pairs;
    Morph(Path a,Path b);
    void sample(float at, Path& out) const;
};
const Morph& playLeft();
const Morph& playRight();
// Normalized Material-style silhouettes. Every outline starts as the same
// horizontal capsule so a gesture can change its shape and angle independently.
enum class Form { SoftSquare, Sunny, Clover, Diamond, Cookie, Fan, Hexagon };
enum class Start { Pill, Circle };
const Morph& fromPill(Form);
const Morph& fromCircle(Form);
}
