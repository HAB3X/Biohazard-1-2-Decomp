/* FILE 2 ONLY | include > char_throw_held_item_f2.h */
#ifndef CHAR_THROW_HELD_ITEM_F2_H
#define CHAR_THROW_HELD_ITEM_F2_H

#include "common.h"
#include "object.h"
#include "vu0.h"

/* A character, as far as the item it throws. */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02 */
    u8 kind;            /* 0x03 */
    u8 unk4[0x50 - 4];
    Mat44 mtx;          /* 0x50 */
    u8 unk90[2];
    u16 rotY;           /* 0x92 */
    u8 unk94[0xA8 - 0x94];
    Vec3 speed;         /* 0xA8 */
    u8 unkB4[0x1E2 - 0xB4];
    u16 room;           /* 0x1E2 */
    u8 unk1E4[0xBB1 - 0x1E4];
    u8 unkBB1;
    u8 unkBB2[0xBE0 - 0xBB2];
    s16 aim;            /* 0xBE0 */
    u8 unkBE2[3];
    u8 height;          /* 0xBE5 */
    u8 unkBE6[0xC8C - 0xBE6];
    u8 inHand;          /* 0xC8C */
    u8 unkC8D[2];
    u8 thrown;          /* 0xC8F */
    u8 unkC90[0xCB8 - 0xC90];
    u16 weaponKind;     /* 0xCB8 */
    u8 unkCBA[0xD96 - 0xCBA];
    u16 flags;          /* 0xD96 */
} ItemThrower;

/* An item of the room, as far as whether it is there. */
typedef struct {
    s8 v;
    u8 unkU[59];
} ThrownItemOn;

/* An item of the room, as far as how many there are. */
typedef struct {
    s16 v;
    u8 unkU[58];
} ThrownItemCount;

/* The model of an item, as far as where it is. */
typedef struct {
    u8 unk0[0x200];
    f32 x;
    f32 y;
    f32 z;
} ThrownItemPlace;

/* An item of the room, as far as its model. */
typedef struct {
    ThrownItemPlace *v;
    u8 unkU[56];
} ThrownItemModel;

/* A weapon, as far as its kind. */
typedef struct {
    u8 v;
    u8 unkU[67];
} ThrownWeaponKind;

/* A player, as far as the room it is in. */
typedef struct {
    u16 v;
    u8 unkU[0x10FE];
} ThrowerRoom;

/* How a thrown item is turned. */
typedef struct {
    s16 v[4];
} ThrowTurn;

/* How fast an item flies. */
typedef struct {
    f32 v;
    u8 unkU[20];
} ThrowSpeedRow;

/* Where an item leaves the hand. */
typedef struct {
    f32 v[3];
    u8 unkU[12];
} ThrowPlaceRow;

/* How an item is turned when it leaves the hand. */
typedef struct {
    ThrowTurn v;
    u8 unkU[16];
} ThrowTurnRow;

extern ThrownItemOn gRoomItems[];
extern ThrownItemCount gRoomItemCount[];
extern ThrownItemModel D_003967EC[];
extern u8 D_4912BD[];
extern ThrowerRoom D_00476FB2[];
extern ThrownWeaponKind D_00726F99[];
extern ThrowSpeedRow D_007282B0[];
extern ThrowPlaceRow D_007282B4[];
extern ThrowTurnRow D_007282C0[];
extern u8 D_38AE15[];
extern s32 D_38ADE4[];
extern f32 kGpTwoPi;

s32 Char_TakeOutItem(DrawObjFull*, u8);
s16 Char_GetHeldWeaponKind();
void Char_TidyItems();
s8 Item_UseOne();
f32 flAbs(f32);
s32 use_up_item_charge();
void Shot_Fire();
void request_actor_sound_or_class1_remap();
s32 is_locally_controlled_actor();

s32 Char_ThrowHeldItem(ItemThrower *o, s32 how);

#endif
