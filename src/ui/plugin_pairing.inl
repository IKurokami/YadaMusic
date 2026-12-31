// SPDX-License-Identifier: GPL-3.0-only
// Pairing surface shared by the bundled remote and local SDK builds.
const auto& session=content[0];
const auto& networkInfo=content[1];
const bool running=session.slot&1,paired=session.slot&2,hiddenCode=session.slot&4;
const bool localOnly=session.slot&8,multiple=session.slot&16;
const bool showQR=running&&!hiddenCode&&content.size()>2&&content[2].kind=="pairing.code";
const bool stacked=w<540;
const auto white=Color::rgb(0xffffff);
const auto brand=material?theme.accent:Color::rgb(dark?0x73bbff:0x0064cc);
const auto soft=theme.ink.alpha(dark?.078f:.065f);
const auto tone=seeds.contains(current)?Color::rgb(seeds.at(current)):Color::rgb(0x4a6cca);
const float radius=material?23.f:15.f;
const auto side=[&](Rect area,float dy,float h,float px=14.f){
    return Rect{area.x+px,area.y+dy,area.w-2*px,h};
};
auto cmd=[&](int slot){return act(ex::PanelAction,slot);};
auto titleRow=[&](Rect rect,wchar_t symbol,View label){
    canvas.icon(symbol,{rect.x,rect.y,22,rect.h},19,brand);
    canvas.text(label,{rect.x+28,rect.y,rect.w-28,rect.h},15,theme.ink,685);
};
auto labelButton=[&](Action id,Rect rect,wchar_t symbol,View label,Color fill,Color ink){
    auto& ctl=node(id,rect,label);
    auto b=rect.inset(1.3f*ctl.press.unit());
    const float corner=material?b.h*.5f:10.f;
    canvas.box(b,corner,fill);
    state(ctl,b,corner,ink);
    float len=std::min(rect.w-36,canvas.text(label,{0,0,800,26},14,{},630));
    float left=b.cx()-(len+25)*.5f;
    animatedIcon(ctl,symbol,{left,b.y,19,b.h},18,ink,true);
    canvas.text(label,{left+25,b.y,len+4,b.h},14,ink,630);
};
auto paragraph=[&](View msg,Rect rect,float size=13.f){
    canvas.text(msg,rect,size,theme.sub,485,Left,0,true);
};
const float top=y+58;
const float pad=std::clamp(w*.05f,18.f,52.f);
const float boardH=stacked?784.f:std::clamp(pageContent().b()-top-146,428.f,516.f);
const Rect board{x,top,w,boardH};
const float textW=stacked?w-2*pad:std::min(w*.48f,456.f);
const Rect details{x+pad,stacked?top+12:board.cy()-191,textW,382};
const Rect centerPane=stacked?Rect{x,top+390,w,390}:
    Rect{details.r()+8,top,x+w-details.r()-8,boardH};
const size_t count=playback.queue.size()>playback.cursor?playback.queue.size()-playback.cursor-1:0;
const size_t columns=std::max<size_t>(1,size_t(w/230));
const Rect queuePane{x,board.b()+12,w,count?118.f:82.f};
const float headY=y+4;
canvas.icon(ic::devices,{x+1,headY,32,36},28,brand,true);
const float titleWidth=canvas.text(session.label,{x+43,headY,std::min(w-113,193.f),36},25,theme.ink,730);
if(w>=390){
    View status=paired?L"Connected":running?L"Waiting for phone":L"Off";
    auto dot=paired?Color::rgb(dark?0x59dbad:0x148562):running?brand:theme.sub;
    const float bw=canvas.text(status,{0,0,500,28},12.5f,{},610)+33;
    Rect badge{x+57+titleWidth,headY+5,bw,26};
    canvas.box(badge,13,dot.alpha(.12f));
    canvas.circle(badge.x+13,badge.cy(),3.5f,dot);
    canvas.text(status,{badge.x+23,badge.y,bw-26,badge.h},12.5f,dot,610);
}
button(cmd(9),{x+w-37,headY,37,36},ic::settings,L"Remote settings",soft,theme.ink,21);
canvas.mask(board,radius+7);
canvas.gradient(board,0,dark?Color::rgb(0x141629):Color::rgb(0xe4ecff),
    dark?Color::rgb(0x311831):Color::rgb(0xffe2ed));
