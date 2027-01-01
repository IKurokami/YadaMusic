// SPDX-License-Identifier: GPL-3.0-only
#include "plugins/studio.h"
#include "ui/studio_syntax.h"
#include "ui/studio_icons.h"
#include <shlwapi.h>
#include <commctrl.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <uxtheme.h>
#include <future>
#include <objidl.h>
#include <gdiplus.h>
#pragma comment(lib,"gdiplus.lib")
#pragma comment(lib,"uxtheme.lib")

namespace pm::plugins::studio {
namespace {
constexpr wchar_t windowClass[]=L"YadaMusic.PluginStudio";
enum Tool {Project=101,FileList,NewLua,NewCpp,Folder,Reload,Save,Run,Stop,Editor,Output,Position,InstallLocal,
    NewProject,More,Tree,Console,Find,Query,Previous,Next,CloseFind,CloseOutput,FilesMenu,Tab=200,ProjectItem=1000};
constexpr COLORREF paper=RGB(32,36,44),rail=RGB(27,30,37),bar=RGB(24,27,33),
    rule=RGB(48,54,65),hot=RGB(48,55,68),selected=RGB(45,60,82);
struct Studio {
    HWND window{},editor{},log{},files{},status{},query{},hover{},tips{};
    ULONG_PTR graphicsToken{};
    ComPtr<IStream> iconStream;
    std::unique_ptr<Gdiplus::Bitmap> iconSheet;
    HFONT font{},mono{},captionFont{},bold{};
    HBRUSH background=CreateSolidBrush(rail),field=CreateSolidBrush(paper);
    ComPtr<ITextDocument> document;
    fs::path root,dir,file;
    std::vector<Str> names;
    struct Location {CHARRANGE selection{};POINT scroll{};};
    std::map<fs::path,Location> locations;
    std::string baseline;
    Apply apply;
    std::future<Build> job;
    int dpi=96,current{},line{},side{},top{},bottom{},foot{};
    bool loading{},dirty{},approved{},installing{},tree=true,console{},finding{},noMatch{},formatting{},building{};
    void releaseFonts(){for(auto f:{font,mono,captionFont,bold})if(f)DeleteObject(f);}
    ~Studio(){
        releaseFonts();DeleteObject(background);DeleteObject(field);
        iconSheet.reset();
        if(graphicsToken)Gdiplus::GdiplusShutdown(graphicsToken);
    }
    int px(int n)const{return MulDiv(n,dpi,96);}
    HWND control(int id)const{return GetDlgItem(window,id);}
    void invalidate(HWND h){if(h)InvalidateRect(h,nullptr,FALSE);}
    void caption(){
        auto title=(dirty?L"* ":L"")+file.filename().wstring()+L"   —   "+dir.filename().wstring()+L"   —   Yada Plugin Studio";
        SetWindowTextW(window,title.c_str());
        if(auto active=control(Tab+current))invalidate(active);
        invalidate(files);
    }
    void report(Str value,bool reveal=true){
        SetWindowTextW(log,value.c_str());
        if(reveal&&!console){console=true;layout();invalidate(control(Console));}
    }
    void caret(){
        DWORD index{};
        SendMessageW(editor,EM_GETSEL,WPARAM(&index),0);
        int row=int(SendMessageW(editor,EM_LINEFROMCHAR,index,0));
        auto col=index-SendMessageW(editor,EM_LINEINDEX,row,0);
        auto s=std::format(L"Ln {}, Col {}      Spaces: 4      UTF-8      {}",row+1,col+1,studioIcons::language(file.filename().wstring()));
        SetWindowTextW(status,s.c_str());
        if(row!=line){line=row;invalidate(window);}
    }
    void refresh(){
        if(loading||formatting||!editor)return;
        invalidate(window);
        SetTimer(window,2,55,nullptr);
    }
    void colorize(){
        KillTimer(window,2);
        if(loading||formatting||file.empty())return;
        formatting=true;
        highlight(editor,document.Get(),studioIcons::language(file.filename().wstring()));
        formatting=false;
        invalidate(window);
    }
    static Str text(HWND h){
        Str value(size_t(GetWindowTextLengthW(h))+1,0);
        auto n=GetWindowTextW(h,value.data(),int(value.size()));value.resize(size_t(n));return value;
    }
    void search(bool back,bool incremental=false){
        auto needle=text(query);
        CHARRANGE pos{};SendMessageW(editor,EM_EXGETSEL,0,LPARAM(&pos));
        FINDTEXTEXW ft{{back||incremental?pos.cpMin:pos.cpMax,back?0:-1},needle.data(),{}};
        auto match=[&]{return SendMessageW(editor,EM_FINDTEXTEXW,back?0:FR_DOWN,LPARAM(&ft))>=0;};
        noMatch=false;
        if(!needle.empty()){
            if(!match()){
                ft.chrg.cpMin=back?GetWindowTextLengthW(editor):0;
                noMatch=!match();
            }
            if(!noMatch){
                SendMessageW(editor,EM_EXSETSEL,0,LPARAM(&ft.chrgText));
                SendMessageW(editor,EM_SCROLLCARET,0,0);
                refresh();
            }
        }
        invalidate(query);invalidate(window);
    }
    static LRESULT CALLBACK keys(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR data){
        auto& s=*reinterpret_cast<Studio*>(data);
        int id=GetDlgCtrlID(h);
        bool ctrl=GetKeyState(VK_CONTROL)<0,shift=GetKeyState(VK_SHIFT)<0;
        if(m==WM_KEYDOWN){
            int cmd=0;
            if(ctrl)switch(w){
                case 'S':cmd=Save;break;case 'F':cmd=Find;break;case 'B':cmd=Tree;break;
                case 'J':cmd=Console;break;case 'P':cmd=FilesMenu;break;
                case VK_TAB:if(!s.names.empty())cmd=Tab+(s.current+(shift?-1:1)+int(s.names.size()))%int(s.names.size());break;
            }
            if(w==VK_F5)cmd=ctrl?Stop:Run;
            if(w==VK_F3||(id==Query&&w==VK_RETURN))cmd=shift?Previous:Next;
            if(w==VK_ESCAPE&&s.finding)cmd=CloseFind;
            if(w==VK_ESCAPE&&!cmd){SetFocus(s.editor);return 0;}
            if(cmd){
                if(!(l&(1LL<<30))||cmd==Previous||cmd==Next)SendMessageW(s.window,WM_COMMAND,cmd,0);
                return 0;
            }
            if(w==VK_TAB&&id!=Editor){
                auto next=GetNextDlgTabItem(s.window,h,shift);
                if(next)SetFocus(next);
                return 0;
            }
        }
        if(m==WM_CHAR){
            if(w==19||w==6||w==2||w==10||w==16||w==27||(w==13&&id==Query))return 0;
            if(w==9){
                if(id==Editor&&!ctrl&&!s.building)SendMessageW(h,EM_REPLACESEL,TRUE,LPARAM(L"    "));
                return 0;
            }
        }
        if(id==Editor&&m==WM_PASTE)return SendMessageW(h,EM_PASTESPECIAL,CF_UNICODETEXT,0);
        if(m==WM_MOUSEMOVE&&h!=s.hover&&id!=Editor&&id!=Output&&id!=Query&&id!=FileList){
            TRACKMOUSEEVENT evt{sizeof(evt),TME_LEAVE,h,0};TrackMouseEvent(&evt);
            s.hover=h;s.invalidate(h);
        }
        if(m==WM_MOUSELEAVE&&s.hover==h){s.hover=nullptr;s.invalidate(h);}
        if(m==WM_NCDESTROY)RemoveWindowSubclass(h,keys,1);
        auto result=DefSubclassProc(h,m,w,l);
        if(id==Editor&&(m==WM_MOUSEWHEEL||m==WM_VSCROLL))s.refresh();
        return result;
    }
    HWND make(int id,const wchar_t* cls,const wchar_t* label,DWORD style){
        auto h=CreateWindowExW(0,cls,label,WS_CHILD|WS_TABSTOP|style,0,0,0,0,window,HMENU(INT_PTR(id)),GetModuleHandleW(nullptr),nullptr);
        if(!h)throw std::runtime_error("Unable to create Studio controls");
        SetWindowSubclass(h,keys,1,DWORD_PTR(this));
        SetWindowTheme(h,L"DarkMode_Explorer",nullptr);
        return h;
    }
    void button(int id,const wchar_t* label){
        auto h=make(id,L"BUTTON",label,BS_OWNERDRAW);
        if(!tips||id>=Tab)return;
        TOOLINFOW info{sizeof(info)};
        info.uFlags=TTF_IDISHWND|TTF_SUBCLASS;
        info.hwnd=window;info.uId=UINT_PTR(h);info.lpszText=const_cast<wchar_t*>(label);
        SendMessageW(tips,TTM_ADDTOOLW,0,LPARAM(&info));
    }
    void fonts(){
        // A substituted GDI family may silently resolve to Arial, even if its
        // registry entry exists. Check the mapped face before accepting it.
        auto dc=GetDC(window);
        auto face=[&](std::initializer_list<const wchar_t*> families,int height,int weight=FW_NORMAL){
            HFONT fallback{};
            for(auto family:families){
                auto f=CreateFontW(-px(height),0,0,0,weight,0,0,0,DEFAULT_CHARSET,OUT_TT_PRECIS,
                    CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,family);
                if(!f)continue;
                wchar_t actual[LF_FACESIZE]{};
                auto original=SelectObject(dc,f);
                GetTextFaceW(dc,LF_FACESIZE,actual);
                SelectObject(dc,original);
                if(fallback)DeleteObject(fallback);
                if(!_wcsicmp(family,actual))return f;
                fallback=f;
            }
            return fallback;
        };
        auto old=std::array{font,mono,captionFont,bold};
        const auto ui={L"Segoe UI Variable Text",L"Segoe UI",L"Tahoma"};
        font=face(ui,14);captionFont=face(ui,13);bold=face(ui,14,FW_SEMIBOLD);
        mono=face({L"Cascadia Mono",L"Consolas",L"Courier New"},16);
        ReleaseDC(window,dc);
        SendMessageW(files,LB_SETITEMHEIGHT,0,px(29));
        SendMessageW(query,WM_SETFONT,WPARAM(font),TRUE);
        SendMessageW(status,WM_SETFONT,WPARAM(captionFont),TRUE);
        for(HWND h:{editor,log}){
            SendMessageW(h,WM_SETFONT,WPARAM(mono),TRUE);
            SendMessageW(h,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(px(h==editor?4:16),px(10)));
        }
        for(auto f:old)if(f)DeleteObject(f);
    }
    void controls(){
        Gdiplus::GdiplusStartupInput startup;
        if(Gdiplus::GdiplusStartup(&graphicsToken,&startup,nullptr)!=Gdiplus::Ok)
            throw std::runtime_error("Unable to initialize Studio graphics.");
        auto png=studioIcons::png();
        if(!png.empty()){
            iconStream.Attach(SHCreateMemStream(reinterpret_cast<const BYTE*>(png.data()),UINT(png.size())));
            if(iconStream)iconSheet.reset(Gdiplus::Bitmap::FromStream(iconStream.Get()));
            if(iconSheet&&(iconSheet->GetWidth()!=studioIcons::columns*studioIcons::cell||
                           iconSheet->GetHeight()!=studioIcons::rows*studioIcons::cell))iconSheet.reset();
        }
        dpi=GetDpiForWindow(window);
        BOOL dark=TRUE;DwmSetWindowAttribute(window,20,&dark,sizeof(dark));
        DwmSetWindowAttribute(window,35,&bar,sizeof(bar));
        tips=CreateWindowExW(WS_EX_TOPMOST,TOOLTIPS_CLASSW,nullptr,WS_POPUP|TTS_ALWAYSTIP|TTS_NOPREFIX,
            0,0,0,0,window,nullptr,GetModuleHandleW(nullptr),nullptr);
        button(Project,L"Switch project");button(NewProject,L"New project");
        files=make(FileList,L"LISTBOX",L"Project files",LBS_NOTIFY|LBS_OWNERDRAWFIXED|LBS_HASSTRINGS|LBS_NOINTEGRALHEIGHT|WS_VSCROLL);
        button(Find,L"Find in file  (Ctrl+F)");button(Save,L"Save  (Ctrl+S)");button(Run,L"Build and run  (F5)");button(Stop,L"Stop  (Ctrl+F5)");button(More,L"More actions");
        query=make(Query,L"EDIT",L"",ES_AUTOHSCROLL);
        SendMessageW(query,EM_SETCUEBANNER,TRUE,LPARAM(L"Find in file"));
        button(Previous,L"Previous match  (Shift+F3)");button(Next,L"Next match  (F3)");button(CloseFind,L"Close search  (Esc)");
        auto editStyle=WS_VSCROLL|WS_HSCROLL|ES_MULTILINE|ES_AUTOHSCROLL|ES_AUTOVSCROLL|ES_NOHIDESEL;
        editor=make(Editor,MSFTEDIT_CLASS,L"",editStyle);
        log=make(Output,MSFTEDIT_CLASS,L"",WS_VSCROLL|ES_MULTILINE|ES_AUTOVSCROLL|ES_READONLY);
        button(CloseOutput,L"Hide output");button(Tree,L"Project panel  (Ctrl+B)");button(Console,L"Output  (Ctrl+J)");
        status=make(Position,L"STATIC",L"",SS_CENTERIMAGE|SS_RIGHT|SS_NOPREFIX);
        for(HWND h:{editor,log}){
            if(h==log)SendMessageW(h,EM_SETTEXTMODE,TM_PLAINTEXT,0);
            SendMessageW(h,EM_EXLIMITTEXT,0,262144);
            SendMessageW(h,EM_SETBKGNDCOLOR,0,h==editor?paper:rail);
        }
        fonts();
        for(HWND h:{editor,log}){
            CHARFORMAT2W style{};style.cbSize=sizeof(style);style.dwMask=CFM_COLOR;
            style.crTextColor=h==editor?ink:muted;
            SendMessageW(h,EM_SETCHARFORMAT,SCF_ALL,LPARAM(&style));
        }
        ComPtr<IUnknown> ole;
        if(SendMessageW(editor,EM_GETOLEINTERFACE,0,LPARAM(ole.GetAddressOf())))ole.As(&document);
        SendMessageW(editor,EM_SETEVENTMASK,0,ENM_CHANGE|ENM_SELCHANGE|ENM_SCROLL);
    }
    void layout(){
        RECT area{};GetClientRect(window,&area);
        if(!area.right||!area.bottom)return;
        const int w=MulDiv(area.right,96,dpi),h=MulDiv(area.bottom,96,dpi);
        side=tree?std::clamp(w/5,174,240):0;
        top=finding?91:54;foot=h-28;
        bottom=foot-(console?std::clamp(h/4,122,235):0);
        auto place=[&](int id,int x,int y,int width,int height,bool show=true){
            auto hnd=control(id);
            if(!show){ShowWindow(hnd,SW_HIDE);return;}
            SetWindowPos(hnd,nullptr,px(x),px(y),std::max(1,px(x+width)-px(x)),std::max(1,px(y+height)-px(y)),
                SWP_NOZORDER|SWP_NOACTIVATE|SWP_SHOWWINDOW);
        };
        place(Project,0,0,side-37,40,tree);
        place(NewProject,side-37,0,36,40,tree);
        place(FileList,6,49,side-13,foot-50,tree);
        const int right=w-224;
        const int space=right-side-2;
        const int count=std::max(1,std::min(int(names.size()),space/132));
        const int first=std::clamp(current-count+1,0,std::max(0,int(names.size())-count));
        int tw=std::min(162,space/count);
        for(int i=0;i<int(names.size());++i)
            place(Tab+i,side+(i-first)*tw,0,tw,41,i>=first&&i<first+count);
        place(Find,right,0,36,40);place(Save,right+36,0,36,40);
        place(Run,right+75,0,78,40);place(Stop,right+153,0,34,40);place(More,w-37,0,36,40);
        place(Query,side+16,50,w-side-195,21,finding);
        place(Previous,w-112,41,34,36,finding);place(Next,w-78,41,34,36,finding);place(CloseFind,w-44,41,36,36,finding);
        place(Editor,side+55,top,w-side-55,bottom-top-6);
        place(Output,side,bottom+34,w-side,foot-bottom-38,console);
        place(CloseOutput,w-40,bottom+2,34,29,console);
        place(Tree,4,foot+1,89,27);place(Console,94,foot+1,89,27);place(Position,186,foot+1,w-198,27);
        invalidate(window);refresh();
    }
    static void fill(HDC dc,RECT r,COLORREF color){
        SetDCBrushColor(dc,color);FillRect(dc,&r,HBRUSH(GetStockObject(DC_BRUSH)));
    }
    void draw(HDC dc,RECT r,View s,HFONT face,COLORREF color,UINT align=DT_LEFT){
        if(face!=mono){
            namespace gp=Gdiplus;
            gp::Graphics graphics(dc);
            gp::Font type(dc,face);
            if(type.GetLastStatus()==gp::Ok){
                graphics.SetTextRenderingHint(gp::TextRenderingHintAntiAliasGridFit);
                gp::StringFormat format(gp::StringFormat::GenericTypographic());
                format.SetFormatFlags(gp::StringFormatFlagsNoWrap);
                format.SetAlignment(align==DT_CENTER?gp::StringAlignmentCenter:
                    align==DT_RIGHT?gp::StringAlignmentFar:gp::StringAlignmentNear);
                format.SetLineAlignment(gp::StringAlignmentCenter);
                format.SetTrimming(gp::StringTrimmingEllipsisCharacter);
                gp::SolidBrush brush(gp::Color(255,GetRValue(color),GetGValue(color),GetBValue(color)));
                gp::RectF area(float(r.left),float(r.top),float(r.right-r.left),float(r.bottom-r.top));
                if(graphics.DrawString(s.data(),int(s.size()),&type,area,&format,&brush)==gp::Ok)return;
            }
        }
        auto old=SelectObject(dc,face);
        SetBkMode(dc,TRANSPARENT);SetTextColor(dc,color);
        DrawTextW(dc,s.data(),int(s.size()),&r,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS|DT_NOPREFIX|align);
        SelectObject(dc,old);
    }
    bool materialIcon(HDC dc,RECT bounds,studioIcons::Icon index,int size=20)const{
        if(!iconSheet)return false;
        namespace gp=Gdiplus;
        constexpr int edge=studioIcons::cell;
        const int width=px(size);
        gp::Rect target((bounds.left+bounds.right-width)/2,(bounds.top+bounds.bottom-width)/2,width,width);
        gp::Graphics g(dc);
        g.SetInterpolationMode(gp::InterpolationModeHighQualityBicubic);
        g.SetPixelOffsetMode(gp::PixelOffsetModeHalf);
        return g.DrawImage(iconSheet.get(),target,index%studioIcons::columns*edge,index/studioIcons::columns*edge,
                           edge,edge,gp::UnitPixel)==gp::Ok;
    }
    // Keep native vector controls for actions not covered by the file theme.
    void icon(HDC dc,RECT bounds,int id,COLORREF color)const{
        if(id==Project&&materialIcon(dc,bounds,studioIcons::Project,22))return;
        if(id==Find&&materialIcon(dc,bounds,studioIcons::Search))return;
        if(id==Console&&materialIcon(dc,bounds,studioIcons::Console,18))return;
        if(id==Tree&&materialIcon(dc,bounds,tree?studioIcons::FolderOpen:studioIcons::Folder,18))return;
        namespace gp=Gdiplus;
        gp::Graphics g(dc);
        g.SetSmoothingMode(gp::SmoothingModeAntiAlias);
        const float scale=float(dpi)/96.f;
        g.TranslateTransform((bounds.left+bounds.right)*.5f-8*scale,(bounds.top+bounds.bottom)*.5f-8*scale);
        g.ScaleTransform(scale,scale);
        gp::Color tint(255,GetRValue(color),GetGValue(color),GetBValue(color));
        gp::SolidBrush brush(tint);
        gp::Pen pen(tint,1.4f);
        pen.SetLineJoin(gp::LineJoinRound);
        pen.SetStartCap(gp::LineCapRound);pen.SetEndCap(gp::LineCapRound);
        auto stroke=[&](std::initializer_list<gp::PointF> points){
            g.DrawLines(&pen,points.begin(),int(points.size()));
        };
        switch(id){
        case Project:
            stroke({{1,5},{1,3},{6,3},{8,5},{15,5},{15,13},{1,13},{1,5},{7,5}});break;
        case NewProject:
            stroke({{2,8},{14,8}});stroke({{8,2},{8,14}});break;
        case More:
            for(int x:{2,7,12})g.FillEllipse(&brush,float(x)-.25f,6.75f,2.5f,2.5f);
            break;
        case Find:
            g.DrawEllipse(&pen,2,2,9,9);stroke({{10,10},{14,14}});break;
        case Save:
            stroke({{2,2},{11,2},{14,5},{14,14},{2,14},{2,2}});
            stroke({{5,2},{5,6},{10,6},{10,2}});stroke({{5,14},{5,10},{11,10},{11,14}});break;
        case Run:{
            const gp::PointF triangle[]={{4,1.5f},{14,8},{4,14.5f}};
            g.FillPolygon(&brush,triangle,3);break;
        }
        case Stop:g.FillRectangle(&brush,3,3,10,10);break;
        case Previous:stroke({{4,10},{8,6},{12,10}});break;
        case Next:stroke({{4,6},{8,10},{12,6}});break;
        case Tree:
            g.DrawRectangle(&pen,1,2,14,12);stroke({{6,2},{6,14}});break;
        case Console:
            g.DrawRectangle(&pen,1,2,14,12);stroke({{4,6},{6,8},{4,10}});stroke({{8,10},{11,10}});break;
        case CloseFind:case CloseOutput:
            stroke({{4,4},{12,12}});stroke({{4,12},{12,4}});break;
        case FileList:g.FillEllipse(&brush,5,5,6,6);break;
        }
    }
    void fileLabel(HDC dc,RECT r,int i,bool active){
        auto& name=names[i];
        const RECT area{r.left,r.top,r.left+px(38),r.bottom};
        if(!materialIcon(dc,area,studioIcons::file(name)))icon(dc,area,Project,muted);
        r.left+=px(36);r.right-=px(8);
        if(active&&dirty){
            icon(dc,{r.right-px(14),r.top,r.right,r.bottom},FileList,blue);
            r.right-=px(15);
        }
        draw(dc,r,name,font,active?ink:muted);
    }
    void item(const DRAWITEMSTRUCT& it){
        auto r=it.rcItem;
        auto dc=it.hDC;
        int id=int(it.CtlID);
        bool down=it.itemState&ODS_SELECTED,over=hover==it.hwndItem;
        if(id==FileList){
            fill(dc,r,down?selected:rail);
            if(it.itemID<names.size())fileLabel(dc,r,int(it.itemID),down);
            return;
        }
        if(id>=Tab){
            int i=id-Tab;
            bool active=i==current;
            fill(dc,r,active?paper:over?hot:rail);
            fill(dc,{r.right-1,0,r.right,r.bottom},bar);
            if(active)fill(dc,{0,0,r.right,px(2)},blue);
            if(i<int(names.size()))fileLabel(dc,r,i,active);
        }else{
            bool panel=id==Tree||id==Console;
            auto bg=panel?bar:id==CloseOutput?rail:id==Previous||id==Next||id==CloseFind?paper:rail;
            fill(dc,r,bg);
            auto color=over?ink:muted;
            if(id==Run||over||down){
                RECT inside=r;InflateRect(&inside,-px(3),-px(panel?2:5));
                auto brush=CreateSolidBrush(down?selected:id==Run?(over?RGB(52,90,76):RGB(40,69,62)):hot);
                auto old=SelectObject(dc,brush);auto pen=SelectObject(dc,GetStockObject(NULL_PEN));
                RoundRect(dc,inside.left,inside.top,inside.right,inside.bottom,px(10),px(10));
                SelectObject(dc,pen);SelectObject(dc,old);DeleteObject(brush);
            }
            View label;
            switch(id){
            case Save:if(dirty)color=blue;break;
            case Run:label=building?L"Busy":L"Run";color=RGB(139,227,181);break;
            case Stop:if(over)color=coral;break;
            case Tree:label=L"Project";if(tree)color=blue;break;
            case Console:label=L"Output";if(console)color=blue;break;
            }
            if(it.itemState&ODS_DISABLED)color=RGB(103,116,130);
            if(id==Project||!label.empty()){
                auto left=px(id==Project?14:12);
                icon(dc,{left,r.top,left+px(17),r.bottom},id,color);
                r.left=left+px(24);
                if(id==Project){
                    icon(dc,{r.right-px(20),0,r.right,r.bottom},Next,muted);
                    r.right-=px(22);
                    draw(dc,r,dir.filename().wstring(),bold,ink);
                }else draw(dc,r,label,panel?captionFont:bold,color);
            }else icon(dc,r,id,color);
        }
        if((it.itemState&ODS_FOCUS)&&!(it.itemState&ODS_NOFOCUSRECT)){
            auto focus=it.rcItem;InflateRect(&focus,-3,-3);DrawFocusRect(dc,&focus);
        }
    }
    void paint(){
        PAINTSTRUCT ps{};auto dc=BeginPaint(window,&ps);
        RECT r{};GetClientRect(window,&r);
        int w=int(r.right),x=px(side),y=px(bottom),base=px(foot);
        fill(dc,r,paper);
        fill(dc,{0,0,w,px(40)},rail);
        fill(dc,{0,px(40),w,px(41)},bar);
        if(tree){
            fill(dc,{0,px(41),x,base},rail);
            fill(dc,{x-1,0,x,base},bar);
        }
        fill(dc,{0,base,w,r.bottom},bar);
        if(finding){
            fill(dc,{x,px(77),w,px(77)+1},rule);
            if(noMatch)draw(dc,{w-px(172),px(41),w-px(110),px(77)},L"No results",captionFont,coral);
        }
        if(console){
            fill(dc,{x,y,w,base},rail);
            fill(dc,{x,y,w,y+1},rule);
            draw(dc,{x+px(16),y,w-px(52),y+px(32)},building?L"Building…":L"Output",bold,ink);
        }
        if(editor){
            int first=int(SendMessageW(editor,EM_GETFIRSTVISIBLELINE,0,0));
            int count=int(SendMessageW(editor,EM_GETLINECOUNT,0,0));
            int clip=SaveDC(dc);IntersectClipRect(dc,x,px(top),x+px(54),y-px(6));
            for(int i=first;i<count;++i){
                auto index=SendMessageW(editor,EM_LINEINDEX,i,0);
                POINTL pos{};SendMessageW(editor,EM_POSFROMCHAR,WPARAM(&pos),index);
                int ty=px(top)+pos.y;
                if(index<0||ty>=y||i-first>r.bottom)break;
                draw(dc,{x,ty-px(1),x+px(45),ty+px(19)},std::to_wstring(i+1),mono,i==line?ink:RGB(100,112,132),DT_RIGHT);
            }
            RestoreDC(dc,clip);
        }
        EndPaint(window,&ps);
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
        auto value=text(editor);
        if(baseline.find("\r\n")==std::string::npos){
            if(value.find(L"\r\n")!=Str::npos)std::erase(value,L'\r');
            else std::ranges::replace(value,L'\r',L'\n');
        }
        auto bytes=utf8(value);
        if(bytes.size()>262144){report(L"File exceeds 256 KiB.");return false;}
        save(file,bytes);baseline=bytes;dirty=false;caption();invalidate(control(Save));return true;
    }
    void showFile(int index,std::optional<std::string> initial={}){
        const auto path=dir/names.at(index);
        auto bytes=initial?std::move(*initial):source(path);
        if(!file.empty()){
            auto& saved=locations[file];
            SendMessageW(editor,EM_EXGETSEL,0,LPARAM(&saved.selection));
            SendMessageW(editor,EM_GETSCROLLPOS,0,LPARAM(&saved.scroll));
        }
        current=index;file=path;baseline=bytes;loading=true;
        SendMessageW(files,LB_SETCURSEL,index,0);
        SendMessageW(editor,WM_SETREDRAW,FALSE,0);
        // Match the UTF-16 representation used by the native edit control.
        SETTEXTEX plain{ST_UNICODE,1200};
        SendMessageW(editor,EM_SETTEXTEX,WPARAM(&plain),LPARAM(wide(bytes).c_str()));
        // Give accents and descenders room at fractional display scales.
        PARAFORMAT2 paragraph{};
        paragraph.cbSize=sizeof(paragraph);
        paragraph.dwMask=PFM_LINESPACING;
        paragraph.bLineSpacingRule=5;
        paragraph.dyLineSpacing=24; // 1.2 lines, in twentieths.
        SendMessageW(editor,EM_SETSEL,0,-1);
        SendMessageW(editor,EM_SETPARAFORMAT,0,LPARAM(&paragraph));
        SendMessageW(editor,EM_EMPTYUNDOBUFFER,0,0);
        auto& saved=locations[file];
        SendMessageW(editor,EM_EXSETSEL,0,LPARAM(&saved.selection));
        SendMessageW(editor,EM_SETSCROLLPOS,0,LPARAM(&saved.scroll));
        SendMessageW(editor,WM_SETREDRAW,TRUE,0);
        loading=dirty=finding=noMatch=false;
        layout();caret();caption();colorize();
        RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_FRAME|RDW_ALLCHILDREN|RDW_UPDATENOW);
        SetFocus(editor);
    }
    void choose(const fs::path& path,Str preferred={}){
        std::vector<Str> list;
        for(auto& f:fs::directory_iterator(path)){
            auto name=f.path().filename();
            if(f.is_regular_file()&&editable(utf8(name.wstring()))&&!(GetFileAttributesW(f.path().c_str())&FILE_ATTRIBUTE_REPARSE_POINT))
                list.push_back(name.wstring());
        }
        if(list.empty()||list.size()>48)throw std::runtime_error("Expected 1 to 48 editable project files.");
        std::ranges::sort(list);
        auto main=std::ranges::find(list,fs::exists(path/"plugin.cpp")?L"plugin.cpp":L"main.lua");
        if(main!=list.end())std::rotate(list.begin(),main,main+1);
        auto found=std::ranges::find(list,preferred);
        int next=found==list.end()?0:int(found-list.begin());
        auto nextSource=source(path/list[next]);
        if(dir!=path){approved=false;console=false;report(L"Press F5 to build and run a preview.",false);}
        dir=path;
        SendMessageW(files,LB_RESETCONTENT,0,0);
        for(int i=0;i<int(names.size());++i)DestroyWindow(control(Tab+i));
        names=std::move(list);
        for(int i=0;i<int(names.size());++i){
            SendMessageW(files,LB_ADDSTRING,0,LPARAM(names[i].c_str()));
            button(Tab+i,names[i].c_str());
        }
        invalidate(control(Project));showFile(next,std::move(nextSource));
    }
    void menu(int id){
        std::vector<fs::path> projects;
        if(id==Project){
            for(auto& entry:fs::directory_iterator(root)){
                auto folder=entry.path();
                if(folder.filename().wstring().starts_with(L"dev-")&&fs::is_regular_file(folder/"plugin.json")&&
                   !(GetFileAttributesW(folder.c_str())&FILE_ATTRIBUTE_REPARSE_POINT))projects.push_back(folder);
            }
            std::ranges::sort(projects);
        }
        auto popup=CreatePopupMenu();
        auto add=[&](int cmd,const wchar_t* name,bool checked=false){
            AppendMenuW(popup,MF_STRING|(checked?MF_CHECKED:0),cmd,name);
        };
        auto divider=[&]{AppendMenuW(popup,MF_SEPARATOR,0,nullptr);};
        if(id==Project){
            for(int i=0;i<int(projects.size());++i)add(ProjectItem+i,projects[i].filename().c_str(),projects[i]==dir);
            divider();add(Folder,L"Open project folder");
        }else if(id==FilesMenu){
            for(int i=0;i<int(names.size());++i)add(Tab+i,names[i].c_str(),i==current);
        }else if(id==NewProject){
            add(NewLua,L"New Lua project");add(NewCpp,L"New C++ project");
        }else{
            add(Project,L"Switch project…");add(NewLua,L"New Lua project");add(NewCpp,L"New C++ project");
            add(Folder,L"Open project folder");divider();
            add(FilesMenu,L"Switch file\tCtrl+P");add(Find,L"Find in file\tCtrl+F");
            add(Save,L"Save\tCtrl+S");add(Reload,L"Reload from disk");divider();
            add(Run,L"Build and run\tF5");add(Stop,L"Stop\tCtrl+F5");add(InstallLocal,L"Install locally");
            divider();add(Tree,L"Project panel\tCtrl+B",tree);add(Console,L"Output\tCtrl+J",console);
        }
        RECT anchor{};GetWindowRect(control(id==FilesMenu?Tab+current:id==Project&&!tree?More:id),&anchor);
        bool right=id==More||(id==Project&&!tree);
        int cmd=TrackPopupMenu(popup,TPM_RETURNCMD|TPM_NONOTIFY|(right?TPM_RIGHTALIGN:0),
            right?anchor.right:anchor.left,anchor.bottom,0,window,nullptr);
        DestroyMenu(popup);
        if(cmd>=ProjectItem){if(store())choose(projects.at(cmd-ProjectItem));}
        else if(cmd)command(cmd,0);
    }
    void busy(bool state){
        building=state;
        for(int i:{Project,FileList,NewProject,More,Save,Run,Stop})EnableWindow(control(i),!state);
        for(int i=0;i<int(names.size());++i)EnableWindow(control(Tab+i),!state);
        SendMessageW(editor,EM_SETREADONLY,state,0);
        invalidate(window);invalidate(control(Run));
        if(!state)SetFocus(editor);
    }
    void command(int id,int event){
        if(id==Editor){
            if(loading||formatting)return;
            if(event==EN_CHANGE&&!dirty){dirty=true;caption();invalidate(control(Save));}
            if(event==EN_CHANGE||event==EN_VSCROLL)refresh();
            return;
        }
        if(id==Query){if(event==EN_CHANGE)search(false,true);return;}
        if(id==Tree||id==Console||id==CloseOutput){
            if(id==Tree)tree=!tree;else console=id!=CloseOutput&&!console;
            layout();invalidate(control(Tree));invalidate(control(Console));SetFocus(editor);return;
        }
        if(id==CloseFind){finding=false;layout();SetFocus(editor);return;}
        if(id==Find||id==Previous||id==Next){
            if(id==Find||text(query).empty()){
                finding=true;layout();
                CHARRANGE pos{};SendMessageW(editor,EM_EXGETSEL,0,LPARAM(&pos));
                if(pos.cpMax>pos.cpMin&&pos.cpMax-pos.cpMin<=256){
                    wchar_t term[257]{};
                    TEXTRANGEW selection{pos,term};
                    SendMessageW(editor,EM_GETTEXTRANGE,0,LPARAM(&selection));
                    if(!wcspbrk(term,L"\r\n"))SetWindowTextW(query,term);
                }
                SetFocus(query);SendMessageW(query,EM_SETSEL,0,-1);
            }else search(id==Previous);
            return;
        }
        if(job.valid())return;
        if(id==Project||id==More||id==NewProject||id==FilesMenu){menu(id);return;}
        if(id==FileList||id>=Tab){
            if(id==FileList&&event!=LBN_SELCHANGE)return;
            int index=id==FileList?int(SendMessageW(files,LB_GETCURSEL,0,0)):id-Tab;
            SendMessageW(files,LB_SETCURSEL,current,0);
            if(index==current){SetFocus(editor);return;}
            if(index>=0&&index<int(names.size())&&store())showFile(index);
            return;
        }
        if(id==Reload){
            if(!dirty||MessageBoxW(window,L"Discard your unsaved changes and reload from disk?",L"Reload file",MB_YESNO|MB_ICONQUESTION)==IDYES)
                choose(dir,file.filename().wstring());
            return;
        }
        if(id==Folder){ShellExecuteW(window,L"open",dir.c_str(),nullptr,nullptr,SW_SHOWNORMAL);return;}
        if(id==Stop){report(apply(utf8(dir.filename().wstring()),{}));SetFocus(editor);return;}
        if(id==Save){store();SetFocus(editor);return;}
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
        case WM_SIZE:if(p->status)p->layout();return 0;
        case WM_DPICHANGED:{
            p->dpi=HIWORD(w);
            auto r=reinterpret_cast<RECT*>(l);
            if(p->status){p->loading=true;p->fonts();p->loading=false;}
            SetWindowPos(h,nullptr,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER|SWP_NOACTIVATE);
            return 0;
        }
        case WM_ERASEBKGND:return 1;
        case WM_PAINT:p->paint();return 0;
        case WM_DRAWITEM:p->item(*reinterpret_cast<DRAWITEMSTRUCT*>(l));return TRUE;
        case WM_CTLCOLORLISTBOX:return LRESULT(p->background);
        case WM_CTLCOLOREDIT:
            if(HWND(l)==p->query){
                SetBkColor(HDC(w),paper);SetTextColor(HDC(w),p->noMatch?coral:ink);return LRESULT(p->field);
            }
            break;
        case WM_CTLCOLORSTATIC:
            if(HWND(l)==p->status){
                SetBkColor(HDC(w),bar);SetTextColor(HDC(w),muted);SetDCBrushColor(HDC(w),bar);
                return LRESULT(HBRUSH(GetStockObject(DC_BRUSH)));
            }
            break;
        case WM_NOTIFY:if(reinterpret_cast<NMHDR*>(l)->code==EN_SELCHANGE)p->caret();return 0;
        case WM_COMMAND:p->command(LOWORD(w),HIWORD(w));return 0;
        case WM_TIMER:if(w==2)p->colorize();else if(w==1)p->finish();return 0;
        case WM_CLOSE:
            if(p->job.valid()){p->report(L"Please wait for this build to finish.");return 0;}
            if(p->dirty){
                int choice=MessageBoxW(h,L"Save changes before closing?",L"Plugin Studio",MB_YESNOCANCEL);
                if(choice==IDCANCEL||(choice==IDYES&&!p->store()))return 0;
            }
            DestroyWindow(h);return 0;
        case WM_NCDESTROY:SetWindowLongPtrW(h,GWLP_USERDATA,0);delete p;break;
        }
    }catch(const std::exception& error){if(p->log)p->report(wide(error.what()));return 0;}
    return DefWindowProcW(h,m,w,l);
}
}
void open(HWND owner,const fs::path& root,const Package* source,Apply apply){
    static HMODULE rich=LoadLibraryExW(L"Msftedit.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(!rich)throw std::runtime_error("RichEdit unavailable");
    WNDCLASSW cls{};cls.lpfnWndProc=proc;cls.hInstance=GetModuleHandleW(nullptr);
    cls.hCursor=LoadCursorW(nullptr,IDC_ARROW);cls.lpszClassName=windowClass;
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
        CW_USEDEFAULT,CW_USEDEFAULT,p->px(1160),p->px(720),owner,nullptr,cls.hInstance,p);
    if(!h)throw std::runtime_error("Could not create Plugin Studio window.");
    try{p->controls();p->layout();p->choose(path);}
    catch(...){DestroyWindow(h);throw;}
    if(IsWindowVisible(owner)){ShowWindow(h,SW_SHOW);SetFocus(p->editor);}
}
}
