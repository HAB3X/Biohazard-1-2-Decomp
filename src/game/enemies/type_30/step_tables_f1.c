/* FILE 1 ONLY | game > enemies > type 30 > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "type_30_steps.h"

/* Actions. */
EnemyStep D_006DACB0[6] = {
    (EnemyStep)Enemy30_Init,
    dispatch_actor_60bd20_primary_one_target,
    Enemy30_Attack,
    Enemy30_RunHurtAction,
    Enemy30_Die,
    Enemy30_ComeBack,
};

/* Movement. */
EnemyStep D_006DACD0[9] = {
    Type30_BallisticEntry,
    Enemy30_Idle,
    Enemy30_IdleTwoPart,
    tick_roam,
    Enemy30_StandAndWait,
    Enemy30_ApproachStep,
    tick_chase_turn,
    Enemy30_TurnToTargetStep,
    Enemy30_GlideToSentPose,
};

/* Death. */
EnemyStep D_006DAD20[8] = {
    (EnemyStep)tick_offset_start,
    Enemy30_GetUp,
    tick_actor_60bd20_primary_four_effect,
    tick_shrink_timer,
    Enemy30_FallDown,
    Enemy30_Recover,
    tick_actor_60bd20_primary_effect,
    tick_fade_timer,
};

/* Attacking. */
EnemyStep D_006DACF8[3] = {
    Type30_LeapAtTarget,
    Type30_LatchAndRelease,
    Type30_JumpAndAttach,
};

/* Action 3. */
EnemyStep D_006DAD08[3] = {
    Enemy30_PlayHurtMotion,
    Enemy30_Recoil,
    Type30_FallFromTarget,
};
