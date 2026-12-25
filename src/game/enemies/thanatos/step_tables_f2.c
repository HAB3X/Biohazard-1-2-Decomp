/* FILE 2 ONLY | game > enemies > thanatos > step_tables_f2.c */
/* The first table selects an action. The following tables select a step within that action.

   Games: File 2 only.
   Versions: Japanese. */
#include "thanatos_steps.h"

/* Actions. */
EnemyStep D_0074C830[12] = {
    func_006CECE0,
    func_006CF640,
    Thanatos_RunAction,
    Thanatos_Hurt,
    func_006D4680,
    Thanatos_StepMain,
    (EnemyStep)Thanatos_FollowTarget,
    Thanatos_RunSpottedAction,
    func_006D2F00,
    Thanatos_RunUntouchableAction,
    (EnemyStep)Thanatos_Hidden,
    (EnemyStep)Enemy_StepReturnToPost,
};

/* Roaming. */
EnemyStep jtbl_0074C860[5] = {
    Thanatos_WanderStep, Thanatos_StepTurnAround, Thanatos_StepWalkAbout, Thanatos_StepWalkAbout, Thanatos_StepGoToSpot,
};

/* Attacks. */
EnemyStep D_0074C890[4] = {
    Thanatos_StrikeStepF2,
    Thanatos_StrikeStepF2,
    Thanatos_TurnAndWatchTarget,
    Thanatos_StrikeStepF2,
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
EnemyStep D_0074C878[3] = {
    Thanatos_StepStand,
    Thanatos_StepStand,
    Thanatos_StepStand,
};

/* Entering the room. */
EnemyStep jtbl_0074C8B8[3] = {
    Thanatos_StepDoorBreakthroughF2,
    Thanatos_StepBreakIn,
    Thanatos_WaitThenChooseNext,
};
