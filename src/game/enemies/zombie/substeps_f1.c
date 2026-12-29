/* FILE 1 ONLY | game > enemies > zombie > substeps_f1.c */
/* The pieces of the zombie's steps, File 1. A step runs the function of its piece (act[2]) from its own table here;
   each table's comment names the step function that uses it. Some tables hold the steps of actions 2, 3, 4, 7 and 10
   (act[1]) instead; their names end in "Steps".

   The last three tables pick the zombie's next move by its kind (unk4, rows 0 to 10), not by a step number:
   gZombieChoosersAfterMove when a move ends normally (Enemy_SaveOldActionAndEnd), gZombieChoosersOnWander when it
   starts wandering (Zombie_StartWander), gZombieChoosersAfterAction when an action ends (Enemy_EndAction). */
#include "zombie_substeps_f1.h"

/* Movement and route following. */

/* The pieces of Zombie_Idle. */
ZombieStep gZombieIdlePieces[3] = {
    Zombie_IdleStart,
    Zombie_IdleLoop,
    Zombie_WaitThenReact,
};

/* The pieces of Zombie_WalkSlopePlus. */
ZombieStep gZombieWalkSlopePlusPieces[3] = {
    Zombie_WalkSlopePlusStart,
    Zombie_WalkSlopePlusLoop,
    Zombie_WalkSlopePlusRecheck,
};

/* The pieces of Zombie_WalkSlopeMinus. */
ZombieStep gZombieWalkSlopeMinusPieces[3] = {
    Zombie_WalkSlopeMinusStart,
    Zombie_WalkSlopeMinusLoop,
    Zombie_WalkSlopeMinusRecheck,
};

/* The pieces of Zombie_Chase. */
ZombieStep gZombieChasePieces[3] = {
    Zombie_ChaseStart,
    Zombie_ChaseEntryLoop,
    Zombie_ChaseLoopTimeout,
};

/* The pieces of Zombie_ChaseDirect. */
ZombieStep gZombieChaseDirectPieces[3] = {
    Zombie_ChaseDirectStart,
    Zombie_ChaseDirectLoop,
    Zombie_ChaseInHomeCircle,
};

/* The pieces of Zombie_SlowRouteWalk. */
ZombieStep gZombieSlowRouteWalkPieces[3] = {
    Zombie_SlowRouteWalkStart,
    Zombie_WalkRouteGoalUntilWait,
    Zombie_SlowRouteWalkLoop,
};

/* How each kind moves in action 1 (Zombie_Move, by unk4). */
ZombieStep gZombieMoveByKind[11] = {
    Zombie_MoveKind0,
    Zombie_MoveScripted,
    Zombie_MoveKind2,
    Zombie_MoveKind3,
    Zombie_MoveKind4,
    Zombie_MoveKind5,
    Zombie_RunMoveStep,
    Zombie_MoveStepOffFloor,
    Zombie_MoveKind8,
    Zombie_MoveKind9,
    Zombie_MoveKind10,
};

/* The pieces of Zombie_WalkRoute. */
ZombieStep gZombieWalkRoutePieces[4] = {
    Zombie_WalkRouteStart,
    Zombie_WalkRouteTurnTimer,
    Zombie_WalkRouteRecheck,
    Zombie_WalkRouteLoop,
};

/* The pieces of Zombie_Patrol. */
ZombieStep gZombiePatrolPieces[4] = {
    Zombie_PatrolStart,
    Zombie_PatrolEntry,
    Zombie_PatrolLoop,
    Zombie_PatrolRecheck,
};

/* The pieces of Zombie_ChaseAround. */
ZombieStep gZombieChaseAroundPieces[6] = {
    Zombie_ChaseAroundStart,
    Zombie_ChaseAroundTurn,
    Zombie_ApproachDetourGoal,
    Zombie_ChaseRushStart,
    Zombie_ChaseAroundLoop,
    Zombie_GoToPointFinish,
};

/* The pieces of Zombie_ApproachObstacle. */
ZombieStep gZombieApproachObstaclePieces[5] = {
    Zombie_ApproachObstacleStart,
    Zombie_ApproachObstacleTurn,
    Zombie_ApproachObstacleNext,
    Zombie_ApproachObstacleProbe,
    Zombie_ApproachObstacleFinish,
};

