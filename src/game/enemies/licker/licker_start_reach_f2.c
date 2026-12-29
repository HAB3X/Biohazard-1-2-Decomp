// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > licker > licker_start_reach_f2.c */
/* How File 2's licker reaches with its tongue. */

#include "common.h"
#include "licker_start_reach_f2.h"

/* Starts the reach with its tongue: which motion, or a mix of two, by how steep the way to the target is, and how much
   it stretches (leapScale) by how far.
   File 2 only. */
void Licker_StartReach(ActorF2 *o, Vec3 *at) {
    s16 angle[4];
    Vec3 from;
    Vec3 way;
    Vec3 up = D_006DBD60;
    Vec3 by = D_006DBD70;
    s16 turn = 0;
    Vec3 zero = {0};
    f32 q[4];
    Mat44 m;
    ReachingLicker *l = (ReachingLicker *)o;
    f32 far;
    s16 i;

    switch (o->unkBBB) {
    case 0:
        Vec3_Add((f32 *)&from, o->pos, (f32 *)&by);
        break;
    case 1:
        Vec3_Scale((f32 *)&by, (f32 *)&l->normal, 50.0f);
        Vec3_Add((f32 *)&from, o->pos, (f32 *)&by);
        break;
    case 2:
        Vec3_Sub((f32 *)&from, o->pos, (f32 *)&by);
        break;
    }
    Geom_PitchAndHeadingTo(angle, at, &from);
    far = flvecCalcDistance(at, &from);
    PointToPoint(&way, at, &from);
    far += 100.0f;
    if (far > 600.0f) {
        l->leapScale = 1.3333334f;
    } else {
        l->leapScale = far / 450.0f;
    }
    switch (o->unkBBB) {
    case 0:
        turn = angle[0] - o->rot[0];
        break;
    case 1:
        Quat_FromDirections(&l->normal, &up, q);
        flQuatCnv(q, &m);
        flvecApplyMat33_2(&way, &m);
        Geom_PitchAndHeadingTo(angle, &way, &zero);
        turn = angle[0];
        break;
    case 2:
        turn = -angle[0];
        break;
    }
    if (turn == -0x4000) {
        Licker_SetMotionF2((Thing *)o, 0x1B, 0.0f);
    } else if (turn == 0) {
        Licker_SetMotionF2((Thing *)o, 0x1A, 0.0f);
    } else if (turn > -0x4000 && turn < 0) {
        f32 part = 1.0f - (f32)-turn / 16384.0f;

        Licker_SetMotionF2((Thing *)o, 0x1A, 0.0f);
        for (i = 0; i < l->layers; i++) {
            l->v[2] = l->v[0];
            l->tracks[i].flags |= 8;
            l->tracks[i].frames = 2;
            l->tracks[i].step = 0.0f;
            l->tracks[i].at = part;
        }
        Char_StartMotionOnTrack((DrawObjFull *)o, 0xFD, 0, 1, 0.0f);
        Actor_BlendTracks((DrawObjFull *)o, 0, l->tracks[0].at, 1.0f - l->tracks[0].at);
        o->act[2] = 2;
    } else {
        if (o->unkBBB == 2) {
            Licker_SetMotionF2((Thing *)o, 0x1B, 0.0f);
        } else {
            Licker_SetMotionF2((Thing *)o, 0x1A, 0.0f);
        }
        l->leapScale = 1.0f;
    }
}
