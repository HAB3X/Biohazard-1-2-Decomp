/* BOTH GAMES | game > enemies > crow > crow_idle_steps_and_helpers.c */
/* The crow (enemy type 5): steps 3 and 4 of its moving action, which play one motion and then pick the next step, with
   the helpers for the floor below it, a vector and a rotation matrix.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: play runs at 30 frames a second. A count written N / gFrameStep (the frame step, 2 in play) lasts N 60ths
   of a second, so 60 / gFrameStep is one second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "gamedecl.h"
#include "vu0.h"
#include "crow.h"
#include "enemy_update.h"
#include "motionm.h"
#include "severed_arms.h"

s8 Actor_AdvanceMotionTracks(void *o, f32 speed);   /* a DrawObjFull or a Thing */
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

/* Action 1, step 3: plays motion 3 once, then picks the next step. When its interest in someone reaches 250 (of 8191;
   Enemy_PickTarget's interest limit, not a distance) it waits a random time and goes for them if they are still
   there; a stirred crow takes off at once.
   Runs once a frame while a standing crow is in this step; you see it fidget, then take off after someone.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_MoveStep3(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Crow_SetMotion(o, 3, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(o);
        } else if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(o);
        } else if (Enemy_PickTarget(o, 250)) {
            o->act[2]++; /* on to the next piece */
            o->timer0 = Enemy_RollWaitFrames(o->waitRow);
        }
        break;
    case 2:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(o);
        } else {
            t = o->timer0 - 1;
            o->timer0 = t;
            if (t < 0) {
                if (Enemy_PickTarget(o, 250)) {
                    Crow_TakeOffOrChooseNextStep(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 4: the same as step 3, with motion 4 (it goes for someone once its interest in them reaches 250).
   Runs once a frame while a standing crow is in this step; you see it fidget, then take off after someone.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_MoveStep4(Thing *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Crow_SetMotion(o, 4, 0.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(o);
        } else if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Crow_ChooseNextMoveStep(o);
        } else if (Enemy_PickTarget(o, 250)) {
            o->act[2]++; /* on to the next piece */
            o->timer0 = Enemy_RollWaitFrames(o->waitRow);
        }
        break;
    case 2:
        if (o->timer3 != 0) {
            Crow_TakeOffOrChooseNextStep(o);
        } else {
            t = o->timer0 - 1;
            o->timer0 = t;
            if (t < 0) {
                if (Enemy_PickTarget(o, 250)) {
                    Crow_TakeOffOrChooseNextStep(o);
                } else {
                    o->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Returns the height of the floor under the crow when something blocks the line 3000 game units straight down from it,
   else -1.
   Runs during the crow's dives (Crow_DivePeckStep, Crow_DiveLatchStep), so the crow pulls out before it hits the
   ground.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
f32 Crow_FindFloorBelow(DrawObjFull *o) {
    /* Code note: kind is declared first, as in the original, so the rebuilt game matches byte for byte. */
    u8 kind;
    f32 v[3];

    v[0] = 0;
    v[1] = -3000.0f;
    v[2] = 0;
    Vec3_Add(v, v, o->pos);
    if (Coll_IsLineBlocked(o->pos, v, 0xFF, 0x81) == 1) {
        return Coll_GetFloorHeight(o->pos, &kind, 0xFF);
    }
    return -1.0f;
}

/* Sets the three parts of a direction or place (across, up, along: x, y and z) at once.
   Used by the crow's dives and falls to set a speed or a pull in one call.
   Name: from Monster Hunter 1's decomp (mh1j: SetVector, at 0x1207D0; the "// src" tag below).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x001207D0
void SetVector(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Builds the table of numbers (a rotation matrix) that turns things by three angles, given in 65536ths of a full turn
   (0x10000 is one turn).
   Used to turn an enemy's move by the way it faces (File 2's crow, the giant bee and others) before it is drawn.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Actor_BuildRotationFromTurns(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);
    f32 z = flConvertStoR((u16)rz);

    flmatRotZXY33(m, x, y, z);
}
