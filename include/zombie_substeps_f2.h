/* FILE 2 ONLY | include > zombie_substeps_f2.h */
#ifndef ZOMBIE_SUBSTEPS_F2_H
#define ZOMBIE_SUBSTEPS_F2_H

/* File 2's zombie handlers called through the per-action and per-kind tables. */
#include "zombie_substeps.h"
#include "actor_steps_f2.h"

typedef void (*ZombieActorStep)(ActorF2 *a);

/* Movement and route following. */
void Zombie_StartIdle(Thing *t);
void Zombie_IdleLoop(Thing *t);
void Zombie_WaitThenReact(Thing *t);
void Zombie_ChaseStart(ActorF2 *a);
void Zombie_ChaseSetOff(ActorF2 *a);
void Zombie_ChaseLoop(ActorF2 *a);
void Zombie_ChaseDirectStart(ActorF2 *a);
void Zombie_ChaseDirectLoop(Thing *t);
void Zombie_ChaseInHomeCircle(Thing *t);
void Zombie_SlowRouteWalkStart(Thing *t);
void Zombie_WalkRouteGoalUntilWait(Thing *t);
void Zombie_SlowRouteWalkLoop(Thing *t);
void Zombie_MoveKind7(Thing *t);
void Zombie_PatrolStart(ActorF2 *a);
void Zombie_PatrolSetOff(ActorF2 *a);
void Zombie_PatrolLoop(ActorF2 *a);
void Zombie_PatrolFinish(ActorF2 *a);
void Zombie_ChaseAroundTurn(ActorF2 *a);
void Zombie_ChaseAroundWalk(ActorF2 *a);
void Zombie_ChaseAroundSlowDown(ActorF2 *a);
void Zombie_WaitAtLockedDoor(ActorF2 *a);
void Zombie_EndWhenMotionDone(Thing *t);
void Zombie_GoToTargetWalkAndTurn(ActorF2 *a);
void Zombie_GoToTargetPlayTurn(ActorF2 *a);
void Zombie_GoToTargetProbeAhead(ActorF2 *a);

/* Grabs and turning attacks. */
void Zombie_TurnGrabStart(Thing *t);
void Zombie_TurnGrabTurn(Thing *t);
void Zombie_TurnGrabEnd(Thing *t);
void Enemy_RunStepWhileTargetInMotionB0(Thing *t);
void Zombie_SecondGrab(Thing *t);
void Zombie_ThirdGrab(Thing *t);
void Zombie_NoLungeStep(void);
void func_0067B130(Thing *t);
void Zombie_PlacedGrab(ActorF2 *a);
void f2_func_0067C1A0(Thing *t);
void Zombie_StartGrabPull(ActorF2 *a);
void Zombie_FirstGrabConnect(ActorF2 *a);
void Zombie_FirstGrabPullIn(ActorF2 *a);
void Enemy_HoldTarget(ActorF2 *a);
void Zombie_ThenMotion29(Thing *t);
void Zombie_GrabHold(ActorF2 *a);
void Zombie_ShakenOffStep(ActorF2 *a);
void Zombie_StayBesideTarget(Thing *t);
void Zombie_SecondGrabStart(ActorF2 *a);
void Zombie_SecondGrabConnect(ActorF2 *a);
void Zombie_SecondGrabPullIn(ActorF2 *a);
void Zombie_SecondGrabHold(ActorF2 *a);
void Zombie_NextPhaseMotion29(Thing *t);
void Zombie_SecondGrabHoldB(ActorF2 *a);
void Zombie_SecondGrabRelease(ActorF2 *a);
void Zombie_StayBesideTargetB(Thing *t);
void Zombie_ThirdGrabStart(ActorF2 *a);
void Zombie_ThirdGrabConnect(ActorF2 *a);
void Zombie_NextPhaseMotion25(Thing *t);
void Zombie_ThirdGrabRelease(Thing *t);
void Zombie_TurnGrabHalfTurn(Thing *t);
void Zombie_TurnGrabSettle(Thing *t);
void Zombie_TurnGrabReach(ActorF2 *a);
void Zombie_TurnGrabFinish(ActorF2 *a);
void Zombie_PlacedGrabStart(ActorF2 *a);
void Zombie_PlacedGrabWait(ActorF2 *a);
void Zombie_FinishGrab(ActorF2 *a);
void Zombie_CollapseWithShift(ActorF2 *a);
void Zombie_TurnAttackHalfTurn(Thing *t);
void Zombie_TurnAttackSettle(Thing *t);
void Zombie_TurnAttackEnd(Thing *t);

