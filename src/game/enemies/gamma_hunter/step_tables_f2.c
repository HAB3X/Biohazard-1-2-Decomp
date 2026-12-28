/* FILE 2 ONLY | game > enemies > gamma hunter > step_tables_f2.c */
/* The first table selects an action. The following tables select a step within that action.

   Games: File 2 only.
   Versions: Japanese. */
#include "gamma_hunter_steps.h"

/* Actions. */
EnemyStep D_00718440[5] = {
    GammaHunter_StartF2,
    GammaHunter_Move,
    GammaHunter_Attack,
    GammaHunter_Hurt,
    GammaHunter_Down,
};

/* Movement. */
EnemyStep D_00718460[8] = {
    GammaHunter_IdleCycle,
    GammaHunter_WalkRoute,
    GammaHunter_TurnInPlaceStep,
    GammaHunter_IdleStep,
    GammaHunter_ChaseTarget,
    (EnemyStep)GammaHunter_SideStepTurnStep,
    GammaHunter_LeapStep,
    GammaHunter_GlideToSavedSpot,
};

/* Attacks. */
EnemyStep jtbl_006D6280[8] = {
    GammaHunter_LeapAttackStep,
    GammaHunter_LungeFromWaterStepF2,
    GammaHunter_StepSwallowPull,
    GammaHunter_GrabAttackStep,
    GammaHunter_GrabSwallowFront,
    GammaHunter_GrabAttackOtherStep,
    GammaHunter_GrabSwallowJump,
    GammaHunter_SwipeStep,
};

/* After a hit. */
EnemyStep jtbl_006D62A0[4] = {
    GammaHunter_Flinch,
    GammaHunter_FlinchBySide,
    GammaHunter_FinishFall,
    GammaHunter_KnockbackFlyStep,
};

/* Down. */
EnemyStep jtbl_006D62B0[9] = {
    GammaHunter_LieDownStep,
    GammaHunter_GetUpTurnedStep,
    GammaHunter_StepFallAndLie,
    GammaHunter_LieDownAgainStep,
    GammaHunter_GetUpStep,
    GammaHunter_StepDieForward,
    GammaHunter_LieDownLastStep,
    GammaHunter_GetUpLastStep,
    GammaHunter_StepDieBackward,
};
