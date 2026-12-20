// SPDX-License-Identifier: GPL-3.0-only
// Native drawing and glyph fragmentation for JIZURA's item model (MIT).
#include "kinetic/draw.h"

namespace pm::kinetic::expr {
namespace {
Matrix skew(float angle){return Matrix(1,0,std::tan(angle/degrees),1,0,0);}
V gradient(V colors){
    auto stops=list();
    if(colors.size()==2&&colors[0u].kind==V::Label){
        stops.push(list({0,colors[0u]}));stops.push(list({1,colors[1u]}));
    }else stops=colors;
    return record({{L"type"_k,L"linear"_v},{L"points"_k,list({0,-50,0,50})},{L"stops"_k,stops}});
}
struct Glyph {
    Surface& surface;
    Geometry path;
    float size{},sx{},sy{},angle{},x{},y{},w{},h{};
    V color,style;
    float alpha{},progress{};
    Color accent{};
    WordInk word{};
    void fill(V ink,float a,float dx=0,float dy=0){
        if(a<=.002f)return;
        auto saved=surface.transform;
        if(dx||dy)surface.apply(Matrix::Translation(dx,dy));
        surface.ctx.at(L"fillStyle"_k)=ink;
        surface.ctx.at(L"globalAlpha"_k)=a;
        surface.glyph(path.Get(),ink,a*surface.opacity);
        if(dx||dy)surface.set(saved);
    }
    void sweep(float a){
        if(!surface.painter.line->karaoke.tokens.empty()){
            if(!word.visible()||a<.002f)return;
            auto vocalColor=colorValue(accent);
            if(word.complete()){fill(vocalColor,a*word.opacity);return;}
            // The mask stays in the local coordinates of the moving letter.
            // Its two stops are the ytm-rs sweep, not a whole-line timer.
            auto stop=own(Str(vocalColor.label())+L"00");
            auto points=list({(word.solid-.5f)*w,0,(word.edge-.5f)*w+100.f/size,0});
            auto stops=list({list({0,vocalColor}),list({1,stop})});
            fill(record({{L"type"_k,L"linear"_v},{L"points"_k,points},{L"stops"_k,stops}}),a*word.opacity);
            return;
        }
        if(progress<=0||a<.002f)return;
        auto sung=colorValue(accent);
        if(progress>=1){fill(sung,a);return;}
        auto clips=surface.layer->clips;
        surface.clip({-100,-150,100-w*.5f+progress*w,300});
        fill(sung,a);surface.layer->unwind(clips);
    }
    void paint(V it,V c){
        auto ctx=surface.ctx;
        auto unitScale=100.f/std::max(1.f,size);
        auto base=surface.transform;
        surface.apply(Matrix::Scale(sx/unitScale,sy/unitScale)*skew(value(c,L"skew"_k))*
            Matrix::Rotation(angle)*Matrix::Translation(x,y));
        auto depth=surface.layer->clips;
        auto clipX=c[L"clipX"_k],clipY=c[L"clipY"_k];
        if(clipX||clipY){
            auto left=num(clipX[0u],-.8f),top=num(clipY[0u],-.8f);
            auto dw=num(clipX[1u],.8f)-left,dh=num(clipY[1u],.8f)-top;
            if(dw<=0||dh<=0){surface.set(base);return;}
            surface.clip({left*w,top*h,dw*w,dh*h});
        }
        bool outlineOnly=bool(c[L"outline"_k]);
        bool solid=it[L"fill"_k]!=V(false)&&!outlineOnly;
        float amount=alpha*value(it,L"fillAlpha"_k,1);
        auto shadow=it[L"shadow"_k],ext=it[L"extrude"_k];
        if(surface.painter.lyricsOnly&&solid){
            // A tight keyline keeps white and coloured letters legible on
            // bright art without dimming a single rectangle of the image.
            const float d=std::clamp(1.35f*unitScale,.88f,3.f);
            for(float u:{-d,d})for(float v:{-d,d})
                fill(L"#080811"_v,alpha*.52f,u,v+d*.42f);
        }
        float blur=unitScale*std::max(value(c,L"blur"_k),value(it,L"blur"_k));
        auto& painter=surface.painter;
        auto recipe=painter.line->arrangement.keys[Treatment];
        if(shadow&&solid&&painter.lettering==&surface&&(recipe==L"softShadow"||recipe==L"glow")){
            // The coloured halo is convolved once on the transparent
            // lettering texture, never on the photograph behind it.
            auto& halo=painter.shadow;
            auto blurSize=value(shadow,L"blur"_k);
            if(blurSize>halo.softness){
                auto shade=parse(shadow[L"color"_k]);
                if(recipe==L"softShadow"){
                    shade.r*=.39f;shade.g*=.39f;shade.b*=.39f;
                    shade.a*=.8f;
                }
                halo={shade,blurSize,value(shadow,L"dx"_k),value(shadow,L"dy"_k)};
            }
        }else if(shadow&&solid){
            auto tint=shadow[L"color"_k];if(!tint)tint=L"#000000aa"_v;
            float dx=value(shadow,L"dx"_k)*unitScale,dy=value(shadow,L"dy"_k)*unitScale;
            float r=std::min(15.f,value(shadow,L"blur"_k)*unitScale*.52f);
            fill(tint,alpha*(r<.5f?1.f:.48f),dx,dy);
            if(r>.5f)for(int j=0;j<6;++j){
                auto theta=j*60/degrees;
                fill(tint,alpha*.15f,dx+r*std::cos(theta),dy+r*std::sin(theta));
            }
        }
        if(ext&&!outlineOnly){
            int n=std::clamp(ext[L"n"_k].integer(),0,20);
            for(int j=n;j>0;--j){
                float k=float(j)/n;
                auto a=alpha*value(ext,L"a"_k,1)*(ext[L"fade"_k]?1.f-(k-1.f/n)*.85f:1.f);
                fill(ext[L"color"_k]?ext[L"color"_k]:L"#000"_v,a,
                    value(ext,L"dx"_k)*k*unitScale/sx,value(ext,L"dy"_k)*k*unitScale/sy);
            }
        }
        auto dash=it[L"dash"_k];bool dashed=dash.present()&&num(dash)<1;
        if(blur>.5f&&solid){
            for(int j=0;j<8;++j){
                float theta=j*45/degrees,r=std::min(30.f,blur)*.7f;
                fill(style,amount*.13f,r*std::cos(theta),r*std::sin(theta));
            }
            amount*=std::max(.08f,1.f-blur*.08f);
        }
        bool stroke=outlineOnly||dashed||value(it,L"stroke"_k)>0;
        bool under=it[L"strokeUnder"_k]||dashed;
        if(solid&&!under){fill(style,amount);sweep(amount);}
        if(stroke){
            ctx.at(L"globalAlpha"_k)=alpha;
            auto col=c[L"color"_k]?c[L"color"_k]:it[L"strokeColor"_k]?it[L"strokeColor"_k]:color;
            // The outline may be the only ink left when the layout's paper
            // is removed. Use the same contrast correction as solid text.
            if(painter.lyricsOnly&&!solid&&recipe==L"outline")col=color;
            ctx.at(L"strokeStyle"_k)=col;
            float thickness=std::max(.4f,value(it,L"stroke"_k)*unitScale);
            ctx.at(L"lineWidth"_k)=(it[L"stroke"_k]?thickness:2.f)/std::sqrt(std::abs(sx*sy));
            ctx.at(L"lineJoin"_k)=L"round"_v;
            ctx.at(L"dashes"_k)=dashed?list({std::max(.01f,320*num(dash)),320}):it[L"strokeDash"_k];
            surface.shape(path.Get(),true);
            if(painter.lyricsOnly&&!solid)sweep(amount);
        }
        if(solid&&under){fill(style,amount);sweep(amount);}
        surface.layer->unwind(depth);
        surface.set(base);
    }
    bool fragments(V it,V glyph,V identity){
        auto fn=it[L"pieceFn"_k];
        if(!fn||it[L"fill"_k]==V(false)||it[L"gradient"_k]||it[L"dash"_k].present())return false;
        auto& painter=surface.painter;
        uint32_t seed=it[L"shatter"_k]?uint32_t(it[L"seed"_k].integer()):0;
        if(it[L"shatter"_k]&&!seed)seed=1;
        auto parts=painter.resources.pieces(path,painter.root,seed);
        if(parts.empty())return false;
        auto scale=size*.01f;
        auto base=surface.transform;
        auto local=Matrix::Scale(sx*scale,sy*scale)*Matrix::Rotation(angle)*Matrix::Translation(x,y);
        bool moving=false;
        auto motions=array(unsigned(parts.size()));
        for(unsigned i=0;i<parts.size();++i){
            auto& piece=parts[i];
            auto p=record({{L"cx"_k,piece.center.x*.01f},{L"cy"_k,piece.center.y*.01f},
                {L"w"_k,piece.w*.01f},{L"h"_k,piece.h*.01f},{L"area"_k,piece.area*.0001f},{L"id"_k,piece.id}});
            auto pos=local.TransformPoint(piece.center);
            auto motion=fn({glyph[L"i"_k],i,p,pos.x,pos.y,glyph});
            if(motion!=identity)moving=true;
            motions.at(i)=motion;
        }
        if(!moving)return false;
        for(unsigned j=0;j<parts.size();++j){
            auto t=motions[j];
            auto a=alpha*value(t,L"a"_k,1);
            if(!t||a<=.003f)continue;
            auto& piece=parts[j];
            auto center=piece.center,pos=local.TransformPoint(center);
            float stretch=std::max(.001f,value(t,L"st"_k,1)),d=value(t,L"sdir"_k);
            auto factor=scale*value(t,L"s"_k,1);
            auto m=Matrix::Translation(-center.x,-center.y)*Matrix::Scale(factor*sx,factor*sy)*
                Matrix::Rotation(angle+value(t,L"rot"_k)-d)*Matrix::Scale(stretch,1/std::sqrt(stretch))*
                Matrix::Rotation(d)*Matrix::Translation(pos.x+value(t,L"dx"_k),pos.y+value(t,L"dy"_k));
            surface.set(m*base);
            path=piece.shape;
            fill(style,a);sweep(a);
        }
        surface.set(base);
        return true;
    }
};
}
V Painter::drawItem(V env,V it){
    Surface* surface=surfaceOf(env[L"ctx"_k]);
    if(!surface||!line)return nullptr;
    auto& out=*surface;
    out.hasLetters=true;
    auto ctx=out.ctx;
    auto content=it[L"text"_k].label();
    if(lyricsOnly&&content!=line->text&&!line->text.contains(content)){
        // A lyric can be split into columns or rows. Only allow the
        // lettering of the current line, not timestamps or layout labels.
        auto source=line->text;
        for(auto c:content){
            if(c<=32||c==0x3000)continue;
            auto match=source.find(c);
            if(match==View::npos)return nullptr;
            source.remove_prefix(match+1);
        }
    }
    auto size=value(it,L"size"_k);
    auto alpha=value(it,L"alpha"_k,1);
    if(content.empty()||size<.5f||size>48000||alpha<.002f)return nullptr;
    if(root[L"hideDecoText"_k]({env,it[L"text"_k]}))return nullptr;
    auto layout=it[L"_lay"_k];if(!layout)layout=root[L"layoutText"_k]({it});
    auto x=value(it,L"x"_k),y=value(it,L"y"_k);
    auto sx=value(it,L"sx"_k,1),sy=value(it,L"sy"_k,1);
    auto tint=it[L"color"_k]?it[L"color"_k]:L"#fff"_v;
    out.save();
    out.apply(skew(value(it,L"skew"_k))*Matrix::Rotation(value(it,L"rot"_k))*Matrix::Translation(x,y));
    if(it[L"blend"_k])ctx.at(L"globalCompositeOperation"_k)=it[L"blend"_k];
    V fill;
    if(it[L"gradient"_k])fill=gradient(it[L"gradient"_k]);
    else if(it[L"pattern"_k]){
        auto c=it[L"patternColor"_k]?it[L"patternColor"_k]:tint;
        fill=root[L"textPattern"_k]({ctx,it[L"pattern"_k],c,it[L"patternBg"_k],100,size*.01f*value(env,L"scale"_k,1)});
    }
    auto boxes=list();
    float l=1e8f,r=-1e8f,top=l,bottom=r;
    auto source=line->text;
    auto start=it[L"sungAt"_k].present()?size_t(it[L"sungAt"_k].integer()):source.find(content);
    size_t search=start==View::npos?0:start;
    bool vocal=it[L"charFns"_k].present()||source==content||it[L"ghost"_k]!=V(false);
    auto glyphs=layout.items();
    for(size_t j=0;j<glyphs.size();++j){
        auto g=glyphs[j];
        auto label=g[L"ch"_k].label();
        auto offset=source.find(label,search);
        if(offset!=View::npos)search=offset+label.size();
        if(label.empty()||label==L" "||label==L"　")continue;
        auto c=it[L"charFn"_k]({g[L"i"_k],g,layout[L"N"_k]});
        if(c[L"hide"_k])continue;
        auto a=alpha*value(c,L"a"_k,1);
        if(a<.002f)continue;
        auto ch=c[L"ch"_k]?c[L"ch"_k].label():label;
        float f=value(g,L"fs"_k,1),s=value(c,L"s"_k,1);
        float gx=(value(g,L"x"_k)+value(g,L"vx"_k))*sx+value(c,L"dx"_k);
        float gy=(value(g,L"y"_k)+value(g,L"vy"_k))*sy+value(c,L"dy"_k);
        float scalex=sx*s*f*value(c,L"sx"_k,1),scaley=sy*s*f*value(c,L"sy"_k,1);
        if(std::abs(scalex)<1.e-5f||std::abs(scaley)<1.e-5f||std::abs(scalex)>500||std::abs(scaley)>500)continue;
        float w=value(g,L"w"_k),h=value(g,L"h"_k);
        bool match=offset!=View::npos&&ch==label;
        bool contextual=match&&line->japanese;
        auto path=outline(contextual?source:ch,it[L"font"_k],contextual?int(offset):-1);
        if(!path.geometry)continue;
        size_t chars=label.size();
        if(path.cluster&&path.first==offset&&!it[L"vertical"_k]&&j+path.length<=glyphs.size()){
            bool together=true;
            for(unsigned u=1;u<path.length;++u){
                auto next=glyphs[j+u];
                if(next[L"li"_k]!=g[L"li"_k]||next[L"ch"_k].label()!=source.substr(offset+u,1))together=false;
            }
            if(together){
                path.geometry=path.cluster;chars=path.length;
                j+=chars-1;search=offset+chars;
                float extra=value(glyphs[j],L"x"_k)-value(g,L"x"_k);
                gx+=extra*sx*.5f;w+=extra;
            }
        }
        float bw=w*sx*s,bh=h*sy*s;
        l=std::min(l,gx-bw*.5f);r=std::max(r,gx+bw*.5f);
        top=std::min(top,gy-bh*.5f);bottom=std::max(bottom,gy+bh*.5f);
        boxes.push(record({{L"x"_k,gx},{L"y"_k,gy},{L"w"_k,bw},{L"h"_k,bh}}));
        auto col=c[L"color"_k]?c[L"color"_k]:tint;
        if(lyricsOnly&&col.kind==V::Label){
            // Several layouts set almost black type on a light paper card.
            // The player omits the card, so give its ink a readable value.
            auto ink=parse(col);
            float yInk=ink.r*.213f+ink.g*.715f+ink.b*.072f;
            if(yInk<.52f&&ink.a>.96f)
                col=colorValue(mix(ink,Color::rgb(0xfffaff),(.8f-yInk)/(1-yInk)));
        }
        float progress=match&&vocal?unit(float((line->progress-offset)/chars)):0;
        float angle=value(c,L"rot"_k)+(g[L"r90"_k]?90.f:0.f);
        Glyph glyph{out,path.geometry,size,scalex,scaley,angle,gx,gy,w*100/size,h*100/size,col,fill?fill:col,a,progress,line->accent};
        if(match&&vocal&&!line->karaoke.tokens.empty())glyph.word=line->karaoke.glyph(offset,chars);
        if(!it[L"pieceFn"_k]||c[L"ch"_k]||c[L"outline"_k]||c[L"clipX"_k]||c[L"clipY"_k]||
           !glyph.fragments(it,g,root[L"PID"_k]))
            glyph.paint(it,c);
        ++report.glyphs;
    }
    out.restore();
    if(!boxes.size())return nullptr;
    return record({{L"x0"_k,x+l},{L"x1"_k,x+r},{L"y0"_k,y+top},{L"y1"_k,y+bottom},{L"boxes"_k,boxes},{L"cx"_k,x},{L"cy"_k,y}});
}
}
