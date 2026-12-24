/* FILE 1 ONLY | include > enemy_handlers_f1.h */
#ifndef ENEMY_HANDLERS_F1_H
#define ENEMY_HANDLERS_F1_H

#include "enemy_kind_handlers.h"
#include "object.h"
#include "savedtarget.h"

typedef struct HitEnemy HitEnemy;

/* Checks whether this enemy can slide to the pose the other machine sent. */
s32 Licker_CheckSavedPose(SavedTargetThing *t);
s32 update_saved_target_band(SavedTargetThing *o);
s32 Target_UpdateSavedOffsetB(SavedTargetThing *t);
s32 Enemy_ZeroHandlerA(Thing *t);
s32 Crow_CheckSavedPose(DrawObjFull *o);
s32 GiantSpider_CheckSavedPose(Thing *t);
s32 Caterpillar_IsNearSavedTarget(DrawObjFull *o);
s32 QueenLeech_CanGlideToSavedPlace(Thing *t);
s32 GammaHunter_CheckSavedPose(SavedTargetThing *t);
s32 Target_UpdateSavedOffset(SavedTargetThing *t);
s32 GMutant_CanGlideToSentPose(Thing *t);
s32 Target_UpdateSavedOffsetC(SavedTargetThing *t);
s32 Scissortail_CanGlideToSentPose(SavedTargetThing *t);
s32 test_actor_6f18a0_cached_target_range(Thing *t);
s32 TentacleTip_CheckSavedPose(SavedTargetThing *t);

/* Starts the slide selected for this enemy type. */
void Licker_EnterStep15(DrawObjFull *o);
void Char_StartAction1Step37(Thing *t);
void Char_StartStepFByTable(DrawObjFull *o);
void Enemy_EmptyHandlerA(Thing *t);
void Crow_StartSlideToSavedPose(DrawObjFull *o);
void GiantSpider_StartAction1Step8(Thing *t);
void Caterpillar_BeginGlide(DrawObjFull *o);
void QueenLeech_StartGlide(Thing *t);
void GammaHunter_StartSlideToSavedPose(DrawObjFull *o);
void Char_StartStepF(DrawObjFull *o);
void GMutant_StartGlide(Thing *t);
void Char_StartStep8(DrawObjFull *o);
void Scissortail_StartAction1Step13(DrawObjFull *o);
void Thanatos_StartAction4Or7(Thing *t);
void TentacleTip_StartSlideToSavedPose(DrawObjFull *o);

/* Starts the door action for a zombie. Other types do nothing. */
void Enemy_EmptyHandlerB(Thing *t);
void Char_StartAction7ByDoorId(Thing *t);

/* Runs the hit reaction for a zombie. Other types return zero. */
s32 Enemy_ZeroHandlerB(Thing *t);
s32 Zombie_ReactToHit(HitEnemy *t);

/* Passes the received flag to the zombie action. Other types ignore it. */
void Enemy_EmptyHandlerC(Thing *t, s32 flag);
void Zombie_StartAction3IfFlagZero(Thing *t, s32 flag);

#endif
