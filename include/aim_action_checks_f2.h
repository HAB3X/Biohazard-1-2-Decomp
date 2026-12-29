/* FILE 2 ONLY | include > aim_action_checks_f2.h */
#ifndef AIM_ACTION_CHECKS_F2_H
#define AIM_ACTION_CHECKS_F2_H

#include "char_step_helpers_f2.h"
#include "row_views_f2.h"

extern WeaponRowKind D_006E5945[];

s32 Char_CheckZonesAndIdle();
s32 Char_StepReadyWeapon();
s32 Char_CheckAimTurnRight();
s32 Char_CheckAimTurnLeft();
s32 Char_CheckNextStrike();
s32 Char_CheckReadyWeapon();
s32 Char_ItemStepReady();
s32 Char_ItemStepRepeatUseNarrow();
s32 Char_StartAction2Step1OnControl();
s32 Char_StepHoldFire();
s32 Char_StepStandingReady();
s32 Player_CheckConfirmAimRelease();
s32 Player_CheckIdle();
s32 Player_CheckIdleOrReadyWeapon();
s32 Yoko_CheckSpecialAction();
s32 Jim_CheckSpecialAction();
s32 Char_AimCheckNone();
s32 Player_CheckIdleReloadOrStand();
s32 Player_CheckIdleB();
s32 Player_CheckIdleOrReadyWeaponB();
s32 Char_CheckWalkWithWeapon();
s32 func_00604E00();
s32 func_00605130();
s32 func_00605170();
s32 func_00605220();
void func_00631CE0();
s32 route_actor_phase2_3_request_release();
s32 Mark_CheckSpecialAction();

s32 Char_CheckNextBlow(DrawObjFull *o);
void Char_CheckAimStep(DrawObjFull *o);

#endif
