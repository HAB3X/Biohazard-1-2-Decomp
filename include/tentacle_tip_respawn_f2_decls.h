/* FILE 2 ONLY | include > tentacle_tip_respawn_f2_decls.h */
#ifndef TENTACLE_TIP_RESPAWN_F2_DECLS_H
#define TENTACLE_TIP_RESPAWN_F2_DECLS_H

#include "common.h"
#include "thing.h"
#include "enemy_ai.h"

extern u16 gOptionsRoom[];
f32 Enemy_GetScale(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step);
#endif
