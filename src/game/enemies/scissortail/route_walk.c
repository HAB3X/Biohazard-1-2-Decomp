/* BOTH GAMES | game > enemies > scissortail > route_walk.c */
/* Scissortail (type 36): walking along its route.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "scissortail.h"

#ifdef VERSION_F2
/* File 2's scissortail has its own routines for these three steps. */
s32 Enemy_LookForTarget(Thing *t);
void reroll_actor_step(Thing *t);
void Scissortail_SteerOffSurface();
#define Scissortail_StartIdle reroll_actor_step
#define func_0062A8A0 Scissortail_SteerOffSurface
#endif

/* Walks along the scissortail's route in motion 8, steering toward the next route node or switching to step 3 on a wall
   when routes are absent, until its timer expires or it spots a target.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_WalkRoute(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 8);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 2) {
                Enemy_UpdateRouteGoal(t, 0, t->routeGroup);
            } else {
                Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            Scissortail_StartIdle(t);
#ifdef VERSION_F2
        /* File 2's scissortail looks for a target with its own check. */
        } else if (Enemy_LookForTarget(t)) {
#else
        } else if (Enemy_PickTarget(t, 0xFA)) {
#endif
            Scissortail_ReactToTarget(t);
        } else {
            if (gNavNodeCount > 0) {
                Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
                t->rot[1] += S16_ClampAbs(Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1], 0xB6);
            } else if (t->wallFlags != 0) {
                Scissortail_SetAction(t, 1, 3);
                return;
            }
            func_0062A8A0(t);
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}
