/* BOTH GAMES | include > game_effects_file_types.h */
#ifndef GAME_EFFECTS_FILE_TYPES_H
#define GAME_EFFECTS_FILE_TYPES_H

#include "common.h"

/* A bone that makes splashes. */
typedef struct {
    s32 bone;
    f32 lo;             /* 0x04: it is in the water from this height, */
    f32 hi;             /* 0x08: to this one; both from the water's surface */
    f32 size[3];        /* 0x0C: how big its splashes are, 1 for their own size */
} SplashBone;

#endif
