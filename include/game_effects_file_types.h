/* BOTH GAMES | include > game_effects_file_types.h */
#ifndef GAME_EFFECTS_FILE_TYPES_H
#define GAME_EFFECTS_FILE_TYPES_H

#include "common.h"

/* A bone that makes splashes. */
typedef struct {
    s32 bone;
    f32 lo;             /* 0x04: the band, from the water */
    f32 hi;             /* 0x08 */
    f32 vel[3];         /* 0x0C: the splash's */
} SplashBone;

#endif
