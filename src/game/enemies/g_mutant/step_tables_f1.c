/* FILE 1 ONLY | game > enemies > g mutant > step_tables_f1.c */
/* The G mutant (enemy type 29), File 1: its table of actions, and the table of steps inside each action. An enemy's
   action is act[0] and its step act[1]; the game runs the function in that row once a frame.

   Games: File 1 only.
   Versions: Japanese. */
#include "g_mutant_steps.h"

/* The actions, by the number in act[0]: 0 set up, 1 moving, 2 attacking, 3 hurt, 4 dead, 5 following its target, 6
   gliding to a place another machine sent. */
EnemyStep D_006E04E0[7] = {
    GMutant_Init,
    GMutant_Move,
    GMutant_Attack,
    GMutant_Hurt,
    GMutant_Dead,
    GMutant_FollowTarget,
    GMutant_GlideToSentPose,
};

/* The steps of action 1 (moving): 0 stand, 1 and 2 move along the route, 3 and 4 walk, 5 strike while walking, 6 play
   animation 7. */
EnemyStep D_006E0500[7] = {
    GMutant_StandStep,
    GMutant_WalkAlongRoute,
    GMutant_WalkAlongRoute,
    GMutant_WalkStep,
    GMutant_WalkStepFlagSpeed,
    GMutant_MoveStep5,
    GMutant_PlayMotion7Step,
};

/* The steps of action 3 (hurt): 0 flinch, 1 a harder hit, 2 and 6 the heavy hit, 3 the stagger sequence, 4 held back by
   hits, 5 play animation 6. */
EnemyStep jtbl_006E0530[7] = {
    GMutant_Flinch,
    GMutant_HurtHard,
    GMutant_HeavyHitSequence,
    GMutant_StaggerSequence,
    GMutant_Stagger,
    GMutant_PlayMotion6Step,
    GMutant_HeavyHitSequence,
};

/* The steps of action 4 (dead): step 1 is the one death animation (0x13); every other step is the death by the side it
   was hit on. */
EnemyStep D_006E0550[7] = {
    GMutant_DeathSequence,
    GMutant_Die,
    GMutant_DeathSequence,
    GMutant_DeathSequence,
    GMutant_DeathSequence,
    GMutant_DeathSequence,
    GMutant_DeathSequence,
};

/* The steps of action 2 (attacking): 0 play animation 7, 1 the strike, 2 play animation 6. */
EnemyStep jtbl_006E0520[3] = {
    GMutant_PlayMotion7Step,
    GMutant_AttackStrike,
    GMutant_PlayMotion6Step,
};

/* The steps of action 5 (following its target): 0 and 1 follow along the route, 2 strike while following. */
EnemyStep D_006E0570[3] = {
    GMutant_ChaseAlongRoute,
    GMutant_ChaseAlongRoute,
    GMutant_FollowStep2,
};
