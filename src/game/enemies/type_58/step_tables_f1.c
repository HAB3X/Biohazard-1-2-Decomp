/* FILE 1 ONLY | game > enemies > type 58 > step_tables_f1.c */
/* Enemy type 58, File 1: its table of actions, and one table per action with a function for each of the four variants.

   Games: File 1 only.
   Versions: Japanese. */
#include "type_58_steps.h"

/* The actions, by the number in act[0]. */
EnemyStep D_006FE370[4] = {
    Enemy58_Init, /* 0: set up */
    Enemy58_RunIntactAction, /* 1: whole */
    Enemy58_RunDestroyAction, /* 2: being destroyed */
    Enemy58_RunDestroyedAction, /* 3: destroyed */
};

/* Setting up, by variant. */
EnemyStep D_006FE380[4] = {
    Enemy58_InitRespawning,
    Enemy58_InitHidden,
    Enemy58_InitShown,
    Enemy_HideAndZeroHealth,
};

/* While whole, by variant. */
EnemyStep D_006FE390[4] = {
    actor_6d75d0_variant_callback_original,
    Enemy58_ShowIntactModel,
    actor_6d75d0_variant_callback_original,
    actor_6d75d0_variant_callback_original,
};

/* Answering a hit, by variant. */
EnemyStep D_006FE3A0[4] = {
    Enemy58_TakeHit,
    Enemy58_TakeHit,
    Enemy58_TakeHit,
    actor_6d75d0_variant_callback_original,
};

/* Being destroyed, by variant. */
EnemyStep jtbl_006FE3B0[4] = {
    Enemy58_DestroyStep,
    Enemy58_BreakWithLight,
    Enemy58_BreakWithLightB,
    actor_6d75d0_variant_callback_original,
};

/* Once destroyed, by variant. */
EnemyStep jtbl_006FE3C0[4] = {
    Enemy58_RestoreStep,
    Enemy58_ShowBrokenModel,
    Enemy58_HideDestroyed,
    actor_6d75d0_variant_callback_original,
};
