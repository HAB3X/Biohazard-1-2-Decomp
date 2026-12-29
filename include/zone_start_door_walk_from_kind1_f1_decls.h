/* FILE 1 ONLY | include > zone_start_door_walk_from_kind1_f1_decls.h */
#ifndef ZONE_START_DOOR_WALK_FROM_KIND1_F1_DECLS_H
#define ZONE_START_DOOR_WALK_FROM_KIND1_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[2];
    u8 type;                    /* 0x002 */
    u8 kind;                    /* 0x003 */
    u8 padAB8[0xAB8 - 4];
    u8 doorPending;             /* 0xAB8 */
    u8 doorAction;              /* 0xAB9 */
    u8 atDoor;                  /* 0xABA */
    u8 padABB;
    f32 startPos[3];            /* 0xABC */
    s32 doorYaw;                /* 0xAC8 */
    f32 reach;                  /* 0xACC */
    s8 doorId;                  /* 0xAD0 */
    u8 unkAD1;                  /* 0xAD1 */
    u8 padAD2[0xAEA - 0xAD2];
    s16 unkAEA;                 /* 0xAEA */
    u8 padAEC[CHR(0xB99) - 0xAEC];
    u8 unkB99;                  /* 0xB99 */
    u8 padB9A[CHR(0x102D) - (CHR(0xB99) + 1)];
    s8 unk102D;                 /* 0x102D */
    u8 pad102E[CHR(0x115C) - (CHR(0x102D) + 1)];
    s8 unk115C;                 /* 0x115C */
} ZoneActor;

typedef struct {
    u8 pad0[0x34];
    ZoneActor *who;             /* 0x34 */
    u8 pad38[8];
    s32 id;                     /* 0x40 */
    s32 room2;                  /* 0x44 */
    s32 id2;                    /* 0x48 */
    u8 pad4C[0x5C - 0x4C];
    f32 pos[3];                 /* 0x5C */
    s32 yaw;                    /* 0x68 */
    u32 kind;                   /* 0x6C */
    u8 pad70[0x84 - 0x70];
    u16 flagRef;                /* 0x84: the session flag to raise (bits 12 to 15 its kind, low 9 its number) */
    s8 unk86;
    u8 pad87;
    s8 unk88;                   /* 0x88 */
} ProxyZone;

extern u8 D_006D6D70[];
extern f32 D_006D7740[][3];
extern f32 D_006D7760[][3];
#endif
