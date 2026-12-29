/* FILE 1 ONLY | game > enemies > scissortail > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "scissortail_steps.h"

/* Actions. */
EnemyStep D_006DE5C0[6] = {
    Scissortail_Init,
    Scissortail_RunMoveAction,
    Scissortail_RunAttackAction,
    Scissortail_RunHurtAction,
    Scissortail_RunDownAction,
    Scissortail_RunReturnAction,
};

/* Movement. */
EnemyStep D_006DE5E0[20] = {
    Scissortail_PlayMotionLoops,
    Scissortail_PlayMotion7ThenIdle,
    Scissortail_WalkRoute,
    Scissortail_TurnInPlace,
    Scissortail_HoldThenReact,
    (EnemyStep)Scissortail_WaitFacingTarget,
    chase_target_using_motion8_route_goal,
    chase_target_using_motion9_route_goal,
    Scissortail_TurnToTarget,
    Scissortail_TurnAway,
    retreat_with_motion8_opposite_target,
    retreat_with_motion9_opposite_target,
    Scissortail_PlayMotionLoops,
    Scissortail_GoIntoHiding,
    Scissortail_ComeOutOfHiding,
    Scissortail_StepSurfaceTurn,
    Scissortail_SnapToSurfaceAndPlayMotion8,
    Scissortail_GoToProbePoint,
    Scissortail_GoToProbePoint,
    Scissortail_GlideToSentPose,
};

/* Attacks. */
EnemyStep jtbl_006DE630[4] = {
    Scissortail_AttackTarget,
    Scissortail_StepLeap,
    Scissortail_LeapDownAttack,
    Scissortail_GrabTarget,
};

/* After a hit. */
EnemyStep jtbl_006DE640[6] = {
    Scissortail_Flinch,
    (EnemyStep)Scissortail_RecoilThenRecover,
    (EnemyStep)Scissortail_RecoilThenFall,
    Scissortail_LaunchOffWall,
    Scissortail_KnockbackAndFall,
    Scissortail_StepBackAndFall,
};

/* Down: landing, getting up, dying and lying dead. */
EnemyStep jtbl_006DE660[5] = {
    Scissortail_LandAfterFall,
    Scissortail_GetUp,
    Scissortail_FallDead,
    Scissortail_LieUntilRespawn,
    Scissortail_FadeOut,
};

/* Waiting in ambush and coming into the room. */
EnemyStep jtbl_006DE680[9] = {
    Scissortail_WaitToPounce,
    Scissortail_AppearWhenTargeted,
    Scissortail_GetUpWhenTargeted,
    Scissortail_RiseWhenTargeted,
    Scissortail_DropInOnTarget,
    Scissortail_CrawlInWhenTargeted,
    Scissortail_Respawn,
    Scissortail_LeapInAndLand,
    (EnemyStep)Scissortail_WakeUp,
};
