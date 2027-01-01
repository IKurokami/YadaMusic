#include "ui/app.h"
#include "startup.h"
#include <imm.h>
namespace pm {
void App::importDialog(bool folders,bool lyric){
    if(preparingExport||filePicker.active())return;
    using enum FilePicker::Kind;
    auto kind=lyric?Lyrics:folders?Folders:Songs;
    // A song can finish while the dialog is open. Keep the original
    // destination for the imported lyrics, even after an automatic skip.
    filePicker.open(hwnd,FilePicker::choose(kind),[this,lyric,id=current,folders](std::optional<Paths> paths){
        if(!paths){showToast(L"File picker unavailable");return;}
        if(paths->empty())return;
        if(!lyric){
            if(folders){
                addGuideFolders(std::move(*paths));
                return;
            }
            scan(std::move(*paths),false);return;
        }
        if(id&&song(id))files.enqueue([this,id,track=*song(id),path=std::move(paths->front())]{
            auto data=readText(path);auto value=parseLyricFile(data,track);
            auto ext=suffix(path);
            if(!value.timed&&(ext==L".srt"||ext==L".vtt"||ext==L".qrc"))
                throw std::runtime_error("Invalid subtitle timing or unsupported QRC file");
            if(value.lines.empty())throw std::runtime_error("Empty or invalid lyrics file");
            value.source=L"Imported file";
            auto dir=cfg.root/L"lyrics";fs::create_directories(dir);
            if(!writeText(dir/std::format(L"{}.lrc",id),data))throw std::runtime_error("Could not save lyrics");
            post([this,id,value=std::move(value)]()mutable{
                if(lyricChoice(id)!=LyricSource::Auto&&lyricChoice(id)!=LyricSource::Files){
                    chooseLyrics(id,LyricSource::Files);
                    return;
                }
                if(current==id){
                    lyricRequest.request_stop();lyricRequest=std::stop_source{};textWaiting=lookup=lyricsNeedLength=false;
                    lyricStatus.clear();
                    setLyrics(std::move(value));
                }
            });
        });
    });
}
void App::exportDialog(){
    if(preparingExport||filePicker.active())return;
    // Keep the requested order, including duplicate tracks. Copy the local
    // paths in bounded slices and never send a stream URL to the writer.
    preparingExport=true;
    collectInSlices([this,ids=items,name=dest.title,rows=std::vector<Str>{},at=size_t{}]()mutable{
        if(!at)rows.reserve(ids.size());
        auto end=std::min(at+128,ids.size());
        for(;at<end;++at)if(auto t=song(ids[at])){
            if(t->online()||t->path.empty()){
                preparingExport=false;
                files.enqueue([release=std::move(rows)]{});
                messageError(L"Export only local files. Streaming links stay protected in this profile.");
                return false;
            }
            rows.push_back(t->path);
        }
        if(at<ids.size())return true;
        preparingExport=false;
        filePicker.open(hwnd,FilePicker::choose(FilePicker::Kind::Playlist,std::move(name)),
            [this,rows=std::move(rows)](std::optional<Paths> paths)mutable{
                if(!paths)showToast(L"File picker unavailable");
                // Release a large snapshot on the file thread even on cancel.
                files.enqueue([this,paths=std::move(paths),rows=std::move(rows)]{
                    if(!paths||paths->empty())return;
                    Str content=L"#EXTM3U\n";
                    for(auto& path:rows){content+=path;content+=L'\n';}
                    if(!writeText(paths->front(),content))throw std::runtime_error("Playlist export failed");
                    post([this]{showToast(L"Playlist exported");});
                });
            });
        return false;
    });
}
Str& App::field(){
#if YADA_FULL
    if(dest.page==Page::Osu&&!modal&&!searchFocus)return pulse.query;
#endif
    if(searchFocus)return query;
    if(dialog()==Dialog::Together)return editIndex?together.invite:together.name;
    if(dialog()==Dialog::Edit)return editIndex==0?title:editIndex==1?artist:album;
    if(!modal&&(dest.page==Page::Settings||dest.page==Page::Plugins)){
        if(smart&&dest.page==Page::Plugins&&editIndex>=150&&editIndex<160)return smartField(editIndex);
        if(editIndex>=200&&dest.page==Page::Plugins&&!extensions.selected.empty())return extensions.draft;
        return settingsQuery;
    }
    return input;
}
void App::focusField(bool selectAll){
    if(!typing&&!searchFocus)return;
    const int id=searchFocus?1:!modal&&(dest.page==Page::Settings||dest.page==Page::Plugins)?2:10+int(dialog())*4+editIndex;
    editor.changed=[this]{textChanged();};
    editor.scrollKeys=dialog()==Dialog::Shortcuts||dialog()==Dialog::FontPicker;
    if(!editor.bound())textOffset=0;
    editor.bind(hwnd,id,field(),selectAll);
    editor.focus();
    if(searchFocus&&GetFocus()==editor.handle())startup::once(startup::log.focus);
    if(selectAll)editor.select(0,field().size());
    auto rate=GetCaretBlinkTime();
    if(rate&&rate!=INFINITE)SetTimer(hwnd,10,rate,nullptr);
    blink=true;request();
}
void App::textChanged(){
    if(!editor.bound()||(!searchFocus&&!typing))return;
    auto& s=field();
    bool changed=s!=editor.contents;
    if(changed){
        s=editor.contents;
#if YADA_FULL
        if(dest.page==Page::Osu&&!modal&&!searchFocus)filterOsu();
#endif
        if(searchFocus&&canvas.starting())graphicsIdleAt=now()+graphicsQuietPeriod;
        if(searchFocus&&!cfg.report.empty()){startup::once(startup::log.text);++startup::log.textChanges;}
        if(dialog()==Dialog::Shortcuts||dialog()==Dialog::DeckLibrary)menuScroll().jump(0);
        if(dialog()==Dialog::FontPicker)fontChoices();
        if(smart&&!modal&&dest.page==Page::Plugins&&editIndex>=150&&editIndex<160)smartAction(3);
        if(!modal&&(dest.page==Page::Settings||dest.page==Page::Plugins)&&editIndex<150)scroll.jump(0);
        if(dialog()==Dialog::Together&&editIndex==0)together.editedName=true;
        if(searchFocus){
            island.dirty=true;island.energyUntil=now()+2.5;
            remoteSuggestions={};suggestionRequest.request_stop();KillTimer(hwnd,14);
            if(restored&&onlineSuggestions&&query.size()>=2)SetTimer(hwnd,14,260,nullptr);
        }
    }
    caret=editor.active;blink=true;
    if(changed&&!inputStamp)inputStamp=now();
    request();
}
bool App::fieldPointer(UINT msg,float x,float y){
    if(!editor.bound()||!textBox.w)return false;
    if(msg==WM_LBUTTONDOWN||msg==WM_LBUTTONDBLCLK){
        if(!textBox.has(x,y)||editor.composing())return false;
        editor.focus();
        if(msg==WM_LBUTTONDBLCLK){editor.select(0,field().size());return true;}
        auto index=canvas.hitText(field(),textBox,x,textOffset);
        textAnchor=GetKeyState(VK_SHIFT)<0?(editor.active==editor.lo?editor.hi:editor.lo):index;
        editor.select(textAnchor,index);
        if(!cfg.hidden)SetCapture(hwnd);
        textDragging=true;request();return true;
    }
    if(!textDragging)return false;
    if(msg==WM_MOUSEMOVE||msg==WM_LBUTTONUP){
        editor.select(textAnchor,canvas.hitText(field(),textBox,x,textOffset));
        if(msg==WM_LBUTTONUP){textDragging=false;if(GetCapture()==hwnd)ReleaseCapture();}
        request();return true;
    }
    return false;
}
void App::editField(Rect r,View value,Action a,bool selected){
    if(a.type!=A::Search){
        auto& n=node(a,r,L"Text field");n.edit=true;
        if(!previewControls)canvas.box(r,canvas.bigSur?7:15,theme.low);
        if(season::festive()){
            if(selected)focusLayer(r,canvas.bigSur?7:15,theme.accent);
        }else{
            canvas.box(r,canvas.bigSur?7:15,selected?theme.accent:theme.muted,selected?2.f:1.f);
        }
        r=r.inset(12);
    }
    if(!selected){canvas.text(value,r,15,theme.ink,500);return;}
    editText(r,value,theme.ink,theme.accent);
}
void App::editText(Rect r,View value,Color ink,Color accent){
    if(!editor.bound())focusField();
    textBox=screen(r);
    bool compose=editor.composing();
    auto dx=canvas.edit(value,r,ink,accent.alpha(.26f),accent,editor.lo,editor.hi,editor.active,
        compose,(blink||compose)&&GetFocus()==editor.handle(),textOffset);
    RECT slot{LONG(std::round(textBox.x*scale)),LONG(std::round((textBox.cy()-11)*scale)),
              LONG(std::round(textBox.r()*scale)),LONG(std::round((textBox.cy()+12)*scale))};
    editor.place(slot,scale,dx);
}
void App::key(UINT vk,bool ctrl,bool shift){
    if(pulse.active()){pulseKey(vk,true,false);return;}
    if(editor.composing())return;
    if(peek.shown()&&(vk==VK_BROWSER_BACK||
       (dialogDepth&&vk==VK_BACK&&!typing&&!ctrl&&dialogs[dialogDepth-1].fromPreview))){
        back();return;
    }
    if(!modal&&!peek.shown()&&shift&&!ctrl&&vk==VK_F10){
        // Arrow keys in the native search field move the suggestion
        // highlight without moving Win32 focus away from the editor.
        if(searchFocus){
            for(auto n:accessible)if(n->action.type==A::Suggestion&&n->action.slot==island.choice){
                if(openPreview(*n,true))focusControl(n->key);
                break;
            }
            return;
        }
        if(keyboard)if(auto n=byKey(focus);n&&openPreview(*n,true))return;
    }
    if(!modal&&peek.shown()){
        if(previewKey(vk,ctrl,shift))return;
    }
    if(!modal)closePreview();
#if YADA_FULL
    if(drag.type==Drag::Type::Island&&canPulse()){
        if(vk==VK_ESCAPE)dismissIsland();
        return;
    }
    if(dest.page==Page::Osu&&!modal&&!searchFocus&&!islandPull.overlay()&&!shade.active&&!pages.active()){
        if(vk==VK_F5&&!ctrl&&!shift){if(!pulse.busy)scanOsu(true);return;}
        if(vk==VK_ESCAPE&&pulse.menu){pulse.menu=0;request();return;}
        if(ctrl&&vk=='F'){pulse.menu=0;typing=true;focusField(true);return;}
        if(vk==VK_ESCAPE&&(typing||!pulse.query.empty())){
            lostFocus();pulse.query.clear();filterOsu();return;
        }
        if(typing&&vk==VK_RETURN){lostFocus();request();return;}
    }
    if(!modal&&!typing&&!searchFocus&&!islandPull.overlay()&&dest.page==Page::Osu&&
       ((pulse.preparing()&&vk==VK_ESCAPE)||(pulse.shown&&!ctrl&&!shift&&
        (vk==VK_UP||vk==VK_DOWN||(vk==VK_RETURN&&(!keyboard||!focus)))))){
        pulseKey(vk,true,false);return;
    }
#endif
    if(drag.type==Drag::Type::Island||islandPull.overlay()){
        if(vk==VK_ESCAPE)dismissIsland();
        if(vk==VK_RETURN&&islandPull.pinned)action(islandPull.shortcuts?A::Search:A::IslandFull);
        return;
    }
    if(queueSwipe.motion.open()&&vk==VK_ESCAPE){queueSwipe.motion.close();request();return;}
    if(drag.type==Drag::Type::Record||drag.type==Drag::Type::Tonearm||drag.type==Drag::Type::Rail||drag.type==Drag::Type::Shade||
       drag.type==Drag::Type::QueueSwipe||drag.hold.from>=0){
        if(vk==VK_ESCAPE)cancelGesture();
        return;
    }
    if(vk==VK_F11&&(dialog()==Dialog::Together||
       (current&&!modal&&!typing&&!searchFocus&&!pages.active()&&!shade.active))){
        action(A::Fullscreen);return;
    }
    if(vk==VK_ESCAPE){
        if(decks.contact.active){cancelContact();return;}
        if(mixDrag.held){cancelMixDrag();return;}
        if(!modal&&!searchFocus&&together.notices.shown&&together.notices.reveal.goal>0){
            auto& n=together.notices;
            roomNoticeAction({A::Listen,n.roles?Together::AlertRoles:Together::AlertClose,n.serial});
            return;
        }
        if(!modal&&!immersive&&!coverLyrics&&!searchFocus&&!shade.active&&!pages.active()&&!drag.active&&
           (dest.page==Page::Settings||dest.page==Page::Plugins)&&
           (typing||(!settingsQuery.empty()&&(dest.page!=Page::Plugins||extensions.selected.empty())))){
            settingsQuery.clear();typing=false;editor.release();KillTimer(hwnd,10);
            scroll.jump(0);request();return;
        }
        if(!modal&&!immersive&&!coverLyrics&&!filter.empty()&&dest.page==Page::Library&&!searchFocus&&!shade.active&&!pages.active()&&!drag.active)action(A::ClearFilter);
        else back();return;
    }
    if(dialog()==Dialog::FontPicker&&fontKey(vk))return;
    if(dialog()==Dialog::MixChoice&&(vk==VK_DOWN||vk==VK_UP||vk==VK_HOME||vk==VK_END||vk==VK_RETURN)){
        smartAction(-int(vk));return;
    }
    // The search HWND, composition and navigation belong to the shell.
    // Only operations that address library rows require the full index.
    if(!loaded&&!searchFocus&&!typing){
        if(!loadError.empty())return;
        if(ctrl&&(vk=='K'||vk=='F')){action(A::Search);focusField(true);}
        else if(vk==VK_TAB){
            lostFocus();cycleFocus(shift);
            if(auto n=byKey(focus);n&&n->edit)action(n->action);
        }else if((vk==VK_RETURN||vk==VK_SPACE)&&keyboard&&focus){
            if(auto n=byKey(focus);n&&std::ranges::find(accessible,n)!=accessible.end())activate(n);
        }else if(vk=='Q'&&!ctrl)go(Page::Queue);
        else if(ctrl&&(vk==VK_LEFT||vk==VK_RIGHT))skip(vk==VK_LEFT?-1:1);
        else if(restored&&(vk==VK_UP||vk==VK_DOWN))setVolume(volume+(vk==VK_UP?.05f:-.05f));
        else if(restored&&vk=='M')action(A::Mute);
        else if(vk==VK_SPACE||vk==VK_MEDIA_PLAY_PAUSE)play();
        else if(vk==VK_MEDIA_NEXT_TRACK||vk==VK_MEDIA_PREV_TRACK)skip(vk==VK_MEDIA_NEXT_TRACK?1:-1);
        return;
    }
    if(vk==VK_F1&&!modal&&!searchFocus&&!typing&&!drag.active&&!mixDrag.held&&!pressed){
        action(A::Shortcuts);return;
    }
    if(dialog()==Dialog::Artists&&!ctrl&&!drag.active&&!artistChoices.empty()){
        // A key burst can select an offscreen credit before its row exists.
        // Keep the index on this layer until the list reveals the target.
        auto& pendingIndex=dialogs[dialogDepth-1].pendingArtist;
        auto item=keyboard?byKey(focus):nullptr;
        int index=pendingIndex>=0?pendingIndex:item&&item->action.type==A::ChooseArtist?item->action.slot:-1;
        int last=int(artistChoices.size())-1;
        if((vk==VK_RETURN||vk==VK_SPACE)&&pendingIndex>=0){
            action({A::ChooseArtist,chosen,pendingIndex});return;
        }
        bool tab=vk==VK_TAB&&index>=0&&(shift?index>0:index<last);
        if(tab||vk==VK_HOME||vk==VK_END||vk==VK_UP||vk==VK_DOWN||vk==VK_PRIOR||vk==VK_NEXT){
            bool up=tab?shift:vk==VK_UP||vk==VK_PRIOR;
            int step=vk==VK_PRIOR||vk==VK_NEXT?DialogLayer::listRows:1;
            if(vk==VK_HOME||vk==VK_END)pendingIndex=vk==VK_HOME?0:last;
            else if(index<0)pendingIndex=up?last:0;
            else pendingIndex=std::clamp(index+(up?-step:step),0,last);
            keyboard=true;request();return;
        }
        if(vk==VK_TAB)pendingIndex=-1;
    }
    if(dialog()==Dialog::AudioDevices||dialog()==Dialog::Endpoint){
        if(vk==VK_UP||vk==VK_DOWN){cycleFocus(vk==VK_UP);return;}
        if(dialog()==Dialog::Endpoint&&(vk==VK_NEXT||vk==VK_PRIOR)){
            deviceAction({A::Devices,DevicePage,vk==VK_NEXT?1:-1});return;
        }
    }
    if(dialog()==Dialog::Shortcuts){
        if(ctrl&&(vk=='F'||vk=='K')){
            menuScroll().to(0);
            typing=true;focusField(true);return;
        }
        auto& list=menuScroll();
        if(vk==VK_DOWN||vk==VK_UP||vk==VK_NEXT||vk==VK_PRIOR||vk==VK_HOME||vk==VK_END){
            double step=vk==VK_DOWN||vk==VK_UP?48:list.page()*.9;
            list.to(vk==VK_HOME?0:vk==VK_END?list.maximum():list.goal()+(vk==VK_DOWN||vk==VK_NEXT?step:-step));
            request();return;
        }
    }
    if(ctrl&&vk=='T'&&dialog()==Dialog::Together&&!drag.active){
        roomAction({A::Listen,Together::Return});return;
    }
    if(ctrl&&!modal&&!typing&&!searchFocus&&!drag.active){
        if(shift&&vk=='P'&&!pages.active()&&!shade.active){action(A::MiniPlayer);return;}
        if(vk=='T'){action(A::Listen);return;}
#if YADA_FULL
        if(vk=='G'&&!pages.active()&&!shade.active&&canPulse()){openPulse();return;}
#endif
        if(vk=='D'){toggleDrawer(!pages.menu);return;}
        if(vk=='M'){toggleOverview(!pages.recent);return;}
        if(vk==VK_TAB){quickSwitch(shift?-1:1);return;}
    }
    if(pages.recent&&!drag.active){
        if(pages.wide&&(vk==VK_LEFT||vk==VK_RIGHT||vk==VK_UP||vk==VK_DOWN)){
            const int rank=int(std::round(pages.offset.goal)),from=pages.slot(rank);
            if(from>=0){
                auto origin=pages.order[from].face;
                float best=1.e9f;
                int next=rank;
                for(int i=0;i<int(pages.order.size());++i){
                    if(!pages.canDismiss(i)||i==from)continue;
                    auto b=pages.order[i].face;
                    float dx=b.cx()-origin.cx(),dy=b.cy()-origin.cy();
                    float along=vk==VK_LEFT?-dx:vk==VK_RIGHT?dx:vk==VK_UP?-dy:dy;
                    // A staggered window above this one may have a closer
                    // centre than the actual neighbour to the left.
                    const bool horizontal=vk==VK_LEFT||vk==VK_RIGHT;
                    float halfSpan=.5f*(horizontal?origin.w+b.w:origin.h+b.h);
                    if(along<=0||along<halfSpan-1.f)continue;
                    float side=horizontal?dy:dx;
                    float score=along+side*side/along;
                    if(score<best){best=score;next=pages.rank(i);}
                }
                stepRecent(next-rank);
            }
            focus=0;keyboard=true;return;
        }
        if(vk==VK_RIGHT||vk==VK_LEFT){stepRecent(vk==VK_LEFT?1:-1);focus=0;keyboard=true;return;}
        if(vk==VK_DELETE&&shift){clearRecent();return;}
        if(vk==VK_DELETE||vk==VK_UP){forgetRecent(pages.slot(int(std::round(pages.offset.goal))));return;}
        if(vk==VK_RETURN&&(!focus||!keyboard)){chooseRecent(pages.slot(int(std::round(pages.offset.goal))));return;}
    }
    if(ctrl&&vk=='J'&&!modal&&!typing){toggleControls(!shade.active);return;}
    if(ctrl&&shift&&vk=='P'&&!modal&&!typing&&!guide.active&&!peek.shown()){
        action({A::Nav,Id(Page::Plugins)});return;
    }
    if(ctrl&&vk==VK_OEM_COMMA&&!modal&&!typing){if(shade.active)openPanelSettings();else go(Page::Settings);return;}
    if(searchFocus&&(vk==VK_DOWN||vk==VK_UP||vk==VK_TAB)){
        auto n=int(island.suggestions.size());
        if(n){
            bool reverse=vk==VK_UP||shift;
            island.choice=island.choice<0?(reverse?n-1:0):(island.choice+(reverse?n-1:1))%n;
        }
        request();return;
    }
    if(vk==VK_TAB){
        lostFocus();cycleFocus(shift);
        if(auto n=byKey(focus)){
            if(n->edit)action(n->action);
            if(dest.page==Page::Remix&&!modal&&scroller.has(n->bounds.cx(),n->bounds.cy())){
                auto area=scroller.intersect(pageContent());
                auto top=n->unclipped.y-area.y,bottom=n->unclipped.b()-area.b();
                if(!shift&&bottom>-65)setScroll(scroll.get()+bottom+84,false);
                if(shift&&top<65)setScroll(scroll.get()+top-84,false);
            }
        }
        return;
    }
    if(ctrl&&vk=='F'&&!modal&&(dest.page==Page::Settings||dest.page==Page::Plugins)&&!shade.active&&!pages.active()){
        if(searchFocus)dismissSearch();
        if(dest.page==Page::Plugins&&!extensions.selected.empty()){extensions.selected.clear();extensions.section=plugins::Overview;scroll.jump(0);}
        scroll.jump(0);typing=true;editIndex=99;focusField(true);return;
    }
    if(ctrl&&(vk=='K'||vk=='F')&&!modal){
        if(shade.active)toggleControls(false);
        if(pages.recent)toggleOverview(false);
        action(A::Search);focusField(true);return;
    }
    if(searchFocus||typing){
        if(vk==VK_RETURN){
            if(searchFocus){
                if(island.choice>=0)chooseSuggestion(island.choice);else submitSearch(query);
            }
            else if(dialog()==Dialog::Edit)action(A::SaveEdit);
            else if(dialog()==Dialog::VersionName)action({A::VersionAction,0,8});
            else if(dialog()==Dialog::NewList)action(A::Commit);
            else if(dialog()==Dialog::OnlineList)action(A::MusicCommit);
            else if(dialog()==Dialog::Source)action(A::StreamPlay);
            else if(dialog()==Dialog::LyricApi)action(A::SaveLyricApi);
            else if(dialog()==Dialog::Together)action({A::Listen,editIndex?Together::Join:Together::Create});
            else if(!modal&&dest.page==Page::Plugins&&editIndex>=200)
                action({A::Plugin,plugins::SaveField,editIndex-200});
            else if(!modal&&(dest.page==Page::Settings||dest.page==Page::Plugins)){typing=false;editor.release();KillTimer(hwnd,10);}
        }
        request();return;
    }
    if(auto n=byKey(focus);n&&keyboard){
        if(vk==VK_RETURN&&ctrl&&!modal&&!drag.active&&!n->disabled&&n->action.type==A::Select&&
           !together.guest()&&!roomSearch()&&!pages.active()&&!shade.active){
            action({shift?A::Append:A::AddNext,n->action.arg,-1-n->action.slot});
            return;
        }
        if(n->action.type==A::VideoMode&&!ctrl&&(vk==VK_LEFT||vk==VK_RIGHT)){
            action({A::VideoMode,vk==VK_LEFT?1u:2u});return;
        }
        if(n->action.type==A::SettingsSection&&!ctrl&&(vk==VK_LEFT||vk==VK_RIGHT||vk==VK_UP||vk==VK_DOWN)){
            cycleFocus(vk==VK_LEFT||vk==VK_UP,A::SettingsSection);
            if(auto tab=byKey(focus))activate(tab);
            return;
        }
        if(n->action.type==A::Reorder&&(vk==VK_UP||vk==VK_DOWN)){
            int from=n->action.slot,target=from+(vk==VK_UP?-1:1);
            if(target>=0&&target<int(items.size())){
                reorder.id=n->action.arg;
                orderRows(from,target);
                const auto area=scroller.intersect(pageContent());
                float stride=songStride();
                float top=rowsTop-area.y+(dest.page==Page::Queue?queueSections(false).top(target,stride):target*stride);
                if(top<scroll.get())setScroll(top,false);
                else if(top+stride>scroll.get()+area.h)setScroll(top+stride-area.h,false);
            }
            return;
        }
        if(vk==VK_RETURN||vk==VK_SPACE){activate(n);return;}
        if(n->range&&(vk==VK_HOME||vk==VK_END)){setValue(n->key,vk==VK_HOME?n->lo:n->hi);return;}
        if(n->range&&(vk==VK_UP||vk==VK_RIGHT||vk==VK_LEFT||vk==VK_DOWN)){
            double step=n->action.type==A::Volume?.05:n->action.type==A::Seek?5:n->action.type==A::Cache?8:1;
            setValue(n->key,n->value+((vk==VK_UP||vk==VK_RIGHT)?step:-step));return;
        }
        if(vk==VK_APPS){context(n->action);return;}
    }
    const bool remixKey=vk=='E'||(ctrl&&vk=='R');
    if(dialog()==Dialog::Together&&!drag.active){
        if(remixKey)roomAction({A::Listen,Together::Remix});
        else if(ctrl&&vk=='I')roomAction({A::Listen,Together::Copy});
        else if(vk==VK_SPACE||vk==VK_MEDIA_PLAY_PAUSE)roomAction({A::Listen,Together::Toggle});
        else if((ctrl&&vk==VK_LEFT)||vk==VK_MEDIA_PREV_TRACK)roomCommand(lan::Command::Previous);
        else if((ctrl&&vk==VK_RIGHT)||vk==VK_MEDIA_NEXT_TRACK)roomCommand(lan::Command::Next);
        else if(vk==VK_UP||vk==VK_DOWN)setVolume(volume+(vk==VK_UP?.05f:-.05f));
        else if(vk=='M')action(A::Mute);
        else if(vk==VK_NEXT||vk==VK_PRIOR){
            auto& list=menuScroll();
            list.to(list.goal()+(vk==VK_NEXT?.9:-.9)*list.page());request();
        }
        return;
    }
    if(modal||shade.active||pages.active()||drag.active)return;
    if(remixKey){action({A::Nav,Id(Page::Remix)});return;}
    if(upNext.open&&(vk==VK_HOME||vk==VK_END||vk==VK_NEXT||vk==VK_PRIOR)){
        auto& list=upNext.list;
        list.to(vk==VK_HOME?0:vk==VK_END?list.maximum():list.goal()+(vk==VK_NEXT?.9:-.9)*list.page());
        request();return;
    }
    switch(vk){
    case VK_SPACE:case VK_MEDIA_PLAY_PAUSE:play();break;
    case VK_LEFT:if(ctrl)skip(-1);else seek(position-5);break;
    case VK_RIGHT:if(ctrl)skip(1);else seek(position+5);break;
    case VK_UP:setVolume(volume+.05f);break;
    case VK_DOWN:setVolume(volume-.05f);break;
    case VK_MEDIA_PREV_TRACK:skip(-1);break;
    case VK_MEDIA_NEXT_TRACK:skip(1);break;
    case VK_HOME:setScroll(0);break;
    case VK_END:setScroll(maxScroll);break;
    case VK_NEXT:setScroll(scroll.goal()+scroller.h*.92);break;
    case VK_PRIOR:setScroll(scroll.goal()-scroller.h*.92);break;
    case 'L':if(ctrl)action({A::Like,current});else action(A::Lyrics);break;
    case 'M':action(A::Mute);break;
    case 'B':if(ctrl)addBookmark();break;
    case 'Q':go(Page::Queue);break;
    case 'O':if(ctrl)importDialog(shift);break;
    case 'N':if(ctrl)action(A::CreateList);break;
    case 'F':action(A::Expand);break;
    case 'S':action(A::Shuffle);break;
    case 'R':action(A::Repeat);break;
    case VK_BACK:back();break;
    default:break;
    }
    request();
}
}
