// SPDX-License-Identifier: GPL-3.0-only
// Included inside pm::plugins after explicit registration in the host.
struct TitlebarExample {};
template<> struct Native<TitlebarExample> {
    static constexpr auto id="native-titlebar";
    static void views(App& app,const Entry& entry,views::Document& doc){
        using namespace pm::plugins::views;
        auto side=entry.option(entry.installed.options.front())=="Left"?Edge::Leading:Edge::Trailing;
        const bool muted=app.muted;
        const auto level=int(std::round(100*app.volume));
        doc.titlebar().reserve({"volume",muted?L"Unmute":L"Mute",side,108,36,10,
            [level,muted](Paint& p){
                auto r=p.rect.inset(1.5f*p.press);
                auto color=p.theme.accent;
                p.canvas.box(r,10,color.alpha(.13f+.10f*p.hover));
                auto symbol=muted?ic::volume_off:ic::volume_up;
                auto icon=r.w<74?r:Rect{r.x+4,r.y,30,r.h};
                p.canvas.icon(symbol,icon,18,color,true);
                if(r.w>=74)p.canvas.text(muted?L"Off":std::to_wstring(level)+L"%",
                    {r.x+32,r.y,r.w-36,r.h},13,p.theme.ink,620,Mid);
            }});
        if(doc.querySelector("window.apple")&&doc.region("sidebar").bounds.w>=150){
            Style home;
            home.text=L"Listen now";
            home.radius=7;
            doc.style("#sidebar > button.home",std::move(home));
        }
    }
    static void activate(App& app,const Entry&,std::string_view slot){
        if(slot=="volume")app.action(A::Mute);
    }
};
