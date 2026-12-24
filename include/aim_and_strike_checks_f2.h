/* FILE 2 ONLY | include > aim_and_strike_checks_f2.h */
#ifndef AIM_AND_STRIKE_CHECKS_F2_H
#define AIM_AND_STRIKE_CHECKS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

typedef struct {
    f32 from;           /* 0x00 */
    f32 to;             /* 0x04 */
    f32 from2;          /* 0x08 */
    f32 to2;            /* 0x0C */
    f32 from3;          /* 0x10 */
    f32 to3;            /* 0x14 */
} ComboTimes;

typedef struct {
    u8 kind;
    u8 unk1[0x43];
} WeaponRowKind;

extern ComboTimes *D_007293F8[];    /* by weapon stance */
extern WeaponFlags gWeapons[];
extern s16 gRoomItemCount[][0x1E];
extern WeaponRowKind D_006E5945[];

s32 Char_CheckZonesAndIdle();
s32 Char_StepReadyWeapon();
void Char_SaveStart();
void func_00556720();
s32 Char_StartOwnSpecialStep();
s32 Char_PickAimTarget();

s32 Char_CheckReadyWeapon(DrawObjFull *o);
s32 Char_CheckAimTurnLeft(DrawObjFull *o);
s32 Char_CheckAimTurnRight(DrawObjFull *o);
s32 Char_CheckNextStrike(DrawObjFull *o);

#endif
