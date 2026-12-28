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

typedef struct {
    u8 unk0[0x20];
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
    u8 unk28[0xC];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[8];
    s32 item;           /* 0x40 */
    u8 unk44[6];
    u16 msg;            /* 0x4A */
} ItemSpotActor;

#endif
