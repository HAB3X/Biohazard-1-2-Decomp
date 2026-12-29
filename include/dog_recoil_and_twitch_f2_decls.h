/* FILE 2 ONLY | include > dog_recoil_and_twitch_f2_decls.h */
#ifndef DOG_RECOIL_AND_TWITCH_F2_DECLS_H
#define DOG_RECOIL_AND_TWITCH_F2_DECLS_H

#include "common.h"
#include "thing.h"

void Dog_ChangeMotion(Thing *t, s32 motion, f32 blend);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
extern u8 gFrameStep;
extern u8 gEnemySetTimer[];
#endif
