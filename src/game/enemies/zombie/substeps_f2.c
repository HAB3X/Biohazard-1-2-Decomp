/* FILE 2 ONLY | game > enemies > zombie > substeps_f2.c */
/* Each action uses its own list of steps. The final three tables pick
   the next action by zombie kind instead of by step number.

   Games: File 2 only.
   Versions: Japanese. */
#include "zombie_substeps_f2.h"

/* Movement and route following. */

/* Zombie_Idle */
ZombieStep gZombieIdlePieces[3] = {
    Zombie_StartIdle,
    Zombie_IdleLoop,
    Zombie_WaitThenReact,
};

/* Zombie_Chase */
ZombieStep gZombieChasePieces[3] = {
    (ZombieStep)Zombie_ChaseStart,
    (ZombieStep)Zombie_ChaseSetOff,
    (ZombieStep)Zombie_ChaseLoop,
};

/* Zombie_ChaseNearHome */
ZombieStep gZombieChaseNearHomePieces[3] = {
    (ZombieStep)Zombie_ChaseDirectStart,
    Zombie_ChaseDirectLoop,
    Zombie_ChaseInHomeCircle,
};

/* Zombie_SlowRouteWalk */
ZombieStep gZombieSlowRouteWalkPieces[3] = {
    Zombie_SlowRouteWalkStart,
    Zombie_WalkRouteGoalUntilWait,
    Zombie_SlowRouteWalkLoop,
};

/* Zombie_Move */
ZombieActorStep gZombieMoveByKind[11] = {
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_MoveStepOffFloor,
    (ZombieActorStep)Zombie_MoveStepOffFloor,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_MoveKind7,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_RunMoveStep,
    (ZombieActorStep)Zombie_RunMoveStep,
};

/* Zombie_WalkRoute */
ZombieStep gZombieWalkRoutePieces[4] = {
    Zombie_WalkRouteStart,
    Zombie_WalkRouteTurnTimer,
    tick_enemy_wait_step,
    Zombie_WalkRouteLoop,
};

/* Zombie_Patrol */
ZombieStep gZombiePatrolPieces[4] = {
    (ZombieStep)Zombie_PatrolStart,
    (ZombieStep)Zombie_PatrolSetOff,
    (ZombieStep)Zombie_PatrolLoop,
    (ZombieStep)Zombie_PatrolFinish,
};

/* Zombie_ChaseAround */
ZombieStep gZombieChaseAroundPieces[5] = {
    Zombie_ChaseAroundStart,
    (ZombieStep)Zombie_ChaseAroundTurn,
    (ZombieStep)Zombie_ChaseAroundWalk,
    Zombie_ChaseRushStart,
    (ZombieStep)Zombie_ChaseAroundSlowDown,
};

/* Zombie_ApproachObstacle */
ZombieStep gZombieApproachObstaclePieces[5] = {
    Zombie_ApproachObstacleStart,
    Zombie_ApproachObstacleTurn,
    Zombie_ApproachObstacleNext,
    (ZombieStep)Zombie_WaitAtLockedDoor,
    Zombie_EndWhenMotionDone,
};

/* Zombie_GoToTargetNode */
ZombieStep gZombieGoToTargetNodePieces[5] = {
    Zombie_GoToTargetNodeStart,
    (ZombieStep)Zombie_GoToTargetWalkAndTurn,
    (ZombieStep)Zombie_GoToTargetPlayTurn,
    (ZombieStep)Zombie_GoToTargetProbeAhead,
    Zombie_GoToTargetNodeFinish,
};

/* Grabs and turning attacks. */

/* Zombie_TurnGrab */
ZombieStep gZombieTurnGrabPieces[3] = {
    Zombie_TurnGrabStart,
    Zombie_TurnGrabTurn,
    Zombie_TurnGrabEnd,
};

/* Zombie_RunGrab */
ZombieActorStep gZombieGrabSteps[13] = {
    (ZombieActorStep)Enemy_RunStepWhileTargetInMotionB0,
    (ZombieActorStep)Zombie_SecondGrab,
    (ZombieActorStep)Zombie_ThirdGrab,
    (ZombieActorStep)Zombie_TurnGrab,
    (ZombieActorStep)Zombie_NoLungeStep,
    (ZombieActorStep)Zombie_ReachGrab,
    (ZombieActorStep)Zombie_HalfTurnGrab,
    (ZombieActorStep)func_0067B130,
    Zombie_PlacedGrab,
    (ZombieActorStep)Zombie_TurnAttack,
    (ZombieActorStep)Zombie_Drop,
    (ZombieActorStep)Zombie_Swipe,
    (ZombieActorStep)f2_func_0067C1A0,
};

/* Enemy_RunStepWhileTargetInMotionB0 */
ZombieStep D_00726A60[8] = {
    (ZombieStep)Zombie_StartGrabPull,
    (ZombieStep)Zombie_FirstGrabConnect,
    (ZombieStep)Zombie_FirstGrabPullIn,
    (ZombieStep)Enemy_HoldTarget,
    Zombie_ThenMotion29,
    (ZombieStep)Zombie_GrabHold,
    (ZombieStep)Zombie_ShakenOffStep,
    Zombie_StayBesideTarget,
};

