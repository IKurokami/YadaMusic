#include "profile_reset.h"

namespace pm {
namespace {
bool digits(View s){
    return !s.empty()&&s.find_first_not_of(L"0123456789")==View::npos;
}
bool ownedFile(View name){
    for(View file:{L"plugins.json",L"plugins.json.tmp",L"plugin-index.json",L"plugin-index.json.tmp",L"plugin-catalog.json",L"plugin-catalog.json.tmp",L"plugin-market.json",L"plugin-market.json.tmp",L"start-in-tray",L"library.db-wal",L"library.db-shm",L"library.db-journal",
                   L"tempo-cache.db",L"tempo-cache.db-journal",L"tempo-cache.db-wal",L"tempo-cache.db-shm",
                   L"catalog-cache.db",L"catalog-cache.db-wal",L"catalog-cache.db-shm",
                   L"catalog-cache.db-journal",L"YadaMusic Full licences.txt",L"YadaMusic Lite licences.txt"})
        if(name==file)return true;
    for(View file:{L"google.dat",L"ytm-session.dat",L"lyrics-session.dat"}){
        if(name==file)return true;
        if(name.starts_with(file)&&name.ends_with(L".part")){
            auto part=name.substr(file.size());
            if(part.size()<9||part.front()!=L'.')return false;
            part.remove_prefix(1);part.remove_suffix(5);
            auto dot=part.find(L'.');
            return dot!=View::npos&&digits(part.substr(0,dot))&&digits(part.substr(dot+1));
        }
    }
    if(name.starts_with(L"room.")){
        name.remove_prefix(5);
        if(name.ends_with(L".tmp"))name.remove_suffix(4);
        return name.ends_with(L".bgra")&&digits(name.substr(0,name.size()-5));
    }
    if(name.starts_with(L"import-")&&name.ends_with(L".db")){
        name.remove_prefix(7);name.remove_suffix(3);
        for(int i=0;i<2;++i){
            auto dash=name.find(L'-');
            if(dash==View::npos||!digits(name.substr(0,dash)))return false;
            name.remove_prefix(dash+1);
        }
        return digits(name);
    }
    return false;
}

// --profile can point at a folder shared with unrelated files. Only the
// embedded browser owns an entire subtree. Never follow junctions or links.
bool collect(const fs::path& dir,bool browser,std::vector<fs::path>& files){
    auto attr=GetFileAttributesW(dir.c_str());
    if(attr==INVALID_FILE_ATTRIBUTES||!(attr&FILE_ATTRIBUTE_DIRECTORY)||(attr&FILE_ATTRIBUTE_REPARSE_POINT))
        return false;
    bool empty=true;
    for(auto& item:fs::directory_iterator(dir)){
        auto& path=item.path();
        auto name=path.filename().wstring();
        if(!browser){
            bool lyric=name.ends_with(L".lrc")&&digits(View(name).substr(0,name.size()-4));
            bool stream=dir.filename()==L"cache"&&name.starts_with(L"vocal-")&&name.ends_with(L".sse");
            bool sing=dir.filename()==L"sing"&&(name==L"onnxruntime.dll"||name==L"DirectML.dll"||
                name==L"Kim_Vocal_2.onnx"||name==L"UVR_MDXNET_KARA_2.onnx");
            if(!lyric&&!stream&&!sing){empty=false;continue;}
        }
        auto flags=GetFileAttributesW(path.c_str());
        if(flags==INVALID_FILE_ATTRIBUTES||flags&FILE_ATTRIBUTE_REPARSE_POINT)return false;
        if(flags&FILE_ATTRIBUTE_DIRECTORY){
            if(!browser||!collect(path,true,files))return false;
        }else files.push_back(path);
    }
    if(empty)files.push_back(dir);
    return true;
}
}
ResetResult resetProfile(const fs::path& root)try{
    auto attr=GetFileAttributesW(root.c_str());
    if(!root.is_absolute()||root==root.root_path()||attr==INVALID_FILE_ATTRIBUTES||
       !(attr&FILE_ATTRIBUTE_DIRECTORY)||(attr&FILE_ATTRIBUTE_REPARSE_POINT))return ResetResult::Unsafe;
    // Another open player must not be allowed to write its settings back.
    // Hold this lock until the very last operation, including browser cleanup.
    Handle db(CreateFileW((root/L"library.db").c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,
                          OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr));
    if(db==INVALID_HANDLE_VALUE)return ResetResult::Busy;
    BY_HANDLE_FILE_INFORMATION info{};
    if(!GetFileInformationByHandle(db,&info)||info.nNumberOfLinks!=1||
       info.dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY))return ResetResult::Unsafe;

    std::vector<fs::path> files;
    for(auto& item:fs::directory_iterator(root)){
        const auto& path=item.path();
        auto name=path.filename().wstring();
        bool browser=name==L"YouTubeMusic.WebView2"||name==L"Portato.WebView2";
        if(browser||name==L"cache"||name==L"lyrics"||name==L"sing"){
            if(!collect(path,browser,files))return ResetResult::Unsafe;
        }else if(ownedFile(name)){
            auto flags=GetFileAttributesW(path.c_str());
            if(flags==INVALID_FILE_ATTRIBUTES||flags&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))
                return ResetResult::Unsafe;
            files.push_back(path);
        }
    }
    // A WebView2 process can briefly retain its profile after the window
    // closes. Check for locks before removing anything and allow a retry.
    for(auto& path:files){
        Handle test(CreateFileW(path.c_str(),DELETE,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
            nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT|FILE_FLAG_BACKUP_SEMANTICS,nullptr));
        if(test==INVALID_HANDLE_VALUE)return ResetResult::Busy;
    }
    for(auto& path:files)fs::remove(path);
    // SQLite initializes a zero-length file as a fresh database. Keeping
    // the file also suppresses first-run migration from the legacy player.
    if(!SetEndOfFile(db)||!FlushFileBuffers(db))return ResetResult::Incomplete;
    return ResetResult::Done;
}catch(const fs::filesystem_error&){
    return ResetResult::Incomplete;
}
}
