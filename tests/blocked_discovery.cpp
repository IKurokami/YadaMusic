// SPDX-License-Identifier: GPL-3.0-only
// Link only to the discovery test player. No adapter or multicast traffic.
#include "lan/network.h"
#include <cstdlib>

namespace pm::lan {
namespace {
Handle gate(const wchar_t* name){
    auto path=std::format(L"Local\\YadaMusic.Discovery.{}.{}",GetCurrentProcessId(),name);
    return Handle(CreateEventW(nullptr,FALSE,FALSE,path.c_str()));
}
auto polling=gate(L"polling"),closing=gate(L"closing"),resume=gate(L"resume");
void block(HANDLE phase){
    if(!SetEvent(phase)||WaitForSingleObject(resume,10000)!=WAIT_OBJECT_0)std::abort();
}
unsigned scans{};
}
// The real beacon shares a translation unit with Discovery. A host started
// by this test is still loopback-only and does not need to advertise.
Beacon::Beacon(const Network&){}
Beacon::~Beacon()=default;
void Beacon::announce(const Nearby&,bool){}

struct Discovery::Impl {
    unsigned scan=++scans;
    bool first=true;
};
Discovery::Discovery(const Network&):impl(std::make_unique<Impl>()){}
Discovery::~Discovery(){
    if(impl->scan<=3)block(closing);
}
bool Discovery::available()const{return true;}
std::vector<Nearby> Discovery::poll(){
    if(impl->scan==1&&std::exchange(impl->first,false))block(polling);
    return {{std::format(L"Result {}",impl->scan),L"127.0.0.1",L"This device",12345,1}};
}
}
