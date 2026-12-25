/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_steering_f1.c */
/* The giant bee (enemy type 6), File 1's own: settling its move for the frame, looking for a wall ahead, steering
   toward a point and bobbing up and down. File 2's copies are in giant_bee_steering_f2.c and giant_bee_move_f2.c.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "game_enemies_crow_decls.h"
#include "game_enemies_giant_bee_decls.h"
#include "gamem.h"
#include "bee_tail.h"
#include "enums/floor_kind.h"

void flmatInit(void *lpmat);
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2);
void flQuatCnv(const f32 *quat, void *lpmat);
void flvecApplyMat33(void *vertex_out, const void *vertex_in, const void *lpmat);
/* Declared here with one more argument than vu0.h gives it; the game plays the same. match: the original leaves a
   second pointer in a1 when it calls flvecRotY, so this file keeps its own declarations of the maths functions
   instead of including vu0.h. */
void flvecRotY(f32 angle, f32 *dst, f32 *src);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s16 S16_ClampAbs(s16 v, s16 limit);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* Returns v as it is; it does nothing in the game.
   When the game runs it: from GiantBee_CommitMovement. Code note: it keeps the original's order of steps so it rebuilds
   exactly.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Settles the bee's move for this frame. It builds its turn matrix (a grid of numbers that holds its rotation and
   place) from its heading and, off the floor, the surface it clings to. Then it moves the bee by this frame's pushes
   (one along its own directions, one in the room's), clears them, and puts its new place in the matrix.

   When the game runs it: after the bee moves or changes surface. In: t, the bee. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void GiantBee_CommitMovement(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    BeeTail *bee = (BeeTail *)t;

    flmatInit(m);
    /* In the air its turn is built from its angles by Actor_BuildRotationFromTurns; elsewhere by Mtx_SetAngles, then
       lined up with its surface. */
    if (t->posture == 3) {
        Actor_BuildRotationFromTurns(t->rot[0], t->rot[1], t->rot[2], m);
    } else {
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
        if (t->posture != 0) {
            flQuatCnv(bee->alignQuat, q);
            flmatMul33_2(m, q);
        }
    }
    /* The pushes, then clear them. */
    flvecApplyMat33(w, t->pushLocal, m);
    t->pos[0] = t->pos[0] + (w[0] + t->pushWorld[0]);
    t->pos[1] = t->pos[1] + (w[1] + t->pushWorld[1]);
    t->pos[2] = t->pos[2] + (w[2] + t->pushWorld[2]);
    t->pushLocal[2] = 0.0f;
    t->pushLocal[1] = 0.0f;
    t->pushLocal[0] = 0.0f;
    t->pushWorld[2] = 0.0f;
    t->pushWorld[1] = 0.0f;
    t->pushWorld[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Looks for a wall the bee could hold on to, along a line ahead of it: len game units long, turned yawOffset from its
   heading (0x10000 is a full turn) and tilted with its pitch. A wall counts when its surface kind has bit 0x100000 (the
   climbable ones) and is not kind 2.
   When the game runs it: from its flying and swooping steps, to see whether it can land on a wall; you see it fly onto
   the wall. In: t, the bee; normalOut and pointOut, where to put the wall's facing and the point hit; yawOffset; len.
   Out: 1 when there is such a wall (the two are filled in), else 0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normalOut, Vec3 *pointOut, s16 yawOffset, f32 len) {
    f32 m[16];
    s32 kind;
    V3F hit;
    V3F dir;
    Vec3 end;
    s16 pitch = t->rot[0];
    s16 yaw = t->rot[1] + yawOffset;

    /* The end of the line: len straight ahead, turned with the bee. */
    dir.v[2] = len;
    dir.v[1] = 0.0f;
    dir.v[0] = 0.0f;
    flmatInit(m);
    Mtx_RotAngles(pitch, yaw, 0, m);
    flvecApplyMat33(&end.x, dir.v, m);
    Vec3_Add(&end.x, &end.x, t->pos);
    /* A hit on a surface it can hold on to (kind bit 0x100000, and not kind 2). */
    if (Grid_ShortenSegment(t->pos, &end.x, hit.v, dir.v, 0x20FFFF, 0, &kind) != 0) {
        if ((kind & 0xFF) != 2 && (kind & 0x100000)) {
            *(V3F *)normalOut = dir;
            *(V3F *)pointOut = hit;
            return 1;
        }
    }
    return 0;
}

/* Flies the bee forward 20 game units a frame (gGiantBeeForwardStep) along its flight heading and turns that heading
   toward a point, by at most 0x3D7 a frame (about 5.4 degrees; 0x10000 is a full turn). It does not turn when the point
   is near (within ten times its set's first setting, params[0], and at least 50 game units) or within about 5 degrees
   of straight ahead.
   When the game runs it: each frame of a chase or a hover; you see it curve toward you. In: t, the bee; ang, the turn
   from its flight heading to the point; target, the point. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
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

/* Bobs the bee up and down in the air. Mode 0 starts a bob from its kind's row of the bob tables, starting half way:
   kind 0 swings every 12 frames and its up-and-down speed changes by 1.2 game units a frame each frame; kind 1 swings
   every 8 frames, changing by 2.4. Any other mode moves the bob on one frame: its up-and-down speed changes by that
   amount, and the change turns round when the swing's time runs out. Over a floor it never sinks below the floor
   height.
   When the game runs it: each frame of a chase, hover or swoop; you see it bob as it flies. In: t, the bee; mode; idx,
   the row (its kind). Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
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
    /* One frame on: speed up or slow down, and move. Code note: Identity_F32 keeps the original's order of steps
       so it rebuilds exactly. */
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
