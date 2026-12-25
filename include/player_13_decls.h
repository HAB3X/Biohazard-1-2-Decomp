/* BOTH GAMES | include > player_13_decls.h */
#ifndef PLAYER_13_DECLS_H
#define PLAYER_13_DECLS_H

#include "common.h"

extern u16 gBonePartNumbers[][0x50];
extern Thing *gRustedRodsOwner;
s32 Enemy_PickTarget(Thing *t, s32 a);
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
s32 Enemy_SetAttackAtFrame(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void Enemy_StartDoorModelAtFrame(s32 frame, Thing *t, f32 speed);

#endif
