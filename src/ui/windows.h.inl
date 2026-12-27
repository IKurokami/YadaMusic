#pragma once
#include "ui/app.h"
namespace pm {
struct MediaKeys {
    struct Impl;
    std::unique_ptr<Impl> impl;
    MediaKeys(HWND,UINT);
    ~MediaKeys();
    struct Info {
        Id id{};
        Str title,artist,album;
        std::shared_ptr<const std::string> cover;
        bool operator==(const Info&)const=default;
    };
    void update(Info,bool,double,double,double);
};
struct Accessibility {
    struct Data;
    std::shared_ptr<Data> data;
    static constexpr UINT command=WM_APP+33;
    Accessibility(HWND);
    ~Accessibility();
    LRESULT get(WPARAM,LPARAM);
    void sync(const UI& ui,float scale);
    void apply(UI& ui,WPARAM,LPARAM);
};
}
