/* FILE 1 ONLY | game > enemies > thanatos > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action.

   Games: File 1 only.
   Versions: Japanese. */
#include "thanatos_steps.h"

/* Actions. */
EnemyStep D_00707AB0[11] = {
    Thanatos_SetUp,
    Thanatos_Roam,
    Thanatos_Attack,
    Thanatos_Hurt,
    Thanatos_SlideToSavedSpot,
    Thanatos_Wait,
    Thanatos_Chase,
    Thanatos_RunTargetAction,
    Thanatos_GoToNextRoom,
    Thanatos_ComeIntoRoom,
    Thanatos_Hidden,
};

/* Roaming. */
EnemyStep jtbl_00707AE0[5] = {
    Thanatos_WanderStep,
    Thanatos_TurnAndWaitStep,
    Thanatos_StepWalkAbout,
    Thanatos_StepWalkAbout,
    Thanatos_StepGoToSpot,
};

/* Attacks. */
EnemyStep D_00707B10[4] = {
    Thanatos_StrikeStep,
    Thanatos_StrikeStep,
    Thanatos_TurnAndWatchTarget,
    Thanatos_StrikeStep,
};

/* After a hit. */
EnemyStep jtbl_00707B20[6] = {
    Thanatos_Flinch,
    Thanatos_ReactToHit,
    Thanatos_ReactToHit,
    Thanatos_FlinchMotion10,
    Thanatos_StaggerAndHold,
    Thanatos_Flinch,
};

/* Waiting. */
EnemyStep D_00707AF8[3] = {
    Thanatos_WaitStep,
    Thanatos_WaitStep,
    Thanatos_WaitStep,
};

/* Entering the room. */
EnemyStep jtbl_00707B38[3] = {
    Thanatos_StepDoorBreakthrough,
    Thanatos_BurstIntoRoom,
    Thanatos_PauseAfterEntryStep,
};
