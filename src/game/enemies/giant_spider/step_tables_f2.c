/* FILE 2 ONLY | game > enemies > giant spider > step_tables_f2.c */
/* The giant spider's step tables, File 2. Each frame it runs one function: the first table picks its action by
   act[0], and that action's table picks the step by act[1]. giant_spider.c's file top says what each step does.

   Games: File 2 only.
   Versions: Japanese. */
#include "giant_spider_steps.h"

/* Actions. */
EnemyStep D_0073E030[5] = {
    GiantSpider_StartF2,
    GiantSpider_Move,
    GiantSpider_Attack,
    GiantSpider_Hurt,
    GiantSpider_Down,
};

/* Moving on a surface. */
EnemyStep D_0073E050[9] = {
    GiantSpider_IdleStep,
    GiantSpider_WalkAboutStep,
    GiantSpider_TurnInPlaceStep,
    GiantSpider_StandStep,
    GiantSpider_ChaseStep,
    GiantSpider_TurnToTargetStep,
    GiantSpider_DropToFloor,
    GiantSpider_TurnOntoSurface,
    GiantSpider_SlideBackStep,
};

/* Attacking. */
EnemyStep jtbl_006FD110[4] = {
    GiantSpider_SpitStep,
    GiantSpider_LeapAtTargetStep,
    GiantSpider_SpitSlowStep,
    GiantSpider_BiteStep,
};

/* Falling and getting up. */
EnemyStep jtbl_0073E0A0[6] = {
    GiantSpider_FallDownStep,
    GiantSpider_GetUpStep,
    GiantSpider_DieStep,
    GiantSpider_StaggerStep,
    GiantSpider_GetUpOtherSideStep,
    GiantSpider_DieOtherSideStep,
};

/* Hurt. */
EnemyStep jtbl_0073E090[3] = {
    GiantSpider_Flinch,
    GiantSpider_JumpOffSurfaceStep,
    GiantSpider_Drop,
};
