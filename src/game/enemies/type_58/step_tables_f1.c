/* FILE 1 ONLY | game > enemies > type 58 > step_tables_f1.c */
/* The selected variant determines how the actor is set up and responds to hits. */
#include "type_58_steps.h"

/* Actions. */
EnemyStep D_006FE370[4] = {
    Enemy58_Init,
    Enemy58_RunIntactAction,
    Enemy58_RunDestroyAction,
    Enemy58_RunDestroyedAction,
};

/* Initialization by variant. */
EnemyStep D_006FE380[4] = {
    Enemy58_InitRespawning,
    Enemy58_InitHidden,
    Enemy58_InitShown,
    Enemy_HideAndZeroHealth,
};

/* Intact behavior by variant. */
EnemyStep D_006FE390[4] = {
    actor_6d75d0_variant_callback_original,
    Enemy58_ShowIntactModel,
    actor_6d75d0_variant_callback_original,
    actor_6d75d0_variant_callback_original,
};

/* Hit response by variant. */
EnemyStep D_006FE3A0[4] = {
    Enemy58_TakeHit,
    Enemy58_TakeHit,
    Enemy58_TakeHit,
    actor_6d75d0_variant_callback_original,
};

/* Destruction. */
EnemyStep jtbl_006FE3B0[4] = {
    Enemy58_DestroyStep,
    Enemy58_BreakWithLight,
    Enemy58_BreakWithLightB,
    actor_6d75d0_variant_callback_original,
};

/* Recovery. */
EnemyStep jtbl_006FE3C0[4] = {
    Enemy58_RestoreStep,
    Enemy58_ShowBrokenModel,
    Enemy58_HideDestroyed,
    actor_6d75d0_variant_callback_original,
};
