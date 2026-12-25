/* BOTH GAMES | game > enemies > thanatos > thanatos_leap_into_room.c */
/* Thanatos: its entrance, leaping into the room.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "options.h"
#include "thanatos_leap_into_room_decls.h"
#include "enums/scenario.h"

/* Thanatos leaps into the room.

   What the player sees: after a wait Thanatos appears, crouches, leaps forward and up, lands with a burst on the floor
   and, after a moment, comes for the players.
   When the game runs it: once a frame while Thanatos is in this step.
   In: t, Thanatos. Out: nothing.

   The pieces, by the number in act[2]:
        0     wait (no wait when bit 31 of D_0048ADA0 is set); then show it with animation 0x11, mark it "released"
              in the room's record, set event flag 0x9F, aim it at the point (4800, 0, 8700), tell the others
        1     50 frames of game time more; then start the side count below
        2     set the leap's speeds, from D_00707B70 to D_00707B7C (the fixed numbers written first are overwritten
              at once, as in the original)
        3     rise, until the upward speed runs out
        4     fall to the floor; then the landing animation (0xF)
        5, 6  effect 0x81 at its feet; play the landing to its end
        7     20 frames more; then forget its targets and choose what to do
   Beside them, act[3] counts: 6 frames after the leap starts it sets event flag 0x42, and 30 frames later player flag
   0x50.
   Name: worked out from what it does.

   How the games differ: File 2 leaves player flag 0x50 alone in the three "showdown" scenarios.

   Games: Both games.
   Versions: Japanese. */
void Thanatos_LeapIntoRoom(Thing *t) {
    ThanatosLeapView *v = (ThanatosLeapView *)t;
    Mat44 m;
    Vec3 out;
    Vec3 dir;

    Enemy_SendScenarioMessageOnce(t, 0); /* (online) send the scenario's message for this, once */
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does */
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        if (D_0048ADA0[0] & 0x80000000) {
            t->timer0 = 1;
        }
        if (--t->timer0 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->castsShadow = 1;
            Thanatos_SetMotion(t, 0x11, 0, 0.0f, 0.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
            t->unkC2B = 0;
            gEnemySets[t->set].released = 1;
            EvFlag_PutAsOurs(0x9F, 1);
            t->timer0 = 0x32 / gFrameStep;
            ((GoalView *)t)->goal.x = 4800.0f;
            ((GoalView *)t)->goal.y = 0.0f;
            ((GoalView *)t)->goal.z = 0x21FC;
            t->tellOthers = 0x1E;
        }
        break;
    case 1:
        if (--t->timer0 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->act[3] = 1;
            t->timer1 = 6 / gFrameStep;
        }
        break;
    case 2:
        t->act[2] = 3;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 50.0f;
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
        flvecApplyMat33(&out, &dir, &m);
        *(Vec3 *)v->vel = out;
        v->vel[1] = 40.0f;
        v->accel[0] = 0.0f;
        v->accel[1] = -4.0f;
        v->accel[2] = 2.5f;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = D_00707B70[0];
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
        flvecApplyMat33(&out, &dir, &m);
        *(Vec3 *)v->vel = out;
        v->vel[1] = D_00707B74[0];
        v->accel[1] = D_00707B78[0];
        v->accel[2] = D_00707B7C[0];
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[0] += v->vel[0];
        v->vel[0] += v->accel[0];
        t->pos[2] += v->vel[2];
        v->vel[2] += v->accel[2];
        if (v->vel[1] < 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[2] += v->vel[2];
        if (t->pos[1] < t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            Thanatos_SetMotion(t, 0xF, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
        }
        break;
    case 5:
        t->act[2]++; /* on to the next piece */
        Effect_SpawnWithCounter(0x81, (Mat44 *)t->mtx, NULL, 0);
        /* No "break": piece 6 follows at once. */
    case 6:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = 0x14 / gFrameStep;
        }
        break;
    case 7:
        if (--t->timer0 <= 0) {
            Enemy_ForgetTargets(t);
            Thanatos_ChooseNext(t);
        }
        break;
    }
    /* The side count for the two flags. */
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[3]++;
            t->timer1 = 0x1E / gFrameStep;
            EvFlag_PutAsOurs(0x42, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->act[3]++;
#ifdef VERSION_F2
            /* File 2 leaves the flag alone in scenarios 0x15 to 0x17 */
            if (gOptions.scenario < SCENARIO_SHOWDOWN_1 || gOptions.scenario > SCENARIO_SHOWDOWN_3) {
                PlayerFlag_Put(0x50, 1, 0);
            }
#else
            PlayerFlag_Put(0x50, 1, 0);
#endif
        }
        break;
    }
}
