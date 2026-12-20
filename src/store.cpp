#include "library.h"
#include "vault.h"
#include "innertube/youtube.h"
#include <winsqlite/winsqlite3.h>
#include <sstream>
namespace pm {
namespace {
void sqlCheck(sqlite3* db,int code){
    if(code!=SQLITE_OK)throw std::runtime_error(db?sqlite3_errmsg(db):"Library unavailable");
}
struct Query {
    sqlite3* db;
    sqlite3_stmt* st=nullptr;
    Query(sqlite3* db,const char* sql):db(db){sqlCheck(db,sqlite3_prepare_v2(db,sql,-1,&st,nullptr));}
    ~Query(){sqlite3_finalize(st);}
    void bind(int i,View s){sqlCheck(db,sqlite3_bind_text16(st,i,s.data()?s.data():L"",int(s.size()*2),SQLITE_TRANSIENT));}
    void bind(int i,int64_t n){sqlCheck(db,sqlite3_bind_int64(st,i,n));}
    void real(int i,double n){sqlCheck(db,sqlite3_bind_double(st,i,n));}
    int64_t num(int i){return sqlite3_column_int64(st,i);}
    Str text(int i){
        auto s=static_cast<const wchar_t*>(sqlite3_column_text16(st,i));return s?Str(s):Str{};
    }
    bool step(){
        int rc=sqlite3_step(st);if(rc==SQLITE_ROW)return true;
        if(rc!=SQLITE_DONE)sqlCheck(db,rc);
        return false;
    }
    void run(){step();sqlCheck(db,sqlite3_reset(st));}
};
struct BatchWrite {
    sqlite3* db;
    explicit BatchWrite(sqlite3* p):db(p){sqlCheck(db,sqlite3_exec(p,"BEGIN IMMEDIATE",nullptr,nullptr,nullptr));}
    void commit(){sqlCheck(db,sqlite3_exec(db,"COMMIT",nullptr,nullptr,nullptr));db=nullptr;}
    ~BatchWrite(){if(db)sqlite3_exec(db,"ROLLBACK",nullptr,nullptr,nullptr);}
};
}
Store::~Store(){if(sql)sqlite3_close(sql);}
void Store::exec(const char* s){sqlCheck(sql,sqlite3_exec(sql,s,nullptr,nullptr,nullptr));}
void Store::open(const fs::path& dir){
    fs::create_directories(dir);
    int status=sqlite3_open16((dir/L"library.db").c_str(),&sql);sqlCheck(sql,status);
    sqlite3_busy_timeout(sql,2000);
    exec(R"(PRAGMA journal_mode=WAL; PRAGMA synchronous=NORMAL; PRAGMA cache_size=-2048;
        CREATE TABLE IF NOT EXISTS songs(
            id INTEGER PRIMARY KEY,path TEXT,title TEXT,artist TEXT,album TEXT,genre TEXT,
            format TEXT,duration REAL,hz INTEGER,bits INTEGER,mtime INTEGER,last INTEGER,plays INTEGER,
            liked INTEGER,sample INTEGER,gain REAL,offset INTEGER);
        CREATE TABLE IF NOT EXISTS prefs(k TEXT PRIMARY KEY,v TEXT);
        CREATE TABLE IF NOT EXISTS music_meta(
            id INTEGER PRIMARY KEY,image TEXT,artist TEXT,album TEXT);
        CREATE TABLE IF NOT EXISTS music_artists(
            id INTEGER,slot INTEGER,name TEXT,channel TEXT,PRIMARY KEY(id,slot));
        CREATE TABLE IF NOT EXISTS lists(name TEXT PRIMARY KEY);
        CREATE TABLE IF NOT EXISTS entries(name TEXT,slot INTEGER,id INTEGER,PRIMARY KEY(name,slot));
        CREATE INDEX IF NOT EXISTS by_song ON entries(id);
        CREATE INDEX IF NOT EXISTS by_last ON songs(last);
        CREATE INDEX IF NOT EXISTS legacy_samples ON songs(sample) WHERE sample>=0;)");
    // Upgrade old libraries without affecting any imported files.
    BatchWrite tx(sql);
    exec(R"(DELETE FROM entries WHERE id IN (SELECT id FROM songs WHERE sample>=0);
        DELETE FROM prefs WHERE k IN ('samples','sessions-installed')
            OR k IN (SELECT 'marks'||id FROM songs WHERE sample>=0);
        DELETE FROM songs WHERE sample>=0;)");
    tx.commit();
}
Library Store::read(){
    Library result;
    // Avoid relocating every Track as the library grows during startup.
    Query count(sql,"SELECT count(*) FROM songs");
    if(count.step())result.tracks.reserve(size_t(count.num(0)));
    std::unordered_map<Id,ArtistCredits> credits;
    Query namesBySong(sql,"SELECT id,name,channel FROM music_artists ORDER BY id,slot");
    while(namesBySong.step()){
        auto name=namesBySong.text(1),channel=namesBySong.text(2);
        if(name.empty())continue;
        if(!yt::Entry{yt::Kind::Channel,channel}.valid())channel.clear();
        auto& group=credits[namesBySong.num(0)];
        if(group.size()<48)group.push_back({std::move(name),std::move(channel)});
    }
    Query p(sql,"SELECT k,v FROM prefs");while(p.step())result.settings[p.text(0)]=p.text(1);
    Query s(sql,"SELECT songs.*,m.image,m.artist,m.album FROM songs LEFT JOIN music_meta m ON m.id=songs.id ORDER BY title COLLATE NOCASE");
    while(s.step()){
        Track t;t.id=s.num(0);t.path=s.text(1);t.title=s.text(2);t.artist=s.text(3);t.album=s.text(4);
        t.genre=s.text(5);t.format=s.text(6);t.duration=sqlite3_column_double(s.st,7);
        t.hz=unsigned(s.num(8));t.bits=unsigned(s.num(9));t.modified=s.num(10);
        t.last=s.num(11);t.plays=unsigned(s.num(12));t.liked=s.num(13)!=0;
        t.gain=float(sqlite3_column_double(s.st,15));t.offset=int(s.num(16));
        if(t.path.starts_with(L"dpapi:")){
            try{t.path=vault::recoverLink(t.path);}catch(...){continue;}
            if(!t.online())continue;
        }
        if(t.path.starts_with(L"ytm:")){
            if(!t.music()||!yt::Entry{yt::Kind::Song,t.path.substr(4)}.valid()||stableId(t.path)!=t.id)continue;
            t.image=s.text(17);t.artistId=s.text(18);t.albumId=s.text(19);
            if(auto it=credits.find(t.id);it!=credits.end())t.credits=std::move(it->second);
            if(!yt::artworkUrl(t.image))t.image.clear();
        }
        result.tracks.push_back(std::move(t));
    }
    Query names(sql,"SELECT name FROM lists WHERE name<>''");while(names.step())result.lists[names.text(0)]={};
    Query rows(sql,"SELECT name,id FROM entries ORDER BY name,slot");
    while(rows.step()){
        auto name=rows.text(0);
        if(name.empty())result.queue.push_back(rows.num(1));else result.lists[name].push_back(rows.num(1));
    }
    return result;
}
void Store::put(const std::vector<Track>& tracks){
    if(tracks.empty())return;
    BatchWrite tx(sql);
    writeTracks(tracks);
    tx.commit();
}
void Store::writeTracks(const std::vector<Track>& tracks){
    if(tracks.empty())return;
    Query q(sql,"INSERT OR REPLACE INTO songs VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)");
    Query meta(sql,"INSERT OR REPLACE INTO music_meta VALUES(?,?,?,?)");
    Query clearArtists(sql,"DELETE FROM music_artists WHERE id=?");
    Query artist(sql,"INSERT INTO music_artists(id,slot,name,channel) VALUES(?,?,?,?)");
    for(auto& t:tracks){
        if(t.path.starts_with(L"ytm:")&&!t.music())continue;
        if(t.music()){
            if(!yt::Entry{yt::Kind::Song,t.path.substr(4)}.valid()||stableId(t.path)!=t.id)continue;
            meta.bind(1,t.id);meta.bind(2,yt::artworkUrl(t.image)?View(t.image):View{});
            meta.bind(3,t.artistId);meta.bind(4,t.albumId);meta.run();
            clearArtists.bind(1,t.id);clearArtists.run();
            int slot=0;
            for(auto& credit:t.credits){
                if(slot>=48)break;
                artist.bind(1,t.id);artist.bind(2,slot++);
                artist.bind(3,credit.name);artist.bind(4,credit.channel);artist.run();
            }
        }
        q.bind(1,t.id);if(t.online()&&!t.music())q.bind(2,vault::protectLink(t.path));else q.bind(2,t.path);q.bind(3,t.title);q.bind(4,t.artist);q.bind(5,t.album);
        q.bind(6,t.genre);q.bind(7,t.format);q.real(8,t.duration);q.bind(9,t.hz);q.bind(10,t.bits);
        q.bind(11,t.modified);q.bind(12,t.last);q.bind(13,t.plays);q.bind(14,t.liked);q.bind(15,-1);
        q.real(16,t.gain);q.bind(17,t.offset);q.run();
    }
}
void Store::remove(Id id){
    BatchWrite tx(sql);
    for(auto statement:{"DELETE FROM songs WHERE id=?","DELETE FROM entries WHERE id=?","DELETE FROM music_meta WHERE id=?",
                        "DELETE FROM music_artists WHERE id=?"}){
        Query q(sql,statement);q.bind(1,id);q.run();
    }tx.commit();
}
void Store::save(const Settings& values){
    BatchWrite tx(sql);Query q(sql,"INSERT OR REPLACE INTO prefs VALUES(?,?)");
    for(auto& [k,v]:values){q.bind(1,k);q.bind(2,v);q.run();}tx.commit();
}
void Store::playlist(const Str& name,const Ids& ids,bool erase,const std::vector<Track>& metadata){
    BatchWrite tx(sql);
    // Publishing the queue and its stable track IDs is a single operation.
    writeTracks(metadata);
    Query clear(sql,"DELETE FROM entries WHERE name=?");clear.bind(1,name);clear.run();
    Query row(sql,erase?"DELETE FROM lists WHERE name=?":"INSERT OR IGNORE INTO lists VALUES(?)");
    row.bind(1,name);row.run();
    if(!erase){
        Query q(sql,"INSERT INTO entries VALUES(?,?,?)");int i=0;
        for(auto id:ids){q.bind(1,name);q.bind(2,i++);q.bind(3,id);q.run();}
    }
    // Queue-only metadata is temporary. Explicit likes, marks, plays and playlists
    // survive queue replacement. Browsing alone never writes into the library.
    exec(R"(DELETE FROM songs WHERE id IN (SELECT id FROM music_meta)
        AND liked=0 AND plays=0 AND NOT EXISTS (SELECT 1 FROM entries WHERE entries.id=songs.id)
        AND NOT EXISTS (SELECT 1 FROM prefs WHERE k='marks'||songs.id AND v<>''))");
    exec("DELETE FROM music_meta WHERE NOT EXISTS (SELECT 1 FROM songs WHERE songs.id=music_meta.id)");
    exec("DELETE FROM music_artists WHERE NOT EXISTS (SELECT 1 FROM songs WHERE songs.id=music_artists.id)");
    tx.commit();
}
void Store::scan(const Paths& inputs,const std::function<void(Batch)>& send,const std::function<bool()>& cancel){
    Batch batch;
    std::unordered_map<Id,int64_t> seen;
    Query q(sql,"SELECT id,mtime FROM songs");while(q.step())seen.emplace(q.num(0),q.num(1));
    auto deadline=now()+.24;
    auto flush=[&]{
        put(batch.tracks);send(std::move(batch));batch={};deadline=now()+.24;
    };
    Query old(sql,"SELECT last,plays,liked,offset FROM songs WHERE id=?");
    auto add=[&](fs::path path)->Id{
        std::error_code ec;
        if(!audioPath(path)||!fs::is_regular_file(path,ec)){++batch.skipped;return 0;}
        path=fs::absolute(path,ec).lexically_normal();if(ec){++batch.skipped;return 0;}
        Id id=stableId(lower(path.native()));auto stamp=fs::last_write_time(path,ec).time_since_epoch().count();
        auto known=seen.find(id);batch.ids.push_back(id);
        if(known==seen.end()||known->second!=stamp){
            auto t=inspect(path);
            if(known!=seen.end()){
                old.bind(1,id);
                if(old.step()){
                    t.last=old.num(0);t.plays=unsigned(old.num(1));t.liked=old.num(2)!=0;t.offset=int(old.num(3));
                }
                sqlite3_reset(old.st);
            }
            seen[id]=stamp;batch.tracks.emplace_back(std::move(t));
        }
        if(batch.tracks.size()>=64||now()>deadline)flush();
        return id;
    };
    for(auto& p:inputs){
        std::error_code ec;
        if(cancel())break;
        if(fs::is_directory(p,ec)){
            for(fs::recursive_directory_iterator it(p,fs::directory_options::skip_permission_denied,ec),end;
                it!=end&&!cancel();it.increment(ec)){
                if(ec){ec.clear();continue;}
                if(it->is_directory(ec)&&(GetFileAttributesW(it->path().c_str())&FILE_ATTRIBUTE_REPARSE_POINT))it.disable_recursion_pending();
                if(audioPath(it->path()))add(it->path());
            }
        }else if(playlistPath(p)){
            Ids order;Str line;std::wistringstream file(readText(p,16*1024*1024));
            while(!cancel()&&std::getline(file,line)){
                line=trim(line);if(line.empty()||line[0]=='#')continue;
                if(suffix(p)==L".pls"){
                    if(!lower(line).starts_with(L"file")||!line.contains(L'='))continue;
                    line.erase(0,line.find(L'=')+1);
                }
                if(line.contains(L"://")||line.starts_with(L"\\\\")||line.starts_with(L"//")){++batch.skipped;continue;}
                if(auto id=add(p.parent_path()/line))order.push_back(id);
            }
            if(!order.empty()&&!cancel()){
                Str name=p.stem().wstring();int n=2;
                for(;;){
                    Query checkName(sql,"SELECT 1 FROM lists WHERE name=?");checkName.bind(1,name);
                    if(!checkName.step())break;
                    name=p.stem().wstring()+L" ("+std::to_wstring(n++)+L")";
                }
                put(batch.tracks);playlist(name,order);batch.lists[name]=std::move(order);
            }
        }else add(p);
    }
    batch.complete=true;flush();
}
}
