/* FILE 2 ONLY | game > enemies > giant bee > step_tables_f2.c */
/* The giant bee's tables of steps, File 2: the first picks the function for its action (act[0]); the others pick
   the function for the step (act[1]) within an action. Each function runs once a frame.

   Games: File 2 only.
   Versions: Japanese. */
#include "giant_bee_steps.h"

/* Its actions: 0 set up, 1 moving, 2 attacking, 3 hurt, 4 down, 5 hidden, 6 to 9 a looping motion (not used by the
   bee's own steps), 10 respawned. */
EnemyStep gGiantBeeActionsF2[11] = {
    GiantBee_Init,
    GiantBee_Move,
    GiantBee_Attack,
    GiantBee_Hurt,
    GiantBee_Down,
    GiantBee_Hidden,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    GiantBee_Respawned,
};

/* Action 1, moving: 0 idle, 1 walk about, 2 take off, 3 push off a wall, 4 chase, 5 sink, 6 land on a wall,
   7 move onto another surface, 8 turn on the spot, 9 hang still, 10 stand, 11 wander in the air, 12 let itself
   down, 13 fly to its point's height, 14 hover near its point, 15 swoop past, 16 glide to a stop. */
EnemyStep gGiantBeeMoveStepsF2[17] = {
    GiantBee_IdleStep,
    GiantBee_WalkAboutStep,
    GiantBee_TakeOffStep,
    GiantBee_TakeOffFromWallStep,
    GiantBee_ChaseTarget,
    GiantBee_Descend,
    GiantBee_EmergeOntoWallStep,
    GiantBee_ChangeSurfaceStep,
    GiantBee_TurnInPlaceStep,
    GiantBee_WaitUnhittableStep,
    GiantBee_StandStep,
    GiantBee_WanderInAir,
    GiantBee_DescendAndWatchStep,
    GiantBee_FlyToPointHeightStep,
    GiantBee_HoverNearPointStep,
    GiantBee_SwoopAndBob,
    GiantBee_GlideStopAndGo,
};

/* Action 3, hurt: 0 to 2 fall and land, 3 flinch in the air, 4 and 5 drop, 6 stagger, 7 fall from a wall, 8 fall
   from the ceiling, 9 die on the floor, 10 die in the air. */
EnemyStep jtbl_006FC180[11] = {
    GiantBee_FallAndLandStep,
    GiantBee_FallAndLandStepCopy,
    GiantBee_FallAndLandStepCopy,
    GiantBee_FlinchInAirStep,
    GiantBee_SinkToFloor,
    GiantBee_SinkToFloor,
    GiantBee_StaggerStep,
    GiantBee_FallFromWallStep,
    GiantBee_FallFromCeilingStep,
    GiantBee_DieOnFloorStep,
    GiantBee_DieInAir,
};

/* Action 5, hidden: 0 and 1 stay hidden, 2 wait to appear in the air, 3 appear on a wall at once, 4 appear on a
   wall after a delay. */
EnemyStep gGiantBeeHiddenStepsF2[5] = {
    GiantBee_StayHidden,
    GiantBee_StayHidden,
    GiantBee_WaitToAppearStep,
    GiantBee_AppearOnWallNowStep,
    GiantBee_AppearOnWallStep,
};

/* Action 4, down: 0 fade away, 1 get up, 2 fade away and respawn. */
EnemyStep jtbl_006FC1B0[3] = {
    GiantBee_FadeAwayStep,
    GiantBee_GetUpStep,
    GiantBee_Respawn,
};
