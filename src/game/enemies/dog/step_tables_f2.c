/* FILE 2 ONLY | game > enemies > dog > step_tables_f2.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "dog_steps.h"

/* Actions. */
EnemyStep gDogActions[6] = {
    Dog_StartF2,
    Dog_RunMoveActionF2,
    Dog_RunAttackActionF2,
    (EnemyStep)Dog_RunHurtActionF2,
    (EnemyStep)Dog_RunDownActionF2,
    (EnemyStep)Dog_RunHiddenActionF2,
};

/* Movement. */
EnemyStep D_0071C590[9] = {
    Dog_SearchIdleStepF2,
    Dog_RoamStepF2,
    Dog_ReactToTargetStep,
    Dog_ChaseStepF2,
    Dog_StepRunToTarget,
    Dog_MoveStep6,
    Dog_IdleWaitStepF2,
    Dog_StepTurnRound,
    Dog_GlideToSentPose,
};

/* After a hit. */
ActorDStep jtbl_0071C5D0[5] = {
    Dog_FlinchF2,
    Dog_TurnBackToAttackerStepF2,
    (ActorDStep)Dog_RecoilStepF2,
    (ActorDStep)Dog_FallDownStepF2,
    Dog_StepBallisticRecoilF2,
};

/* Down. */
ActorDStep jtbl_0071C5F0[6] = {
    Dog_PlayHurtMotionF2, Dog_LieDownAndTwitchF2,          Dog_GetUpStepF2,
    Dog_PlayFallMotion,   (ActorDStep)Dog_LieDownStepF2, Dog_FadeAwayStepF2,
};

/* Hidden. */
ActorDStep jtbl_0071C610[5] = {
    Dog_WaitForSignalStepF2,
    (ActorDStep)Dog_WakeUpStep,
    (ActorDStep)Dog_WaitOutDelayStep,
    Dog_DropInStepF2,
    Dog_HiddenReturnStepF2,
};
