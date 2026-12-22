#include "ui/app.h"
#include <shobjidl.h>
#include <imm.h>
namespace pm {
void App::importDialog(bool folders,bool lyric){
    ComPtr<IFileOpenDialog> dlg;
    if(FAILED(CoCreateInstance(CLSID_FileOpenDialog,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&dlg)))){showToast(L"File picker unavailable");return;}
    DWORD options{};dlg->GetOptions(&options);
    dlg->SetOptions(options|FOS_FORCEFILESYSTEM|FOS_FILEMUSTEXIST|FOS_NOCHANGEDIR|
        (folders?FOS_PICKFOLDERS:0)|(lyric?0:FOS_ALLOWMULTISELECT));
    COMDLG_FILTERSPEC music[]={{L"Audio and playlists",L"*.mp3;*.wav;*.flac;*.m4a;*.aac;*.ogg;*.opus;*.wma;*.mp4;*.aif;*.aiff;*.ape;*.alac;*.m4b;*.m3u;*.m3u8;*.pls;*.oga;*.webm"},{L"All files",L"*.*"}};
    COMDLG_FILTERSPEC lines[]={{L"Lyrics",L"*.lrc;*.ttml;*.txt"}};
    if(!folders)dlg->SetFileTypes(lyric?1:2,lyric?lines:music);
    dlg->SetTitle(lyric?L"Import lyrics":folders?L"Add music folders":L"Add music or playlists");
    if(FAILED(dlg->Show(hwnd)))return;
    ComPtr<IShellItemArray> result;if(FAILED(dlg->GetResults(&result)))return;
    DWORD count=0;result->GetCount(&count);Paths paths;
    for(DWORD i=0;i<count;i++){
        ComPtr<IShellItem> item;PWSTR file=nullptr;
        if(SUCCEEDED(result->GetItemAt(i,&item))&&SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH,&file))){
            paths.emplace_back(file);CoTaskMemFree(file);
        }
    }
    if(!lyric){scan(std::move(paths),false);return;}
    if(!paths.empty()&&current)files.enqueue([this,id=current,path=paths.front()]{
        auto data=readText(path);auto value=parseLyrics(data);
        if(value.lines.empty())throw std::runtime_error("Empty or invalid lyrics file");
        auto dir=cfg.root/L"lyrics";fs::create_directories(dir);
        if(!writeText(dir/std::format(L"{}.lrc",id),data))throw std::runtime_error("Could not save lyrics");
        post([this,id,value=std::move(value)]()mutable{
            if(current==id){
                lyricRequest.request_stop();lyricRequest=std::stop_source{};textWaiting=lookup=lyricsNeedLength=false;
                setLyrics(std::move(value));
            }
        });
    });
}
void App::exportDialog(){
    for(auto id:items)if(auto t=song(id);t&&(t->online()||t->path.empty())){
        messageError(L"Export only local files. Streaming links stay protected in this profile.");return;
    }
    ComPtr<IFileSaveDialog> dlg;
    if(FAILED(CoCreateInstance(CLSID_FileSaveDialog,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&dlg))))return;
    COMDLG_FILTERSPEC type{L"UTF-8 playlist",L"*.m3u8"};dlg->SetFileTypes(1,&type);
    dlg->SetDefaultExtension(L"m3u8");dlg->SetFileName(dest.title.c_str());
    if(FAILED(dlg->Show(hwnd)))return;
    ComPtr<IShellItem> item;PWSTR path=nullptr;
    if(FAILED(dlg->GetResult(&item))||FAILED(item->GetDisplayName(SIGDN_FILESYSPATH,&path)))return;
    Str file(path);CoTaskMemFree(path);Str content=L"#EXTM3U\n";
    for(auto id:items)if(auto s=song(id))content+=s->path+L"\n";
    files.enqueue([this,file,content=std::move(content)]{
        if(!writeText(file,content))throw std::runtime_error("Playlist export failed");
        post([this]{showToast(L"Playlist exported");});
    });
}
Str& App::field(){
    if(searchFocus)return query;
    if(dialog()==Dialog::Together)return editIndex==2?together.term:editIndex?together.invite:together.name;
    if(dialog()==Dialog::Edit)return editIndex==0?title:editIndex==1?artist:album;
    return input;
}
void App::focusField(bool selectAll){
    if(!typing&&!searchFocus)return;
    const int id=searchFocus?1:10+int(dialog())*4+editIndex;
    editor.changed=[this]{textChanged();};
    editor.scrollKeys=dialog()==Dialog::Shortcuts;
    if(!editor.bound())textOffset=0;
    editor.bind(hwnd,id,field(),selectAll);
    editor.focus();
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
        if(dialog()==Dialog::Shortcuts)menuScroll().jump(0);
        if(dialog()==Dialog::Together&&editIndex==0)together.editedName=true;
        if(dialog()==Dialog::Together&&editIndex==2){
            together.lookup.request_stop();together.busy=false;
            together.choices.clear();menuScroll().jump(0);
            together.searchAt=onlineSuggestions&&s.size()>=2&&s.size()<=128&&!s.contains(L"://")?now()+.43:0;
        }
        if(searchFocus){
            island.dirty=true;island.energyUntil=now()+2.5;
            remoteSuggestions={};suggestionRequest.request_stop();KillTimer(hwnd,14);
            if(onlineSuggestions&&query.size()>=2)SetTimer(hwnd,14,260,nullptr);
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
        canvas.box(r,15,theme.low);canvas.box(r,15,selected?theme.accent:theme.muted,selected?2.f:1.f);r=r.inset(12);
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
    if(editor.composing())return;
    if(!modal&&peek.shown()){
        if(vk==VK_SHIFT||vk==VK_CONTROL||vk==VK_MENU)return;
        if(vk==VK_ESCAPE){
            if(keyboard)focusControl(peek.key);
            closePreview();return;
        }
        if(!ctrl&&vk==VK_TAB){
            if(!peek.held)cycleFocus(shift,A::Peek);
            return;
        }
        if(!ctrl&&keyboard&&(vk==VK_SPACE||vk==VK_RETURN)){
            if(auto n=byKey(focus);n&&n->action.type==A::Peek){
                activate(n);return;
            }
        }
    }
    if(!modal)closePreview();
    if(drag.type==Drag::Type::Rail||drag.type==Drag::Type::Shade){
        if(vk==VK_ESCAPE)cancelGesture();
        return;
    }
    if(vk==VK_F11&&(dialog()==Dialog::Together||
       (current&&!modal&&!typing&&!searchFocus&&!pages.active()&&!shade.active))){
        action(A::Fullscreen);return;
    }
    if(vk==VK_ESCAPE){
        if(mixDrag.held){cancelMixDrag();return;}
        if(!modal&&!immersive&&!coverLyrics&&!filter.empty()&&dest.page==Page::Library&&!searchFocus&&!shade.active&&!pages.active()&&!drag.active)action(A::ClearFilter);
        else back();return;
    }
    if(!loaded){
        if((vk==VK_SPACE||vk==VK_MEDIA_PLAY_PAUSE)&&loadError.empty())play();
        return;
    }
    if(vk==VK_F1&&!modal&&!searchFocus&&!typing&&!drag.active&&!mixDrag.held&&!pressed){
        action(A::Shortcuts);return;
    }
    if(dialog()==Dialog::Shortcuts){
        if(ctrl&&(vk=='F'||vk=='K')){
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
        if(vk=='T'){action(A::Listen);return;}
        if(vk=='G'&&!pages.active()&&!shade.active){openPulse();return;}
        if(vk=='D'){toggleDrawer(!pages.menu);return;}
        if(vk=='M'){toggleOverview(!pages.recent);return;}
        if(vk==VK_TAB){quickSwitch(shift?-1:1);return;}
    }
    if(pages.recent&&!drag.active){
        if(vk==VK_RIGHT||vk==VK_LEFT){stepRecent(vk==VK_LEFT?1:-1);focus=0;return;}
        if(vk==VK_DELETE||vk==VK_UP){forgetRecent(pages.slot(int(std::round(pages.offset.goal))));return;}
        if(vk==VK_RETURN&&(!focus||!keyboard)){chooseRecent(pages.slot(int(std::round(pages.offset.goal))));return;}
    }
    if(ctrl&&vk=='J'&&!modal&&!typing){toggleControls(!shade.active);return;}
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
                auto top=n->unclipped.y-scroller.y,bottom=n->unclipped.b()-scroller.b();
                if(!shift&&bottom>-65)setScroll(scroll.get()+bottom+84,false);
                if(shift&&top<65)setScroll(scroll.get()+top-84,false);
            }
        }
        return;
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
            else if(dialog()==Dialog::Together)action({A::Listen,editIndex==2?Together::Search:
                editIndex?Together::Join:Together::Create});
        }
        request();return;
    }
    if(auto n=byKey(focus);n&&keyboard){
        if(n->action.type==A::Reorder&&(vk==VK_UP||vk==VK_DOWN)){
            int from=n->action.slot,target=from+(vk==VK_UP?-1:1);
            if(target>=0&&target<int(items.size())){
                reorder.id=n->action.arg;
                orderRows(from,target);
                if(target*68<scroll.get())setScroll(target*68,false);
                else if(target*68+63>scroll.get()+scroller.h)setScroll(target*68+64-scroller.h,false);
            }
            return;
        }
        if(vk==VK_RETURN||vk==VK_SPACE){activate(n);return;}
        if(n->range&&(vk==VK_HOME||vk==VK_END)){setValue(n->key,vk==VK_HOME?n->lo:n->hi);return;}
        if(n->range&&(vk==VK_UP||vk==VK_RIGHT||vk==VK_LEFT||vk==VK_DOWN)){
            double step=n->action.type==A::Volume?.05:n->action.type==A::Seek?5:1;
            setValue(n->key,n->value+((vk==VK_UP||vk==VK_RIGHT)?step:-step));return;
        }
        if(vk==VK_APPS){context(n->action);return;}
    }
    if(dialog()==Dialog::Together&&!drag.active){
        if(ctrl&&vk=='I')roomAction({A::Listen,Together::Copy});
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
    case 'E':go(Page::Equalizer);break;
    case 'O':if(ctrl)importDialog(shift);break;
    case 'N':if(ctrl)action(A::CreateList);break;
    case 'F':action(A::Expand);break;
    case 'S':action(A::Shuffle);break;
    case 'R':if(ctrl)action({A::Nav,Id(Page::Remix)});else action(A::Repeat);break;
    case VK_BACK:back();break;
    default:break;
    }
    request();
}
}
