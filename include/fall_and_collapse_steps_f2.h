/* FILE 2 ONLY | include > fall_and_collapse_steps_f2.h */
#ifndef FALL_AND_COLLAPSE_STEPS_F2_H
#define FALL_AND_COLLAPSE_STEPS_F2_H

#include "char_step_helpers_f2.h"
#include "row_views_f2.h"
#include "motion_ref.h"

extern MotRef D_0071DD48[];
extern MotRef D_0071DD50[];
extern MotRef D_00718FF0[];
extern Vec3 D_00719130;
extern u32 gVirusMax[];

f32 flAbs(f32);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 Char_DropHeldItems();
void Char_SendUpdate();
void Effect_RecordHeight();
void Char_KnockDownF2();
void Effect_Spawn41AtActor();
s16 Geom_HeadingTo();
void *Char_Get();
void request_random_actor_sound_variant();
void request_class0_actor_sound(DrawObjFull *o, s32 kind);
void Eff_SpawnWaterSplash(DrawObjFull *o, s32 which);
void Actor_PlayKindSound();
void Effect_HitOnRandomBodyPart();
void set_head_node_height_by_mode();
void Player_StartVibration();
f32 Player_GetVirusPercent(void);
void Player_CollapseOfVirus();

void Actor_StepFall(DrawObjFull *o);
void Char_DieFromBlowAhead(DrawObjFull *o);
void Char_StepCollapse(DrawObjFull *o);

#endif
