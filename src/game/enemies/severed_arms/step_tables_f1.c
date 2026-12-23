/* FILE 1 ONLY | game > enemies > severed arms > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "severed_arms_steps.h"

/* Actions. */
EnemyStep D_006FFED0[6] = {
    SeveredArms_Init,
    SeveredArms_RunWaitAction,
    SeveredArms_RunAttackAction,
    SeveredArms_Hurt,
    SeveredArms_RunStep,
    SeveredArms_Reset,
};

/* Holding a victim. */
EnemyStep D_006FFFD0[6] = {
    SeveredArms_StartGrabWait,
    SeveredArms_WaitForHold,
    SeveredArms_PlayHoldEntry,
    SeveredArms_HoldVictim,
    SeveredArms_FinishGrab,
    SeveredArms_FinishGrab,
};

/* Reaching out. */
EnemyStep jtbl_006FFFB8[3] = {
    SeveredArms_AppearPhase,
    SeveredArms_SettlePhase,
    SeveredArms_ReachUntilTouch,
};
