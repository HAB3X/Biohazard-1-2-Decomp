// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > timeline_pose_part_f2.c */
/* How File 2 places a part between two keys. */

#include "common.h"
#include "timeline_pose_part_f2.h"

/* Places a part by its keys: at the only key, or on a bent way between two, with the turn in between.
   File 2 only. */
void Timeline_PosePart(PosedPart *o) {
    PoseKey *k = o->key;
    f32 t;
    s32 span;

    if (k == NULL) {
        return;
    }
    if (k[1].time == 0xFFFF) {
        o->pos = k->pos;
        o->rot[0] = ((u32)(0.5f + 65536.0f * ((f32)k->rot[0]) / 360.0f));
        o->rot[1] = ((u32)(0.5f + 65536.0f * ((f32)k->rot[1]) / 360.0f));
        o->rot[2] = ((u32)(0.5f + 65536.0f * ((f32)k->rot[2]) / 360.0f));
        return;
    }
    span = k[1].time - k->time;
    if (span == 0) {
        t = 1.0f;
    } else {
        t = (f32)(D_3617E8[0] - k->time) / (f32)span;
    }
    bezier_point_xyz((f32 *)&k->pos, (f32 *)&k->bend, (f32 *)&k[1].pos, (f32 *)&o->pos, t);
    if (k->rot[0] != k[1].rot[0]) {
        o->rot[0] = ((u32)(0.5f + 65536.0f * ((f32)k->rot[0] + t * (f32)(k[1].rot[0] - k->rot[0])) / 360.0f)) & 0xFFFF;
    } else {
        o->rot[0] = ((u32)(0.5f + 65536.0f * ((f32)k->rot[0]) / 360.0f)) & 0xFFFF;
    }
    if (k->rot[1] != k[1].rot[1]) {
        o->rot[1] = ((u32)(0.5f + 65536.0f * ((f32)k->rot[1] + t * (f32)(k[1].rot[1] - k->rot[1])) / 360.0f)) & 0xFFFF;
    } else {
        o->rot[1] = ((u32)(0.5f + 65536.0f * ((f32)k->rot[1]) / 360.0f)) & 0xFFFF;
    }
    if (k->rot[2] != k[1].rot[2]) {
        o->rot[2] = ((u32)(0.5f + 65536.0f * ((f32)k->rot[2] + t * (f32)(k[1].rot[2] - k->rot[2])) / 360.0f)) & 0xFFFF;
    } else {
        o->rot[2] = ((u32)(0.5f + 65536.0f * ((f32)k->rot[2]) / 360.0f)) & 0xFFFF;
    }
}
