// SPDX-License-Identifier: GPL-3.0-only
// Plugin-provided content uses host navigation, metrics and accessibility.
if(tab==ex::Panel&&e.active()&&e.module&&!storeView.safe){
    auto content=nativePanel(e.installed.id);
    if(content.size()>=2&&content[0].kind=="pairing"&&content[1].kind=="pairing.network"){
        #include "plugin_pairing.inl"
        return;
    }
    if(!content.empty()&&content[0].kind=="spotify.auth"){
        #include "plugin_spotify.inl"
        return;
    }
    const float width=std::min(800.f,w),start=x+(w-width)/2;
    float cursor=start;
    auto flush=[&]{if(cursor>start){cursor=start;y+=50;}};
    for(size_t i=0;i<content.size();++i){
        const auto& part=content[i];
        auto nextIs=[&](std::string_view kind){return i+1<content.size()&&content[i+1].kind==kind;};
        if(part.kind=="paint.region"){
            flush();
            Rect region{start,y,width,std::clamp(float(part.slot),16.f,640.f)};
            if(visibleAt(region))nativeRegion(e.installed.id,part.label,region);
            y=region.b()+8;
            continue;
        }
        if(part.kind=="track.header"||(part.kind=="header"&&nextIs("tool"))){
            flush();
            float left=start,right=start+width;
            const bool artwork=part.kind=="track.header"&&current&&width>=370;
            const float height=part.body.empty()?40.f:52.f;
            const bool show=visibleAt({start,y,width,height});
            while(nextIs("tool")){
                const auto& tool=content[++i];
                const bool back=tool.body==L"back";
                if(right-left<150){ // Stack actions that do not fit beside the title.
                    if(visibleAt({start,y,width,36}))pill(act(ex::PanelAction,tool.slot),{start,y,width,36},0,
                        tool.label,theme.low,theme.ink,false,14);
                    y+=42;continue;
                }
                auto icon=back?ic::arrow_back:tool.body==L"refresh"?ic::refresh:tool.body==L"settings"?ic::settings:
                          tool.body==L"add"?ic::add:tool.body==L"search"?ic::search:ic::more_horiz;
                if(show)button(act(ex::PanelAction,tool.slot),{back?left:right-36,y+(height-36)/2,36,36},
                    icon,tool.label,{},material?theme.sub:blue,20);
                if(back)left+=42;else right-=40;
            }
            if(show){
                if(artwork){cover(current,{left,y+2,48,48},material?12.f:7.f);left+=62;}
                const float room=std::max(1.f,right-left-6);
                canvas.text(part.label,{left,y,room,part.body.empty()?height:30.f},23,theme.ink,720);
                if(!part.body.empty())canvas.text(part.body,{left,y+31,room,20},13,theme.sub,510);
            }
            y+=height+12;
            continue;
        }
        if(part.kind=="tab"){
            flush();
            float left=start;
            do{
                const auto& tabItem=content[i];
                auto label=View(tabItem.label);
                float tw=std::min(width,std::max(48.f,canvas.text(label,{0,0,800,24},14,{},650)+18));
                if(left+tw>start+width+.01f){left=start;y+=42;}
                Rect box{left,y,tw,40};
                if(visibleAt(box)){
                    const bool on=tabItem.body==L"selected";
                    auto& n=node(act(ex::PanelAction,tabItem.slot),box,label,on);
                    state(n,box.inset(2),material?14.f:7.f,blue);
                    const auto active=n.select.unit();
                    canvas.text(label,box.move(0,-1),14,mix(theme.sub,blue,active),on?670:550,Mid);
                    if(active>0)canvas.box(box.center((tw-12)*active,3).move(0,18),1.5f,blue.alpha(active));
                }
                left+=tw+7;
                if(!nextIs("tab"))break;
                ++i;
            }while(true);
            canvas.line(start,y+40,start+width,y+40,1,hair);
            y+=49;
            continue;
        }
        if(part.kind=="section"){
            flush();
            canvas.text(part.label,{start,y,width,36},15,theme.ink,670);
            y+=42;continue;
        }
        if(part.kind=="empty"){
            flush();
            const auto height=std::ceil(canvas.wrappedHeight(part.body,width,4000,14,490,Mid,0));
            canvas.text(part.label,{start,y+56,width,30},18,theme.ink,650,Mid);
            canvas.text(part.body,{start,y+92,width,height+2},14,theme.sub,490,Mid,0,true);
            y+=height+120;continue;
        }
        if(part.kind=="byline"&&(nextIs("post")||nextIs("post.expanded"))){
            flush();
            const auto& post=content[++i];
            const auto* foot=nextIs("foot")?&content[++i]:nullptr;
            const bool linked=foot&&foot->slot>0&&!foot->body.empty();
            const bool metric=foot&&!foot->label.empty();
            const float pad=width<360?40.f:54.f,diameter=pad-14;
            const float left=start+pad,room=std::max(1.f,width-pad);
            const float size=material?15.f:14.5f;
            const float fullHeight=std::ceil(canvas.wrappedHeight(post.body,room,40000,size,460,Left,0));
            const float folded=std::ceil(canvas.wrappedHeight(L"M\nM\nM\nM",room,400,size,460,Left,0));
            const bool fold=post.slot>0&&fullHeight>folded+2;
            const bool expandedPost=post.kind=="post.expanded";
            float shown=fullHeight;
            if(fold){
                auto& reveal=node({A::Text,Id(std::hash<Str>{}(part.label)),post.slot},{},L"",expandedPost);
                shown=std::lerp(folded,fullHeight,reduce?float(expandedPost):reveal.select.unit());
            }
            const float lines=shown+(fold?26.f:0.f);
            Rect area{start,y,width,38+lines+(linked?32.f:metric?23.f:0.f)};
            if(visibleAt(area)){
                View author=part.label;
                if(author.starts_with(L"@"))author.remove_prefix(1);
                profileAvatar({start,y+9,diameter,diameter},part.body,author,true);
                const float when=std::min(room*.4f,canvas.text(post.label,{0,0,500,20},12,{},480));
                const float authorWidth=std::max(1.f,room-when-10);
                float used=canvas.text(part.label,{left,y+7,authorWidth,21},14,theme.ink,670);
                canvas.text(post.label,{left+std::min(used,authorWidth)+10,y+8,when+1,20},12,theme.sub,480);
                if(shown<fullHeight)canvas.clip({left,y+31,room,shown});
                canvas.text(post.body,{left,y+31,room,fullHeight+1},size,theme.ink,460,Left,0,true);
                if(shown<fullHeight)canvas.unclip();
                if(fold){
                    Rect foldBox{left-5,y+31+shown,91,26};
                    View label=expandedPost?L"Show less":L"Read more";
                    auto& n=node(act(ex::PanelAction,post.slot),foldBox,label,expandedPost);
                    state(n,foldBox,9,blue);
                    canvas.text(label,foldBox.move(5,0),13,blue,620);
                }
                float x0=left,baseline=y+lines+34;
                if(metric){
                    const float maxMetric=std::min(96.f,room*.4f);
                    float amount=canvas.text(foot->label,{x0,baseline,maxMetric,24},12.5f,theme.sub,540);
                    x0+=std::min(amount,maxMetric)+18;
                }
                if(linked){
                    float bw=std::min(std::max(1.f,start+width-x0),canvas.text(foot->body,{0,0,500,24},13,{},620)+32);
                    Rect b{x0-6,baseline-3,bw,30};
                    auto& n=node(act(ex::PanelAction,foot->slot),b,foot->body);
                    state(n,b,material?14.f:6.f,blue);
                    canvas.text(foot->body,{x0,baseline,std::max(1.f,bw-28),24},13,blue,620);
                    animatedIcon(n,ic::chevron_right,{b.r()-21,baseline,17,24},15,blue);
                }
                canvas.line(left,area.b()+3,start+width,area.b()+3,1,hair);
            }
            y=area.b()+10;continue;
        }
        if(part.kind=="tool"||part.kind=="foot"||part.kind=="post")continue;
        if(part.kind=="button"){
            float bw=std::min(width,std::max(82.f,canvas.text(part.label,{0,0,1000,34},14,{},610)+30));
            if(cursor+bw>start+width)flush();
            Rect r{cursor,y,bw,34};
            if(visibleAt(r))pill(act(ex::PanelAction,part.slot),r,0,part.label,
                part.body==L"primary"?blue:theme.low,part.body==L"primary"?theme.onAccent:theme.ink,
                part.body==L"primary",14);
            cursor+=bw+8;
            continue;
        }
        flush();
        if(part.kind=="header"){
            canvas.text(part.label,{start,y,width,39},25,theme.ink,740);
            canvas.text(part.body,{start,y+40,width,24},14,theme.sub,510);
            y+=82;
            continue;
        }
        const bool comment=part.kind=="item",note=part.kind=="note";
        const float pad=comment?52.f:16.f;
        const float inner=width-pad-16;
        const float size=comment?15.f:14.f;
        auto h=part.body.empty()?0.f:std::ceil(canvas.wrappedHeight(part.body,inner,20000,size,490,Left,0));
        Rect r{start,y,width,48+h};
        if(visibleAt(r)){
            if(comment){
                auto tintSeed=std::hash<Str>{}(part.label);
                auto color=Color::rgb(uint32_t(tintSeed)&0xffffff);
                canvas.circle(start+18,y+28,18,mix(blue,color,.48f).alpha(.20f));
                auto first=part.label.starts_with(L"@")?1u:0u;
                if(part.label.size()>first){
                    auto initial=View(part.label).substr(first,part.label[first]>=0xd800&&part.label[first]<=0xdbff?2:1);
                    canvas.text(initial,{start,y+10,36,36},16,theme.ink,710,Mid);
                }
                canvas.line(start+pad,r.b()+2,start+width,r.b()+2,1,hair);
            }else canvas.box(r,canvas.bigSur?12:18,note?theme.low:blue.alpha(.095f));
            canvas.text(part.label,{start+pad,y+9,inner,23},14,comment||note?theme.ink:blue,670);
            if(h)canvas.text(part.body,{start+pad,y+33,inner,h+1},size,comment?theme.ink:theme.sub,490,Left,0,true);
        }
        y=r.b()+9;
    }
    flush();
    if(content.empty())prose(L"No content available.");
    return;
}
