/* GAME.BIN (both games) */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    u8 pad00[8];
    u8 act[4];       /* 0x08 */
    s16 unkC;
    s16 unkE;
    u8 pad10[0x38 - 0x10];
    Vec3 pos;        /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;         /* 0x92 */
} PoseHead;

typedef struct {
    u8 pad00[VER(0x54A, 0x546)];
    u16 flags;       /* 0x54A */
    u8 pad54C[VER(0xC82, 0xC9E) - VER(0x54C, 0x548)];
    s8 holdFlag;
    u8 padC83[VER(0xCA4, 0xCBC) - VER(0xC83, 0xC9F)];
    Vec3 savedPos;
    f32 step[3];
    s16 count;
    s16 savedYaw;
    s16 yawStep;
    u8 savedAct[4];
    s16 savedC;
    s16 savedE;
    u8 alt;
} PoseTail;

/* match: reads the divisor first, as the original does */
static inline s16 S16Val(s16 v) {
    return v;
}

void activate_actor_animation_track_banks(Thing *t);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_0068DF20(Thing *t, s32 motion, s32 set, s32 c, f32 d);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);

void interpolate_actor_6d_to_cached_pose_and_restore_saved_state_candidate(Thing *t) {
    PoseHead *h = (PoseHead *)t;
    PoseTail *p = (PoseTail *)t;
    u8 step;
    s16 n;

    p->flags = 5;
    p->holdFlag = 1;
    step = h->act[2];
    switch (step) {
    case 0:
        h->act[2] = step + 1;
        p->count = 0x14;
        p->step[0] = p->step[0] / (f32)p->count;
        p->step[1] = p->step[1] / (f32)p->count;
        p->step[2] = p->step[2] / (f32)p->count;
        p->yawStep = p->yawStep / S16Val(p->count);
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(&h->pos.x, p->step, &h->pos.x);
        h->yaw = h->yaw + p->yawStep;
        n = p->count - 1;
        p->count = n;
        if (n <= 0) {
            h->pos = p->savedPos;
            h->yaw = p->savedYaw;
            h->act[0] = p->savedAct[0];
            h->act[1] = p->savedAct[1];
            h->act[2] = p->savedAct[2];
            h->act[3] = p->savedAct[3];
            h->unkC = p->savedC;
            h->unkE = p->savedE;
        }
        break;
    }
}

void interpolate_twenty_actor_steps_then_restore_saved_transform_and_state_candidate(Thing *t) {
    PoseHead *h = (PoseHead *)t;
    PoseTail *p = (PoseTail *)t;
    u8 step;
    s16 n;

    p->flags = 5;
    p->holdFlag = 1;
    step = h->act[2];
    switch (step) {
    case 0:
        h->act[2] = step + 1;
        p->count = 0x14;
        p->step[0] = p->step[0] / (f32)p->count;
        p->step[1] = p->step[1] / (f32)p->count;
        p->step[2] = p->step[2] / (f32)p->count;
        p->yawStep = p->yawStep / S16Val(p->count);
        if (p->alt != 0) {
            func_0068DF20(t, 6, 0xA, 0, 0.0f);
            activate_actor_animation_track_banks(t);
        } else {
            func_0068DF20(t, 5, 0xA, 0, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(&h->pos.x, p->step, &h->pos.x);
        h->yaw = h->yaw + p->yawStep;
        n = p->count - 1;
        p->count = n;
        if (n <= 0) {
            h->pos = p->savedPos;
            h->yaw = p->savedYaw;
            h->act[0] = p->savedAct[0];
            h->act[1] = p->savedAct[1];
            h->act[2] = p->savedAct[2];
            h->act[3] = p->savedAct[3];
            h->unkC = p->savedC;
            h->unkE = p->savedE;
        }
        break;
    }
}

