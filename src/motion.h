#pragma once
#include <cmath>
#include <algorithm>

namespace pm {
// AndroidX Material3 ExpressiveMotionTokens v41.1.19, unit mass.
struct Token { double stiffness, damping; };
constexpr Token fast{800,.6}, spatial{380,.8}, slow{200,.8};
constexpr Token fastEffect{3800,1}, effect{1600,1}, slowEffect{800,1};

struct Spring {
    double x{}, v{}, goal{};
    Spring(double value=0) : x(value), goal(value) {}
    void jump(double value) { x=goal=value; v=0; }
    void to(double value) { goal=value; }
    float get() const { return static_cast<float>(x); }
    float unit() const { return std::clamp(get(),0.f,1.f); }
    bool active() const { return x!=goal || v!=0; }
    // Integrate the closed-form displacement. Retargeting never resets velocity.
    bool step(double seconds, Token t=spatial, bool reduce=false, double epsilon=.00015) {
        if (!active()) return false;
        if (reduce) { jump(goal); return false; }
        if (seconds<=0) return true;
        double w=std::sqrt(t.stiffness), b=w*t.damping, y=x-goal;
        double e=std::exp(-b*seconds), c, s;
        if(t.damping<1) {
            double a=w*std::sqrt(1-t.damping*t.damping);
            c=e*std::cos(a*seconds); s=e*std::sin(a*seconds)/a;
        } else if(t.damping>1) {
            double a=w*std::sqrt(t.damping*t.damping-1);
            double u=std::exp((-b+a)*seconds), z=std::exp((-b-a)*seconds);
            c=(u+z)/2; s=(u-z)/(2*a);
        } else { c=e; s=e*seconds; }
        x=goal+c*y+s*(v+b*y);
        v=c*v-s*(b*v+t.stiffness*y);
        if(std::abs(x-goal)<epsilon && std::abs(v)<epsilon*w) jump(goal);
        return active();
    }
};
}
