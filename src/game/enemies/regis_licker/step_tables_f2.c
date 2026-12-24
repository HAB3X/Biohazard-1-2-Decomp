/* FILE 2 ONLY | game > enemies > regis licker > step_tables_f2.c */
/* The Regis Licker (enemy type 20), File 2: its table of actions, and the tables of steps inside three of them.

   Games: File 2 only.
   Versions: Japanese. */
#include "regis_licker_steps.h"

/* The actions, by the number in act[0]. */
EnemyStep D_006D6490[5] = {
    RegisLicker_InitF2, /* 0: set up */
    RegisLicker_RunIdleAction, /* 1: idle */
    RegisLicker_RunAttackAction, /* 2: attack */
    RegisLicker_RunHurtAction, /* 3: hurt */
    RegisLicker_RunDownAction, /* 4: down (dying or dead) */
};

/* The steps of action 2 (attack). */
EnemyStep jtbl_006D64C0[4] = {
    RegisLicker_PitchedAttackStep, /* 0: the slash aimed up or down at the target */
    RegisLicker_TongueSnareF2, /* 1: shoot the tongue */
    RegisLicker_PullHeldVictimF2, /* 2: hold and pull a caught victim */
    RegisLicker_TripleSlash, /* 3: three slashes */
};

/* The steps of action 1 (idle). */
EnemyStep jtbl_006D64A8[3] = {
    RegisLicker_IdleStep, /* 0: idle */
    RegisLicker_TurnToFaceTargetStep, /* 1: turn to face the target */
    RegisLicker_WaitInvulnerableStep, /* 2: wait, safe from hits */
};

/* The steps of action 3 (hurt). */
EnemyStep jtbl_006D64D0[3] = {
    RegisLicker_Flinch,
    (EnemyStep)RegisLicker_FlinchSecondStep,
    (EnemyStep)RegisLicker_FlinchThirdStep,
};