const auto cx=centerPane.cx(),cy=centerPane.cy();
const float reach=std::min(centerPane.w,centerPane.h);
canvas.glow(centerPane.center(reach*2.1f,reach*1.9f).move(-reach*.35f,-reach*.28f),tone.alpha(dark?.68f:.42f));
canvas.glow(centerPane.center(reach*1.67f,reach*1.45f).move(reach*.39f,reach*.23f),Color::rgb(0xf0678f).alpha(.55f));
canvas.glow(centerPane.center(reach*1.15f,reach*1.15f),Color::rgb(0xb5a6ff).alpha(.56f));
for(int i=0;i<5;++i){
    const float r=reach*(.30f+.094f*i);
    canvas.arc(cx,cy,r,0,6.2832f,1,white.alpha(.24f-.037f*i));
    float angle=2.65f+i*1.53f;
    canvas.circle(cx+r*std::cos(angle),cy+r*std::sin(angle),i%2?2.f:3.5f,white.alpha(.64f));
}
canvas.unmask();
const auto surface=dark?white.alpha(.09f):white.alpha(.56f);
const bool narrow=details.w<327;
const float heading=narrow?22.f:std::min(34.f,textW*.08f);
auto section=[&](float dy,float height){return side(details,dy,height,0);};
const View headline=paired?L"Device connected":running?(localOnly?L"Local preview":L"Ready to pair"):L"Pair your phone";
canvas.text(headline,section(6,45),heading,theme.ink,740);
View hint=localOnly?(running?L"Open the address in a browser on this PC. Stop the session to switch networks.":
    multiple?L"Switch to a LAN connection to pair a phone, or test the remote in a browser on this PC.":
    L"Connect to Wi-Fi and refresh to pair a phone. You can also try the remote on this PC."):
    !running?L"Control music, follow lyrics and manage your queue from a phone on the same Wi-Fi network.":
    showQR?L"Scan the code with your camera or open the address in a browser and enter your PIN.":
    L"Pairing details are hidden. Connected devices can still control playback.";
