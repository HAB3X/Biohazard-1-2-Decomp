/* BOTH GAMES | include > item_follow_bone_basis_decls.h */
#ifndef ITEM_FOLLOW_BONE_BASIS_DECLS_H
#define ITEM_FOLLOW_BONE_BASIS_DECLS_H

#include "common.h"
#include "thing.h"

/* The task of an item swung in the hand: its step, its frame and key on the curves, the character, the item and
   where it hangs. */
typedef struct {
    u8 pad0[8];
    u8 step;            /* 0x08 */
    u8 pad9[3];
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E */
    u8 pad10[0x28 - 0x10];
    DrawObjFull *owner; /* 0x28 */
    ItemObj *item;      /* 0x2C */
    u8 pad30[0x70 - 0x30];
    f32 at[3];          /* 0x70 */
} SwingItemTask;

extern f32 D_00239D30;

/* A key of the curves the swung item follows: its value and the frame it is reached on (-1 ends the curve). */
typedef struct {
    f32 value;
    s32 frame;
} SwingKey;

extern Vec3 D_006D79B0;

extern SwingKey *D_0023A910[2];

ItemObj *ItemActor_New(s32 id, s32 a);

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

s32 ItemActor_Free(ItemObj *o);

s32 Task_Free(void *t);

#endif
