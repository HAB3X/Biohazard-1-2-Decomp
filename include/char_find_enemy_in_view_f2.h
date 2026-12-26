/* FILE 2 ONLY | include > char_find_enemy_in_view_f2.h */
#ifndef CHAR_FIND_ENEMY_IN_VIEW_F2_H
#define CHAR_FIND_ENEMY_IN_VIEW_F2_H

#include "common.h"
#include "vu0.h"

typedef struct {
    f32 m[3][4];        /* 0x00 */
    Vec3 at;            /* 0x30 */
    f32 w;              /* 0x3C */
} Bone;

/* A model, as far as its bones. */
typedef struct {
    u8 unk0[0x820];
    Bone *bone[64];
} ViewModel;

/* Someone who looks, or is seen. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 type;            /* 0x02 */
    u8 no;              /* 0x03 */
    u8 unk4[0x34-4];
    ViewModel *model;       /* 0x34 */
    Vec3 pos;           /* 0x38 */
    u8 unk44[0x92-0x44];
    s16 turn;           /* 0x92 */
    u8 unk94[0x54E-0x94];
    u8 headBone;        /* 0x54E */
    u8 unk54F[0xCB0-0x54F];
    s32 status;         /* 0xCB0 */
    u8 unkCB4[0xDB0-0xCB4];
} ViewingCharacter;

/* How far someone is, where, and whether something is between. */
typedef struct {
    f32 dist;           /* 0x00 */
    s16 angle;          /* 0x04 */
    u8 blocked;         /* 0x06 */
    u8 unk7;
} RelationRow;

extern u8 gEnemiesNearPlayer[][50];
extern u8 gEnemiesNearNpc[][50];
extern RelationRow gPlayerRelations[][50];
extern RelationRow gNpcRelations[][50];
extern ViewingCharacter gEnemyPool[];

f32 flAbs(f32);
s16 Geom_HeadingTo();

ViewingCharacter *Char_FindEnemyInView(ViewingCharacter *o, s32 how, s16 view, u8 nth, f32 range);

#endif
