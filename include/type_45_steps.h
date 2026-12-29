/* BOTH GAMES | include > type_45_steps.h */
#ifndef TYPE_45_STEPS_H
#define TYPE_45_STEPS_H

/* The type 45 actions and the steps they dispatch. */
#include "enemy_step.h"
#include "actor_d_step.h"
#include "actor_f2.h"

/* Actions. */
void Enemy45_Start();
void Enemy45_Move(Thing *t);
void dispatch_step_5E5ED0(ActorD *a);
void dispatch_step_5E6640(ActorD *a);
void dispatch_step_5E68A0(ActorD *a);
void Zombie_RunSpecialStep(Thing *t);
void dispatch_step_5E7790(ActorD *a);
void dispatch_step_5E8AB0(ActorD *a);

/* Movement. */
void Enemy45_Idle(ActorD *a);
void Enemy45_WalkRoute(ActorD *a);
void Enemy45_StandAndWatch(ActorD *a);
void Enemy45_WalkAfterTarget(ActorD *a);
void Enemy45_HurryAfterTarget(ActorD *a);
void Enemy45_StepWalkToDoor();
void Enemy45_StepGoToTargetNode();
void Enemy45_WalkAfterTargetBriefly(ActorD *a);
void glide_actor_to_stored_point(ActorD *a);

/* Attacking. */
void turn_to_target_then_play_motion(ActorD *a);
void Enemy45_AttackMotion5(ActorD *a);
void Enemy45_AttackHalfTurn(Thing *t);
void Enemy45_AttackShort(Thing *t);
void Enemy45_AttackMotion8(ActorD *a);
void Enemy45_StepAttackFromAhead();

/* After a hit. */
void Enemy45_TurnAndRecoil(ActorD *a);
void Enemy45_Hurt(Thing *t);
void Enemy45_HurtSecondSlot(Thing *t);

/* Down. */
void Enemy45_StepWalkToSpot();
void Enemy45_RunDownDoorWalk(Thing *t);
void Enemy45_StepWalkUpToDoor();
void Enemy45_StepLieAtSpot();
void Enemy45_StepComeBack();
void Enemy45_StayDownHidden(ActorF2 *a);

/* Hidden. */
void Enemy45_StayHidden(ActorF2 *a);
void Enemy45_WaitToComeOutOfDoor(ActorD *a);
void Enemy45_WaitThenAppear(ActorD *a);

/* Entering a room. */
void dispatch_step_5E77B0(ActorD *a);
void Enemy45_GoThroughDoor();
void Enemy45_ComeThroughDoor();
void Enemy45_ComeOutOfDoor(ActorD *a);

/* Returning to the room. */
void Enemy45_ReturnThroughDoor(ActorD *a);
void Enemy45_ReturnWalking(Thing *t);
void Enemy45_ReturnByMotion(Thing *t);

/* Door sequence while down. */
void advance_substep_and_start_tracks(ActorD *a);
void Enemy45_TurnToDoor(Thing *t);
void Enemy45_StepAtDoor();
void Enemy45_OpenDoorStart(Thing *t);
void Enemy45_DownedWait(ActorD *a);
void Enemy45_DoorWaitStart(Thing *t);
void Enemy45_WaitForDoor(Thing *t);
void Enemy45_StartDoorOpening(Thing *t);
void Enemy45_DoorOpenDelay(Thing *t);
void func_005E7E20(Thing *t);
void Enemy45_DoorRecheck(Thing *t);
void Enemy45_WalkToDoorStart(Thing *t);
void Enemy45_WalkToDoor(ActorD *a);

/* Door sequence on entry. */
void Enemy45_LeaveByDoor(ActorF2 *t);
/* What the type-45 steps call. */
void Enemy45_GoAfterTarget(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
extern f32 gEnemySpeeds[][3];

#endif
