/* BOTH GAMES | include > alpha_hunter_f2_decls.h */
#ifndef ALPHA_HUNTER_F2_DECLS_H
#define ALPHA_HUNTER_F2_DECLS_H

#include "common.h"
#include "thing.h"

void Enemy_UpdateChaseGoal();

void AlphaHunter_ChangeMotion(Thing *t, s32 motion);

void AlphaHunter_ClearAim();


void Enemy_DripBlood(Thing *o, u8 *counter);

void Enemy_ForgetTargets(Thing *t);

u8 *Epp_LookUpRespawnPoint(u16 room, u16 variant, u16 slot);

#endif
