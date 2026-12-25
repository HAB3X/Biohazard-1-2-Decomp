/* BOTH GAMES | game > enemies > gamma hunter > route_walk.c */
/* Gamma hunter (type 23): walking or swimming along its route.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "gamma_hunter_actions.h"

/* Walks or swims along the gamma hunter's route in motion 4 or 5 until its timer expires, a target comes in range, its
   water flag changes, or it touches a wall when the room has no routes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void GammaHunter_WalkRoute(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 5, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, 4, 0.0f);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 1) {
                Enemy_UpdateRouteGoal(t, 0, t->routeGroup);
            } else {
                Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            GammaHunter_StartMoving(t);
        } else if (Enemy_PickTarget(t, 0xFA)) {
            GammaHunter_ChooseAction(t);
        } else if ((t->motion == 4 && t->inWater != 0) || (t->motion == 5 && t->inWater == 0)) {
            t->act[2] = 0;
        } else if (gNavNodeCount > 0) {
            Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
            /* File 2 turns at the hunter's own turn speed, File 1 at 0xB6 a frame. */
            t->rot[1] += S16_ClampAbs(Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1], VER(0xB6, t->turnSpeed));
            GammaHunter_CheckWaterEdge(t);
        } else if (t->wallFlags != 0) {
            GammaHunter_StartAction(t, 1, 2);
            return;
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}
