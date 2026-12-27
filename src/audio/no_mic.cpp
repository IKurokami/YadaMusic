// SPDX-License-Identifier: GPL-3.0-only
#include "audio/mic.h"
namespace pm {
// Playback owns this interface in both editions. Lite never opens a
// capture endpoint or allocates the microphone effects and input ring.
struct Microphone::Impl {};
Microphone::Microphone(Changed){}
Microphone::~Microphone()=default;
void Microphone::setDevice(std::wstring){}
void Microphone::enable(bool){}
void Microphone::close(){}
Microphone::Status Microphone::status()const noexcept{return {};}
bool Microphone::active()const{return false;}
bool Microphone::failed()const{return false;}
unsigned Microphone::available()const noexcept{return 0;}
void Microphone::mix(float*,unsigned,float)noexcept{}
}