/* Taking damage, getting up and waiting. */
void Zombie_HoldPoseStart(Thing *t);
void Zombie_HoldPoseLoop(Thing *t);
void Zombie_HoldPoseRecheck(Thing *t);
void Zombie_LieStillStart(Thing *t);
void Zombie_LieStillThenGetUp(Thing *t);
void Zombie_LieStillRecheck(Thing *t);
void Zombie_LieWaitStart(Thing *t);
void Zombie_LieWaitLoop(Thing *t);
void Zombie_LieWaitRecheck(Thing *t);
void Zombie_HopToSetPlaceStart(Thing *t);
void Zombie_HopToSetPlaceLoop(Thing *t);
void Zombie_SubstepReachFromSpot();
void Zombie_DropStart(Thing *t);
void Zombie_FallToFloor(Thing *t);
void Zombie_LandThenGetUp(Thing *t);
void Zombie_FallAction(ActorF2 *a);
void Zombie_FallActionFromStart(ActorF2 *a);
void Zombie_FallBySide(Thing *t);
void Zombie_ThrownOff(ActorF2 *a);
void Zombie_PlayMotion3FThenEnd(Thing *t);
void Zombie_LieDowned(Thing *t);
void Zombie_LieThenGetUp(Thing *t);
void Zombie_GetUpNoBlendF2(Thing *t);
void Zombie_RespawnAtRandomSpot(ActorF2 *a);
void Zombie_RunWaitStepA(Thing *t);
void Zombie_RunWaitStepB(Thing *t);
void Zombie_GetUpBlendF2(Thing *t);
void Zombie_LieDownA(Thing *t);
void Zombie_LieDownB(Thing *t);

/* Opening doors, crossing and coming back into the room. */
void Zombie_ComeInByDoor(Thing *t);
void Zombie_ReturnToRoomStart(ActorF2 *a);
void Zombie_EntranceWait(ActorF2 *a);
void Zombie_EntranceGetUp(ActorF2 *a);
void Zombie_ReturnWalking(ActorF2 *a);
void Zombie_ReturnSlowWalk(ActorF2 *a);
void Zombie_SubstepTryDoor();
void Zombie_OpenDoorWalkStart(ActorF2 *a);
void Zombie_LeaveByDoor(ActorF2 *t);
void Zombie_DoorWaitStart(Thing *t);
void Zombie_WaitForDoorB(Thing *t);
void Zombie_StartDoorScriptB(Thing *t);
void Zombie_CountdownToPhase3B(Thing *t);
void func_006830A0(Thing *t);
void Zombie_ProbeAhead(ActorF2 *a);
void Zombie_DoorRecheck(ActorF2 *a);
void Zombie_OpenDoorWait(ActorF2 *a);
void Zombie_OpenDoorLeave(ActorF2 *a);
void func_00683880(Thing *t);
void Zombie_DoorWalkStart(ActorF2 *a);
void Zombie_DoorStandStart(Thing *t);
void Zombie_EntryDoorCheck(Thing *t);
void func_00683DB0(Thing *t);
void Zombie_CountdownToPhase11(Thing *t);
void func_00683E60(Thing *t);
void Zombie_ChooseStepByDoorStatus();
void Zombie_EntranceStart(ActorF2 *a);
void Zombie_StepLunge();

/* The two-entry sub-step tables in MAIN. */
void Zombie_RushStart(Thing *t);
void Zombie_SlowToStop(ActorF2 *a);
void Zombie_PauseStart(Thing *t);
void Zombie_PauseTick(ActorF2 *a);
void Zombie_ReachForTargetStart(Thing *t);
void Zombie_ReachForTargetLoop(Thing *t);
void Zombie_GoToPointStart(Thing *t);
void Zombie_GoToPointWalk(ActorF2 *a);
void Zombie_GoAroundObstacleStart(Thing *t);
void Zombie_WalkToBarrierOrPoint(ActorF2 *a);
void Zombie_ReturnHomeStart(Thing *t);
void Enemy_WalkToGoal(ActorF2 *a);
void Zombie_FollowRouteStart(Thing *t);
void Zombie_FollowRouteLoop(Thing *t);
void Zombie_StandAtPlacementStart(Thing *t);
void Zombie_StandAtPlacementWait(Thing *t);
void Zombie_ReachChaseStart(Thing *t);
void Zombie_ReachChaseLoop(Thing *t);
void Zombie_StartMotion13(Thing *t);
void Zombie_PauseTickEndAtZero(ActorF2 *a);
void Zombie_LieInWaitStart(Thing *t);
void Zombie_LieInWaitForTarget(Thing *t);
void Zombie_WalkAfterTargetStart(Thing *t);
void Enemy_ChaseTarget(ActorF2 *a);
void Zombie_StartMotion13B(Thing *t);
void func_006783F0(Thing *t); /* Zombie_StartMotion13, as main's code names it */
void func_00679180(Thing *t); /* Zombie_StartMotion13B, the same */
void Zombie_LieForAWhileCountdown(Thing *t);
void Zombie_ReachGrabStart(Thing *t);
void Zombie_ReachGrabTry(ActorF2 *a);
void Zombie_SwipeStart(Thing *t);
void func_0067C150(Thing *t);
void Zombie_DoorDelayStart(Thing *t);
void Zombie_HideWhenTimerEnds(Thing *t);
void Zombie_AppearAtDoorStart(ActorF2 *a);
void Zombie_AppearAtDoorWait(Thing *t);

/* Choosing the next action by zombie kind. */
void Zombie_ChooseIdleOrPatrol(ActorF2 *a);
void Zombie_ChooseFollowRoute(ActorF2 *a);
void Zombie_ChooseIdleOrWalk(Thing *t);
void Zombie_ChooseStepByProbe(ActorF2 *a);
void Zombie_ChooseIdleStep(ActorF2 *a);
void Zombie_ChooseWanderStep();
void Zombie_ChooseChase(Thing *t);
void Zombie_PickStepNearHome();
void Zombie_ChooseReachStep(ActorF2 *a);
void Zombie_ChooseReactStep(ActorF2 *a);

#endif
