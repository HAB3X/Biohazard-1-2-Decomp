/* FILE 1 ONLY | game > enemies > licker > step_tables_f1.c */
/* The licker's action table and the step table of each action, File 1. Each frame the licker runs the function of its
   action (act[0], gLickerActions); that function runs its step (act[1]) from the action's own table below. licker.c's
   file top says what each step does.

   The table names are worked out from what each holds.

   Games: File 1 only.
   Versions: Japanese. */
#include "licker_steps.h"

/* The actions (act[0]): 0 set up, 1 moving, 2 attacking, 3 hurt, 4 down, 5 hidden. */
EnemyStep gLickerActions[6] = {
    Licker_Init,
    Licker_RunMovingAction,
    Licker_RunAttackAction,
    Licker_RunHurtAction,
    Licker_RunDownAction,
    Licker_RunHiddenAction,
};

/* The steps of action 1, moving (Licker_RunMovingAction). */
EnemyStep gLickerMoveSteps[22] = {
    Licker_IdleStep,
    Licker_WalkRouteStep,
    (EnemyStep)Licker_LookAroundStep,
    tick_spin_in_place,
    Licker_TurnToFaceTargetStep,
    Licker_ChaseWithMotion6,
    Licker_ChaseWithMotion7,
    Licker_SideStepTurnStep,
    Licker_IdleThenChooseStep,
    Licker_SideStepOppositeStep,
    Licker_TurnAwayStep,
    Licker_BackAwayStep,
    Licker_SideStepTurnRepeatStep,
    (EnemyStep)Licker_CrouchWaitStep,
    (EnemyStep)Licker_JumpDownStep,
    Licker_ChangeSurfaceStep,
    Licker_TurnToSurface,
    Licker_WalkOntoCeilingStep,
    Licker_WalkToGoalStep,
    Licker_RestWhileFlagStep,
    (EnemyStep)Licker_ReachForGoalStep,
    Licker_GlideToSentPose,
};

/* The steps of action 2, attacking (Licker_RunAttackAction). */
EnemyStep gLickerAttackSteps[4] = {
    Licker_MeleeAttackStep,
    (EnemyStep)Licker_ReachForTargetStep,
    Licker_PounceStep,
    Licker_HoldTargetStep,
};

/* The steps of action 3, hurt (Licker_RunHurtAction). */
EnemyStep gLickerHurtSteps[6] = {
    Licker_Flinch,
    Licker_RecoilStep,
    Licker_RecoilFallStep,
    Licker_KnockedOffSurfaceStep,
    (EnemyStep)Licker_FallFromSurfaceStep,
    Licker_RecoilAndFall,
};

/* The steps of action 4, down (Licker_RunDownAction). */
EnemyStep gLickerDownSteps[9] = {
    Licker_FallDownStep,
    Licker_ReviveA,
    Licker_CollapseA,
    Licker_LieStep,
    Licker_LieDownStep,
    Licker_ReviveB,
    Licker_CollapseB,
    Licker_LieOtherSideStep,
    Licker_FadeOutStep,
};

/* The steps of action 5, hidden (Licker_RunHiddenAction). */
EnemyStep gLickerHiddenSteps[6] = {
    Licker_WaitToComeOutStep,
    Licker_ReturnFromHidingStep,
    Licker_DropInStep,
    Licker_WalkInStep,
    Licker_HiddenSignalStep,
    Licker_HideStep,
};
