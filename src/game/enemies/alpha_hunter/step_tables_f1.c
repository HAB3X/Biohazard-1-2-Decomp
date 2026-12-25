/* FILE 1 ONLY | game > enemies > alpha hunter > step_tables_f1.c */
/* The alpha hunter's step tables, File 1. Each frame it runs one function: gAlphaHunterActions picks its action by
   act[0], and that action's table picks the step by act[1]. alpha_hunter.c's file top says what each step does.

   The table names are worked out from what each holds.

   Games: File 1 only.
   Versions: Japanese. */
#include "alpha_hunter_steps.h"

/* The actions: 0 set-up, 1 moving, 2 attacking, 3 hurt, 4 down, 5 hidden, 7 coming in, 10 reset; 6, 8 and 9
   are not used. */
EnemyStep gAlphaHunterActions[11] = {
    AlphaHunter_Init,
    AlphaHunter_RunMoveAction,
    AlphaHunter_RunAttackAction,
    AlphaHunter_RunHurtAction,
    AlphaHunter_RunDownAction,
    AlphaHunter_RunHiddenAction,
    (EnemyStep)AlphaHunter_UnusedAction,
    AlphaHunter_RunEntranceAction,
    (EnemyStep)AlphaHunter_UnusedAction,
    (EnemyStep)AlphaHunter_UnusedAction,
    AlphaHunter_RunResetAction,
};

/* Action 1, moving: its 13 steps. */
EnemyStep gAlphaHunterMoveSteps[13] = {
    AlphaHunter_Idle,
    AlphaHunter_Roam,
    AlphaHunter_StandAndAim,
    AlphaHunter_ChaseTarget,
    AlphaHunter_ApproachTarget,
    AlphaHunter_RunAfterTarget,
    AlphaHunter_HopForward,
    AlphaHunter_BackHop,
    AlphaHunter_BackAwayStep,
    AlphaHunter_PlayMotion6ThenChoose,
    AlphaHunter_WaitAndWatch,
    (EnemyStep)AlphaHunter_GlideToSentPose,
    AlphaHunter_TurnInPlaceStep,
};

/* Action 2, attacking: its 6 steps (AlphaHunter_TryStartAttack picks the step). */
EnemyStep gAlphaHunterAttackSteps[6] = {
    AlphaHunter_AttackWeakTarget,
    AlphaHunter_MidRangeAttack,
    AlphaHunter_TrackingAttack,
    AlphaHunter_AttackUnarmedTarget,
    AlphaHunter_TurnAndPounce,
    AlphaHunter_CloseAttack,
};

/* Action 3, hurt: its 10 steps. */
EnemyStep gAlphaHunterHurtSteps[10] = {
    AlphaHunter_Flinch,
    AlphaHunter_StaggerFromHit,
    AlphaHunter_RecoverFromHit,
    AlphaHunter_HopFromHit,
    AlphaHunter_FallAfterHit,
    AlphaHunter_KnockedDown,
    AlphaHunter_FallAfterStrongHit,
    AlphaHunter_HopFromHitThenKnockDown,
    AlphaHunter_RecoilThenRecoverOrDie,
    (EnemyStep)AlphaHunter_ResumeChase,
};

/* Action 4, down: its 5 steps. */
EnemyStep gAlphaHunterDownSteps[5] = {
    AlphaHunter_LieDownPosture2,
    AlphaHunter_GetUpPosture2,
    AlphaHunter_LieDownPosture1,
    AlphaHunter_GetUpPosture1,
    AlphaHunter_FadeOutAndRelocate,
};

/* Action 5, hidden: its 5 steps (0 and 1 both hide). */
EnemyStep gAlphaHunterHiddenSteps[5] = {
    AlphaHunter_Hide,
    AlphaHunter_Hide,
    AlphaHunter_AppearAfterDelay,
    AlphaHunter_WaitForEventFlag,
    AlphaHunter_RiseAndDropIn,
};

/* Action 7, coming into the room: its 4 steps. */
EnemyStep gAlphaHunterEntranceSteps[4] = {
    AlphaHunter_StepDoor,
    AlphaHunter_AppearAtStoredPlace,
    (EnemyStep)AlphaHunter_EntranceStep2,
    AlphaHunter_StepLinkedDoor,
};
