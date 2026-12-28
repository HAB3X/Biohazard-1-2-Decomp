/* FILE 2 ONLY | game > enemies > licker > step_tables_f2.c */
/* The licker's step tables, File 2. Each frame it runs one function: gLickerActions picks its action by act[0], and
   that action's table picks the step by act[1]. func_ names are steps not turned into C yet.

   The table names are worked out from what each holds.

   Games: File 2 only.
   Versions: Japanese. */
#include "licker_steps.h"

/* The actions: 0 set-up, 1 moving, 2 attacking, 3 hurt, 4 down, 5 hidden. */
EnemyStep gLickerActions[6] = {
    Licker_InitF2,
    Licker_RunMovingAction,
    Licker_RunAttackAction,
    Licker_RunHurtAction,
    Licker_RunDownAction,
    Licker_RunHiddenAction,
};

/* Action 1, moving: its 16 steps. */
EnemyStep gLickerMoveSteps[16] = {
    Licker_IdleStep,
    Licker_WalkRouteStep,
    (EnemyStep)Licker_LookAroundStep,
    tick_spin_in_place,
    Licker_TurnToFaceTargetStep,
    Licker_ChaseWalkStep,
    Licker_ChaseRunStep,
    Licker_SideStepTurnStep,
    Licker_IdleThenChooseStep,
    Licker_SideStepTurnRepeatStep,
    (EnemyStep)Licker_CrouchWaitStep,
    (EnemyStep)Licker_JumpDownStep,
    Licker_ChangeSurfaceStep,
    Licker_TurnToSurface,
    Licker_WalkOntoCeilingStep,
    Licker_GlideToSavedPointStep,
};

/* Action 2, attacking: its 4 steps. */
EnemyStep gLickerAttackStepsF2[4] = {
    Licker_MeleeAttackStep,
    (EnemyStep)Licker_ReachForTargetStep,
    Licker_PounceStep,
    Licker_HoldTargetStep,
};

/* Action 3, hurt: its 6 steps. */
EnemyStep gLickerHurtStepsF2[6] = {
    Licker_Flinch,
    Licker_RecoilStep,
    Licker_RecoilFallStep,
    (EnemyStep)Licker_KnockedOffSurfaceStep,
    (EnemyStep)Licker_FallFromSurfaceStep,
    (EnemyStep)Licker_RecoilAndFall,
};

/* Action 4, down: its 9 steps. */
EnemyStep gLickerDownStepsF2[9] = {
    Licker_FallDownStep,
    Licker_ReviveStep,
    Licker_StepFallAndLie,
    Licker_LieStep,
    Licker_LieDownStep,
    Licker_ReviveOtherSideStep,
    Licker_StepFallAndLieOtherSide,
    Licker_LieOtherSideStep,
    Licker_FadeOutStep,
};

/* Action 5, hidden: its 6 steps. */
EnemyStep gLickerHiddenStepsF2[6] = {
    Licker_HiddenStepEmpty,
    (EnemyStep)Licker_HiddenStepEmptyOne,
    (EnemyStep)Licker_HiddenStepEmptyTwo,
    (EnemyStep)Licker_HiddenStepEmptyThree,
    Licker_HiddenSignalStep,
    Licker_HideStep,
};
