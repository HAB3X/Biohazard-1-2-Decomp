/* FILE 1 ONLY | game > enemies > tentacle tip > step_tables_f1.c */
/* The tentacle tip (enemy type 55), File 1: its table of actions, and the tables of steps inside three of them.

   Games: File 1 only.
   Versions: Japanese. */
#include "tentacle_tip_steps.h"

/* The actions, by the number in act[0]. */
EnemyStep D_006D80E0[6] = {
    TentacleTip_Init, /* 0: set up */
    TentacleTip_RunMoveAction, /* 1: move */
    TentacleTip_RunAttackAction, /* 2: attack */
    (EnemyStep)Enemy_PlayLoopingMotion, /* 3: hurt (one animation, over and over) */
    dispatch_variant_f_terminal_action_four, /* 4: dying */
    dispatch_variant_f_persistent_hidden, /* 5: hidden */
};

/* The steps of action 1 (move). */
EnemyStep D_006D8100[10] = {
    TentacleTip_IdleLoops, /* 0: idle, a set number of plays */
    TentacleTip_IdleTimed, /* 1: idle, for a set time */
    (EnemyStep)TentacleTip_TurnInPlace, /* 2: turn on the spot */
    TentacleTip_WaitStep, /* 3: wait */
    TentacleTip_WalkToTarget, /* 4: walk to the target */
    TentacleTip_WalkToTargetB, /* 5: walk to the target, the faster way */
    TentacleTip_TurnToTarget, /* 6: turn to face the target */
    TentacleTip_SeekItem, /* 7: look for an item */
    TentacleTip_HeadForItem, /* 8: head for an item */
    TentacleTip_GlideToSentPose, /* 9: glide to the pose another machine sent */
};

/* The steps of action 4 (dying). */
EnemyStep D_006D8130[5] = {
    TentacleTip_DieA,
    TentacleTip_DieB,
    TentacleTip_RecoilAndDie,
    TentacleTip_FadeOut,
    TentacleTip_FallDead,
};

/* The steps of action 5 (hidden): the ways it waits out of sight and comes into the room. */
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
