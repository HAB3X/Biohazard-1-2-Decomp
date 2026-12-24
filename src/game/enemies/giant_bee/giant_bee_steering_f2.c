/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_steering_f2.c */
/* The giant bee (enemy type 6), File 2's own: steering toward a point and bobbing up and down. They are the same as
   File 1's in giant_bee_steering_f1.c.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "enemy_ai.h"
#include "game_enemies_giant_bee_decls.h"
#include "gamedecl.h"
#include "enums/floor_kind.h"

/* Declared here with one more argument than vu0.h gives it; the game plays the same. match: the original leaves a
   second pointer in a1 when it calls flvecRotY, so this file keeps its own declaration instead of including vu0.h. */
void flvecRotY(f32 angle, f32 *dst, f32 *src);

/* Returns v as it is. It does nothing in the game (match: it sets the order in which the caller loads its numbers).

   Games: File 2 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Flies the bee forward 20 units (gGiantBeeForwardStep) along its flight heading (turnStep) and turns that heading
   toward a point, by at most about 5.4 degrees (0x3D7) a frame. It does not turn when the point is near (within ten
   times its set's params[0], at least 50 units) or within about 5 degrees of straight ahead.

   When the game runs it: each frame of a chase or a hover. In: t, the bee; ang, the turn from its flight heading to
   the point; target, the point. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_SteerTowardPoint(Thing *t, s16 ang, Vec3 *target) {
    Vec3 off;
    f32 dx = target->x - t->pos[0];
    f32 dz = target->z - t->pos[2];
    f32 dist = Math_SafeSqrt(dx * dx + dz * dz);
    f32 lim = t->params[0] * 10;

    /* "Near" is at least 50 units. */
    if (lim < 50.0f) {
        lim = 50.0f;
    }
    if (!(dist < lim) && (ang >= 0x38F || ang < -0x38E)) {
        t->turnStep += S16_ClampAbs(ang, 0x3D7);
    }
    /* Forward along the heading (two pi / 65536 turns the game's angle into radians). */
    off = gGiantBeeForwardStep;
    flvecRotY(kTwoPi * (f32)(s32)(u16)t->turnStep / 65536.0f, &off.x, &gGiantBeeForwardStep.x);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
}

/* Bobs the bee up and down in the air. Mode 0 starts a bob from row idx of the bob tables (gGiantBeeBobFrames frames
   per swing, gGiantBeeBobSpeeds the change in speed a frame), starting half way. Any other mode moves it one frame on:
   its up-and-down speed grows by bobAccel, and bobAccel turns round when the timer runs out. Over a floor it never
   sinks below the floor height.

   When the game runs it: each frame of a chase, hover or swoop. In: t, the bee; mode; idx, the row (its kind).
   Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void GiantBee_Bob(Thing *t, s8 mode, s8 idx) {
    f32 vel;
    BeeTail *bee = (BeeTail *)t;

    if (mode == 0) {
        bee->bobSpeed = 0.0f;
        bee->bobAccel = gGiantBeeBobSpeeds[idx];
        bee->bobTimer = gGiantBeeBobFrames[idx] / 2;
        return;
    }
    /* One frame on: speed up or slow down, and move. match: Identity_F32 makes the load of bobAccel come first; a
       plain sum loads bobSpeed first. */
    vel = bee->bobSpeed + Identity_F32(bee->bobAccel);
    bee->bobSpeed = vel;
    t->pos[1] += vel;
    if (t->floorKind != FLOOR_KIND_NONE) {
        if (t->pos[1] < bee->lowerHeight) {
            t->pos[1] = bee->lowerHeight;
        }
    }
    /* Time up: turn the bob round. */
    if (--bee->bobTimer <= 0) {
        bee->bobTimer = gGiantBeeBobFrames[idx];
        bee->bobAccel = -bee->bobAccel;
    }
}
