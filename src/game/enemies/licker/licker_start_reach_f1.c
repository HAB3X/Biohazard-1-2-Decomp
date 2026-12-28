/* FILE 1 ONLY | game > enemies > licker > licker_start_reach_f1.c */
/* How File 1's licker (enemy type 0) starts the leap that reaches for its goal. File 2 has its own copy in
   licker_start_reach_f2.c.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "licker_leap.h"
#include "licker_start_reach_f1_decls.h"


/* Starts the licker's leap toward `goal`: the farther the goal, the faster (up to 600 game units). A level way starts
   motion 0x1A, straight up or down motion 0x1B, and a slope between them mixes the two by how steep it is.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_StartReach(LickerLeapView *t, f32 *goal) {
    s16 pitch = 0;
    s16 ang[4];
    Vec3 targetPos;
    Vec3 dir;
    Vec3 up = D_006DBD60;
    Vec3 off = D_006DBD70;
    Vec3 zero = { 0 };
    f32 q[4];
    f32 m[16];
    f32 dist;
    f32 w;
    s16 i;

    switch (t->e.posture) {
    case 0:
        Vec3_Add(&targetPos.x, t->e.pos, &off.x);
        break;
    case 1:
        Vec3_Scale(&off.x, t->normal, 50.0f);
        Vec3_Add(&targetPos.x, t->e.pos, &off.x);
        break;
    case 2:
        Vec3_Sub(&targetPos.x, t->e.pos, &off.x);
        break;
    }
    Geom_PitchAndHeadingTo(ang, goal, &targetPos.x);
    dist = flvecCalcDistance(goal, &targetPos.x);
    PointToPoint(&dir.x, goal, &targetPos.x);
    dist += 100.0f;
    if (dist > 600.0f) {
        t->leapScale = D_00239E84;
    } else {
        t->leapScale = dist / 450.0f;
    }
    switch (t->e.posture) {
    case 0:
        pitch = ang[0] - t->e.rot[0];
        break;
    case 1:
        Quat_FromDirections(t->normal, &up.x, q);
        flQuatCnv(q, m);
        flvecApplyMat33_2(&dir.x, m);
        Geom_PitchAndHeadingTo(ang, &dir.x, &zero.x);
        pitch = ang[0];
        break;
    case 2:
        pitch = -ang[0];
        break;
    }
    if (pitch == -0x4000) {
        Licker_SetMotion((Thing *)t, 0x1B, 0.0f);
        return;
    } else if (pitch == 0) {
        Licker_SetMotion((Thing *)t, 0x1A, 0.0f);
        return;
    } else if (pitch > -0x4000 && pitch < 0) {
        s32 idx;

        w = 1.0f - (f32)(-pitch) / 16384.0f;
        Licker_SetMotion((Thing *)t, 0x1A, 0.0f);
        for (i = 0; (idx = i) < (u8)t->e.layerCount; i++) {
            t->savedRootMove = *(Vec3 *)t->e.rootMove;
            t->tracks[idx].event |= 8;
            t->tracks[idx].blendKind = 2;
            t->tracks[idx].blendStep = 0;
            t->tracks[idx].weight = w;
        }
        Char_StartMotionOnTrack(0.0f, (DrawObjFull *)t, 0xFD, 0, 1);
        Actor_BlendTracks(
            (DrawObjFull *)t, 0, t->tracks[0].weight, 1.0f - t->tracks[0].weight);
        t->e.act[2] = 2;
        return;
    }
    if (t->e.posture == 2) {
        Licker_SetMotion((Thing *)t, 0x1B, 0.0f);
    } else {
        Licker_SetMotion((Thing *)t, 0x1A, 0.0f);
    }
    t->leapScale = 1.0f;
}
