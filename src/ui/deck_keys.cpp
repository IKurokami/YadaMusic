#include "ui/app.h"
#include "ui/shortcut_key.h"
#include <sstream>

namespace pm {
namespace {
using D=Decks;
constexpr unsigned ctrlBit=0x100;
enum Extra:Id {Bank=101,Slower,Faster,CrossLeft,CrossCenter,CrossRight,Down,Up,JogBack,JogForward,
               LessBass,MoreBass,LessFilter,MoreFilter,LessDepth,MoreDepth,LessHigh,MoreHigh,LessMid,MoreMid,
               LessTrim,MoreTrim,LessPhones,MorePhones,LessBlend,MoreBlend,LessMic,MoreMic,LessMaster,MoreMaster,
               PreviewCue,HeldPad,HeldFx};
struct Binding { Id command; int side; unsigned key; View name; };
// Two blocks of 4 x 2 pads on a 60% keyboard. Keep the middle columns
// available for the browser and mixer, with transport below each pad bank.
constexpr Binding defaults[]{
    {D::Start,0,'Z',L"Play / pause"},{D::Start,1,'N',L"Play / pause"},
    {D::Cue,0,'A',L"Cue / hold to preview"},{D::Cue,1,'H',L"Cue / hold to preview"},
    {D::Sync,0,'S',L"Sync / hold for master"},{D::Sync,1,'J',L"Sync / hold for master"},
    {D::Loop,0,'D',L"4 beat / exit"},{D::Loop,1,'K',L"4 beat / exit"},
    {Bank,0,'F',L"Next pad mode"},{Bank,1,'L',L"Next pad mode"},
    {D::Listen,0,'X',L"Headphone cue"},{D::Listen,1,'M',L"Headphone cue"},
    {D::LoadA,0,'5',L"Load song"},{D::LoadB,1,'6',L"Load song"},
    {D::Pad,0,'1',L"Pad 1"},{D::Pad,1,'7',L"Pad 1"},
    {D::Pad+1,0,'2',L"Pad 2"},{D::Pad+1,1,'8',L"Pad 2"},
    {D::Pad+2,0,'3',L"Pad 3"},{D::Pad+2,1,'9',L"Pad 3"},
    {D::Pad+3,0,'4',L"Pad 4"},{D::Pad+3,1,'0',L"Pad 4"},
    {D::Pad+4,0,'Q',L"Pad 5"},{D::Pad+4,1,'U',L"Pad 5"},
    {D::Pad+5,0,'W',L"Pad 6"},{D::Pad+5,1,'I',L"Pad 6"},
    {D::Pad+6,0,'E',L"Pad 7"},{D::Pad+6,1,'O',L"Pad 7"},
    {D::Pad+7,0,'R',L"Pad 8"},{D::Pad+7,1,'P',L"Pad 8"},
    {D::Mode,0,ctrlBit|'1',L"Hot cue / Keys"},{D::Mode,1,ctrlBit|'7',L"Hot cue / Keys"},
    {D::Mode+1,0,ctrlBit|'2',L"Pad FX / FX 2"},{D::Mode+1,1,ctrlBit|'8',L"Pad FX / FX 2"},
    {D::Mode+2,0,ctrlBit|'3',L"Jump / Loop"},{D::Mode+2,1,ctrlBit|'9',L"Jump / Loop"},
    {D::Mode+3,0,ctrlBit|'4',L"Sample / Key shift"},{D::Mode+3,1,ctrlBit|'0',L"Sample / Key shift"},
    {D::Tap,0,ctrlBit|'5',L"Tap BPM"},{D::Tap,1,ctrlBit|'6',L"Tap BPM"},
    {Slower,0,VK_OEM_MINUS,L"Tempo −1%"},{Slower,1,VK_OEM_4,L"Tempo −1%"},
    {Faster,0,VK_OEM_PLUS,L"Tempo +1%"},{Faster,1,VK_OEM_6,L"Tempo +1%"},
    {D::In,0,0,L"Loop in"},{D::In,1,0,L"Loop in"},
    {D::Out,0,0,L"Loop out"},{D::Out,1,0,L"Loop out"},
    {D::Half,0,0,L"Previous cue / halve"},{D::Half,1,0,L"Previous cue / halve"},
    {D::Twice,0,0,L"Next cue / double"},{D::Twice,1,0,L"Next cue / double"},
    {D::Quantize,0,0,L"Quantize"},{D::Quantize,1,0,L"Quantize"},
    {D::Pitch,0,0,L"Key lock"},{D::Pitch,1,0,L"Key lock"},
    {Down,0,ctrlBit|'Q',L"Channel level −"},{Down,1,ctrlBit|'U',L"Channel level −"},
    {Up,0,ctrlBit|'W',L"Channel level +"},{Up,1,ctrlBit|'P',L"Channel level +"},
    {JogBack,0,0,L"Jog back"},{JogBack,1,0,L"Jog back"},
    {JogForward,0,0,L"Jog forward"},{JogForward,1,0,L"Jog forward"},
    {LessBass,0,0,L"Low EQ −"},{LessBass,1,0,L"Low EQ −"},
    {MoreBass,0,0,L"Low EQ +"},{MoreBass,1,0,L"Low EQ +"},
    {LessFilter,0,ctrlBit|VK_OEM_MINUS,L"Filter −"},{LessFilter,1,ctrlBit|VK_OEM_4,L"Filter −"},
    {MoreFilter,0,ctrlBit|VK_OEM_PLUS,L"Filter +"},{MoreFilter,1,ctrlBit|VK_OEM_6,L"Filter +"},
    {LessTrim,0,0,L"Trim −"},{LessTrim,1,0,L"Trim −"},
    {MoreTrim,0,0,L"Trim +"},{MoreTrim,1,0,L"Trim +"},
    {LessHigh,0,0,L"High EQ −"},{LessHigh,1,0,L"High EQ −"},
    {MoreHigh,0,0,L"High EQ +"},{MoreHigh,1,0,L"High EQ +"},
    {LessMid,0,0,L"Mid EQ −"},{LessMid,1,0,L"Mid EQ −"},
    {MoreMid,0,0,L"Mid EQ +"},{MoreMid,1,0,L"Mid EQ +"},
    {CrossLeft,0,'C',L"Crossfade left"},{CrossCenter,0,'V',L"Center crossfader"},
    {CrossRight,0,'B',L"Crossfade right"},{D::FxPower,0,'G',L"Beat FX on / off"},
    {D::Prev,0,'T',L"Browse previous"},{D::Next,0,'Y',L"Browse next"},
    {D::SelectFx,0,VK_OEM_1,L"Select effect"},{D::Route,0,VK_OEM_7,L"FX channel"},
    {D::Division,0,VK_OEM_COMMA,L"Shorter beat"},{D::Division,1,VK_OEM_PERIOD,L"Longer beat"},
    {LessDepth,0,ctrlBit|VK_OEM_1,L"FX depth −"},{MoreDepth,0,ctrlBit|VK_OEM_7,L"FX depth +"},
    {D::Smart,0,0,L"Smart fader"},{D::Color,0,0,L"Smart CFX"},
    {D::Split,0,0,L"Split cue"},{D::MasterCue,0,0,L"Master cue"},
    {D::Browse,0,VK_OEM_5,L"Switch library / queue"},{D::Mic,0,0,L"Local microphone"},
    {LessPhones,0,0,L"Headphone level −"},{MorePhones,0,0,L"Headphone level +"},
    {LessBlend,0,0,L"Cue mix −"},{MoreBlend,0,0,L"Cue mix +"},
    {LessMaster,0,0,L"Master level −"},{MoreMaster,0,0,L"Master level +"},
    {LessMic,0,0,L"Microphone level −"},{MoreMic,0,0,L"Microphone level +"},
    {D::MicEq,0,0,L"Voice EQ"},{D::MicEcho,0,0,L"Mic echo"},{D::Talkover,0,0,L"Talkover"}
};
constexpr int mixerStart=[]{
    for(int i=0;i<int(std::size(defaults));++i)if(defaults[i].command==CrossLeft)return i;
    return 0;
}();
constexpr bool bindable(unsigned code){
    if(code>511)return false;
    unsigned vk=code&255;
    bool letter=vk>='A'&&vk<='Z';
    if((code&ctrlBit)&&(View(L"BDFGIJKLMNORT").find(wchar_t(vk))!=View::npos||vk==VK_OEM_COMMA))return false;
    return letter||(vk>='0'&&vk<='9')||(vk>=VK_OEM_1&&vk<=VK_OEM_PERIOD)||vk==VK_OEM_3||
           (vk>=VK_OEM_4&&vk<=VK_OEM_7);
}
static_assert([]{
    for(size_t i=0;i<std::size(defaults);i++)if(unsigned k=defaults[i].key){
        if(!bindable(k))return false;
        for(size_t j=0;j<i;j++)if(defaults[j].key==k)return false;
    }
    return true;
}());
Str keyName(unsigned code){
    if(!code)return L"Unbound";
    unsigned vk=code&255;
    return Str(code&ctrlBit?L"Ctrl + ":L"")+shortcut::keycap(vk,shortcut::language());
}
Str bindingTitle(int index){
    return Str(index>=mixerStart?L"":defaults[index].side?L"Deck B ":L"Deck A ")+Str(defaults[index].name);
}
}

void DeckKeys::load(View saved){
    bindings.clear();enabled=true;
    for(auto& b:defaults)bindings.push_back(b.key);
    if(saved.empty())return;
    std::wistringstream stream{Str(saved)};
    bool on=true;
    if(!(stream>>on))return;
    auto copy=bindings;
    std::array<bool,512> used{};
    for(auto& k:copy){
        if(!(stream>>k))return;
        if(k&&(!bindable(k)||used[k]))return;
        used[k]=true;
    }
    bindings=std::move(copy);enabled=on;
}
Str DeckKeys::encode()const{
    Str data=enabled?L"1":L"0";
    for(auto k:bindings)data+=L" "+std::to_wstring(k);
    return data;
}
void App::saveDeckKeys(){
    auto value=deckKeys.encode();
    settings[L"djKeys1"]=value;
    if(!cfg.preview)files.enqueue([this,value]{store.save({{L"djKeys1",value}});});
}
Str App::deckKeyHint(Id command,int side)const{
    if(!deckKeys.enabled||together.guest())return {};
    for(size_t i=0;i<deckKeys.bindings.size();++i)
        if(defaults[i].command==command&&defaults[i].side==side&&deckKeys.bindings[i])
            return keyName(deckKeys.bindings[i]);
    return {};
}

void App::deckKeyAction(Action a){
    auto& k=deckKeys;
    if(k.bindings.empty())k.load({});
    releaseDeckKeys();
    k.notice.clear();
    if(a.arg==0){
        if(!k.open){endDeckContact(false);cancelMixDrag();compareMix(false);}
        k.open=!k.open;focus=0;
        scroll.jump(0);
    }else if(a.arg==1){
        k.enabled=!k.enabled;saveDeckKeys();
    }else if(a.arg==2){
        k.load({});saveDeckKeys();k.notice=L"Default keys restored";
    }else if(a.arg==3&&a.slot>=0&&size_t(a.slot)<k.bindings.size()){
        k.capture=a.slot;
    }
    request();
}

void App::deckKeyPanel(float x,float y,float w){
    auto& k=deckKeys;
    bool narrowPanel=w<680;
    heading(L"DJ keys",ic::arrow_back);
    if(!canvas.bigSur)barTools=Tools::Deck;
    else{
        pill({A::DeckKeys,1},{x+w-224,y,108,42},ic::keyboard,k.enabled?L"Keys on":L"Keys off",
             k.enabled?theme.accent:theme.high,k.enabled?theme.onAccent:theme.ink,k.enabled);
        pill({A::DeckKeys,2},{x+w-110,y,110,42},ic::refresh,L"Defaults",theme.tint,theme.onTint);
    }
    y+=52;
    Str hint=k.notice;
    if(hint.empty()&&k.capture>=0)hint=bindingTitle(k.capture)+L" · Press a key or Ctrl + key. Backspace clears. Esc cancels.";
    if(hint.empty())hint=L"Select a control to change its key. Hold Shift for secondary actions. Ctrl + / returns to Remix.";
    float info=narrowPanel?62.f:46.f;
    canvas.box({x,y,w,info},canvas.bigSur?9:19,k.capture>=0?theme.tint:theme.low);
    canvas.text(hint,{x+12,y,w-24,info},narrowPanel?13.f:14.f,k.capture>=0?theme.onTint:theme.sub,600,Left,0,true);
    y+=info+8;
    beginScroll(y);
    float gap=8,col=(w-gap)*.5f;
    for(int i=0;i<int(k.bindings.size());++i){
        if(i==0||i==14||i==30||i==44||i==mixerStart){
            View label=i==0?L"Transport":i==14?L"Performance pads":i==30?L"Modes & tempo":i==44?L"Deck controls":L"Mixer & browser";
            if(i==mixerStart)canvas.text(label,{x+8,y,w-16,40},17,theme.ink,720);
            else for(int j=0;j<2;++j)
                canvas.text(Str(j?L"B  ·  ":L"A  ·  ")+Str(label),{x+8+j*(col+gap),y,col-16,40},narrowPanel?14.f:16.f,j?(dark?theme.alt:theme.onAlt):theme.accent,730);
            y+=41;
        }
        if(i==14){
            // Keep both pad banks in their physical 4 x 2 layout.
            float step=(col+4)*.25f;
            for(int side=0;side<2;++side)for(int pad=0;pad<8;++pad){
                int slot=i+2*pad+side;
                Rect tile{x+side*(col+gap)+(pad%4)*step,y+(pad/4)*64,step-4,60};
                bool armed=k.capture==slot;
                auto& n=node({A::DeckKeys,3,slot},tile,L"Remap "+bindingTitle(slot),armed);
                n.status=armed?L"Waiting for key":keyName(k.bindings[slot]);
                auto fill=side?theme.alt:theme.accent,ink=side?theme.onAlt:theme.onAccent;
                if(!armed){fill=mix(theme.high,fill,side?.20f:.12f);ink=theme.ink;}
                groupTile(tile,groups::grid(pad/4,pad%4,2,4,18,7),fill,n,ink);
                canvas.text(defaults[slot].name,{tile.x,tile.y+5,tile.w,19},11,ink.alpha(.8f),600,Mid);
                bool longName=n.status.size()>2;
                canvas.text(armed?L"…":n.status,{tile.x,tile.y+23,tile.w,30},longName?(narrowPanel?10.f:14.f):19.f,ink,730,Mid);
            }
            y+=128;i+=15;continue;
        }
        Rect box{x+(i%2)*(col+gap),y,col,43};
        bool active=k.capture==i;
        auto& n=node({A::DeckKeys,3,i},box,L"Remap "+bindingTitle(i),active);
        n.status=active?L"Waiting for key":keyName(k.bindings[i]);
        auto bg=active?theme.accent:theme.high;
        auto fg=active?theme.onAccent:theme.ink;
        auto corner=canvas.bigSur?7.f:14.f;
        canvas.box(box,corner,bg);state(n,box,corner,fg);
        bool longKey=(k.bindings[i]&ctrlBit)||!k.bindings[i];
        float width=longKey?(narrowPanel?63.f:86.f):44.f;
        Rect cap{box.r()-width-6,y+6,width,31};
        canvas.text(defaults[i].name,{box.x+10,y,box.w-width-22,43},narrowPanel?12.f:14.f,fg,600);
        canvas.box(cap,10,active?theme.surface:theme.tint);
        canvas.text(active?L"…":n.status,cap,narrowPanel?11.5f:13.5f,active?theme.ink:theme.onTint,720,Mid);
        if(i%2||i+1==int(k.bindings.size()))y+=47;
    }
    endScroll(y+4);
}

void App::releaseDeckKeys(){
    auto& k=deckKeys;
    k.capture=k.conflict=-1;
    k.notice.clear();
    while(!k.held.empty())deckKeyEvent(k.held.begin()->first,false,true);
}

bool App::deckKeyEvent(UINT vk,bool down,bool repeat){
    auto& k=deckKeys;
    auto& m=decks.mix;
    if(!down){
        auto it=k.held.find(vk);
        if(it==k.held.end())return false;
        auto held=it->second;k.held.erase(it);
        int i=held.deck;
        auto& d=decks.deck[i];
        if(together.guest()||d.id!=held.track||!current)return true;
        if(held.command==PreviewCue){
            if(playing&&(i?m.runB:!m.holdA))deckAction({A::Deck,D::Start,i});
            deckSeek(i,d.cue);
        }else if(held.command==HeldPad){
            m.side[i].pads&=~held.mask;
            if(decks.contact.active&&decks.contact.button.slot==i)decks.contact.pads&=~held.mask;
            publishDecks();
        }else if(held.command==HeldFx){
            m.beat(i)=k.fxReturn.unit;m.route=k.fxReturn.route;m.fxOn=k.fxReturn.power;
            publishDecks();
        }else if(held.command==D::Sync&&!repeat){
            if(now()-held.start>=1){
                decks.master=i;m.sync=1-i;publishDecks();
                showToast(i?L"Deck B · Tempo master":L"Deck A · Tempo master");
            }else deckAction({A::Deck,D::Sync,i},false);
        }
        request();return true;
    }
    if(dest.page!=Page::Remix||!loaded||modal||typing||searchFocus||editor.bound()||
       peek.shown()||shade.active||pages.active()||upNext.open||expanded||coverLyrics||
       immersive||previewScope||pulse.active()||GetKeyState(VK_MENU)<0)return false;
    bool ctrl=GetKeyState(VK_CONTROL)<0,shift=GetKeyState(VK_SHIFT)<0;
    unsigned code=vk|(ctrl?ctrlBit:0);
    if(ctrl&&!shift&&vk==VK_OEM_2){
        if(!repeat)deckKeyAction(A::DeckKeys);
        return true;
    }
    if(k.open){
        if(vk==VK_ESCAPE){
            if(repeat)return true;
            if(k.capture>=0){releaseDeckKeys();request();}
            else deckKeyAction(A::DeckKeys);
            return true;
        }
        if(k.capture<0)return bindable(code);
        if(repeat||vk==VK_SHIFT||vk==VK_CONTROL||vk==VK_MENU)return true;
        if(vk==VK_RETURN&&k.conflict>=0){
            std::swap(k.bindings[k.capture],k.bindings[k.conflict]);
        }else{
            k.conflict=-1;
            if(vk==VK_BACK||vk==VK_DELETE)code=0;
            else if(shift||!bindable(code)){
                k.notice=L"Reserved key. Use a letter, a number or punctuation, optionally with Ctrl.";
                request();return true;
            }
            auto it=std::ranges::find(k.bindings,code);
            if(code&&it!=k.bindings.end()&&it-k.bindings.begin()!=k.capture){
                k.conflict=int(it-k.bindings.begin());
                k.notice=keyName(code)+L" is assigned to "+bindingTitle(k.conflict)+L". Enter swaps keys. Esc cancels.";
                request();return true;
            }
            k.bindings[k.capture]=code;
        }
        k.notice=bindingTitle(k.capture)+L" · "+keyName(k.bindings[k.capture]);
        k.capture=k.conflict=-1;
        saveDeckKeys();request();return true;
    }
    if(fx.automatic.mode||!k.enabled||!current||together.guest()||drag.active||mixDrag.held)return false;
    if(ctrl&&shift&&decks.session.open){
        int i=decks.session.selected;
        if(vk>='1'&&vk<='8'){
            if(!repeat)performanceAction({A::Deck,D::Slice+vk-'1',i});
            return true;
        }
        if(vk>='A'&&vk<='B'){
            if(!repeat)performanceAction({A::Deck,D::DeckSelect,int(vk-'A')});
            return true;
        }
        if(vk=='R'){
            if(!repeat)performanceAction({A::Deck,D::Record});
            return true;
        }
    }
    if(!bindable(code))return false;
    auto it=std::ranges::find(k.bindings,code);
    if(it==k.bindings.end())return false;
    auto b=defaults[it-k.bindings.begin()];
    auto id=b.command;
    int i=b.side;
    if(k.held.contains(vk))return true;
    bool continuous=(id>=Slower&&id<=MoreMaster&&id!=CrossCenter)||id==D::Next||id==D::Prev;
    if(repeat&&!continuous)return true;
    syncDecks();
    auto& d=decks.deck[i];
    auto& p=m.side[i];
    bool modifier=d.shift||shift;
    auto hold=[&](Id command,unsigned mask=0){
        k.held[vk]={command,i,now(),mask,d.id};
    };
    auto adjust=[&](Id field,int v,int lo,int hi){
        deckAdjust({A::DeckValue,field,i},std::clamp(v,lo,hi),true);
    };
    if(id==D::Cue&&!modifier&&!(playing&&(i?m.runB:!m.holdA))&&std::abs(deckPosition(i)-d.cue)<.035){
        deckAction({A::Deck,D::Start,i});hold(PreviewCue);
    }else if(id==D::Sync&&!modifier){
        hold(D::Sync);
    }else if(id>=D::Pad&&id<D::Pad+8&&d.mode==1){
        unsigned mask=1u<<unsigned(id-D::Pad+(modifier?8:0));
        d.shift=false;
        hold(HeldPad,mask&~p.pads);
        if(decks.contact.active&&decks.contact.button.slot==i)decks.contact.pads|=mask;
        p.pads|=mask;publishDecks();
    }else if(id>=D::Pad&&id<D::Pad+8&&d.mode==5){
        // FX 2 temporarily owns the shared Beat FX selector. Mouse movement
        // and pointer capture changes must not release a keyboard pad.
        if(decks.contact.active||std::ranges::any_of(k.held,[](auto& h){return h.second.command==HeldFx;}))return true;
        k.fxReturn={m.beat(i),m.route,m.fxOn};
        hold(HeldFx);deckAction({A::Deck,id,i});
    }else if(id==Bank){
        int group=modifier?4:0;
        int next=d.mode/4==group/4?(d.mode+1)%4:0;
        deckAction({A::Deck,D::Mode+next,i});
    }else if(id==CrossLeft||id==CrossCenter||id==CrossRight){
        adjust(D::Cross,id==CrossCenter?50:m.cross+(id==CrossLeft?-5:5),0,100);
    }else if(id==Slower||id==Faster){
        int target=i?int(std::round(m.speed.ratio()*100)):mixState.songSettings(fx.studio).speed;
        adjust(D::Tempo,target+(id==Slower?-1:1),std::max(70,100-d.span()),100+d.span());
    }else if(id==Down||id==Up)adjust(D::Level,p.strip.level+(id==Down?-5:5),0,100);
    else if(id==LessBass||id==MoreBass)adjust(D::Low,p.strip.low+(id==LessBass?-1:1),-26,6);
    else if(id==LessHigh||id==MoreHigh)adjust(D::High,p.strip.high+(id==LessHigh?-1:1),-26,6);
    else if(id==LessMid||id==MoreMid)adjust(D::Mid,p.strip.mid+(id==LessMid?-1:1),-26,6);
    else if(id==LessTrim||id==MoreTrim)adjust(D::Trim,p.strip.trim+(id==LessTrim?-1:1),-60,9);
    else if(id==LessPhones||id==MorePhones)adjust(D::Phones,m.phones+(id==LessPhones?-5:5),0,100);
    else if(id==LessBlend||id==MoreBlend)adjust(D::Blend,m.blend+(id==LessBlend?-5:5),0,100);
    else if(id==LessMic||id==MoreMic)adjust(D::MicLevel,micLevel()+(id==LessMic?-5:5),0,maxMicLevel());
    else if(id==LessMaster||id==MoreMaster)adjust(D::Master,int(std::round(volume*100))+(id==LessMaster?-5:5),0,100);
    else if(id==LessFilter||id==MoreFilter)adjust(D::Filter,p.strip.filter+(id==LessFilter?-5:5),-100,100);
    else if(id==LessDepth||id==MoreDepth)adjust(D::Depth,m.beat(m.route).depth+(id==LessDepth?-5:5),0,100);
    else if(id==JogBack||id==JogForward){
        d.shift=false;
        deckSeek(i,deckPosition(i)+(id==JogBack?-1:1)*(modifier?5.:.05));
    }else deckAction({A::Deck,id,i});
    request();return true;
}
}
