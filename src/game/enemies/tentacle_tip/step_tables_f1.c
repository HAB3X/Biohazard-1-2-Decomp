/* FILE 1 ONLY | game > enemies > tentacle tip > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "tentacle_tip_steps.h"

/* Actions. */
EnemyStep D_006D80E0[6] = {
    TentacleTip_Init,
    TentacleTip_RunMoveAction,
    TentacleTip_RunAttackAction,
    (EnemyStep)Enemy_PlayLoopingMotion,
    dispatch_variant_f_terminal_action_four,
    dispatch_variant_f_persistent_hidden,
};

/* Movement. */
EnemyStep D_006D8100[10] = {
    TentacleTip_IdleLoops,
    TentacleTip_IdleTimed,
    (EnemyStep)TentacleTip_TurnInPlace,
    TentacleTip_WaitStep,
    TentacleTip_WalkToTarget,
    TentacleTip_WalkToTargetB,
    TentacleTip_TurnToTarget,
    TentacleTip_SeekItem,
    TentacleTip_HeadForItem,
    TentacleTip_GlideToSentPose,
};

/* Death. */
EnemyStep D_006D8130[5] = {
    TentacleTip_DieA,
    TentacleTip_DieB,
    TentacleTip_RecoilAndDie,
    TentacleTip_FadeOut,
    TentacleTip_FallDead,
};

/* Hidden. */
EnemyStep D_006D8150[11] = {
    TentacleTip_HideUntilOurs,
    TentacleTip_ClimbOutAndDrop,
    TentacleTip_HideThenDrop,
    TentacleTip_DropFromCeiling,
    TentacleTip_WaitForItem,
    TentacleTip_LeapToItem,
    TentacleTip_WaitHiddenForTarget,
    TentacleTip_DropAndEnterRoom,
    TentacleTip_Respawn,
    TentacleTip_DropAndEnterRoom,
    TentacleTip_Hide,
};
