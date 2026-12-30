// SPDX-License-Identifier: GPL-3.0-only
// No C++ types or ownership cross the module boundary.
struct DynamicTag {};
template<> struct Native<DynamicTag> {
    static constexpr std::string_view pages[]={"home","library","liked","playlists","history","settings","lyrics",
        "queue","search","collection","daily","stats","bookmarks","radio","duplicates","music","accounts","remix","osu","plugins"};
    static_assert(std::size(pages)==size_t(Page::Plugins)+1);
    App& app;
    Entry& entry;
    views::Document* doc{};
    views::Paint* paint{};
    std::string_view event;
    std::vector<PanelItem>* panel{};
    struct Job {
        std::shared_ptr<Module> module;
        HWND window;
        YadaJobV1 callback;
        void* data;
        static void CALLBACK run(PTP_CALLBACK_INSTANCE,void* raw){
            std::unique_ptr<Job> self(static_cast<Job*>(raw));
            auto wake=[](void* h){PostMessageW(static_cast<HWND>(h),WM_APP+173,0,0);};
            try{self->callback(self->data,wake,self->window);}catch(...){}
        }
    };

    std::string query(std::string_view key){
        if(key=="panel.ui")return "2";
        if(key.starts_with("theme.")){
            auto argb=[](Color color){
                auto byte=[](float c){return uint32_t(std::lround(std::clamp(c,0.f,1.f)*255));};
                return std::to_string((byte(color.a)<<24)|(byte(color.r)<<16)|(byte(color.g)<<8)|byte(color.b));
            };
            if(key=="theme.ink")return argb(app.theme.ink);
            if(key=="theme.sub")return argb(app.theme.sub);
            if(key=="theme.accent")return argb(app.theme.accent);
            if(key=="theme.onAccent")return argb(app.theme.onAccent);
            if(key=="theme.surface")return argb(app.theme.surface);
            if(key=="theme.background")return argb(app.theme.bg);
        }
        if(paint&&key=="width")return std::to_string(paint->rect.w);
        if(paint&&key=="height")return std::to_string(paint->rect.h);
        if(paint&&key=="hover")return std::to_string(paint->hover);
        if(paint&&key=="press")return std::to_string(paint->press);
        if(key=="panel")return app.dest.page==Page::Plugins&&app.extensions.section==Panel&&
            app.extensions.selected==entry.installed.id?"1":"0";
        if(key=="offline")return GetEnvironmentVariableW(L"YADAMUSIC_OFFLINE",nullptr,0)?"1":"0";
        if(key=="page")return std::string(pages[size_t(app.dest.page)]);
        if(key=="layout")return app.canvas.bigSur?"apple":"material";
        if(key=="dark")return app.dark?"1":"0";
        if(key=="reduced")return app.reduce?"1":"0";
        if(key=="playing")return app.playing?"1":"0";
        if(key=="muted")return app.muted?"1":"0";
        if(key=="volume")return std::to_string(app.volume);
        if(key=="position")return std::to_string(app.position);
        if(key=="duration")return std::to_string(app.length);
        if(key=="directory")return utf8(entry.module->directory.wstring());
        if(key.starts_with("setting.")){
            for(auto& o:entry.installed.options)if(o.key==key.substr(8))return entry.option(o);
        }
        if(key.starts_with("track."))if(auto it=app.tracks.find(app.current);it!=app.tracks.end()){
            auto& t=it->second;
            if(key=="track.title")return utf8(t.title);
            if(key=="track.artist")return utf8(t.artist);
            if(key=="track.album")return utf8(t.album);
            if(key=="track.videoId"&&t.music())return utf8(t.path.substr(4));
            if(key=="track.cover"&&t.music()&&t.links().image.starts_with(L"https://"))
                return utf8(artworkVariant(t.links().image,384));
            if(key=="track.artwork"&&t.music()&&t.links().image.starts_with(L"https://"))return utf8(t.links().image);
            if(key=="track.online")return t.online()?"1":"0";
        }
        if(doc&&key.starts_with("text:"))if(auto el=doc->querySelector(key.substr(5)))return utf8(el->text);
        if(paint&&key=="text")return utf8(paint->element.text);
        return {};
    }
    views::Painter painter(std::string target){
        return [owner=entry.installed.id,host=&app,target=std::move(target)](views::Paint& p){
            dispatch(*host,"paint",owner,target,nullptr,&p);
        };
    }
    bool send(std::string_view op,std::string key,std::string value,double n){
        if(!std::isfinite(n)||key.size()>256||value.size()>16384)return false;
        if(event=="panel"&&panel&&panel->size()<208&&n>=0&&n<=65535&&
           (op=="header"||op=="button"||op=="item"||op=="status"||op=="note"||
            op=="track.header"||op=="tool"||op=="tab"||op=="byline"||op=="post"||op=="post.expanded"||
            op=="foot"||op=="section"||op=="paint.region"||op=="empty")){
            panel->push_back({std::string(op),wide(key),wide(value),int(n)});
            return true;
        }
        if(op=="panel.open"&&event=="activate"){
            if(app.dest.page!=Page::Plugins)app.action({A::Nav,Id(Page::Plugins)});
            app.extensions.selected=entry.installed.id;
            app.extensions.section=Panel;
            app.extensions.confirm=Cancel;
            app.scroll.jump(0);app.request();
            return true;
        }
        if(event=="panel.action"){
            if(op=="settings")app.extensions.section=Preferences;
            else if(op!="top")return false;
            app.scroll.jump(0);return true;
        }
        if(doc&&event=="views"){
            // The released 1.0.0 presence module requested a navigation slot.
            // Route that request to its Store page as well, without requiring an update.
            if(op=="panel.available"||(op=="sidebar.audio"&&entry.installed.id=="native-discord"&&key=="presence")){
                entry.panelOnly=true;
                return true;
            }
            if(op.starts_with("sidebar.symbol.")){
                static constexpr std::pair<std::string_view,wchar_t> symbols[]={
                    {"comments",ic::subtitles},{"album",ic::album},{"audio",ic::headphones},
                    {"radio",ic::radio},{"music",ic::music_note},{"lyrics",ic::lyrics},
                    {"heart",ic::favorite},{"activity",ic::graphic_eq},{"folder",ic::folder},
                    {"list",ic::queue_music},{"people",ic::people},{"clock",ic::access_time},
                    {"search",ic::search},{"grid",ic::grid_view},{"settings",ic::settings},
                    {"globe",ic::language},{"mic",ic::mic},{"cloud",ic::cloud},{"star",ic::star}
                };
                for(auto [name,icon]:symbols)if(op.substr(15)==name)
                    return doc->sidebar().add({key,wide(value),icon,n!=0});
                return false;
            }
            if(op=="sidebar.add"||op=="sidebar.comments"||op=="sidebar.audio"){
                auto icon=op=="sidebar.comments"?ic::subtitles:op=="sidebar.audio"?ic::headphones:ic::album;
                return doc->sidebar().add({key,wide(value),icon,n!=0});
            }
            if(op=="titlebar.left"||op=="titlebar.right"){
                auto edge=op=="titlebar.left"?views::Edge::Leading:views::Edge::Trailing;
                return doc->titlebar().reserve({key,wide(value),edge,float(std::clamp(n,36.,320.)),36,0,painter(key)});
            }
            if(op=="view.paint")return doc->replace(key,painter(value));
            if(op=="view.prefix")return doc->edit(key,[prefix=wide(value)](const auto& el,views::Style& style){
                style.text=prefix+el.text;
            });
            views::Style style;
            if(op=="view.text")style.text=wide(value);
            else if(op=="view.radius")style.radius=float(std::clamp(n,0.,128.));
            else if((op=="view.ink"||op=="view.fill")&&n>=0&&n<=0xffffff)
                (op=="view.ink"?style.foreground:style.background)=Color::rgb(uint32_t(n));
            else return false;
            return doc->style(key,std::move(style));
        }
        if(paint&&op=="animate"){paint->animate=!paint->reduced;return true;}
#if YADA_FULL
        if(entry.installed.id=="native-osu"){
            if(event=="startup"&&op=="osu.enable"){app.pulse.enabled=true;return true;}
            if(event=="activate"&&op=="osu.open"&&app.pulse.enabled){
                app.action({A::Nav,Id(Page::Osu)});
                if(!app.pulse.indexed&&!app.pulse.refreshing)app.scanOsu();
                return true;
            }
        }
#endif
        if(event!="activate")return false;
        if(op=="navigate"){
            auto i=std::ranges::find(pages,key);
            if(i==std::end(pages)||key=="osu"||(!fullEdition&&key=="remix"))return false;
            app.action({A::Nav,Id(i-pages)});
        }else if(op=="play")app.action(A::Play);
        else if(op=="mute")app.action(A::Mute);
        else if(op=="next")app.action(A::Next);
        else if(op=="previous")app.action(A::Previous);
        else if(op=="toast")app.showToast(wide(value));
        else return false;
        return true;
    }
    void call(const char* name,const char* target){
        event=name;
        YadaEventV1 e{sizeof(YadaEventV1),1,name,target,this};
        e.query=[](void* context,const char* key,char* out,uint32_t size)->uint32_t{
            try{
                auto result=static_cast<Native*>(context)->query(key?key:"");
                if(result.empty())return 0;
                if(out&&size>result.size())memcpy(out,result.c_str(),result.size()+1);
                return uint32_t(result.size()+1);
            }catch(...){return 0;}
        };
        e.send=[](void* context,const char* op,const char* key,const char* value,double n)->int{
            try{return static_cast<Native*>(context)->send(op?op:"",key?key:"",value?value:"",n);}
            catch(...){return 0;}
        };
        e.draw=[](void* context,const char* text,float x,float y,float w,float h,float size,uint32_t color){
            auto p=static_cast<Native*>(context)->paint;
            if(!p||!std::isfinite(x+y+w+h+size)||w<=0||h<=0)return;
            Rect r{p->rect.x+x,p->rect.y+y,w,h};
            auto c=Color::rgb(color).alpha(float(color>>24)/255.f);
            if(text)p->canvas.text(wide(text),r,std::clamp(size,6.f,128.f),c,570,Mid);
            else p->canvas.box(r,std::clamp(size,0.f,128.f),c);
        };
        e.background=[](void* raw,YadaJobV1 callback,void* data)->int{
            try{
                auto& host=*static_cast<Native*>(raw);
                if(!callback||host.event=="shutdown"||host.app.closing)return 0;
                auto job=std::make_unique<Job>(Job{host.entry.module,host.app.hwnd,callback,data});
                auto arg=job.release();
                if(TrySubmitThreadpoolCallback(Job::run,arg,nullptr))return 1;
                delete arg;
            }catch(...){}
            return 0;
        };
        e.width=paint?paint->rect.w:app.canvas.w();
        e.height=paint?paint->rect.h:app.canvas.h();
        e.seconds=app.clock;
        if(paint){e.hover=paint->hover;e.press=paint->press;}
        entry.module->handle(&e);
    }
    static void dispatch(App& app,std::string name,std::string_view owner={},std::string target={},
                         views::Document* doc=nullptr,views::Paint* paint=nullptr,std::vector<PanelItem>* panel=nullptr){
        if(app.nativeBusy||app.extensions.safe)return;
        app.nativeBusy=true;
        struct Reset {bool& value;~Reset(){value=false;}} reset{app.nativeBusy};
        for(auto& e:app.extensions.entries){
            if(!e.module||(name!="shutdown"&&!e.active())||(!owner.empty()&&owner!=e.installed.id))continue;
            try{
                auto run=[&]{Native{app,e,doc,paint,{},panel}.call(name.c_str(),target.c_str());};
                if(doc&&name=="views")doc->configure(e.installed.id,[&](auto&){run();});
                else run();
            }catch(...){e.error="Plugin callback failed";e.enabled=false;}
        }
    }
};
using Dynamic=Native<DynamicTag>;
