/* BOTH GAMES | game > effects > timeline_pose_part.c */
/* How a part is placed between two keys of a timeline. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"
#include "game.h"
#include "item.h"
#include "message.h"
#include "model.h"
#include "motionm.h"
#include "timeline_pose_part_decls.h"


/* Evaluates an actor's timeline pose from its keyframe (single key when endFrame is 0xFFFF, else quadratic Bezier
   position and linear degree-to-angle interpolation).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Timeline_PosePart(TimelineObj *o0) {
    TimelineActor *o = (TimelineActor *)o0;
    TimelinePoseKey *k;
    u16 end;
    f32 t;

    k = o->key;
    if (k == NULL) {
        return;
    }
    end = k->endFrame;
    if (end == 0xFFFF) {
        o->pos = k->p0;
        o->rot[0] = (u32)(0.5f + (65536.0f * (f32)k->deg0[0]) / 360.0f);
        o->rot[1] = (u32)(0.5f + (65536.0f * (f32)k->deg0[1]) / 360.0f);
        o->rot[2] = (u32)(0.5f + (65536.0f * (f32)k->deg0[2]) / 360.0f);
        return;
    }
    if (end - k->startFrame == 0) {
        t = 1.0f;
    } else {
        t = (f32)(gMsgWork.frames - k->startFrame) / (f32)(end - k->startFrame);
    }
    bezier_point_xyz((f32 *)&k->p0, (f32 *)&k->p1, (f32 *)&k->p2, (f32 *)&o->pos, t);
    if (k->deg0[0] != k->deg1[0]) {
        o->rot[0] = (u32)(0.5f + (65536.0f * ((f32)k->deg0[0] + t * (f32)(k->deg1[0] - k->deg0[0]))) / 360.0f) & 0xFFFF;
    } else {
        o->rot[0] = (u32)(0.5f + (65536.0f * (f32)k->deg0[0]) / 360.0f) & 0xFFFF;
    }
    if (k->deg0[1] != k->deg1[1]) {
        o->rot[1] = (u32)(0.5f + (65536.0f * ((f32)k->deg0[1] + t * (f32)(k->deg1[1] - k->deg0[1]))) / 360.0f) & 0xFFFF;
    } else {
        o->rot[1] = (u32)(0.5f + (65536.0f * (f32)k->deg0[1]) / 360.0f) & 0xFFFF;
    }
    if (k->deg0[2] != k->deg1[2]) {
        o->rot[2] = (u32)(0.5f + (65536.0f * ((f32)k->deg0[2] + t * (f32)(k->deg1[2] - k->deg0[2]))) / 360.0f) & 0xFFFF;
    } else {
        o->rot[2] = (u32)(0.5f + (65536.0f * (f32)k->deg0[2]) / 360.0f) & 0xFFFF;
    }
}
