/* BOTH GAMES | include > game_effects_types.h */
#ifndef GAME_EFFECTS_TYPES_H
#define GAME_EFFECTS_TYPES_H

#include "common.h"

typedef struct EffectFollowed {
    u8 pad00[2];
    u8 type; /* 0x02 */
    u8 kind; /* 0x03 */
    u8 pad04[0x38 - 0x4];
    f32 pos[3]; /* 0x38 */
    u8 pad44[0x1F0 - 0x44];
    f32 unk1F0[3]; /* 0x1F0: the point the child follows */
} EffectFollowed;

typedef struct {
    s32 keys;               /* 0x00: offset of its keys from the data base */
    s16 count;              /* 0x04 */
    s16 kind;               /* 0x06: 0 to 2 scale, 3 to 5 angles, 6 to 8 position */
} TrackChannel;

/* What a splash effect keeps about each of its bones. */
typedef struct {
    f32 prev[11][3];        /* 0x00: where it was a frame ago */
    s8 waitA[11];           /* 0x84: frames until it may make effect 0x36 again */
    s8 waitB[11];           /* 0x8F: frames until it may make effect 0x33 again */
} SplashState;

#endif
