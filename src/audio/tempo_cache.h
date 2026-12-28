#pragma once
#include "audio/auto_analysis.h"
#include <winsqlite/winsqlite3.h>
#include <cstring>

namespace pm::automix {
// Only the profile worker opens SQLite or stats a file. The decoder polls
// done and can continue playing at the original speed during a lookup.
struct TempoLookup {
    std::atomic<bool> done{};
    Map map;
    struct Key {
        Id id{};
        int64_t modified{},stamp{},bytes{};
        bool online{};
    } key;

    // Fixed size, versioned independently of the library schema. No PCM,
    // resolved URL, user tempo or mode-specific target belongs here.
    struct Record {
        double bpm{},phase{},duration{};
        std::array<double,6> drops{};
        std::array<float,144> peaks{};
    };
    struct Db {
        sqlite3* db{};
        sqlite3_stmt* stmt{};
        ~Db(){sqlite3_finalize(stmt);sqlite3_close(db);}
        bool prepare(const fs::path& file,Key k,bool write){
            if(sqlite3_open16(file.c_str(),&db)!=SQLITE_OK)return false;
            if(write&&sqlite3_exec(db,"CREATE TABLE IF NOT EXISTS tempo("
                "id INTEGER,online INTEGER,modified INTEGER,stamp INTEGER,bytes INTEGER,"
                "version INTEGER,data BLOB,UNIQUE(id,online))",nullptr,nullptr,nullptr)!=SQLITE_OK)return false;
            auto sql=write?"INSERT OR REPLACE INTO tempo VALUES(?,?,?,?,?,1,?)":
                "SELECT data FROM tempo WHERE id=? AND online=? AND modified=? AND stamp=? AND bytes=? AND version=1";
            if(sqlite3_prepare_v2(db,sql,-1,&stmt,nullptr)!=SQLITE_OK)return false;
            sqlite3_bind_int64(stmt,1,k.id);
            sqlite3_bind_int(stmt,2,k.online);
            sqlite3_bind_int64(stmt,3,k.modified);
            sqlite3_bind_int64(stmt,4,k.stamp);
            sqlite3_bind_int64(stmt,5,k.bytes);
            return true;
        }
    };
    void read(const fs::path& file,const Str& path){
        if(!key.online){
            WIN32_FILE_ATTRIBUTE_DATA data{};
            if(!GetFileAttributesExW(path.c_str(),GetFileExInfoStandard,&data)){key.id=0;return;}
            auto ft=data.ftLastWriteTime;
            key.stamp=(uint64_t(ft.dwHighDateTime)<<32)|ft.dwLowDateTime;
            key.bytes=(uint64_t(data.nFileSizeHigh)<<32)|data.nFileSizeLow;
        }
        Db db;
        if(!db.prepare(file,key,false)||sqlite3_step(db.stmt)!=SQLITE_ROW||
           sqlite3_column_bytes(db.stmt,0)!=sizeof(Record))return;
        Record r;
        auto data=sqlite3_column_blob(db.stmt,0);
        if(!data)return;
        std::memcpy(&r,data,sizeof r);
        if(!(r.bpm>=60&&r.bpm<=200&&r.phase>=0&&r.phase<=2))return;
        if(!key.online){
            if(!(r.duration>=7&&r.duration<=1200))return;
            for(float p:r.peaks)if(!(p>=0&&p<=1))return;
            double last=0;
            for(auto t:r.drops)if(t!=0){
                if(!(t>last&&t<=r.duration))return;
                last=t;
            }
            map.view.duration=r.duration;map.view.peaks=r.peaks;
            for(auto t:r.drops)if(t)map.drops.push_back(t);
        }
        map.view.streaming=key.online;
        map.view.bpm=r.bpm;map.phase=r.phase;
        map.view.drop=map.next(0);
    }
    static std::shared_ptr<TempoLookup> start(const TempoStorage& storage,const Source& source,bool online){
        if(!storage.submit||!source.id||(online&&!source.path.starts_with(L"ytm:")))return {};
        auto lookup=std::make_shared<TempoLookup>();
        lookup->key={source.id,source.modified,0,0,online};
        storage.submit([lookup,file=storage.file,path=online?Str{}:source.path]{
            try{lookup->read(file,path);}catch(...){lookup->map={};}
            lookup->done=true;
        });
        return lookup;
    }
    void save(const TempoStorage& storage,const Map& m)const{
        if(!key.id||!m.view.bpm)return;
        Record r;
        r.bpm=m.view.bpm;r.phase=m.phase;
        // Preserve the alternating kick/clap accents even after a seek.
        if(key.online)r.phase=std::fmod(m.phase,2*m.period());
        else{
            r.duration=m.view.duration;r.peaks=m.view.peaks;
            std::copy_n(m.drops.begin(),std::min(m.drops.size(),r.drops.size()),r.drops.begin());
        }
        storage.submit([k=key,file=storage.file,r]{
            Db db;
            if(!db.prepare(file,k,true))return;
            sqlite3_bind_blob(db.stmt,6,&r,sizeof r,SQLITE_STATIC);
            if(sqlite3_step(db.stmt)==SQLITE_DONE)
                sqlite3_exec(db.db,"DELETE FROM tempo WHERE rowid <= "
                    "(SELECT rowid FROM tempo ORDER BY rowid DESC LIMIT 1 OFFSET 4096)",nullptr,nullptr,nullptr);
        });
    }
};
}
