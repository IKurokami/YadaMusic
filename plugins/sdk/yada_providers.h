// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <stdint.h>
#include <stddef.h>

// Optional Windows x64 ABI 1 services. Borrow all arguments only for the
// duration of a call. No STL objects, exceptions or allocations cross the ABI.
typedef int (*YadaFontLookupV1)(void*, const char* key);
typedef void (*YadaFontsFnV1)(void*, YadaFontLookupV1, int roles[4]);

typedef struct YadaMixRuleV1 { int kind; const wchar_t* value; } YadaMixRuleV1;
typedef struct YadaMixSongV1 {
    uint64_t id;
    int64_t last, added;
    uint32_t plays, nights, priorYear, liked;
    const wchar_t *artist, *genre, *album, *title;
} YadaMixSongV1;
typedef struct YadaSelectionV1 {
    void* context;
    int (*consider)(void*, const YadaMixSongV1*, int64_t now, uint64_t index);
    uint32_t (*finish)(void*, uint64_t* ids, uint32_t capacity);
    void (*release)(void*);
} YadaSelectionV1;
typedef int (*YadaMixFnV1)(const YadaMixRuleV1*, uint32_t count, int any, int order, int limit, YadaSelectionV1*);

// Synchronous provider calls on host-owned workers. Reply once with UTF-8
// JSON or binary artwork. Cancellation may race the call on another thread.
typedef struct YadaRequestV1 {
    void* context;
    int (*stopped)(void*);
    int (*reply)(void*, const char* bytes, uint32_t length);
    const char* operation;
    const char* json;
} YadaRequestV1;
typedef int (*YadaRequestFnV1)(const YadaRequestV1*);
typedef void (*YadaCancelFnV1)(const YadaRequestV1*);
