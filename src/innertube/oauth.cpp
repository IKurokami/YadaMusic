#include <winsock2.h>
#include <ws2tcpip.h>
#include "innertube/google.h"
#include <bcrypt.h>
#include <shellapi.h>
#include <wincrypt.h>

namespace pm::yt::oauth {
namespace {
Str base64(std::span<const UCHAR> bytes){
    DWORD flags=CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,n=0;
    if(!CryptBinaryToStringW(bytes.data(),DWORD(bytes.size()),flags,nullptr,&n))throw std::runtime_error("Base64 conversion failed");
    Str s(n,0);
    if(!CryptBinaryToStringW(bytes.data(),DWORD(bytes.size()),flags,s.data(),&n))throw std::runtime_error("Base64 conversion failed");
    s.resize(n);
    while(!s.empty()&&s.back()==L'=')s.pop_back();
    std::ranges::replace(s,L'+',L'-');std::ranges::replace(s,L'/',L'_');return s;
}
Str nonce(){
    std::array<UCHAR,32> bytes;
    if(BCryptGenRandom(nullptr,bytes.data(),ULONG(bytes.size()),BCRYPT_USE_SYSTEM_PREFERRED_RNG)<0)
        throw std::runtime_error("Secure randomness unavailable");
    auto value=base64(bytes);SecureZeroMemory(bytes.data(),bytes.size());return value;
}
Str decode(std::string_view s){
    auto hex=[](char c){
        if(c>='0'&&c<='9')return c-'0';
        if(c>='a'&&c<='f')return c-'a'+10;
        if(c>='A'&&c<='F')return c-'A'+10;
        return -1;
    };
    Str out;
    for(size_t i=0;i<s.size();i++){
        unsigned char c=s[i];
        if(c=='%'){
            if(i+2>=s.size())return {};
            int a=hex(s[i+1]),b=hex(s[i+2]);if(a<0||b<0)return {};
            c=static_cast<unsigned char>(a*16+b);i+=2;
        }
        if(c<33||c>126)return {};
        out+=wchar_t(c);
    }
    return out;
}
struct Socket {
    SOCKET value=INVALID_SOCKET;
    explicit Socket(SOCKET s):value(s){}
    Socket(const Socket&)=delete;
    operator SOCKET()const{return value;}
    ~Socket(){if(value!=INVALID_SOCKET)closesocket(value);}
};
struct Winsock {
    Winsock(){
        WSADATA info{};
        if(WSAStartup(MAKEWORD(2,2),&info)!=0)throw std::runtime_error("Windows networking unavailable");
    }
    ~Winsock(){WSACleanup();}
};
bool readable(SOCKET socket){
    WSAPOLLFD fd{socket,POLLRDNORM,0};
    int r=WSAPoll(&fd,1,110);
    if(r==SOCKET_ERROR)throw std::runtime_error("Could not read the sign-in response");
    return r>0;
}
}
Str challenge(std::string_view verifier){
    BCRYPT_ALG_HANDLE sha{};
    if(BCryptOpenAlgorithmProvider(&sha,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0)
        throw std::runtime_error("Windows cryptography is unavailable");
    std::array<UCHAR,32> digest;
    auto hr=BCryptHash(sha,nullptr,0,(PUCHAR)verifier.data(),ULONG(verifier.size()),digest.data(),ULONG(digest.size()));
    BCryptCloseAlgorithmProvider(sha,0);
    if(hr<0)throw std::runtime_error("PKCE failed");
    return base64(digest);
}
Redirect redirect(std::string_view message,View authority,View expected){
    if(!message.starts_with("GET /?")||message.size()>16384||expected.empty()||
       message.find('\0')!=std::string_view::npos)return {};
    auto head=message.find("\r\n\r\n");
    if(head==std::string_view::npos)return {};
    message=message.substr(0,head+2);
    auto line=message.find("\r\n");
    if(line<16||!message.substr(0,line).ends_with(" HTTP/1.1"))return {};
    auto query=message.substr(6,line-15);
    bool host=false;
    for(auto i=line+2;i<message.size();){
        auto next=message.find("\r\n",i);
        if(next==std::string_view::npos)return {};
        auto field=message.substr(i,next-i);i=next+2;
        if(field.size()>=5&&_strnicmp(field.data(),"Host:",5)==0){
            if(host)return {};
            field.remove_prefix(5);while(!field.empty()&&(field.front()==' '||field.front()=='\t'))field.remove_prefix(1);
            if(field!=utf8(authority))return {};
            host=true;
        }
    }
    if(!host)return {};
    Str code;
    bool state=false,denied=false,haveCode=false;
    while(!query.empty()){
        auto amp=query.find('&');auto pair=query.substr(0,amp);
        if(pair.starts_with("state=")){
            if(state||decode(pair.substr(6))!=expected)return {};
            state=true;
        }else if(pair.starts_with("code=")){
            if(haveCode)return {};
            haveCode=true;code=decode(pair.substr(5));
        }else if(pair.starts_with("error="))denied=true;
        if(amp==std::string_view::npos)break;
        query.remove_prefix(amp+1);
    }
    if(!state||haveCode==denied||code.size()>2048)return {};
    return {code,denied};
}
Json authorize(View client,View secret,bool edit,Stop stop){
    Winsock wsa;
    Socket server(WSASocketW(AF_INET,SOCK_STREAM,IPPROTO_TCP,nullptr,0,WSA_FLAG_NO_HANDLE_INHERIT));
    BOOL exclusive=TRUE;
    sockaddr_in address{};address.sin_family=AF_INET;address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    int size=sizeof(address);
    if(server==INVALID_SOCKET||setsockopt(server,SOL_SOCKET,SO_EXCLUSIVEADDRUSE,(const char*)&exclusive,sizeof(exclusive))
        ||bind(server,(sockaddr*)&address,sizeof(address))||getsockname(server,(sockaddr*)&address,&size)||listen(server,4))
        throw std::runtime_error("Could not open a local sign-in callback");
    Str host=std::format(L"127.0.0.1:{}",ntohs(address.sin_port));
    Str redirectUri=L"http://"+host+L"/";
    Str state=nonce(),verifier=nonce();
    Str scope=edit?L"https://www.googleapis.com/auth/youtube.force-ssl":L"https://www.googleapis.com/auth/youtube.readonly";
    Str url=L"https://accounts.google.com/o/oauth2/v2/auth?response_type=code&access_type=offline&prompt=select_account%20consent"
        L"&code_challenge_method=S256&code_challenge="+challenge(utf8(verifier))+L"&state="+state+
        L"&client_id="+urlEncode(client)+L"&scope="+urlEncode(L"openid profile "+scope)+L"&redirect_uri="+urlEncode(redirectUri);
    if(stop.stop_requested())throw std::runtime_error("Sign-in cancelled");
    if(reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr,L"open",url.c_str(),nullptr,nullptr,SW_SHOWNORMAL))<=32)
        throw std::runtime_error("Choose a default browser for Google sign-in");
    auto deadline=now()+180;
    while(now()<deadline&&!stop.stop_requested()){
        if(!readable(server))continue;
        Socket peer(accept(server,nullptr,nullptr));if(peer==INVALID_SOCKET)continue;
        auto end=now()+1.5;
        std::string data;
        while(!stop.stop_requested()&&now()<end&&data.size()<=16384){
            if(!readable(peer))continue;
            char buf[2048];int n=recv(peer,buf,sizeof(buf),0);if(n<=0)break;
            data.append(buf,n);
            if(data.contains("\r\n\r\n"))break;
        }
        auto answer=redirect(data,host,state);
        bool valid=answer.denied||!answer.code.empty();
        std::string response=valid?"HTTP/1.1 200 OK\r\n":"HTTP/1.1 400 Bad Request\r\n";
        response+="Content-Type: text/plain; charset=utf-8\r\nCache-Control: no-store\r\nContent-Security-Policy: default-src 'none'\r\n"
            "Referrer-Policy: no-referrer\r\nConnection: close\r\n\r\n";
        response+=valid?"Return to Pixel Music. You can close this tab.":"Invalid sign-in response.";
        send(peer,response.data(),int(response.size()),0);
        SecureZeroMemory(data.data(),data.size());
        if(!valid)continue;
        if(answer.denied)throw std::runtime_error("Google sign-in cancelled");
        Str form=L"grant_type=authorization_code&code="+urlEncode(answer.code)+L"&client_id="+urlEncode(client)+
            L"&redirect_uri="+urlEncode(redirectUri)+L"&code_verifier="+verifier;
        if(!secret.empty())form+=L"&client_secret="+urlEncode(secret);
        auto r=request(L"https://oauth2.googleapis.com/token",L"POST",L"Content-Type: application/x-www-form-urlencoded\r\n",
            utf8(form),65536,stop);
        SecureZeroMemory(form.data(),form.size()*2);SecureZeroMemory(verifier.data(),verifier.size()*2);
        if(r.status!=200)throw std::runtime_error("Google did not accept the desktop client or code");
        auto token=parse(r.data);
        SecureZeroMemory(r.data.data(),r.data.size());
        auto granted=L" "+str(token,"scope")+L" ";
        if(!granted.contains(L" "+scope+L" ")||!granted.contains(L" openid "))
            throw std::runtime_error("The selected Google permissions were not granted");
        return token;
    }
    throw std::runtime_error(stop.stop_requested()?"Sign-in cancelled":"Google sign-in timed out");
}
}
