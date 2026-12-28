// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > player > char_apply_motion_ref_f1.c */
/* The one place every motion of a File 1 character starts. */

#include "common.h"
#include "enums/actor_type.h"
#include "motion_slots.h"
#include "char_apply_motion_ref_f1_decls.h"

/* Starts motion reference `m` on a character from animation frame `a`, blending over `b` frames. Every motion start
   ends here (Char_StartMotion, Char_StartMotionRef, Char_BlendTwoMotions).
   Steps: find the character's move tables (by character, or an NPC's model); take its move per frame (the distance
   in the move table, at 0xCB8, spread over the move's frames into 0xCC8 to 0xCD0); clear the two layers' restart
   marks; add its event marks; find its animation set; start layers 1 and 0 (a player whose last move passed mark
   0x20 blends a little longer, and flag 2 makes it start with no blend); undo the old links between layers 2 to 4 and
   clear their records (0x224 to 0x283); start layers 2 to 4 on the second animation; for a player, note its motion
   mark.
   Name: worked out from what it does.
   match: the second and third step numbers are written through a Vec3, so their places are kept as the original does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_ApplyMotionRef(DrawObjFull *o, MotRef *m, f32 a, f32 b) {
    MotInfo info;
    s32 *t30;
    MotMove **t50;
    void *set;
    u32 i;
    s8 *p;

    Char_UnpackMotionRef(o, &info, m);
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        t30 = D_006E7C30[o->character];
        t50 = D_006E7C50[o->character];
        break;
    case ACTOR_TYPE_NPC:
        t30 = D_006E7C30[o->unk4[0]];
        t50 = D_006E7C50[o->unk4[0]];
        break;
    }
    o->shadowDef = &t30[info.unk3];
    o->sphereGoal = t50[info.unk4]->v;
    o->sphereStep[0] = o->sphereGoal[0] - o->sphere[0];
    ((Vec3 *)o->sphereStep)->y = o->sphereGoal[1] - o->sphere[1];
    ((Vec3 *)o->sphereStep)->z = o->sphereGoal[2] - o->sphere[2];
    o->sphereTime = t50[info.unk4]->frames;
    if (o->sphereTime != 0) {
        o->sphereStep[0] /= (u32)o->sphereTime;
        ((Vec3 *)o->sphereStep)->y /= (u32)o->sphereTime;
        ((Vec3 *)o->sphereStep)->z /= (u32)o->sphereTime;
    } else {
        *(MoveVec *)o->sphere = *(MoveVec *)o->sphereGoal;
    }
    for (i = 0; i < 2; i++) {
        p = &o->motionTracks[i].event;
        if (*p & 0x80) {
            *p &= 0x7F;
        } else {
            switch (i) {
            case 0:
                if (info.frame0 != 0) {
                    *p = 0;
                }
                break;
            case 1:
                if (info.frame1 != 0) {
                    *p = 0;
                }
                break;
            default:
                *p = 0;
                break;
            }
        }
    }
    if (info.unk2 != 0) {
        Char_OrMotionTrackEvents(o, info.unk2);
    }
    set = Char_GetMotionSet(o, info.set);
    if (set == NULL) {
        return;
    }
    if (o->type == ACTOR_TYPE_PLAYER && (o->motionPassed & 0x20)) {
        b += D_0023A8E0;
    }
    if (o->flags & 2) {
        o->flags &= ~2;
        b = 0.0f;
    }
    Actor_StartMotionTrack(o, set, info.frame1, info.frame1 != 0 ? a : o->motionTracks[1].frame, b, 1);
    Actor_StartMotionTrack(o, set, info.frame0, info.frame0 != 0 ? a : o->motionTracks[0].frame, b, 0);
    o->motionTracks[1].motion = info.frame1;
    o->motionTracks[0].motion = info.frame0;
    find_and_clear_animation_track_links(((ModelParts *)o->model)->parts[0], 2);
    find_and_clear_animation_track_links(((ModelParts *)o->model)->parts[0], 3);
    find_and_clear_animation_track_links(((ModelParts *)o->model)->parts[0], 4);
    memset(&o->motionTracks[2], 0, 0x20);
    memset(&o->motionTracks[3], 0, 0x20);
    memset(&o->motionTracks[4], 0, 0x20);
    Actor_StartMotionTrack(o, set, info.frame1, a, b, 2);
    Actor_StartMotionTrack(o, set, info.frame1, a, b, 3);
    Actor_StartMotionTrack(o, set, info.frame1, a, b, 4);
    if (o->type == ACTOR_TYPE_PLAYER) {
        o->motionMark = (u8)o->motionGroup != 0 ? info.unk6 : info.unk5;
        o->motionPassed = 0;
    }
}
