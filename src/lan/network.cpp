// SPDX-License-Identifier: GPL-3.0-only
#include "lan/network.h"
#include <iphlpapi.h>
#include <charconv>
#include <cwctype>

namespace pm::lan {
namespace {
bool parseIP(View value,IN_ADDR& result){
    return value.size()<=15&&InetPtonW(AF_INET,Str(value).c_str(),&result)==1&&ipText(result)==value;
}
bool local(unsigned ip){
    return ip>>24==10||ip>>20==0xac1||ip>>16==0xc0a8||ip>>16==0xa9fe;
}
bool tailnet(unsigned ip){
    return ip>>22==0x191&&ip>>8!=0x646400&&ip>>8!=0x646464;
}
}
Str ipText(IN_ADDR ip){
    wchar_t address[INET_ADDRSTRLEN]{};
    return InetNtopW(AF_INET,&ip,address,INET_ADDRSTRLEN)?Str(address):Str{};
}
bool Network::accepts(View peer)const{
    IN_ADDR src{},dst{};
    if(!parseIP(address,src)||!parseIP(peer,dst))return false;
    unsigned a=ntohl(src.s_addr),b=ntohl(dst.s_addr);
    switch(link){
    case Link::Loopback:return a==0x7f000001&&a==b;
    // A Tailscale node typically has a /32. Look up the peer's route on
    // that adapter instead of requiring it to share the node's subnet.
    case Link::Tailscale:return tailnet(a)&&tailnet(b);
    case Link::Radmin:return a>>24==26&&b>>24==26;
    default:
        if(!local(a)||!local(b)||!prefix||prefix>32)return false;
        unsigned mask=UINT32_MAX<<(32-prefix);
        return (a&mask)==(b&mask)&&(prefix>30||((b&~mask)!=0&&(b&~mask)!=~mask));
    }
}
bool directRoute(const Network& net,IN_ADDR peer){
    if(!net.accepts(ipText(peer)))return false;
    if(net.link==Link::Loopback||ipText(peer)==net.address)return true;
    SOCKADDR_INET to{},from{},best{};
    to.Ipv4.sin_family=from.Ipv4.sin_family=AF_INET;
    to.Ipv4.sin_addr=peer;
    if(!parseIP(net.address,from.Ipv4.sin_addr))return false;
    MIB_IPFORWARD_ROW2 route{};
    // Never fall back from a virtual adapter to an Internet default route.
    return GetBestRoute2(nullptr,net.index,&from,&to,0,&route,&best)==NO_ERROR&&
        route.InterfaceIndex==net.index&&route.DestinationPrefix.PrefixLength>0&&
        (net.link!=Link::Lan||route.NextHop.Ipv4.sin_addr.s_addr==INADDR_ANY);
}
std::vector<Network> networks(bool localOnly){
    if(localOnly)return {{Link::Loopback,L"This device",L"127.0.0.1",0,32}};
    Winsock ws;
    std::vector<Network> out;
    if(!ws.ready)return out;
    ULONG bytes=16384;
    std::vector<unsigned char> memory;
    IP_ADAPTER_ADDRESSES* adapters{};
    ULONG result=ERROR_BUFFER_OVERFLOW;
    for(int retry=0;retry<3&&result==ERROR_BUFFER_OVERFLOW;++retry){
        memory.resize(bytes);
        adapters=reinterpret_cast<IP_ADAPTER_ADDRESSES*>(memory.data());
        result=GetAdaptersAddresses(AF_INET,GAA_FLAG_SKIP_ANYCAST|GAA_FLAG_SKIP_MULTICAST|GAA_FLAG_SKIP_DNS_SERVER,
                                    nullptr,adapters,&bytes);
    }
    if(result!=NO_ERROR)return out;
    for(auto a=adapters;a;a=a->Next){
        if(!a->IfIndex||a->OperStatus!=IfOperStatusUp||a->IfType==IF_TYPE_SOFTWARE_LOOPBACK)continue;
        Str description=a->Description?a->Description:L"";
        std::ranges::transform(description,description.begin(),[](wchar_t c){return wchar_t(std::towlower(c));});
        Link link=Link::Lan;
        if(description.contains(L"tailscale"))link=Link::Tailscale;
        else if(description.contains(L"radmin vpn"))link=Link::Radmin;
        else if((a->IfType!=IF_TYPE_ETHERNET_CSMACD&&a->IfType!=IF_TYPE_IEEE80211)||
                description.contains(L"hyper-v virtual"))continue;
        Str name=link==Link::Tailscale?L"Tailscale":link==Link::Radmin?L"Radmin VPN":a->FriendlyName?a->FriendlyName:L"LAN";
        for(auto u=a->FirstUnicastAddress;u;u=u->Next){
            auto addr=reinterpret_cast<const sockaddr_in*>(u->Address.lpSockaddr);
            if(!addr||addr->sin_family!=AF_INET||u->DadState!=IpDadStatePreferred)continue;
            Network net{link,name,ipText(addr->sin_addr),a->IfIndex,u->OnLinkPrefixLength};
            if(net.accepts(net.address))out.push_back(std::move(net));
        }
    }
    std::ranges::stable_sort(out,{},[](const Network& n){return n.address.starts_with(L"169.254.")?4:int(n.link);});
    return out;
}
bool Invitation::parse(View value){
    while(!value.empty()&&std::iswspace(value.front()))value.remove_prefix(1);
    while(!value.empty()&&std::iswspace(value.back()))value.remove_suffix(1);
    auto colon=value.find(L':'),hash=value.find(L'#');
    if(colon>15||hash>colon+6||hash<=colon+1||value.size()!=hash+1+2*key.size())return false;
    IN_ADDR addr{};
    if(!parseIP(value.substr(0,colon),addr))return false;
    host=ipText(addr);
    auto digits=utf8(value.substr(colon+1,hash-colon-1));
    auto end=digits.data()+digits.size();
    auto [p,ec]=std::from_chars(digits.data(),end,port);
    if(ec!=std::errc{}||p!=end||port<1024)return false;
    auto code=utf8(value.substr(hash+1));
    if(code.size()!=2*key.size())return false;
    for(size_t i=0;i<key.size();++i){
        auto start=code.data()+i*2;
        auto result=std::from_chars(start,start+2,key[i],16);
        if(result.ec!=std::errc{}||result.ptr!=start+2)return false;
    }
    return true;
}
Str Invitation::format()const{
    Str result=std::format(L"{}:{}#",host,port);
    for(auto byte:key)result+=std::format(L"{:02x}",byte);
    return result;
}
}
