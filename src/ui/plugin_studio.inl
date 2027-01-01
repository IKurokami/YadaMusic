// SPDX-License-Identifier: GPL-3.0-only
// Source is available on GitHub before install, locally afterwards.
void App::pluginStudio(float x,float& y,float w,plugins::Entry& e){
    namespace ex=plugins;
    auto& storeView=extensions;
    auto& p=e.display();
    auto tab=storeView.section;
    auto act=[](ex::Operation op,int i=0){return Action{A::Plugin,Id(op),i};};
    auto visibleAt=[&](Rect r){return screen(r).intersect(scroller).h>0;};
    auto row=[&](ex::Operation op,View label,int slot=0,bool accent=false){
        Rect b{x,y,w,40};y+=47;
        if(visibleAt(b))pill(act(op,slot),b,0,label,accent?theme.accent:theme.low,
            accent?theme.onAccent:op==ex::Remove?theme.red:theme.ink,accent,14);
    };
    auto headingText=[&](View label){
        y+=8;canvas.text(label,{x,y,w,34},18,theme.ink,720);y+=38;
    };
    auto prose=[&](View text,bool code=false){
        float size=code?13.f:14.5f;
        do{
            auto len=std::min(text.size(),size_t(std::max(12.f,(w-42)/(size*.56f))));
            while(len>1&&canvas.text(text.substr(0,len),{0,0,8000,24},size,{},500)>w-40)len=std::max<size_t>(1,len*9/10);
            if(len<text.size()&&len){
                auto space=text.substr(0,len).find_last_of(L" ");
                if(!code&&space!=View::npos&&space>0)len=space;
                if(text[len-1]>=0xd800&&text[len-1]<=0xdbff&&len>1)--len;
            }
            Rect area{x,y,w,code?21.f:23.f};
            if(visibleAt(area)){
                if(code)canvas.box(area,0,theme.low);
                canvas.text(text.substr(0,len),{x+(code?12.f:0.f),y,w-18,area.h},size,
                    code?theme.ink:theme.sub,500);
            }
            y+=area.h;
            text.remove_prefix(len);
        }while(!text.empty());
        if(!code)y+=6;
    };
    const bool material=!canvas.bigSur;
    const auto blue=material?theme.accent:Color::rgb(dark?0x429bff:0x007aff);
    const auto hair=theme.ink.alpha(.10f);
    #include "plugin_panel.inl"
    const ex::Operation tabs[]={ex::Overview,ex::Preferences,ex::Docs,ex::Code};
    const View captions[]={L"Overview",p.id=="native-smart-mix"?L"Mixes":L"Settings",L"Docs",L"Code"};
    float segment=std::min(material?122.f:95.f,w/4);
    auto& transition=storeMotionState.scene;
    int activeTab=int(std::find(std::begin(tabs),std::end(tabs),tab)-std::begin(tabs));
    if(activeTab<4){
        Rect selectedTab{x+activeTab*segment,y,segment-3,30};
        if(material)selectedTab={selectedTab.cx()-22,y+30,44,3};
        auto cursor=storeMotionState.tabs.update(selectedTab,dt,reduce||previewScope,moving);
        canvas.box(cursor,material?1.5f:6.f,material?blue:blue.alpha(.115f));
    }
    for(int i=0;i<4;i++){
        Rect r{x+i*segment,y,segment-3,30};
        auto& c=node(act(tabs[i]),r,captions[i],tab==tabs[i]);
        if(material){
            canvas.box(r,15,blue.alpha(.07f*c.hover.unit()));
        }else canvas.box(r,6,blue.alpha(.06f*c.hover.unit()));
        auto labelBox=reduce?r:r.move(0,c.press.unit()-c.hover.unit());
        canvas.text(captions[i],labelBox,w<455?11.f:13.f,mix(theme.sub,blue,c.select.unit()),tab==tabs[i]?680:500,Mid);
    }
    y+=material?55:43;
    bool tabChange=transition.kind==storeMotion::Change::Tab&&transition.active();
    if(tabChange&&!previewScope){
        float edge=screen({x,y-5,w,1}).y;
        storeMotionState.blendClip=mainRect.intersect({mainRect.x,edge,mainRect.w,mainRect.h});
    }
    auto contentMotion=storeEnter({x,y,w,scroller.h});
    const bool fontPreferences=tab==ex::Preferences&&e.installed.id=="native-fonts"&&!e.blocked&&!storeView.safe;
    if(tab==ex::Overview){
        float icon=material?(w>530?106.f:80.f):(w>530?95.f:72.f);
        Rect emblem{x,y,icon,icon};
        storeEmblem(p,emblem,emblem.w*.20f,true);
        float left=x+icon+21;
        canvas.text(wide(p.name),{left,y-3,w-icon-25,36},material&&w>540?29.f:w>540?23.f:19.f,theme.ink,730);
        if(material){
            canvas.text(wide(p.author),{left,y+34,w-icon-26,22},15,blue,680);
            canvas.text(wide(p.category+"  ·  "+p.license),{left,y+57,w-icon-26,22},13,theme.sub,490);
        }else canvas.text(wide(p.description),{left,y+27,w-icon-26,21},13.5f,theme.sub,470);
        if(!e.blocked&&!storeView.safe&&p.compatible()){
            bool get=!e.installed||e.update();
            Rect r{left,y+icon-28,94,28};
            if(material){
                float available=e.installed&&e.enabled&&!get?(w-12)*.5f:w;
                r={x+w-available,y+icon+17,available,43};
            }else if(icon<80)r.y+=10;
            auto label=get?(e.update()?L"Update":material?L"Install":L"Get"):e.enabled?L"Open":L"Enable";
            auto primary=act(get?ex::Install:e.enabled?ex::Preferences:ex::Toggle);
            // The first registered destination is also the Store's Open action.
            if(!get&&e.active()&&nativeUI&&!previewScope){
                for(int i=0;auto item=nativeUI->navigation(i++);){
                    if(item->owner!=p.id)continue;
                    item->bounds=screen(r).intersect(scroller);
                    primary={A::NativeAccessory,item->key};
                    if(cfg.pluginPage&&cfg.searchText.ends_with(L":open")&&
                       cfg.searchText==wide(p.id)+L":open"&&item->bounds.w>0&&item->bounds.h>0){
                        cfg.searchText.clear();
                        post([this,primary,id=p.id]{
                            if(dest.page==Page::Plugins&&extensions.selected==id&&!modal&&!guide.active)
                                action(primary);
                        });
                    }
                    break;
                }
            }
            if(!get&&e.active()&&e.panelOnly)primary=act(ex::Panel);
            auto& c=node(primary,r,label);
            float push=reduce?0:3*c.press.unit()-1.2f*c.hover.unit();
            auto face=r.center(r.w-2*push,r.h-push);
            canvas.box(face,material?face.h*.5f:11,blue.alpha(1-c.press.unit()*.25f));
            canvas.text(label,face,(material?15.f:13.f)-push*.22f,material?theme.onAccent:Color::rgb(0xffffff),680,Mid);
            if(e.installed&&e.enabled&&!get)
                pill(act(ex::Toggle),material?Rect{x,r.y,r.w,r.h}:Rect{r.r()+8,r.y,79,28},0,L"Disable",
                     material?theme.tint:theme.low,material?theme.onTint:theme.sub,false,material?15:12);
            if(material)y+=60;
        }
        y+=icon+22;
        if(e.update()&&!e.legacy){
            canvas.text(wide("Installed v"+e.installed.version+"    →    Available v"+p.version),{x,y,w,23},14,blue,640);
            y+=32;
        }
        if(!material)canvas.line(x,y,x+w,y,1,hair);
        size_t bytes=p.bytes?p.bytes:p.manifest.size();
        if(p.bundle){
            bytes=0;
            for(auto& [_,v]:p.bundle->files)bytes+=v.size();
            for(auto& [_,v]:p.bundle->images)bytes+=v.size();
        }
        const View titles[]={L"VERSION",L"DEVELOPER",L"CATEGORY",L"EDITION",L"FILES",p.bytes?L"DOWNLOAD":L"SOURCE"};
        Str values[]={wide(p.version),wide(p.author),wide(p.category),p.edition=="both"?L"Full + Lite":wide(p.edition),
            std::to_wstring(p.bundle?p.bundle->files.size()+p.bundle->images.size():std::max(1u,p.fileCount)),std::to_wstring((bytes+1023)/1024)+L" KB"};
        if(material){
            const View fields[]={L"Version",L"Edition",L"Files",p.bytes?L"Download":L"Source size"};
            const int columns[]={0,3,4,5};
            float spacing=w/4;
            for(int i=0;i<4;++i){
                float start=x+spacing*i;
                if(i)canvas.line(start,y+6,start,y+37,1,hair);
                canvas.text(values[columns[i]],{start,y,spacing,22},14,theme.ink,675,Mid);
                canvas.text(fields[i],{start,y+22,spacing,21},12,theme.sub,510,Mid);
            }
            y+=67;
        }else{
        auto cols=w<660?3:6;
        float cell=w/cols;
        for(int i=0;i<6;++i){
            float leftX=x+cell*(i%cols),top=y+62*(i/cols);
            if(i%cols)canvas.line(leftX,top+12,leftX,top+51,1,hair);
            auto statMotion=storeEnter({leftX,top,cell,62},i+1);
            canvas.text(titles[i],{leftX,top+9,cell,17},10,theme.sub,620,Mid);
            canvas.text(values[i],{leftX+3,top+25,cell-6,27},14,theme.ink,640,Mid);
        }
        y+=62*(6/cols);canvas.line(x,y,x+w,y,1,hair);y+=19;
        }
        canvas.text(L"What's New",{x,y,w-120,29},18,theme.ink,710);
        canvas.text(wide("Version "+p.version),{x+w-120,y,120,29},12,theme.sub,510,Right);
        y+=35;prose(wide(p.changes));y+=9;
        canvas.line(x,y,x+w,y,1,hair);
    }else if(!fontPreferences){
        storeEmblem(p,{x,y,32,32},7,true);
        canvas.text(wide(p.name),{x+42,y,w-128,32},21,theme.ink,740);
        if(e.installed&&!e.blocked&&!storeView.safe)
            pill(act(e.update()?ex::Install:ex::Toggle),{x+w-84,y,84,28},0,e.update()?L"Update":e.enabled?L"Disable":L"Enable",theme.low,blue,false,13);
        y+=37;
    }

    if(storeView.safe)prose(L"Safe mode · plugins are disabled.");
    if(e.blocked)prose(L"Withdrawn by the maintainer.");
    if(!p.compatible())prose(L"Unavailable for this version or edition.");
    if(!e.error.empty())prose(wide(e.error));
    if(e.installed.review<0)prose(e.localBuild.empty()?L"Local development preview":L"Installed locally from Plugin Studio");
    if(tab==ex::Preferences){
        if(!e.installed){prose(L"Install this plugin to change its settings.");return;}
        if(storeView.safe||e.blocked||e.legacy){
            row(ex::Remove,L"Uninstall "+wide(e.installed.name));return;
        }
        if(e.update())prose(L"Editing installed version "+wide(e.installed.version));
        if(e.installed.id=="native-smart-mix")return smartRender(x,y,w,e);
        if(e.installed.options.empty())prose(L"This plugin has no configurable fields.");
        if(e.active()&&e.installed.allows("overlay")&&!storeView.safe){
            Rect stageBox{x,y,w,155};
            canvas.box(stageBox,material?18:10,theme.low);
            auto viewport=screen(stageBox);
            if(!previewScope&&viewport.intersect(scroller).h>135)pluginStage=viewport;
            canvas.text(L"Live preview",{x+16,y+10,w-32,20},13,theme.sub,640);
            y+=167;
        }
        if(fontPreferences)return fontSettings(x,y,w,e);
        std::string group;
        int index=0;
        for(auto& o:e.installed.options){
            if(!o.when.empty()){
                auto split=o.when.find('=');
                auto dep=std::ranges::find(e.installed.options,o.when.substr(0,split),&plugins::Option::key);
                if(dep==e.installed.options.end()||e.option(*dep)!=o.when.substr(split+1)){++index;continue;}
            }
            if(o.group!=group){group=o.group;if(!group.empty())headingText(wide(group));}
            int base=64*index++;
            auto value=e.option(o);
            int selected=int(std::ranges::find(o.choices,value)-o.choices.begin());
            int n=int(o.choices.size());
            if(e.active()&&e.module&&std::ranges::find(e.module->roomEffects,o.key)!=e.module->roomEffects.end()){
                bool singing=e.module->roomEffects[1]==o.key;
                if(singing&&!fullEdition)continue;
                int cols=std::clamp(int(w/100.f),2,n);
                if(cols<n){int lines=(n+cols-1)/cols;cols=(n+lines-1)/lines;}
                float cell=(w+8)/cols;
                auto settingTitle=wide(o.label);
                canvas.text(settingTitle,{x,y,w,30},16,theme.ink,680);
                y+=34;
                for(int c=0;c<n;++c){
                    Rect tile{x+(c%cols)*cell,y+(c/cols)*108.f,cell-8,100};
                    if(!visibleAt(tile))continue;
                    auto label=wide(o.choices[c]);
                    auto& ctl=node(act(ex::Choose,base+c),tile,settingTitle+L" · "+label,c==selected);
                    bool on=c==selected;
                    canvas.box(tile,13,on?blue:theme.low);
                    auto previewBox=Rect{tile.x+3,tile.y+3,tile.w-6,67};
                    canvas.mask(previewBox,10);
                    nativeRegion(e.installed.id,L"preview."+wide(o.key)+L"."+std::to_wstring(c),previewBox);
                    canvas.unmask();
                    if(on){
                        auto mark=Rect{previewBox.r()-23,previewBox.y+4,19,19};
                        canvas.circle(mark.cx(),mark.cy(),9.5f,blue);
                        canvas.icon(ic::check,mark,14,theme.onAccent,true);
                    }
                    state(ctl,tile,13,theme.ink);
                    canvas.text(label,{tile.x,tile.y+70,tile.w,28},13,on?theme.onAccent:theme.ink,on?690:550,Mid);
                }
                y+=108*((n+cols-1)/cols)+4;
                continue;
            }
            float height=o.hint.empty()?56.f:76.f;
            bool longRow=o.kind=="choice"&&(n>3||w<600);
            int columns=std::max(2,std::min(n,int(w/104)));
            if(longRow&&columns<n){int lines=(n+columns-1)/columns;columns=(n+lines-1)/lines;}
            if(longRow)height+=40*((n+columns-1)/columns);
            Rect area{x,y,w,height};y+=height+6;
            if(!visibleAt(area))continue;
            auto rowMotion=storeEnter(area,index);
            canvas.box(area,canvas.bigSur?sur::tileRadius(area):20.f,theme.low);
            auto cy=area.y+27;
            auto maxLabel=longRow?w-32:w*.44f;
            canvas.text(wide(o.label),{x+15,cy-16,maxLabel,32},15,theme.ink,650);
            if(!o.hint.empty())canvas.text(wide(o.hint),{x+15,area.y+43,w-30,23},12.5f,theme.sub);
            if(o.kind=="text"){
                int id=200+index-1;
                bool activeField=typing&&!modal&&!searchFocus&&editIndex==id;
                Rect box{x+w*.41f,cy-17,w*.59f-93,34};
                auto& ctl=node({A::Field,Id(id)},box,wide(o.label));ctl.edit=true;
                canvas.box(box,9,theme.surface);
                if(activeField){focus=ctl.key;editText(box.inset(7),storeView.draft,theme.ink,theme.accent);}
                else canvas.text(wide(value),box.inset(7),14,theme.ink);
                if(activeField)pill(act(ex::SaveField,index-1),{area.r()-84,cy-17,72,34},0,L"Save",theme.accent,theme.onAccent,true,13);
            }else if(o.kind=="toggle"){
                bool on=value=="On";
                Rect toggle{x+w-64,cy-14,49,28};
                // Keep the control identity stable as the next value flips.
                auto& control=node(act(ex::Choose,base),toggle,wide(o.label),on);
                control.action.slot=base+1-selected;
                if(canvas.bigSur)sur::toggle(canvas,toggle,theme,control.select.unit(),control.press.unit());
                else{
                    canvas.box(toggle,14,mix(theme.sub.alpha(.43f),theme.accent,control.select.unit()));
                    canvas.circle(toggle.cx()+20*control.select.unit()-10,cy,11,Color::rgb(0xffffff));
                    state(control,toggle,14,theme.accent,false);
                }
            }else if(o.kind=="range"||(!longRow&&o.kind=="color"&&n*38>w*.5f)){
                float width=std::min(225.f,w*.49f),left=x+w-width-15;
                canvas.text(wide(value),{left,cy-21,width,23},14,theme.ink,650,Mid);
                float track=width/(n-1);
                float trackX=left+track*selected;
                if(index<=int(std::size(storeMotionState.choices)))
                    trackX=storeMotionState.choices[index-1].update({trackX,cy,1,1},dt,reduce||previewScope||cfg.preview,moving).x;
                if(canvas.bigSur)sur::slider(canvas,{left-4,cy+1,width+8,20},(trackX-left)/width,theme.accent,theme.muted,false);
                else{
                    canvas.box({left,cy+9,width,5},2,theme.sub.alpha(.23f));
                    if(trackX>left)canvas.box({left,cy+9,trackX-left,5},2,theme.accent);
                    canvas.circle(trackX,cy+11,7,theme.accent);
                }
                for(int c=0;c<n;c++){
                    float a=left+track*std::max(0.f,c-.5f),b=left+track*std::min(n-1.f,c+.5f);
                    node(act(ex::Choose,base+c),{a,cy-3,b-a,26},wide(o.label+" "+o.choices[c]),c==selected);
                }
            }else if(o.kind=="color"){
                for(int c=0;c<n;c++){
                    Rect slot{x+w-14-(n-c)*36.f,cy-17,34,34};
                    auto& ctl=node(act(ex::Choose,base+c),slot,wide(o.choices[c]),c==selected);
                    canvas.circle(slot.cx(),cy,13,Color::rgb(strtoul(o.choices[c].c_str()+1,nullptr,16)));
                    if(c==selected)canvas.icon(ic::check,slot,18,Color::rgb(0xffffff));
                    state(ctl,slot,17,theme.accent,false);
                }
            }else{
                const float width=longRow?w-22:w*.51f;
                float cell=width/(longRow?columns:n);
                auto slotFor=[&](int c){
                    float left=longRow?x+11+cell*(c%columns):x+w-width-11+c*cell;
                    float top=longRow?area.y+(o.hint.empty()?46:66)+40*(c/columns):cy-17;
                    return Rect{left+2,top,cell-4,34};
                };
                const float radius=canvas.bigSur?6.f:17.f;
                for(int c=0;c<n;c++)canvas.box(slotFor(c),radius,theme.surface);
                auto marker=slotFor(selected);
                if(index<=int(std::size(storeMotionState.choices)))
                    marker=storeMotionState.choices[index-1].update(marker,dt,reduce||previewScope||cfg.preview,moving);
                canvas.box(marker,radius,theme.accent);
                for(int c=0;c<n;c++){
                    auto slot=slotFor(c);
                    auto label=wide(o.choices[c]);
                    auto& ctl=node(act(ex::Choose,base+c),slot,label,c==selected);
                    state(ctl,slot,radius,theme.ink);
                    float overlap=std::clamp(marker.intersect(slot).w/slot.w,0.f,1.f)*
                                  std::clamp(marker.intersect(slot).h/slot.h,0.f,1.f);
                    canvas.text(label,slot.move(0,reduce?0:ctl.press.unit()),13,
                                mix(theme.ink,theme.onAccent,flow::smooth(overlap)),610,Mid);
                }
            }
        }
        y+=12;
        if(!e.installed.options.empty())row(ex::ResetOptions,L"Restore defaults");
        if(e.prior)row(ex::Rollback,L"Roll back to "+wide(e.prior.version));
        row(ex::Remove,L"Uninstall "+wide(e.installed.name));return;
    }
    if(tab==ex::Docs||tab==ex::Code){
        if(!p.object.empty()){
            prose(tab==ex::Docs?wide(p.description):L"Source files are downloaded with the plugin. You can review them on GitHub before installation.");
            row(ex::Source,L"Review on GitHub");
            return;
        }
        if(!p.bundle){
            prose(tab==ex::Docs?wide(p.description):wide(p.source.empty()?p.manifest:p.source),tab==ex::Code);return;
        }
        std::vector<std::string> names;
        for(auto& [name,_]:p.bundle->files)if((tab==ex::Docs)==name.ends_with(".md"))names.push_back(name);
        if(names.empty()){prose(wide(p.description));return;}
        if(storeView.file<0||size_t(storeView.file)>=names.size())storeView.file=0;
        float left=x;
        for(int i=0;i<int(names.size());++i){
            auto label=wide(names[i]);float size=std::min(w,36+canvas.text(label,{0,0,2000,22},13,{},600));
            if(left+size>x+w+1){y+=39;left=x;}
            pill(act(ex::File,i),{left,y,size,32},0,label,i==storeView.file?theme.tint:theme.low,
                i==storeView.file?theme.onTint:theme.sub,i==storeView.file,13);
            left+=size+6;
        }
        y+=48;
        auto text=wide(p.bundle->files.at(names[storeView.file]));
        std::vector<View> lines;
        for(View rest=text;!rest.empty();){
            auto len=rest.find('\n');
            lines.push_back(rest.substr(0,len));
            if(len==View::npos)break;
            rest.remove_prefix(len+1);
        }
        int count=int(lines.size());
        int page=std::clamp(storeView.sheet,0,std::max(0,(count-1)/72));
        if(count>72){
            if(page)button(act(ex::PreviousFile),{x,y,35,34},ic::arrow_back,L"Previous lines",theme.low,theme.ink,18);
            if((page+1)*72<count)button(act(ex::NextFile),{x+w-36,y,35,34},ic::chevron_right,L"Next lines",theme.low,theme.ink,18);
            canvas.text(std::to_wstring(page*72+1)+L" – "+std::to_wstring(std::min(count,(page+1)*72))+L" / "+std::to_wstring(count),
                {x+39,y,w-78,34},13,theme.sub,550,Mid);y+=42;
        }
        for(int i=page*72;i<std::min(count,(page+1)*72);++i){
            auto v=lines[i];
            if(tab==ex::Docs&&v.starts_with(L"#"))headingText(v.substr(std::min(v.find_first_not_of(L"# "),v.size())));
            else if(tab==ex::Docs&&v.empty())y+=4;
            else prose(v,tab==ex::Code);
        }
        return;
    }
    if(p.bundle&&!p.bundle->images.empty()){
        std::vector<std::string> gallery;
        for(auto& [key,_]:p.bundle->images)if(key!="sprites.png"&&key!="icon.png")gallery.push_back(key);
        if(!gallery.empty()){
            auto count=int(gallery.size());
            headingText(L"Preview");
            int n=w>525?std::min(count,2):1;
            float width=(w-(n-1)*12)/n,height=std::min(width/3,300.f);
            for(int i=0;i<n;i++){
                auto index=(storeView.gallery+i)%count;
                Rect tile{x+i*(width+12),y,width,height};
                pluginImage(p,gallery[index],tile,8);
                if(count>n)node(act(ex::Gallery,(index+1)%count),tile,L"Next image");
            }
            y+=height+15;
        }
    }
    if(p.bundle)for(auto& block:p.bundle->panels){
        headingText(wide(block.heading));
        if(!block.image.empty()){
            float h=std::min(260.f,w*.42f);
            if(visibleAt({x,y,w,h}))pluginImage(p,block.image,{x,y,w,h},16);
            y+=h+9;
        }
        if(!block.text.empty())prose(wide(block.text));
    }
    headingText(L"About");
    prose(wide(p.description));
    if(e.active()&&!storeView.safe){
        for(int i=0;i<8;++i)if(!e.commands[i].empty())row(ex::RunCommand,e.commands[i],i+1,true);
        if(!e.button.empty())row(ex::Command,e.button,int(&e-extensions.entries.data()),true);
        if(!e.title.empty())headingText(e.title);
        if(!e.note.empty())prose(e.note);
        if(e.installed.bundle&&!e.installed.bundle->stations.empty()){
            headingText(L"Music sources");int i=0;
            for(auto& st:e.installed.bundle->stations){
                row(ex::StationPlay,wide(st.title+"   /   "+st.url.substr(8,st.url.find('/',8)-8)),i++);
            }
        }
    }
    headingText(L"Compatibility");
    if(p.allows("native")&&p.review>=0)prose(wide("Signed C++ module   /   ABI 1   /   Windows x64   /   "+p.license));
    else prose(wide("YadaMusic API "+std::to_string(p.api)+"   /   "+p.license));
    headingText(L"Permissions");
    for(auto& permission:p.permissions)prose(permission=="native"?L"Full access to the player and your Windows account":wide(permission));
    if(p.allows("native")&&p.bundle)row(ex::Code,L"View plugin source");
    else if(p.review>=0)row(ex::Source,p.review?L"View reviewed changes":L"View on GitHub");
    row(ex::Report,L"Report a problem");
    if(e.installed)row(ex::Remove,L"Uninstall "+wide(e.installed.name));
}
