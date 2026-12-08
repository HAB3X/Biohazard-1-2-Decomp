/* GAME.BIN: heading and surface-drop routines shared by both games. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

#ifdef VERSION_F2
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#endif

/* The members of an actor that object.h does not name yet: its alignment mode and alignment quaternion. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];
    u8 pad44[VER(0xBA3, 0xBBB) - 0x44];
    u8 alignMode;
    u8 padBA4[VER(0xD00, 0xD18) - VER(0xBA4, 0xBBC)];
    f32 alignQuat[4];
} HeadingView;

/* The members of a hopping actor that object.h does not name yet: its vertical speed and gravity, its surface offset and its reference vector. */
typedef struct {
    u8 pad0[0xAC];
    f32 fallSpeed;
    u8 padB0[0xD0 - 0xB0];
    f32 gravity;
    u8 padD4[VER(0xBA3, 0xBBB) - 0xD4];
    s8 alignMode;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[VER(0xC40, 0xC5C) - VER(0xBA6, 0xBBE)];
    f32 dropHeight;
    u8 padC44[VER(0xD00, 0xD18) - VER(0xC44, 0xC60)];
    f32 refVec[3];
    u8 padD0C[VER(0xD2C, 0xD44) - VER(0xD0C, 0xD24)];
    f32 surfaceOfs;
} HopView;

extern Vec3 D_006DE7E0;
extern f32 D_00239E80;
extern f32 D_00239E14;

void activate_actor_animation_track_banks(DrawObjFull *o);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void flQuatCnv(f32 *q, f32 *m);
void flvecApplyMat33_2(f32 *v, f32 *m);
void func_00340410(f32 *out, f32 *a, f32 *b);
s32 func_00346C50(f32 *a, f32 *b);
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(DrawObjFull *o, f32 *v);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion, f32 start);
void set_ballistic_timer(DrawObjFull *o, f32 height, f32 speed);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 act, s32 step);

/* Returns the heading from the actor to the target: in world coordinates for alignment mode 0, or in the frame turned by the actor's alignment quaternion for mode 1. */
s16 heading_to_target_aligned(HeadingView *v, f32 *target) {
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 up = D_006DE7E0;
    f32 m[16];
    f32 q[4];
    s16 r;

    switch (v->alignMode) {
    case 0:
        r = func_00346C50(v->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(v->alignQuat, &up.x, q);
        flQuatCnv(q, m);
        func_00340410(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}

/* A hop onto a surface: plays the start motion, then the drop motion with a ballistic timer, and falls each frame until the timer ends or the actor reaches the surface height. */
void tick_surface_drop(DrawObjFull *o) {
    HopView *v = (HopView *)o;
    f32 height;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x26, 0.0f);
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            v->unkBA5 = 1;
            height = o->unk38[1] - (D_00239E80 + v->surfaceOfs);
            v->dropHeight = height;
            if (height == 0.0f) {
                v->dropHeight = D_00239E14;
            }
            v->alignMode = 0;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(o, v->refVec);
            set_ballistic_timer(o, v->dropHeight, -10.0f);
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0x27, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        return;
    case 2:
        v->unkBA5 = 1;
        v->fallSpeed -= v->gravity;
        o->unk38[1] += v->fallSpeed;
        if (--o->unkE < 0 || o->unk38[1] <= D_00239E80 + v->surfaceOfs) {
            o->unk38[1] = D_00239E80 + v->surfaceOfs;
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 4, 0);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
