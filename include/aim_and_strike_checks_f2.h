/* FILE 2 ONLY | include > aim_and_strike_checks_f2.h */
#ifndef AIM_AND_STRIKE_CHECKS_F2_H
#define AIM_AND_STRIKE_CHECKS_F2_H

#include "common.h"
#include "options.h"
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

extern ComboTimes *D_007293F8[];    /* by weapon stance */
extern WeaponFlags gWeapons[];
extern s8 gRoomItems[][0x3C];     /* byte 0: whether it is there */
extern s16 gRoomItemCount[][0x1E];
extern WeaponRowKind D_006E5945[];

s32 Char_CheckZonesAndIdle();
s32 Char_StepReadyWeapon();
void Char_SaveStart();
s32 Char_CheckWalkWithWeapon();
s32 Char_StartOwnSpecialStep();
s32 Char_PickAimTarget();

s32 Char_CheckReadyWeapon(DrawObjFull *o);
s32 Char_CheckAimTurnLeft(DrawObjFull *o);
s32 Char_CheckAimTurnRight(DrawObjFull *o);
s32 Char_CheckNextStrike(DrawObjFull *o);

extern f32 D_00717600[];

s32 Actor_IsTargetGoneOrDisabled();
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
u16 Player_GetStickHeading();
void *Actor_FindByNumber(u8 id);
s32 Char_TakeOutItem();
void Player_UpdateGunElevation();
s32 select_resource_use_action_from_quantity_class_template_and_character_flags();
void func_00631CE0();
void Char_SendUpdate();
s16 Geom_HeadingTo();
void Angle_Ease(s16 *, s16 *, s16 *, f32, f32);
s32 Char_StepReadyWeapon(DrawObjFull *o);
s32 Char_CheckWalkWithWeapon(DrawObjFull *o);

#endif
