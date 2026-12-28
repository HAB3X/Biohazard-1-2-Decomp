/* FILE 2 ONLY | game > enemies > alpha hunter > step_tables_f2.c */
/* The alpha hunter's step tables, File 2. Each frame it runs one function: gAlphaHunterActions picks its action by
   act[0], and that action's table picks the step by act[1]. func_ names are steps not turned into C yet.

   The table names are worked out from what each holds.

   Games: File 2 only.
   Versions: Japanese. */
#include "alpha_hunter_steps.h"

/* The actions: 0 set-up, 1 moving, 2 attacking, 3 hurt, 4 down, 5 hidden, 7 coming in, 10 reset; 6, 8 and 9
   are not used. */
EnemyStep gAlphaHunterActions[11] = {
    AlphaHunter_InitF2,
    AlphaHunter_RunMoveActionF2,
    (EnemyStep)AlphaHunter_RunAttackActionF2,
    (EnemyStep)AlphaHunter_RunHurtActionF2,
    (EnemyStep)AlphaHunter_RunDownActionF2,
    (EnemyStep)AlphaHunter_RunHiddenActionF2,
    (EnemyStep)AlphaHunter_UnusedActionF2,
    AlphaHunter_RunEntryAction,
    (EnemyStep)AlphaHunter_UnusedActionF2,
    (EnemyStep)AlphaHunter_UnusedActionF2,
    (EnemyStep)AlphaHunter_RunResetActionF2,
};

/* Action 1, moving: its 12 steps (File 1's 12, turning on the spot, is not here). */
EnemyStep gAlphaHunterMoveSteps[12] = {
    AlphaHunter_IdleF2,
    (EnemyStep)AlphaHunter_Roam,
    (EnemyStep)AlphaHunter_StandAndAimF2,
    AlphaHunter_ChaseTarget,
    AlphaHunter_ApproachTarget,
    AlphaHunter_RunAfterTargetF2,
    AlphaHunter_HopForward,
    AlphaHunter_BackHop,
    AlphaHunter_BackAwayStep,
    AlphaHunter_PlayMotion6ThenChoose,
    AlphaHunter_WaitAndWatch,
    (EnemyStep)AlphaHunter_GlideToSentPose,
};

/* Action 2, attacking: its 6 steps, in File 1's order. */
ActorDStep gAlphaHunterAttackStepsF2[6] = {
    AlphaHunter_AttackWeakTargetF2,
    AlphaHunter_MidRangeAttack,
    AlphaHunter_TrackingAttackF2,
    AlphaHunter_AttackUnarmedTarget,
    (ActorDStep)AlphaHunter_TurnAndPounce,
    AlphaHunter_CloseAttack,
};

/* Action 3, hurt: its 10 steps. */
ActorDStep gAlphaHunterHurtStepsF2[10] = {
    AlphaHunter_FlinchF2,
    (ActorDStep)AlphaHunter_StaggerFromHit,
    AlphaHunter_KnockBackStepF2,
    AlphaHunter_HopFromHit,
    (ActorDStep)AlphaHunter_FallAfterHit,
    AlphaHunter_KnockedDownF2,
    AlphaHunter_StepFallAndLie,
    AlphaHunter_StepThrown,
    (ActorDStep)AlphaHunter_RecoilThenRecoverOrDie,
    (ActorDStep)AlphaHunter_ResumeChaseF2,
};

/* Action 4, down: its 5 steps. */
ActorDStep gAlphaHunterDownStepsF2[5] = {
    AlphaHunter_LieDownPosture2F2,
    AlphaHunter_GetUpPosture2F2,
    AlphaHunter_LieDownPosture1F2,
    AlphaHunter_GetUpPosture1F2,
    AlphaHunter_FadeOutAndRelocate,
};

/* Action 5, hidden: its 7 steps (0 and 1 both hide). */
ActorDStep gAlphaHunterHiddenStepsF2[7] = {
    AlphaHunter_HideF2,
    AlphaHunter_HideF2,
    (ActorDStep)AlphaHunter_AppearAfterDelay,
    (ActorDStep)AlphaHunter_WaitForEventFlag,
    AlphaHunter_RiseAndDropIn,
    AlphaHunter_StepJumpIn,
    AlphaHunter_WaitForSetThenIdle,
};
