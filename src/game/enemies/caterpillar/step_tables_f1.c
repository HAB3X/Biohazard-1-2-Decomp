/* FILE 1 ONLY | game > enemies > caterpillar > step_tables_f1.c */
/* The giant caterpillar's tables of actions and steps, File 1. Caterpillar_Update runs the function of its action
   (act[0]) from the first table each frame; action 1 (moving about) runs the function of its step (act[1]) from the
   second.

   Games: File 1 only.
   Versions: Japanese. */
#include "caterpillar_steps.h"

/* Actions, by act[0]. */
EnemyStep D_006D7470[8] = {
    Caterpillar_Init,            /* 0: set up */
    Caterpillar_RunMoveAction,   /* 1: moving about */
    Caterpillar_SpitShot,        /* 2: spit a shot at a near target */
    Caterpillar_FlinchBack,      /* 3: flinch back from a hit */
    Caterpillar_DieAndShrink,    /* 4: die and shrink away */
    Caterpillar_RunCrawlAction,  /* 5: crawl at its target */
    Caterpillar_WaitAndDropIn,   /* 6: hang hidden, then drop in */
    Caterpillar_GlideToSentPose, /* 7: glide to the pose another player's machine sent */
};

/* The steps of action 1 (moving about), by act[1]. */
EnemyStep D_006D7490[4] = {
    Caterpillar_IdleStep,        /* 0: idle */
    Caterpillar_PlayMotionChain, /* 1: a chain of motions */
    Caterpillar_CrawlAlongRoute, /* 2: crawl along its route */
    Caterpillar_WaitCrawlAndRest, /* 3: wait, crawl, rest */
};
