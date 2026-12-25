// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "models/catalog.h"
#include "groups.h"
#include "ui/queue_slice.h"

namespace pm {
inline constexpr size_t previewLimit=2500;
inline bool sharePreview(const yt::Result& result){
    // A continuation can grow the browser and the open card independently.
    // Share only a complete page that passes the preview's trimming rules.
    return result.more.empty()&&result.rows.size()<=previewLimit&&
        std::ranges::all_of(result.rows,[](auto& row){return row.valid();})&&
        std::ranges::all_of(result.shelves,[&](auto& shelf){return shelf.count&&shelf.first<result.rows.size();});
}
// Keep the service's shelf ranges aligned when unavailable entries are
// skipped or a long continuation hits the preview's item limit.
inline void trimPreview(yt::Result& result,size_t limit=previewLimit){
    auto& rows=result.rows;
    if(rows.size()>limit||std::ranges::any_of(rows,[](auto& e){return !e.valid();})){
        std::vector<size_t> kept(rows.size()+1);
        size_t out=0;
        for(size_t i=0;i<rows.size();++i){
            if(rows[i].valid()){
                if(out==limit)result.limited=true;
                else{
                    if(out!=i)rows[out]=std::move(rows[i]);
                    ++out;
                }
            }
            kept[i+1]=out;
        }
        for(auto& shelf:result.shelves){
            auto first=std::min(shelf.first,rows.size());
            auto end=first+std::min(shelf.count,rows.size()-first);
            shelf.first=kept[first];shelf.count=kept[end]-kept[first];
        }
        rows.resize(out);
    }
    if(rows.size()==limit&&!result.more.empty()){result.limited=true;result.more.clear();}
    std::erase_if(result.shelves,[&](auto& shelf){
        return !shelf.count||shelf.first>=rows.size();
    });
}

// A fixed set of credits fills its rectangle. Four people get two pairs,
// five get a row of three and a row of two. Other lists keep fixed columns
// so appending a continuation never moves earlier items.
struct PreviewGrid {
    int count,columns;
    bool balance;
    int rows()const{return (count+columns-1)/columns;}
    int first(int row)const{
        if(!balance||!count)return row*columns;
        int lines=rows();
        return row*(count/lines)+std::min(row,count%lines);
    }
    int width(int row)const{return balance?first(row+1)-first(row):columns;}
    int rowOf(int index)const{
        if(!balance||!count)return index/columns;
        int lines=rows(),shortWidth=count/lines,largeRows=count%lines;
        int split=(shortWidth+1)*largeRows;
        return index<split?index/(shortWidth+1):largeRows+(index-split)/shortWidth;
    }
    int vertical(int index,int delta)const{
        if(!count)return -1;
        int from=rowOf(index),to=std::clamp(from+delta,0,rows()-1);
        // Move to the closest portrait centre when adjacent rows differ.
        int column=(2*(index-first(from))+1)*width(to)/(2*width(from));
        return std::min(count-1,first(to)+column);
    }
};

// Section titles take up vertical space without becoming playable or
// changing song indices, queue occurrences, or keyboard destinations.
struct PreviewSections {
    static constexpr float height=43;
    struct Row {int shelf=-1;float extra{};};
    std::vector<Row> rows;
    QueueSections queue;
    void build(const yt::Result& result,View title){
        rows.clear();
        if(result.shelves.empty())return;
        rows.resize(result.rows.size());
        for(size_t i=0;i<result.shelves.size();++i){
            auto& s=result.shelves[i];
            if(s.first>=rows.size()||!s.count||s.title.empty()||s.title==title)continue;
            if(rows[s.first].shelf<0)rows[s.first].shelf=int(i);
        }
        float offset=0;
        for(auto& row:rows){
            if(row.shelf>=0)offset+=height;
            row.extra=offset;
        }
    }
    int shelf(int row)const{return size_t(row)<rows.size()?rows[row].shelf:-1;}
    groups::Ends outline(int row,int count,float outer,float seam)const{
        auto result=groups::ends(row,count,outer,seam);
        if(shelf(row)>=0||row==queue.split)result.leading=outer;
        if(shelf(row+1)>=0||row+1==queue.split)result.trailing=outer;
        return result;
    }
    float top(int row,float stride)const{
        return queue.top(row,stride)+(rows.empty()?0:rows[std::min(size_t(row),rows.size()-1)].extra);
    }
    int rowAt(float y,float stride)const{
        if(rows.empty())return std::max(0,int(queue.contentY(y,stride)/stride));
        int lo=0,hi=int(rows.size());
        while(lo<hi){
            int mid=(lo+hi)/2;
            if(top(mid,stride)+stride<=y)lo=mid+1;
            else hi=mid;
        }
        return lo;
    }
};
}
