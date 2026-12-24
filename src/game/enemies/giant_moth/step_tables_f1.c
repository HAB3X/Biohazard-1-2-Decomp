/* FILE 1 ONLY | game > enemies > giant moth > step_tables_f1.c */
/* The giant moth's lists of functions. The game finds the function to run by number: the first list by the moth's
   action (act[0]), the others by the step of that action (act[1]). The functions are in moth_f1.c.

   Games: File 1 only.
   Versions: Japanese. */
#include "giant_moth_steps.h"

/* By action: 0 set up, 1 moving about, 2 attacking, 3 hurt, 4 gone. */
EnemyStep D_006D8B60[5] = {
    Moth_Init,
    Moth_Move,
    Moth_Attack,
    Moth_Hurt,
    Moth_Gone,
};

/* The steps of moving about (action 1): 0 resting on the wall, 1 leaving it, 2 flying, 3 the swoop across the pit, 4
   gliding to a place sent by another machine. */
EnemyStep D_006D8B80[5] = {
    Moth_Idle,
    Moth_LeaveWall,
    Moth_FlyAndPerch,
    Moth_SwoopAcrossPit,
    Moth_GlideToSentPose,
};

/* The steps of being hurt (action 3): 0 to 2 hit on the wall (light, harder, hardest), 3 to 5 hit in the air, 6 dying
   in the air, 7 dying on the wall. */
EnemyStep jtbl_006D8C20[8] = {
    Moth_HurtOnWall,
    Moth_KnockedOffWall,
    Moth_KnockedOffWallFast,
    Moth_HurtInAir,
    Moth_HurtInAir2,
    Moth_HurtInAir3,
    Moth_DieInAir,
    Moth_DieOnWall,
};
