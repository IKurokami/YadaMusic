// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "icons.h"

namespace pm::sur {
// Utility symbols use the same coordinate grid and optical weight as the
// transport and sidebar. Keep all paths in the per-device geometry cache.
template<class Stroke>
bool utility(wchar_t code,bool selected,Stroke& stroke){
    switch(code){
    case ic::arrow_back_ios_new:case ic::keyboard_arrow_down:case ic::expand_more:case ic::keyboard_arrow_up:
    case ic::arrow_downward:case ic::arrow_upward:case ic::east:case ic::swap_vert:
    case ic::open_in_full:case ic::close_fullscreen:case ic::open_in_new:case ic::file_open:
    case ic::login:case ic::logout:case ic::remove:case ic::more_vert:
    case ic::drag_indicator:case ic::settings_ethernet:case ic::adjust:case ic::cancel:
    case ic::check_circle:case ic::error:case ic::crop_square:case ic::grid_view:
    case ic::view_list:case ic::sort:case ic::sort_by_alpha:case ic::manage_search:
    case ic::tune:case ic::bar_chart:case ic::equalizer:case ic::bubble_chart:
    case ic::trending_up:case ic::multiline_chart:case ic::auto_awesome:case ic::bolt:
    case ic::dark_mode:case ic::bedtime:case ic::nights_stay:case ic::light_mode:
    case ic::wb_sunny:case ic::brightness_auto:case ic::routine:case ic::visibility:
    case ic::visibility_off:case ic::mic:case ic::mic_off:case ic::timer:
    case ic::timer_off:case ic::schedule:case ic::hourglass_empty:case ic::speed:
    case ic::restore:case ic::sync:case ic::repeat_one:case ic::bookmark:
    case ic::bookmark_add:case ic::delete_:case ic::cleaning_services:case ic::edit:
    case ic::edit_note:case ic::content_copy:case ic::filter_none:case ic::library_add:
    case ic::content_paste:case ic::create_new_folder:case ic::library_books:case ic::storage:
    case ic::download:case ic::upload_file:case ic::cloud:case ic::cloud_download:
    case ic::devices:case ic::public_:case ic::wifi_off:case ic::music_cast:
    case ic::slideshow:case ic::queue_play_next:case ic::podcasts:case ic::instant_mix:
    case ic::playlist_add:case ic::playlist_remove:case ic::playlist_play:case ic::playlist_add_check:
        break;
    default:return false;
    }
    const bool solid=code==ic::more_vert||code==ic::drag_indicator||code==ic::bar_chart||
        code==ic::equalizer||code==ic::brightness_auto||code==ic::routine||
        (selected&&(code==ic::bolt||code==ic::bookmark||code==ic::dark_mode||
                    code==ic::bedtime||code==ic::grid_view||code==ic::auto_awesome));
    stroke([&](auto path,auto ring,auto box,auto begin,auto line,auto q,auto end){
        auto plus=[&](float x,float y,float r){
            path({{x-r,y},{x+r,y}});path({{x,y-r},{x,y+r}});
        };
        auto sparkle=[&](float x,float y,float r){
            begin(x,y-r);
            for(float k:{1.f,-1.f}){
                q(x+k*r*.12f,y-k*r*.12f,x+k*r,y);
                q(x+k*r*.12f,y+k*r*.12f,x,y+k*r);
            }
            end(true);
        };
        switch(code){
        case ic::arrow_back_ios_new:path({{15,4},{7,12},{15,20}});break;
        case ic::keyboard_arrow_down:case ic::expand_more:path({{4,8},{12,16},{20,8}});break;
        case ic::keyboard_arrow_up:path({{4,16},{12,8},{20,16}});break;
        case ic::arrow_downward:path({{12,3},{12,21}});path({{5,14},{12,21},{19,14}});break;
        case ic::arrow_upward:path({{12,3},{12,21}});path({{5,10},{12,3},{19,10}});break;
        case ic::east:path({{2,12},{22,12}});path({{15,5},{22,12},{15,19}});break;
        case ic::swap_vert:path({{3,8},{7,4},{11,8}});path({{7,4},{7,19}});
            path({{13,16},{17,20},{21,16}});path({{17,20},{17,5}});break;
        case ic::open_in_full:case ic::close_fullscreen:
            for(float k:{1.f,-1.f}){
                float x=12+k*(code==ic::open_in_full?8.f:1.5f),y=24-x;
                float t=k*(code==ic::open_in_full?-6.f:6.f);
                path({{x+t,y},{x,y},{x,y-t}});path({{x,y},{x+t,y-t}});
            }break;
        case ic::open_in_new:case ic::file_open:
            begin(10,4);line(6,4);q(3,4,3,7);line(3,18);q(3,21,6,21);
            line(17,21);q(20,21,20,18);line(20,14);end();
            path({{14,3},{21,3},{21,10}});path({{21,3},{10,14}});break;
        case ic::login:case ic::logout:{
            float k=code==ic::login?1.f:-1.f;
            path({{12+3*k,4},{12+9*k,4},{12+9*k,20},{12+3*k,20}});
            path({{3,12},{16,12}});path({{11,7},{16,12},{11,17}});break;}
        case ic::remove:path({{4,12},{20,12}});break;
        case ic::more_vert:for(float y:{4.f,12.f,20.f})ring(12,y,1.95f);break;
        case ic::drag_indicator:for(float y:{5.f,12.f,19.f})for(float x:{8.f,16.f})ring(x,y,1.6f);break;
        case ic::settings_ethernet:
            path({{6,6},{1,12},{6,18}});path({{18,6},{23,12},{18,18}});
            for(float x:{8.f,12.f,16.f})ring(x,12,.45f);break;
        case ic::adjust:ring(12,12,9.5f);ring(12,12,4);break;
        case ic::cancel:ring(12,12,10);path({{8,8},{16,16}});path({{8,16},{16,8}});break;
        case ic::check_circle:ring(12,12,10);path({{7,12},{11,16},{17,8}});break;
        case ic::error:ring(12,12,10);path({{12,6},{12,13}});ring(12,17,.5f);break;
        case ic::crop_square:box(3,3,18,18,4);break;
        case ic::grid_view:for(float x:{2.f,13.5f})for(float y:{2.f,13.5f})box(x,y,8.5f,8.5f,2);break;
        case ic::view_list:for(float y:{5.f,12.f,19.f}){ring(4,y,1);path({{9,y},{21,y}});}break;
        case ic::sort:case ic::sort_by_alpha:
            path({{3,6},{21,6}});path({{3,12},{15,12}});path({{3,18},{9,18}});
            if(code==ic::sort_by_alpha){path({{14,21},{18,11},{22,21}});path({{16,18},{20,18}});}break;
        case ic::manage_search:
            for(float y:{5.f,11.f,17.f})path({{2,y},{y==5?18.f:8.f,y}});
            ring(15.5f,14,4.5f);path({{19,17.5f},{22,21}});break;
        case ic::tune:
            for(float y:{5.f,12.f,19.f}){
                float x=y==12?16.f:8.f;
                path({{2,y},{x-2.5f,y}});ring(x,y,2.5f);path({{x+2.5f,y},{22,y}});
            }break;
        case ic::bar_chart:case ic::equalizer:
            box(3,11,4.5f,10,1.5f);box(10,3,4.5f,18,1.5f);box(17,7,4.5f,14,1.5f);break;
        case ic::bubble_chart:ring(7,15,5);ring(16,6,4);ring(18,17,2.5f);break;
        case ic::trending_up:case ic::multiline_chart:
            path({{2,17},{9,10},{13,14},{22,5}});path({{15,5},{22,5},{22,12}});
            if(code==ic::multiline_chart)path({{3,21},{10,16},{14,20},{21,15}});break;
        case ic::auto_awesome:sparkle(9,14,8);sparkle(18,5,4);sparkle(20,18,2.5f);break;
        case ic::bolt:path({{14,1},{4,14},{11,14},{9,23},{20,9},{13,9}},true);break;
        case ic::dark_mode:case ic::bedtime:case ic::nights_stay:
            begin(11,2);q(1,5,3,15);q(7,26,18,20);q(21,18,22,14);
            q(8,17,11,2);end(true);if(code==ic::nights_stay)sparkle(17,7,3);break;
        case ic::light_mode:case ic::wb_sunny:
            ring(12,12,5);
            for(int i=0;i<8;++i){
                float a=i*.78539816f,x=std::cos(a),y=std::sin(a);
                path({{12+8*x,12+8*y},{12+10.5f*x,12+10.5f*y}});
            }break;
        case ic::brightness_auto:case ic::routine:
            ring(12,12,10);begin(12,4);q(20,4,20,12);q(20,20,12,20);end(true);break;
        case ic::visibility:case ic::visibility_off:
            begin(1,12);q(12,-3,23,12);q(12,27,1,12);end(true);ring(12,12,3.5f);
            if(code==ic::visibility_off)path({{4,3},{20,21}});break;
        case ic::mic:case ic::mic_off:
            box(8,2,8,12,4);begin(5,11);q(5,18,12,18);q(19,18,19,11);end();
            path({{12,18},{12,22}});path({{8,22},{16,22}});
            if(code==ic::mic_off)path({{3,3},{21,21}});break;
        case ic::timer:case ic::timer_off:
            ring(12,13.5f,8.5f);path({{10,1.5f},{14,1.5f}});path({{18,7},{20,5}});
            path({{12,8},{12,13.5f}});if(code==ic::timer_off)path({{2,3},{21,22}});break;
        case ic::schedule:ring(12,12,10);path({{12,6},{12,12},{17,15}});break;
        case ic::hourglass_empty:
            for(float k:{1.f,-1.f}){
                begin(5,12+10*k);line(19,12+10*k);q(19,12+5*k,12,12);q(5,12+5*k,5,12+10*k);end(true);
            }break;
        case ic::speed:
            begin(3,18);q(0,5,12,5);q(24,5,21,18);end();ring(12,16,1.4f);path({{13,15},{17,10}});break;
        case ic::restore:
            begin(3,10);q(5,1,15,3);q(22,5,21,14);q(18,25,6,20);end();
            path({{2,5},{3,10},{8,9}});path({{12,7},{12,12},{15,14}});break;
        case ic::sync:case ic::repeat_one:
            for(float k:{1.f,-1.f}){
                begin(12-9*k,12);q(12-9*k,12-7*k,12,12-7*k);line(12+7*k,12-7*k);end();
                path({{12+4*k,12-10*k},{12+7*k,12-7*k},{12+4*k,12-4*k}});
            }
            if(code==ic::repeat_one)path({{10,11},{13,9},{13,15}});break;
        case ic::bookmark:case ic::bookmark_add:
            begin(5,22);line(5,5);q(5,2,8,2);line(16,2);q(19,2,19,5);
            line(19,22);line(12,17);end(true);
            if(code==ic::bookmark_add)plus(12,9,3);break;
        case ic::delete_:
            path({{3,6},{21,6}});path({{9,6},{9,3},{15,3},{15,6}});
            begin(5,6);line(6,19);q(6,22,9,22);line(15,22);q(18,22,18,19);line(19,6);end();
            for(float x:{10.f,14.f})path({{x,10},{x,18}});break;
        case ic::cleaning_services:
            path({{21,2},{13,10}});path({{2,16},{10,7},{17,14},{9,22}},true);
            path({{6,18},{10,14}});path({{9,20},{13,16}});break;
        case ic::edit:case ic::edit_note:
            path({{4,16},{17,3},{21,7},{8,20},{3,21}},true);path({{14,6},{18,10}});
            if(code==ic::edit_note){path({{3,5},{10,5}});path({{3,9},{6,9}});}break;
        case ic::content_copy:case ic::filter_none:case ic::library_add:
            box(2,7,15,15,3);begin(7,4);q(7,2,10,2);line(19,2);
            q(22,2,22,5);line(22,14);q(22,17,20,17);end();
            if(code==ic::library_add)plus(9.5f,14.5f,4);break;
        case ic::content_paste:
            box(4,4,16,18,3);box(9,2,6,4,1);
            for(float y:{11.f,15.f})path({{8,y},{16,y}});break;
        case ic::create_new_folder:
            path({{2,20},{2,4},{9,4},{12,7},{22,7},{22,20}},true);
            path({{2,7},{12,7}});plus(12,13.5f,3.5f);break;
        case ic::library_books:
            box(2,4,6,16,1);box(9,4,5,16,1);path({{15,6},{19,5},{23,19},{19,20}},true);break;
        case ic::storage:
            for(float y:{3.f,13.f}){box(2,y,20,8,2);ring(17,y+4,.8f);}break;
        case ic::download:case ic::upload_file:
            begin(3,14);line(3,18);q(3,21,6,21);line(18,21);q(21,21,21,18);line(21,14);end();
            path({{12,2},{12,15}});
            if(code==ic::download)path({{7,10},{12,15},{17,10}});
            else path({{7,7},{12,2},{17,7}});break;
        case ic::cloud:case ic::cloud_download:
            begin(7,18);q(1,18,1,13);q(1,9,5,9);q(6,3,12,3);q(18,3,19,9);
            q(23,9,23,14);q(23,18,17,18);end();
            if(code==ic::cloud)path({{7,18},{17,18}});
            else{path({{12,11},{12,22}});path({{8,18},{12,22},{16,18}});}break;
        case ic::devices:
            path({{12,16},{2,16},{2,4},{20,4},{20,6}});path({{8,16},{8,20}});
            path({{4,20},{12,20}});box(15,9,7,12,1.5f);break;
        case ic::public_:
            ring(12,12,10);path({{2,12},{22,12}});
            begin(12,2);q(3,12,12,22);q(21,12,12,2);end(true);break;
        case ic::wifi_off:
            for(float k:{10.f,6.f,2.f}){
                begin(12-k,20-k);q(12,20-1.75f*k,12+k,20-k);end();
            }path({{3,3},{21,21}});break;
        case ic::music_cast:case ic::slideshow:case ic::queue_play_next:
            box(2,4,20,14,2.5f);
            if(code==ic::music_cast)path({{7,22},{12,17},{17,22}},true);
            else if(code==ic::queue_play_next){plus(12,11,4);path({{8,21},{16,21}});}
            else path({{10,8},{15,11},{10,14}},true);break;
        case ic::podcasts:
            ring(12,10,2.2f);box(10,14,4,8,2);
            for(float d:{-1.f,1.f})for(float r:{6.f,10.f}){
                begin(12+d*r*.65f,11-r*.8f);q(12+d*r*1.45f,11,12+d*r*.65f,11+r*.8f);end();
            }break;
        case ic::instant_mix:
            path({{2,18},{13,7},{17,11},{6,22}},true);path({{10,10},{14,14}});
            plus(19,4,3);plus(5,6,2);plus(19,18,2);break;
        case ic::playlist_add:case ic::playlist_remove:case ic::playlist_play:case ic::playlist_add_check:
            path({{2,5},{21,5}});for(float y:{11.f,17.f})path({{2,y},{10,y}});
            if(code==ic::playlist_add)plus(18,15,4);
            else if(code==ic::playlist_remove)path({{14,15},{22,15}});
            else if(code==ic::playlist_add_check)path({{13,15},{17,19},{22,11}});
            else path({{15,10},{22,15},{15,20}},true);break;
        }
    },solid);
    return true;
}
}
