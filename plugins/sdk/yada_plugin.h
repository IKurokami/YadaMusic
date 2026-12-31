// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <stdint.h>
#include "yada_live.h"

// Windows x64, default alignment. All pointers are borrowed for one call.
// Never retain the context or invoke the host from a background thread.
// A job owns its data on successful scheduling. The wake callback is valid
// only while the job runs. It carries no UI state and may be called off-thread.
typedef void (*YadaWakeV1)(void*);
typedef void (*YadaJobV1)(void* data,YadaWakeV1 wake,void* wakeContext);
typedef struct YadaEventV1 {
    uint32_t size, abi;
    const char *event, *target;
    void *context;
    // Returns bytes required including NUL. Unknown keys return zero.
    uint32_t (*query)(void*, const char* key, char* output, uint32_t capacity);
    int (*send)(void*, const char* operation, const char* key, const char* value, double number);
    void (*draw)(void*, const char* text, float x, float y, float w, float h,
                 float radiusOrFontSize, uint32_t argb);
    float width, height, hover, press;
    double seconds;
    // Optional tail. Check size before use. The host pins the module until return.
    int (*background)(void* context,YadaJobV1 job,void* data);
    // Optional since 2.8. Check size through each member before use.
    int (*snapshot)(void*,uint32_t fields,YadaLiveV1* out);
    int (*shape)(void*,uint32_t kind,float x,float y,float w,float h,
                 float size,uint32_t argb,uint32_t endArgb);
} YadaEventV1;
typedef void (*YadaHandlerV1)(const YadaEventV1*);
#if !defined(YADA_HOST)
#ifdef __cplusplus
extern "C"
#endif
__declspec(dllexport) void YadaPluginV1(const YadaEventV1* event);
#endif