/* The pieces of Zombie_ActAtMark. */
ZombieStep gZombieActAtMarkPieces[5] = {
    Zombie_ActAtMarkStart,
    Zombie_ActAtMarkTurn,
    Zombie_ActAtMarkNext,
    Zombie_ActAtMarkCycles,
    Zombie_ActAtMarkDone,
};

/* The pieces of Zombie_GoToTargetNode. */
ZombieStep gZombieGoToTargetNodePieces[5] = {
    Zombie_GoToTargetNodeStart,
    Zombie_GoToTargetNodeTurn,
    Zombie_GoToTargetNodeLoop,
    Zombie_GoToTargetNodeProbe,
    Zombie_GoToTargetNodeFinish,
};

/* Grabs and turning attacks. */

/* The pieces of Zombie_TurnGrab. */
ZombieStep gZombieTurnGrabPieces[3] = {
    Zombie_TurnGrabStart,
    Zombie_TurnGrabTurn,
    Zombie_TurnGrabEnd,
};

/* The steps of action 2 (grabbing or attacking): Zombie_RunGrab runs them. */
ZombieStep gZombieGrabSteps[13] = {
    Zombie_GrabA,
    Zombie_GrabB,
    Zombie_GrabC,
    Zombie_TurnGrab,
    Zombie_Lunge,
    Zombie_ReachGrab,
    Zombie_HalfTurnGrab,
    Zombie_HopToSetPlace,
    Zombie_PlacedGrab,
    Zombie_TurnAttack,
    Zombie_Drop,
    Zombie_Swipe,
    Zombie_TurnSwipe,
};

/* The pieces of Zombie_GrabA. */
ZombieGrabStep gZombieGrabAPieces[8] = {
    (ZombieGrabStep)Zombie_GrabAStart,
    (ZombieGrabStep)Zombie_GrabAWaitForHold,
    (ZombieGrabStep)Zombie_GrabASnapToTarget,
    (ZombieGrabStep)Zombie_GrabAHoldClose,
    (ZombieGrabStep)Zombie_GrabAStartBites,
    (ZombieGrabStep)Zombie_GrabAHoldFar,
    (ZombieGrabStep)Zombie_GrabALetGo,
    (ZombieGrabStep)Zombie_GrabAFollowTarget,
};

/* The pieces of Zombie_GrabB. */
ZombieGrabStep gZombieGrabBPieces[8] = {
    (ZombieGrabStep)Zombie_GrabBStart,
    (ZombieGrabStep)Zombie_GrabBWaitForHold,
    (ZombieGrabStep)Zombie_GrabBSnapToTarget,
    (ZombieGrabStep)Zombie_GrabBHoldClose,
    (ZombieGrabStep)Zombie_GrabBStartBites,
    (ZombieGrabStep)Zombie_GrabBHoldFar,
    (ZombieGrabStep)Zombie_GrabBLetGo,
    (ZombieGrabStep)Zombie_GrabBFollowTarget,
};

/* The pieces of Zombie_GrabC. */
ZombieStep gZombieGrabCPieces[6] = {
    Zombie_GrabCStart,
    Zombie_GrabCWaitForHold,
    Zombie_GrabCStartBites,
    Zombie_WaitWhileHolding,
    Zombie_GrabCFinish,
    Zombie_GrabCFinish,
};

/* The pieces of Zombie_HalfTurnGrab. */
ZombieStep gZombieHalfTurnGrabPieces[5] = {
    Zombie_HalfTurnGrabStart,
    Zombie_HalfTurnGrabTurn,
    Zombie_HalfTurnGrabLunge,
    Zombie_HalfTurnGrabFace,
    Zombie_HalfTurnGrabCatch,
};

/* The pieces of Zombie_PlacedGrab. */
ZombieStep gZombiePlacedGrabPieces[6] = {
    Zombie_PlacedGrabStart,
    Zombie_PlacedGrabWait,
    Zombie_PlacedGrabHold,
    Zombie_HoldAtPlace,
    Zombie_PlacedGrabEnd,
    Zombie_StepBackAndDie,
};

