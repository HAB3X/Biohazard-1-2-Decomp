/* FILE 1 ONLY | include > zone_start_reaction_on_touch_f1_decls.h */
#ifndef ZONE_START_REACTION_ON_TOUCH_F1_DECLS_H
#define ZONE_START_REACTION_ON_TOUCH_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 unk0[VER(0xB20, 0xB20)];
    f32 mats[0x80][16];         /* 0xB20: per model (ZoneReact.model) its matrix */
    u8 unk2B20[0x2E80 - 0x2B20];
    u8 flags[VER(0x4730, 0x4F40) - 0x2E80];  /* 0x2E80 */
    u8 entries[0x10][0x60];     /* 0x4730 */
} AotWork;

typedef struct {
    s32 corner[4][2];
    s32 unk20[2];       /* 0x20 */
    void *prev;
    void *next;
    u8 type;
    u8 unk31[3];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[0x48 - 0x38];
    s32 dir;            /* 0x48 */
    s32 state;          /* 0x4C */
    u8 unk50[8];
    s32 room2;          /* 0x58 */
    s32 id2;            /* 0x5C */
    s32 model;          /* 0x60 */
} ZoneReact;

extern Vec3 D_006D6D80;
extern AotWork D_00470090;
extern f32 D_006D77B8[3];
extern f32 D_006D77D0[3];
extern f32 D_006D77A0[3];
#endif
