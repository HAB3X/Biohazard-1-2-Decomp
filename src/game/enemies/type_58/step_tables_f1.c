/* FILE 1 ONLY | game > enemies > type 58 > step_tables_f1.c */
/* Enemy type 58, File 1: its table of actions, and one table per action with a function for each of the four variants.

   Games: File 1 only.
   Versions: Japanese. */
#include "type_58_steps.h"

/* The actions, by the number in act[0]. */
EnemyStep gEnemy58Actions[4] = {
    Enemy58_Init, /* 0: set up */
    Enemy58_RunIntactAction, /* 1: whole */
    Enemy58_RunDestroyAction, /* 2: being destroyed */
    Enemy58_RunDestroyedAction, /* 3: destroyed */
};

/* Setting up, by variant. */
EnemyStep gEnemy58VariantInits[4] = {
    Enemy58_InitRespawning,
    Enemy58_InitHidden,
    Enemy58_InitShown,
    Enemy_HideAndZeroHealth,
};

/* While whole, by variant. */
EnemyStep gEnemy58IntactSteps[4] = {
    Enemy58_DoNothing,
    Enemy58_ShowIntactModel,
    Enemy58_DoNothing,
    Enemy58_DoNothing,
};

/* Answering a hit, by variant. */
EnemyStep gEnemy58HitAnswers[4] = {
    Enemy58_TakeHit,
    Enemy58_TakeHit,
    Enemy58_TakeHit,
    Enemy58_DoNothing,
};

/* Being destroyed, by variant. */
EnemyStep gEnemy58DestroySteps[4] = {
    Enemy58_DestroyStep,
    Enemy58_BreakWithLight,
    Enemy58_BreakWithLightAndVanish,
    Enemy58_DoNothing,
};

/* Once destroyed, by variant. */
EnemyStep gEnemy58DestroyedSteps[4] = {
    Enemy58_RestoreStep,
    Enemy58_ShowBrokenModel,
    Enemy58_HideDestroyed,
    Enemy58_DoNothing,
};
