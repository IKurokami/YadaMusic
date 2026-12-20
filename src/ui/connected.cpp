#include "ui/ui.h"
#include "groups.h"
namespace pm {
void UI::connected(Rect group,std::span<const Part> parts,bool vertical,float font,float opening){
    if(parts.empty()||parts.size()>groups::capacity||group.w<1||group.h<1)return;
    std::array<Control*,groups::capacity> controls{};
    std::array<groups::State,groups::capacity> springs{};
    std::array<groups::Cell,groups::capacity> cells{};
    std::array<float,groups::capacity> textWidth{};
    float main=vertical?group.h:group.w,cross=vertical?group.w:group.h;
    for(size_t i=0;i<parts.size();i++){
        auto& p=parts[i];
        auto& n=node(p.action,group,p.name,p.checked);
        controls[i]=&n;n.disabled=p.disabled;n.connected=true;
        bool caption=p.caption||!p.icon;
        if(caption)textWidth[i]=canvas.text(p.name,{0,0,540,32},font,{},620);
        float min=vertical?40.f:std::max(36.f,caption?textWidth[i]+(p.icon?37:15):36);
        springs[i]={p.disabled?0.f:n.hover.get(),p.disabled?0.f:n.press.get(),n.select.get(),p.weight,min};
    }
    groups::distribute(main,cross,vertical,{springs.data(),parts.size()},cells);
    for(size_t i=0;i<parts.size();i++){
        auto& p=parts[i];auto& n=*controls[i];auto cell=cells[i];
        float hover=springs[i].hover,press=springs[i].down;
        if(p.tone==Tone::Transport||p.tone==Tone::Play){
            float round=std::min(cross,cell.size)*.5f;
            float amount=p.tone==Tone::Play?std::lerp(.62f,1.f,n.select.unit()):.94f;
            cell.leading=cell.trailing=round*std::clamp(amount-.3f*press+.06f*hover,.36f,1.f);
        }
        Rect b=vertical?Rect{group.x,group.y+cell.start,group.w,cell.size}:Rect{group.x+cell.start,group.y,cell.size,group.h};
        bool preview=p.action.type==A::Peek;
        auto cellMotion=motion(b,opening,float(i),vertical?flow::Axis::Y:flow::Axis::None,!vertical&&!preview);
        n.zoom=pose.scale;n.unclipped=screen(b);n.bounds=n.unclipped.intersect(hitClip);
        if(n.bounds.h<=0||n.bounds.w<=0)continue;
        Color bg=theme.low,ink=theme.ink,selected=theme.accent,onSelected=theme.onAccent;
        switch(p.tone){
        case Tone::Filled:bg=theme.accent;ink=theme.onAccent;break;
        case Tone::Accent:bg=theme.alt;ink=theme.onAlt;break;
        case Tone::Negative:bg=theme.red;ink=theme.surface;break;
        case Tone::Danger:ink=theme.red;break;
        case Tone::Track:bg=theme.surface.alpha(.64f);ink=theme.onTint;break;
        // Keep lettering legible over crisp, refracted artwork. Only the
        // buttons carry the extra colour, just as in Control center.
        case Tone::Glass:bg=p.caption?theme.high.alpha(.73f):theme.ink.alpha(.058f);break;
        case Tone::Soft:bg=theme.high;break;
        case Tone::Row:bg=theme.surface.alpha(.76f);ink=theme.sub;break;
        case Tone::Transport:bg=theme.accent;ink=theme.onAccent;break;
        case Tone::Play:bg=theme.alt;ink=theme.onAlt;selected=mix(bg,theme.panel,.15f);onSelected=ink;break;
        default:break;
        }
        if(vertical){selected=theme.tint;onSelected=theme.onTint;}
        bg=mix(bg,selected,n.color.unit());ink=mix(ink,onSelected,n.color.unit());
        bg=mix(bg,ink,std::clamp(hover*.085f+press*.095f,0.f,.22f));
        if(vertical&&modal&&p.tone!=Tone::Glass)bg=bg.alpha(.69f);
        if(p.disabled){bg=bg.alpha(.50f);ink=ink.alpha(.36f);}
        // Clip two rounded-rect fills to disjoint halves. The GPU rounds the
        // outside ends independently, without allocating a geometry per frame.
        auto half=[&](bool leading){
            float rad=leading?cell.leading:cell.trailing;
            Rect cut=vertical?Rect{b.x-2,leading?b.y-2:b.cy(),b.w+4,b.h*.5f+2}:
                Rect{leading?b.x-2:b.cx(),b.y-2,b.w*.5f+2,b.h+4};
            canvas.clip(cut);
            canvas.box(b,rad,bg);
            if(!reduce&&n.rippleAge<.46f){
                float f=n.rippleAge/.46f;
                canvas.mask(b,rad);
                canvas.circle(b.x+n.rippleX,b.y+n.rippleY,std::hypot(b.w,b.h)*(1-std::pow(1-f,3.f)),ink.alpha(.16f*(1-f)));
                canvas.unmask();
            }
            if(keyboard&&focus==n.key){
                canvas.box(b.inset(2),std::max(1.f,rad-2),ink,2);
                canvas.box(b.inset(4),std::max(1.f,rad-4),bg,1);
            }
            canvas.unclip();
        };
        if(cell.leading==cell.trailing&&n.rippleAge>=.46f&&(!keyboard||focus!=n.key))
            canvas.box(b,cell.leading,bg);
        else{half(true);half(false);}
        auto center=b.move(0,-.8f*hover+press);
        if(p.tone==Tone::Play){
            float d=std::min(45.f,.79f*std::min(b.w,b.h))*(1-.055f*press);
            canvas.play(center.center(d,d),n.select.unit(),ink);
        }else if(vertical){
            float left=p.icon?51.f:18.f;
            if(p.icon)canvas.icon(p.icon,{center.x+12,center.y,30,center.h},21, p.tone==Tone::Danger?ink:theme.accent,p.filled||p.checked);
            titleLine(n,p.name,{center.x+left,center.y,b.w-left-(p.checked?40:14),b.h},font,ink,620);
            if(p.checked)canvas.icon(ic::check,{b.r()-39,center.y,30,b.h},20,ink,true);
        }else if(p.caption||!p.icon){
            float prefix=p.icon?24.f:0.f;
            float width=std::min(b.w-8,textWidth[i]+prefix+2);
            float x=center.cx()-width*.5f;
            if(p.icon)canvas.icon(p.icon,{x,center.y,19,b.h},19,ink,p.checked||p.filled);
            canvas.text(p.name,{x+prefix,center.y,width-prefix,b.h},font,ink,620,Mid);
        }else{
            float iconSize=p.tone==Tone::Transport?std::min(32.f,b.h*.56f):std::min(22.f,b.h*.56f);
            float size=iconSize*(1+.045f*hover-.065f*press+.025f*n.select.get());
            float angle=0;
            if(p.icon==ic::favorite){
                float pop=4*n.select.unit()*(1-n.select.unit());
                size*=1+.29f*pop;angle=-16*pop;
                if(n.selected&&pop>.01f){
                    for(int k=0;k<6;k++){
                        float phi=k*1.0472f-.42f,dist=iconSize*(.49f+.31f*n.select.unit());
                        canvas.circle(center.cx()+dist*std::cos(phi),center.cy()+dist*std::sin(phi),1.7f*pop,ink.alpha(pop));
                    }
                }
            }
            if(p.icon==ic::shuffle||p.icon==ic::repeat||p.icon==ic::repeat_one)
                angle=-34*press+11*hover;
            if(p.icon==ic::refresh)angle=press*90+hover*45;
            if(p.icon==ic::skip_next||p.icon==ic::chevron_right)center.x+=2*hover+2*press;
            if(p.icon==ic::skip_previous||p.icon==ic::chevron_left)center.x-=2*hover+2*press;
            canvas.rotatingIcon(p.icon,center,std::round(size*2)*.5f,ink,angle,p.filled||p.checked);
        }
    }
}
}
