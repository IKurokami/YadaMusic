// SPDX-License-Identifier: GPL-3.0-only
#include "lan/room.h"
namespace pm::lan {
// The wire format is shared with Full. Reject singer registrations even
// if an older client attempts one in a regular listening room.
bool Status::turnAvailable()const{return false;}
Response Status::changeTurn(unsigned,unsigned,Turn,unsigned,std::span<const unsigned>){return Response::Denied;}
void Status::removeSinger(unsigned){}
void Status::updateTurns(Music& next,std::span<const Registration>,std::span<const unsigned>)const{
    next.karaoke={};
}
}
