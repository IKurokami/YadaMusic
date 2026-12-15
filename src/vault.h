#pragma once
#include "platform.h"
namespace pm::vault {
// DPAPI's default scope is the signed-in Windows user. Binary records are
// purpose-separated, so a link cannot be interpreted as a session or vice versa.
std::string seal(std::string_view bytes,View purpose);
std::string open(std::string_view encrypted,View purpose);
void save(const fs::path& path,std::string_view bytes,View purpose);
std::string load(const fs::path& path,View purpose);
Str protectLink(View url);
Str recoverLink(View value);
}
