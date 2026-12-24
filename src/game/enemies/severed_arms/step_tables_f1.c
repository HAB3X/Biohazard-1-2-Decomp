/* FILE 1 ONLY | game > enemies > severed arms > step_tables_f1.c */
/* The pair of severed arms (enemy type 59), File 1: the table of actions, and the pieces of two steps.

   Games: File 1 only.
   Versions: Japanese. */
#include "severed_arms_steps.h"

/* The actions, by the number in act[0]. */
EnemyStep gSeveredArmsActions[6] = {
    SeveredArms_Init, /* 0: set up */
    SeveredArms_RunWaitAction, /* 1: wait */
    SeveredArms_RunAttackAction, /* 2: attack */
    SeveredArms_Hurt, /* 3: hurt */
    SeveredArms_RunDeadAction, /* 4: dead */
    SeveredArms_RunPutAwayAction, /* 5: put away */
};

/* The pieces of the grab (attack, step 1), by the number in act[2]. */
EnemyStep gSeveredArmsGrabPieces[6] = {
    SeveredArms_StartGrabWait, /* 0: allow a second */
    SeveredArms_WaitForHold, /* 1: wait for the victim to be held */
    SeveredArms_PlayHoldEntry, /* 2: take hold */
    SeveredArms_HoldVictim, /* 3: hold */
    SeveredArms_FinishGrab, /* 4: let go */
    SeveredArms_FinishGrab, /* 5: let go */
};

/* The pieces of reaching out (attack, step 0), by the number in act[2]. */
EnemyStep gSeveredArmsReachPieces[3] = {
    SeveredArms_AppearPhase,
    SeveredArms_SettlePhase,
    SeveredArms_ReachUntilTouch,
};
