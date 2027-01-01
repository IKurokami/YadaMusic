#include "library.h"
#include "vault.h"
#include "innertube/youtube.h"
#include <winsqlite/winsqlite3.h>
#include <array>
#include <sstream>
#include <numeric>
#include <icu.h>
#pragma comment(lib,"icu.lib")
namespace pm {
namespace {
void sqlCheck(sqlite3* db,int code){
    if(code!=SQLITE_OK)throw std::runtime_error(db?sqlite3_errmsg(db):"Library unavailable");
}
// A read-only SQLite snapshot includes committed WAL pages, even when a
// previous installation is still running. Never move a user's original
// library, share browser profiles, or replace a library created in parallel.
void importLibrary(const fs::path& from,const fs::path& to){
    auto source=from/L"library.db",dest=to/L"library.db";
    if(fs::exists(dest)||!fs::is_regular_file(source))return;
    auto temp=to/std::format(L"import-{}-{}-{}.db",GetCurrentProcessId(),GetCurrentThreadId(),GetTickCount64());
    struct Connection {
        sqlite3* db=nullptr;
        ~Connection(){if(db)sqlite3_close(db);}
    };
    try{
        {
            Connection src,dst;
            int rc=sqlite3_open_v2(utf8(source.wstring()).c_str(),&src.db,SQLITE_OPEN_READONLY,nullptr);
            sqlCheck(src.db,rc);
            sqlite3_busy_timeout(src.db,2000);
            rc=sqlite3_open16(temp.c_str(),&dst.db);
            sqlCheck(dst.db,rc);
            auto copy=sqlite3_backup_init(dst.db,"main",src.db,"main");
            if(!copy)throw std::runtime_error(sqlite3_errmsg(dst.db));
            rc=sqlite3_backup_step(copy,-1);
            sqlCheck(dst.db,sqlite3_backup_finish(copy));
            if(rc!=SQLITE_DONE)throw std::runtime_error("Close the previous player and reopen YadaMusic to import your library.");
        }
        if(fs::is_directory(from/L"lyrics")){
            fs::create_directories(to/L"lyrics");
            for(const auto& item:fs::directory_iterator(from/L"lyrics")){
                auto& file=item.path();
                if(item.is_regular_file()&&!item.is_symlink()&&lower(file.extension().wstring())==L".lrc")
                    fs::copy_file(file,to/L"lyrics"/file.filename(),fs::copy_options::skip_existing);
            }
        }
        if(!MoveFileW(temp.c_str(),dest.c_str())){
            if(!fs::exists(dest))throw std::runtime_error("Could not import the previous library into YadaMusic.");
            fs::remove(temp);
        }
    }catch(...){
        std::error_code ignored;fs::remove(temp,ignored);
        throw;
    }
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
void Store::open(const fs::path& dir,const fs::path& previousLibrary){
    fs::create_directories(dir);
    if(!previousLibrary.empty())importLibrary(previousLibrary,dir);
    int status=sqlite3_open16((dir/L"library.db").c_str(),&sql);sqlCheck(sql,status);
    sqlite3_busy_timeout(sql,2000);
    exec(R"(PRAGMA journal_mode=WAL; PRAGMA synchronous=NORMAL; PRAGMA cache_size=-2048;
        CREATE TABLE IF NOT EXISTS songs(
            id INTEGER PRIMARY KEY,path TEXT,title TEXT,artist TEXT,album TEXT,genre TEXT,
            format TEXT,duration REAL,hz INTEGER,bits INTEGER,mtime INTEGER,last INTEGER,plays INTEGER,
            liked INTEGER,sample INTEGER,gain REAL,offset INTEGER);
        CREATE TABLE IF NOT EXISTS remix_versions(
            version_id INTEGER PRIMARY KEY AUTOINCREMENT,track_id INTEGER NOT NULL,name TEXT NOT NULL,
            name_key TEXT NOT NULL,schema_version INTEGER NOT NULL,params TEXT NOT NULL,
            created_at INTEGER NOT NULL,updated_at INTEGER NOT NULL,UNIQUE(track_id,name_key));
        CREATE TABLE IF NOT EXISTS remix_defaults(track_id INTEGER PRIMARY KEY,version_id INTEGER NOT NULL);
        CREATE TABLE IF NOT EXISTS prefs(k TEXT PRIMARY KEY,v TEXT);
        CREATE TABLE IF NOT EXISTS music_meta(
            id INTEGER PRIMARY KEY,image TEXT,artist TEXT,album TEXT);
        CREATE TABLE IF NOT EXISTS music_artists(
            id INTEGER,slot INTEGER,name TEXT,channel TEXT,PRIMARY KEY(id,slot));
        CREATE TABLE IF NOT EXISTS mix_activity(id INTEGER,year INTEGER,added INTEGER,nights INTEGER,plays INTEGER,PRIMARY KEY(id,year));
        CREATE TABLE IF NOT EXISTS lists(name TEXT PRIMARY KEY);
        CREATE TABLE IF NOT EXISTS entries(name TEXT,slot INTEGER,id INTEGER,PRIMARY KEY(name,slot));
        CREATE INDEX IF NOT EXISTS by_song ON entries(id);
        CREATE INDEX IF NOT EXISTS by_last ON songs(last);
        CREATE INDEX IF NOT EXISTS legacy_samples ON songs(sample) WHERE sample>=0;)");
    // Avoid acquiring a write lock on every launch of an up-to-date library.
    {
        Query old(sql,"SELECT 1 FROM songs WHERE sample>=0 UNION ALL "
            "SELECT 1 FROM prefs WHERE k IN ('samples','sessions-installed') LIMIT 1");
        if(!old.step())return;
    }
    // Upgrade old libraries without affecting any imported files.
    BatchWrite tx(sql);
    exec(R"(DELETE FROM entries WHERE id IN (SELECT id FROM songs WHERE sample>=0);
        DELETE FROM prefs WHERE k IN ('samples','sessions-installed')
            OR k IN (SELECT 'marks'||id FROM songs WHERE sample>=0);
        DELETE FROM songs WHERE sample>=0;)");
    tx.commit();
}
namespace {
Str cleanName(View v){
    while(!v.empty()&&u_isUWhiteSpace(v.front()))v.remove_prefix(1);
    while(!v.empty()&&u_isUWhiteSpace(v.back()))v.remove_suffix(1);
    return Str(v);
}
Str versionKey(View name){
    auto s=cleanName(name);
    if(s.empty())return {};
    auto count=NormalizeString(NormalizationC,s.data(),int(s.size()),nullptr,0);
    if(count<=0)return {};
    Str normalized(count,0);
    count=NormalizeString(NormalizationC,s.data(),int(s.size()),normalized.data(),count);
    if(count<=0)return {};
    normalized.resize(count);return lower(normalized);
}
}
Str encodeMix(const RemixParams& p){
    std::wostringstream out;out.imbue(std::locale::classic());
    out<<(p.ownTone?2:1)<<L' '<<p.preset<<L' '<<p.speed<<L' '<<p.keep<<L' '<<p.custom<<L' '<<p.wet<<L' '<<p.decay
       <<L' '<<p.reverbOff<<L' '<<p.orbit<<L' '<<p.depth<<L' '<<p.hz
       <<L' '<<p.water<<L' '<<p.vintage<<L' '<<p.karaoke<<L' '<<p.overrideBass
       <<L' '<<p.cutoff<<L' '<<p.drive<<L' '<<p.noise<<L' '<<p.strength<<L' '<<p.bass;
    if(p.ownTone){
        out<<L' '<<p.intensity<<L' '<<p.eq.enabled<<L' '<<p.eq.preset;
        out.precision(std::numeric_limits<float>::max_digits10);
        for(auto v:p.eq.bands)out<<L' '<<v;
        for(auto v:p.eq.enhance)out<<L' '<<v;
    }
    return out.str();
}
bool decodeMix(const Str& payload,RemixParams& result){
    if(payload.size()>512)return false;
    RemixParams p;
    std::wistringstream in(payload);in.imbue(std::locale::classic());
    int schema;
    if(!(in>>schema>>p.preset>>p.speed>>p.keep>>p.custom>>p.wet>>p.decay>>p.reverbOff>>p.orbit>>p.depth>>p.hz
        >>p.water>>p.vintage>>p.karaoke>>p.overrideBass>>p.cutoff>>p.drive>>p.noise>>p.strength>>p.bass))return false;
    if(schema==2){
        p.ownTone=true;
        if(!p.overrideBass||!(in>>p.intensity>>p.eq.enabled>>p.eq.preset)
           ||p.intensity<0||p.intensity>100||p.eq.preset< -1||p.eq.preset>=int(std::size(StudioEq::curves)))return false;
        for(auto& v:p.eq.bands)if(!(in>>v)||!std::isfinite(v)||v< -12||v>12)return false;
        for(auto& v:p.eq.enhance)if(!(in>>v)||v<0||v>100)return false;
    }else if(schema!=1)return false;
    if(!(p.preset>=0&&p.preset<=(p.ownTone?studioPresetCount:7)&&p.speed>=70&&p.speed<=150&&p.wet>=0&&p.wet<=60&&
        p.decay>=3&&p.decay<=60&&p.depth>=0&&p.depth<=100&&p.hz>=3&&p.hz<=30&&
        p.cutoff>=300&&p.cutoff<=5000&&p.drive>=0&&p.drive<=100&&p.noise>=-61&&p.noise<=-36&&
        p.strength>=0&&p.strength<=100&&p.bass>=0&&p.bass<=12&&encodeMix(p)==payload))return false;
    result=p;return true;
}
VersionIndex::VersionIndex(Versions rows){
    slots.reserve(rows.size());
    for(auto& row:rows){
        auto& song=songs[row.track];
        slots.emplace(row.id,song.rows.size());
        if(row.pinned)song.pinned=song.rows.size();
        song.names.emplace(versionKey(row.name),row.id);
        song.rows.push_back(std::move(row));
    }
    // Only a stem with a "(2)" can have a first free suffix above 2.
    // Visit each contiguous run once, even when there are gaps or a
    // numbered version has itself been duplicated.
    for(auto& [track,song]:songs)for(auto& [key,id]:song.names){
        if(!key.ends_with(L" (2)"))continue;
        auto stem=key.substr(0,key.size()-4);
        size_t next=3;
        while(song.names.contains(std::format(L"{} ({})",stem,next)))++next;
        song.nextCopy.emplace(std::move(stem),next);
    }
}
const Versions& VersionIndex::forSong(Id track)const{
    static const Versions empty;
    auto it=songs.find(track);
    return it==songs.end()?empty:it->second.rows;
}
const Version* VersionIndex::find(Id track,Id id)const{
    auto i=slots.find(id);
    if(i==slots.end())return nullptr;
    auto& rows=forSong(track);
    return i->second<rows.size()&&rows[i->second].id==id?&rows[i->second]:nullptr;
}
const Version* VersionIndex::pinned(Id track)const{
    auto it=songs.find(track);
    if(it==songs.end()||it->second.pinned==SIZE_MAX)return nullptr;
    return &it->second.rows[it->second.pinned];
}
bool VersionIndex::taken(Id track,Id except,const Str& key)const{
    auto it=songs.find(track);
    if(it==songs.end())return false;
    auto& names=it->second.names;
    auto match=names.find(key);
    return match!=names.end()&&match->second!=except;
}
Str VersionIndex::duplicateName(const Version& source)const{
    auto suggest=[&](View stem){
        size_t next=2;
        if(auto it=songs.find(source.track);it!=songs.end()){
            auto& numbers=it->second.nextCopy;
            if(auto n=numbers.find(versionKey(stem));n!=numbers.end())next=n->second;
        }
        return std::format(L"{} ({})",stem,next);
    };
    if(source.name.size()<54){
        auto name=suggest(source.name);
        if(versionError(name,source.track,0,*this).empty())return name;
    }
    return suggest(L"Remix");
}
Str versionError(View name,Id track,Id except,const VersionIndex& rows){
    for(auto ch:name)if(u_iscntrl(ch))return L"Remove control characters";
    auto s=cleanName(name),key=versionKey(s);
    if(key.empty())return L"Enter a name";
    UErrorCode error=U_ZERO_ERROR;
    std::unique_ptr<UBreakIterator,decltype(&ubrk_close)> chars(
        ubrk_open(UBRK_CHARACTER,"",reinterpret_cast<const UChar*>(s.data()),int(s.size()),&error),ubrk_close);
    if(U_FAILURE(error))return L"Invalid name";
    int count=0;
    while(ubrk_next(chars.get())!=UBRK_DONE)if(++count>60)return L"Use 60 characters or fewer";
    if(rows.taken(track,except,key))return L"Name already used for this song";
    return {};
}
Versions Store::versions(bool& invalid,Id pinnedFor){
    Versions rows;
    Query q(sql,pinnedFor?
        "SELECT v.version_id,v.track_id,name,params,created_at,updated_at,d.version_id,schema_version "
        "FROM remix_defaults d JOIN remix_versions v ON v.version_id=d.version_id AND v.track_id=d.track_id "
        "WHERE d.track_id=?":
        "SELECT v.version_id,v.track_id,name,params,created_at,updated_at,d.version_id,schema_version "
        "FROM remix_versions v LEFT JOIN remix_defaults d ON v.track_id=d.track_id AND v.version_id=d.version_id "
        "ORDER BY updated_at DESC,v.version_id DESC");
    if(pinnedFor)q.bind(1,pinnedFor);
    while(q.step()){
        Version v{Id(q.num(0)),Id(q.num(1)),q.text(2),{},q.num(4),q.num(5),q.num(6)!=0};
        auto data=q.text(3);
        if(sqlite3_column_type(q.st,7)!=SQLITE_INTEGER||sqlite3_column_type(q.st,3)!=SQLITE_TEXT||
           sqlite3_column_bytes16(q.st,3)!=int(data.size()*2)||!decodeMix(data,v.params)||q.num(7)!=(v.params.ownTone?2:1)){
            invalid=true;continue;
        }
        rows.push_back(std::move(v));
    }
    return rows;
}
Version Store::change(VersionOp op,Version v){
    BatchWrite tx(sql);
    auto require=[](bool ok){if(!ok)throw std::runtime_error("Invalid remix version");};
    require(v.track&&versionError(v.name,v.track,v.id,{}).empty());
    v.name=cleanName(v.name);
    auto data=encodeMix(v.params);RemixParams checkParams;
    require(decodeMix(data,checkParams)&&checkParams==v.params);
    int schema=v.params.ownTone?2:1;
    auto stamp=std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    if(op==VersionOp::Save||op==VersionOp::Duplicate||op==VersionOp::Restore){
        Query q(sql,"INSERT INTO remix_versions(track_id,name,name_key,schema_version,params,created_at,updated_at) "
            "VALUES(?1,?2,?3,?7,?4,?5,?6)");
        if(op!=VersionOp::Restore)v.created=v.updated=stamp;
        q.bind(1,v.track);q.bind(2,v.name);q.bind(3,versionKey(v.name));q.bind(4,data);
        q.bind(5,v.created);q.bind(6,v.updated);q.bind(7,schema);q.run();
        v.id=sqlite3_last_insert_rowid(sql);
    }else{
        Query owner(sql,"SELECT 1 FROM remix_versions WHERE track_id=? AND version_id=? AND schema_version IN (1,2)");
        owner.bind(1,v.track);owner.bind(2,v.id);require(owner.step());
        if(op==VersionOp::Delete){
            Query q(sql,"DELETE FROM remix_versions WHERE track_id=? AND version_id=?");
            q.bind(1,v.track);q.bind(2,v.id);q.run();
        }else if(op==VersionOp::Rename||op==VersionOp::Update){
            Query q(sql,op==VersionOp::Rename?
                "UPDATE remix_versions SET name=?3,name_key=?4,updated_at=?5 WHERE version_id=?1 AND track_id=?2":
                "UPDATE remix_versions SET params=?3,schema_version=?4,updated_at=?5 WHERE version_id=?1 AND track_id=?2");
            q.bind(1,v.id);q.bind(2,v.track);q.bind(3,op==VersionOp::Rename?v.name:data);
            if(op==VersionOp::Rename)q.bind(4,versionKey(v.name));else q.bind(4,schema);
            q.bind(5,v.updated=stamp);q.run();
        }
    }
    if(op==VersionOp::Delete||(op==VersionOp::Pin&&!v.pinned)){
        Query q(sql,"DELETE FROM remix_defaults WHERE track_id=? AND version_id=?");
        q.bind(1,v.track);q.bind(2,v.id);q.run();
    }else if(v.pinned&&(op==VersionOp::Pin||op==VersionOp::Save||op==VersionOp::Restore)){
        Query q(sql,op==VersionOp::Restore?"INSERT OR IGNORE INTO remix_defaults VALUES(?,?)":
            "INSERT OR REPLACE INTO remix_defaults VALUES(?,?)");
        q.bind(1,v.track);q.bind(2,v.id);q.run();
    }
    tx.commit();return v;
}
namespace {
// Keep the resume lookup and the bulk read on the same validation path.
bool readSong(Query& s,Track& t,bool forPlayer){
    t.id=s.num(0);t.path=s.text(1);
    if(t.path.starts_with(L"dpapi:")){
        // Direct links are deliberately never restored into the player.
        if(forPlayer)return false;
        try{t.path=vault::recoverLink(t.path);}catch(...){return false;}
        if(!t.online())return false;
    }
    if(t.path.starts_with(L"ytm:")){
        if(!t.music()||!yt::Entry{yt::Kind::Song,t.path.substr(4)}.valid()||stableId(t.path)!=t.id)return false;
        Track::Links links{s.text(17),s.text(18),s.text(19)};
        if(!yt::artworkUrl(links.image))links.image.clear();
        t.setLinks(std::move(links));
    }else if(forPlayer&&t.online())return false;
    t.title=s.text(2);t.artist=s.text(3);t.album=s.text(4);
    t.genre=s.text(5);t.format=s.text(6);t.duration=sqlite3_column_double(s.st,7);
    t.hz=unsigned(s.num(8));t.bits=unsigned(s.num(9));t.modified=s.num(10);
    t.last=s.num(11);t.plays=unsigned(s.num(12));t.liked=s.num(13)!=0;
    t.gain=float(sqlite3_column_double(s.st,15));t.offset=int(s.num(16));
    return true;
}
void readCredit(Query& q,ArtistCredits& group){
    if(group.size()>=48)return;
    auto name=q.text(1),channel=q.text(2);
    if(name.empty())return;
    if(!yt::Entry{yt::Kind::Channel,channel}.valid())channel.clear();
    group.push_back({std::move(name),std::move(channel)});
}
}
ResumeState Store::resume(int startTrack,bool includeMixes){
    ResumeState state;
    // Bookmarks and the serialized shuffle order may be as large as the
    // library. Defer both until the complete queue is available.
    // Two index ranges also skip the keys themselves in bookmark-heavy profiles.
    Query p(sql,"SELECT k,v FROM prefs WHERE k<'marks' UNION ALL "
                "SELECT k,v FROM prefs WHERE k>='markt' AND k<>'originalOrder'");
    while(p.step())state.settings.emplace(p.text(0),p.text(1));
    auto cursor=state.settings.find(L"cursor");
    int slot=startTrack>=0?startTrack:cursor==state.settings.end()?0:std::max(0,_wtoi(cursor->second.c_str()));
    // A library with no explicit queue uses the title-sorted library. Its
    // previous song can still be read by primary key without sorting first.
    auto remembered=state.settings.find(L"resumeTrack");
    Id fallback=startTrack<0&&remembered!=state.settings.end()?std::wcstoull(remembered->second.c_str(),nullptr,10):0;
    Query s(sql,"SELECT songs.*,m.image,m.artist,m.album FROM songs LEFT JOIN music_meta m ON m.id=songs.id "
        "WHERE songs.id=COALESCE((SELECT id FROM entries WHERE name='' AND slot=?),"
        "(SELECT NULLIF(?,0) WHERE NOT EXISTS(SELECT 1 FROM entries WHERE name='')))");
    s.bind(1,slot);
    s.bind(2,fallback);
    Track t;
    if(!s.step()||!readSong(s,t,true))return state;
    if(t.music()){
        Query credits(sql,"SELECT id,name,channel FROM music_artists WHERE id=? ORDER BY slot LIMIT 48");
        credits.bind(1,t.id);
        while(credits.step())readCredit(credits,t.credits);
    }
    bool invalid=false; // Report any damaged versions once, during the full read.
    if(includeMixes)state.pinned=versions(invalid,t.id);
    t.prepare();
    state.track=std::move(t);
    return state;
}
Library Store::read(LibraryIndex* index,std::stop_token stop,bool includeMixes){
    if(index){index->tracks.clear();index->music.clear();index->all.clear();index->queueSlots.clear();}
    struct Interrupt {
        sqlite3* db;
        ~Interrupt(){sqlite3_progress_handler(db,0,nullptr,nullptr);}
    } interrupt{sql};
    if(stop.stop_possible())sqlite3_progress_handler(sql,2048,[](void* token)->int{
        return static_cast<std::stop_token*>(token)->stop_requested();
    },&stop);
    Library result;
    if(includeMixes)result.versions=versions(result.invalidMix);
    // Build the live map in place, without retaining a second array of songs
    // or doing one allocation per song on the UI thread.
    Query count(sql,"SELECT count(*) FROM songs");
    if(count.step()){
        auto size=size_t(count.num(0));
        if(index){index->tracks.reserve(size);index->all.reserve(size);}
        else result.tracks.reserve(size);
    }
    std::unordered_map<Id,ArtistCredits> credits;
    Query namesBySong(sql,"SELECT id,name,channel FROM music_artists ORDER BY id,slot");
    while(namesBySong.step())readCredit(namesBySong,credits[namesBySong.num(0)]);
    Query p(sql,"SELECT k,v FROM prefs");while(p.step())result.settings[p.text(0)]=p.text(1);
    Query s(sql,index?
        "SELECT songs.*,m.image,m.artist,m.album FROM songs LEFT JOIN music_meta m ON m.id=songs.id":
        "SELECT songs.*,m.image,m.artist,m.album FROM songs LEFT JOIN music_meta m ON m.id=songs.id ORDER BY title COLLATE NOCASE");
    while(s.step()){
        Track t;if(!readSong(s,t,index!=nullptr))continue;
        if(t.music())if(auto it=credits.find(t.id);it!=credits.end()){
            t.credits=std::move(it->second);credits.erase(it);
        }
        if(index){
            t.prepare(false);
            if(t.music())index->music.push_back(t.id);
            index->tracks.emplace(t.id,std::move(t));
        }else result.tracks.push_back(std::move(t));
    }
    if(index){
        // Sort only IDs and titles. Sorting wide rows with artwork URLs can
        // otherwise spill the entire metadata table to a temporary file.
        Query order(sql,"SELECT id FROM songs ORDER BY title COLLATE NOCASE");
        while(order.step()){
            auto it=index->tracks.find(order.num(0));if(it==index->tracks.end())continue;
            index->all.append(it->second);
        }
    }
    Query names(sql,"SELECT name FROM lists WHERE name<>''");while(names.step())result.lists[names.text(0)]={};
    Query rows(sql,"SELECT name,id,slot FROM entries ORDER BY name,slot");
    while(rows.step()){
        auto name=rows.text(0);
        Id id=rows.num(1);
        if(!name.empty()){result.lists[name].push_back(id);continue;}
        if(index){
            if(!index->tracks.contains(id))continue;
            int slot=int(rows.num(2));
            auto& slots=index->queueSlots;
            if(!slots.empty()||slot!=int(result.queue.size())){
                if(slots.empty()){
                    slots.resize(result.queue.size());
                    std::iota(slots.begin(),slots.end(),0);
                }
                slots.push_back(slot);
            }
        }
        result.queue.push_back(id);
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
            meta.bind(1,t.id);meta.bind(2,yt::artworkUrl(t.links().image)?View(t.links().image):View{});
            meta.bind(3,t.links().artistId);meta.bind(4,t.links().albumId);meta.run();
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
                        "DELETE FROM music_artists WHERE id=?","DELETE FROM mix_activity WHERE id=?"}){
        Query q(sql,statement);q.bind(1,id);q.run();
    }tx.commit();
}
void Store::removeLocal(const Ids& ids){
    if(ids.empty())return;
    BatchWrite tx(sql);
    // Walk playlist entries once, even for a library with thousands of files.
    exec("CREATE TEMP TABLE IF NOT EXISTS removed_local(id INTEGER PRIMARY KEY); DELETE FROM removed_local");
    Query add(sql,"INSERT INTO removed_local VALUES(?)");
    for(auto id:ids){add.bind(1,id);add.run();}
    exec("DELETE FROM entries WHERE id IN removed_local;"
         "DELETE FROM songs WHERE id IN removed_local;"
         "DELETE FROM mix_activity WHERE id IN removed_local;"
         "DELETE FROM removed_local");
    tx.commit();
}
void Store::clearHistory(){
    BatchWrite tx(sql);
    exec("UPDATE songs SET last=0,plays=0 WHERE plays<>0 OR last<>0; DELETE FROM mix_activity WHERE year<>0");
    tx.commit();
}
void Store::recordMix(const Ids& ids,int year,int64_t added,bool night){
    BatchWrite tx(sql);
    Query q(sql,"INSERT INTO mix_activity VALUES(?,?,?,?,?) ON CONFLICT(id,year) DO UPDATE SET "
                "nights=nights+excluded.nights,plays=plays+excluded.plays");
    for(auto id:ids){
        q.bind(1,id);q.bind(2,year);q.bind(3,added);q.bind(4,night);q.bind(5,year!=0);q.run();
    }
    tx.commit();
}
MixHistory Store::mixHistory(int year){
    Query q(sql,"SELECT id,MAX(added),SUM(nights),SUM(CASE WHEN year=? THEN plays ELSE 0 END) FROM mix_activity GROUP BY id");
    q.bind(1,year-1);
    MixHistory out;
    while(q.step())out.emplace(Id(q.num(0)),MixActivity{q.num(1),unsigned(q.num(2)),unsigned(q.num(3))});
    return out;
}
void Store::removeMixHistory(){
    exec("DELETE FROM mix_activity");
}
bool Store::osuPreference(View key){
    static constexpr View keys[]={L"osuReader",L"osuActive",L"osuLastSong",L"osuSort",L"osuGroup",L"osuMode",
        L"osuCollection",L"osuPosition",L"osuDuration",L"osuAudio",L"osuTitle",L"osuArtist",L"osuFormat",L"osuCover"};
    return key.starts_with(L"osuMap:")||std::ranges::find(keys,key)!=std::end(keys);
}
// These two plugins have records in the shared library. Mark the operation
// before committing plugins.json. On restart the committed install state
// decides whether to discard or complete the pending erasure.
void Store::beginPluginErase(std::string_view id){
    if(id=="native-osu"||id=="native-smart-mix")save({{L"erasePlugin."+wide(id),L"1"}});
}
void Store::finishPluginErase(std::string_view id,bool installed){
    if(id!="native-osu"&&id!="native-smart-mix")return;
    auto marker=L"erasePlugin."+wide(id);
    {
        Query pending(sql,"SELECT 1 FROM prefs WHERE k=?");pending.bind(1,marker);
        if(!pending.step())return;
    }
    BatchWrite tx(sql);
    if(!installed){
        if(id=="native-smart-mix")removeMixHistory();
        else{
            // Keep settings for unrelated features, even if their keys share a prefix.
            std::vector<Str> keys;
            {
                Query rows(sql,"SELECT k FROM prefs WHERE k GLOB 'osu*'");
                while(rows.step())if(auto key=rows.text(0);osuPreference(key))keys.push_back(std::move(key));
            }
            Query erase(sql,"DELETE FROM prefs WHERE k=?");
            for(auto& key:keys){erase.bind(1,key);erase.run();}
        }
    }
    Query clear(sql,"DELETE FROM prefs WHERE k=?");clear.bind(1,marker);clear.run();
    tx.commit();
}
void Store::save(const Settings& values){
    BatchWrite tx(sql);Query q(sql,"INSERT OR REPLACE INTO prefs VALUES(?,?)");
    for(auto& [k,v]:values){q.bind(1,k);q.bind(2,v);q.run();}tx.commit();
}
namespace {
// Most edits in a long queue change two adjacent entries. Compare inside
// the write transaction so another writer, a skipped save or an old hole
// cannot leave a partial order. Fall back to replacement for bulk changes.
bool updateSlots(sqlite3* sql,View name,const Ids& ids){
    if(ids.size()<1024)return false;
    std::array<int,128> changed;
    size_t count=0,slot=0;
    Query current(sql,"SELECT slot,id FROM entries WHERE name=? ORDER BY slot");
    current.bind(1,name);
    while(current.step()){
        if(slot>=ids.size()||current.num(0)!=int64_t(slot))return false;
        if(Id(current.num(1))!=ids[slot]){
            if(count==changed.size())return false;
            changed[count++]=int(slot);
        }
        ++slot;
    }
    if(slot!=ids.size())return false;
    if(!count)return true;
    Query update(sql,"UPDATE entries SET id=? WHERE name=? AND slot=?");
    update.bind(2,name);
    for(size_t i=0;i<count;++i){
        int index=changed[i];
        update.bind(1,ids[index]);update.bind(3,index);update.run();
    }
    return true;
}
}
void Store::playlist(const Str& name,const Ids& ids,bool erase,const std::vector<Track>& metadata,Cleanup cleanup){
    BatchWrite tx(sql);
    // Publishing the queue and its stable track IDs is a single operation.
    writeTracks(metadata);
    bool replace=erase||!updateSlots(sql,name,ids);
    if(replace){
        Query clear(sql,"DELETE FROM entries WHERE name=?");clear.bind(1,name);clear.run();
    }
    Query row(sql,erase?"DELETE FROM lists WHERE name=?":"INSERT OR IGNORE INTO lists VALUES(?)");
    row.bind(1,name);row.run();
    if(replace&&!erase){
        Query q(sql,"INSERT INTO entries VALUES(?,?,?)");int i=0;
        for(auto id:ids){q.bind(1,name);q.bind(2,i++);q.bind(3,id);q.run();}
    }
    if(cleanup==Cleanup::Immediate)removeUnusedMusic();
    tx.commit();
}
void Store::pruneMusic(){
    BatchWrite tx(sql);
    removeUnusedMusic();
    tx.commit();
}
void Store::pruneMusic(const Ids& retired){
    if(retired.empty())return;
    // A sweep spans several frames. Other recordings can lose a like,
    // bookmark or history entry meanwhile and still be in use on screen.
    // Only release the IDs the UI actually retired. Check disk references
    // again inside the transaction, including a newly saved duplicate.
    BatchWrite tx(sql);
    Query dropSong(sql,R"(DELETE FROM songs WHERE id=? AND liked=0 AND plays=0
        AND EXISTS (SELECT 1 FROM music_meta WHERE id=songs.id)
        AND NOT EXISTS (SELECT 1 FROM entries WHERE entries.id=songs.id)
        AND NOT EXISTS (SELECT 1 FROM prefs WHERE k='marks'||songs.id AND v<>''))");
    Query meta(sql,"DELETE FROM music_meta WHERE id=?");
    Query credits(sql,"DELETE FROM music_artists WHERE id=?");
    for(auto id:retired){
        dropSong.bind(1,id);dropSong.run();
        if(!sqlite3_changes(sql))continue;
        meta.bind(1,id);meta.run();
        credits.bind(1,id);credits.run();
    }
    tx.commit();
}
void Store::removeUnusedMusic(){
    // Queue-only metadata is temporary. Explicit likes, marks, plays and playlists
    // survive queue replacement. Browsing alone never writes into the library.
    exec(R"(DELETE FROM songs WHERE id IN (SELECT id FROM music_meta)
        AND liked=0 AND plays=0 AND NOT EXISTS (SELECT 1 FROM entries WHERE entries.id=songs.id)
        AND NOT EXISTS (SELECT 1 FROM prefs WHERE k='marks'||songs.id AND v<>''))");
    exec("DELETE FROM music_meta WHERE NOT EXISTS (SELECT 1 FROM songs WHERE songs.id=music_meta.id)");
    exec("DELETE FROM music_artists WHERE NOT EXISTS (SELECT 1 FROM songs WHERE songs.id=music_artists.id)");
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
                // A new local playlist cannot orphan an existing song.
                put(batch.tracks);playlist(name,order,false,{},Cleanup::Deferred);batch.lists[name]=std::move(order);
            }
        }else add(p);
    }
    batch.complete=true;flush();
}
}
