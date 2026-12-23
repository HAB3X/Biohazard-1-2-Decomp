/* BOTH GAMES | include > game_items_room_items_types.h */
#ifndef GAME_ITEMS_ROOM_ITEMS_TYPES_H
#define GAME_ITEMS_ROOM_ITEMS_TYPES_H

#include "common.h"

typedef struct RenderEffect {
    u8 pad0[0xE];
    s16 unkE;           /* 0x00E */
    u8 pad10[0x18 - 0x10];
    void (*draw)(struct RenderEffect *e); /* 0x018 */
    u8 pad1C[0x200 - 0x1C];
    f32 unk200[3];      /* 0x200 */
    u8 pad20C[0x23C - 0x20C];
    u32 flags;          /* 0x23C */
    u8 pad240;
    u8 group;           /* 0x241 */
} RenderEffect;

typedef struct {
    u8 pad0[0x18];
    RenderEffect *effect; /* 0x18 */
} RenderQueueEntry;

#endif
