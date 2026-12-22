// SPDX-License-Identifier: GPL-3.0-only
// This opt-in live check uses a fresh profile and never enters credentials.
#include "ui/music_site.h"
#include <cstdio>
#include <objbase.h>
using namespace pm;
namespace {
void require(bool value,const char* reason){if(!value)throw std::runtime_error(reason);}
void verify(){
    require(MusicSite::allowed(L"https://music.youtube.com/",true),"YouTube Music origin");
    require(MusicSite::allowed(L"https://accounts.google.com/",true),"Google sign-in origin");
    require(MusicSite::allowed(L"https://ACCOUNTS.GOOGLE.COM:443/ServiceLogin",true),"Normalized Google origin");
    for(auto uri:{L"https://accounts.google.com.vn/accounts/SetSID",
        L"https://accounts.google.co.jp/accounts/SetSID",
        L"https://accounts.google.de/accounts/SetSID",
        L"https://gds.google.com/web/chip",
        L"https://myaccount.google.com/",
        L"https://consent.google.com.vn/",
        L"https://www.google.com/",
        L"https://www.google.com.vn/",
        L"https://families.google.com/",
        L"https://youtube.com/",
        L"https://accounts.youtube.com/accounts/SetSID"}){
        require(!MusicSite::allowed(uri,true),"Sign-in redirect must not be an initial URL");
        require(MusicSite::allowed(uri,false),"Google sign-in redirect host rejected");
    }
    for(auto uri:{L"https://music.youtube.com.evil.invalid/",L"https://evil.invalid@music.youtube.com/",
        L"http://music.youtube.com/",L"file:///sample.txt",L"https://music.youtube.com:7000/",L"javascript:void(0)",
        L"https://accounts.google.com.evil.invalid/",L"https://accounts.google.co.evil/",
        L"https://accounts.google.evil.com/",L"https://evilaccounts.google.com/",
        L"https://google.com.evil.net/",L"https://notgoogle.com/"})
        require(!MusicSite::allowed(uri),"Unexpected website allowed");
}
void live(){
    auto dir=fs::temp_directory_path()/std::format(L"PixelMusic-site-{}-{}",GetCurrentProcessId(),GetTickCount64());
    require(fs::create_directory(dir),"Unable to create isolated profile");
    struct Cleanup {fs::path root;~Cleanup(){
        std::error_code ec;
        for(int i=0;i<30;++i){fs::remove_all(root,ec);if(!ec)break;Sleep(100);}
    }} cleanup{dir};
    using Event=MusicSite::Event;
    bool success=false,failed=false,cleared=false,closed=false;
    Str host;
    MusicSite site(nullptr,dir,[&](Event e,View description){
        if(e==Event::Ready){
            host=description;
            printf("WebView2 reached %s\n",utf8(description).c_str());
            success=true;
        }
        if(e==Event::Closed)closed=true;
        if(e==Event::Cleared)cleared=true;
        if(e==Event::Error){failed=true;printf("WebView2 error %s\n",utf8(description).c_str());}
    });
    auto until=[&](auto done){
        auto deadline=now()+23;
        while(!failed&&!done()&&now()<deadline){
            MsgWaitForMultipleObjectsEx(0,nullptr,400,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
            MSG m{};
            while(PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessageW(&m);}
        }
        require(!failed&&done(),"WebView2 operation incomplete");
    };
    site.show(L"https://music.youtube.com/",false);
    until([&]{return success;});
    require(host==L"music.youtube.com"||host==L"consent.youtube.com","Unexpected website origin");
    puts("YouTube Music navigation succeeded inside isolated WebView2");
    site.close();require(closed,"Window stayed open");closed=success=false;
    site.signIn(false);until([&]{return success;});
    auto first=site.profile();
    require(first.starts_with(L"pm_"),"No isolated sign-in profile");
    require(host==L"accounts.google.com"||host==L"consent.google.com"||host==L"consent.youtube.com",
            "Sign-in did not reach the official Google account page");
    require(site.activate(),"Sign-in window disappeared");
    puts("The website sign-in page opened without entering credentials");
    site.close();require(closed,"Window stayed open");closed=success=false;
    site.signIn(false);until([&]{return success;});
    require(site.profile()!=first,"Add account reused the previous sign-in");
    site.close();closed=false;
    site.clear();until([&]{return closed&&cleared;});
    require(!fs::exists(dir/L"google.dat"),"Website created a native grant");
    puts("Website data cleared, controller closed, no native grant");
}
}
int wmain(int argc,wchar_t** argv){
    if(FAILED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED)))return 2;
    int code=0;
    try{verify();if(argc==2&&View(argv[1])==L"--live")live();}
    catch(const std::exception& e){puts(e.what());code=1;}
    CoUninitialize();return code;
}
