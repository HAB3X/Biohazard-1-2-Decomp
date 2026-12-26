/* FILE 2 ONLY | include > char_throw_item_of_npc_f2.h */
#ifndef CHAR_THROW_ITEM_OF_NPC_F2_H
#define CHAR_THROW_ITEM_OF_NPC_F2_H

#include "common.h"
#include "object.h"
#include "vu0.h"

/* A character that throws item 0x198. */
typedef struct {
    u8 unk0;
    s8 shown;           /* 0x01 */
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
} Item198Thrower;

/* An item of the room, as far as whether it is there. */
typedef struct {
    s8 v;
    u8 unkU[59];
} Item198On;

/* An item of the room, as far as how many there are. */
typedef struct {
    s16 v;
    u8 unkU[58];
} Item198Count;

/* The model of the item, as far as where it is. */
typedef struct {
    u8 unk0[0x200];
    f32 x;
    f32 y;
    f32 z;
} Item198Place;

/* An item of the room, as far as its model. */
typedef struct {
    Item198Place *v;
    u8 unkU[56];
} Item198Model;

/* A weapon, as far as its kind. */
typedef struct {
    u8 v;
    u8 unkU[67];
} Item198Kind;

/* A player, as far as the room it is in. */
typedef struct {
    u16 v;
    u8 unkU[0x10FE];
} Item198Room;

/* How the item is turned. */
typedef struct {
    s16 v[4];
} Item198Turn;

/* How fast the item flies. */
typedef struct {
    f32 v;
    u8 unkU[20];
} Item198SpeedRow;

/* Where the item leaves the hand. */
typedef struct {
    f32 v[3];
    u8 unkU[12];
} Item198PlaceRow;

/* How the item is turned when it leaves the hand. */
typedef struct {
    Item198Turn v;
    u8 unkU[16];
} Item198TurnRow;

extern Item198On gRoomItems[];
extern Item198Count gRoomItemCount[];
extern Item198Model D_003967EC[];
extern u8 D_4912BD[];
extern Item198Room D_00476FB2[];
extern Item198Kind D_00726F99[];
extern Item198SpeedRow D_007282B0[];
extern Item198PlaceRow D_007282B4[];
extern Item198TurnRow D_007282C0[];
extern u8 D_38AE15[];
extern s32 D_38ADE4[];

s32 Char_TakeOutItem();
void Char_TidyItems();
s8 Item_UseOne();
f32 flAbs(f32);
s32 use_up_item_charge();
void Shot_Fire();
s32 is_locally_controlled_actor();
u8 Char_FindItemSlot();
void *ItemSlot_RemakeHandModel();
void func_00636CB0();
s8 ItemSlot_GetWeapon();
void request_class0_actor_sound();

s32 Char_ThrowItem198(Item198Thrower *o, s32 how);

#endif
