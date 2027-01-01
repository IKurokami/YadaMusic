// SPDX-License-Identifier: GPL-3.0-only
#include "ui/app.h"
#include "models/ordering.h"
#include "models/folder_sources.h"
#include "models/home_picks.h"
#include "models/room_picker.h"

namespace pm {
struct App::Ordering {
    static constexpr int directory=-2,sequence=-3,suggestions=-4;
    Ids input,result,dial;
    int column;
    bool reverse{},preview{},ready{},failed{},stale{},timed=true,roomSongs{};
    Page section=Page::Library;
    Tab tab=Tab::Songs;
    Str term,firstArtist,folderPaths;
    Id include{};
    double seconds{};
    size_t songs{},likes{};
    unsigned long long plays{};
    std::unique_ptr<OrderRows> rows;
    std::unique_ptr<GroupRows> grid;
    std::unique_ptr<HomePicks> picks;
    GroupRows::Kind kind{};
    std::vector<Group> groups;
    std::vector<size_t> byName;
    size_t collected{},first{};
    uint64_t checkedAt{};
    Id previous{};
    unsigned seed{};
    Shuffled apply;
    Ordering(Ids ids,int by,bool descending):input(std::move(ids)),column(by),reverse(descending){
        if(by>=OrderRows::shuffle)rows=std::make_unique<OrderRows>(by,descending,input.size());
    }
    Ordering(Ids ids,GroupRows::Kind by,bool peek):input(std::move(ids)),column(directory),preview(peek),
        grid(std::make_unique<GroupRows>(by,input.size())),kind(by){}
    bool affected(int field)const{
        if(field<0||column==field)return true;
        if(field==3)return section==Page::Collection||section==Page::Liked||section==Page::History;
        if(field==likesChanged&&section==Page::Liked)return true;
        return (field==likesChanged||field==OrderRows::plays)&&
            (section==Page::Home||section==Page::Stats||(column==directory&&kind==GroupRows::Kind::Tuner));
    }
    bool member(const Track& t)const{
        if(t.id==include)return true;
        switch(tab){
        case Tab::Albums:return t.album==term;
        case Tab::Artists:return t.hasArtist(term);
        case Tab::Genres:return t.genre==term;
        case Tab::Folders:{
            if(t.online())return term==L"Streams";
            if(!folderPaths.empty())return t.path.size()>folderPaths.size()&&
                !_wcsnicmp(t.path.c_str(),folderPaths.c_str(),folderPaths.size());
            Str storage;
            return parentFolder(t.path,storage)==term;
        }
        default:return true;
        }
    }
    void add(const Track& t){
        if(grid){grid->add(t);return;}
        if(picks){picks->add(t);return;}
        switch(section){
        case Page::Stats:
            ++songs;likes+=t.liked;plays+=t.plays;
            if(!t.plays)return;
            break;
        case Page::Liked:if(!t.liked)return;break;
        case Page::History:if(!t.last)return;break;
        case Page::Search:
            if(roomSongs?!roomMatch(t,term):!term.empty()&&!t.folded.contains(term))return;
            break;
        case Page::Collection:
            if(!member(t))return;
            if(firstArtist.empty()&&!t.artist.empty())firstArtist=t.artist;
            break;
        default:break;
        }
        if(rows)rows->add(t);
        else result.push_back(t.id);
        if(t.duration>0)seconds+=t.duration;else timed=false;
    }
    void compute(){
        if(grid){
            auto data=grid->finish(preview);
            result=std::move(data.items);
            groups=std::move(data.groups);
            if(kind==GroupRows::Kind::Folders)includeFolderSources(groups,folderPaths);
            byName=std::move(data.byName);
        }else if(column==OrderRows::shuffle){
            std::mt19937 random(seed);
            result=input;
            rows->randomize(result,first,previous,random);
        }else if(picks)picks->collect(dial,result);
        else if(rows)result=rows->sorted();
        rows.reset();grid.reset();picks.reset();
    }
};

void App::invalidateOrder(int column){
    if(smart)smartInvalidate();
    if(column<0){
        groupMembers.reset();localSuggestions.reset();island.dirty=true;
    }
    // A decoder can supply the final duration after a page has finished
    // collecting. Refresh the visible total or sort even without a pending job.
    if(column==3&&(dest.page==Page::Collection||dest.page==Page::Daily||
       dest.page==Page::Liked||dest.page==Page::History||
       (sort==3&&(dest.page==Page::Search||(dest.page==Page::Library&&dest.tab==Tab::Songs)))))
        libraryDirty=true;
    if(sorted&&(column==3||sorted->affected(column)))sorted.reset();
    if(pendingSort&&pendingSort->affected(column)){
        pendingSort.reset();libraryDirty=true;
    }
    for(auto& card:sidebar.cards)if(card.ordering&&card.ordering->affected(column)){
        card.ordering.reset();card.slot=-1;
    }
    // Preview pages are snapshots, but a request spanning an edit should
    // collect the updated metadata consistently before exposing any rows.
    for(auto* p=&peek;p;p=p->parent.get())
        for(auto& page:p->stack)if(page.ordering&&(column==3||page.ordering->affected(column)))
            page.ordering->stale=true;
}

const Ids& App::suggestionMatches(View key){
    if(!localSuggestions||localSuggestions->term!=key||localSuggestions->input.size()!=all.size()||
       localSuggestions->roomSongs!=roomSearch()){
        localSuggestions=std::make_shared<Ordering>(all,Ordering::suggestions,false);
        localSuggestions->section=Page::Search;
        localSuggestions->roomSongs=roomSearch();
        localSuggestions->term=key;
        collectOrder(localSuggestions);
    }
    return localSuggestions->result;
}

void App::selectLibrary(Page section,const Ids& source,PreviewPage* preview,Tab tab,View term,Id include){
    // Filter, build the sort keys, count plays and sum durations in the
    // same bounded pass. Only a matching, completed view can be reused.
    int column=section==Page::History?OrderRows::history:section==Page::Stats?OrderRows::plays:
        section==Page::Home||section==Page::Collection?Ordering::sequence:sort;
    bool reverse=(section==Page::Library||section==Page::Liked||section==Page::Search)&&descending;
    bool roomSongs=section==Page::Search&&roomSearch();
    auto same=[&](const std::shared_ptr<Ordering>& job){
        return job&&job->section==section&&job->tab==tab&&job->term==term&&
               job->roomSongs==roomSongs&&job->include==include&&job->input==source;
    };
    auto exact=[&](const std::shared_ptr<Ordering>& job){
        return job&&job->column==column&&job->reverse==reverse&&same(job);
    };
    auto& task=preview?preview->ordering:previewScope?sidebar.cards[(previewScope-1)%2].ordering:pendingSort;
    std::shared_ptr<Ordering> job;
    if(exact(sorted)){
        task.reset();job=sorted;
    }else if(exact(task))job=task;
    else{
        job=std::make_shared<Ordering>(source,column,reverse);
        job->checkedAt=trackRevision;
        job->section=section;job->tab=tab;job->term=term;job->include=include;
        if(section==Page::Collection&&tab==Tab::Folders){
            const auto prefix=folderPrefix(term);
            for(auto& root:folderSources(settings[L"setupFolders"]))
                if(folderPrefix(root.title)==prefix){job->folderPaths=prefix;break;}
        }
        job->roomSongs=roomSongs;
        if(section==Page::Home)job->picks=std::make_unique<HomePicks>();
        if(source.size()<backgroundOrder||cfg.preview){
            task.reset();
            for(auto id:source)if(auto t=song(id))job->add(*t);
            job->compute();job->ready=true;
        }else{
            task=job;
            collectOrder(job);
        }
    }
    if(preview){
        // previewIndex consumes the same snapshot for cached and deferred
        // results. A held command never sees provisional rows.
        task=job;
        preview->busy=!job->ready;
        return;
    }
    if(!job->ready){
        if(same(sorted)&&!sorted->failed)job=sorted;
        else if(section==Page::Library){items=source;return;}
        else{grouping=true;return;}
    }
    if(section==Page::Home){
        items=source;quick=job->result;speedDial=job->dial;
    }else{
        items=job->failed&&section==Page::Library?source:job->result;
        if(!job->failed)itemsRevision=job->checkedAt;
        if(section==Page::Stats){statPlays=job->plays;statSongs=job->songs;statLikes=job->likes;}
        collectionSeconds=job->timed?job->seconds:0;
    }
}
void App::retireGroups(std::vector<Group>& rows){
    // Each group can own separate title and track allocations. Closing a
    // large artist grid should cost the same as closing a small preview.
    if(rows.size()>=backgroundOrder)sortWorker.enqueue([release=std::move(rows)]{});
}
void App::groupLibrary(Tab tab,bool duplicates,PreviewPage* preview){
    using Kind=GroupRows::Kind;
    bool tuner=!preview&&dest.page==Page::Tuner;
    auto kind=tuner?Kind::Tuner:duplicates?Kind::Duplicates:tab==Tab::Artists?Kind::Artists:
        tab==Tab::Albums?Kind::Albums:tab==Tab::Folders?Kind::Folders:Kind::Genres;
    auto& sourceIds=tuner&&!dest.members.empty()?dest.members:all;
    auto& task=preview?preview->ordering:previewScope?sidebar.cards[(previewScope-1)%2].ordering:pendingSort;
    if(!task||task->column!=Ordering::directory||task->kind!=kind||task->input!=sourceIds){
        task=std::make_shared<Ordering>(sourceIds,kind,preview!=nullptr);
        if(kind==Kind::Folders)task->folderPaths=settings[L"setupFolders"];
        if(sourceIds.size()<backgroundOrder||cfg.preview){
            for(auto id:sourceIds)if(auto track=song(id))task->add(*track);
            task->compute();task->ready=true;
        }else collectOrder(task);
    }
    if(preview){
        preview->busy=true;
        finishPreviewOrder(*preview);
        return;
    }
    grouping=!task->ready;
    if(grouping)return;
    groups=std::move(task->groups);
    artistsByName=std::move(task->byName);
    items=tuner||duplicates?std::move(task->result):std::move(task->input);
    task.reset();
    if(tuner)std::erase_if(tunerArtists,[&](const auto& name){
        return !findArtist(groups,artistsByName,name);
    });
}
void App::finishPreviewOrder(PreviewPage& page){
    if(!page.ordering)return;
    if(page.ordering->stale){
        auto old=std::move(page.ordering);
        if(old->column==Ordering::directory){
            groupLibrary(page.tab,old->kind==GroupRows::Kind::Duplicates,&page);
            return;
        }
        const bool selection=old->section==Page::Collection&&old->tab==Tab::Songs;
        selectLibrary(old->section,selection?old->input:all,&page,old->tab,old->term,old->include);
    }
    if(!page.ordering->ready)return;
    auto job=std::move(page.ordering);
    page.busy=false;
    if(job->column==Ordering::directory){
        page.groups=std::move(job->groups);previewIndex(page);return;
    }
    page.ids=job==sorted?job->result:std::move(job->result);
    if(job->section==Page::Collection&&job->tab==Tab::Songs&&!job->failed)
        page.missing+=job->input.size()-page.ids.size();
    double duration=job->timed?job->seconds:0;
    if(job->include&&std::ranges::find(page.ids,job->include)==page.ids.end()){
        if(auto t=song(job->include)){
            page.ids.push_back(t->id);
            duration=job->timed&&t->duration>0?duration+t->duration:0;
        }else ++page.missing;
    }
    if(page.ids.size()<backgroundOrder){previewIndex(page);return;}
    // The bounded pass already validated all IDs and counted durations.
    // Avoid another two full hash-table walks on the frame that displays it.
    page.tracks=page.ids.size();page.duration=duration;
    page.checkedAt=job->checkedAt;
    page.currentRow=-1;page.lastCursor=SIZE_MAX;
    if(page.kind==PreviewKind::Album&&page.subtitle.empty())page.subtitle=job->firstArtist;
}
const Ids& App::shuffleInput()const{return shuffling->input;}
void App::shuffleAsync(Ids ids,size_t first,Id before,Shuffled apply){
    shuffling=std::make_shared<Ordering>(std::move(ids),OrderRows::shuffle,false);
    shuffling->first=first;
    shuffling->previous=before;
    shuffling->seed=rng();
    shuffling->apply=std::move(apply);
    if(pruningMusic)pruneMusic();
    if(before)if(auto t=song(before))shuffling->rows->add(*t);
    showToast(L"Shuffling…",1.4);
    collectOrder(shuffling);
}

void App::collectOrder(std::shared_ptr<Ordering> job){
    collectInSlices([this,weak=std::weak_ptr(job)]{
        auto job=weak.lock();
        if(!job||job->stale)return false;
        auto end=std::min(job->collected+128,job->input.size());
        try{
            while(job->collected<end){
                auto t=song(job->input[job->collected++]);
                if(t)job->add(*t);
                else if(job==shuffling){
                    resetShuffle();showToast(L"Queue changed. Try shuffling again.");break;
                }
                if(job==localSuggestions&&job->result.size()==5){
                    job->collected=job->input.size();break;
                }
            }
            if(job->column==OrderRows::shuffle&&job!=shuffling)return false;
            if(job->collected<job->input.size())return true;
            // Unsorted lists, suggestions and the bounded Home ranking
            // have no expensive final step and need no thread handoff.
            if(job->column==Ordering::sequence||job==localSuggestions){
                job->compute();publishOrder(job,true);
            }else submitOrder(job);
        }catch(...){publishOrder(job,false);}
        return false;
    },job==shuffling?DuringClose::Finish:DuringClose::Discard);
}
// Pulse and the deck browser need the first match in library order. Bound
// the no-match case too, and never keep a Track* across UI messages.
void App::matchRecording(bool (*matches)(const Track&,const Track&),std::function<void(Id)> done){
    auto step=[this,matches,done=std::move(done),input=all,at=size_t{},id=current,
               revision=++matchRevision,session=together.session,page=dest.page]()mutable{
        if(revision!=matchRevision||current!=id||session!=together.session||page!=dest.page)return false;
        auto source=active();
        if(!source)return false;
        auto end=std::min(at+128,input.size());
        while(at<end){
            auto candidate=song(input[at++]);
            if(candidate&&matches(*candidate,*source)){done(candidate->id);return false;}
        }
        if(at<input.size())return true;
        done(0);return false;
    };
    if(all.size()<backgroundOrder||cfg.preview){while(step()){}}
    else collectInSlices(std::move(step));
}
void App::collectInSlices(Slice step,DuringClose onClose){
    collecting.push_back({std::move(step),onClose});
    // Defer the first slice too. Completing an inexpensive pass inside
    // rebuild() would publish a second frame and replace its pending job
    // while the page (possibly a temporary rail preview) is being built.
    // A synchronous window message may arrive inside an infinite wait.
    // Wake the pump once. Further slices share its existing frame clock.
    if(!nextOrderSlice){
        nextOrderSlice=now();
        PostMessageW(hwnd,WM_NULL,0,0);
    }
}
void App::continueOrdering(){
    if(closing)return;
    // Share one budget across lists, previews, shuffle and room work.
    // Returning true yields to the next request in round-robin order.
    auto start=now();
    auto deadline=start+.00075;
    while(!collecting.empty()){
        {
            auto step=std::move(collecting.front());
            collecting.pop_front();
            try{
                if((!finishingQueue||step.onClose==DuringClose::Finish)&&step.run())
                    collecting.push_back(std::move(step));
            }catch(const std::exception& e){
                // Keep the remaining tasks scheduled after a failed job.
                messageError(wide(e.what()));
            }
        }
        if(now()>=deadline)break;
    }
    // Let the next frame or input run first. WM_TIMER's minimum delay
    // previously cost a full timer tick even with an idle message queue.
    auto finished=now();
    nextOrderSlice=collecting.empty()?0.:finished+(finishingQueue?0.:.002);
    if(!cfg.report.empty())metrics.batches.push_back((finished-start)*1000);
}
void App::submitOrder(const std::shared_ptr<Ordering>& job){
    auto& worker=job==shuffling?shuffleWorker:sortWorker;
    // Each view owns its own request. Dropping a stale request never
    // displaces a live preview's task from the same worker queue.
    worker.enqueueInteractive([this,weak=std::weak_ptr(job)]{
        auto work=weak.lock();
        if(!work||closing)return;
        bool success=true;
        try{work->compute();}catch(...){success=false;}
        post([this,weak,success]{
            if(auto result=weak.lock())publishOrder(result,success);
        },work->column==OrderRows::shuffle?DuringClose::Finish:DuringClose::Discard);
    });
}
void App::publishOrder(const std::shared_ptr<Ordering>& job,bool success){
    job->failed=!success;job->ready=true;
    if(!success)messageError(job->column==OrderRows::shuffle?L"Couldn't shuffle songs":L"Couldn't order songs");
    if(job==shuffling){
        resetShuffle();
        if(success)job->apply(std::move(job->result),std::move(job->input));
        else pruneMusic();
    }else if(job==localSuggestions){
        island.dirty=true;
    }else if(job==pendingSort){
        if(job->column!=Ordering::directory)sorted=std::move(pendingSort);
        libraryDirty=true;
    }else for(auto& card:sidebar.cards)if(card.ordering==job)card.slot=-1;
    request();
}
void App::toggleShuffle(){
    if(shuffling){resetShuffle();pruneMusic();showToast(L"Shuffle cancelled",1.4);return;}
    auto publish=[this]{
        roomActivity(roomActor()+(playback.shuffled?L" turned on shuffle":L" restored the order"));
        saveQueue(true,OrderChange::Reorder);showToast(playback.shuffled?L"Shuffle on":L"Shuffle off",1.4);
    };
    auto first=playback.sourceStart();
    if(!playback.shuffled&&first<playback.queue.size()&&playback.queue.size()-first>=backgroundOrder){
        shuffleAsync(playback.queue,first,0,[this,first,publish](Ids order,Ids original){
            if(together.guest()||playback.shuffled||first!=playback.sourceStart()||playback.queue!=original)return;
            ++playback.orderVersion;
            playback.original=std::move(original);playback.queue=std::move(order);
            playback.shuffled=true;
            publish();
        });
        return;
    }
    playback.toggle(rng);
    publish();
}
}

