// SPDX-License-Identifier: GPL-3.0-only
#include "plugins/studio.h"
#include <commctrl.h>
#include <richedit.h>
#include <shellapi.h>
#include <future>
#include <fstream>

namespace pm::plugins::studio {
namespace {
constexpr wchar_t windowClass[]=L"YadaMusic.PluginStudio";
enum Tool {Project=101,FileList,NewLua,NewCpp,Folder,Reload,Save,Run,Stop,Editor,Output,Position,InstallLocal};
struct Studio {
    HWND window{},editor{},log{},projects{},files{},status{};
    HFONT font{},mono{};
    fs::path root,dir,file;
    std::string baseline;
    Apply apply;
    std::future<Build> job;
    int dpi=96;
    bool loading{},dirty{},approved{},installing{};
    ~Studio(){if(font)DeleteObject(font);if(mono)DeleteObject(mono);}
    int px(int n)const{return MulDiv(n,dpi,96);}
    void caption(){
        auto title=(dirty?L"* ":L"")+dir.filename().wstring()+L"  /  "+file.filename().wstring()+L"     —     Yada Plugin Studio";
        SetWindowTextW(window,title.c_str());
    }
    void report(Str value){SetWindowTextW(log,value.c_str());}
    void caret(){
        DWORD index{};
        SendMessageW(editor,EM_GETSEL,WPARAM(&index),0);
        auto row=SendMessageW(editor,EM_LINEFROMCHAR,index,0);
        auto col=index-SendMessageW(editor,EM_LINEINDEX,row,0);
        auto s=std::format(L"Ln {}    Col {}       UTF-8    ·    Ctrl+S  Save     F5  Build & Run     Ctrl+F5  Stop",row+1,col+1);
        SetWindowTextW(status,s.c_str());
    }
    static LRESULT CALLBACK keys(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){
        bool ctrl=GetKeyState(VK_CONTROL)<0;
        if(m==WM_KEYDOWN&&((ctrl&&w=='S')||w==VK_F5)){
            if(!(l&(1LL<<30)))SendMessageW(GetParent(h),WM_COMMAND,w=='S'?Save:ctrl?Stop:Run,0);
            return 0;
        }
        if(m==WM_CHAR&&w==19)return 0;
        if(m==WM_CHAR&&w==9){SendMessageW(h,EM_REPLACESEL,TRUE,LPARAM(L"    "));return 0;}
        if(m==WM_NCDESTROY)RemoveWindowSubclass(h,keys,1);
        return DefSubclassProc(h,m,w,l);
    }
    void controls(){
        dpi=GetDpiForWindow(window);
        auto makeFont=[&](const wchar_t* family,int h){
            return CreateFontW(-px(h),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,family);
        };
        font=makeFont(L"Segoe UI",14);mono=makeFont(L"Consolas",16);
        auto make=[&](int id,const wchar_t* cls,const wchar_t* label,DWORD style){
            auto h=CreateWindowExW(0,cls,label,WS_CHILD|WS_VISIBLE|style,0,0,0,0,window,HMENU(INT_PTR(id)),GetModuleHandleW(nullptr),nullptr);
            if(!h)throw std::runtime_error("Unable to create Studio controls");
            SendMessageW(h,WM_SETFONT,WPARAM(id==Editor||id==Output?mono:font),TRUE);
            return h;
        };
        projects=make(Project,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_VSCROLL);
        files=make(FileList,L"COMBOBOX",L"",CBS_DROPDOWNLIST|WS_VSCROLL);
        const wchar_t* labels[]={L"+ Lua",L"+ C++",L"Folder",L"Reload",L"Save",L"Build + Run    F5",L"Stop"};
        for(int i=0;i<7;++i)make(NewLua+i,L"BUTTON",labels[i],i==5?BS_DEFPUSHBUTTON:BS_PUSHBUTTON);
        make(InstallLocal,L"BUTTON",L"Install locally",BS_PUSHBUTTON);
        auto editStyle=WS_VSCROLL|WS_HSCROLL|ES_MULTILINE|ES_AUTOHSCROLL|ES_AUTOVSCROLL|ES_NOHIDESEL;
        editor=make(Editor,MSFTEDIT_CLASS,L"",editStyle);
        log=make(Output,MSFTEDIT_CLASS,L"",editStyle|ES_READONLY);
        status=make(Position,L"STATIC",L"",SS_CENTERIMAGE|SS_NOPREFIX);
        for(HWND h:{editor,log}){
            SendMessageW(h,EM_SETTEXTMODE,TM_PLAINTEXT,0);
            SendMessageW(h,EM_EXLIMITTEXT,0,262144);
            SendMessageW(h,EM_SETBKGNDCOLOR,0,h==editor?RGB(25,29,39):RGB(16,20,29));
            CHARFORMAT2W style{};style.cbSize=sizeof(style);style.dwMask=CFM_COLOR;
            style.crTextColor=h==editor?RGB(229,233,248):RGB(131,227,202);
            SendMessageW(h,EM_SETCHARFORMAT,SCF_ALL,LPARAM(&style));
            SendMessageW(h,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(px(14),px(12)));
        }
        SendMessageW(editor,EM_SETEVENTMASK,0,ENM_CHANGE|ENM_SELCHANGE);
        SetWindowSubclass(editor,keys,1,0);
    }
    void layout(){
        RECT area{};GetClientRect(window,&area);
        int w=MulDiv(area.right,96,dpi),h=MulDiv(area.bottom,96,dpi);
        auto place=[&](int id,int x,int y,int width,int height){
            MoveWindow(GetDlgItem(window,id),px(x),px(y),px(width),px(height),TRUE);
        };
        place(Project,12,13,w-434,260);place(NewLua,w-415,10,78,30);place(NewCpp,w-332,10,78,30);
        place(Folder,w-249,10,95,30);place(InstallLocal,w-149,10,137,30);
        place(FileList,12,53,w-394,260);place(Reload,w-374,50,77,30);place(Save,w-292,50,70,30);
        place(Run,w-217,50,133,30);place(Stop,w-79,50,67,30);
        int footer=std::clamp(h/5,96,190);
        place(Editor,0,91,w,h-footer-126);place(Position,14,h-footer-35,w-24,35);
        place(Output,0,h-footer,w,footer);
    }
    static void select(HWND list,View name){
        auto i=SendMessageW(list,CB_FINDSTRINGEXACT,WPARAM(-1),LPARAM(Str(name).c_str()));
        SendMessageW(list,CB_SETCURSEL,i==CB_ERR?0:i,0);
    }
    static Str text(HWND h){
        Str value(size_t(GetWindowTextLengthW(h))+1,0);
        auto n=GetWindowTextW(h,value.data(),int(value.size()));value.resize(size_t(n));return value;
    }
    static std::string source(const fs::path& path){
        if(fs::file_size(path)==0)return {};
        return read(path,262144);
    }
    bool store(){
        if(!dirty)return true;
        if(fs::exists(file)&&source(file)!=baseline){
            report(L"File changed on disk. Save a copy of your edits elsewhere and use Reload.");return false;
        }
        auto bytes=utf8(text(editor));
        if(bytes.size()>262144){report(L"File exceeds 256 KiB.");return false;}
        save(file,bytes);baseline=bytes;dirty=false;caption();report(L"Saved  "+file.wstring());return true;
    }
    void showFile(const fs::path& path){
        auto bytes=source(path);
        file=path;baseline=bytes;loading=true;
        SetWindowTextW(editor,wide(bytes).c_str());
        SendMessageW(editor,EM_EMPTYUNDOBUFFER,0,0);
        SendMessageW(editor,EM_SETSEL,0,0);
        loading=dirty=false;caret();caption();SetFocus(editor);
    }
    void choose(const fs::path& path,Str preferred={}){
        if(dir!=path)approved=false;
        dir=path;
        SendMessageW(projects,CB_RESETCONTENT,0,0);
        for(auto& entry:fs::directory_iterator(root)){
            auto folder=entry.path();
            if(!folder.filename().wstring().starts_with(L"dev-")||!fs::is_regular_file(folder/"plugin.json")||
               GetFileAttributesW(folder.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)continue;
            SendMessageW(projects,CB_ADDSTRING,0,LPARAM(folder.filename().c_str()));
        }
        select(projects,dir.filename().wstring());
        SendMessageW(files,CB_RESETCONTENT,0,0);
        for(auto& f:fs::directory_iterator(dir)){
            auto name=f.path().filename();
            if(f.is_regular_file()&&editable(utf8(name.wstring()))&&!(GetFileAttributesW(f.path().c_str())&FILE_ATTRIBUTE_REPARSE_POINT))
                SendMessageW(files,CB_ADDSTRING,0,LPARAM(name.c_str()));
        }
        if(preferred.empty())preferred=fs::exists(dir/"plugin.cpp")?L"plugin.cpp":L"main.lua";
        select(files,preferred);
        showFile(dir/text(files));
        report(L"Workspace   "+dir.wstring()+L"\r\nF5 runs a preview. Install locally keeps this build after restart. Folder opens the source files.");
    }
    void busy(bool state){
        for(int i=Project;i<=Stop;++i)EnableWindow(GetDlgItem(window,i),!state);
        EnableWindow(GetDlgItem(window,InstallLocal),!state);
        SendMessageW(editor,EM_SETREADONLY,state,0);
    }
    void command(int id,int event){
        if(id==Editor){
            if(event==EN_CHANGE&&!loading&&!dirty){dirty=true;caption();}
            return;
        }
        if(job.valid())return;
        if(id==Reload){
            if(!dirty||MessageBoxW(window,L"Discard your unsaved changes and reload from disk?",L"Reload file",MB_YESNO|MB_ICONQUESTION)==IDYES)
                choose(dir,file.filename().wstring());
            return;
        }
        if(id==Folder){ShellExecuteW(window,L"open",dir.c_str(),nullptr,nullptr,SW_SHOWNORMAL);return;}
        if(id==Stop){report(apply(utf8(dir.filename().wstring()),{}));return;}
        if(id==Save){store();return;}
        if(id==Project||id==FileList){
            if(event!=CBN_SELCHANGE)return;
            if(!store()){select(projects,dir.filename().wstring());select(files,file.filename().wstring());return;}
            if(id==Project)choose(root/text(projects));else showFile(dir/text(files));
            return;
        }
        if((id==NewCpp||id==NewLua)&&store()){choose(create(root,id==NewCpp));return;}
        if((id!=Run&&id!=InstallLocal)||!store())return;
        installing=id==InstallLocal;
        if(fs::exists(dir/"plugin.cpp")&&(!approved||installing)){
            if(MessageBoxW(window,installing?
               L"This C++ plugin will run with your Windows permissions when YadaMusic starts. Install this build locally?":
               L"C++ plugins run with your Windows permissions and can crash the player. Preview this trusted project?",
               L"Local C++ plugin",MB_YESNO|MB_DEFBUTTON2|MB_ICONWARNING)!=IDYES)return;
            approved=true;
        }
        report(L"Building   "+dir.filename().wstring()+L" …");
        job=std::async(std::launch::async,[path=dir]{return compile(path);});
        busy(true);SetTimer(window,1,100,nullptr);
    }
    void finish(){
        if(!job.valid()||job.wait_for(std::chrono::seconds(0))!=std::future_status::ready)return;
        KillTimer(window,1);busy(false);
        auto built=job.get();
        if(built.entry.active()){
            load(built);
            if(installing)install(built,dir);
            auto id=built.entry.installed.id;
            built.log+=L"\r\n"+apply(id,std::move(built.entry));
        }
        report(built.log);
    }
};
LRESULT CALLBACK proc(HWND h,UINT m,WPARAM w,LPARAM l){
    auto p=reinterpret_cast<Studio*>(GetWindowLongPtrW(h,GWLP_USERDATA));
    if(m==WM_NCCREATE){
        p=static_cast<Studio*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        p->window=h;SetWindowLongPtrW(h,GWLP_USERDATA,LONG_PTR(p));
    }
    if(!p)return DefWindowProcW(h,m,w,l);
    try{
        switch(m){
        case WM_GETMINMAXINFO:reinterpret_cast<MINMAXINFO*>(l)->ptMinTrackSize={p->px(640),p->px(460)};return 0;
        case WM_SIZE:if(p->editor)p->layout();return 0;
        case WM_NOTIFY:if(reinterpret_cast<NMHDR*>(l)->code==EN_SELCHANGE)p->caret();return 0;
        case WM_COMMAND:p->command(LOWORD(w),HIWORD(w));return 0;
        case WM_TIMER:p->finish();return 0;
        case WM_CLOSE:
            if(p->job.valid()){p->report(L"Please wait for this build to finish.");return 0;}
            if(p->dirty){
                int choice=MessageBoxW(h,L"Save changes before closing?",L"Plugin Studio",MB_YESNOCANCEL);
                if(choice==IDCANCEL||(choice==IDYES&&!p->store()))return 0;
            }
            DestroyWindow(h);return 0;
        case WM_NCDESTROY:SetWindowLongPtrW(h,GWLP_USERDATA,0);delete p;break;
        }
    }catch(const std::exception& error){p->report(wide(error.what()));return 0;}
    return DefWindowProcW(h,m,w,l);
}
}
void open(HWND owner,const fs::path& root,const Package* source,Apply apply){
    static HMODULE rich=LoadLibraryExW(L"Msftedit.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(!rich)throw std::runtime_error("RichEdit unavailable");
    WNDCLASSW cls{};cls.lpfnWndProc=proc;cls.hInstance=GetModuleHandleW(nullptr);
    cls.hCursor=LoadCursorW(nullptr,IDC_ARROW);cls.hbrBackground=GetSysColorBrush(COLOR_BTNFACE);cls.lpszClassName=windowClass;
    RegisterClassW(&cls);
    for(HWND h=FindWindowExW(nullptr,nullptr,windowClass,nullptr);h;h=FindWindowExW(nullptr,h,windowClass,nullptr)){
        if(GetWindow(h,GW_OWNER)!=owner)continue;
        auto p=reinterpret_cast<Studio*>(GetWindowLongPtrW(h,GWLP_USERDATA));
        if(source&&!p->job.valid()&&p->store())p->choose(source->id.starts_with("dev-")&&fs::exists(root/source->id/"plugin.json")?root/source->id:create(root,false,source));
        ShowWindow(h,SW_RESTORE);SetForegroundWindow(h);return;
    }
    fs::create_directories(root);
    fs::path path;
    if(source)path=source->id.starts_with("dev-")&&fs::exists(root/source->id/"plugin.json")?root/source->id:create(root,false,source);
    else{
        for(auto& entry:fs::directory_iterator(root)){
            auto dir=entry.path();
            if(dir.filename().wstring().starts_with(L"dev-")&&fs::is_regular_file(dir/"plugin.json")&&
               !(GetFileAttributesW(dir.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)){path=dir;break;}
        }
        if(path.empty())path=create(root,false);
    }
    auto p=new Studio;
    p->root=root;p->apply=std::move(apply);p->dpi=GetDpiForWindow(owner);
    HWND h=CreateWindowExW(0,windowClass,L"Yada Plugin Studio",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,
        CW_USEDEFAULT,CW_USEDEFAULT,p->px(940),p->px(680),owner,nullptr,cls.hInstance,p);
    if(!h)throw std::runtime_error("Could not create Plugin Studio window.");
    try{p->controls();p->layout();p->choose(path);}
    catch(...){DestroyWindow(h);throw;}
    if(IsWindowVisible(owner)){ShowWindow(h,SW_SHOW);SetFocus(p->editor);}
}
}
