// SPDX-License-Identifier: GPL-3.0-only
void App::pluginCode(plugins::Entry& entry){
    namespace ex=plugins;
    auto& storeView=extensions;
    auto& p=entry.display();
    auto entries=ex::projectTree(p);
    if(entries.empty())return;
    const int currentFile=std::clamp(storeView.file,0,int(entries.size())-1);
    auto& file=entries[currentFile];
    auto act=[](ex::Operation op,int slot=0){return Action{A::Plugin,Id(op),slot};};
    const auto clean=Color::rgb(dark?0x202328:0xffffff);
    const auto panelColor=Color::rgb(dark?0x272b30:0xf2f3f6);
    const auto lineColor=theme.ink.alpha(.11f);
    auto blue=Color::rgb(dark?0x79baff:0x225fbe);
    translate();
    auto full=pageContent().inset(9);
    if(canvas.bigSur&&mainRect.x>=150){
        full.h+=full.y-mainRect.y-8;full.y=mainRect.y+8;
    }
    const float rail=mainRect.x>=150||full.w<540?0.f:std::clamp(full.w*.23f,172.f,252.f);
    const float codeLeft=full.x+rail,width=full.w-rail;
    const auto oldClip=hitClip;
    hitClip=full;
    canvas.box(full,10,panelColor);
    const float header=full.y+42,footer=full.b()-28;
    Rect tree{full.x,header,rail,footer-header};
    if(rail){
        int fileCounts[4]{};
        for(auto& row:entries)++fileCounts[row.group];
        canvas.icon(ic::folder_open,{full.x+6,full.y+4,34,34},18,theme.sub);
        canvas.text(wide(p.name),{full.x+46,full.y,rail-54,42},15,theme.ink,720);
        #include "plugin_tree.inl"
        canvas.line(codeLeft,full.y,codeLeft,footer,1,lineColor);
    }else if(mainRect.x<150&&!previewScope)pluginTreeBounds={};
    // File tabs, breadcrumbs and status are outside the scrolling document.
    float left=codeLeft+5;
    const int tabs=std::clamp(int((full.r()-left-66)/137),1,int(entries.size()));
    const int firstTab=std::clamp(currentFile-tabs/2,0,int(entries.size())-tabs);
    const float tabW=std::min(180.f,(full.r()-left-66)/tabs);
    for(int i=firstTab;i<firstTab+tabs;i++){
        auto name=wide(entries[i].name);
        Rect r{left,full.y+3,tabW-1,39};
        auto& n=node(act(ex::File,i),r,name,i==currentFile);
        canvas.box(r,5,mix(theme.ink.alpha(.05f*n.hover.unit()),clean,n.color.unit()));
        if(!reduce)r=r.move(0,1.6f*n.press.unit()-1.4f*n.hover.unit());
        if(i==currentFile){
            auto cursor=storeMotionState.files.update({r.x+3,r.y,r.w-6,2},dt,reduce||previewScope,moving);
            canvas.box(cursor,1,blue);
        }
        canvas.icon(entries[i].group==3?ic::tune:entries[i].group==1?ic::grid_view:ic::lyrics,
                    {left+5,r.y,24,39},15,entries[i].group==3?theme.sub:blue);
        canvas.text(name,{left+31,r.y,tabW-38,39},12.5f,i==currentFile?theme.ink:theme.sub,560);
        left+=tabW;
    }
    if(firstTab>0)button(act(ex::File,currentFile-1),{full.r()-63,full.y+6,28,30},ic::chevron_left,L"Previous file",{},theme.ink,17);
    if(firstTab+tabs<int(entries.size()))button(act(ex::File,currentFile+1),{full.r()-34,full.y+6,28,30},ic::chevron_right,L"Next file",{},theme.ink,17);
    canvas.box({codeLeft+1,header,width-1,footer-header},0,clean);
    canvas.line(full.x,header,full.r(),header,1,lineColor);
    canvas.text(wide(p.id+"   ›   "+file.name),{codeLeft+15,header,width-30,31},12,theme.sub,530);
    canvas.line(codeLeft,header+31,full.r(),header+31,1,lineColor);
    canvas.line(full.x,footer,full.r(),footer,1,lineColor);
    auto& copy=node(act(ex::EditCopy),{full.x+4,footer,142,28},L"Edit local copy");
    state(copy,copy.bounds,6,blue);
    canvas.icon(ic::edit,{full.x+9,footer,20,28},14,blue);
    canvas.text(L"Edit local copy",{full.x+33,footer,108,28},12,blue,650);
    View language=file.group==1?L"PNG":file.group==2?L"Markdown":file.name.ends_with(".lua")?L"Lua":
                  file.name.ends_with(".json")?L"JSON":file.name=="CMakeLists.txt"?L"CMake":L"C++";
    auto status=std::to_wstring(currentFile+1)+L" / "+std::to_wstring(entries.size())+L"      "+Str(language);
    if(file.group!=1)status+=L"      UTF-8";
    canvas.text(status,{full.x+150,footer,full.w-164,28},12,theme.sub,540,Right);
    scroller={codeLeft+1,header+32,width-1,std::max(1.f,footer-header-32)};
    rowsTop=scroller.y;canScroll=true;
    hitClip=scroller;canvas.clip(scroller);
    float y=scroller.y+10;
    auto visibleAt=[&](Rect r){return screen(r).intersect(scroller).h>0;};
    translate(0,-scroll.get());
    if(!previewScope){
        if(storeMotionState.scene.kind==storeMotion::Change::File)storeMotionState.blendClip=scroller;
        place(pose.then(storeMotionState.scene.enter(scroller)));
    }
    if(file.group==1){
        auto height=std::min(scroller.h-18,std::min(width*.55f,440.f));
        pluginImage(p,file.name,{codeLeft+12,y,width-24,height},9);y+=height;
    }else{
    auto content=wide(p.bundle->files.at(file.name));
    const auto keyword=Color::rgb(dark?0xff82b1:0xaf1b68),literal=Color::rgb(dark?0xff9586:0xbd331e),
        numberColor=Color::rgb(dark?0xbab1ff:0x4530bd),functionColor=Color::rgb(dark?0x72dacd:0x177f89);
    int line=0;
    const float font=width<600?12.5f:14.f;
    const float cell=canvas.text(L"0000000000",{0,0,500,24},font,{},450,Left,MonoFace)/10;

    const size_t columns=size_t(std::max(8.f,std::floor((width-62)/cell)));
    for(View rest=content;!rest.empty();){
        auto len=rest.find(L'\n');
        auto v=rest.substr(0,len);
        if(len==View::npos)rest={};else rest.remove_prefix(len+1);
        ++line;
        bool first=true,comment=false;
        do{
            auto n=std::min(columns,v.size());
            if(n<v.size()){
                auto boundary=v.substr(0,n).find_last_of(L" ,.;(){}");
                if(boundary!=View::npos&&boundary>n/2)n=boundary+1;
            }
            if(n<v.size()&&n&&v[n-1]>=0xd800&&v[n-1]<0xdc00)--n;
            auto chunk=v.substr(0,n);v.remove_prefix(n);
            auto commentPrefix=p.allows("native")?L"//":L"--";
            if(visibleAt({codeLeft,y,width,20})){
                if(first)canvas.text(std::to_wstring(line),{codeLeft+2,y,36,20},12,theme.sub.alpha(.72f),460,Mid,MonoFace);
                for(size_t i=0;i<n;){
                    size_t j=i+1;Color ink=theme.ink;
                    wchar_t c=chunk[i];
                    if(c==L' '){i=j;continue;}
                    if(comment||chunk.substr(i).starts_with(commentPrefix)||file.group==2){comment=true;j=n;ink=theme.sub;}
                    else if(c==L'"'||c==39){
                        ink=literal;
                        while(j<n){auto ch=chunk[j++];if(ch==c)break;if(ch==92&&j<n)++j;}
                    }else if(iswalnum(c)||c==L'_'){
                        while(j<n&&(iswalnum(chunk[j])||chunk[j]==L'_'))++j;
                        auto word=chunk.substr(i,j-i);
                        static constexpr View keys[]={L"local",L"if",L"else",L"then",L"end",L"for",L"return",L"function",L"while",L"do",L"true",L"false",L"nil",L"and",L"or",L"not",L"in",L"elseif",L"struct",L"class",L"auto",L"const",L"constexpr",L"static",L"namespace",L"using",L"double",L"int",L"bool",L"void",L"template",L"try",L"catch"};
                        if(iswdigit(c))ink=numberColor;
                        else if(std::ranges::find(keys,word)!=std::end(keys))ink=keyword;
                        else if(j<n&&chunk[j]==L'(')ink=functionColor;
                    }
                    canvas.text(chunk.substr(i,j-i),{codeLeft+45+cell*i,y,cell*(j-i)+3,20},font,ink,450,Left,MonoFace);
                    i=j;
                }
            }
            if(!v.empty()&&chunk.starts_with(commentPrefix))comment=true;
            first=false;y+=20;
        }while(!v.empty());
    }
    }
    translate();canvas.unclip();hitClip=oldClip;
    contentBottom=y+12;
    maxScroll=std::max(0.f,contentBottom-scroller.b());
    scroll.bounds(maxScroll,scroller.h,reduce);
    moving|=scroll.active();
}
