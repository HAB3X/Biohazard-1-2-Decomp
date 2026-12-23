/* FILE 2 ONLY | game > enemies > type 30 > step_tables_f2.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "type_30_steps.h"

/* Actions. */
ActorDStep D_0071CAF0[6] = {
    (ActorDStep)Enemy30_Init,
    (ActorDStep)dispatch_actor_60bd20_primary_one_target,
    (ActorDStep)Enemy30_Attack,
    (ActorDStep)Enemy30_RunHurtAction,
    (ActorDStep)Enemy30_Die,
    Enemy_StepHiddenReturn,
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
    (EnemyStep)Enemy30_GlideToSentPoseF2,
};

/* Death. */
EnemyStep D_006DAD20[8] = {
    (EnemyStep)tick_offset_start,
    Enemy30_GetUp,
    Enemy30_FallWithEffectsStep,
    tick_shrink_timer,
    Enemy30_FallDown,
    Enemy30_Recover,
    Enemy30_FallOtherWayStep,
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
