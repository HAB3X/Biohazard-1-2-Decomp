/* FILE 1 ONLY | include > char_step_ready_weapon_f1_decls.h */
#ifndef CHAR_STEP_READY_WEAPON_F1_DECLS_H
#define CHAR_STEP_READY_WEAPON_F1_DECLS_H

#include "common.h"
#include "object.h"
#include "gamedecl.h"
#include "row_views_f2.h"

extern WeaponFlags gWeapons[];
extern WeaponRowKind D_006E5945[];
extern s8 gRoomItems[][0x3C];     /* byte 0: whether it is there */
extern s16 gRoomItemCount[][0x1E];
extern f32 D_006D5700[];          /* per character: frames until the next shot or blow */

void Char_SaveStart();
s32 Char_CheckZonesAndIdle();
s32 Char_TakeOutItem();
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
s32 Item_SelectUseAction();
s32 Char_StartOwnSpecialStep();
s32 Char_PickAimTarget();
void Player_UpdateGunElevation();

s32 Char_StepReadyWeapon(DrawObjFull *o);

#endif
