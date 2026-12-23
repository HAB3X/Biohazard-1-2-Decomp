/* BOTH GAMES | include > game_effects_shared_types.h */
#ifndef GAME_EFFECTS_SHARED_TYPES_H
#define GAME_EFFECTS_SHARED_TYPES_H

#include "common.h"

/* The members of an effect's part used to place it: position, angles and scale. */
typedef struct {
    u8 pad0[0x24];
    f32 pos[3];             /* 0x24 */
    s16 rot[3];             /* 0x30 */
    u8 pad36[2];
    f32 scale[3];           /* 0x38 */
} ChildPlace;

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;

/* An effect's partIds and parts as one table. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} EffectPartTab;

#endif
