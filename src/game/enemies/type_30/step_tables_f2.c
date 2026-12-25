/* FILE 2 ONLY | game > enemies > type 30 > step_tables_f2.c */
/* Enemy type 30, File 2: its table of actions and, for each action that has steps, its table of steps. The game runs
   the entry for act[0] (the action) and, inside it, the entry for act[1] (the step).

   Games: File 2 only.
   Versions: Japanese. */
#include "type_30_steps.h"

/* Its actions: 0 set up, 1 move about, 2 attack, 3 hurt, 4 down or dying, 5 hidden. */
ActorDStep gEnemy30ActionsF2[6] = {
    (ActorDStep)Enemy30_Init,
    (ActorDStep)Enemy30_RunMoveAction,
    (ActorDStep)Enemy30_Attack,
    (ActorDStep)Enemy30_RunHurtAction,
    (ActorDStep)Enemy30_Die,
    Enemy30_ComeBackF2,
};

/* Action 1, moving about: 0 jump in, 1 and 2 stand idle, 3 roam, 4 stand and wait, 5 go to the target, 6 chase,
   7 turn to the target, 8 slide to a pose another player sent. */
EnemyStep gEnemy30MoveSteps[9] = {
    Enemy30_JumpIn,
    Enemy30_Idle,
    Enemy30_IdleTwoPart,
    Enemy30_Roam,
    Enemy30_StandAndWait,
    Enemy30_ApproachStep,
    Enemy30_ChaseTurn,
    Enemy30_TurnToTargetStep,
    (EnemyStep)Enemy30_GlideToSentPoseF2,
};

/* Action 4, down or dying: 0 lie down, 1 get up, 2 fall one way, 3 shrink away, 4 fall down, 5 recover, 6 fall
   the other way, 7 shrink away keeping its health. */
EnemyStep gEnemy30DownSteps[8] = {
    (EnemyStep)Enemy30_LieDown,
    Enemy30_GetUp,
    Enemy30_FallWithEffectsStep,
    Enemy30_ShrinkAway,
    Enemy30_FallDown,
    Enemy30_Recover,
    Enemy30_FallOtherWayStep,
    Enemy30_ShrinkAwayKeepHealth,
};

/* Action 2, attacking: 0 leap at the target, 1 hold on, 2 jump and latch on. */
EnemyStep gEnemy30AttackSteps[3] = {
    Enemy30_LeapAtTarget,
    Enemy30_HoldOn,
    Enemy30_JumpAndLatch,
};

/* Action 3, hurt: 0 the hurt animation, 1 recoil, 2 fall off the target. */
EnemyStep gEnemy30HurtSteps[3] = {
    Enemy30_PlayHurtMotion,
    Enemy30_Recoil,
    Enemy30_FallOffTarget,
};
