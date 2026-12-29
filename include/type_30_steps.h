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
void Enemy30_RunMoveAction(Thing *t);
void Enemy30_Attack(Thing *t);
void Enemy30_RunHurtAction(Thing *t);
void Enemy30_RunDownAction(Thing *t);

/* Movement. */
void Enemy30_JumpIn(Enemy *t);
void Enemy30_Idle(Thing *t);
void Enemy30_IdleTwoPart(Thing *t);
void Enemy30_Roam(Thing *t);
void Enemy30_StandAndWait(Thing *t);
void Enemy30_ApproachStep(Thing *t);
void Enemy30_ChaseTurn(Thing *t);
void Enemy30_TurnToTargetStep(Thing *t);

/* Death. */
void Enemy30_LieDown(DrawObjFull *o);
void Enemy30_GetUp(Thing *t);
void Enemy30_ShrinkAway(Thing *t);
void Enemy30_FallDown(Thing *t);
void Enemy30_Recover(Thing *t);
void Enemy30_ShrinkAwayKeepHealth(Thing *t);

/* Sets type 30 up when the room places it (action 0). Both games link the one in flight.c. */
void Enemy30_Init(Enemy *t);

#ifdef VERSION_F1

/* Actions. */
void Enemy30_ComeBack(Thing *t);

/* Movement. */
void Enemy30_GlideToSentPose(Thing *t);

/* Death. */
void Enemy30_FallWithEffectsStep(Thing *o);
void Enemy30_FallOtherWayStep(Thing *o);
#else

/* Actions. */
void Enemy30_ComeBackF2(ActorD *a);

/* Movement. */
void Enemy30_GlideToSentPoseF2(ActorF2 *o);

/* Death. */
void Enemy30_FallWithEffectsStep(Thing *t);
void Enemy30_FallOtherWayStep(Thing *t);
#endif

/* Attacking and action 3. */
void Enemy30_HoldOn(Enemy *t);
void Enemy30_JumpAndLatch(Enemy *t);
void Enemy30_PlayHurtMotion(Thing *t);
void Enemy30_Recoil(Thing *t);

#endif
