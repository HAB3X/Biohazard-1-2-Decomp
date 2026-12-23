/* BOTH GAMES | include > type_30_steps.h */
#ifndef TYPE_30_STEPS_H
#define TYPE_30_STEPS_H

/* The type 30 actions and the steps they dispatch. */
#include "enemy_step.h"
#include "enemy_type30.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#include "actor_d_step.h"
#endif

/* Actions. */
void dispatch_actor_60bd20_primary_one_target(Thing *t);
void Enemy30_Attack(Thing *t);
void Enemy30_RunHurtAction(Thing *t);
void Enemy30_Die(Thing *t);

/* Movement. */
void Type30_BallisticEntry(Enemy *t);
void Enemy30_Idle(Thing *t);
void Enemy30_IdleTwoPart(Thing *t);
void tick_roam(Thing *t);
void Enemy30_StandAndWait(Thing *t);
void Enemy30_ApproachStep(Thing *t);
void tick_chase_turn(Thing *t);
void Enemy30_TurnToTargetStep(Thing *t);

/* Death. */
void tick_offset_start(DrawObjFull *o);
void Enemy30_GetUp(Thing *t);
void tick_shrink_timer(Thing *t);
void Enemy30_FallDown(Thing *t);
void Enemy30_Recover(Thing *t);
void tick_fade_timer(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void Enemy30_Init(DrawObjFull *o);
void Enemy30_ComeBack(Thing *t);

/* Movement. */
void Enemy30_GlideToSentPose(Thing *t);

/* Death. */
void tick_actor_60bd20_primary_four_effect(Thing *o);
void tick_actor_60bd20_primary_effect(Thing *o);
#else

/* Actions. */
void Enemy30_Init(Enemy *t);
void Enemy_StepHiddenReturn(ActorD *a);

/* Movement. */
void Enemy30_GlideToSentPoseF2(ActorF2 *o);

/* Death. */
void Enemy30_FallWithEffectsStep(Thing *t);
void Enemy30_FallOtherWayStep(Thing *t);
#endif

/* Attacking and action 3. */
void Type30_LatchAndRelease(Enemy *t);
void Type30_JumpAndAttach(Enemy *t);
void Enemy30_PlayHurtMotion(Thing *t);
void Enemy30_Recoil(Thing *t);

#endif
