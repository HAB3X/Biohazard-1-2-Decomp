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

/* Action 1 (moving about), step 2: one of the scissortail's idle steps. You see it crawl about the room (its walking
   motion, 8) along its route: a chain of route nodes (points on the paths enemies walk) from its route group. It
   turns toward the next node, at most 0xB6 a frame (0x10000 is a full turn: about 1 degree). With no route nodes in
   the room, touching a wall makes it turn on the spot (step 3). It stops when its time (timer1) runs out (another
   idle) or someone holds at least 250 interest (it reacts to them). Each frame of the walk it also runs
   func_0062A8A0 (still in machine code; what it does is not known yet). Pieces 10 and 11 first play its getting-ready
   motion (6).
   How the games differ: File 2 uses its own routines here: its own target check (Enemy_LookForTarget), its own idle
   pick (reroll_actor_step) and its own copy of func_0062A8A0 (Scissortail_SteerOffSurface).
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
        /* Play the animation on at its walking speed (its gEnemySpeeds row); the animation moves it. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}
