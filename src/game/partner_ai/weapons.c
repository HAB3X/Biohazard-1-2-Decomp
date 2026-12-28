// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > weapons.c */
/* SINGLE.BIN, the computer-controlled partners offline: their weapons and items. How much a partner wants each
   item (the rank tables below), which weapon it holds and when it reloads, the fight plans' table of chances, the
   weapon's reach, and the buttons it presses to fire. You see a partner change to its best weapon, reload when no
   enemy is near, and shoot. They share Partner_ClassifyHeldItem, which the compiler has to see as this file's own.

   Ranks: lower is better, 0xFF is "never". A weapon of flag 0x10 takes rounds (only those can be reloaded); one of
   flag 8 keeps firing while the button is held. Distances are in game units.
   Item flags (what sort of item it is): 1 a weapon, 4 a medicine, 2, 0x400 and 0x800 ammunition (written 0xC02 for
   any of the three), 0xF000 the weapon's class (close range, handgun, shotgun, bigger gun); 0x10 and 0x218 are tested
   too, not named yet. The item-choosing rules are the rule table D_0083A1D0, one function per row (rules 1 to 7).
   "*item" names an answer a function writes back for its caller besides the one it returns.

   Games: Both games.
   Versions: Japanese. */
#include "partner_ai.h"
#include "partner_ai_talking.h"
#include "weapons_decls.h"
#include "enums/character.h"
#include "ctrl_bits.h"

typedef struct {
    u8 unk0[0x820];
    u8 *bone[16];       /* 0x820: its bones (position at 0x30) */
} PartnerModel;

static s32 Partner_ClassifyHeldItem(DrawObjFull *obj);
/* The fight plans' chances, one row per plan (enemy class * 4 + risk class, as D_00839BA0): percent chances by
   danger band, a second set for an enemy facing the partner (select_policy_task_random), then lead, near, nearer.
   The last eight bytes of each row are two floats the code reads under other names: at 0x2C (0xC8 0x42, 100.0)
   File 1's task-100 chance D_0083952C, at 0x30 (0xF0 0x41 30.0, 0x20 0x41 10.0, 0x20 0x42 40.0, 0xA0 0x41 20.0) the
   task-60 chance D_00839530. */
