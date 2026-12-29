// SPDX-License-Identifier: GPL-3.0-only
// Plugin-provided content uses host navigation, metrics and accessibility.
if(tab==ex::Panel&&e.active()&&e.module&&!storeView.safe){
    auto content=nativePanel(e.installed.id);
    const float width=std::min(800.f,w),start=x+(w-width)/2;
    float cursor=start;
    auto flush=[&]{if(cursor>start){cursor=start;y+=50;}};
    for(auto& part:content){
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
                auto seed=std::hash<Str>{}(part.label);
                auto color=Color::rgb(uint32_t(seed)&0xffffff);
                canvas.circle(start+18,y+28,18,mix(blue,color,.48f).alpha(.20f));
                auto i=part.label.starts_with(L"@")?1u:0u;
                if(part.label.size()>i){
                    auto initial=View(part.label).substr(i,part.label[i]>=0xd800&&part.label[i]<=0xdbff?2:1);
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