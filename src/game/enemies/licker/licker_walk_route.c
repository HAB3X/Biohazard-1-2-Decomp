/* BOTH GAMES | game > enemies > licker > licker_walk_route.c */
/* Licker (type 0): action 1, step 1, the walk along its route (Licker_WalkRouteStep).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "game.h"
#include "options.h"
#include "vu0.h"
#include "gamma_hunter_f1.h"
#include "regis_licker.h"
#include "game_enemies_licker_decls.h"
#include "game_enemies_licker_file_types.h"

#ifdef VERSION_F2
#define Licker_SetMotion \
    Licker_SetMotionF2
s8 func_005FE090(Thing *t);   /* File 2's version of the steering below (still in machine code) */
#endif


extern WalkRouteSpeedRow gEnemySpeeds[];
void Licker_SetMotion(Thing *t, s32 motion,
                                                                                     f32 start);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void Licker_PickIdleStep(Thing *t);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Licker_LeaveRestingPoseStep(Thing *t);

/* Action 1 (moving about), step 1: one of the licker's idle steps. You see it crawl about the room (its walking
   motion, 6) along its route: points on the paths enemies walk, from its route group (unkB9D, the routes its set
   lets it use). It steers clear of edges and walls, until its time (timer1) runs out (then it picks another idle
   step) or someone holds at least 250 interest (then it reacts to them). File 2 steers with its own routine
   (func_005FE090, still in machine code), and not in the frame it reacts to a target.
   Pieces 10 and 11 first stand it up from its resting crouch.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_WalkRouteStep(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 6, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        /* A fresh walk starts its route again; one carried on from this step keeps it. */
        if (t->prevAct[0] != 1 || t->prevAct[1] != 1) {
            Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
        } else {
            Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
        }
        break;
    case 1:
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames < 0) {
            Licker_PickIdleStep(t);
        } else {
            if (Enemy_PickTarget(t, 250) != 0) { /* someone holds at least 250 interest */
                Licker_ReactToTarget(t);
            }
#ifdef VERSION_F2
            /* File 2 does not steer in the frame it reacts to a target */
            else if (func_005FE090(t) == 0) {
#else
            if (Licker_SteerOffSurface(t) == 0) {
#endif
                /* Not steered round an edge or wall (the steering answers 0): move the route on and turn toward its
                   next point, at most turnSpeed a frame. */
                Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
                t->rot[1] += S16_ClampAbs(Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
            }
        }
        /* Play the animation on at its walking speed (its gEnemySpeeds row); the animation moves it. */
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed);
        break;
    case 10:
    case 11:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}
