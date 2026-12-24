/* FILE 2 ONLY | game > enemies > tentacle tip > step_tables_f2.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "tentacle_tip_steps.h"

/* Actions. */
EnemyStep D_0071A2C0[6] = {
    TentacleTip_Init,
    Enemy_StepWithInterest4,
    TentacleTip_RunAttackAction,
    (EnemyStep)Enemy_PlayLoopingMotion,
    dispatch_variant_f_terminal_action_four,
    dispatch_variant_f_persistent_hidden,
};

/* Movement. */
EnemyStep D_0071A2E0[8] = {
    TentacleTip_IdleLoops,
    TentacleTip_IdleTimed,
    (EnemyStep)TentacleTip_TurnInPlace,
    TentacleTip_WaitStep,
    TentacleTip_WalkToTarget,
    TentacleTip_WalkToTargetB,
    TentacleTip_TurnToTarget,
    (EnemyStep)TentacleTip_GlideToSentPose,
};

/* Death. */
EnemyStep D_006D8130[4] = {
    (EnemyStep)TentacleTip_DieMotionA,
    (EnemyStep)TentacleTip_DieMotionB,
    TentacleTip_RecoilAndDie,
    TentacleTip_StepShrinkAway,
};

/* Hidden. */
EnemyStep D_006D8150[3] = {
    TentacleTip_StepComeBack,
    TentacleTip_DropAndEnterRoom,
    TentacleTip_Hide,
};
