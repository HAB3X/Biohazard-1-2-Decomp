/* BOTH GAMES | game > enemies > thanatos > thanatos_leap_into_room.c */
/* Thanatos: its entrance, leaping into the room.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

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
   Runs every frame while Thanatos is in action 0, step 1: entry 1 of the table D_0023B298 (Thanatos_SetUp) points at
   it. In: t, Thanatos. Out: nothing.

   The pieces, by the number in act[2]:
        0     wait (timer0); no wait when event flag 0x9F is already set (the code reads it as the top bit of word 4 of
              the event flags, D_0048ADA0), so after its first entrance it comes at once. Then show it with animation
              0x11, clear the hidden step it remembers (unkC2B), mark its enemy set "released", set event flag 0x9F,
              aim it at the point (4800, 0, 8700) in game units, and tell the others (event 0x1E)
        1     50 sixtieths of a second more (25 frames, under a second); then start the side count below
        2     set the leap's speeds, from D_00707B70 to D_00707B7C: 22 game units a frame forward, 32 up, gravity 2 a
              frame, and a forward pull of 0.25 (the fixed numbers written first are overwritten at once, as in the
              original)
        3     rise, until the upward speed runs out
        4     fall to the floor; then the landing animation (0xF)
        5, 6  the landing's effect (number 0x81) at its feet; play the landing to its end
        7     20 sixtieths more (a third of a second); then forget its targets and choose what to do
   Beside them, act[3] counts: 6 sixtieths after the leap starts (3 frames) it sets event flag 0x42, and 30 sixtieths
   (half a second) later player flag 0x50 (what that flag marks is not known yet).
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
