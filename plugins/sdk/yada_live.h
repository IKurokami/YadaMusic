// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <stdint.h>

// Plain values only. Snapshots can be copied to a worker without host pointers.
enum YadaReadV1 {
    YADA_AUDIO=1, YADA_PALETTE=2, YADA_ROOM=4, YADA_STATS=8,
    YADA_DECKS=16, YADA_TRANSPORT=32
};
typedef struct YadaDeckV1 {
    double position, bpm;
    int32_t loaded, playing, loop, level, low, mid, high, filter;
} YadaDeckV1;
typedef struct YadaLiveV1 {
    uint32_t available;
    float bands[32], wave[128], bass, mid, high, energy, beat;
    uint32_t seed, accent, background, foreground;
    uint32_t live, guest, people, requests;
    uint64_t plays, songs, liked;
    YadaDeckV1 decks[2];
    int32_t cross;
    double speed, loopStart, loopEnd;
} YadaLiveV1;

enum YadaShapeV1 { YADA_LINE=1, YADA_GLOW, YADA_GRADIENT, YADA_COVER };