PartnerPlan D_00839500[28] = {
    { { { 10.0f, 5.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 10.0f, 10.0f, 5.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xB4, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 30.0f, 30.0f, 10.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xA0, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 90.0f, 60.0f, 30.0f, 0.0f }, { 95.0f, 90.0f, 50.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 90.0f, 60.0f, 30.0f, 0.0f }, { 95.0f, 90.0f, 50.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 70.0f, 50.0f, 30.0f, 0.0f }, { 90.0f, 80.0f, 50.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 90.0f, 60.0f, 30.0f, 0.0f }, { 95.0f, 90.0f, 50.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 50.0f, 10.0f, 30.0f, 0.0f }, { 90.0f, 80.0f, 50.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x20, 0x41 } },
    { { { 80.0f, 50.0f, 30.0f, 0.0f }, { 90.0f, 80.0f, 50.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x20, 0x42 } },
    { { { 100.0f, 0.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 100.0f, 100.0f, 100.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 20.0f, 60.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 20.0f, 60.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 50.0f, 10.0f, 15.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0xA0, 0x41 } },
    { { { 60.0f, 60.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0xF0, 0x41 } },
    { { { 100.0f, 100.0f, 100.0f, 100.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00,
        0x00, 0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
    { { { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } }, 100.0f, 0.0f, 0.0f, { 0x00, 0x00,
        0xC8, 0x42, 0x00, 0x00, 0x00, 0x00 } },
};

typedef struct {
    s32 v[4];
} RangeBits;

/* Partner_ChooseWeapon: whether to keep an empty gun in hand. Word: the rounds carried for it (0 to 3, more counts
   as 3); bit: character * 4 + the enemy's distance (0: 200 game units or nearer, 1: up to 500, 2: farther, 3: no
   enemy). */
RangeBits D_0083A290 = { { -0x13100309, 0x44634400, 0x4020400, 0x4000000 } };

typedef struct {
    u16 id;             /* 0xFFFF ends */
    u8 min;             /* rounds in it, min-max */
    u8 max;
    u8 rank;            /* lower is better */
    u8 unk5;            /* the fight bonus (get_single_item_signed_policy_score) */
} WeaponRank;

/* Weapon ranks, close-range weapons (item class 0x1000): knives, pipes, sticks, bottles, the axe. Each row: item id,
   the count range it holds, its rank, its fight bonus. */
#ifdef VERSION_F2
/* File 2 only. */
WeaponRank D_00839D50[25] = {
    { 0x0197, 1, 255, 142, 20 },
    { 0x001E, 1, 255, 105, 15 },
    { 0x001E, 0, 0, 191, 0 },
    { 0x0067, 1, 255, 131, 25 },
    { 0x0068, 1, 255, 154, 15 },
    { 0x0069, 1, 255, 166, 5 },
    { 0x006E, 1, 255, 145, 15 },
    { 0x006F, 1, 255, 165, 10 },
    { 0x0070, 1, 255, 167, 5 },
    { 0x006A, 1, 255, 143, 15 },
    { 0x0066, 1, 255, 155, 15 },
    { 0x0064, 1, 255, 139, 15 },
    { 0x0065, 1, 255, 156, 10 },
    { 0x0071, 1, 255, 75, 30 },
    { 0x0075, 1, 255, 73, 40 },
    { 0x0073, 1, 255, 74, 20 },
    { 0x0074, 1, 255, 141, 15 },
    { 0x0077, 1, 255, 168, 5 },
    { 0x0076, 1, 255, 138, 10 },
    { 0x009E, 1, 255, 85, 30 },
    { 0x009F, 1, 255, 83, 30 },
    { 0x009D, 1, 255, 39, 30 },
    { 0x006B, 1, 255, 140, 10 },
    { 0x006D, 1, 255, 18, 50 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
/* File 1 only. */
WeaponRank D_00839D50[26] = {
    { 0x0197, 1, 255, 100, 20 },
    { 0x0067, 1, 255, 78, 25 },
    { 0x0068, 1, 255, 79, 15 },
    { 0x0069, 1, 255, 92, 5 },
    { 0x006E, 1, 255, 81, 15 },
    { 0x006F, 1, 255, 82, 10 },
    { 0x0070, 1, 255, 93, 5 },
    { 0x0066, 1, 255, 84, 15 },
    { 0x0064, 1, 255, 85, 15 },
    { 0x0065, 1, 255, 86, 10 },
    { 0x006A, 1, 255, 80, 15 },
    { 0x0075, 1, 255, 72, 40 },
    { 0x0073, 1, 255, 73, 20 },
    { 0x0071, 1, 255, 74, 30 },
    { 0x0074, 1, 255, 76, 15 },
    { 0x0077, 1, 255, 95, 5 },
    { 0x0076, 1, 255, 77, 10 },
    { 0x009F, 1, 255, 88, 30 },
    { 0x009E, 1, 255, 90, 30 },
    { 0x009D, 1, 255, 87, 30 },
    { 0x009C, 1, 255, 89, 30 },
    { 0x006D, 1, 255, 71, 50 },
    { 0x006B, 1, 255, 83, 10 },
    { 0x006C, 1, 255, 94, 5 },
    { 0x009B, 1, 255, 91, 1 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif
/* Weapon ranks, handguns (item class 0x2000). Each row: item id, the count range it holds, its rank, its fight bonus.
   */
#ifdef VERSION_F2
/* File 2 only. */
WeaponRank D_00839DF0[35] = {
    { 0x0190, 1, 255, 15, 60 },
    { 0x0190, 0, 0, 174, 0 },
    { 0x0191, 1, 255, 16, 40 },
    { 0x0191, 0, 0, 175, 0 },
    { 0x0000, 10, 255, 48, 40 },
    { 0x0000, 4, 9, 87, 30 },
    { 0x0000, 1, 3, 104, 15 },
    { 0x0000, 0, 0, 126, 0 },
    { 0x0001, 10, 255, 45, 40 },
    { 0x0001, 4, 9, 80, 30 },
    { 0x0001, 1, 3, 100, 15 },
    { 0x0001, 0, 0, 127, 0 },
    { 0x0002, 10, 255, 46, 40 },
    { 0x0002, 4, 9, 81, 30 },
    { 0x0002, 1, 3, 101, 15 },
    { 0x0002, 0, 0, 128, 0 },
    { 0x0004, 4, 255, 21, 60 },
    { 0x0004, 1, 3, 29, 50 },
    { 0x0004, 0, 0, 121, 0 },
    { 0x0008, 10, 255, 47, 40 },
    { 0x0008, 4, 9, 71, 30 },
    { 0x0008, 1, 3, 102, 15 },
    { 0x0008, 0, 0, 129, 0 },
    { 0x0003, 4, 255, 20, 60 },
    { 0x0003, 1, 3, 28, 50 },
    { 0x0003, 0, 0, 120, 0 },
    { 0x0007, 10, 255, 43, 60 },
    { 0x0007, 4, 9, 86, 50 },
    { 0x0007, 1, 3, 103, 40 },
    { 0x0007, 0, 0, 130, 0 },
    { 0x0005, 10, 255, 44, 40 },
    { 0x0005, 4, 9, 79, 30 },
    { 0x0005, 1, 3, 99, 15 },
    { 0x0005, 0, 0, 125, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
/* File 1 only. */
WeaponRank D_00839DF0[35] = {
    { 0x0190, 1, 255, 5, 60 },
    { 0x0190, 0, 0, 101, 0 },
    { 0x0191, 1, 255, 28, 40 },
    { 0x0191, 0, 0, 148, 0 },
    { 0x0000, 10, 255, 29, 40 },
    { 0x0000, 4, 9, 44, 30 },
    { 0x0000, 1, 3, 61, 15 },
    { 0x0000, 0, 0, 149, 0 },
    { 0x0001, 10, 255, 30, 40 },
    { 0x0001, 4, 9, 45, 30 },
    { 0x0001, 1, 3, 62, 15 },
    { 0x0001, 0, 0, 150, 0 },
    { 0x0004, 4, 255, 9, 60 },
    { 0x0004, 1, 3, 17, 50 },
    { 0x0004, 0, 0, 134, 0 },
    { 0x0008, 10, 255, 32, 40 },
    { 0x0008, 4, 9, 47, 30 },
    { 0x0008, 1, 3, 64, 15 },
    { 0x0008, 0, 0, 152, 0 },
    { 0x0020, 0, 255, 6, 60 },
    { 0x0003, 4, 255, 8, 60 },
    { 0x0003, 1, 3, 16, 50 },
    { 0x0003, 0, 0, 133, 0 },
    { 0x0002, 10, 255, 31, 40 },
    { 0x0007, 10, 255, 33, 60 },
    { 0x0007, 4, 9, 48, 50 },
    { 0x0007, 1, 3, 65, 40 },
    { 0x0007, 0, 0, 153, 0 },
    { 0x0002, 4, 9, 46, 30 },
    { 0x0002, 1, 3, 63, 15 },
    { 0x0002, 0, 0, 151, 0 },
    { 0x0006, 6, 255, 10, 60 },
    { 0x0006, 1, 3, 18, 50 },
    { 0x0006, 1, 3, 135, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif
/* Weapon ranks, item class 0x4000: shotguns, grenade launchers, rifles and submachine guns. Each row: item id, the
   count range it holds, its rank, its fight bonus. */
#ifdef VERSION_F2
/* File 2 only. */
WeaponRank D_00839ED0[32] = {
    { 0x000B, 4, 255, 41, 50 },
    { 0x000B, 1, 3, 67, 40 },
    { 0x000B, 0, 0, 124, 0 },
    { 0x000C, 4, 255, 42, 50 },
    { 0x000C, 1, 3, 68, 40 },
    { 0x000C, 0, 0, 122, 0 },
    { 0x0017, 6, 255, 23, 60 },
    { 0x0017, 3, 5, 33, 50 },
    { 0x0017, 1, 2, 64, 40 },
    { 0x0017, 0, 0, 117, 0 },
    { 0x0018, 6, 255, 24, 60 },
    { 0x0018, 3, 5, 34, 50 },
    { 0x0018, 1, 2, 65, 40 },
    { 0x0018, 0, 0, 118, 0 },
    { 0x0019, 6, 255, 25, 60 },
    { 0x0019, 3, 5, 35, 50 },
    { 0x0019, 1, 2, 66, 40 },
    { 0x0019, 0, 0, 119, 0 },
    { 0x000E, 20, 255, 31, 60 },
    { 0x000E, 10, 19, 49, 40 },
    { 0x000E, 4, 9, 69, 40 },
    { 0x000E, 1, 3, 97, 40 },
    { 0x000E, 0, 0, 115, 0 },
    { 0x000A, 20, 255, 32, 60 },
    { 0x000A, 10, 19, 50, 40 },
    { 0x000A, 4, 9, 70, 40 },
    { 0x000A, 1, 3, 98, 40 },
    { 0x000A, 0, 0, 116, 0 },
    { 0x0014, 1, 255, 5, 60 },
    { 0x000D, 1, 255, 17, 40 },
    { 0x000D, 0, 0, 40, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
/* File 1 only. */
WeaponRank D_00839ED0[42] = {
    { 0x000B, 4, 255, 27, 50 },
    { 0x000B, 1, 3, 43, 40 },
    { 0x000B, 0, 0, 146, 0 },
    { 0x001B, 6, 255, 15, 60 },
    { 0x001B, 3, 5, 26, 50 },
    { 0x001B, 1, 2, 42, 40 },
    { 0x001B, 0, 0, 140, 0 },
    { 0x0019, 6, 255, 13, 60 },
    { 0x0019, 3, 5, 24, 50 },
    { 0x0019, 1, 2, 40, 40 },
    { 0x0019, 0, 0, 138, 0 },
    { 0x0017, 6, 255, 11, 60 },
    { 0x0017, 3, 5, 22, 50 },
    { 0x0017, 1, 2, 38, 40 },
    { 0x0017, 0, 0, 136, 0 },
    { 0x000E, 20, 255, 20, 60 },
    { 0x000E, 10, 19, 36, 40 },
    { 0x000E, 4, 9, 36, 40 },
    { 0x000E, 1, 3, 68, 40 },
    { 0x000E, 0, 0, 155, 0 },
    { 0x000A, 20, 255, 21, 60 },
    { 0x000A, 10, 19, 37, 40 },
    { 0x000A, 4, 9, 37, 40 },
    { 0x000A, 1, 3, 69, 40 },
    { 0x000A, 0, 0, 156, 0 },
    { 0x0014, 1, 255, 7, 60 },
    { 0x0013, 20, 255, 19, 60 },
    { 0x0013, 10, 19, 35, 40 },
    { 0x0013, 4, 9, 35, 40 },
    { 0x0013, 1, 3, 67, 40 },
    { 0x0013, 0, 0, 154, 0 },
    { 0x0018, 6, 255, 12, 60 },
    { 0x0018, 3, 5, 23, 50 },
    { 0x0018, 1, 2, 39, 40 },
    { 0x0018, 0, 0, 137, 0 },
    { 0x001A, 6, 255, 14, 60 },
    { 0x001A, 3, 5, 25, 50 },
    { 0x001A, 1, 2, 41, 40 },
    { 0x001A, 0, 0, 139, 0 },
    { 0x000D, 1, 2, 70, 40 },
    { 0x000D, 0, 0, 176, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif
/* Weapon ranks, item class 0x8000: sprays, the firebomb and special guns (File 1 the nail gun, File 2 the
   capsule shooters). Each row: item id, the count range it holds, its rank, its fight bonus. */
#ifdef VERSION_F2
/* File 2 only. */
WeaponRank D_00839FD0[22] = {
    { 0x000F, 6, 255, 27, 0 },
    { 0x000F, 1, 5, 36, 0 },
    { 0x000F, 0, 0, 172, 0 },
    { 0x0012, 6, 255, 19, 15 },
    { 0x0012, 1, 5, 26, 10 },
    { 0x0012, 0, 0, 153, 0 },
    { 0x0010, 6, 255, 37, 0 },
    { 0x0010, 1, 5, 77, 0 },
    { 0x0010, 0, 0, 176, 0 },
    { 0x0011, 6, 255, 38, 0 },
    { 0x0011, 1, 5, 78, 0 },
    { 0x0011, 0, 0, 177, 0 },
    { 0x001C, 6, 255, 82, 15 },
    { 0x001C, 1, 5, 132, 10 },
    { 0x001C, 0, 0, 190, 0 },
    { 0x001D, 6, 255, 133, 30 },
    { 0x001D, 1, 5, 146, 20 },
    { 0x001D, 0, 0, 189, 0 },
    { 0x0072, 1, 255, 76, 30 },
    { 0x0013, 1, 255, 6, 0 },
    { 0x006C, 1, 255, 4, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
/* File 1 only. */
WeaponRank D_00839FD0[12] = {
    { 0x001F, 10, 255, 34, 20 },
    { 0x001F, 4, 9, 49, 15 },
    { 0x001F, 1, 3, 66, 10 },
    { 0x001F, 0, 0, 177, 0 },
    { 0x001C, 6, 255, 96, 15 },
    { 0x001C, 1, 5, 98, 10 },
    { 0x001C, 0, 0, 175, 0 },
    { 0x0072, 1, 255, 75, 30 },
    { 0x001D, 6, 255, 97, 30 },
    { 0x001D, 1, 5, 99, 20 },
    { 0x001D, 0, 0, 174, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif
/* Ranks of medicine (item flag 4): herbs, sprays, the antiviral and recovery medicines. Each row: item id, the count
   range it holds, its rank, its fight bonus. */
#ifdef VERSION_F2
/* File 2 only. */
WeaponRank D_0083A020[18] = {
    { 0x012C, 1, 255, 134, 0 },
    { 0x012D, 1, 255, 160, 0 },
    { 0x012E, 1, 255, 161, 0 },
    { 0x0135, 1, 255, 90, 0 },
    { 0x012F, 1, 255, 95, 0 },
    { 0x0131, 1, 255, 91, 0 },
    { 0x0132, 1, 255, 96, 0 },
    { 0x0139, 1, 255, 159, 0 },
    { 0x0134, 1, 255, 89, 0 },
    { 0x0130, 1, 255, 92, 0 },
    { 0x0133, 1, 255, 94, 0 },
    { 0x0137, 1, 255, 157, 0 },
    { 0x013C, 1, 255, 135, 0 },
    { 0x0136, 4, 255, 88, 0 },
    { 0x0136, 1, 3, 93, 0 },
    { 0x013A, 1, 255, 158, 0 },
    { 0x013E, 1, 255, 162, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
/* File 1 only. */
WeaponRank D_0083A020[20] = {
    { 0x0138, 1, 255, 4, 0 },
    { 0x012C, 1, 255, 102, 0 },
    { 0x012D, 1, 255, 141, 0 },
    { 0x012E, 1, 255, 144, 0 },
    { 0x0135, 1, 255, 54, 0 },
    { 0x012F, 1, 255, 59, 0 },
    { 0x0131, 1, 255, 55, 0 },
    { 0x0132, 1, 255, 60, 0 },
    { 0x0139, 1, 255, 143, 0 },
    { 0x0134, 1, 255, 53, 0 },
    { 0x0130, 1, 255, 57, 0 },
    { 0x0133, 1, 255, 58, 0 },
    { 0x0137, 1, 255, 145, 0 },
    { 0x013D, 1, 255, 104, 0 },
    { 0x013C, 1, 255, 105, 0 },
    { 0x013B, 1, 255, 56, 0 },
    { 0x0136, 1, 255, 103, 0 },
    { 0x013A, 1, 255, 142, 0 },
    { 0x013E, 1, 255, 106, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif
/* Ranks of ammunition (item flags 0xC02): rounds, magazines, loaders and grenades. Each row: item id, the count range
   it holds, its rank, its fight bonus. */
#ifdef VERSION_F2
/* File 2 only. */
WeaponRank D_0083A0A0[38] = {
    { 0x00FA, 1, 14, 114, 0 },
    { 0x00FA, 15, 255, 63, 0 },
    { 0x00C8, 1, 255, 151, 0 },
    { 0x00C8, 0, 0, 180, 0 },
    { 0x00D2, 1, 255, 192, 0 },
    { 0x00D2, 0, 0, 179, 0 },
    { 0x0106, 1, 255, 193, 0 },
    { 0x00FE, 1, 4, 113, 0 },
    { 0x00FE, 5, 255, 60, 0 },
    { 0x00CB, 1, 255, 58, 0 },
    { 0x00CB, 0, 0, 185, 0 },
    { 0x00FB, 1, 255, 56, 0 },
    { 0x00FB, 1, 255, 110, 0 },
    { 0x00CC, 1, 255, 59, 0 },
    { 0x00CC, 0, 0, 186, 0 },
    { 0x00FC, 1, 255, 57, 0 },
    { 0x00FC, 1, 255, 111, 0 },
    { 0x00CD, 1, 255, 62, 0 },
    { 0x00CD, 0, 0, 184, 0 },
    { 0x00FD, 1, 255, 61, 0 },
    { 0x00FD, 1, 255, 112, 0 },
    { 0x00C9, 1, 255, 149, 0 },
    { 0x00C9, 0, 0, 181, 0 },
    { 0x00CA, 1, 255, 150, 0 },
    { 0x00CA, 0, 0, 182, 0 },
    { 0x00D3, 1, 255, 147, 0 },
    { 0x00D3, 0, 0, 178, 0 },
    { 0x00D1, 0, 0, 183, 0 },
    { 0x00D1, 1, 255, 148, 0 },
    { 0x00CF, 1, 255, 51, 0 },
    { 0x00CF, 0, 0, 187, 0 },
    { 0x00CE, 1, 255, 52, 0 },
    { 0x00CE, 0, 0, 188, 0 },
    { 0x0101, 1, 255, 107, 0 },
    { 0x0102, 1, 255, 108, 0 },
    { 0x0103, 1, 255, 109, 0 },
    { 0x00FF, 1, 255, 55, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
/* File 1 only. */
WeaponRank D_0083A0A0[37] = {
    { 0x00FA, 1, 255, 108, 0 },
    { 0x00FE, 1, 255, 120, 0 },
    { 0x0106, 1, 255, 132, 0 },
    { 0x0105, 1, 255, 128, 0 },
    { 0x0103, 1, 255, 126, 0 },
    { 0x0101, 1, 255, 124, 0 },
    { 0x00FC, 1, 255, 118, 0 },
    { 0x00FB, 1, 255, 116, 0 },
    { 0x00C8, 1, 255, 109, 0 },
    { 0x00C8, 0, 0, 164, 0 },
    { 0x00C9, 1, 255, 110, 0 },
    { 0x00C9, 0, 0, 165, 0 },
    { 0x00CC, 1, 255, 117, 0 },
    { 0x00CC, 0, 0, 170, 0 },
    { 0x00D1, 0, 0, 167, 0 },
    { 0x00D1, 1, 255, 112, 0 },
    { 0x00CF, 1, 255, 122, 0 },
    { 0x00CF, 0, 0, 172, 0 },
    { 0x00CE, 1, 255, 123, 0 },
    { 0x00CE, 0, 0, 173, 0 },
    { 0x00FD, 1, 255, 114, 0 },
    { 0x0102, 1, 255, 125, 0 },
    { 0x0104, 1, 255, 127, 0 },
    { 0x0100, 1, 255, 130, 0 },
    { 0x0107, 1, 255, 119, 0 },
    { 0x00D2, 1, 255, 131, 0 },
    { 0x00D2, 0, 0, 163, 0 },
    { 0x00D0, 1, 255, 121, 0 },
    { 0x00D0, 0, 0, 171, 0 },
    { 0x00CA, 1, 255, 111, 0 },
    { 0x00CA, 0, 0, 166, 0 },
    { 0x00CB, 1, 255, 115, 0 },
    { 0x00CB, 0, 0, 169, 0 },
    { 0x00CD, 1, 255, 113, 0 },
    { 0x00CD, 0, 0, 168, 0 },
    { 0x00FF, 1, 255, 129, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif
/* Ranks of the other things that are no weapon (lighter, bottles, broken guns, battery). Each row: item id, the count
   range it holds, its rank, its fight bonus. */
#ifdef VERSION_F2
/* File 2 only. */
WeaponRank D_0083A180[13] = {
    { 0x01A2, 1, 255, 12, 0 },
    { 0x01A3, 1, 255, 13, 0 },
    { 0x01A4, 1, 255, 14, 0 },
    { 0x01C2, 1, 255, 137, 0 },
    { 0x01C3, 1, 255, 164, 0 },
    { 0x01C4, 1, 255, 136, 0 },
    { 0x01C7, 1, 255, 144, 0 },
    { 0x00A0, 1, 255, 72, 0 },
    { 0x01C5, 1, 255, 170, 0 },
    { 0x01C6, 1, 255, 169, 0 },
    { 0x01C8, 1, 255, 171, 0 },
    { 0x009B, 1, 255, 163, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#else
/* File 1 only. */
WeaponRank D_0083A180[8] = {
    { 0x01C2, 1, 255, 158, 0 },
    { 0x01C3, 1, 255, 160, 0 },
    { 0x01C6, 1, 255, 147, 0 },
    { 0x01C8, 1, 255, 157, 0 },
    { 0x01C7, 1, 255, 161, 0 },
    { 0x01C4, 1, 255, 159, 0 },
    { 0x01C5, 1, 255, 162, 0 },
    { 0xFFFF, 0, 0, 0, 0 },
};
#endif
s16 sum_compatible_item_quantities(DrawObjFull *obj, u8 slot);

/* A fight plan's task chooser, by chance. You see the partner either fire at the enemy or move about. Called by
   the plans (fighting_plans.c) when they choose a task. It reads the plan's row of the plan-chance table D_00839500:
   a percent chance by the danger band the fight began with (kept in unk104C[4]); in mode 1, when the enemy faces
   the partner, the row's second set. If the chance comes up: task 60 (aim and wait for reach, moving reason 6) when
   a second chance (the task-60 chance, the row's number at byte 0x30, which the code reads as D_00839530) also comes
   up and Partner_ClassifyHeldItem gives 0 (the hand is empty or holds an item with a count left, such as a loaded
   gun), answering 0; else task 200, move about (reason 2), answering 1. Otherwise task 50, fire (reason 1),
   answering 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 select_policy_task_random(DrawObjFull *obj, s32 mode) {
    f32 *odds = D_00839500[obj->unk103E].unk0[0];
    DrawObjFull *t;
    s16 a;

    /* Mode 1: the second set of chances when the enemy faces the partner. */
    if (mode == 1) {
        t = obj->watched;
        if (t != NULL) {
            a = Geom_HeadingTo(obj->pos, t->pos);
            /* The enemy faces the partner: its heading is within a quarter turn of the line to the partner.
               Written this way so it rebuilds the original exactly; the game plays the same. Code note: the answer
               is cut to a byte, which keeps the original's form of the test. */
            if ((u8)((u16)(s16)(t->rot[1] - a + 0x4000) < 0x8001)) {
                odds = D_00839500[obj->unk103E].unk0[1];
            }
        }
    }
    /* The chance for the danger band the fight began with. */
    if ((f32)((random_number(1) & 0xFFFF) % 100) < odds[obj->unk104C[4]]) {
        if ((f32)((random_number(1) & 0xFFFF) % 100) < D_00839530[obj->unk103E].chance
                && !Partner_ClassifyHeldItem(obj)) {
            obj->moveReason = 6;
            obj->thinkStep[1] = 0x3C;
            return 0;
        }
        obj->moveReason = 2;
        obj->thinkStep[1] = 0xC8;
        return 1;
    }
    obj->moveReason = 1;
    obj->thinkStep[1] = 0x32;
    return 0;
}

/* Moving row 2 of the fight's moving rows (jtbl_00839CA0, aiming_and_keeping_distance.c: 0 nothing, 1 raise the
   weapon, 2 fire, 3 stand, 4 to 7 the combined rows), fire: presses the buttons for one shot, as a player's pad
   would. You see the partner raise its weapon and shoot. Runs every frame while a fight action has it fire (moving
   rows 4, 6 and 7 call it). Parts:
     1 hold the aim button until the partner stands aiming (motion kind 0x80) and is ready, then press the use button
       (CTRL_USE_ITEM, button 0x800);
     2 once ready again, by Partner_ClassifyHeldItem: 0 press the action button (the shot), 1 press the run button
       (Kevin and George with an empty item), 2 (or when the aim mark unkCDC is 0xFF, "aim just started or
       ended") give up and clear the timers;
     3 a rapid-fire weapon (flag 8) with rounds left keeps the action button held, counting a shot off the shots
       left (countdown) each time the fire timer (timer0) reaches 0; it ends when the partner stops aiming or its aim
       step (act[1], 1 while aiming) changes.
   Answers 1 when done. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_StepFireWeapon(DrawObjFull *obj) {
    s32 k;

    switch (obj->moveSubStep[2]) {
    case 0:
        obj->moveSubStep[2]++;
        /* no break: part 1 starts in the same frame */
    case 1: /* part 1: aim; once aiming (motion kind 0x80) and ready, press button 0x800 */
        obj->ctrl.cur |= CTRL_AIM;
        if (obj->motionKind == 0x80) {
            if (obj->act[1] == 1 || (obj->act[1] == 0 && !(gWeapons[(u16)obj->weaponKind].flags & 2))) {
                obj->moveSubStep[2]++;
                obj->ctrl.pressed |= CTRL_USE_ITEM;
            }
        }
        break;
    case 2: /* part 2: still aiming; once ready, press the button for what is in hand */
        obj->ctrl.cur |= CTRL_AIM;
        if (obj->motionKind == 0x80) {
            if (obj->act[1] == 1 || (obj->act[1] != 10 && !(gWeapons[(u16)obj->weaponKind].flags & 2))) {
                obj->moveSubStep[2]++;
                k = Partner_ClassifyHeldItem(obj);
                if (obj->unkCDC == 0xFF) {
                    k = 2;
                }
                switch (k) {
                case 0: /* the action button: the shot */
                    obj->ctrl.pressed |= CTRL_CONFIRM;
                    obj->ctrl.prev[0] &= ~0x20;
                    break;
                case 1: /* the run button */
                    obj->ctrl.pressed |= CTRL_RUN;
                    obj->ctrl.prev[0] &= ~0x10;
                    break;
                case 2: /* nothing it can use: give up */
                default:
                    obj->holdTimer = 0;
                    obj->countdown = 0;
                    obj->moveSubStep[2] = 0xFF;
                    break;                }
            }
        }
        break;
    case 3: /* part 3: a weapon of flag 8 keeps the action button held for its shots (countdown) */
        obj->ctrl.cur |= CTRL_AIM;
        if ((gWeapons[(u16)obj->weaponKind].flags & 8) && gRoomItems[obj->handItem].count != 0) {
            if (obj->countdown != 0) {
                obj->ctrl.cur |= CTRL_CONFIRM;
            }
            if (obj->timer0 == 0 && obj->countdown != 0) {
                obj->countdown--;
            }
        }
        if (obj->motionKind != 0x80 || obj->act[1] != 1) {
            break;
        }
        /* no break: it stopped aiming, so the step is done */
    default:
        obj->moveSubStep[2] = 0xFF;
        break;
    }
    if (obj->moveSubStep[2] == 0xFF) {
        obj->moveSubStep[2] = 0;
        return 1;
    }
    return 0;
}

/* Whether the watched enemy is in the weapon's reach, measured from bone 11 of the partner's body model (one fixed
   point of the model) to the enemy's aimed-at bone. The reach is the weapon's own (the reach table D_006E594B, in
   hundreds of game units), 100 game units when Partner_ClassifyHeldItem gives 1 (Kevin or George with an empty
   item), at least 200 against the Queen Leech (enemy kind 0x13), and 100 more in moving reason 6 with a weapon that
   takes no rounds (no flag 0x10). Answers 1 at once when the partner already has that enemy as its
   target. Called by the fight tasks and actions every frame they check reach.
   Name: worked out from what it does.
   How the games differ: File 2 also copes with an enemy that has no model (it uses the enemy's position).
   Games: Both games.
   Versions: Japanese. */
s32 single_target_within_descriptor_reach(DrawObjFull *obj) {
    DrawObjFull *t = obj->watched;
    s32 k = Partner_ClassifyHeldItem(obj);
    f32 *b;
    f32 lim;
    PartnerModel *m;
    f32 step;
    u8 *a;
#ifdef VERSION_F2
    u8 **bones;
#endif

    /* Already its target: in reach. */
    if (obj->hasTarget != 0 && obj->targetId == (s32)obj->watched) {
        return 1;
    }
    /* The reach: 100 game units, or the weapon's own (in hundreds of game units). */
    step = 100.0f;
    if (k == 1) {
        lim = step;
    } else {
        lim = 100.0f * (f32)(u32)D_006E594B[(u16)obj->weaponKind][0];
    }
    if (t->kind == 0x13 && lim < 200.0f) {
        lim = 200.0f;
    }
    if (obj->moveReason == 6 && k == 0 && !(gWeapons[(u16)obj->weaponKind].flags & 0x10)) {
        lim += step;
    }
#ifdef VERSION_F2
    /* File 2 also takes the position when the watched character has no model */
    m = (PartnerModel *)t->model;
    bones = m->bone;
    if (m == NULL) {
        b = t->pos;
    } else if (m->bone[0] != NULL) {
        b = (f32 *)(bones[t->unk550[1]] + 0x30);
    } else {
        b = t->pos;
    }
    if (lim > flvecCalcDistance((f32 *)(((PartnerModel *)obj->model)->bone[11] + 0x30), b)) {
        return 1;
    }
    return 0;
#else
    a = ((PartnerModel *)obj->model)->bone[11];
    m = (PartnerModel *)t->model;
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the bone's place is
       found by adding plain numbers in the original's order, through one working number. */
    b = (f32 *)m->bone;
    if (m->bone[0] != NULL) {
        b = (f32 *)(*(u8 **)((s32)b + t->unk550[1] * 4) + 0x30);
    } else {
        b = t->pos;
    }
    if (lim > flvecCalcDistance((f32 *)(a + 0x30), b)) {
        return 1;
    }
    return 0;
#endif
}

/* What the partner can do with the item in hand: 0 when it holds nothing, or an item with a count left (it can
   fire); for an item with a count of 0 (used up), 1 for Kevin and George (File 2: and David), who then press the
   run button in place of firing and count a short reach, and 2 for the others, who then move about instead of
   fighting. Called by the
   fire, reach and task-choosing code here. Name: worked out from what it does.
   How the games differ: File 2 adds David to the 1s.
   Games: Both games.
   Versions: Japanese. */
static s32 Partner_ClassifyHeldItem(DrawObjFull *obj) {
    s32 item = obj->handItem;

    if (item == 0) {
        return 0;
    }
    if (gRoomItems[(u8)item].count != 0) {
        return 0;
    }
    switch (obj->character) {
    case CHARACTER_KEVIN:
        return 1;
    case CHARACTER_GEORGE:
        return 1;
#ifdef VERSION_F2
    case CHARACTER_DAVID:
        return 1;
#endif
    }
    return 2;
}

/* A fight plan's first task chooser: when Partner_ClassifyHeldItem gives 2 (a used-up item in hand, not Kevin or
   George), the plan takes task 200, move about (moving reason 2), and it answers 1; else 0. Name: worked out from what
   it does (first given by a fan's label list; "empty record" there is the used-up item).
   Games: Both games.
   Versions: Japanese. */
s32 select_single_empty_record_fallback_task(DrawObjFull *obj) {
    if (Partner_ClassifyHeldItem(obj) == 2) {
        obj->moveReason = 2;
        obj->thinkStep[1] = 0xC8;
        return 1;
    }
    return 0;
}

/* Which item the partner carries that can reload weapon w. Only a weapon of flag 0x10 (one that takes rounds) that
   is not full can be reloaded. It picks the carried item whose combine kind with the weapon is 12 (a magazine or
   loader, swapped whole) that holds the most rounds, more than the weapon has; else the one of combine kind 1 or 22
   (loose rounds) with the most. Answers its slot, or 0 when the weapon is full or
   nothing fits. Called when the partner thinks of reloading (using_items.c, picking_up_items.c).
   Name: worked out from what it does.
   How the games differ: File 2 hands the capsule shooters (items 15 to 18) to Partner_ChooseCapsuleMedicine.
   Games: Both games.
   Versions: Japanese. */
u8 Partner_FindReloadItem(DrawObjFull *obj, u8 w) {
    u8 slots[8];
    s16 have;
    s32 i;
    u8 gun = 0;
    u8 box = 0;
    s8 k;
    s16 most = 0;
    s32 n;
    s16 boxes = 0;

    /* Only a weapon that takes rounds, and is not full. */
    k = ItemSlot_GetWeapon(w);
    if (k == 0 || !(gWeapons[k].flags & 0x10)) {
        return 0;
    }
    have = gRoomItems[w].count;
    if (!(have < (s16)ItemSlot_GetFullCount(w))) {
        return 0;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
#ifdef VERSION_F2   /* File 2 handles items 0xF to 0x12 apart */
    if (gRoomItems[w].itemId >= 0xF && gRoomItems[w].itemId < 0x13) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the pick goes
           through gun, which gives the original its registers */
        gun = Partner_ChooseCapsuleMedicine(obj, w);
        return gun;
    }
#endif
    for (i = 0; i < n; i++) {
        ItemSlot *e;
        u8 *p = &slots[i];
        if (*p != 0 && *p != w) {
            e = &gRoomItems[*p];
            if (e != NULL && e->active != 0) {
                /* kind 12: rounds that load straight in (the fullest, if fuller than the weapon); kind 1 or 0x16:
                   the next choice */
                s16 c = Item_GetCombineKind(w, *p);
                if (c == 12 && have < e->count && most < e->count) {
                    gun = *p;
                    most = e->count;
                } else if (c == 1 || c == 0x16) {
                    if (boxes < e->count) {
                        box = *p;
                        boxes = e->count;
                    }
                }
            }
        }
    }
    if (gun == 0) {
        if (box != 0) {
            gun = box;
        }
    }
    return gun;
}

/* How much the partner wants the item in slot, as a rank (lower is better; 255, 0xFF, never). Items numbered 10000
   or more (the scenario's key items), or whose must-keep byte (byte 0x15 of the item info) is above 0, rank 3 minus
   that byte while someone owns them, else 255. Otherwise the rank tables above (D_00839D50 and the tables after it),
   by the item's number and count: the medicine table (item flag 4), the ammunition table (flags 0xC02) and the
   other-things table for items that are no weapon (and the First Aid Spray); for weapons, by class (flags 0xF000):
   close-range, handguns, shotguns and the bigger guns, then the sprays and special guns. Kevin ranks .45 Auto Rounds
   107 (0x6B). Called wherever the partner picks, keeps or drops items.
   Name: worked out from what it does.
   How the games differ: File 2 also treats the Lighter as no weapon, and Kevin ranks .45 Auto Rounds 53 (0x35) and
   .45 Auto Magazines 54 (0x36).
   Games: Both games.
   Versions: Japanese. */
u8 get_single_inventory_priority_byte(DrawObjFull *obj, u8 slot) {
    u8 rank;
    ItemSlot *e;
    s32 i;
    WeaponRank *t;

    rank = 0xFF;
    e = &gRoomItems[slot];
    if (e == NULL || e->active == 0) {
        return 0xFF;
    }
    /* Items numbered 10000 or more, or with the must-keep byte set: 3 minus that byte while owned. */
    if (e->itemId >= 10000 || ItemSlot_GetInfo(slot)[0x15] > 0) {
        if ((u16)e->owner > 0) {
            return 3 - ItemSlot_GetInfo(slot)[0x15];
        }
        return 0xFF;
    }
#ifdef VERSION_F2   /* File 2: one more such item, and other ranks for the two special ones */
    if (ItemSlot_GetWeapon(slot) == 0 || e->itemId == 0x135 || e->itemId == 0x1C2) {
        if (obj != NULL && obj->character == 0) {
            if (e->itemId == 0x106) {
                return 0x35;
            }
            if (e->itemId == 0xD2) {
                return 0x36;
            }
        }
#else
    if (ItemSlot_GetWeapon(slot) == 0 || e->itemId == 0x135) {
        if (obj != NULL && obj->character == 0 && e->itemId == 0x106) {
            return 0x6B;
        }
#endif
        /* No weapon: the medicine, ammunition or other-things table. */
        if (ItemSlot_TestFlags(slot, 4) != 0) {
            t = D_0083A020;
        } else if (ItemSlot_TestFlags(slot, 0xC02) != 0) {
            t = D_0083A0A0;
        } else {
            t = D_0083A180;
        }
    } else {
        /* A weapon: the table for its class. */
        switch (ItemSlot_TestFlags(slot, 0xF000)) {
        case 0x1000:
            t = D_00839D50;
            break;
        case 0x2000:
            t = D_00839DF0;
            break;
        case 0x4000:
            t = D_00839ED0;
            break;
        case 0x8000:
            t = D_00839FD0;
            break;
        default:
            return 0xFF;
        }
    }
#ifdef VERSION_F2
    if (t == NULL) {
        return 0xFF;
    }
#endif
    /* The first row with this id whose count range holds the item's count (0xFFFF ends the table). */
    for (i = 0; t[i].id != 0xFFFF; i++) {
        if (e->itemId == t[i].id && !(e->count < (s16)t[i].min) && !(e->count > (s16)t[i].max)) {
            rank = t[i].rank;
            break;
        }
    }
    return rank;
}

/* Picks another weapon of the partner's to reload, when its enemy is farther than its character's keep range
   (gPartnerKeepRange). It looks at the weapons it carries (Kevin and Mark also their extra item slot), not the one
   in hand; with an enemy about, only those with no more than gPartnerReloadBelow rounds. Of those
   Partner_FindReloadItem can reload, it takes the one whose reload item ranks best. Answers 1 and writes the weapon
   to *item, else 0. gPartnerReloadBelow is each character's "few rounds left" count. Called by Partner_ChooseWeapon.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_PickWeaponToReload(DrawObjFull *obj, u8 *item) {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    /* match: this order sets the registers. */
    s32 i;
    s32 n;
    u8 best = 0;
    u8 rank = 0xFF;
    f32 dist = 10000;
    u8 c;
    u8 slots[8];
#else
    u8 rank = 0xFF;
    u8 slots[8];
    s32 i;
    s32 n;
    u8 best = 0;
    f32 dist = 10000;
    u8 c;
#endif

    if ((u8)obj->dangerEnemy != 0xFF) {
        dist = gPlayerRelations[obj->kind][(u8)obj->dangerEnemy].dist;
    }
    /* Never while its enemy is within the character's keep range. */
    if (dist <= gPartnerKeepRange[obj->character]) {
        return 0;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
    c = obj->character;
    if (c == 0 || c == 1) {
        if (obj->extraItems[0] != 0 && obj->extraItems[0] != obj->handItem) {
            slots[n] = obj->extraItems[0];
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && *p != obj->handItem) {
            u8 w = Partner_FindReloadItem(obj, *p);
            if (w != 0) {
                /* with an enemy about, only a weapon low on rounds */
                if ((u8)obj->dangerEnemy != 0xFF && gRoomItems[*p].count > gPartnerReloadBelow[obj->character]) {
                    continue;
                }
                {
                    u8 v = get_single_inventory_priority_byte(obj, w);
                    if (v < rank) {
                        best = *p;
                        rank = v;
                    }
                }
            }
        }
    }
    if (best > 0) {
        *item = best;
        return 1;
    }
    return 0;
}

/* Which weapon the partner should have in hand. You see the partner change weapons between fights. Called by
   picking_up_items.c and going_to_other_rooms.c. First a weapon to reload (Partner_PickWeaponToReload) answers 1.
   Else it ranks every weapon it carries (Kevin and Mark also their extra slot, David also the knives of his in his
   extra slots), leaving out the First Aid Spray and the Ampoule Shooter. When the best is a gun with no rounds,
   the keep-in-hand table (D_0083A290: yes-or-no marks by character, the enemy's distance band, 200 game units or
   nearer, up to 500, farther, or no enemy, and the rounds carried, 0 to 3) says whether to keep it in hand anyway.
   Answers 2 ("keep the empty gun"), 1 ("change to *item": it writes the best weapon there when that is not the item
   in hand), or 0 ("keep what is in hand"). Picking_up_items.c turns answer 1 into goal 8 (change weapon).
   Name: worked out from what it does.
   How the games differ: File 2 stops at once when the partner's items are dropped (flag 0x2000000, which
   Char_DropHeldItems puts on) or with its File 2 mark 4 (at 0x10BA; what puts that on is not known yet), leaves out
   the Mine Detector and the Detonator Switch instead of the Ampoule Shooter, and ranks the capsule shooters with
   Partner_RankCapsuleShooter.
   Games: Both games.
   Versions: Japanese. */
s32 Partner_ChooseWeapon(DrawObjFull *obj, u8 *item) {
    u8 slots[8];
    RangeBits bits;
    f32 dist;
    s32 i;
    s32 n;
    u8 rank = 0xFF;
    s32 r;
    u8 best;
    u8 c;
    s8 k;
    s8 bit;

    r = 0;
    best = 0;
#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or its unk10BA 4; it leaves out items 0x13 and 0x6C instead
                       of 0x20, and ranks items 0xF-0x12 by Partner_RankCapsuleShooter */
    if (obj->flags & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 4) {
        return 0;
    }
#endif
    /* A weapon to reload comes first. */
    *item = obj->handItem;
    if ((s8)Partner_PickWeaponToReload(obj, item) != 0) {
        return 1;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
    c = obj->character;
    if (c == 0 || c == 1) {
        if (obj->extraItems[0] != 0) {
            slots[n] = obj->extraItems[0];
            n++;
        }
    } else if (c == 4) { /* David: also his knives in the extra slots */
        for (i = 0; i < 4; i++) {
            u8 x = obj->extraItems[1 + i];
            if (x != 0 && gRoomItems[x].itemId == 0x197) {
                slots[n] = x;
                n++;
            }
        }
    }
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && ItemSlot_TestFlags(*p, 1) != 0) {
            u16 id = gRoomItems[*p].itemId;
#ifdef VERSION_F2
            if (id != 0x135 && id != 0x13 && id != 0x6C) {
                u8 v;

                if (id >= 0xF && id < 0x13) {
                    v = Partner_RankCapsuleShooter(obj, *p);
                } else {
                    v = get_single_inventory_priority_byte(obj, *p);
                }
#else
            if (id != 0x135 && id != 0x20) {
                u8 v = get_single_inventory_priority_byte(obj, *p);
#endif
                if (v < rank) {
                    best = *p;
                    rank = v;
                }
            }
        }
    }
    if (best == 0) {
        return 0;
    }
    /* The best is a gun with no rounds: D_0083A290 says whether to keep it in hand anyway (2). */
    if (gRoomItems[best].count <= 0) {
        k = ItemSlot_GetWeapon(best);
        if (k != 0 && (gWeapons[k].flags & 0x10)) {
            dist = 10000;
            bits = D_0083A290;
            if ((u8)obj->dangerEnemy != 0xFF) {
                dist = gPlayerRelations[obj->kind][(u8)obj->dangerEnemy].dist;
            }
            {
                s16 q = sum_compatible_item_quantities(obj, best);

                k = q < 3 ? q : 3;
            }
            if (dist == 10000) {
                bit = obj->character * 4 + 3;
            } else if (!(dist <= 500.0f)) {
                bit = obj->character * 4 + 2;
            } else if (!(dist <= 200.0f)) {
                bit = obj->character * 4 + 1;
            } else {
                bit = obj->character * 4;
            }
            if ((1 << bit) & bits.v[k]) {
                r = 2;
            }
            /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the answer is
               kept as a full number and only its lowest byte read, as the original does. */
            if ((s8)r == 2) {
                return obj->handItem != 0 ? 2 : 0;
            }
            if (obj->handItem == 0) {
                return 0;
            }
        }
    }
    if (obj->handItem != best) {
        *item = best;
        return 1;
    }
    return r;
}

/* The fight bonus for the item in hand (points added to the risk score), from the weapon rank tables' last column
   (byte 5 of each row) by its number and count: 5 with nothing in hand, 0 for anything that is not a weapon of the
   four classes (close range, handgun, shotgun, bigger gun). Called by Partner_ScoreRisk.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s8 get_single_item_signed_policy_score(u8 item) {
    s8 r = 0;
    ItemSlot *it;
    s32 i;
    WeaponRank *t;

    if (item == 0) {
        return 5;
    }
    it = &gRoomItems[item];
    if (it == NULL || !it->active) {
        return 0;
    }
    switch (ItemSlot_TestFlags(item, 0xF000)) {
    case 0x1000:
        t = D_00839D50;
        break;
    case 0x2000:
        t = D_00839DF0;
        break;
    case 0x4000:
        t = D_00839ED0;
        break;
    case 0x8000:
        t = D_00839FD0;
        break;
    default:
        return 0;
    }
    for (i = 0; t[i].id != 0xFFFF; i++) {
        if (it->itemId == t[i].id && it->count >= (s16)t[i].min && it->count <= (s16)t[i].max) {
            r = t[i].unk5;
            break;
        }
    }
    return r;
}

/* The rank (get_single_inventory_priority_byte, for no particular character) of a weapon item; 0xFF for none or
   no weapon. Called by the fight code to see if the item in hand changed. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 get_item_priority_no_actor(u8 item) {
    u8 score = 0xFF;

    if (item == 0) {
        return 0xFF;
    }
    if (ItemSlot_TestFlags(item, 1)) {
        score = get_single_inventory_priority_byte(NULL, item);
    }
    return score;
}

/* How many rounds the partner carries for item: the counts of its other items whose combine kind with it is 1 or
   12 (loose rounds or a magazine for it).
   Called by Partner_ChooseWeapon. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s16 sum_compatible_item_quantities(DrawObjFull *obj, u8 item) {
    u8 slots[8];
    s32 i;
    s32 n;
    s16 sum;
    s16 k;

    sum = 0;
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif

    for (i = 0; i < n; i++) {
        if (slots[i] != 0 && slots[i] != item) {
            k = Item_GetCombineKind(item, slots[i]);
            if (k == 1 || k == 0xC) {
                sum += gRoomItems[slots[i]].count;
            }
        }
    }
    return sum;
}

/* Item-choosing rule 1 (row 0 of the rule table D_0083A1D0): of the n items, the best-ranked weapon that takes
   rounds (weapon flag 0x10);
   else the best-ranked other weapon. The First Aid Spray and (File 1) the Ampoule Shooter do not count. Answers its
   place in the list, or -1. Used when the partner chooses which items to keep (picking_up_items.c).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s8 select_index_by_compat_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 k;
    s8 shot = -1;
    s8 other = -1;
    u8 bestOther = 0xFF;
    u8 bestShot = 0xFF;
    u8 score;
    u16 id;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 1)) {
            id = gRoomItems[items[i]].itemId;
#ifdef VERSION_F2
            if (id != 0x135) {
#else
            if (id != 0x135 && id != 0x20) {
#endif
                k = ItemSlot_GetWeapon(items[i]);
                if (k != 0) {
                    score = get_single_inventory_priority_byte(obj, items[i]);
                    if (gWeapons[k].flags & 0x10) {
                        if (score < bestShot) {
                            bestShot = score;
                            shot = i;
                        }
                    } else if (score < bestOther) {
                        bestOther = score;
                        other = i;
                    }
                }
            }
        }
    }
    if (shot < 0) {
        if (other >= 0) {
            shot = other;
        }
    }
    return shot;
}

/* Item-choosing rule 2 (row 1 of the rule table D_0083A1D0): of the n items, the best-ranked weapon (item flag 1),
   leaving out the First Aid Spray and (File 1) the Ampoule Shooter. Answers its place in the list, or -1. Used when
   the partner chooses which items to keep and which to bring the player. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s8 select_single_mask_one_index_by_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;
    u16 id;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 1)) {
            id = gRoomItems[items[i]].itemId;
#ifdef VERSION_F2
            if (id != 0x135) {
#else
            if (id != 0x135 && id != 0x20) {
#endif
                score = get_single_inventory_priority_byte(obj, items[i]);
                if (score < best) {
                    best = score;
                    found = i;
                }
            }
        }
    }
    return found;
}

/* Item-choosing rule 3 (row 2 of the rule table D_0083A1D0): of the n items, the best-ranked medicine (item flag 4).
   Answers its place in the list, or -1. Used when the partner chooses which items to keep and which to bring the
   player. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s8 select_mask4_index_by_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 4)) {
            score = get_single_inventory_priority_byte(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}

/* Item-choosing rule 4 (row 3 of the rule table D_0083A1D0): of the n items, the best-ranked ammunition (any of the
   item flags 2, 0x400 and 0x800) that is not empty. Answers its place in the list, or -1. Used when the partner
   chooses which items to keep and which to bring the player. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s8 select_single_nonempty_mask_c02_index(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && gRoomItems[items[i]].count != 0 && ItemSlot_TestFlags(items[i], 0xC02)) {
            score = get_single_inventory_priority_byte(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}

/* Item-choosing rule 5 in File 1 (row 4 of the rule table D_0083A1D0; File 2: row 5, rule 6): of the n items,
   the best-ranked one with any of the item flags 8, 0x10 and 0x200 (what sort of item these mark is not named yet).
   Answers its place in the list, or -1. Used when the partner chooses which items to keep. Name: worked out from
   what it does.
   Games: Both games.
   Versions: Japanese. */
s8 select_single_mask_218_index_by_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 0x218)) {
            score = get_single_inventory_priority_byte(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}
