/* FILE 2 ONLY | game > enemies > severed arms > step_tables_f2.c */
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
SeveredArmStep D_00740DD0[6] = {
    (SeveredArmStep)SeveredArms_StartGrabWait,
    SeveredArms_WaitForHoldStep,
    (SeveredArmStep)SeveredArms_PlayHoldEntry,
    (SeveredArmStep)SeveredArms_HoldVictim,
    (SeveredArmStep)SeveredArms_LetGoStep,
    (SeveredArmStep)SeveredArms_LetGoStep,
};

/* Reaching out. */
EnemyStep jtbl_006FFFB8[3] = {
    SeveredArms_AppearPhase,
    SeveredArms_SettlePhase,
    SeveredArms_ReachUntilTouch,
};
