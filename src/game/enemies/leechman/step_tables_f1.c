/* FILE 1 ONLY | game > enemies > leechman > step_tables_f1.c */
/* The Leech Man's lists of functions. The game finds the function to run by number: the first list by the Leech Man's
   action (act[0]), the others by the step of that action (act[1]).

   Games: File 1 only.
   Versions: Japanese. */
#include "leechman_steps.h"

/* By action: 0 set up, 1 moving about, 2 attacking, 3 hurt, 4 down, 5 hidden. */
EnemyStep D_006D6F20[6] = {
    Leechman_Init,
    Leechman_RunAction1,
    Leechman_Attack,
    Leechman_Hurt,
    Leechman_Down,
    Leechman_Hidden,
};

/* The steps of moving about (action 1), 0 to 15. */
EnemyStep D_006D6F40[16] = {
    Leechman_IdleStep,
    Leechman_ListenStep,
    (EnemyStep)Leechman_TurnWhileIdleStep,
    Leechman_WalkAlongRouteStep,
    Leechman_WaitStep,
    Leechman_ChaseTarget,
    Leechman_TurnInPlaceStep,
    Leechman_LungeStep,
    Leechman_ChaseItem,
    Leechman_ReachItem,
    Leechman_TakeItemStep,
    Leechman_WalkToPoint,
    (EnemyStep)Leechman_LeaveRoomStep,
    (EnemyStep)Leechman_UseSpecialDoorStep,
    (EnemyStep)Leechman_StrikeDoor,
    Leechman_GlideStep,
};

/* The steps of attacking (action 2): 0 the swipe, 1 the reach to grab, 2 and 3 the two grabs. */
EnemyStep jtbl_006D6F80[4] = {
    Leechman_SwipeTarget,
    (EnemyStep)Leechman_GrabAttackStep,
    Leechman_GrabMotion15,
    Leechman_GrabMotion19,
};

/* The steps of being down (action 4), 0 to 7. */
EnemyStep jtbl_006D6F90[8] = {
    Leechman_LieDownStep,
    Leechman_GetUpStep,
    Leechman_LieStillStep,
    Leechman_GetUpAfterLieStillStep,
    Leechman_HoldTurnedStep,
    Leechman_PlayTurnedMotionStep,
    Leechman_HoldTurnedOtherWayStep,
    Leechman_PlayTurnedOtherWayMotionStep,
};

/* The steps of being hidden (action 5), 0 to 4. */
EnemyStep jtbl_006D6FB0[5] = {
    Leechman_StayHidden,
    Leechman_EnterAtPlace,
    Leechman_WaitToEmergeStep,
    Leechman_EmergeAtSpawnPoint,
    Leechman_HideForAWhileStep,
};
