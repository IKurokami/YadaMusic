// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "plugins/market.h"
#include "../../plugins/sdk/yada_mix_settings.h"

namespace pm {
namespace smartMix {
// A slice can finish after a toggle. Pin the implementing module until the
// selection has been released by the DLL that allocated it.
struct Selection {
    std::shared_ptr<YadaSelectionV1> handle;
    Selection(std::shared_ptr<plugins::Module> module,const Spec& spec):
        handle(new YadaSelectionV1{},[module](YadaSelectionV1* p){
            if(p->context)p->release(p->context);
            delete p;
        }){
        YadaMixRuleV1 rules[maxRules]{};
        if(spec.rules.size()>maxRules)return;
        for(size_t i=0;i<spec.rules.size();++i)rules[i]={spec.rules[i].kind,spec.rules[i].value.c_str()};
        module->mix(rules,uint32_t(spec.rules.size()),spec.any,spec.order,spec.limit,handle.get());
    }
    bool consider(const YadaMixSongV1& song,int64_t now,size_t row){
        return handle->consider(handle->context,&song,now,row)!=0;
    }
    Ids finish()const{
        Ids ids(limits[std::size(limits)-1]);
        auto count=handle->finish(handle->context,ids.data(),uint32_t(ids.size()));
        ids.resize(std::min<size_t>(count,ids.size()));
        return ids;
    }
};
}
namespace sm=smartMix;
namespace smartMix {
constexpr auto id="native-smart-mix";
enum Command {Manager=1,EditCurrent,Changed,New,CancelEdit,Save,Delete,ConfirmDelete,
    AddRule,Match,Sort,Limit,PreviewPlay,Dismiss,
    Template=20,RemoveRule=30,FieldMenu=40,Select=60,Edit=100,Play=120,ViewMix=140};
inline int yearNow(){SYSTEMTIME t{};GetLocalTime(&t);return t.wYear;}
}
struct App::SmartMix {
    std::vector<sm::Spec> saved;
    sm::Spec draft;
    MixHistory facts;
    std::vector<Ids> results;
    Ids preview;
    bool editing{},deleting{},loading{},dirty=true,scanning{},failed{};
    uint64_t generation{};
    int year{},menu{},chosen{},cursor{};
    bool reveal{};
    int64_t minute{};
    std::vector<Str> choices;
    Str error;
    unsigned nextId=1;
    void refresh(){dirty=true;++generation;}
    void begin(sm::Spec s){
        draft=std::move(s);editing=true;deleting=false;error.clear();preview.clear();refresh();
    }
};
void App::smartChanged(){
    if(!extensions.module(sm::id)){
        if(smart){smart.reset();libraryDirty=true;}
        for(auto& page:backstack)if(page.smartId)page=Destination{Page::Playlists,Tab::Songs};
        return;
    }
    auto e=extensions.find(sm::id);
    if(smart){smart->refresh();return;}
    smart=std::make_shared<SmartMix>();
    try{smart->saved=sm::decode(e->data);}
    catch(...){smart->failed=true;smart->error=L"Could not read your saved mixes.";return;}
    for(auto& s:smart->saved)smart->nextId=std::max(smart->nextId,s.id+1);
    smartActivity({},false);
}
void App::smartInvalidate(){if(smart)smart->refresh();}
void App::smartActivity(Ids ids,bool played){
    auto m=smart;
    if(!m||m->failed)return;
    SYSTEMTIME t{};GetLocalTime(&t);
    if(ids.empty()){
        m->year=t.wYear;m->loading=true;m->refresh();
        auto year=m->year;
        files.enqueue([this,m,year]{
            try{
                auto data=store.mixHistory(year);
                post([this,m,year,data=std::move(data)]()mutable{
                    if(smart!=m||m->year!=year)return;
                    m->facts=std::move(data);m->loading=false;m->refresh();request();
                });
            }catch(...){post([this,m]{m->loading=false;m->error=L"Could not load listening counts.";request();});}
        });
        return;
    }
    if(played){
        if(together.temporary.contains(ids.front()))return;
#if YADA_FULL
        if(pulse.session.contains(ids.front()))return;
#endif
    }
    bool night=played&&(t.wHour>=22||t.wHour<6);
    int64_t stamp=played?0:std::time(nullptr);
    auto year=played?int(t.wYear):0;
    files.enqueue([this,m,ids=std::move(ids),year,night,stamp]{
        try{
            store.recordMix(ids,year,stamp,night);
            if(night||stamp)post([this,m,ids,night,stamp]{
                if(m!=smart)return;
                for(auto id:ids){
                    auto& a=m->facts[id];
                    if(night)++a.nights;
                    else if(!a.added)a.added=stamp;
                }
                m->refresh();request();
            });
        }catch(...){post([this,m]{m->error=L"Could not update Smart Mix history.";request();});}
    });
}
void App::smartTick(){
    auto m=smart;
    if(!m||m->failed||m->loading)return;
    bool manager=dest.page==Page::Plugins&&extensions.selected==sm::id&&extensions.section==plugins::Preferences;
    if(!manager&&dest.page!=Page::Playlists&&!dest.smartId)return;
    int64_t stamp=std::time(nullptr);
    if(m->minute!=stamp/60){
        m->minute=stamp/60;
        if(sm::yearNow()!=m->year){smartActivity({},false);return;}
        m->refresh();
    }
    if(m->scanning||!m->dirty)return;
    m->dirty=false;
    auto module=extensions.module(sm::id);
    if(!module||!module->mix)return;
    std::vector<sm::Selection> jobs;
    for(auto& s:m->saved)jobs.emplace_back(module,s);
    bool trial=m->editing&&m->draft.valid();
    if(trial)jobs.emplace_back(module,m->draft);
    else m->preview.clear();
    if(jobs.empty()){m->results.clear();return;}
    if(std::ranges::any_of(jobs,[](auto& job){return !job.handle->context;})){
        m->failed=true;m->error=L"Smart Mix could not initialize the rules.";return;
    }
    m->scanning=true;
    collectInSlices([this,m,jobs=std::move(jobs),i=size_t{},stamp,trial,version=m->generation]()mutable{
        if(m!=smart||version!=m->generation){
            m->scanning=false;request();return false;
        }
        auto last=std::min(all.size(),i+std::max<size_t>(4,128/jobs.size()));
        for(;i<last;++i)if(auto t=song(all[i])){
            auto it=m->facts.find(t->id);
            auto stats=it==m->facts.end()?MixActivity{}:it->second;
            YadaMixSongV1 row{t->id,t->last,stats.added,t->plays,stats.nights,stats.priorYear,t->liked,
                              t->artist.c_str(),t->genre.c_str(),t->album.c_str(),t->title.c_str()};
            for(auto& job:jobs)if(!job.consider(row,stamp,i)){
                m->failed=true;m->scanning=false;m->error=L"Smart Mix scan failed.";return false;
            }
        }
        if(i<all.size())return true;
        if(trial){m->preview=jobs.back().finish();jobs.pop_back();}
        m->results.clear();
        for(auto& job:jobs)m->results.push_back(job.finish());
        m->scanning=false;
        if(dest.page==Page::Playlists||dest.smartId)libraryDirty=true;
        request();return false;
    });
}
void App::smartGroups(){
    for(size_t i=0;i<smart->saved.size();++i){
        auto& s=smart->saved[i];
        groups.push_back({s.name,i<smart->results.size()?smart->results[i]:Ids{},s.id});
    }
}
void App::smartCollection(){
    if(!smart)return;
    for(size_t i=0;i<smart->saved.size();++i){
        auto& s=smart->saved[i];
        if(s.id!=dest.smartId)continue;
        dest.title=s.name;
        if(i<smart->results.size())selectLibrary(Page::Collection,smart->results[i]);
        return;
    }
}
Str& App::smartField(int index){
    auto& d=smart->draft;
    if(index==150)return d.name;
    if(size_t(index-151)<d.rules.size())return d.rules[index-151].value;
    return input;
}
void App::smartAction(int cmd){
    auto m=smart;
    if(!m||extensions.busy||m->failed)return;
    auto& d=m->draft;
    if(cmd<0&&dialog()==Dialog::MixChoice&&!m->choices.empty()){
        int last=int(m->choices.size())-1;
        if(-cmd==VK_RETURN){smartAction(sm::Select+m->cursor);return;}
        if(-cmd==VK_HOME)m->cursor=0;
        else if(-cmd==VK_END)m->cursor=last;
        else m->cursor=std::clamp(m->cursor+(-cmd==VK_DOWN?1:-1),0,last);
        m->reveal=true;keyboard=true;request();return;
    }
    if(cmd==sm::Manager||cmd==sm::EditCurrent){
        auto it=std::ranges::find(m->saved,dest.smartId,&sm::Spec::id);
        m->editing=false;
        if(cmd==sm::EditCurrent&&it!=m->saved.end())m->begin(*it);
        extensions.selected=sm::id;extensions.section=plugins::Preferences;extensions.confirm=plugins::Cancel;
        settingsQuery.clear();go(Page::Plugins);request();return;
    }
    if(dest.page!=Page::Plugins||extensions.selected!=sm::id||extensions.section!=plugins::Preferences)return;
    if((cmd>=sm::Template&&cmd<sm::Template+5)||cmd==sm::New){
        m->begin(sm::preset(cmd-sm::Template));scroll.jump(0);
    }else if(cmd>=sm::Edit&&cmd<sm::ViewMix+16){
        size_t i=(cmd-sm::Edit)%20;
        if(i>=m->saved.size())return;
        if(cmd>=sm::ViewMix){
            auto& s=m->saved[i];
            Destination next{Page::Collection,Tab::Songs,s.name};next.smartId=s.id;
            open(std::move(next));return;
        }
        if(cmd>=sm::Play){
            if(i<m->results.size()&&!m->results[i].empty()&&!together.guest()&&!pulse.active())start(m->results[i]);
            return;
        }
        m->begin(m->saved[i]);scroll.jump(0);
    }else if(!m->editing)return;
    else if(cmd==sm::Changed){m->error.clear();m->deleting=false;m->refresh();}
    else if(cmd==sm::CancelEdit){
        m->editing=false;m->error.clear();m->refresh();scroll.jump(0);
    }else if(cmd==sm::Delete){m->deleting=true;}
    else if(cmd==sm::Dismiss){m->deleting=false;}
    else if(cmd==sm::PreviewPlay){
        if(!m->scanning&&!m->dirty&&!m->preview.empty()&&!together.guest()&&!pulse.active())start(m->preview);
    }else if(cmd==sm::Save||cmd==sm::ConfirmDelete){
        if(cfg.preview||extensions.safe)return;
        auto next=m->saved;
        auto it=std::ranges::find(next,d.id,&sm::Spec::id);
        bool removing=cmd==sm::ConfirmDelete;
        if(removing){
            if(!m->deleting||it==next.end())return;
            next.erase(it);
        }else{
            d.name=trim(d.name);
            if(!d.valid()){m->error=L"Check the mix name and all rule values.";request();return;}
            for(auto& s:next)if(s.id!=d.id&&lower(s.name)==lower(d.name)){
                m->error=L"Choose a different mix name.";request();return;
            }
            if(it==next.end()){
                if(next.size()>=sm::maxLists){m->error=L"Limit reached. Remove a mix before adding another.";request();return;}
                next.push_back(d);next.back().id=m->nextId;
            }else *it=d;
        }
        auto copy=extensions;
        auto data=sm::encode(next);
        if(data.size()>65536){messageError(L"Mix settings are too large.");return;}
        copy.find(sm::id)->data=data;
        extensions.busy=true;
        files.enqueue([this,m,next=std::move(next),copy=std::move(copy),data=std::move(data),removing]()mutable{
            try{
                auto state=copy.snapshot();
                if(state.size()>10*plugins::catalogLimit)throw std::runtime_error("Plugin profile too large");
                plugins::save(cfg.root/L"plugins.json",state);
                post([this,m,next=std::move(next),data=std::move(data),removing]()mutable{
                    extensions.busy=false;
                    if(m!=smart)return;
                    extensions.find(sm::id)->data=std::move(data);
                    if(next.size()>m->saved.size())++m->nextId;
                    m->saved=std::move(next);m->results.clear();m->editing=false;m->deleting=false;
                    m->error.clear();m->refresh();libraryDirty=true;
                    if(removing){
                        for(auto& page:backstack)if(page.smartId&&std::ranges::find(m->saved,page.smartId,&sm::Spec::id)==m->saved.end())
                            page=Destination{Page::Playlists,Tab::Songs};
                    }
                    if(dest.page==Page::Plugins&&extensions.selected==sm::id)scroll.jump(0);
                    showToast(removing?L"Mix deleted":L"Smart Mix saved to Playlists");request();
                });
            }catch(...){post([this]{extensions.busy=false;messageError(L"Could not save Smart Mix.");});}
        });
    }else if(cmd==sm::AddRule&&d.rules.size()<sm::maxRules){
        d.rules.push_back(sm::initial(sm::Plays));m->refresh();
    }else if(cmd>=sm::RemoveRule&&size_t(cmd-sm::RemoveRule)<d.rules.size()&&d.rules.size()>1){
        d.rules.erase(d.rules.begin()+cmd-sm::RemoveRule);m->refresh();
    }else if(cmd==sm::Match||cmd==sm::Sort||cmd==sm::Limit||
             (cmd>=sm::FieldMenu&&size_t(cmd-sm::FieldMenu)<d.rules.size())){
        m->menu=cmd;m->choices.clear();
        auto fill=[&](auto& labels,int chosen){
            for(auto text:labels)m->choices.emplace_back(text);
            m->chosen=chosen;
        };
        if(cmd==sm::Match)fill(sm::modes,d.any);
        else if(cmd==sm::Sort)fill(sm::orders,d.order);
        else if(cmd==sm::Limit){
            for(auto n:sm::limits)m->choices.push_back(std::to_wstring(n)+L" songs");
            m->chosen=d.limit;
        }else fill(sm::fields,d.rules[cmd-sm::FieldMenu].kind);
        m->cursor=m->chosen;m->reveal=false;
        show(Dialog::MixChoice);return;
    }else if(cmd>=sm::Select&&size_t(cmd-sm::Select)<m->choices.size()&&dialog()==Dialog::MixChoice){
        int v=cmd-sm::Select;
        if(m->menu==sm::Match)d.any=bool(v);
        else if(m->menu==sm::Sort)d.order=v;
        else if(m->menu==sm::Limit)d.limit=v;
        else if(size_t(m->menu-sm::FieldMenu)<d.rules.size()&&m->chosen!=v)d.rules[m->menu-sm::FieldMenu]=sm::initial(v);
        hide(true);m->refresh();
    }
    request();
}

void App::smartMenu(DialogLayer& layer,bool activePanel){
    if(!smart)return;
    auto& m=*smart;
    const bool apple=canvas.bigSur;
    const float gap=6,step=apple?34.f:44.f;
    const float u=layer.reveal.unit(),radius=apple?12.f:15.f;
    auto anchor=layer.source;
    float width=std::min(canvas.w()-32,std::clamp(anchor.w,245.f,345.f));
    float height=std::min({canvas.h()-32,step*int(m.choices.size())+gap*2,step*9+gap*2});
    float x=std::clamp(anchor.x,16.f,canvas.w()-width-16);
    float y=anchor.b()+5;
    if(apple)y=anchor.cy()-step*(m.chosen+.5f)-gap;
    else if(y+height>canvas.h()-16&&anchor.y>canvas.h()/2)y=anchor.y-height-5;
    y=std::clamp(y,16.f,canvas.h()-height-16);
    Rect menu{x,y+(1-u)*6,width,height};
    if(activePanel)popup=menu;
    for(int i=4;i>0;--i)canvas.box(menu.inset(-2.f*i).move(0,i*1.f),radius+i*2,Color::rgb(0).alpha(.045f*u));
    canvas.mask(menu,radius,u);
    canvas.box(menu,radius,apple?theme.surface:mix(theme.surface,theme.tint,.32f));
    auto view=menu.inset(gap);
    auto saved=hitClip;hitClip=view;
    if(activePanel)menuList=view;
    auto& list=layer.scroll;
    bool opening=!list.maximum();
    list.bounds(std::max(0.f,step*m.choices.size()-view.h),view.h,reduce);
    if(opening&&list.maximum()>0)list.jump(std::max(0.f,(m.chosen+.5f)*step-view.h*.5f));
    if(activePanel&&std::exchange(m.reveal,false)){
        auto offset=std::clamp(list.get(),(m.cursor+1)*step-view.h,m.cursor*step);
        list.jump(std::clamp(offset,0.f,float(list.maximum())));
    }
    canvas.clip(view);
    for(int i=0;i<int(m.choices.size());++i){
        Rect row{view.x,view.y+i*step-list.get(),view.w-4,step};
        if(row.intersect(view).h<=0)continue;
        auto& n=node({A::Plugin,plugins::Smart,sm::Select+i},row,m.choices[i],i==m.chosen);
        auto fg=i==m.chosen?theme.onTint:theme.ink;
        if(i==m.chosen)canvas.box(row,7,theme.tint);
        state(n,row,7,fg);
        if(keyboard&&i==m.cursor)canvas.box(row.inset(1),7,theme.accent,1.5f);
        if(i==m.chosen)canvas.icon(ic::check,{row.x+2,row.y,26,step},17,fg);
        canvas.text(m.choices[i],{row.x+30,row.y,row.w-35,step},14,fg,i==m.chosen?670:500);
    }
    if(auto thumb=scrollThumb(list,view.h,view.h,23.f,14.f);thumb.max>0)
        canvas.box({view.r()-3,view.y+thumb.offset,3,thumb.size},2,theme.sub.alpha(.5f));
    canvas.unclip();hitClip=saved;canvas.unmask();
    canvas.box(menu,radius,theme.ink.alpha(.12f*u),1);
}
void App::smartRender(float x,float& y,float w,plugins::Entry& e){
    auto act=[](int k){return Action{A::Plugin,plugins::Smart,k};};
    const bool apple=canvas.bigSur;
    const float radius=apple?11.f:22.f;
    const auto accent=apple?Color::rgb(dark?0x69abff:0x006ada):theme.accent;
    auto text=[&](View s,Rect r,float size,int weight,Color color){canvas.text(s,r,size,color,weight);};
    auto note=[&](View s,Color color){
        float h=std::max(22.f,canvas.wrappedHeight(s,w,160,13,510,Left,0,0));
        canvas.text(s,{x,y,w,h},13,color,510,Left,0,true);y+=h+8;
    };
    auto remove=[&]{
        y+=12;
        pill({A::Plugin,plugins::Remove},{x,y,175,36},0,L"Uninstall Smart Mix",{},theme.red,false,13);y+=42;
    };
    y+=10;
    if(!smart||!e.active()){
        note(L"Enable the plugin to create mixes and resume updates.",theme.sub);remove();return;
    }
    auto& m=*smart;
    if(!m.error.empty())note(m.error,theme.red);
    if(m.failed){remove();return;}
    auto busy=m.scanning||m.loading||m.dirty;
    auto playButton=[&](int cmd,Rect r,View label,bool available){
        auto& n=button(act(cmd),r,ic::play_arrow,label,available?theme.accent:theme.muted,
                       available?theme.onAccent:theme.sub,21,99,true);
        n.disabled=!available||extensions.busy||together.guest()||pulse.active();
    };
    if(!m.editing){
        text(L"Your mixes",{x,y,w-150,38},19,710,theme.ink);
        pill(act(sm::New),{x+w-128,y,128,37},ic::add,L"New mix",theme.accent,theme.onAccent,true);
        y+=49;
        if(m.saved.empty()){
            note(L"Choose a starting point or build a mix. Saved mixes update automatically in Playlists.",theme.sub);
        }
        for(int i=0;i<int(m.saved.size());++i){
            auto& s=m.saved[i];
            const Ids* ids=i<int(m.results.size())?&m.results[i]:nullptr;
            Rect r{x,y,w,70};
            canvas.box(r,radius,theme.low);
            Rect link{x,y,w-108,70};
            auto& n=node(act(sm::ViewMix+i),link,s.name);
            state(n,link,radius,theme.ink);
            auto logo=Rect{x+11,y+10,50,50};
            if(ids&&!ids->empty())cover(ids->front(),logo,9,false,true);
            else{
                canvas.gradient(logo,10,Color::rgb(0x8879fb),Color::rgb(0x4527b5),true);
                canvas.icon(ic::tune,logo,31,Color::rgb(0xffffff));
            }
            text(s.name,{x+74,y+10,w-186,25},16,680,theme.ink);
            auto status=busy||!ids?Str(L"Updating…"):std::format(L"{} {}  ·  {}",ids->size(),ids->size()==1?L"song":L"songs",sm::orders[s.order]);
            text(status,{x+74,y+35,w-186,21},13,500,theme.sub);
            button(act(sm::Edit+i),{r.r()-101,y+14,42,42},ic::edit,L"Edit "+s.name,{},accent,20);
            playButton(sm::Play+i,{r.r()-52,y+15,40,40},L"Play "+s.name,!busy&&ids&&!ids->empty());
            y+=78;
        }
        y+=9;
        text(L"Start with a template",{x,y,w,32},17,675,theme.ink);
        y+=40;
        const int cols=w>=940?5:w>=670?3:w>=365?2:1;
        float cell=(w-12*(cols-1))/cols;
        constexpr uint32_t top[]={0xef6484,0x6a61c5,0x13a78b,0xff8950,0x4383de};
        constexpr uint32_t bottom[]={0x9a1849,0x281866,0x006052,0xa0331c,0x293493};
        constexpr wchar_t glyphs[]={ic::favorite,ic::bedtime,ic::playlist_add,ic::repeat,ic::history};
        for(int i=0;i<5;++i){
            Rect tile{x+(i%cols)*(cell+12),y+(i/cols)*139,cell,127};
            auto& n=node(act(sm::Template+i),tile,sm::templates[i]);
            auto area=tile.inset(2*n.press.unit()).move(0,reduce?0:-3*n.hover.unit());
            auto white=Color::rgb(0xffffff);
            canvas.gradient(area,radius,Color::rgb(top[i]),Color::rgb(bottom[i]),true);
            canvas.mask(area,radius);
            for(int j=0;j<20;++j){
                float phase=.46f*j+i+.8f*n.hover.unit();
                float height=8+36*std::abs(std::sin(phase)*std::cos(.31f*j+i));
                canvas.box({area.r()-j*6-3,area.y+32-height/2,3,height},1.5f,white.alpha(.14f+.008f*(20-j)));
            }
            canvas.icon(glyphs[i],{area.x+11,area.y+12,36,36},29,white,true);
            text(sm::templates[i],{area.x+15,area.b()-61,area.w-22,28},18,740,white);
            text(sm::hints[i],{area.x+15,area.b()-34,area.w-20,22},12.5f,550,white.alpha(.92f));
            canvas.unmask();
        }
        y+=139*((5+cols-1)/cols)+4;
        note(L"Import dates, night plays (10 PM–6 AM) and yearly counts are recorded locally while Smart Mix is enabled.",theme.sub);
        remove();return;
    }
    auto& d=m.draft;
    auto field=[&](int index,Rect r,View hint){
        auto& value=smartField(index);
        auto& n=node({A::Field,Id(index)},r,hint);n.edit=true;
        bool on=typing&&!modal&&!searchFocus&&editIndex==index;
        canvas.box(r,apple?7.f:10.f,theme.surface);
        canvas.box(r,apple?7.f:10.f,on?accent:theme.ink.alpha(.2f),on?1.8f:1);
        auto box=r.inset(9);
        if(value.empty())text(hint,box,14,495,theme.sub);
        if(on){focus=n.key;editText(box,value,theme.ink,accent);}
        else text(value,box,15,570,theme.ink);
    };
    auto select=[&](int cmd,Rect r,View value,View label){
        auto& n=node(act(cmd),r,Str(label)+L", "+Str(value));
        bool shown=dialog()==Dialog::MixChoice&&m.menu==cmd;
        canvas.box(r,apple?7.f:8.f,apple?theme.surface:theme.low);
        canvas.box(r,apple?7.f:8.f,shown?accent:theme.ink.alpha(apple?.12f:.34f),shown?1.7f:1);
        state(n,r,8,accent);
        text(value,{r.x+11,r.y,r.w-44,r.h},14,540,theme.ink);
        Rect iconRect{r.r()-31,r.cy()-11,22,22};
        if(apple){
            canvas.box(iconRect,5,Color::rgb(0x007aff));
            for(int dir:{-1,1})for(int side:{-1,1}){
                float cy=iconRect.cy()+dir*3.f;
                canvas.line(iconRect.cx()+3.5f*side,cy-dir,iconRect.cx(),cy+dir*2,1.55f,Color::rgb(0xffffff));
            }
        }else canvas.rotatingIcon(ic::expand_more,iconRect,23,theme.sub,shown?180.f:0.f);
    };
    const bool split=w>=835;
    const float fullWidth=w;
    const float pad=w<510?12.f:18.f;
    const float column=split?std::round(.625f*w):w;
    const float inner=column-2*pad;
    const float left=x+pad;
    const bool compact=inner<400;
    const float pitch=apple?50.f:55.f;
    text(d.id?L"Edit mix":L"New mix",{x,y,w-212,38},18,700,theme.ink);
    pill(act(sm::CancelEdit),{x+w-193,y,85,37},0,L"Cancel",theme.low,accent);
    pill(act(sm::Save),{x+w-101,y,101,37},ic::check,L"Save",theme.accent,theme.onAccent,true);
    y+=50;
    float extra=0;
    if(compact)for(auto& rule:d.rules)if(sm::numeric(rule.kind)||sm::textField(rule.kind))extra+=pitch;
    float block=114+pitch*(d.rules.size()+1)+extra;
    const float panelTop=y;
    canvas.box({x,y,column,block},radius,theme.low);
    y+=14;
    field(150,{left,y,inner,40},L"Mix name");
    y+=49;
    text(L"Match",{left,y,76,38},14,620,theme.ink);
    select(sm::Match,{left+76,y,std::min(174.f,inner-76),38},sm::modes[d.any],L"Match");
    y+=pitch;
    for(int i=0;i<int(d.rules.size());++i){
        auto& r=d.rules[i];
        bool value=sm::numeric(r.kind)||sm::textField(r.kind);
        float usable=inner-(d.rules.size()>1?44:0);
        float width=value&&!compact?std::min(usable*.60f,345.f):usable;
        select(sm::FieldMenu+i,{left,y,width,40},sm::fields[r.kind],L"Rule "+std::to_wstring(i+1));
        if(d.rules.size()>1)button(act(sm::RemoveRule+i),{left+inner-38,y,38,40},ic::close,L"Remove rule "+std::to_wstring(i+1),{},theme.sub,19);
        if(value){
            if(compact)y+=pitch;
            float valueX=compact?left:left+width+10;
            float space=left+usable-valueX;
            if(sm::days(r.kind)){space-=49;text(L"days",{valueX+space+9,y,42,40},14,550,theme.sub);}
            field(151+i,{valueX,y,space,40},sm::textField(r.kind)?L"Enter text":L"Number");
        }
        y+=pitch;
    }
    if(d.rules.size()<sm::maxRules)pill(act(sm::AddRule),{left,y,118,35},ic::add,L"Add rule",theme.surface,accent);
    y+=67;
    float sortW=inner-std::min(144.f,inner*.39f)-12;
    text(L"Sort by",{left,y,sortW,23},13,600,theme.sub);
    text(L"Limit",{left+sortW+12,y,inner-sortW-12,23},13,600,theme.sub);y+=27;
    select(sm::Sort,{left,y,sortW,40},sm::orders[d.order],L"Sort by");
    select(sm::Limit,{left+sortW+12,y,inner-sortW-12,40},std::to_wstring(sm::limits[d.limit])+L" songs",L"Limit");
    y+=60;
    const float builderEnd=y;
    if(split){
        x+=column+20;w=fullWidth-column-20;
        y=panelTop;
        canvas.box({x,y,w,block+87},radius,theme.low);
        x+=pad;w-=2*pad;y+=14;
    }
    if(!d.valid())note(L"Use a name of 1–48 characters, text of 1–64 characters and positive numbers up to 99999. A maximum play count can be zero.",theme.red);
    else{
        Str count=busy?L"Updating…":std::format(L"{} {}",m.preview.size(),m.preview.size()==1?L"song":L"songs");
        text(L"Preview  ·  "+count,{x,y,w-52,38},16,690,theme.ink);
        playButton(sm::PreviewPlay,{x+w-40,y,38,38},L"Play preview",!busy&&!m.preview.empty());
        y+=45;
        if(!busy&&m.preview.empty()){
            if(split){
                auto emblem=Rect{x,y+24,w,61};
                canvas.icon(ic::playlist_add,emblem,46,theme.sub.alpha(.72f));
                canvas.text(L"No matches yet",{x,emblem.b()+4,w,26},17,theme.ink,640,Mid);
                canvas.text(L"Save this mix to include future matches automatically.",{x+9,emblem.b()+30,w-18,55},14,theme.sub,485,Mid,0,true);
            }else note(L"No matches yet. Save this mix to include future matches automatically.",theme.sub);
        }
        if(!busy)for(int j=0;j<std::min(4,int(m.preview.size()));++j)if(auto t=song(m.preview[j])){
            cover(t->id,{x+2,y+4,38,38},6,false,true);
            text(t->title,{x+51,y+1,w-58,24},14.5f,630,theme.ink);
            text(t->artist,{x+51,y+23,w-58,20},13,490,theme.sub);y+=47;
        }
    }
    if(split){y=std::max(y,builderEnd);x=left-pad;w=fullWidth;}
    if(d.id){
        y+=10;
        if(m.deleting){
            pill(act(sm::ConfirmDelete),{x,y,160,37},0,L"Confirm deletion",theme.low,theme.red);
            pill(act(sm::Dismiss),{x+170,y,90,37},0,L"Keep",theme.low,accent);
        }else pill(act(sm::Delete),{x,y,126,37},ic::delete_,L"Delete mix",{},theme.red);
        y+=46;
    }
}

}
