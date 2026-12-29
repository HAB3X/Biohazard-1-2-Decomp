/* FILE 1 ONLY | include > dog_rush_target_step_f1_decls.h */
#ifndef DOG_RUSH_TARGET_STEP_F1_DECLS_H
#define DOG_RUSH_TARGET_STEP_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_enemies_dog_file_types.h"


extern u8 gFrameStep;
extern DogSpeedRow gEnemySpeeds[];
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
u8 Enemy_IsPlayerHidden(Thing *t, s8 p);
void Dog_StartTurnToTarget(Thing *t);
void Dog_StartTurnToTargetSide(Thing *t);
s32 Dog_StartWallTurn(Thing *t, s16 *turnStep);
s16 S16_ClampAbs(s16 v, s16 limit);
#endif
