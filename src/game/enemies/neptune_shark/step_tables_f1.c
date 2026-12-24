/* FILE 1 ONLY | game > enemies > neptune shark > step_tables_f1.c */
/* The mutant shark Neptune (enemy type 26), File 1: its tables of actions and steps.

   Games: File 1 only.
   Versions: Japanese. */
#include "neptune_shark_steps.h"

/* The actions (act[0]) of the second kind of shark. */
EnemyStep D_006FC480[6] = {
    Neptune_Init, /* 0: set up */
    Neptune_Move, /* 1: move */
    Neptune_Attack, /* 2: attack */
    Neptune_Hurt, /* 3: hurt */
    Neptune_DieAndFloat, /* 4: die and float */
    Neptune_RunChaseAction, /* 5: chase */
};

/* The actions of kind 0: the same list. */
EnemyStep D_006FC4A0[6] = {
    Neptune_Init,
    Neptune_Move,
    Neptune_Attack,
    Neptune_Hurt,
    Neptune_DieAndFloat,
    Neptune_RunChaseAction,
};

/* The steps of action 1 (move). */
EnemyStep jtbl_006FC4C0[4] = {
    Neptune_WaitForPlayerStep,
    Neptune_SwimRoute,
    Neptune_SwimRoute,
    Neptune_SwimRoute,
};

/* The steps of action 2 (attack). */
EnemyStep jtbl_006FC4D0[3] = {
    Neptune_LeapStep,
    Neptune_LungeAndBite,
    Neptune_LungeAndBite,
};

/* The steps of action 3 (hurt). */
EnemyStep jtbl_006FC4E0[3] = {
    Neptune_Flinch,
    Neptune_Flinch,
    Neptune_Flinch,
};
