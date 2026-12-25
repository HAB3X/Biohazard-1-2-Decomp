/* FILE 2 ONLY | game > enemies > dog > step_tables_f2.c */
/* The dog's step tables, File 2. Each frame the dog runs one function: gDogActions picks its action by act[0], and
   that action's table picks the step by act[1]. dog_f2.c's file top says what each step does; func_ names are
   steps not turned into C yet.

   The names are worked out from what each holds.

   Games: File 2 only.
   Versions: Japanese. */
#include "dog_steps.h"

/* The actions: 0 set-up, 1 moving, 2 attacking, 3 hurt, 4 down, 5 hidden. */
EnemyStep gDogActions[6] = {
    Dog_StartF2,
    Dog_RunMoveActionF2,
    Dog_RunAttackActionF2,
    (EnemyStep)Dog_RunHurtActionF2,
    (EnemyStep)Dog_RunDownActionF2,
    (EnemyStep)Dog_RunHiddenActionF2,
};

/* Action 1, moving: its 9 steps. */
EnemyStep gDogMoveSteps[9] = {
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

/* Action 3, hurt: its 5 steps. */
ActorDStep gDogHurtStepsF2[5] = {
    Dog_FlinchF2,
    Dog_TurnBackToAttackerStepF2,
    (ActorDStep)Dog_RecoilStepF2,
    (ActorDStep)Dog_FallDownStepF2,
    Dog_StepBallisticRecoilF2,
};

/* Action 4, down: its 6 steps. */
ActorDStep gDogDownStepsF2[6] = {
    Dog_PlayHurtMotionF2,
    Dog_LieDownAndTwitchF2,
    Dog_GetUpStepF2,
    Dog_PlayFallMotion,
    (ActorDStep)Dog_LieDownStepF2,
    Dog_FadeAwayStepF2,
};

/* Action 5, hidden: its 5 steps. */
ActorDStep gDogHiddenStepsF2[5] = {
    Dog_WaitForSignalStepF2,
    (ActorDStep)Dog_WakeUpStep,
    (ActorDStep)Dog_WaitOutDelayStep,
    Dog_DropInStepF2,
    Dog_HiddenReturnStepF2,
};
