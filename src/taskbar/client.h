// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <windows.h>
#include <memory>
#include <string>
#include <array>

namespace pm::taskbar {
struct Lift;
inline constexpr UINT message=WM_APP+55;
enum Command : WPARAM { Status,Open,Previous,Toggle,Next,Menu,Hover };
struct Anchor {
    RECT bounds{};
    unsigned dpi{};
    bool vertical{},inside{},lost{};
    unsigned slot{};
    // Stable across layout notifications, new on a physical pointer entry.
    unsigned long long visit{};
};
struct HoverGate {
    unsigned long long ignored{};
    bool menu{};
    void dismiss(const Anchor& cursor){
        ignored=cursor.inside?cursor.visit:0;
    }
    bool permits(const Anchor& cursor)const{
        return !menu&&cursor.inside&&(!ignored||cursor.visit!=ignored);
    }
};
struct Song {
    std::wstring title,artist;
    std::shared_ptr<const std::string> cover;
    bool playing{};
    bool reduce{};
    std::array<unsigned,4> transport{};
    bool bigSur{};
    bool operator==(const Song&)const=default;
};
class Client {
    struct Worker;
    std::unique_ptr<Worker> worker;
public:
    Client();
    ~Client();
    Client(const Client&)=delete;
    void enable(HWND owner,bool on) noexcept;
    void publish(Song song);
    void expand(const Lift& lift);
    void reconnect();
    bool visible()const;
    Anchor anchor(bool click=false)const;
    const wchar_t* status()const;
};
}
