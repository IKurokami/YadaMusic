// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"
#include <richedit.h>
#include <tom.h>

namespace pm::plugins::studio {
inline constexpr COLORREF ink=RGB(218,224,235), muted=RGB(149,160,180), blue=RGB(130,180,255),
    green=RGB(153,207,150), gold=RGB(235,190,120), violet=RGB(201,157,247), coral=RGB(244,139,146);

// Use RichEdit offsets (one CR per paragraph). TOM ranges preserve the selection
// and avoid inserting formatting changes into the user's undo history.
inline void highlight(HWND editor,ITextDocument* doc,View lang){
    if(!doc)return;
    RECT area{};GetClientRect(editor,&area);
    auto start=SendMessageW(editor,EM_GETFIRSTVISIBLELINE,0,0);
    POINTL edge{area.right,area.bottom};
    auto last=SendMessageW(editor,EM_CHARFROMPOS,0,LPARAM(&edge));
    auto end=SendMessageW(editor,EM_LINEFROMCHAR,last,0);
    LONG first=LONG(SendMessageW(editor,EM_LINEINDEX,start,0));
    if(first<0)return;
    LONG stop=LONG(SendMessageW(editor,EM_LINEINDEX,end+1,0));
    if(stop<0)stop=GetWindowTextLengthW(editor);
    // Bound work even for a single minified file with no line breaks.
    stop=std::min(stop,first+16384);
    if(stop<=first)return;
    Str buffer(size_t(stop-first)+1,0);
    TEXTRANGEW tr{{first,stop},buffer.data()};
    auto size=SendMessageW(editor,EM_GETTEXTRANGE,0,LPARAM(&tr));
    if(size<=0)return;
    View code(buffer.data(),size_t(size));
    ComPtr<ITextRange> range;
    if(FAILED(doc->Range(first,first,&range)))return;
    LONG unused{};
    if(FAILED(doc->Freeze(&unused)))return;
    if(FAILED(doc->Undo(tomSuspend,&unused))){doc->Unfreeze(&unused);return;}
    auto paint=[&](size_t a,size_t b,COLORREF color){
        ComPtr<ITextFont> type;
        if(SUCCEEDED(range->SetRange(first+LONG(a),first+LONG(b)))&&SUCCEEDED(range->GetFont(&type)))
            type->SetForeColor(LONG(color));
    };
    paint(0,code.size(),ink);
    const bool lua=lang==L"Lua",json=lang==L"JSON",md=lang==L"Markdown";
    static constexpr View keywords[]={L"if",L"else",L"then",L"elseif",L"end",L"function",L"local",L"and",L"or",
        L"not",L"nil",L"in",L"do",L"until",L"repeat",L"for",L"while",L"return",L"true",L"false",L"null",
        L"break",L"continue",L"const",L"let",L"var",L"async",L"await",L"new",L"throw",L"try",L"catch",
        L"class",L"template",L"public",L"private",L"struct",L"auto",L"enum",L"switch",L"case",L"default",
        L"using",L"namespace",L"void",L"constexpr",L"static",L"bool",L"int",L"double",L"float",L"nullptr"};
    for(size_t i=0;i<code.size();){
        View tail=code.substr(i);
        wchar_t c=code[i];size_t j=i+1;
        COLORREF color=ink;
        if(md||tail.starts_with(lua?L"--":L"//")||(c==L'#'&&lang==L"C++")){
            j=std::min(code.size(),code.find_first_of(L"\r\n",i));
            color=c==L'#'?gold:md?ink:muted;
            if(j==i)++j;
        }else if(c==L'"'||c==L'\''||c==96){
            while(j<code.size()){
                auto ch=code[j++];
                if(ch==c||ch==L'\r'||ch==L'\n')break;
                if(ch==L'\\'&&j<code.size())++j;
            }
            auto next=code.find_first_not_of(L" \t",j);
            color=json&&next<code.size()&&code[next]==L':'?blue:green;
        }else if(iswalnum(c)||c==L'_'){
            while(j<code.size()&&(iswalnum(code[j])||code[j]==L'_'))++j;
            auto token=code.substr(i,j-i);
            if(iswdigit(c))color=gold;
            else if(std::ranges::find(keywords,token)!=std::end(keywords))color=violet;
            else if(j<code.size()&&code[j]==L'(')color=blue;
            else if(iswupper(c)||token==L"yada")color=gold;
        }
        if(color!=ink)paint(i,j,color);
        i=j;
    }
    doc->Undo(tomResume,&unused);
    doc->Unfreeze(&unused);
}
}
