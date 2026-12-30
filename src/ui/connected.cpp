#include "ui/sur.h"
#include "ui/sur_commands.h"
#include "ui/taskbar_flight.h"
#include "groups.h"
namespace pm {
void UI::groupCell(Rect b,groups::Ends ends,Color bg,Control* control,Color ink,bool vertical){
    if(b.w<=0||b.h<=0)return;
    if(canvas.bigSur){
        float radius=vertical?sur::tileRadius(b):sur::controlRadius(b);
        ends={radius,radius};
    }
    else if(control&&!control->connected&&!control->disabled&&!previewControls)
        ends=groups::morphEnds(ends,b.w,b.h,control->shape.unit());
    auto paint=[&](float radius){
        if(bg.a>0)canvas.box(b,radius,bg);
        if(!control||control->disabled)return;
        auto& n=*control;
        if(!n.connected){state(n,b,radius,ink);return;}
        if(!canvas.bigSur&&!reduce&&n.rippleAge<.46f){
            float f=n.rippleAge/.46f;
            canvas.mask(b,radius);
            canvas.circle(b.x+n.rippleX,b.y+n.rippleY,std::hypot(b.w,b.h)*(1-std::pow(1-f,3.f)),ink.alpha(.16f*(1-f)));
            canvas.unmask();
        }
        if(keyboard&&focus==n.key){
            focusLayer(b,std::max(3.f,radius),ink,2,2);
            if(!canvas.bigSur&&!season::festive())canvas.box(b.inset(4),std::max(1.f,radius-4),bg,1);
        }
    };
    if(ends.leading==ends.trailing){paint(ends.leading);return;}
    // Disjoint halves keep translucent fills, focus and ripples on the
    // same outline without allocating a path for each moving list row.
    for(bool leading:{true,false}){
        Rect cut=vertical?Rect{b.x-4,leading?b.y-4:b.cy(),b.w+8,b.h*.5f+4}:
            Rect{leading?b.x-4:b.cx(),b.y-4,b.w*.5f+4,b.h+8};
        canvas.clip(cut);paint(leading?ends.leading:ends.trailing);canvas.unclip();
    }
}

void UI::groupTile(Rect b,groups::Corners corners,Color bg,Control& control,Color ink){
    if(b.w<=0||b.h<=0)return;
    if(canvas.bigSur){
        float radius=sur::tileRadius(b);
        corners={{radius,radius},{radius,radius}};
    }
    else if(!control.connected&&!control.disabled&&!previewControls)
        corners=groups::morphCorners(corners,b.w,b.h,control.shape.unit());
    auto emit=[&](groups::Ends ends){
        auto paint=[&](float radius){
            if(bg.a>0)canvas.box(b,radius,bg);
            if(!control.disabled)state(control,b,radius,ink);
        };
        if(ends.leading==ends.trailing){paint(ends.leading);return;}
        for(bool leading:{true,false}){
            canvas.clip({leading?b.x-4:b.cx(),b.y-4,b.w*.5f+4,b.h+8});
            paint(leading?ends.leading:ends.trailing);
            canvas.unclip();
        }
    };
    auto [top,bottom]=corners;
    if(top.leading==bottom.leading&&top.trailing==bottom.trailing){emit(top);return;}
    for(bool upper:{true,false}){
        canvas.clip({b.x-4,upper?b.y-4:b.cy(),b.w+8,b.h*.5f+4});
        emit(upper?top:bottom);
        canvas.unclip();
    }
}

void UI::connected(Rect group,std::span<const Part> parts,bool vertical,float font,float opening,taskbar::Flight* flight){
    if(parts.empty()||parts.size()>groups::capacity||group.w<1||group.h<1)return;
    std::array<Control*,groups::capacity> controls{};
    std::array<groups::State,groups::capacity> springs{};
    std::array<groups::Cell,groups::capacity> cells{};
    std::array<float,groups::capacity> textWidth{};
    std::array<View,groups::capacity> labels{};
    if(canvas.bigSur)font*=.95f;
    float main=vertical?group.h:group.w,cross=vertical?group.w:group.h;
    // Reserve the largest animated gap so hovering a neighbour cannot
    // flip an entire row between its short and long labels.
    float required=(groups::gap+1.4f)*float(parts.size()-1);
    bool canShorten=false;
    auto measure=[&](size_t i,View label){
        labels[i]=label;
        auto& p=parts[i];
        if(!p.caption&&p.icon)return 36.f;
        textWidth[i]=canvas.text(label,{0,0,540,32},font,{},620);
        return std::max(36.f,textWidth[i]+(p.icon?37:15));
    };
    for(size_t i=0;i<parts.size();i++){
        auto& p=parts[i];
        auto& n=node(p.action,group,p.name,p.checked);
        controls[i]=&n;n.disabled=p.disabled;n.connected=true;
        if(!vertical&&p.action.type==A::Listen&&p.icon&&!p.caption)n.compactCaption=true;
        float min=vertical?40.f:measure(i,p.name);
        required+=min;
        canShorten|=!p.compactName.empty();
        springs[i]={p.disabled?0.f:n.hover.get(),p.disabled?0.f:n.press.get(),
            previewControls?0.f:p.disabled?n.select.get():n.shape.get(),p.weight,min};
    }
    if(canShorten&&!vertical&&required>main){
        for(size_t i=0;i<parts.size();i++)if(!parts[i].compactName.empty()){
            springs[i].minimum=measure(i,parts[i].compactName);
            controls[i]->compactCaption=true;
        }
    }
    // Keep a stable target for each segment. Feedback changes the face, not
    // the widths of all its neighbours.
    auto layout=springs;
    if(canvas.bigSur)for(auto& item:layout)item.hover=item.down=item.checked=0;
    groups::distribute(main,cross,vertical,{layout.data(),parts.size()},cells);
    bool segments=canvas.bigSur&&!vertical&&!flight&&parts.size()>1&&
        std::all_of(parts.begin(),parts.end(),[](const Part& p){
            return p.caption&&(p.tone==Tone::Soft||p.tone==Tone::Surface||p.tone==Tone::Row||p.tone==Tone::Role);
        });
    if(segments){
        auto track=group.center(group.w,std::min(group.h,34.f));
        canvas.box(track,10,theme.ink.alpha(.105f));
        for(size_t i=1;i<parts.size();++i){
            float show=1-std::max(controls[i-1]->color.unit(),controls[i]->color.unit());
            float x=track.x+(cells[i-1].start+cells[i-1].size+cells[i].start)*.5f;
            canvas.box({x-.5f,track.y+9,1,track.h-18},.5f,theme.ink.alpha(.16f*show));
        }
    }
    for(size_t i=0;i<parts.size();i++){
        auto& p=parts[i];auto& n=*controls[i];auto cell=cells[i];
        float hover=springs[i].hover,press=springs[i].down;
        Rect b=vertical?Rect{group.x,group.y+cell.start,group.w,cell.size}:Rect{group.x+cell.start,group.y,cell.size,group.h};
        b.y+=p.offsetY;
        if(flight){
            b=flight->move(taskbar::Back+unsigned(i),b);
            cell.leading=std::min(cell.leading,.5f*std::min(b.w,b.h));
            cell.trailing=std::min(cell.trailing,.5f*std::min(b.w,b.h));
        }
        bool preview=p.action.type==A::Peek;
        auto cellMotion=motion(b,opening,float(i),vertical?flow::Axis::Y:flow::Axis::None,!vertical&&!preview);
        n.zoom=pose.scale;n.unclipped=screen(b);n.bounds=n.unclipped.intersect(hitClip);
        if(n.bounds.h<=0||n.bounds.w<=0||b.w<1||b.h<1)continue;
        Color bg=theme.low,ink=theme.ink,selected=theme.accent,onSelected=theme.onAccent;
        switch(p.tone){
        case Tone::Filled:bg=theme.accent;ink=theme.onAccent;break;
        case Tone::Accent:bg=theme.alt;ink=theme.onAlt;break;
        case Tone::Negative:bg=theme.red;ink=theme.surface;break;
        case Tone::Danger:ink=theme.red;break;
        case Tone::Track:bg=theme.surface.alpha(.64f);ink=theme.onTint;break;
        case Tone::Glass:bg=p.caption?theme.high.alpha(.73f):theme.ink.alpha(.058f);break;
        case Tone::Role:case Tone::Soft:bg=theme.high;break;
        case Tone::Row:bg=theme.surface.alpha(.76f);ink=theme.sub;break;
        case Tone::Transport:bg=theme.accent;ink=theme.onAccent;break;
        case Tone::Play:bg=theme.alt;ink=theme.onAlt;selected=theme.selectedPlay();onSelected=ink;break;
        default:break;
        }
        if(vertical){selected=theme.tint;onSelected=theme.onTint;}
        if(previewControls&&p.tone!=Tone::Filled&&p.tone!=Tone::Accent&&p.tone!=Tone::Negative){
            bg=theme.high;selected=theme.tint;onSelected=theme.onTint;
            if(p.tone==Tone::Track||p.tone==Tone::Row){
                // Nested controls sit on a translucent track of the same
                // hue. Separate them with a small tone change, no outline.
                bg=mix(bg,theme.ink,.10f);
                ink=p.tone==Tone::Track?theme.accent:theme.ink;
            }
        }
        bg=mix(bg,selected,n.color.unit());ink=mix(ink,onSelected,n.color.unit());
        bg=mix(bg,ink,std::clamp(hover*.085f+press*.095f,0.f,.22f));
        if(p.emphasis>0&&!canvas.bigSur){
            // Keep the group's shared seams and spring-driven corner shapes.
            // Only the middle cell gets a solid fill in the expanded view.
            const bool primary=p.tone==Tone::Play;
            auto face=primary?mix(theme.accent,theme.ink,hover*.07f+press*.09f):
                              theme.ink.alpha(.115f+hover*.075f+press*.09f);
            bg=mix(bg,face,p.emphasis);
            ink=mix(ink,primary?theme.onAccent:theme.ink,p.emphasis);
            if(primary){
                // The play surface keeps soft inner corners at rest and
                // rounds into a capsule as the glyph changes to pause.
                float soft=.30f*p.emphasis*(1-n.press.unit());
                auto ends=groups::morphEnds({cell.leading,cell.trailing},b.w,b.h,soft);
                cell.leading=ends.leading;cell.trailing=ends.trailing;
            }
        }
        if(previewControls)bg=previewFill(bg);
        else if(vertical&&modal&&p.tone!=Tone::Glass&&p.tone!=Tone::Soft)bg=bg.alpha(.69f);
        // Assigned roles are read-only but still need to identify the singer.
        if(p.disabled&&!(p.tone==Tone::Role&&p.checked)){bg=bg.alpha(.50f);ink=ink.alpha(.36f);}
        if(nativeUI&&nativeFace(n,b,p.icon,bg,ink,p.caption||!p.icon,font))continue;
        if(canvas.bigSur){
            float h=n.hover.unit(),down=n.press.unit(),sel=n.color.unit();
            auto face=b.center(b.w,std::min(32.f,b.h));
            if(vertical){
                face=b.inset(2);
                auto hot=p.disabled?0.f:std::max(h,down);
                canvas.box(face,6,mix(theme.tint.alpha(sel),theme.accent,hot));
                ink=mix(p.tone==Tone::Danger?theme.red:theme.ink,theme.onAccent,hot);
            }else if(segments){
                canvas.box(face.inset(1),8,mix(theme.ink.alpha(.05f*h+.12f*down),theme.accent,sel));
                ink=mix(theme.ink,theme.onAccent,sel);
            }else if(p.tone==Tone::Play||p.tone==Tone::Transport||(!p.caption&&p.icon&&
                      p.tone!=Tone::Negative&&p.tone!=Tone::Filled&&p.tone!=Tone::Accent)){
                face=b.center(std::min(48.f,b.w),std::min(40.f,b.h));
                ink=p.tone==Tone::Danger?theme.red:mix(theme.ink,theme.accent,p.tone==Tone::Play?0.f:sel);
                if(p.emphasis>0&&p.tone==Tone::Play){
                    float d=std::min(b.h,b.w)*(1-.05f*down);
                    face=mix(face,b.center(d,d),p.emphasis);
                    canvas.box(face,std::lerp(8.f,d*.5f,p.emphasis),
                               mix(theme.accent,theme.ink,h*.08f+down*.10f).alpha(p.emphasis*(p.disabled?.4f:1.f)));
                    ink=mix(ink,theme.onAccent,p.emphasis);
                }else canvas.box(face,8,ink.alpha(.08f*h+.11f*down));
            }else{
                bool primary=p.tone==Tone::Filled||p.tone==Tone::Accent||p.tone==Tone::Negative;
                if(primary&&p.tone!=Tone::Negative){
                    bg=theme.accent.alpha(p.disabled?.5f:1.f);
                    ink=theme.onAccent;
                }else if(!primary){
                    bg=mix(theme.high,theme.accent,sel);
                    ink=mix(p.tone==Tone::Danger?theme.red:theme.ink,theme.onAccent,sel);
                }
                sur::button(canvas,face,bg,ink,down,h,primary||p.checked);
            }
            if(p.disabled&&!(p.tone==Tone::Role&&p.checked))ink=ink.alpha(.4f);
            state(n,face,7,ink,false);
        }else groupCell(b,{cell.leading,cell.trailing},bg,&n,ink,vertical);
        auto center=canvas.bigSur?b:b.move(0,-.8f*hover+press);
        bool command=canvas.bigSur&&!segments&&sur::command(p.action,p.icon);
        auto glyphInk=command?sur::commandInk(ink,theme):ink;
        bool filled=p.checked||p.filled||command;
        if(p.tone==Tone::Play){
            float d=std::min(canvas.bigSur?34.f:45.f,.79f*std::min(b.w,b.h))*(1-.055f*press);
            if(!reduce)d*=1+.09f*hover+.32f*hover*(1-hover);
            canvas.play(center.center(d,d),n.select.unit(),glyphInk);
        }else if(vertical){
            float left=p.icon?51.f:18.f;
            if(p.icon)animatedIcon(n,p.icon,{center.x+12,center.y,30,center.h},canvas.bigSur?18:21, canvas.bigSur||p.tone==Tone::Danger?glyphInk:theme.accent,filled);
            titleLine(n,p.name,{center.x+left,center.y,b.w-left-(p.checked?40:14),b.h},font,ink,620);
            if(p.checked)canvas.icon(ic::check,{b.r()-39,center.y,30,b.h},20,ink,true);
        }else if(p.caption||!p.icon){
            float prefix=p.icon?24.f:0.f;
            float width=std::min(b.w-8,textWidth[i]+prefix+2);
            float x=center.cx()-width*.5f;
            if(p.icon)animatedIcon(n,p.icon,{x,center.y,19,b.h},19,glyphInk,filled);
            canvas.text(labels[i],{x+prefix,center.y,width-prefix,b.h},font,ink,620,Mid);
        }else{
            float iconSize=p.tone==Tone::Transport?std::min(32.f,b.h*.56f):std::min(22.f,b.h*.56f);
            animatedIcon(n,p.icon,center,canvas.bigSur?iconSize*.93f:iconSize,glyphInk,filled);
        }
    }
}
}
