/* FILE 2 ONLY | game > enemies > rusted rods > step_tables_f2.c */
/* The rusted steel rods (enemy type 56), File 2: the table of their actions.

   Games: File 2 only.
   Versions: Japanese. */
#include "rusted_rods_steps.h"

/* The rods' actions, by the number in act[0]. RustedRods_Update runs the current one each frame. */
EnemyStep D_006D5B70[6] = {
    (EnemyStep)RustedRods_SetUpFromParent, /* 0: set up */
    (EnemyStep)RustedRods_RunFirstStepTable, /* 1: sort 0 copies the Queen Leech */
    (EnemyStep)RustedRods_RunSecondStepTable, /* 2: fall and strike */
    (EnemyStep)RustedRods_StartDropAhead, /* 3: wait hidden, then take a place ahead of the Queen Leech */
    RustedRods_PlayHoldMotionStep, /* 4: hold one animation */
    (EnemyStep)RustedRods_Hide, /* 5: hidden */
};