/* The pieces of Zombie_TurnAttack. */
ZombieStep gZombieTurnAttackPieces[5] = {
    Zombie_TurnAttackStart,
    Zombie_TurnAttackTurn,
    Zombie_TurnAttackStrike,
    Zombie_TurnAttackFace,
    Zombie_TurnAttackFinish,
};

/* The pieces of Zombie_TurnSwipe. */
ZombieStep gZombieTurnSwipePieces[5] = {
    Zombie_TurnSwipeStart,
    Zombie_TurnSwipeTurn,
    Zombie_TurnSwipeStrike,
    Zombie_TurnSwipeFace,
    Zombie_TurnSwipeFinish,
};

/* Taking damage, getting up and waiting. */

/* The pieces of Zombie_HoldPose. */
ZombieStep gZombieHoldPosePieces[3] = {
    Zombie_HoldPoseStart,
    Zombie_HoldPoseLoop,
    Zombie_HoldPoseRecheck,
};

/* The pieces of Zombie_LieStill. */
ZombieStep gZombieLieStillPieces[3] = {
    Zombie_LieStillStart,
    Zombie_LieStillThenGetUp,
    Zombie_LieStillRecheck,
};

/* The pieces of Zombie_LieWait. */
ZombieStep gZombieLieWaitPieces[3] = {
    Zombie_LieWaitStart,
    Zombie_LieWaitLoop,
    Zombie_LieWaitRecheck,
};

/* The pieces of Zombie_HopToSetPlace. */
ZombieStep gZombieHopToSetPlacePieces[3] = {
    Zombie_HopToSetPlaceStart,
    Zombie_HopToSetPlaceLoop,
    Zombie_HoldSetOffset,
};

/* The pieces of Zombie_Drop. */
ZombieStep gZombieDropPieces[3] = {
    Zombie_DropStart,
    Zombie_FallToFloor,
    Zombie_LandThenGetUp,
};

/* The steps of action 3 (reacting to a hit): Zombie_MarkSetAndRunStep runs them. */
ZombieStep gZombieHurtSteps[9] = {
    Zombie_Flinch,
    Zombie_PlayFallBySide,
    Zombie_FallFromHit,
    Zombie_ReactByHitSide,
    Zombie_FallDownAfterHit,
    Zombie_PlayHitMotion,
    Zombie_StartDownMotion,
    Zombie_LieForTenUpdates,
    Zombie_StartDownMotionLate,
};

/* The steps of action 4 (down): Zombie_Downed runs them. */
ZombieStep gZombieDownSteps[13] = {
    Zombie_LieDowned,
    Zombie_GetUpPoseA,
    Zombie_LieThenGetUp,
    Zombie_GetUpNoBlend,
    Zombie_GetUpPoseB,
    Zombie_GetUpPoseC,
    Zombie_GetUpPoseD,
    Zombie_ShrinkAndRelocate,
    Zombie_Reappear,
    Zombie_FadeOutBody,
    Zombie_Relocate,
    Zombie_RelocateOtherPose,
    Zombie_GetUpBlend,
};

/* The pieces of Zombie_Relocate. */
ZombieStep gZombieRelocatePieces[6] = {
    Zombie_RelocateStart,
    Zombie_FadeWait,
    Zombie_FadeOut,
    Zombie_RespawnAtRoomPoint,
    Zombie_RelocateStart,
    Zombie_HideAndPlayWaitMotion,
};

/* The pieces of Zombie_RelocateOtherPose. */
ZombieStep gZombieRelocateOtherPosePieces[6] = {
    Zombie_RelocateStartOtherPose,
    Zombie_FadeWait,
    Zombie_FadeOut,
    Zombie_RespawnAtRoomPoint,
    Zombie_RelocateStartOtherPose,
    Zombie_HideAndPlayWaitMotion,
};

/* Opening doors, crossing and coming back into the room. */

/* The steps of action 7 (doors): Zombie_UseDoor runs them. */
ZombieStep gZombieDoorSteps[7] = {
    Zombie_GoThroughDoor,
    Zombie_OpenDoor,
    Zombie_DoorDelay,
    Zombie_ClearDoorway,
    Zombie_ComeInDoor,
    Zombie_WalkOutOfDoor,
    Zombie_ComeInLinkedDoor,
};