paragraph(hint,section(54,65),narrow?13.f:15.f);
const auto networkBox=section(132,68);
canvas.box(networkBox,14,surface);
canvas.icon(localOnly?ic::lock:ic::settings_ethernet,{networkBox.x+12,networkBox.y,26,68},23,brand);
float reserved=running?12.f:multiple?80.f:52.f;
canvas.text(networkInfo.label,{networkBox.x+50,networkBox.y+10,networkBox.w-50-reserved,24},15,theme.ink,655);
canvas.text(networkInfo.body,{networkBox.x+50,networkBox.y+34,networkBox.w-50-reserved,21},13,theme.sub,530);
if(!running){
    if(multiple){
        Rect selector{networkBox.x,networkBox.y,networkBox.w-51,networkBox.h};
        auto& change=node(cmd(4),selector,L"Switch network");
        change.status=networkInfo.label;
        state(change,selector,14,brand);
        animatedIcon(change,ic::chevron_right,{selector.r()-29,selector.y,25,selector.h},20,brand);
        canvas.box({selector.r()+1,selector.cy()-13,1,26},0,theme.ink.alpha(.15f));
    }
    button(cmd(3),{networkBox.r()-46,networkBox.cy()-21,42,42},ic::refresh,L"Refresh networks",{},brand,19);
}
if(showQR){
    const auto& code=content[2];
    auto url=section(209,48);
    canvas.box(url,12,surface);
    const float font=std::clamp((url.w-56)/float(std::max<size_t>(1,code.label.size()))*1.8f,10.5f,15.f);
    canvas.text(code.label,{url.x+14,url.y,url.w-57,url.h},font,theme.ink,600);
    button(cmd(6),{url.r()-44,url.y+5,38,38},ic::content_copy,L"Copy address",{},brand,20);
}
auto primary=section(showQR?270:223,49);
if(running)labelButton(cmd(2),primary,ic::close,L"Stop remote",theme.red.alpha(.14f),theme.red);
else labelButton(cmd(1),primary,ic::cast,L"Start remote",material?theme.accent:Color::rgb(0x0879ee),material?theme.onAccent:white);
auto bottom=section(showQR?327:296,55);
if(!session.body.empty())canvas.text(session.body,bottom,12.5f,theme.red,550,Left,0,true);
else{
    canvas.icon(ic::lock,{bottom.x,bottom.y,17,bottom.h},16,theme.sub);
    paragraph(L"HTTP is unencrypted. Paired devices control playback and the queue.",
        {bottom.x+24,bottom.y,bottom.w-24,bottom.h},12.5f);
}
// The pairing code is drawn directly at the final size for crisp modules.
const auto playingTrack=active();
if(showQR){
    const auto& pin=content[2].body;
    const float edge=std::floor(std::min({centerPane.w-30,centerPane.h-190,248.f}));
    auto sq=centerPane.center(edge,edge).move(0,-26);
    canvas.text(localOnly?L"This PC only":paired?L"Pair another device":L"Scan to connect",side(centerPane,sq.y-centerPane.y-53,34,0),19,theme.ink,690,Mid);
    canvas.box(sq.inset(-5),17,white);
    nativeRegion(e.installed.id,L"pair",sq);
    canvas.text(L"Pairing PIN",side(centerPane,sq.b()-centerPane.y+18,23),13,theme.sub,590,Mid);
    auto digits=pin.size()==8?pin.substr(0,4)+L"  "+pin.substr(4):pin;
    canvas.text(digits,side(centerPane,sq.b()-centerPane.y+41,35,0),25,theme.ink,720,Mid,MonoFace);
    labelButton(cmd(5),centerPane.center(160,36).move(0,sq.b()-centerPane.cy()+108),ic::visibility_off,L"Hide code",soft,theme.ink);
}else{
    const float phoneH=std::min({centerPane.h-(running?90:54),centerPane.w*1.64f,402.f});
    const float k=phoneH/390;
    Rect phone=centerPane.center(192*k,phoneH).move(0,running?-20.f:0.f);
    auto pixel=[&](float a,float b,float c,float d){return Rect{phone.x+a*k,phone.y+b*k,c*k,d*k};};
    canvas.box(phone.inset(-2),33*k,white.alpha(.46f));
    canvas.box(phone,31*k,Color::rgb(0x0b0b11));
    auto glass=phone.inset(5*k);
    canvas.mask(glass,27*k);
    canvas.gradient(glass,0,mix(tone,Color::rgb(0x11234a),.58f),Color::rgb(0x151022),true);
    canvas.glow(pixel(-80,69,298,260),Color::rgb(0xba72b2).alpha(.67f));
    canvas.glow(pixel(60,-40,227,245),Color::rgb(0x5998ef).alpha(.78f));
    canvas.box(pixel(68,11,56,14),7*k,Color::rgb(0x090911));
    canvas.box(pixel(66,377,60,3),1.5f*k,white.alpha(.8f));
    auto sleeve=pixel(22,49,148,148);
    if(playingTrack)cover(current,sleeve,10*k);
    else{
        canvas.mask(sleeve,10*k);
        canvas.gradient(sleeve,0,Color::rgb(0x383491),Color::rgb(0xffac91),true);
        canvas.glow(pixel(52,84,155,129),Color::rgb(0xffb678));
        canvas.circle(phone.x+118*k,phone.y+119*k,19*k,Color::rgb(0xfff3ca));
        for(int j=0;j<3;j++){
            const auto tint=Color::rgb(j==0?0x6d5086:j==1?0x433768:0x1c2348);
            for(int i=0;i<149;i+=2){
                float level=130.f+j*15+11*std::sin(i*.047f+j*2.f)+5*std::sin(i*.087f+j);
                canvas.box(pixel(22.f+i,level,2.4f,202-level),0,tint);
            }
        }
        canvas.unmask();
    }
    canvas.text(playingTrack?View(playingTrack->title):L"Yada Music",pixel(22,209,148,20),15*k,white,690);
    canvas.text(playingTrack?View(playingTrack->artist):L"Remote control",pixel(22,230,148,17),11.5f*k,white.alpha(.73f),510);
    auto progress=pixel(22,259,148,3.5f);
    canvas.box(progress,2*k,white.alpha(.27f));
    progress.w*=playingTrack&&length>0?std::clamp(float(position/length),0.f,1.f):.34f;
    canvas.box(progress,2*k,white.alpha(.88f));
    auto transport=[&](Action op,float cx,wchar_t symbol,View label,float size){
        auto cell=pixel(cx-21,278,42,42);
        if(playingTrack){
            auto& ctl=node(op,cell,label);
            state(ctl,cell,cell.w/2,white);
            animatedIcon(ctl,symbol,cell,size*k,white,true);
        }else canvas.icon(symbol,cell,size*k,white,true);
    };
    transport(A::Previous,44,ic::skip_previous,L"Previous",24);
    transport(A::Play,96,playing?ic::pause:ic::play_arrow,playing?L"Pause":L"Play",36);
    transport(A::Next,148,ic::skip_next,L"Next",24);
    canvas.icon(ic::lyrics,pixel(29,336,22,20),16*k,white.alpha(.75f));
    canvas.icon(ic::cast,pixel(85,336,22,20),16*k,white.alpha(.83f));
    canvas.icon(ic::queue_music,pixel(141,336,22,20),16*k,white.alpha(.75f));
    canvas.unmask();
    auto foot=centerPane.center(std::min(190.f,centerPane.w),36).move(0,phone.b()-centerPane.cy()+41);
    if(running)labelButton(cmd(5),foot,ic::visibility,L"Show code",soft,theme.ink);
}

