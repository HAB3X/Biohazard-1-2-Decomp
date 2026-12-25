/* FILE 2 ONLY | game > enemies > caterpillar > step_tables_f2.c */
/* The giant caterpillar's tables of actions and steps, File 2. Its update runs the function of its action (act[0])
   from the first table each frame; actions 1, 2 and 3 run the function of their step (act[1]) from the others.
   Names of the form func_ are still in asm.

   Games: File 2 only.
   Versions: Japanese. */
#include "caterpillar_steps.h"

/* Actions, by act[0]. */
EnemyStep D_0073C5D0[9] = {
    Caterpillar_Enter,                      /* 0: set up */
    Caterpillar_RunMoveActionF2,            /* 1: moving about */
    Caterpillar_Attack,                     /* 2: attack */
    Caterpillar_RunHurtAction,              /* 3: hurt */
    (EnemyStep)Caterpillar_Die,             /* 4: die */
    Caterpillar_StepWatchForPrey,                          /* 5: wait */
    Caterpillar_RunAction6,                 /* 6: hang hidden, then appear */
    (EnemyStep)Caterpillar_GlideToSentPose, /* 7: glide to the pose another player's machine sent */
    (EnemyStep)Caterpillar_Hide,            /* 8: hidden, out of play */
};

/* The steps of action 1 (moving about), by act[1]. */
EnemyStep jtbl_0073C600[9] = {
    Caterpillar_CrawlAlongRoute,                          /* 0: not known yet */
    Caterpillar_CrawlAfterTarget,                          /* 1: not known yet */
    Caterpillar_ChaseTarget,                /* 2: crawl after the target */
    (EnemyStep)Caterpillar_ClimbAway,       /* 3: climb away */
    (EnemyStep)Caterpillar_ClimbAway,       /* 4: climb away (facing its saved heading) */
    Caterpillar_DiveAndComeUp,                          /* 5: go to the route point its callers set as its goal */
    Caterpillar_RunToSpot,                          /* 6: not known yet */
    (EnemyStep)Caterpillar_WaitThenRaise,   /* 7: wait, then rear up */
    Caterpillar_CrawlFarAlongRoute,         /* 8: the long crawl along its route */
};

/* The steps of action 2 (attack), by act[1]. */
EnemyStep jtbl_0073C630[9] = {
    (EnemyStep)Caterpillar_AttackSingle,    /* 0: a single blow (motion 0xD) */
    (EnemyStep)Caterpillar_AttackSingle,    /* 1: a single blow (motion 0x12) */
    Caterpillar_RiseAndLunge,                          /* 2: not known yet */
    Caterpillar_StepRise,                          /* 3: not known yet */
    (EnemyStep)Caterpillar_LungeAttack,     /* 4: a lunge */
    (EnemyStep)Caterpillar_AttackDouble,    /* 5: a double blow, 0xD first */
    (EnemyStep)Caterpillar_AttackDouble,    /* 6: a double blow, 0x12 first */
    Caterpillar_TurnRound,                          /* 7: the close attack (Caterpillar_TryCloseAttack) */
    Caterpillar_TurnRound,                          /* 8: the close attack (Caterpillar_TryCloseAttack) */
};

/* The steps of action 3 (hurt), by act[1]. */
EnemyStep jtbl_0073C660[5] = {
    (EnemyStep)Caterpillar_NoHurtStep,      /* 0: nothing */
    (EnemyStep)Caterpillar_ReactToHit,      /* 1: react to a hit */
    (EnemyStep)Caterpillar_ReactToHit,      /* 2: react to a hit */
    (EnemyStep)Caterpillar_KnockedDown,     /* 3: knocked down */
    Caterpillar_StepStunned,                          /* 4: not known yet */
};