/* The steps of action 10 (coming back into the room): Zombie_ReenterRoom runs them. */
ZombieStep gZombieReenterSteps[5] = {
    Zombie_ReturnToRoomStart,
    Zombie_WaitInitialIncline,
    Zombie_AppearSequence,
    Zombie_AppearTimedOrSkip,
    Zombie_ComeInFourCycles,
};

/* The pieces of Zombie_GoThroughDoor. */
ZombieStep gZombieGoThroughDoorPieces[10] = {
    Zombie_GoThroughDoorStart,
    Zombie_WalkToDoorSpot,
    Zombie_ChooseDoorStep,
    Zombie_LeaveByDoor,
    Zombie_WaitAtDoor,
    Zombie_OpenDoorAfterWait,
    Zombie_StartSidestepWhenDone,
    Zombie_HoldDoorAndStepToSpot,
    Zombie_IdleWhenDone,
    Zombie_WaitAtDoorByStatus,
};

/* The pieces of Zombie_OpenDoor. */
ZombieStep gZombieOpenDoorPieces[4] = {
    Zombie_OpenDoorStart,
    Zombie_TurnToDoorFacing,
    Zombie_ProbeZoneAhead,
    Zombie_WaitSlopeAndCrossDoor,
};

/* The pieces of Zombie_ComeInDoor. */
ZombieStep gZombieComeInDoorPieces[8] = {
    Zombie_ComeInDoorStart,
    Zombie_WaitThenFollowRoute,
    Zombie_EnterDoorStepByStatus,
    Zombie_WaitThenWalkOn,
    Zombie_StartTimedMotion,
    Zombie_WaitInDoorway,
    Zombie_NextPhaseWhenDone,
    Zombie_WaitForDoorSwitch,
};

/* The pieces of Zombie_ComeInLinkedDoor. */
ZombieStep gZombieComeInLinkedDoorPieces[8] = {
    Zombie_ComeInLinkedDoorStart,
    Zombie_WaitThenFollowRoute,
    Zombie_EnterDoorStepByStatus,
    Zombie_WaitThenWalkOn,
    Zombie_StartTimedMotion,
    Zombie_WaitInDoorway,
    Zombie_NextPhaseWhenDone,
    Zombie_WaitForDoorSwitch,
};

/* Choosing the next action by zombie kind. */

/* The next move by kind when a move ends (Enemy_SaveOldActionAndEnd). */
ZombieStep gZombieChoosersAfterMove[11] = {
    Zombie_ChooseWalkStepBySlope,
    Zombie_ChooseNextAction,
    Zombie_ChooseMarkStep,
    Zombie_EnterFollowRoute,
    Zombie_ChooseStepRandomly,
    Zombie_ChooseIdleStep,
    Zombie_ChooseActionKind6,
    Zombie_ChooseStepByHomeDistance,
    Zombie_ChoosePatrolStepBySlope,
    Zombie_ChooseLieOrSlowWalk,
    Zombie_ChooseStartStep,
};

/* The next move by kind when it starts wandering (Zombie_StartWander). */
ZombieStep gZombieChoosersOnWander[11] = {
    Zombie_ChooseBaseAction,
    Zombie_ChooseNextAction,
    Zombie_ChooseMarkStep,
    Zombie_EnterFollowRoute,
    Zombie_EnterGoToTarget,
    Zombie_ChooseActionKind5,
    Zombie_ChooseActionKind6,
    Zombie_ChooseHomeAction,
    Zombie_ChooseBaseAction,
    Zombie_ChooseChaseStepByDistance,
    Zombie_ChooseBaseAction,
};

/* The next move by kind when an action ends (Enemy_EndAction). */
ZombieStep gZombieChoosersAfterAction[11] = {
    Zombie_ChooseBaseAction,
    Zombie_ChooseNextAction,
    Zombie_ChooseMarkStep,
    Zombie_EnterFollowRoute,
    Zombie_ChooseActionKind4,
    Zombie_ChooseActionKind5,
    Zombie_ChooseActionKind6,
    Zombie_ChooseHomeAction,
    Zombie_ChooseBaseAction,
    Zombie_ChooseChaseStepByDistance,
    Zombie_ChooseBaseAction,
};
