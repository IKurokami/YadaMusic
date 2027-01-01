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

    bool queueAvailable()const{
        return app.loaded&&!app.closing&&!app.modal&&!app.guide.active&&!app.together.guest()&&
            !app.pulse.active()&&!app.decks.engaged&&!app.extensions.busy&&!app.accountBusy;
    }
    bool search(std::string ticket,Str term,bool online){
        if(!queueAvailable()||term.empty()||term.size()>120||ticket.empty()||ticket.size()>16||
           ticket.find_first_not_of("0123456789")!=std::string::npos)return false;
        if(online&&(!app.provider||query("offline")=="1"))return false;
        auto& jobs=entry.module->searches;
        std::erase_if(jobs,[](auto& item){return item.second->expires<=now();});
        if(jobs.contains(ticket))return false;
        if(jobs.size()>=12){
            auto oldest=std::ranges::min_element(jobs,{},[](auto& item){return item.second->expires;});
            jobs.erase(oldest);
        }
        auto job=std::make_shared<SongSearch>();
        job->ticket=ticket;jobs[ticket]=job;
        auto weak=std::weak_ptr(job);
        auto host=&app;
        if(online){
            auto token=job->cancel.get_token();
            host->catalogWorker.enqueue([host,weak,term=std::move(term),token]{
                if(token.stop_requested()||host->closing)return;
                yt::Query q{yt::Page::Search,term};
                q.filter=yt::Filter::Songs;
                yt::Result result;
                bool failed=false;
                try{result=host->provider->get(q,token);}catch(...){failed=true;}
                if(token.stop_requested()||host->closing)return;
                host->post([weak,failed,rows=std::move(result.rows)]()mutable{
                    if(auto current=weak.lock()){
                        if(failed)current->reply=R"({"error":"music"})";
                        else current->music(std::move(rows));
                    }
                });
            });
        }else{
            std::vector<Str> words;
            auto folded=searchKey(term);
            for(size_t i=0;i<folded.size();){
                auto end=folded.find(L' ',i);
                if(end>i)words.push_back(folded.substr(i,end-i));
                if(end==Str::npos)break;
                i=end+1;
            }
            if(words.empty()){jobs.erase(ticket);return false;}
            host->collectInSlices([host,weak,words=std::move(words),i=size_t{},rev=host->trackRevision]()mutable{
                auto current=weak.lock();
                if(!current)return false;
                if(host->trackRevision!=rev){current->reply=R"({"error":"changed"})";return false;}
                auto end=std::min(i+256,host->all.size());
                for(;i<end&&current->matches.size()<SongSearch::limit;++i)
                    if(auto t=host->song(host->all[i]))current->library(*t,words);
                if(i<host->all.size()&&current->matches.size()<SongSearch::limit)return true;
                current->finish();return false;
            });
        }
        return true;
    }
    const SongSearch::Match* searchMatch(const std::string& key)const{
        auto& jobs=entry.module->searches;
        auto job=jobs.find(key.substr(0,key.find('.')));
        if(job==jobs.end()||job->second->expires<=now()||job->second->reply.empty())return nullptr;
        auto& results=job->second->matches;
        auto found=results.find(key);
        return found==results.end()?nullptr:&found->second;
    }
    bool enqueue(const std::string& key,const std::string& placement){
        if(!queueAvailable()||(!placement.empty()&&placement!="next"))return false;
        auto match=searchMatch(key);
        if(!match)return false;
        Id id=match->local?match->local:app.rememberMusic(match->remote);
        if(!id||!app.available(id))return false;
        app.queueCollection({id},placement=="next");
        app.request();return true;
    }
    bool queueEditable()const{
        return queueAvailable()&&!app.shuffling&&!app.finishingQueue&&app.musicBatches.empty();
    }
    bool editQueue(std::string_view op,std::string_view item,std::string_view target){
        if(!queueEditable())return false;
        QueueAccess access{app.playback};
        auto from=access.resolve(item);
        if(!from)return false;
        if(op=="queue.move"){
            auto to=access.resolve(target);
            return to&&*from!=*to&&app.changeRoomQueue(*from,*to);
        }
        if(op=="queue.remove"){app.removeQueued(*from);return true;}
        if(op=="queue.play"&&app.available(app.playback.queue[*from])){
            app.moveTo(*from,0,true);
            return app.playback.cursor==*from;
        }
        return false;
    }
    std::string thumbnail(std::string_view item,bool search){
        const Track* t=nullptr;
        Track preview;
        if(search){
            auto match=searchMatch(std::string(item));
            if(!match)return "-";
            if(match->local)t=app.song(match->local);
            else{
                if(match->remote.image.empty())return "-";
                preview.path=L"ytm:"+match->remote.id;
                preview.id=stableId(preview.path);
                preview.setLinks({match->remote.image});
                t=&preview;
            }
        }else if(item.ends_with(".next")||item.ends_with(".previous")){
            const auto& p=app.playback;
            if(p.queue.size()<2||item.substr(0,item.rfind('.'))!=QueueAccess{p}.version())return "-";
            auto index=(p.cursor+(item.ends_with(".next")?1:p.queue.size()-1))%p.queue.size();
            t=app.song(p.queue[index]);
        }else{
            auto pos=QueueAccess{app.playback}.resolve(item);
            if(!pos)return "-";
            t=app.song(app.playback.queue[*pos]);
        }
        if(!t||t->path.empty()||(t->online()&&(!t->music()||query("offline")=="1")))return "-";
        auto& cache=entry.module->queueArtwork;
        if(!cache)cache=std::make_shared<QueueArtwork>();
        auto& images=cache->images;
        if(auto it=images.find(t->id);it!=images.end())return it->second;
        if(images.size()>=64){
            auto old=std::ranges::find_if(images,[](auto& row){return !row.second.empty();});
            if(old==images.end())return "-";
            images.erase(old);
        }
        images.emplace(t->id,"");
        auto host=&app;
        auto token=cache->stop.get_token();
        app.artworkWorkers[t->id%app.artworkWorkers.size()].enqueue([host,track=*t,token,weak=std::weak_ptr(cache)]{
            if(token.stop_requested())return;
            std::string jpeg;
            try{
                auto pixels=track.music()?fetchSharedArtwork(track.links().image,128,token,[&](View url){
                    return host->provider->sharedArtwork(url,token);
                }):artwork(track,128);
                jpeg=roomJpeg(pixels,false);
            }catch(...){}
            if(token.stop_requested())return;
            host->post([weak,id=track.id,jpeg=std::move(jpeg)]()mutable{
                if(auto current=weak.lock())current->images[id]=jpeg.empty()||jpeg.size()>=65536?"-":std::move(jpeg);
            });
        });
        return {};
    }
    std::string query(std::string_view key){
        if(key=="queue.available")return queueAvailable()?"1":"0";
        if(key=="queue.editable")return queueEditable()?"1":"0";
        if(key=="queue.version")return QueueAccess{app.playback}.version();
        if(key.starts_with("queue.page."))return QueueAccess{app.playback}.page(key.substr(11),[this](Id id){return app.song(id);});
        if(key.starts_with("queue.thumb."))return thumbnail(key.substr(12),false);
        if(key.starts_with("songs.thumb."))return thumbnail(key.substr(12),true);
        if(key.starts_with("songs.results.")){
            auto& jobs=entry.module->searches;
            auto job=jobs.find(std::string(key.substr(14)));
            return job==jobs.end()?R"({"error":"changed"})":job->second->reply;
        }
        if(key=="queue.upcoming"){
            auto rows=SongSearch::Json::array();
            auto& p=app.playback;
            for(auto i=p.cursor+1;i<p.queue.size()&&i<=p.cursor+20;++i)
                if(auto t=app.song(p.queue[i]))rows.push_back(SongSearch::describe(t->title,t->artist,t->duration));
            return rows.dump(-1,' ',false,SongSearch::Json::error_handler_t::replace);
        }
        if(key=="sdk.live")return "1";
        if(key=="full")return fullEdition?"1":"0";
        if(key=="playback.speed")return std::to_string(app.pluginSnapshot(YADA_TRANSPORT).speed);
        if(key=="playback.loop")return app.pluginLive.owner.empty()?"off":
            std::to_string(app.pluginLive.start)+","+std::to_string(app.pluginLive.end);
        if(key.starts_with("lyrics.")){
            auto& lyrics=app.lyrics;
            auto t=app.active();
            if(key=="lyrics.version")return !t||lyrics.lines.empty()?"":std::to_string(app.lyricRevision);
            if(key=="lyrics.shift")return std::to_string(lyrics.lead()+((t?t->offset:0)+lyrics.offset)*.001);
            if(key=="lyrics.lines"){
                if(!t||lyrics.lines.empty())return {};
                auto lines=SongSearch::Json::array();
                for(const auto& line:lyrics.lines)lines.push_back(utf8(line.text));
                SongSearch::Json page={{"timed",lyrics.timed},{"lines",std::move(lines)}};
                if(lyrics.timed){
                    auto ms=[](double seconds){return std::llround(seconds*1000.);};
                    auto timing=SongSearch::Json::array();
                    for(const auto& line:lyrics.lines){
                        auto words=SongSearch::Json::array();
                        // Line-only tokens are desktop fade effects, not vocal timestamps.
                        if(!line.words.empty())for(const auto& word:line.tokens)
                            words.push_back({word.first,word.last,ms(word.start),ms(word.end)});
                        timing.push_back({ms(line.time),ms(line.end),std::move(words)});
                    }
                    page["timing"]=std::move(timing);
                }
                auto dump=[&]{return page.dump(-1,' ',false,SongSearch::Json::error_handler_t::replace);};
                auto json=dump();
                if(json.size()>3*1024*1024&&page.erase("timing"))return dump();
                return json;
            }
            auto head=lyrics.playhead(app.position,t?t->offset:0);
            if(key=="lyrics.index")return std::to_string(head.anchor+1);
            if(key=="lyrics.active")return head.active>=0?"1":"0";
            if(key=="lyrics.count")return std::to_string(lyrics.lines.size());
            if(head.anchor<0||size_t(head.anchor)>=lyrics.lines.size())return {};
            auto& line=lyrics.lines[head.anchor];
            if(key=="lyrics.current")return utf8(line.text);
            if(key=="lyrics.previous"&&head.anchor>0)return utf8(lyrics.lines[head.anchor-1].text);
            if(key=="lyrics.next"&&size_t(head.anchor+1)<lyrics.lines.size())return utf8(lyrics.lines[head.anchor+1].text);
            if(key=="lyrics.next2"&&size_t(head.anchor+2)<lyrics.lines.size())return utf8(lyrics.lines[head.anchor+2].text);
            if(key=="lyrics.next3"&&size_t(head.anchor+3)<lyrics.lines.size())return utf8(lyrics.lines[head.anchor+3].text);
            if(key=="lyrics.start")return std::to_string(line.time);
            if(key=="lyrics.end")return std::to_string(line.end);
            if(key=="lyrics.progress")return std::to_string(line.progress(head.seconds));
        }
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
        if(key=="preview")return app.cfg.preview?"1":"0";
        if(key=="hidden")return app.cfg.hidden?"1":"0";
        if(key=="playback.shuffle")return app.playback.shuffled?"1":"0";
        if(key=="playback.repeat")return std::to_string(app.playback.repeat);
        if(key=="playback.available")return app.active()&&!app.closing&&!app.modal&&!app.guide.active&&
            !app.together.guest()&&!app.pulse.active()&&!app.decks.engaged&&!app.extensions.busy?"1":"0";
        if(key=="queue.next"){
            if(auto pos=app.playback.next())if(auto t=app.song(app.playback.queue[*pos]))
                return utf8(t->title+L" · "+t->artist);
            return {};
        }
        if(key.starts_with("file.")&&entry.installed.bundle){
            auto& files=entry.installed.bundle->files;
            if(auto i=files.find(std::string(key.substr(5)));i!=files.end())return i->second;
        }
        if(key=="muted")return app.muted?"1":"0";
        if(key=="volume")return std::to_string(app.volume);
        if(key=="position")return std::to_string(app.position);
        if(key=="playback.position"){
            if(!app.audio||app.audio->current!=app.current||!app.current)return {};
            return std::to_string(app.audio->position.load());
        }
        if(key=="duration")return std::to_string(app.length);
        if(key=="directory")return utf8(entry.module->directory.wstring());
        if(key=="data.directory"){
            auto& mod=*entry.module;
            return utf8((mod.storage.empty()?mod.directory:mod.storage).wstring());
        }
        if(key.starts_with("setting.")){
            for(auto& o:entry.installed.options)if(o.key==key.substr(8))return entry.option(o);
        }
        if(key.starts_with("track."))if(auto it=app.tracks.find(app.current);it!=app.tracks.end()){
            auto& t=it->second;
            if(key=="track.id")return std::to_string(t.id);
            if(key=="track.title")return utf8(t.title);
            if(key=="track.artist")return utf8(t.artist);
            if(key=="track.album")return utf8(t.album);
            if(key=="track.thumbnail"&&app.mediaArtId==t.id&&app.mediaCover)return *app.mediaCover;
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
        if(op=="room.visualizer"&&event=="startup"&&(key=="listen"||key=="karaoke")){
            auto& opts=entry.installed.options;
            auto it=std::ranges::find(opts,value,&Option::key);
            if(it==opts.end()||it->kind!="choice"||it->choices.size()<2||it->choices.size()>8||
               it->choices.front()!="System")return false;
            entry.module->roomEffects[key=="karaoke"]=value;
            return true;
        }
        if(op=="heartbeat.subscribe"&&event=="startup"){
            auto& listeners=app.pluginLive.heartbeats;
            if(listeners.empty()&&!SetCoalescableTimer(app.hwnd,heartbeatTimer,1000,nullptr,100))return false;
            listeners.insert(entry.installed.id);
            return true;
        }
        if(op=="controller.unsubscribe"&&event=="panel.action"){
            entry.module->searches.clear();
            entry.module->queueArtwork.reset();
            app.pluginLive.controllers.erase(entry.installed.id);
            if(app.pluginLive.controllers.empty())KillTimer(app.hwnd,controllerTimer);
            return true;
        }
        if(op=="controller.subscribe"&&(event=="startup"||event=="panel.action")){
            auto& listeners=app.pluginLive.controllers;
            if(listeners.empty()&&!SetTimer(app.hwnd,controllerTimer,33,nullptr))return false;
            listeners.insert(entry.installed.id);
            return true;
        }
        if(event=="activate"||event=="panel.action"||event=="controller"){
            if(op=="songs.search.library"||op=="songs.search.music")return search(key,trim(wide(value)),op=="songs.search.music");
            if(op=="songs.enqueue")return enqueue(key,value);
            if(op=="songs.replay"){
                if(!queueEditable()||query("playback.available")!="1")return false;
                Id id{};
                auto end=key.data()+key.size();
                auto parsed=std::from_chars(key.data(),end,id);
                if(parsed.ec!=std::errc{}||parsed.ptr!=end||!id||!app.available(id))return false;
                app.replayQueued(id);app.request();
                return app.current==id;
            }
            if(op=="queue.move"||op=="queue.remove"||op=="queue.play")return editQueue(op,key,value);
            if(op=="panel.refresh"&&event=="controller"&&query("panel")=="1"){app.request();return true;}
            if(op=="lyrics.seek"){
                if(!app.lyrics.timed||key.empty()||query("lyrics.version")!=key||query("playback.available")!="1"||
                   !std::isfinite(n)||n<1||n>app.lyrics.lines.size()||std::floor(n)!=n)return false;
                app.action({A::SeekLyric,Id(n-1)});
                app.request();return true;
            }
            if(op=="playback.transport"&&query("playback.available")=="1"){
                if(key=="play"||key=="pause"){if(app.playing!=(key=="play"))app.play();}
                else if(key=="next"||key=="previous")app.skip(key=="next"?1:-1);
                else if(key=="previous-track"){
                    // A swipe always changes the queue position, even after three seconds.
                    auto& p=app.playback;
                    if(!app.loaded||p.queue.empty()||!app.startupTransport.empty()||
                        (app.accountBusy&&!app.resumeHandled))return false;
                    app.moveTo((p.cursor+p.queue.size()-1)%p.queue.size());
                    app.trackDirection=-1;
                }
                else if(key=="mute")app.action(A::Mute);
                else if(key=="shuffle")app.action(A::Shuffle);
                else if(key=="repeat")app.action(A::Repeat);
                else if(key=="volume"&&n>=0&&n<=1)app.setVolume(float(n));
                else if(key=="seek"&&app.length>0&&n>=0&&n<=1)app.seek(app.length*n);
                else return false;
                app.request();return true;
            }
            if(op=="playback.loop")return app.pluginControl(entry.installed.id,"loop",value);
            if(op=="playback.speed")return app.pluginControl(entry.installed.id,"speed",std::to_string(n));
            if(op=="remix.deck")return app.pluginControl(entry.installed.id,"deck",value);
        }
        if(event=="panel"&&panel&&panel->size()<208&&n>=0&&n<=65535&&
           (op=="header"||op=="button"||op=="item"||op=="status"||op=="note"||
            op=="track.header"||op=="tool"||op=="tab"||op=="byline"||op=="post"||op=="post.expanded"||
            op=="foot"||op=="section"||op=="paint.region"||op=="empty"||
            op=="pairing"||op=="pairing.network"||op=="pairing.code"||
            op=="spotify.auth"||op=="spotify.profile"||op=="spotify.meta"||op=="spotify.diag"||op=="spotify.avatar")){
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
            if(op=="clipboard.copy"&&!key.empty()){
                bool copied=copyClipboardText(app.hwnd,wide(key));
                app.showToast(copied?L"Copied to clipboard":L"Could not copy to clipboard");
                return copied;
            }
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
                    {"globe",ic::language},{"mic",ic::mic},{"cloud",ic::cloud},{"star",ic::star},
                    {"scrobble",views::scrobbleSymbol},{"wave",views::waveSymbol},{"spotify",views::spotifySymbol},{"devices",ic::devices}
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
        e.snapshot=[](void* raw,uint32_t fields,YadaLiveV1* result)->int{
            if(!result)return 0;
            try{
                auto& host=*static_cast<Native*>(raw);
                if(host.event=="shutdown"||host.app.closing)return 0;
                *result=host.app.pluginSnapshot(fields);
                return 1;
            }catch(...){return 0;}
        };
        e.shape=[](void* raw,uint32_t kind,float x,float y,float w,float h,float size,uint32_t color,uint32_t end)->int{
            auto& host=*static_cast<Native*>(raw);
            auto p=host.paint;
            if(!p||!std::isfinite(x+y+w+h+size)||std::max({std::abs(x),std::abs(y),std::abs(w),std::abs(h)})>32768)return 0;
            auto ink=[](uint32_t argb){return Color::rgb(argb).alpha(float(argb>>24)/255.f);};
            Rect r{p->rect.x+x,p->rect.y+y,w,h};
            size=std::clamp(size,0.f,1024.f);
            try{
                if(kind==YADA_LINE)p->canvas.line(r.x,r.y,r.r(),r.b(),std::clamp(size,.1f,128.f),ink(color));
                else if(w<=0||h<=0)return 0;
                else if(kind==YADA_GLOW)p->canvas.glow(r,ink(color));
                else if(kind==YADA_GRADIENT)p->canvas.gradient(r,size,ink(color),ink(end),true);
                else if(kind==YADA_COVER&&host.app.current)host.app.cover(host.app.current,r,size,true);
                else return 0;
                return 1;
            }catch(...){return 0;}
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
            // Preserve an unchanged account across another plugin's settings.
            if(name=="shutdown"&&e.installed.id=="native-spotify"&&app.spotify.client)continue;
            if(name=="controller"&&!app.pluginLive.controllers.contains(e.installed.id))continue;
            if(name=="heartbeat"&&!app.pluginLive.heartbeats.contains(e.installed.id))continue;
            try{
                if(name=="startup")e.module->roomEffects={};
                if(name=="shutdown"||name=="startup"){e.module->searches.clear();e.module->queueArtwork.reset();}
                auto run=[&]{Native{app,e,doc,paint,{},panel}.call(name.c_str(),target.c_str());};
                if(doc&&name=="views")doc->configure(e.installed.id,[&](auto&){run();});
                else run();
            }catch(...){e.error="Plugin callback failed";e.enabled=false;}
        }
    }
};
using Dynamic=Native<DynamicTag>;
