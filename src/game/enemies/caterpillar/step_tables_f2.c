/* FILE 2 ONLY | game > enemies > caterpillar > step_tables_f2.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "caterpillar_steps.h"

/* Actions. */
EnemyStep D_0073C5D0[9] = {
    Caterpillar_Enter,
    Caterpillar_RunMoveActionF2,
    Caterpillar_Attack,
    Caterpillar_RunHurtAction,
    (EnemyStep)Caterpillar_Die,
    Caterpillar_StepWatchForPrey,
    Caterpillar_RunAction6,
    (EnemyStep)Caterpillar_GlideToSentPose,
    (EnemyStep)Caterpillar_Hide,
};

/* Movement. */
EnemyStep jtbl_0073C600[9] = {
    Caterpillar_CrawlAlongRoute,
    Caterpillar_CrawlAfterTarget,
    Caterpillar_ChaseTarget,
    (EnemyStep)Caterpillar_ClimbAway,
    (EnemyStep)Caterpillar_ClimbAway,
    Caterpillar_DiveAndComeUp,
    Caterpillar_RunToSpot,
    (EnemyStep)Caterpillar_WaitThenRaise,
    Caterpillar_CrawlFarAlongRoute,
};

/* Attacks. */
EnemyStep jtbl_0073C630[9] = {
    (EnemyStep)Caterpillar_AttackSingle,
    (EnemyStep)Caterpillar_AttackSingle,
    Caterpillar_RiseAndLunge,
    Caterpillar_StepRise,
    (EnemyStep)Caterpillar_LungeAttack,
    (EnemyStep)Caterpillar_AttackDouble,
    (EnemyStep)Caterpillar_AttackDouble,
    Caterpillar_TurnRound,
    Caterpillar_TurnRound,
};

/* After a hit. */
EnemyStep jtbl_0073C660[5] = {
    (EnemyStep)Caterpillar_NoHurtStep,
    (EnemyStep)Caterpillar_ReactToHit,
    (EnemyStep)Caterpillar_ReactToHit,
    (EnemyStep)Caterpillar_KnockedDown,
    Caterpillar_StepStunned,
};
