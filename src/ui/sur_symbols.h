// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "canvas.h"
#include "ui/sur_utilities.h"

namespace pm::sur {
// Original 24-unit outlines. The canvas caches each path once, independent
// of hover colour, device scale or the size of the control.
template<class Builder>
bool symbol(wchar_t code,bool selected,Builder build){
    using Point=D2D1_POINT_2F;
    auto stroke=[&](auto paint,bool fill=false){
        build(fill,[&](ID2D1GeometrySink* sink){
            auto begin=[&](float x,float y){sink->BeginFigure({x,y},D2D1_FIGURE_BEGIN_FILLED);};
            auto line=[&](float x,float y){sink->AddLine({x,y});};
            auto q=[&](float a,float b,float x,float y){sink->AddQuadraticBezier({{a,b},{x,y}});};
            auto end=[&](bool closed=false){sink->EndFigure(closed?D2D1_FIGURE_END_CLOSED:D2D1_FIGURE_END_OPEN);};
            auto path=[&](std::initializer_list<Point> points,bool closed=false){
                auto it=points.begin();begin(it->x,it->y);
                while(++it!=points.end())line(it->x,it->y);
                end(closed);
            };
            auto ring=[&](float x,float y,float r){
                begin(x-r,y);
                for(float k:{1.f,-1.f})sink->AddArc({{x+k*r,y},{r,r},0,D2D1_SWEEP_DIRECTION_CLOCKWISE,D2D1_ARC_SIZE_SMALL});
                end(true);
            };
            auto box=[&](float x,float y,float w,float h,float r){
                begin(x+r,y);line(x+w-r,y);q(x+w,y,x+w,y+r);
                line(x+w,y+h-r);q(x+w,y+h,x+w-r,y+h);
                line(x+r,y+h);q(x,y+h,x,y+h-r);line(x,y+r);q(x,y,x+r,y);end(true);
            };
            paint(path,ring,box,begin,line,q,end);
        });
    };
    switch(code){
    case ic::play_arrow:case ic::pause:
        stroke([&](auto,auto,auto box,auto begin,auto line,auto q,auto end){
            if(code==ic::pause){
                box(5,3,5.3f,18,1.55f);box(13.7f,3,5.3f,18,1.55f);
            }else{
                begin(5,5);q(5,1.4f,8,3.2f);line(20,10.2f);q(23,12,20,13.8f);
                line(8,20.8f);q(5,22.6f,5,19);end(true);
            }
        },true);return true;
    case ic::skip_tip_left:case ic::skip_tip_right:
    case ic::skip_previous:case ic::skip_next:case ic::fast_forward:case ic::fast_rewind:
        stroke([&](auto,auto,auto,auto begin,auto line,auto q,auto end){
            float d=(code==ic::skip_next||code==ic::fast_forward||code==ic::skip_tip_right)?1.f:-1.f;
            const bool single=code==ic::skip_tip_left||code==ic::skip_tip_right;
            for(int i=0;i<(single?1:2);++i){
                float x=12.f+(single?-4.5f:(i-1)*9.f)*d;
                begin(x,6);q(x,4,x+1.7f*d,5);line(x+9*d,10.6f);
                q(x+10.8f*d,12,x+9*d,13.4f);line(x+1.7f*d,19);q(x,20,x,18);end(true);
            }
        },true);return true;
    case ic::home:case ic::favorite:case ic::star:case ic::folder:case ic::folder_open:
    case ic::music_note:case ic::artist:case ic::person:case ic::account_circle:
    case ic::album:case ic::piano:case ic::history:case ic::radio:case ic::explore:
    case ic::headphones:case ic::library_music:case ic::queue_music:case ic::graphic_eq:
    case ic::search:case ic::lyrics:case ic::lock:case ic::palette:case ic::info:
    case ic::settings:case ic::play_circle:case ic::refresh:case ic::link:case ic::keyboard:
    case ic::volume_up:case ic::volume_off:case ic::shuffle:case ic::repeat:
    case ic::chevron_left:case ic::chevron_right:case ic::arrow_back:case ic::arrow_forward:
    case ic::check:case ic::close:case ic::add:case ic::more_horiz:
        break;
    default:return utility(code,selected,stroke);
    }
    // Use closed silhouettes and even-odd cutouts for filled symbols.
    // Open strokes (arrows, search, volume waves) retain their round caps.
    if(selected)switch(code){
    case ic::home:case ic::artist:case ic::person:case ic::account_circle:
    case ic::music_note:case ic::album:case ic::library_music:case ic::folder:case ic::folder_open:
    case ic::piano:case ic::history:case ic::explore:case ic::queue_music:case ic::graphic_eq:
    case ic::lyrics:case ic::lock:case ic::palette:case ic::settings:case ic::info:
    case ic::play_circle:case ic::keyboard:case ic::headphones:case ic::radio:
        stroke([&](auto path,auto ring,auto box,auto begin,auto line,auto q,auto end){
            switch(code){
            case ic::home:
                path({{.8f,11.5f},{12,2},{23.2f,11.5f},{20,11.5f},{20,21.5f},{14,21.5f},
                      {14,14},{10,14},{10,21.5f},{4,21.5f},{4,11.5f}},true);break;
            case ic::artist:case ic::person:case ic::account_circle:
                if(code==ic::account_circle)ring(12,12,11);
                ring(12,8,4);begin(5,18);q(5,13,12,13);q(19,13,19,18);
                q(12,22,5,18);end(true);break;
            case ic::music_note:
                begin(8,16);line(8,5);line(21,2);line(21,15);
                q(21,19,16,19);q(11,19,14,15);q(15,14,18.6f,13.5f);
                line(18.6f,7);line(10.5f,9);line(10.5f,18);
                q(10,22,5,22);q(0,22,3,18);q(4,16.5f,8,16);end(true);break;
            case ic::album:case ic::library_music:
                box(1,7,22,16,3);box(4,4,16,2,1);box(7,1,10,2,1);
                begin(12,16);line(12,11);line(17,10);line(17,13);line(14,13.5f);
                line(14,18);q(13,21,10,20);q(6,17,12,16);end(true);break;
            case ic::folder:case ic::folder_open:
                begin(2,8);q(2,4,5,4);line(9,4);line(12,6.5f);line(20,6.5f);
                q(22,6.5f,22,8.5f);line(2,8.5f);end(true);box(2,10,20,11,2);break;
            case ic::piano:
                box(1,4,22,16,2);
                for(float x:{7.f,12.f,17.f})box(x-1.4f,5,2.8f,9,1);break;
            case ic::history:
                ring(12,12,10.6f);
                path({{11,5},{13,5},{13,11.5f},{17,14},{16,16},{11,12.5f}},true);break;
            case ic::explore:
                for(float x:{2.f,13.f})for(float y:{2.f,13.f})box(x,y,9,9,2);break;
            case ic::queue_music:
                for(float y:{5.f,12.f,19.f}){ring(3.5f,y,1.8f);box(8,y-1.5f,14,3,1.5f);}break;
            case ic::graphic_eq:
                for(int i=0;i<5;++i){float h=i==2?11.f:i%2?7.f:4.f;box(1+4.7f*i,12-h,3.2f,h*2,1.6f);}break;
            case ic::lyrics:
                begin(7,18);q(1,18,1,14);line(1,6);q(1,2,5,2);line(19,2);q(23,2,23,6);
                line(23,14);q(23,18,19,18);line(12,18);line(7,22);end(true);
                for(float x:{7.f,14.f}){begin(x,7);line(x+4,7);q(x+5,13,x,14);line(x+1.6f,10.5f);line(x,10.5f);end(true);}break;
            case ic::lock:
                box(4,10,16,12,2);begin(7,10);line(7,7);q(7,1,12,1);q(17,1,17,7);
                line(17,10);line(15,10);line(15,7);q(15,3.5f,12,3.5f);q(9,3.5f,9,7);line(9,10);end(true);break;
            case ic::palette:
                begin(12,22);q(1,22,1,12);q(1,2,12,2);q(23,2,23,12);q(23,17,17,17);
                q(14,16,15,20);q(15,22,12,22);end(true);
                ring(6,12,1.6f);ring(9,7.5f,1.6f);ring(15,7.5f,1.6f);ring(18,12,1.6f);break;
            case ic::settings:
                ring(12,12,4);
                for(int i=0;i<32;i++){
                    float a=i*.19634954f,r=(i%4==0||i%4==3)?11.f:8.5f;
                    float x=12+r*std::cos(a),y=12+r*std::sin(a);
                    if(!i)begin(x,y);else line(x,y);
                }end(true);break;
            case ic::info:ring(12,12,11);ring(12,7,1.5f);box(10.7f,10,2.6f,8,1);break;
            case ic::play_circle:ring(12,12,11);path({{9,6.5f},{17.5f,12},{9,17.5f}},true);break;
            case ic::keyboard:
                box(1,5,22,14,2);box(6,15,12,1.8f,.9f);
                for(float y:{9.f,12.f})for(float x:{5.f,8.5f,12.f,15.5f,19.f})ring(x,y,1);break;
            case ic::headphones:
                begin(2,14);q(1,2,12,2);q(23,2,22,14);line(20,14);q(21,4,12,4);q(3,4,4,14);end(true);
                box(2,14,6,8,2);box(16,14,6,8,2);break;
            case ic::radio:
                ring(12,12,3);
                for(float d:{-1.f,1.f})for(float a:{5.f,8.f}){
                    begin(12+d*a,12-a);q(12+d*a*1.8f,12,12+d*a,12+a);line(12+d*(a-1.5f),11+a);
                    q(12+d*(a*1.8f-2),12,12+d*(a-1.5f),13-a);end(true);
                }break;
            }
        },true);return true;
    }
    stroke([&](auto path,auto ring,auto box,auto begin,auto line,auto q,auto end){
        switch(code){
        case ic::home:
            path({{2,11},{12,2.5f},{22,11}});
            path({{5,9},{5,21},{10,21},{10,14},{14,14},{14,21},{19,21},{19,9}});break;
        case ic::favorite:
            begin(12,21);q(2,14,2,8.5f);q(2,3,7,3);q(10,3,12,6);
            q(14,3,17,3);q(22,3,22,8.5f);q(22,14,12,21);end(true);break;
        case ic::star:
            path({{12,2},{15,9},{22,9.4f},{16.5f,14},{18.5f,21},{12,17},{5.5f,21},{7.5f,14},{2,9.4f},{9,9}},true);break;
        case ic::folder:case ic::folder_open:
            begin(2,7);q(2,4,5,4);line(9,4);line(12,7);line(19,7);q(22,7,22,10);
            line(22,17);q(22,20,19,20);line(5,20);q(2,20,2,17);end(true);path({{2,10},{22,10}});break;
        case ic::artist:case ic::person:case ic::account_circle:
            if(code==ic::account_circle)ring(12,12,10);
            ring(12,8,3.65f);begin(4.7f,19);q(5,14,12,14);q(19,14,19.3f,19);end();break;
        case ic::music_note:
            path({{9,17.5f},{9,5},{20,2.5f},{20,15}});
            path({{9,8},{20,5.5f}});ring(6.5f,18,2.5f);ring(17.5f,15.5f,2.5f);break;
        case ic::album:case ic::library_music:
            box(2,7,20,15,3);path({{4,4},{20,4}});path({{7,1},{17,1}});
            path({{13,17},{13,11},{16,10}});ring(11.5f,17,1.5f);break;
        case ic::piano:
            box(2,4,20,16,2);
            for(float x:{7.f,12.f,17.f}){path({{x,5},{x,19}});box(x-1,5,2,8,.5f);}break;
        case ic::history:
            ring(12,12,9.5f);path({{12,6},{12,12},{16,14.5f}});break;
        case ic::explore:
            for(float x:{3.f,13.5f})for(float y:{3.f,13.5f})box(x,y,7.5f,7.5f,1.5f);break;
        case ic::radio:
            ring(12,12,1.5f);
            for(float d:{-1.f,1.f})for(float a:{4.f,7.5f}){
                begin(12+d*a,12-a);q(12+d*a*1.9f,12,12+d*a,12+a);end();
            }break;
        case ic::headphones:
            begin(3,16);line(3,12);q(3,3,12,3);q(21,3,21,12);line(21,16);end();
            box(3,13,5,8,2);box(16,13,5,8,2);break;
        case ic::queue_music:
            for(float y:{5.f,12.f,19.f}){ring(3.5f,y,.65f);path({{8,y},{21,y}});}break;
        case ic::graphic_eq:
            for(int i=0;i<5;++i){
                float h=i==2?10.f:i%2?6.f:2.5f,x=3+4.5f*i;
                path({{x,12-h},{x,12+h}});
            }break;
        case ic::lyrics:
            begin(7,17);line(5,17);q(2,17,2,14);line(2,6);q(2,3,5,3);line(19,3);
            q(22,3,22,6);line(22,14);q(22,17,19,17);line(12,17);line(7,21);end(true);
            for(float x:{9.f,15.f}){begin(x,8);line(x,10);q(x,12,x-2,12);end();}break;
        case ic::search:ring(10,10,7.25f);path({{15.5f,15.5f},{21,21}});break;
        case ic::lock:
            box(5,10,14,11,2);begin(8,10);line(8,7);q(8,2,12,2);q(16,2,16,7);line(16,10);end();break;
        case ic::palette:
            begin(12,21);q(2,21,2,12);q(2,3,12,3);q(22,3,22,12);q(22,16,17,16);
            q(13,15,14,19);q(15,21,12,21);end(true);
            ring(7,12,.8f);ring(10,8,.8f);ring(15,8,.8f);ring(18,12,.8f);break;
        case ic::settings:
            ring(12,12,3.35f);
            for(int i=0;i<32;i++){
                float a=i*.19634954f,r=(i%4==0||i%4==3)?10.f:7.7f;
                float x=12+r*std::cos(a),y=12+r*std::sin(a);
                if(!i)begin(x,y);else line(x,y);
            }end(true);break;
        case ic::info:ring(12,12,9.8f);ring(12,7,.45f);path({{11,11},{12,11},{12,17}});break;
        case ic::play_circle:ring(12,12,9.8f);path({{10,8},{16,12},{10,16}},true);break;
        case ic::link:
            begin(12,7);line(15,4);q(18,1,21,4);q(23,7,20,10);line(16,14);end();
            begin(12,17);line(9,20);q(6,23,3,20);q(1,17,4,14);line(8,10);end();
            path({{8,16},{16,8}});break;
        case ic::refresh:
            begin(20,9);q(18,3,12,3);q(3,3,3,12);q(3,21,12,21);q(18,21,20,15);end();
            path({{15,9},{20,9},{20,4}});break;
        case ic::keyboard:
            box(1,5,22,14,2);path({{7,16},{17,16}});
            for(float y:{9.f,12.f})for(float x:{5.f,8.5f,12.f,15.5f,19.f})path({{x,y},{x+.18f,y}});break;
        case ic::volume_up:case ic::volume_off:
            path({{2,9},{6,9},{11,5},{11,19},{6,15},{2,15}},true);
            if(code==ic::volume_off){path({{16,9},{22,15}});path({{16,15},{22,9}});}
            else for(float a:{3.f,6.f}){begin(13+a,12-a);q(13+a*1.8f,12,13+a,12+a);end();}break;
        case ic::shuffle:
            path({{2,6},{6,6},{16,18},{21,18}});path({{2,18},{6,18},{9,14}});
            path({{15,7},{16,6},{21,6}});
            for(float y:{6.f,18.f})path({{18,y-3},{21,y},{18,y+3}});break;
        case ic::repeat:
            begin(3,12);q(3,6,8,6);line(19,6);end();path({{16,3},{19,6},{16,9}});
            begin(21,12);q(21,18,16,18);line(5,18);end();path({{8,15},{5,18},{8,21}});break;
        case ic::chevron_left:case ic::arrow_back:path({{15,4.5f},{7.5f,12},{15,19.5f}});break;
        case ic::chevron_right:case ic::arrow_forward:path({{9,4.5f},{16.5f,12},{9,19.5f}});break;
        case ic::close:path({{5,5},{19,19}});path({{5,19},{19,5}});break;
        case ic::check:path({{4,12},{10,18},{20,5}});break;
        case ic::add:path({{12,3},{12,21}});path({{3,12},{21,12}});break;
        case ic::more_horiz:for(float x:{4.f,12.f,20.f})ring(x,12,1.95f);break;
        }
    },code==ic::more_horiz||(selected&&(code==ic::star||code==ic::favorite)));
    return true;
}
}
