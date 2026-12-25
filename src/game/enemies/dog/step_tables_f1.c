/* FILE 1 ONLY | game > enemies > dog > step_tables_f1.c */
/* The dog's step tables, File 1. Each frame the dog runs one function: gDogActions picks its action by act[0], and
   that action's table picks the step by act[1]. dog.c's file top says what each step does.

   The names are worked out from what each holds.

   Games: File 1 only.
   Versions: Japanese. */
#include "dog_steps.h"

/* The actions: 0 set-up, 1 moving, 2 attacking, 3 hurt, 4 down, 5 hidden. */
EnemyStep gDogActions[6] = {
    Dog_Setup,
    Dog_RunMoveAction,
    Dog_Attack,
    Dog_RunHurtAction,
    Dog_RunDownAction,
    Dog_RunHiddenAction,
};

/* Action 1, moving: its 16 steps. */
EnemyStep gDogMoveSteps[16] = {
    Dog_IdleStep,
    Dog_RoamStep,
    Dog_MoveStep2,
    Dog_ReactToTargetStep,
    Dog_ChaseStep,
    Dog_RushTargetStep,
    Dog_MoveStep6,
    Dog_ApproachTargetStep,
    Dog_MoveStep8,
    Dog_CircleTargetStep,
    Dog_WatchTargetStep,
    Dog_WatchTargetLoopStep,
    Dog_TurnToTargetStep,
    (EnemyStep)Dog_EmptyMoveStep13,
    (EnemyStep)Dog_EmptyMoveStep14,
    Dog_GlideToSentPose,
};

/* Action 3, hurt: its 6 steps. */
EnemyStep gDogHurtSteps[6] = {
    Dog_Flinch,
    Dog_ThrowBackStep,
    Dog_RecoilStep,
    Dog_FallDownStep,
    Dog_StepBallisticRecoil,
    Dog_TumbleOffLedgeStep,
};

/* Action 4, down: its 6 steps. */
EnemyStep gDogDownSteps[6] = {
    Dog_PlayFallMotion,
    Dog_LieDownAndTwitch,
    Dog_GetUpStep,
    Dog_DownStep3,
    Dog_DownStep4,
    Dog_FadeAwayStep,
};

/* Action 5, hidden: its 6 steps. */
EnemyStep gDogHiddenSteps[6] = {
    Dog_WaitForSignalStep,
    Dog_WakeUpStep,
    Dog_WaitOutDelayStep,
    Dog_DropInStep,
    Dog_AmbushRestStep,
    Dog_HiddenReturnStep,
};

/* Action 2, attacking: leap, lunge and grab, bite. */
EnemyStep gDogAttackSteps[3] = {
    Dog_LeapAttackStep,
    Dog_LungeAndGrabStep,
    Dog_BiteHeldTarget,
};
