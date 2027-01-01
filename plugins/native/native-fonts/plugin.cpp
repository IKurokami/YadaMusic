// SPDX-License-Identifier: GPL-3.0-only
#include "../../sdk/yada_plugin.h"
#include "../../sdk/yada_providers.h"

void YadaPluginV1(const YadaEventV1*){}

// Resolve only installed families. A missing family falls back to the host
// default for that role. The player owns the DirectWrite collection.
extern "C" __declspec(dllexport) void YadaFontsV1(void* ctx,YadaFontLookupV1 lookup,int roles[4]){
    if(!lookup||!roles)return;
    roles[0]=lookup(ctx,"interface");
    roles[1]=lookup(ctx,"headings");
    roles[2]=lookup(ctx,"songs");
    roles[3]=lookup(ctx,"lyrics");
}
