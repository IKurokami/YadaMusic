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
};
struct Song {
    std::wstring title,artist;
    std::shared_ptr<const std::string> cover;
    bool playing{};
    bool reduce{};
    std::array<unsigned,4> transport{};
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
    Anchor anchor()const;
    const wchar_t* status()const;
};
}