canvas.box(queuePane,radius,soft);
titleRow(side(queuePane,count?6:10,34),ic::queue_music,L"Up next");
const float bw=std::min(148.f,w*.39f);
labelButton(count?Action{A::ShowUpcoming}:Action{A::Search},
    {queuePane.r()-bw-(w>=460?48.f:14.f),queuePane.y+(count?6.f:21.f),bw,40},
    count?ic::queue_music:ic::search,count?L"Open queue":L"Find music",soft,brand);
if(!count){
    canvas.text(L"No upcoming songs",{queuePane.x+42,queuePane.y+43,w-bw-58,22},13,theme.sub,500);
}else{
    const float widthPer=(w-24)/columns;
    for(size_t i=0;i<std::min(count,columns);++i){
        auto index=playback.cursor+i+1;
        auto id=playback.queue[index];
        auto t=song(id);if(!t)continue;
        Rect cell{x+12+widthPer*i,queuePane.y+51,widthPer,56};
        auto& ctl=node({A::Jump,id,int(index)},cell,t->label());
        auto image=Rect{cell.x+6,cell.cy()-22,44,44};
        ctl.artwork=screen(image);
        state(ctl,cell,9,brand);
        cover(id,image,7);
        canvas.text(t->title,{cell.x+61,cell.y+7,cell.w-69,21},14,theme.ink,620);
        canvas.text(t->artist,{cell.x+61,cell.y+28,cell.w-69,20},12.5f,theme.sub,480);
    }
}
y=queuePane.b()-16;
