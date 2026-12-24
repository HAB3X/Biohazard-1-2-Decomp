/* FILE 1 ONLY | game > enemies > zombie > step_tables_f1.c */
/* The zombie's action table and the step tables of actions 1 and 5, File 1. Each frame the zombie runs the function
   of its action (act[0], gZombieActions); actions 1 and 5 then run the function of their step (act[1]) from the
   tables below. The other actions' steps are in substeps_f1.c. Numbers in the comments are the row numbers that
   act[0] and act[1] hold.

   Games: File 1 only.
   Versions: Japanese. */
#include "zombie_steps.h"

/* The actions (act[0]). 6, 8, 9 and 11 only play a looping motion (Enemy_PlayLoopingMotion).

   Games: File 1 only.
   Versions: Japanese. */
ZombieStep gZombieActions[12] = {
    /*  0 */ Zombie_Init,
    /*  1 */ Zombie_Move,
    /*  2 */ Zombie_RunGrab,
    /*  3 */ Zombie_MarkSetAndRunStep,
    /*  4 */ Zombie_Downed,
    /*  5 */ Zombie_RunSpecialStep,
    /*  6 */ (ZombieStep)Enemy_PlayLoopingMotion,
    /*  7 */ Zombie_UseDoor,
    /*  8 */ (ZombieStep)Enemy_PlayLoopingMotion,
    /*  9 */ (ZombieStep)Enemy_PlayLoopingMotion,
    /* 10 */ Zombie_ReenterRoom,
    /* 11 */ (ZombieStep)Enemy_PlayLoopingMotion,
};

/* The steps of action 1, moving about (act[1]): idling, walking routes and slopes, chasing, patrolling, lying in
   wait. "SlopePlus" is the step for going uphill, "SlopeMinus" downhill.

   Games: File 1 only.
   Versions: Japanese. */
ZombieStep gZombieMoveSteps[38] = {
    /*  0 */ Zombie_Idle,
    /*  1 */ Zombie_WalkRoute,
    /*  2 */ Zombie_WalkSlopePlus,
    /*  3 */ Zombie_WalkSlopeMinus,
    /*  4 */ Zombie_Chase,
    /*  5 */ Zombie_Rush,
    /*  6 */ Zombie_Pause,
    /*  7 */ Zombie_ChaseSlopePlus,
    /*  8 */ Zombie_ChaseSlopeMinus,
    /*  9 */ Zombie_ReachForTarget,
    /* 10 */ Zombie_Patrol,
    /* 11 */ Zombie_HoldPose,
    /* 12 */ Zombie_LieStill,
    /* 13 */ Zombie_ChaseAround,
    /* 14 */ Zombie_GoToPoint,
    /* 15 */ Zombie_GoSlopePlus,
    /* 16 */ Zombie_GoSlopeMinus,
    /* 17 */ Zombie_GoAroundObstacle,
    /* 18 */ Zombie_ApproachObstacle,
    /* 19 */ Zombie_ChaseDirect,
    /* 20 */ Zombie_ReturnHome,
    /* 21 */ Zombie_WalkToMark,
    /* 22 */ Zombie_ActAtMark,
    /* 23 */ Zombie_FollowRoute,
    /* 24 */ Zombie_StandAtPlacement,
    /* 25 */ Zombie_LieWait,
    /* 26 */ Zombie_SlowRouteWalk,
    /* 27 */ Zombie_ReachChase,
    /* 28 */ Zombie_LieAfterGrab,
    /* 29 */ Zombie_GoToTargetNode,
    /* 30 */ Zombie_LieInWait,
    /* 31 */ Zombie_WalkAfterTarget,
    /* 32 */ Zombie_WalkRouteToNextDoor,
    /* 33 */ Zombie_IdleThenHalfTurnGrab,
    /* 34 */ Zombie_LieUntilTargetNear,
    /* 35 */ Zombie_LieUntilTargetNearOtherPose,
    /* 36 */ Zombie_LieForAWhile,
    /* 37 */ Zombie_SlideBackToSavedPlace,
};

/* The steps of action 5 (act[1]): a zombie hidden or waiting until its enemy set is released, then coming in (by a
   door, getting up, dropping in). Rows 30, 31 and 40 to 54 end the action at once (Zombie_EndActionStep).

   Games: File 1 only.
   Versions: Japanese. */
ZombieStep gZombieHiddenSteps[55] = {
    /*  0 */ Zombie_IdleUntilSetReleased,
    /*  1 */ Zombie_IdleUntilSetReleased,
    /*  2 */ Zombie_WaitThenEnterByDoor,
    /*  3 */ Zombie_WaitForRelease,
    /*  4 */ Zombie_WaitForSetThenGetUp,
    /*  5 */ Zombie_WaitForSetThenDown,
    /*  6 */ Zombie_WaitForSetThenStand,
    /*  7 */ Zombie_WaitForSetThenDownVariant,
    /*  8 */ Zombie_HoldUntilReleased,
    /*  9 */ Zombie_WaitLyingThenRise,
    /* 10 */ Zombie_WaitThenFallIn,
    /* 11 */ Zombie_SetFlagAndLeave,
    /* 12 */ Zombie_WaitForSetThenWalk,
    /* 13 */ Zombie_WaitForSetThenReach,
    /* 14 */ Zombie_AppearAfterDelay,
    /* 15 */ Zombie_ComeOutOfDoor,
    /* 16 */ Zombie_HideThenReturnToStandSpot,
    /* 17 */ Zombie_HideInPlace,
    /* 18 */ Zombie_HideThenWalkIn,
    /* 19 */ Zombie_HideThenShowAndChoose,
    /* 20 */ Zombie_HideThenGetUp,
    /* 21 */ Zombie_RunMotionChain,
    /* 22 */ Zombie_EnterHoldPose,
    /* 23 */ Zombie_ShowAndWalk,
    /* 24 */ Zombie_WaitForEventThenLeave,
    /* 25 */ Zombie_HideThenWalkForAWhile,
    /* 26 */ Zombie_WaitHiddenThenLieStill,
    /* 27 */ Zombie_WalkToRoutePoint,
    /* 28 */ Zombie_DropOnFlag,
    /* 29 */ Zombie_WaitThenSlowWalkIn,
    /* 30 */ Zombie_EndActionStep,
    /* 31 */ Zombie_EndActionStep,
    /* 32 */ Zombie_DropToFloor,
    /* 33 */ Zombie_HideThenWalkAndGetUp,
    /* 34 */ Zombie_WaitThenDropIn,
    /* 35 */ Zombie_WaitThenAttackIn,
    /* 36 */ Zombie_StandThenRaiseFlag,
    /* 37 */ Zombie_StandThenStart,
    /* 38 */ Zombie_LieThenStart,
    /* 39 */ Zombie_LieThenStartOtherPose,
    /* 40 */ Zombie_EndActionStep,
    /* 41 */ Zombie_EndActionStep,
    /* 42 */ Zombie_EndActionStep,
    /* 43 */ Zombie_EndActionStep,
    /* 44 */ Zombie_EndActionStep,
    /* 45 */ Zombie_EndActionStep,
    /* 46 */ Zombie_EndActionStep,
    /* 47 */ Zombie_EndActionStep,
    /* 48 */ Zombie_EndActionStep,
    /* 49 */ Zombie_EndActionStep,
    /* 50 */ Zombie_EndActionStep,
    /* 51 */ Zombie_EndActionStep,
    /* 52 */ Zombie_EndActionStep,
    /* 53 */ Zombie_EndActionStep,
    /* 54 */ Zombie_EndActionStep,
};