/* Zombie_SecondGrab */
ZombieStep gZombieSecondGrabPieces[8] = {
    (ZombieStep)Zombie_SecondGrabStart,
    (ZombieStep)Zombie_SecondGrabConnect,
    (ZombieStep)Zombie_SecondGrabPullIn,
    (ZombieStep)Zombie_SecondGrabHold,
    Zombie_NextPhaseMotion29,
    (ZombieStep)Zombie_SecondGrabHoldB,
    (ZombieStep)Zombie_SecondGrabRelease,
    Zombie_StayBesideTargetB,
};

/* Zombie_ThirdGrab */
ZombieStep gZombieThirdGrabPieces[6] = {
    (ZombieStep)Zombie_ThirdGrabStart,
    (ZombieStep)Zombie_ThirdGrabConnect,
    Zombie_NextPhaseMotion25,
    Zombie_WaitWhileHolding,
    Zombie_ThirdGrabRelease,
    Zombie_ThirdGrabRelease,
};

/* Zombie_HalfTurnGrab */
ZombieStep gZombieHalfTurnGrabPieces[5] = {
    Zombie_HalfTurnGrabStart,
    Zombie_TurnGrabHalfTurn,
    Zombie_TurnGrabSettle,
    (ZombieStep)Zombie_TurnGrabReach,
    (ZombieStep)Zombie_TurnGrabFinish,
};

/* Zombie_PlacedGrab */
ZombieActorStep gZombiePlacedGrabPieces[6] = {
    Zombie_PlacedGrabStart,
    Zombie_PlacedGrabWait,
    (ZombieActorStep)Zombie_PlacedGrabHold,
    (ZombieActorStep)Zombie_HoldAtPlace,
    Zombie_FinishGrab,
    Zombie_CollapseWithShift,
};

/* Zombie_TurnAttack */
ZombieStep gZombieTurnAttackPieces[5] = {
    Zombie_TurnAttackStart,
    Zombie_TurnAttackHalfTurn,
    Zombie_TurnAttackSettle,
    Zombie_TurnAttackFace,
    Zombie_TurnAttackEnd,
};

/* Taking damage, getting up and waiting. */

/* Zombie_HoldPose */
ZombieStep gZombieHoldPosePieces[3] = {
    Zombie_HoldPoseStart,
    Zombie_HoldPoseLoop,
    Zombie_HoldPoseRecheck,
};

/* Zombie_LieStill */
ZombieStep gZombieLieStillPieces[3] = {
    Zombie_LieStillStart,
    Zombie_LieStillThenGetUp,
    Zombie_LieStillRecheck,
};

/* Zombie_LieWait */
ZombieStep gZombieLieWaitPieces[3] = {
    Zombie_LieWaitStart,
    Zombie_LieWaitLoop,
    Zombie_LieWaitRecheck,
};

/* func_0067B130 */
ZombieStep jtbl_00726B58[3] = {
    Zombie_HopToSetPlaceStart,
    Zombie_HopToSetPlaceLoop,
    Zombie_HoldSetOffsetF2,
};

/* Zombie_Drop */
ZombieStep gZombieDropPieces[3] = {
    Zombie_DropStart,
    Zombie_FallToFloor,
    Zombie_LandThenGetUp,
};

/* Zombie_MarkSetAndRunStep */
ZombieStep gZombieHurtSteps[10] = {
    Zombie_Flinch,
    Zombie_PlayFallBySide,
    (ZombieStep)Zombie_FallAction,
    (ZombieStep)Zombie_FallActionFromStart,
    Zombie_FallBySide,
    (ZombieStep)Zombie_ThrownOff,
    Zombie_PlayMotion3FThenEnd,
    Zombie_StartDownMotion,
    Zombie_LieForTenUpdates,
    Zombie_StartDownMotionLate,
};

/* Zombie_Downed */
ZombieStep gZombieDownSteps[13] = {
    Zombie_LieDowned,    Zombie_GetUpPoseA,  Zombie_LieThenGetUp, Zombie_GetUpNoBlendF2,
    Zombie_GetUpPoseB,   Zombie_GetUpPoseC,  Zombie_GetUpPoseD,   (ZombieStep)Zombie_RespawnAtRandomSpot,
    Zombie_Reappear,     Zombie_FadeOutBody, Zombie_RunWaitStepA, Zombie_RunWaitStepB,
    Zombie_GetUpBlendF2,
};

/* Zombie_RunWaitStepA */
ZombieStep jtbl_00726C20[6] = {
    Zombie_LieDownA,
    Zombie_FadeWait,
    Zombie_FadeOut,
    Zombie_RespawnAtRoomPoint,
    Zombie_LieDownA,
    Zombie_HideAndPlayWaitMotion,
};

