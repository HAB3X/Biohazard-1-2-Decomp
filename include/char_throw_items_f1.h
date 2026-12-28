/* FILE 1 ONLY | include > char_throw_items_f1.h */
#ifndef CHAR_THROW_ITEMS_F1_H
#define CHAR_THROW_ITEMS_F1_H

/* What throwing an item uses in File 1. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "item.h"
#include "vu0.h"
#include "enums/actor_type.h"
#include "enums/item_id.h"

/* How a thrown item is turned. */
typedef struct {
    s16 v[4];
} ThrowAngles;

/* How an item is thrown: how fast, how far up it leaves the hand for each height of the aim, and how it is turned. */
typedef struct {
    f32 speed;
    f32 height[3];
    ThrowAngles ang;
} ThrowShotDef;

/* The model of an item, as far as where it is. */
typedef struct {
    u8 pad0[0x200];
    f32 pos[3];
} HeldThrowObj;

/* An item of the room, as far as its model (from D_003967EC on). */
typedef struct {
    HeldThrowObj *obj;
    u8 pad4[0x3C - 4];
} HeldThrowSlot;

extern DrawObjFull gPlayers[];
extern u8 D_006E5948[][0x44];           /* per weapon: [1] is its row in the table of throws */
extern ThrowShotDef D_006E6A90[];       /* the table of throws */
extern HeldThrowSlot D_003967EC[];
extern f32 D_00239D30;                  /* 2 pi */
extern u8 D_00389695[];
extern s32 D_00389664[];                /* how many items our player threw */

s8 Item_UseOne();
s32 ItemSlot_SpendAndLetGo(s32 item, void *pos, void *ang);
void *ItemSlot_RemakeHandModel(u8 slot);
s8 ItemSlot_GetWeapon(u8 slot);
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot);
u8 Char_FindItemSlot(DrawObjFull *o, u16 id);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
void Char_PlaceHandItem(DrawObjFull *o, u8 item, s32 bone);
void Char_TidyItems(DrawObjFull *o);
void Shot_Fire();
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 se);
void request_class0_actor_sound(DrawObjFull *o, s32 se);
s32 is_locally_controlled_actor(DrawObjFull *o);
f32 flAbs(f32 x);
void flvecRotY(void *v, f32 angle);

s32 Char_ThrowHeldItem(DrawObjFull *o, u8 mode);
s32 Char_ThrowItem198(DrawObjFull *o, u8 mode);

#endif
