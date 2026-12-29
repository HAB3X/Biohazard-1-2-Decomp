/* BOTH GAMES | include > scissortail_steps.h */
#ifndef SCISSORTAIL_STEPS_H
#define SCISSORTAIL_STEPS_H

/* The scissortail actions and the steps they dispatch. */
#include "enemy_step.h"
#include "scissortail.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#include "actor_d_step.h"
#endif

/* Actions. */
void Scissortail_RunAttackAction(Thing *t);

/* Movement. */
void Scissortail_HoldThenReact(Thing *t);
void Scissortail_WaitFacingTarget(DrawObjFull *o);
void Scissortail_TurnToTarget(Thing *t);

/* After a hit. */
void Scissortail_RecoilThenRecover(DrawObjFull *o);

#ifdef VERSION_F1

/* Actions. */
void Scissortail_Init(Thing *t);
void Scissortail_RunMoveAction(Thing *t);
void Scissortail_RunHurtAction(Thing *t);
void Scissortail_RunDownAction(Thing *t);
void Scissortail_RunReturnAction(Thing *t);

/* Movement. */
void Scissortail_PlayMotionLoops(Thing *t);
void Scissortail_PlayMotion7ThenIdle(Thing *t);
void Scissortail_TurnInPlace(Thing *t);
void chase_target_using_motion8_route_goal(Thing *o);
void chase_target_using_motion9_route_goal(Thing *o);
void retreat_with_motion8_opposite_target(Thing *o);
void retreat_with_motion9_opposite_target(Thing *o);
void Scissortail_GoIntoHiding(Thing *t);
void Scissortail_ComeOutOfHiding(Thing *t);
void Scissortail_SnapToSurfaceAndPlayMotion8(Thing *t);
void Scissortail_GlideToSentPose(Thing *t);

/* Attacks. */
void Scissortail_AttackTarget(Thing *t);
void Scissortail_StepLeap(Thing *t);
void Scissortail_LeapDownAttack(Thing *t);
void Scissortail_GrabTarget(Thing *t);

/* After a hit. */
void Scissortail_Flinch(Thing *t);
void Scissortail_RecoilThenFall(DrawObjFull *o);

/* Recovery. */
void Scissortail_LandAfterFall(Thing *t);
void Scissortail_GetUp(Thing *t);
void Scissortail_FallDead(Thing *t);
void Scissortail_LieUntilRespawn(Thing *t);
void Scissortail_FadeOut(Thing *t);

/* Returning to a surface. */
void Scissortail_WaitToPounce(Thing *t);
void Scissortail_AppearWhenTargeted(Thing *t);
void Scissortail_GetUpWhenTargeted(Thing *t);
void Scissortail_RiseWhenTargeted(Thing *t);
void Scissortail_CrawlInWhenTargeted(Thing *t);
void Scissortail_Respawn(Thing *t);
void Scissortail_WakeUp(DrawObjFull *o);
#else

/* Actions. */
void Scissortail_InitF2();
void func_0062A270(Thing *t);
void Scissortail_RunHurtActionF2(ActorD *a);
void Scissortail_RunDyingAction(ActorD *a);
void Actor_UpdateInvulnerable(ActorD *a);

/* Movement. */
void func_0062A330(Thing *t);
void func_0062A430(Thing *t);
void Scissortail_WalkRoute(Thing *t);
void func_0062A6D0(ActorD *a);
void Enemy_FlyChaseA(Thing *t);
void Enemy_FlyChaseB(Thing *t);
void Scissortail_StepCallOut();
void Scissortail_StepComeOut();
void Enemy_SlideToSavedPos(ActorF2 *o);

/* Attacks. */
void Scissortail_AttackTarget(ActorD *a);
void Scissortail_StepLeap();
void Scissortail_LeapDownAttack(Thing *t);
void Scissortail_GrabTarget(Thing *t);

/* After a hit. */
void play_category_motion_then_follow_up(ActorD *a);
void Scissortail_RecoilThenFall(ActorD *a);
#endif

#endif
