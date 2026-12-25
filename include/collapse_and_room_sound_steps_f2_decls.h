/* BOTH GAMES | include > collapse_and_room_sound_steps_f2_decls.h */
#ifndef COLLAPSE_AND_ROOM_SOUND_STEPS_F2_DECLS_H
#define COLLAPSE_AND_ROOM_SOUND_STEPS_F2_DECLS_H

#include "common.h"

extern u8 D_00717390[];
extern u8 D_00717398[];
void Crow_ChooseNextMoveStep();
extern u8 D_0074ED10[];
extern u8 D_0074FF10[];
void Sound_StartEffectTasks();
void Crow_SetMotion(DrawObjFull *o, s32 motion, f32 start);
void Crow_TakeOffOrChooseNextStepF2();
s32 Enemy_PickTarget(DrawObjFull *o, s32 a);

#endif
