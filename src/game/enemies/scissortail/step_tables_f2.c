/* FILE 2 ONLY | game > enemies > scissortail > step_tables_f2.c */
/* The first table selects an action. The following tables select a step within that action.

   Games: File 2 only.
   Versions: Japanese. */
#include "scissortail_steps.h"

/* Actions. */
EnemyStep D_0071F660[6] = {
    Scissortail_InitF2,
    func_0062A270,
    Scissortail_RunAttackAction,
    (EnemyStep)Boss_UpdateTable2,
    (EnemyStep)Boss_UpdateTable3,
    (EnemyStep)Actor_UpdateInvulnerable,
};

/* Movement. */
EnemyStep D_0071F680[13] = {
    func_0062A330,
    func_0062A430,
    Scissortail_WalkRoute,
    (EnemyStep)func_0062A6D0,
    Scissortail_HoldThenReact,
    (EnemyStep)Scissortail_WaitFacingTarget,
    Enemy_FlyChaseA,
    Enemy_FlyChaseB,
    Scissortail_TurnToTarget,
    Scissortail_StepCallOut,
    Scissortail_StepComeOut,
    Scissortail_StepSurfaceTurn,
    (EnemyStep)Enemy_SlideToSavedPos,
};

/* Attacks. */
EnemyStep jtbl_006DE630[4] = {
    (EnemyStep)Scissortail_AttackTarget,
    Scissortail_StepLeap,
    Scissortail_LeapDownAttack,
    Scissortail_GrabTarget,
};

/* After a hit. */
ActorDStep jtbl_0071F6D0[6] = {
    play_category_motion_then_follow_up,
    (ActorDStep)Scissortail_RecoilThenRecover,
    Scissortail_RecoilThenFall,
    (ActorDStep)Scissortail_LaunchOffWall,
    (ActorDStep)Scissortail_KnockbackAndFall,
    (ActorDStep)Scissortail_StepBackAndFall,
};

/* These steps scale their forward offsets before rotating them by the heading. */
Vec3 D_0071F728 = { 0.0f, 0.0f, 60.0f };
Vec3 D_0071F738 = { 0.0f, 0.0f, -14.0f };
