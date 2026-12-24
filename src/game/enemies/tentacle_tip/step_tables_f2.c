/* FILE 2 ONLY | game > enemies > tentacle tip > step_tables_f2.c */
/* The tentacle tip (enemy type 55), File 2: its table of actions, and the tables of steps inside three of them.

   Games: File 2 only.
   Versions: Japanese. */
#include "tentacle_tip_steps.h"

/* The actions, by the number in act[0]. */
EnemyStep D_0071A2C0[6] = {
    TentacleTip_Init, /* 0: set up */
    Enemy_StepWithInterest4, /* 1: move */
    TentacleTip_RunAttackAction, /* 2: attack */
    (EnemyStep)Enemy_PlayLoopingMotion, /* 3: hurt (one animation, over and over) */
    dispatch_variant_f_terminal_action_four, /* 4: dying */
    dispatch_variant_f_persistent_hidden, /* 5: hidden */
};

/* The steps of action 1 (move). */
EnemyStep D_0071A2E0[8] = {
    TentacleTip_IdleLoops, /* 0: idle, a set number of plays */
    TentacleTip_IdleTimed, /* 1: idle, for a set time */
    (EnemyStep)TentacleTip_TurnInPlace, /* 2: turn on the spot */
    TentacleTip_WaitStep, /* 3: wait */
    TentacleTip_WalkToTarget, /* 4: walk to the target */
    TentacleTip_WalkToTargetB, /* 5: walk to the target, the faster way */
    TentacleTip_TurnToTarget, /* 6: turn to face the target */
    (EnemyStep)TentacleTip_GlideToSentPose, /* 7: glide to the pose another machine sent */
};

/* The steps of action 4 (dying). */
EnemyStep D_006D8130[4] = {
    (EnemyStep)TentacleTip_DieMotionA,
    (EnemyStep)TentacleTip_DieMotionB,
    TentacleTip_RecoilAndDie,
    func_005BBE30,
};

/* The steps of action 5 (hidden). */
EnemyStep D_006D8150[3] = {
    TentacleTip_RespawnF2,
    TentacleTip_DropAndEnterRoom,
    TentacleTip_Hide,
};