/* Zombie_RunWaitStepB */
ZombieStep jtbl_00726C40[6] = {
    Zombie_LieDownB,
    Zombie_FadeWait,
    Zombie_FadeOut,
    Zombie_RespawnAtRoomPoint,
    Zombie_LieDownB,
    Zombie_HideAndPlayWaitMotion,
};

/* Opening doors, crossing and coming back into the room. */

/* Zombie_UseDoor */
ZombieStep gZombieDoorSteps[6] = {
    Zombie_GoThroughDoor,
    Zombie_OpenDoor,
    Zombie_DoorDelay,
    Zombie_GoThroughDoor,
    Zombie_ComeInByDoor,
    Zombie_WalkOutOfDoor,
};

/* Zombie_ReturnToRoom */
ZombieStep gZombieReenterSteps[5] = {
    (ZombieStep)Zombie_ReturnToRoomStart,
    (ZombieStep)Zombie_EntranceWait,
    (ZombieStep)Zombie_EntranceGetUp,
    (ZombieStep)Zombie_ReturnWalking,
    (ZombieStep)Zombie_ReturnSlowWalk,
};

/* Zombie_GoThroughDoor */
ZombieStep gZombieGoThroughDoorPieces[14] = {
    Zombie_GoThroughDoorStart,
    Zombie_WalkToDoorSpot,
    Zombie_SubstepTryDoor,
    (ZombieStep)Zombie_OpenDoorWalkStart,
    (ZombieStep)Zombie_LeaveByDoor,
    Zombie_DoorWaitStart,
    Zombie_WaitForDoorB,
    Zombie_StartDoorScriptB,
    Zombie_CountdownToPhase3B,
    func_006830A0,
    Zombie_StartSidestepWhenDone,
    (ZombieStep)Zombie_ProbeAhead,
    Zombie_IdleWhenDone,
    (ZombieStep)Zombie_DoorRecheck,
};

/* Zombie_OpenDoor */
ZombieStep gZombieOpenDoorPieces[4] = {
    Zombie_OpenDoorStart,
    Zombie_TurnToDoorFacing,
    (ZombieStep)Zombie_OpenDoorWait,
    (ZombieStep)Zombie_OpenDoorLeave,
};

/* Zombie_ComeInByDoor */
ZombieStep gZombieComeInByDoorPieces[13] = {
    Zombie_StartAtDoor,
    (ZombieStep)Zombie_DoorWalkStart,
    Zombie_WaitThenFollowRoute,
    Zombie_DoorStandStart,
    Zombie_EntryDoorCheck,
    func_00683DB0,
    Zombie_CountdownToPhase11,
    func_00683E60,
    Zombie_StartTimedMotion,
    Zombie_WaitInDoorway,
    Zombie_ChooseStepByDoorStatus,
    (ZombieStep)Zombie_EntranceStart,
    Zombie_StepLunge,
};

/* Choosing the next action by zombie kind. */

/* Enemy_SaveOldActionAndEnd */
ZombieStep gZombieChoosersAfterMove[11] = {
    (ZombieStep)Zombie_ChooseIdleOrPatrol,
    (ZombieStep)Zombie_ChooseIdleOrPatrol,
    (ZombieStep)Zombie_ChooseIdleOrPatrol,
    (ZombieStep)Zombie_ChooseFollowRoute,
    Zombie_ChooseIdleOrWalk,
    (ZombieStep)Zombie_ChooseIdleOrPatrol,
    Zombie_ChooseActionKind6,
    Zombie_ChooseStepByHomeDistance,
    (ZombieStep)Zombie_ChooseStepByProbe,
    Zombie_ChooseLieOrSlowWalk,
    (ZombieStep)Zombie_ChooseIdleStep,
};

/* Zombie_StartWander */
ZombieStep gZombieChoosersOnWander[11] = {
    Zombie_ChooseWanderStep,
    Zombie_ChooseWanderStep,
    Zombie_ChooseWanderStep,
    (ZombieStep)Zombie_ChooseFollowRoute,
    Zombie_ChooseChase,
    Zombie_ChooseWanderStep,
    Zombie_ChooseActionKind6,
    Zombie_ChooseHomeActionF2,
    Zombie_ChooseWanderStep,
    (ZombieStep)Zombie_ChooseReachStep,
    Zombie_ChooseWanderStep,
};

/* Enemy_EndAction */
ZombieStep gZombieChoosersAfterAction[11] = {
    Zombie_ChooseWanderStep,
    Zombie_ChooseWanderStep,
    Zombie_ChooseWanderStep,
    (ZombieStep)Zombie_ChooseFollowRoute,
    (ZombieStep)Zombie_ChooseReactStep,
    Zombie_ChooseWanderStep,
    Zombie_ChooseActionKind6,
    Zombie_ChooseHomeActionF2,
    Zombie_ChooseWanderStep,
    (ZombieStep)Zombie_ChooseReachStep,
    Zombie_ChooseWanderStep,
};
