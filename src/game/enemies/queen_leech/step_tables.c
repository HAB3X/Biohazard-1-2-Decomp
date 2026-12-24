/* BOTH GAMES | game > enemies > queen leech > step_tables.c */
/* The Queen Leech (enemy type 19): its table of actions, and the tables of steps inside three of them.

   Games: Both games.
   Versions: Japanese. */
#include "queen_leech_steps.h"

/* The actions, by the number in act[0]. */
EnemyStep D_006FB870[6] = {
    QueenLeech_Init, /* 0: set up */
    QueenLeech_RunMovingAction, /* 1: waiting and watching */
    QueenLeech_RunAttackAction, /* 2: attacking */
    QueenLeech_RunHurtAction, /* 3: hurt */
    QueenLeech_PlayDeath, /* 4: dying */
    QueenLeech_GlideToSavedSpotStep, /* 5: gliding back to its saved place */
};

/* The steps of action 1 (waiting and watching). */
EnemyStep jtbl_006FB890[7] = {
    QueenLeech_WaitIdleStep,
    QueenLeech_WaitIdleStep,
    QueenLeech_AlertStep,
    QueenLeech_WatchTargetStep,
    QueenLeech_WatchPlayersStep,
    QueenLeech_EnterAttackStep,
    (EnemyStep)QueenLeech_WatchPlayersInvulnerable,
};

/* The steps of action 2 (attacking). */
EnemyStep jtbl_006FB8B0[4] = {
    QueenLeech_AttackWithWindupStep, /* 0: strike with a wind-up */
    QueenLeech_AttackStep, /* 1: strike */
    QueenLeech_SpitStep, /* 2: spit */
    QueenLeech_AttackStep, /* 3: strike and call the rusted rods */
};

/* The steps of action 3 (hurt). */
EnemyStep jtbl_006FB8C0[7] = {
    QueenLeech_Flinch,
    QueenLeech_Flinch,
    QueenLeech_StaggerStep,
    QueenLeech_Flinch,
    QueenLeech_Flinch,
    QueenLeech_Flinch,
    QueenLeech_Flinch,
};
