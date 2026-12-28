#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include <ranges>

namespace pm::overview {
struct WindowBox {
    float x,y,w,h;
    float alignX=.5f,alignY=.5f;
    WindowBox fit(float pageWidth,float pageHeight,float viewportWidth,float viewportHeight)const{
        // Keep a small source small. Neither a larger slot nor trimming
        // unused space below a list should magnify its text or artwork.
        const float scale=std::min({1.f,w/std::max(viewportWidth,pageWidth),
                                     h/std::max(viewportHeight,pageHeight)});
        const float width=pageWidth*scale,height=pageHeight*scale;
        return {x+(w-width)*alignX,y+(h-height)*alignY,width,height};
    }
};

// Fit each captured page directly into the remaining free rectangles. A
// placement splits every free area it intersects. There is no row count or
// column width to carry over from a wider page (e.g. the remix deck).
inline std::vector<WindowBox> arrange(float width,float height,const std::vector<WindowBox>& pages){
    if(pages.empty())return {};
    const float gap=std::clamp(width*.011f,12.f,19.f);
    const float left=gap,top=80,availableW=width-2*gap,availableH=height-top-gap;
    const int count=int(pages.size());
    using Boxes=std::vector<WindowBox>;
    Boxes best,trial(count),free,next,sizes=pages;
    std::vector<int> order(count);
    float total=0;
    for(int i=0;i<count;++i){
        order[i]=i;
        total+=pages[i].w*pages[i].h;
    }
    float bestScore=-1.e9f;
    auto right=[](WindowBox b){return b.x+b.w;};
    auto bottom=[](WindowBox b){return b.y+b.h;};
    auto pack=[&](float scale,int method){
        free.clear();
        free.push_back({0,0,availableW+gap,availableH+gap});
        for(int i:order){
            float w=std::min(pages[i].w,sizes[i].w*scale),h=w*pages[i].h/pages[i].w;
            float score=1.e30f;
            WindowBox used{};
            for(auto b:free){
                const float dx=b.w-w-gap,dy=b.h-h-gap;
                if(dx<0||dy<0)continue;
                float cost=method==0?std::min(dx,dy)+.07f*std::max(dx,dy):
                           method==1?b.y+.23f*b.x:b.x+.23f*b.y;
                if(cost<score){score=cost;used={b.x,b.y,w+gap,h+gap};}
            }
            if(!used.w)return false;
            trial[i]={used.x,used.y,w,h};
            next.clear();
            for(auto b:free){
                if(right(b)<=used.x||b.x>=right(used)||bottom(b)<=used.y||b.y>=bottom(used)){
                    next.push_back(b);continue;
                }
                if(b.x<used.x)next.push_back({b.x,b.y,used.x-b.x,b.h});
                if(b.y<used.y)next.push_back({b.x,b.y,b.w,used.y-b.y});
                if(right(b)>right(used))next.push_back({right(used),b.y,right(b)-right(used),b.h});
                if(bottom(b)>bottom(used))next.push_back({b.x,bottom(used),b.w,bottom(b)-bottom(used)});
            }
            free.clear();
            for(auto b:next){
                auto inside=[&](WindowBox a){
                    return a.x<=b.x&&a.y<=b.y&&right(a)>=right(b)-.001f&&bottom(a)>=bottom(b)-.001f;
                };
                if(!std::ranges::any_of(free,inside))free.push_back(b);
            }
        }
        return true;
    };
    // Try several orders and individual zoom levels. Favour legible small
    // pages, high coverage and short travel from the previous arrangement.
    for(int pass=0;pass<15;++pass){
        float area=0;
        for(int i=0;i<count;++i){
            auto b=pages[i];
            const float balance=std::clamp(std::sqrt(total/(count*b.w*b.h)),.65f,1.55f);
            const float weight=(pass%2?.6f:.32f);
            const float zoom=std::lerp(1.f,balance,weight)*(i==0?1.06f:1.f+.118f*std::sin(2.4f*i+pass));
            sizes[i]={0,0,b.w*zoom,b.h*zoom};
            area+=sizes[i].w*sizes[i].h;
        }
        auto priority=[&](int i){
            auto b=sizes[i];
            switch(pass/3){
            case 0:return b.w*b.h;
            case 1:return b.h;
            case 2:return b.w;
            case 3:return -float(i);
            default:return std::sin(3.7f*i+pass);
            }
        };
        std::ranges::sort(order,[&](int a,int b){return priority(a)>priority(b);});
        float lo=0,hi=std::min(2.f,1.2f*std::sqrt(availableW*availableH/area));
        for(int step=0;step<11;++step){
            float mid=.5f*(lo+hi);
            if(pack(mid,pass%3))lo=mid;else hi=mid;
        }
        if(!lo||!pack(lo,pass%3))continue;
        // Grow a window into local slack, bounded by its actual neighbours.
        for(int i:order){
            auto& a=trial[i];
            float x=0,y=0,r=availableW,b=availableH;
            for(auto& other:trial){
                if(&a==&other)continue;
                if(right(other)<=a.x+.01f)x=std::max(x,right(other)+gap);
                else if(other.x>=right(a)-.01f)r=std::min(r,other.x-gap);
                else if(other.y>=bottom(a)-.01f)b=std::min(b,other.y-gap);
                else y=std::max(y,bottom(other)+gap);
            }
            float grow=std::min({1.22f,pages[i].w/a.w,(r-x)/a.w,(b-y)/a.h});
            if(grow>1){
                a.w*=grow;a.h*=grow;
                a.x=std::clamp(a.x,x,std::max(x,r-a.w));
                a.y=std::clamp(a.y,y,std::max(y,b-a.h));
            }
        }
        // A continuous seam through the whole canvas reads as a rigid
        // grid. Move neighbours toward the centre within their free span,
        // leaving a little breathing room on alternating outer edges.
        for(int i=0;i<count;++i){
            auto& a=trial[i];
            const float weight=count<2?1.f:.955f+.044f*std::cos(i*2.37f+pass*.73f);
            a.x+=a.w*(1-weight)*.5f;a.y+=a.h*(1-weight)*.5f;
            a.w*=weight;a.h*=weight;
        }
        for(int axis=0;axis<2;++axis)for(int i:order){
            auto& a=trial[i];
            float low=0,high=axis?availableH-a.h:availableW-a.w;
            for(auto b:trial){
                if(axis){
                    if(right(b)+gap<=a.x+.01f||right(a)+gap<=b.x+.01f)continue;
                    if(bottom(b)<=a.y)low=std::max(low,bottom(b)+gap);
                    if(b.y>=bottom(a))high=std::min(high,b.y-a.h-gap);
                }else{
                    if(bottom(b)+gap<=a.y+.01f||bottom(a)+gap<=b.y+.01f)continue;
                    if(right(b)<=a.x)low=std::max(low,right(b)+gap);
                    if(b.x>=right(a))high=std::min(high,b.x-a.w-gap);
                }
            }
            float& pos=axis?a.y:a.x;
            float target=std::clamp(.5f*(axis?availableH-a.h:availableW-a.w),low,std::max(low,high));
            pos=std::lerp(pos,target,.77f);
        }
        float extentW=0,extentH=0,coverage=0;
        for(auto b:trial){
            extentW=std::max(extentW,right(b));extentH=std::max(extentH,bottom(b));
            coverage+=b.w*b.h;
        }
        float seams=0;
        for(int i=0;i<count;++i)for(int j=0;j<i;++j){
            auto a=trial[i],b=trial[j];
            auto alignment=[&](float d){return std::max(0.f,1.f-std::abs(d)/(gap*3));};
            seams+=alignment(a.x-b.x)+alignment(right(a)-right(b))+
                   alignment(a.y-b.y)+alignment(bottom(a)-bottom(b));
        }
        // Avoid a straight empty channel dividing the group in half.
        if(count>=4){
            bool crossesX=false,crossesY=false;
            for(auto b:trial){
                crossesX|=b.x<extentW*.48f&&right(b)>extentW*.52f;
                crossesY|=b.y<extentH*.48f&&bottom(b)>extentH*.52f;
            }
            if(!crossesX)seams+=count*.9f;
            if(!crossesY)seams+=count*.4f;
        }
        for(int flip=0;flip<4;++flip){
            float distance=0;
            for(int i=0;i<count;++i){
                auto b=trial[i];
                float x=(flip&1?extentW-right(b):b.x)+b.w*.5f;
                float y=(flip&2?extentH-bottom(b):b.y)+b.h*.5f;
                float dx=(x-.5f*extentW)/availableW+.5f-pages[i].x;
                float dy=(y-.5f*extentH)/availableH+.5f-pages[i].y;
                distance+=(dx*dx+dy*dy)*(i==0?2:1);
            }
            float score=coverage/(availableW*availableH)-(.23f*distance+.14f*seams)/count;
            if(score<=bestScore)continue;
            bestScore=score;
            best=trial;
            for(auto& b:best){
                b.x=left+(availableW-extentW)*.5f+(flip&1?extentW-right(b):b.x);
                b.y=top+(availableH-extentH)*.5f+(flip&2?extentH-bottom(b):b.y);
            }
        }
    }
    // An extreme aspect ratio can exceed the precision of the search.
    // Fit a centred strip in that case, preserving every source aspect.
    if(best.empty()){
        float step=(availableW+gap)/count;
        for(int i=0;i<count;++i){
            auto p=pages[i];
            WindowBox strip{left+i*step,top,step-gap,availableH};
            best.push_back(strip.fit(p.w,p.h,p.w,p.h));
        }
    }
    return best;
}
}
