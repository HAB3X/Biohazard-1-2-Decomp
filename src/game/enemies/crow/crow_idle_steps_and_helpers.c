/* BOTH GAMES | game > enemies > crow > crow_idle_steps_and_helpers.c */
/* The crow (enemy type 5): steps 3 and 4 of its moving action, which play one motion and then pick the next step, with
   the helpers for the floor below it, a vector and a rotation matrix.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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

/* Action 1, step 3: plays motion 3 once, then picks the next step, or waits and goes for a target that has come within
   250 game units.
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

/* Action 1, step 4: the same as step 3, with motion 4.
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
   else
   -1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
f32 Crow_FindFloorBelow(DrawObjFull *o) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: declared before v, which
       puts it at the top of the frame. */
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

/* Sets the x, y and z of a vector.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x001207D0
void SetVector(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Builds the rotation matrix for three angles, in units of 0x10000 to a full turn.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Actor_BuildRotationFromTurns(s32 rx, s32 ry, s32 rz, f32 *m) {
    f32 x = flConvertStoR((u16)rx);
    f32 y = flConvertStoR((u16)ry);
    f32 z = flConvertStoR((u16)rz);

    flmatRotZXY33(m, x, y, z);
}
