// SPDX-License-Identifier: GPL-3.0-only
// The project panel has its own viewport and never inherits editor motion.
{
    const auto projectClip=hitClip;
    hitClip=projectClip.intersect(tree);
    canvas.clip(tree);
    float extent=4;
    for(int g=0;g<4;++g)if(fileCounts[g]){
        auto& open=storeMotionState.groups[g];
        open.to(!(storeView.collapsed&(1<<g)));
        if(previewScope||cfg.preview||reduce)open.jump(open.goal);
        else tick(open,{675,.99},.001);
        extent+=29+open.unit()*fileCounts[g]*28;
    }
    if(!previewScope){
        pluginTreeBounds=tree;
        pluginTreeScroll.bounds(std::max(0.f,extent-tree.h),tree.h,reduce);
        moving|=pluginTreeScroll.advanceTo(clock);
    }
    float yy=tree.y+4-pluginTreeScroll.get();
    const View labels[]={L"Sources",L"Assets",L"Documentation",L"Configuration"};
    for(int g=0;g<4;++g){
        if(!fileCounts[g])continue;
        const bool folded=storeView.collapsed&(1<<g);
        Rect groupRect{tree.x+5,yy,tree.w-10,29};
        if(groupRect.intersect(tree).h>0){
            auto& group=node(act(ex::Tree,g),groupRect,labels[g],!folded);
            canvas.box(groupRect,5,theme.ink.alpha(.05f*group.hover.unit()));
            canvas.rotatingIcon(ic::chevron_right,{tree.x+6,yy,17,29},14,theme.sub,90*storeMotionState.groups[g].unit());
            canvas.icon(folded?ic::folder:ic::folder_open,{tree.x+23,yy,19,29},16,theme.sub,true);
            canvas.text(labels[g],{tree.x+48,yy,tree.w-54,29},13,theme.ink,590);
        }
        yy+=29;
        float open=storeMotionState.groups[g].unit();
        if(open<=0)continue;
        const Rect groupClipArea{tree.x,yy,tree.w,open*fileCounts[g]*28};
        auto clipBefore=hitClip;
        hitClip=hitClip.intersect(groupClipArea);
        canvas.clip(groupClipArea);
        float fileY=yy-8*(1-open);
        for(int i=0;i<int(entries.size());++i)if(entries[i].group==g){
            Rect r{tree.x+5,fileY,tree.w-10,28};fileY+=28;
            if(r.intersect(hitClip).h<=0)continue;
            auto name=wide(entries[i].name);
            auto& n=node(act(ex::File,i),r,name,i==currentFile);
            canvas.box(r,5,theme.accent.alpha(.15f*n.color.unit()+.055f*n.hover.unit()+.12f*n.press.unit()));
            if(!reduce)r=r.move(3*n.select.unit()+2*n.press.unit(),0);
            if(g==0)canvas.text(L"‹›",{tree.x+31,r.y,21,28},17,blue,700,Mid,MonoFace);
            else canvas.icon(g==1?ic::grid_view:g==3?ic::tune:ic::lyrics,{tree.x+31,r.y,21,28},15,
                             g==3?Color::rgb(dark?0xfac47f:0xaf6b16):blue,true);
            canvas.text(name,{tree.x+56,r.y,tree.w-66,28},12.6f,i==currentFile?theme.accent:theme.ink,i==currentFile?650:480);
        }
        canvas.unclip();
        hitClip=clipBefore;
        yy=groupClipArea.b();
    }
    auto thumb=scrollThumb(pluginTreeScroll,tree.h,tree.h);
    if(thumb.max>1)canvas.box({tree.r()-4,tree.y+thumb.offset,3,thumb.size},1.5f,theme.sub.alpha(.5f));
    canvas.unclip();hitClip=projectClip;
}
