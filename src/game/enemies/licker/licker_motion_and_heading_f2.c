/* FILE 2 ONLY | game > enemies > licker > licker_motion_and_heading_f2.c */
/* Licker (type 0), File 2: starting a motion
   (Licker_SetMotionF2) and finding the heading to a
   point.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "actord.h"
#include "vu0.h"
#include "actor_steps_f2.h"
#include "gamma_hunter.h"
#include "game_enemies_licker_decls.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_licker.h"


void Quat_FromDirections(f32 *a, f32 *b, f32 *q);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void flQuatMul(f32 *a, f32 *b, f32 *out);

/* Starts a motion from a frame, blending -6 into motions 0x15 to 0x17 and 10 frames in action 1 (not from a few
   motions); a motion that is playing already plays on.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_SetMotionF2(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (motion == 0x15 || motion == 0x16 || motion == 0x17) {
            blend = -6.0f;
        } else if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION && cur != 8 && cur != 9 && cur != 0xE && cur != 0xF &&
                   cur != 0x10 && cur != 0x11 && cur != 0x26 && cur != 0x13) {
            blend = 10.0f;
        }
        Enemy_StartMotionF2(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Returns the heading from the actor to a point, by what it stands on (byte 0xBBB): the ordinary heading for 0, or for
   1 and 2 the heading in a frame turned by its up vector.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s16 Licker_GetHeadingToPoint(ActorD *t, f32 *target) {
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_0071D9F0;
    Vec3 a = D_0071DA00;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    /* unkBB8.byte[3] is the licker's posture (0 floor, 1 wall, 2 ceiling): File 2's view of the enemy has no member
   for it. */
    switch (t->unkBB8.byte[3]) {
    case 0:
        r = Geom_HeadingTo(t->pos, target);
        break;
    case 1:
        Quat_FromDirections(t->unkD18, &b.x, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = Geom_HeadingTo(&origin.x, &rel.x);
        break;
    case 2:
        Quat_FromDirections(&a.x, t->unkD18, q2);
        Quat_FromDirections(t->unkD18, &b.x, q1);
        flQuatMul(q2, q1, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = Geom_HeadingTo(&origin.x, &rel.x);
        break;
    }
    return r;
}
