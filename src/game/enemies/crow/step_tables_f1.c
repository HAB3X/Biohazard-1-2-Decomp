/* FILE 1 ONLY | game > enemies > crow > step_tables_f1.c */
/* The File 1 crow's tables: the first picks the function of an action (act[0]), the others the function of a step
   (act[1]) within an action. The attack steps are in a table of their own, which Crow_Attack in crow.c reads. */
#include "crow_steps.h"

/* Actions. */
EnemyStep D_006D7F90[6] = {
    Crow_Init,
    Crow_RunMoveAction,
    Crow_Attack,
    Crow_RunHurtAction,
    Crow_Down,
    Crow_Waiting,
};

/* The steps of action 1 (moving about), by act[1]. */
EnemyStep D_006D7FB0[14] = {
    Crow_MoveStep0,
    Crow_MoveStep1,
    Crow_MoveStep2,
    Crow_MoveStep3,
    Crow_MoveStep4,
    Crow_IdlePeckOrLook,
    Crow_MoveStep6,
    Crow_TakeOffStep,
    Crow_ChaseFlyStep,
    Crow_DescendAndLand,
    Crow_ClimbAwayStep,
    Crow_DropAndTakeOff,
    Crow_RoamFlyStep,
    Crow_GlideToSentPose,
};

/* After a hit. */
EnemyStep jtbl_006D8000[8] = {
    Crow_TakeOffAfterHitStep,
    Crow_HurtAndTakeOffStep,
    Crow_HurtAndTakeOffStep,
    Crow_RecoilAndFlyOff,
    Crow_DiveAndLand,
    Crow_DiveAndLand,
    (EnemyStep)Crow_StepLieDownSequence,
    Crow_DropToFloorAfterHit,
};

/* Waiting. */
EnemyStep jtbl_006D8020[4] = {
    Crow_CircleStep,
    Crow_CircleStep,
    Crow_WaitReleaseTakeOff,
    Crow_HideStep,
};
