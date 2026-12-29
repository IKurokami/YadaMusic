// SPDX-License-Identifier: GPL-3.0-only
// Material store. Only local catalog data is used for curation and labels.
if(!canvas.bigSur){
    const bool discovery=s.filter==ext::Browse||s.filter==ext::Categories;
    if(discovery){
        float left=x;
        auto category=[&](Action a,View name,bool on){
            float width=std::min(w,std::max(72.f,canvas.text(name,{0,0,1200,30},14,{},620)+30));
            if(left+width>x+w+1){left=x;y+=39;}
            Rect tabBox{left,y,width,36};
            auto& n=node(a,tabBox,name,on);
            canvas.box(tabBox,18,theme.accent.alpha(.065f*n.hover.unit()));
            canvas.text(name,tabBox,14,on?theme.accent:theme.sub,on?700:550,Mid);
            if(on)canvas.box({left+15,y+34,width-30,3},1.5f,theme.accent);
            left+=width+5;
        };
        category(action(ext::Browse),L"For you",s.category.empty());
        std::set<std::string> categories;
        for(int i=0;i<int(s.entries.size());i++){
            auto& e=s.entries[i];auto& p=e.display();
            if(e.offered&&!e.blocked&&categories.insert(p.category).second)
                category(action(ext::Category,i),wide(p.category),s.category==p.category);
        }
        y+=53;
    }else if(s.filter==ext::Installed&&search.empty())pluginPanel(x,y,w);
    std::vector<int> rows;
    for(int i=0;i<int(s.entries.size());++i){
        auto& e=s.entries[i];auto& p=e.display();
        if(s.filter==ext::Installed&&!e.installed)continue;
        if(s.filter==ext::Updates&&(!e.update()||e.blocked))continue;
        if(discovery&&(!e.offered||e.blocked||(!s.category.empty()&&p.category!=s.category)))continue;
        if(!search.empty()&&!searchKey(wide(p.name+" "+p.category+" "+p.description+" "+p.author+" "+p.id)).contains(search))continue;
        rows.push_back(i);
    }
    if(s.filter==ext::Browse&&s.category.empty()&&search.empty()){
        for(int idx:rows){
            auto& p=s.entries[idx].display();
            if(!p.bundle||!p.bundle->images.contains("cover.png")||!p.compatible())continue;
            const bool wideCard=w>=690;
            const float height=wideCard?std::clamp(w*.225f,176.f,252.f):std::clamp(w*.33f,116.f,216.f);
            Rect card{x,y,w,height};
            auto& n=node(action(ext::Details,idx),card,L"Featured "+wide(p.name));
            canvas.box(card,24,mix(theme.tint,theme.accent,n.hover.unit()*.08f));
            float inset=wideCard?9.f:0.f;
            float cover=wideCard?w*.61f:w;
            pluginImage(p,"cover.png",{card.r()-cover+inset,y+inset,cover-2*inset,height-2*inset},wideCard?18.f:24.f);
            if(wideCard){
                float left=x+26,available=w-cover-35;
                canvas.text(L"Featured plugin",{left,card.cy()-72,available,22},13,theme.onTint,635);
                canvas.text(wide(p.name),{left,card.cy()-45,available,42},30,theme.onTint,750);
                canvas.text(wide(p.category+"   ·   "+p.author),{left,card.cy(),available,24},14,theme.onTint,510);
                Rect open{left,card.cy()+38,128,36};
                canvas.box(open,18,theme.accent);
                canvas.text(L"View plugin",{left+5,open.y,94,36},13,theme.onAccent,650,Mid);
                canvas.icon(ic::arrow_forward,{left+95,open.y,21,36},17,theme.onAccent);
            }
            y+=height+25;break;
        }
    }
    View heading=!search.empty()?L"Search results":s.filter==ext::Installed?L"Installed plugins":
        s.filter==ext::Updates?L"Available updates":L"Explore plugins";
    canvas.text(heading,{x+2,y,w-42,36},22,theme.ink,720);
    button(action(ext::Refresh),{x+w-36,y,36,36},ic::refresh,L"Refresh catalog",theme.low,theme.ink,18);
    y+=50;
    const int cols=w>=775&&rows.size()>1?2:1;
    const float tileW=(w-(cols-1)*22)/cols;
    int i=0;
    for(int idx:rows){
        auto& e=s.entries[idx];auto& p=e.display();
        Rect r{x+(i%cols)*(tileW+22),y,tileW,89};
        if(++i%cols==0)y+=98;
        if(screen(r).intersect(scroller).h<=0)continue;
        Rect tile=r;tile.w-=92;
        auto& n=node(action(ext::Details,idx),tile,wide(p.name));
        canvas.box(r,21,theme.ink.alpha(.045f*n.hover.unit()+.04f*n.press.unit()));
        Rect badge{r.x+4,r.cy()-35,70,70};
        if(!pluginImage(p,"icon.png",badge,17))pluginBadge(canvas,p,badge);
        auto label=e.blocked?L"Blocked":s.safe?L"View":!p.compatible()?L"Full only":e.update()?L"Update":
                   !e.installed?L"Install":e.enabled?L"Open":L"Enable";
        float space=tileW-182;
        canvas.text(wide(p.name),{r.x+88,r.y+7,space,27},17,theme.ink,695);
        canvas.text(wide(p.author+"  ·  "+p.category),{r.x+88,r.y+33,space,21},13,theme.sub,510);
        canvas.text(wide("v"+p.version+"  ·  "+(p.allows("native")?"C++":"Lua")),{r.x+88,r.y+55,space,20},12.5f,theme.sub,490);
        Rect tag{r.r()-90,r.cy()-17,84,34};
        auto op=e.blocked||s.safe||!p.compatible()?ext::Details:
                !e.installed||e.update()?ext::Install:e.enabled?ext::Preferences:ext::Toggle;
        Action tap=action(op,idx);
        if(op==ext::Preferences&&nativeUI&&!previewScope){
            for(int pos=0;auto slot=nativeUI->navigation(pos++);){
                if(slot->owner==p.id){
                    slot->bounds=screen(tag).intersect(scroller);
                    tap={A::NativeAccessory,slot->key};break;
                }
            }
        }
        if(op==ext::Details)canvas.box(tag,17,theme.low);
        else{
            auto& c=node(tap,tag,Str(label)+L" "+wide(p.name));
            canvas.box(tag.inset(c.press.unit()),17,mix(theme.tint,theme.accent,c.hover.unit()*.08f));
        }
        canvas.text(label,tag,13,theme.onTint,665,Mid);
    }
    if(i%cols)y+=98;
    if(!i)line(!search.empty()?L"No matching plugins":s.filter==ext::Updates?L"All plugins are up to date":L"No plugins here yet",55);
    if(s.filter==ext::Installed&&i)item(ext::AllOff,L"Disable all plugins");
    y+=14;
    canvas.text(s.status,{x+3,y,w-6,24},12.5f,theme.sub,495);y+=28;
    return;
}
