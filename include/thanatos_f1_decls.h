/* BOTH GAMES | include > thanatos_f1_decls.h */
#ifndef THANATOS_F1_DECLS_H
#define THANATOS_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_enemies_zombie_types.h"

extern I60 D_0071A040[];

extern Row60W D_0071A044[];

extern I60 D_0071A048[];

u8 Enemy_FindFirstPlayerInPlay(Thing *t);

extern Thing *gScriptedThanatosTarget;
extern u8 gThanatosMoved;
extern u8 gThanatosUseMotionStep;
extern void (*D_00709210[])(Thing *t);
f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
void Actor_MoveByMotionStep(DrawObjFull *t);
void Char_RotatedDisplacement(DrawObjFull *t);
void request_spatial_actor_sound_bank12(DrawObjFull *t, s32 se, s32 unused);
#endif
