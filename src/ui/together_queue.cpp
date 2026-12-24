// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "ui/room_icons.h"

namespace pm {
namespace {
Part placementButton(Action action,lan::Placement position,Tone tone,bool selected=false){
    auto item=roomIcons::placement(position);
    return {action,item.icon,item.label,selected,tone,true,1,false,false,item.compact};
}
}

void App::roomRequestDetail(const lan::Suggestion& req,Rect r,float s){
    using T=Together;
    auto& t=together;auto& room=t.status;
    auto motionIn=motion(r,t.tab.unit(),0,flow::Axis::None);
    auto ink=theme.ink,sub=ink.alpha(.76f),accent=theme.accent;
    auto sender=room.member(req.member);
    int id=int(req.id);
    auto controls=Rect{r.x,r.b()-45*s,r.w,45*s};
    Rect top{r.x,r.y,r.w,45*s};
    groupCell(top,{22*s,6*s},theme.surface.alpha(.66f));
    button({A::Listen,T::Inbox},{r.x+4*s,r.y+3*s,39*s,39*s},ic::arrow_back,L"Back to requests",{},ink,20*s);
    canvas.text(L"Song request",{r.x+46*s,r.y,r.w-98*s,top.h},15*s,ink,680);
    if(t.hosting)button({A::Listen,T::Reject,id},{top.r()-44*s,top.y+3*s,39*s,39*s},
        ic::close,L"Decline request",{},theme.red,20*s);
    auto body=Rect{r.x,top.b()+3*s,r.w,controls.y-top.b()-10*s};
    groupCell(body,{6*s,22*s},theme.surface.alpha(.63f));
    auto edge=std::min({body.w-46*s,166*s,std::max(48*s,body.h-160*s)});
    float y=body.y+std::max(9*s,(body.h-edge-138*s)*.44f);
    auto photo=Rect{body.cx()-edge/2,y,edge,edge};
    canvas.form(photo.inset(-4*s),theme.tint,shape::Form::SoftSquare,t.tab.unit(),0,shape::Start::Circle);
    canvas.maskForm(photo,shape::Form::SoftSquare,t.tab.unit(),0,shape::Start::Circle);
    musicCover(stableId(L"ytm:"+req.video),L"https://i.ytimg.com/vi/"+req.video+L"/hqdefault.jpg",photo,0,false);
    canvas.unmask();
    y=photo.b()+9*s;
    auto line=[&](float h){
        Rect box{r.x+12*s,y,r.w-24*s,h*s};y+=h*s;return box;
    };
    auto name=line(24);
    node({A::Text,req.id,410},name,req.song.title).status=req.song.artist;
    canvas.text(req.song.title,name,17*s,ink,705,Mid);
    auto artistLine=req.song.artist;
    if(req.song.duration>0){
        if(!artistLine.empty())artistLine+=L"  ·  ";
        artistLine+=timeText(req.song.duration);
    }
    canvas.text(artistLine,line(21),13*s,sub,535,Mid);
    const auto choice=roomIcons::placement(req.placement);
    auto credit=std::format(L"{}  ·  {}",sender?sender->name:L"Listener",choice.label);
    if(req.singing!=lan::Singing::None)credit+=req.singing==lan::Singing::Duet?L"  ·  Open duet":L"  ·  Solo";
    auto by=line(26);
    auto creditWidth=std::min(by.w,canvas.text(credit,{0,0,900*s,by.h},13*s,{},645)+24*s);
    by=by.center(creditWidth,by.h);
    auto glyph=req.singing==lan::Singing::Duet?ic::person_add:req.singing==lan::Singing::Solo?ic::mic:choice.icon;
    canvas.icon(glyph,{by.x,by.y,18*s,by.h},17*s,accent,true);
    canvas.text(credit,{by.x+22*s,by.y,by.w-22*s,by.h},13*s,accent,645);
    y+=6*s;
    auto voters=line(41);
    canvas.box(voters,20*s,ink.alpha(.07f));
    auto count=std::format(L"{} {}",req.votes.size(),req.votes.size()==1?L"vote":L"votes");
    auto stamp=Rect{voters.x+12*s,voters.cy()-12*s,24*s,24*s};
    canvas.icon(ic::favorite,stamp,18*s,accent,!req.votes.empty());
    auto details=Rect{stamp.r()+6*s,voters.y,voters.r()-stamp.r()-18*s,voters.h};
    for(auto member:req.votes)if(auto who=room.member(member))count+=L"  ·  "+who->name;
    auto& names=node({A::Text,req.id,412},voters,count);
    titleLine(names,count,details,13*s,ink,610);
    if(t.hosting){
        connected(controls,{
            placementButton({A::Listen,T::AcceptEnd,id},lan::Placement::End,Tone::Soft),
            placementButton({A::Listen,T::AcceptNext,id},lan::Placement::Next,Tone::Soft),
            placementButton({A::Listen,T::AcceptNow,id},lan::Placement::Now,Tone::Filled)
        },false,13*s);
    }else if(room.me==req.member){
        pill({A::Listen,T::Withdraw,id},controls,ic::close,L"Withdraw request",theme.tint,theme.onTint);
    }else{
        bool voted=std::ranges::find(req.votes,room.me)!=req.votes.end();
        connected(controls,{{{A::Listen,T::Vote,id},ic::favorite,voted?L"Undo vote":L"Vote for song",
                         voted,Tone::Glass,true,1,!room.can(lan::RequestSongs)}},false,14*s);
    }
}

void App::roomList(DialogLayer& layer,Rect r,float s,float open,bool activePanel,bool narrow){
    using T=Together;using Panel=T::Panel;
    auto& t=together;
    auto& room=t.status;auto& music=room.music;
    bool picker=t.panel==Panel::Picker,requests=t.panel==Panel::Requests,history=t.panel==Panel::Activity;
    bool queue=t.panel==Panel::Queue;
    QueueSlice local{playback.queue.size(),playback.cursor,true,playback.repeat};
    const bool loadingQueue=t.receiving&&music.order&&music.order->size()==1;
    auto upcoming=loadingQueue?0:t.room&&!t.hosting?music.remaining():local.displayed();
    bool karaoke=room.live&&music.karaoke.interactive;
    auto group=motion(r,open,2,flow::Axis::None);
    auto ink=theme.ink,sub=theme.sub,blue=theme.accent,soft=ink.alpha(.078f);
    auto surface=theme.surface.alpha(.62f);
    constexpr float gap=7;
    Rect list=r;
    std::vector<const lan::Suggestion*> inboxRows;
    if(!narrow&&room.live){
        float h=49*s;
        auto count=std::min(size_t(9999),upcoming);
        auto up=loadingQueue?Str(L"Up next"):std::format(L"Up next  {}",count);
        auto inbox=std::format(L"Requests  {}",room.requests.size());
        connected({r.x,r.y,r.w,h},{
            {{A::Listen,T::Upcoming},ic::queue_music,up,queue,Tone::Glass,true},
            {{A::Listen,T::Inbox},ic::playlist_add,inbox,requests,Tone::Glass,true},
            {{A::Listen,T::History},ic::history,L"Room activity",history,Tone::Glass,false,.43f}
        },false,13.5f*s);
        if(!room.requests.empty()&&!requests)canvas.circle(r.r()-87*s,r.y+7*s,(3.5f+2*(1-t.badge.unit()))*s,theme.alt);
        list.y+=h+gap*s;list.h-=h+gap*s;
    }else if(!narrow){
        Rect header{r.x,r.y,r.w,50*s};
        groupCell(header,{24*s,6*s},surface);
        canvas.icon(ic::queue_music,{header.x+14*s,header.y,28*s,header.h},22*s,blue);
        canvas.text(L"Up next",{header.x+53*s,header.y,header.w-120*s,header.h},17*s,ink,680);
        Rect tag{header.r()-57*s,header.cy()-14*s,44*s,28*s};
        canvas.box(tag,14*s,soft);
        canvas.text(upcoming>999?L"999+":std::to_wstring(upcoming),tag,13*s,blue,680,Mid);
        list.y+=53*s;list.h-=53*s;
    }
    if(t.panel==Panel::Singers){
        if(activePanel)menuList={};
        roomSingers(layer,list,s,activePanel);return;
    }
    if(requests){
        if(t.requestDetail){
            auto selected=std::ranges::find(room.requests,t.requestDetail,&lan::Suggestion::id);
            if(selected!=room.requests.end()){
                if(activePanel)menuList={};
                roomRequestDetail(*selected,list,s);return;
            }
        }
        for(auto& song:room.requests)inboxRows.push_back(&song);
        if(t.sortVotes)std::stable_sort(inboxRows.begin(),inboxRows.end(),[](auto a,auto b){
            return a->votes.size()>b->votes.size();
        });
        Ids ids;
        for(auto row:inboxRows)ids.push_back(row->id);
        if(ids!=t.visibleKeys){
            t.rows.first=0;
            if(!reduce)t.rows.reflow(t.visibleKeys,ids);
            t.visibleKeys=std::move(ids);
        }
        if(t.hosting||inboxRows.size()>1){
            Rect sortBox{list.x,list.y,list.w,39*s};
            if(t.hosting){
                auto approve=sortBox;approve.w=sortBox.w*.62f;
                auto& n=node({A::Listen,T::Approval},approve,L"Review songs",room.approval);
                groupCell(approve,{19*s,5*s},surface,&n,ink,false);
                canvas.icon(ic::playlist_add_check,{approve.x+9*s,approve.y,21*s,approve.h},19*s,blue,room.approval);
                canvas.text(L"Review songs",{approve.x+35*s,approve.y,approve.w-89*s,approve.h},13*s,ink,610);
                toggle({approve.r()-50*s,approve.cy()-11*s,41*s,22*s},n);
                sortBox.x=approve.r()+2*s;sortBox.w=list.r()-sortBox.x;
            }
            auto label=t.sortVotes?L"Top votes":L"Oldest";
            auto& sortButton=node({A::Listen,T::SortVotes},sortBox,label);
            groupCell(sortBox,{(t.hosting?5:19)*s,19*s},surface,&sortButton,blue,false);
            canvas.rotatingIcon(ic::swap_vert,{sortBox.x+6*s,sortBox.y,22*s,sortBox.h},18*s,blue,180*sortButton.press.unit());
            canvas.text(label,{sortBox.x+28*s,sortBox.y,sortBox.w-36*s,sortBox.h},12.5f*s,blue,630,Mid);
            list.y+=46*s;list.h-=46*s;
        }
    }
    if(picker){
        Rect field{list.x+46*s,list.y,list.w-46*s,42*s};
        button({A::Listen,T::ClosePicker},{list.x,list.y,40*s,42*s},ic::arrow_back,L"Back to queue",surface,ink,19*s);
        roomField(field,2,L"Song or link",s,activePanel);
        Rect tools{list.x,field.b()+5*s,list.w,39*s};
        connected(tools,{
            {{A::Listen,T::Search},ic::search,L"Search",false,Tone::Filled,true,1.4f},
            {{A::Listen,T::Likes},ic::favorite,L"Liked songs",false,Tone::Soft,false,.66f,!account.signedIn()},
            {{A::Listen,T::Catalog},ic::open_in_full,L"Browse music",false,Tone::Soft,false,.66f},
            {{A::Listen,T::Local},ic::library_music,L"Library",false,Tone::Soft,false,.66f}
        },false,13*s);
        using P=lan::Placement;
        connected(tools.move(0,45*s),{
            placementButton({A::Listen,T::Place,int(P::End)},P::End,Tone::Glass,t.placement==P::End),
            placementButton({A::Listen,T::Place,int(P::Next)},P::Next,Tone::Glass,t.placement==P::Next),
            placementButton({A::Listen,T::Place,int(P::Now)},P::Now,Tone::Glass,t.placement==P::Now)
        },false,12.5f*s);
        list.y+=138*s;list.h-=138*s;
        if(karaoke){
            using S=lan::Singing;
            connected(tools.move(0,90*s),{
                {{A::Listen,T::SongMode,int(S::Solo)},ic::mic,L"Solo",t.singing==S::Solo,Tone::Glass,true,.84f},
                {{A::Listen,T::SongMode,int(S::Duet)},ic::person_add,L"Open duet",t.singing==S::Duet,Tone::Glass,true,1,false,false,L"Duet"},
                {{A::Listen,T::SongMode,int(S::None)},ic::music_note,L"Music only",t.singing==S::None,Tone::Glass,true,1,false,false,L"Music"}
            },false,12.5f*s);
            list.y+=45*s;list.h-=45*s;
        }
    }else if(!history){
        auto foot=Rect{list.x,list.b()-45*s,list.w,45*s};
        if(room.live){
            bool allowed=room.can(lan::RequestSongs);
            auto label=karaoke?L"Register a song":room.can(lan::AddSongs)?L"Add a song":L"Request song";
            connected(foot,{
                {{A::Listen,T::Compose},!allowed?ic::lock:karaoke?ic::mic_add:ic::playlist_add,allowed?label:L"Requests off",false,Tone::Filled,true,2.4f,!allowed},
                {{A::Listen,T::Queue},ic::open_in_full,L"Open queue",false,Tone::Glass,false,.68f}
            },false,14*s);
        }else{
            connected(foot,{
                {{A::Listen,T::Catalog},ic::search,L"Find music",false,Tone::Filled,true,1.5f},
                {{A::Listen,T::Queue},ic::queue_music,L"Open queue",false,Tone::Glass,true,1.4f}
            },false,13.5f*s);
        }
        list.h-=foot.h+gap*s;
    }
    if(activePanel)menuList=screen(list);
    auto& listScroll=layer.scroll;
    int total=int(picker?t.choices.size():requests?room.requests.size():history?music.activity.size():upcoming);
    float preferred=(requests?88:history?66:room.live&&queue?72:62)*s;
    int slots=std::max(1,int(std::round(list.h/preferred)));
    float step=list.h/slots;
    if(activePanel)t.queueStep=queue?step:0;
    float content=total*step;
    listScroll.bounds(std::max(0.f,content-list.h),list.h,reduce);
    if(total==0){
        groupCell(list,{(!room.live&&!narrow?6:25)*s,25*s},surface);
        auto mark=list.center(72*s,72*s).move(0,-31*s);
        float turn=t.busy&&!reduce?float(std::fmod(clock*85,360)):0;
        canvas.form(mark.move(-22*s,3*s),theme.alt.alpha(.40f),shape::Form::Clover,t.tab.unit(),-24+turn);
        canvas.form(mark.move(22*s,0),soft,shape::Form::SoftSquare,t.tab.unit(),26-turn);
        canvas.form(mark,theme.tint,requests?shape::Form::Clover:shape::Form::Cookie,t.tab.unit(),turn-12);
        canvas.icon(picker?ic::search:requests?ic::playlist_add:history?ic::history:ic::queue_music,mark,30*s,theme.onTint,true);
        View hint=picker?(t.busy?L"Searching…":L"Find a song"):requests?L"No requests yet":
                  history?L"No changes yet":loadingQueue?L"Loading queue…":L"No upcoming songs";
        View detail=picker?L"Search by title, artist or song link":requests?L"Songs awaiting approval appear here":
                    history?L"Queue edits will appear here":loadingQueue?L"Getting songs from the host":
                    room.live?L"Add music to listen together":L"Choose music before or after joining";
        canvas.text(hint,list.center(list.w-23*s,28*s).move(0,31*s),16*s,ink,670,Mid);
        canvas.text(detail,list.center(list.w-30*s,38*s).move(0,60*s),12.5f*s,sub,480,Mid,0,true);
        return;
    }
    auto saved=hitClip;
    hitClip=screen(list).intersect(saved);canvas.clip(list);
    int first=std::max(0,int(listScroll.get()/step)-1);
    int end=std::min(total,first+slots+4);
    if(queue){t.rows.first=first;t.rows.end=end;}
    int held=queue&&activePanel?heldQueueRow(true):-1;
    auto draw=[&](int i){
        float height=step-2.5f*s;
        float top=queue&&activePanel?queueRowTop(true,i,list,step,height):
            list.y+step*(i+(queue||requests?t.rows.offset(i):0))-listScroll.get();
        Rect row{list.x,top,list.w-(listScroll.maximum()>0?5*s:0),height};
        if(row.b()<=list.y||row.y>=list.b())return;
        auto rowMotion=motion(row,t.tab.unit(),float(i-first),flow::Axis::Y,held>=0);
        bool lead=i==0&&queue;
        if(held==i)canvas.box(row.move(0,5*s),22*s,Color::rgb(0x0b0916).alpha(.24f));
        else if(lead&&!reduce){
            float raise=t.rows.emphasis.unit();
            row=row.inset(1.6f*s*raise).move(0,-2*s*raise);
            if(raise>0)canvas.box(row.move(0,6*s),22*s,Color::rgb(0x0b0916).alpha(.20f*raise));
        }
        float lifted=held==i?1.f:lead?t.rows.emphasis.unit():0;
        auto ends=groups::ends(i,total,22*s,5*s,lifted);
        if(!room.live&&!narrow&&i==0)ends.leading=std::lerp(5*s,22*s,lifted);
        ends=groups::clipEnds(ends,row.y,row.b(),list.y,list.b(),22*s);
        auto text=lead?theme.onTint:ink,secondary=lead?theme.onTint.alpha(.83f):sub;
        auto fill=held==i?mix(theme.surface,theme.tint,.78f):lead?theme.tint.alpha(.96f):surface;
        if(history||requests)groupCell(row,ends,fill);
        if(history){
            auto dot=Rect{row.x+10*s,row.cy()-16*s,32*s,32*s};
            canvas.form(dot,theme.tint,shape::Form::Cookie,t.tab.unit(),i*26.f);
            canvas.icon(ic::history,dot,18*s,theme.onTint);
            auto& description=music.activity[i];
            node({A::Text,Id(i),320},row,description);
            canvas.text(description,{dot.r()+10*s,row.y+3*s,row.w-65*s,row.h-6*s},13.5f*s,ink,560,Left,0,true);
            return;
        }
        if(requests){
            auto& suggestion=*inboxRows[i];
            auto person=room.member(suggestion.member);
            int id=int(suggestion.id);
            bool mine=room.me==suggestion.member;
            float d=std::min(40*s,row.h-15*s);
            Rect art{row.x+9*s,row.cy()-d/2,d,d};
            auto path=L"ytm:"+suggestion.video;
            musicCover(stableId(path),L"https://i.ytimg.com/vi/"+suggestion.video+L"/hqdefault.jpg",art,11*s,false);
            float controls=(t.hosting?108:42)*s;
            Rect label{art.r()+9*s,row.y,row.r()-art.r()-controls-22*s,row.h};
            auto name=person?person->name:Str{};
            auto votes=std::format(L"{} · {} {}",name,suggestion.votes.size(),suggestion.votes.size()==1?L"vote":L"votes");
            auto& requestRow=node({A::Listen,T::RequestDetail,id},row,suggestion.song.title);
            state(requestRow,art,11*s,ink);
            titleLine(requestRow,suggestion.song.title,{label.x,row.cy()-30*s,label.w,21*s},14*s,ink,680);
            canvas.text(votes,{label.x,row.cy()-9*s,label.w,19*s},12*s,sub,510);
            auto placement=roomIcons::placement(suggestion.placement);
            Str mode=suggestion.singing==lan::Singing::Duet?L" · Open duet":suggestion.singing==lan::Singing::Solo?L" · Solo":L"";
            auto place=Str(placement.label)+mode;
            requestRow.status=suggestion.song.artist+L" · "+votes+L" · "+place;
            Rect detail{label.x+20*s,row.cy()+10*s,label.w-20*s,19*s};
            if(!mode.empty()&&canvas.text(place,{0,0,400*s,detail.h},12*s,{},620)>detail.w)
                place=Str(placement.compact)+mode;
            canvas.icon(placement.icon,{label.x,detail.y,16*s,detail.h},16*s,blue,true);
            canvas.text(place,detail,12*s,blue,620);
            auto actions=Rect{row.r()-controls-7*s,row.cy()-18*s,controls,36*s};
            if(t.hosting){
                connected(actions,{
                    {{A::Listen,T::Reject,id},ic::close,L"Decline request",false,Tone::Danger},
                    {{A::Listen,T::AcceptNext,id},ic::queue_play_next,L"Accept and play next",false,Tone::Soft},
                    {{A::Listen,T::Accept,id},ic::check,L"Accept request",false,Tone::Filled}
                });
            }else if(mine)button({A::Listen,T::Withdraw,id},actions,ic::close,L"Withdraw request",soft,ink,18*s);
            else{
                bool voted=std::ranges::find(suggestion.votes,room.me)!=suggestion.votes.end();
                auto& vote=button({A::Listen,T::Vote,id},actions,ic::favorite,voted?L"Undo vote":L"Vote for song",
                    voted?theme.tint:soft,voted?theme.onTint:blue,19*s,17*s,voted,voted);
                vote.disabled=!room.can(lan::RequestSongs);
            }
            return;
        }
        lan::Song songInfo;
        Id id{};
        size_t index{};
        View image;
        if(picker){
            auto& choice=t.choices[i];
            if(choice.local){
                auto track=song(choice.local);if(!track)return;
                id=choice.local;songInfo={track->title,track->artist,track->duration};
            }else{
                auto& result=choice.track;
                songInfo={result.title,result.artist,double(result.seconds)};
                image=result.image;id=stableId(L"ytm:"+result.id);
            }
        }else{
            index=t.room&&!t.hosting?music.next(i):local.index(i);
            songInfo=roomRow(index);
            if(index<playback.queue.size())id=playback.queue[index];
        }
        auto action=picker?Action{A::Listen,T::Pick,i}:!t.room?Action{A::Jump,id,int(index)}:
            Action{A::Listen,T::Jump,int(songInfo.key)};
        auto& n=node(action,row,songInfo.title);
        n.disabled=!picker&&t.guest()&&!room.can(lan::SkipSongs);
        auto credit=queue&&room.live?roomCredit(index,L""):Str{};
        n.status=credit.empty()?songInfo.artist:credit+L" · "+songInfo.artist;
        groupCell(row,ends,fill,&n,text);
        float d=std::min((queue&&room.live?49:45)*s,row.h-10*s);
        Rect art{row.x+8*s,row.cy()-d/2,d,d};
        n.artwork=art;
        float artRadius=(lead?16+6*(1-t.queueSlide.unit()):11)*s+2*s*n.hover.unit();
        if(!image.empty())musicCover(id,image,art,artRadius,false);
        else if(id)cover(id,art,artRadius);
        float x=art.r()+10*s;
        float right=row.r()-8*s;
        if(picker){
            right-=34*s;
            auto match=t.guest()&&t.choices[i].local&&song(id)&&!song(id)->music();
            canvas.icon(match?ic::search:ic::add_circle,{right,row.y,30*s,row.h},23*s,blue,true);
            if(match)n.status=L"Find recording in YouTube Music";
        }else if(karaoke){
            auto turn=music.singers(songInfo.key);
            bool edit=room.can(lan::EditQueue)&&index!=playback.cursor;
            right-=(edit?75:37)*s;
            auto label=turn.open&&!turn.includes(room.me)?L"Join duet":turn.lead?L"Singers":L"Register to sing";
            auto& who=button({A::Listen,T::Singers,int(songInfo.key)},{right,row.cy()-18*s,36*s,36*s},
                roomIcons::singers(turn),label,turn.open?theme.accent:theme.tint,
                turn.open?theme.onAccent:theme.onTint,20*s,18*s,turn.lead!=0,turn.includes(room.me));
            who.status=songInfo.title+L" · "+singerNames(turn);
            if(edit)button({A::Listen,T::Remove,int(songInfo.key)},{right+39*s,row.cy()-18*s,36*s,36*s},
                ic::close,L"Remove from queue",soft,text,18*s);
        }else if(room.live&&room.can(lan::EditQueue)&&index!=playback.cursor){
            bool canMove=!lead||index+1<playback.queue.size();
            float w=(canMove?73:36)*s;
            right-=w;
            Rect actions{right,row.cy()-18*s,w,36*s};
            Part remove{{A::Listen,T::Remove,int(songInfo.key)},ic::close,L"Remove from queue",false,Tone::Glass};
            if(canMove)connected(actions,{
                {{A::Listen,lead?T::MoveDown:T::PlayNext,int(songInfo.key)},lead?ic::keyboard_arrow_down:ic::queue_play_next,
                   lead?L"Move down":L"Play next",false,Tone::Glass},remove
            });
            else connected(actions,{remove});
        }else if(songInfo.duration>0){
            right-=50*s;
            canvas.text(timeText(songInfo.duration),{right,row.y,43*s,row.h},12*s,secondary,510,Right);
        }
        float width=right-x-5*s;
        bool attribution=!credit.empty()&&row.h>=56*s;
        float y=row.cy()-(attribution?30:22)*s;
        titleLine(n,songInfo.title,{x,y,width,23*s},14.5f*s,text,670);
        if(!attribution&&!credit.empty())songInfo.artist=credit+L" · "+songInfo.artist;
        canvas.text(songInfo.artist,{x,y+22*s,width,18*s},12.5f*s,secondary,500);
        if(attribution){
            auto tint=lead?theme.onTint:blue;
            Rect by{x,y+40*s,width,18*s};
            // Keep both names on narrow windows. The longer sentence stays
            // available in the accessibility status and the activity panel.
            if(!karaoke&&!songInfo.editedBy.empty()&&width<211*s){
                float half=by.w*.5f;
                auto person=[&](float offset,wchar_t glyph,View name){
                    canvas.icon(glyph,{by.x+offset,by.y,15*s,by.h},13*s,tint,true);
                    titleLine(n,name,{by.x+offset+18*s,by.y,half-20*s,by.h},11.5f*s,tint,660);
                };
                person(0,ic::playlist_add,songInfo.addedBy);
                person(half,ic::swap_vert,songInfo.editedBy);
            }else titleLine(n,credit,by,11.5f*s,tint,660);
        }
    };
    int raised=held>=0?held:queue?t.rows.raised:-1;
    for(int i=first;i<end;++i)if(i!=raised)draw(i);
    if(raised>=0&&raised<total&&(held>=0||(raised>=first&&raised<end)))draw(raised);
    canvas.unclip();hitClip=saved;
    if(auto guide=scrollThumb(listScroll,list.h,list.h,27*s,16*s,s);guide.max>0)
        canvas.box({list.r()-2.5f*s,list.y+guide.offset,2.5f*s,guide.size},2*s,blue.alpha(.57f));
}
}
