/* GAME.BIN (File 1 only) */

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
    u8 pad00[0x54A];
    u16 flags;       /* 0x54A */
    u8 pad54C[0xC82 - 0x54C];
    s8 holdFlag;
    u8 padC83[0xCA4 - 0xC83];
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
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);

void interpolate_saved_xyz_and_yaw_for_twenty_calls_then_restore_state_and_timers(Thing *t) {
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
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks(t);
        } else {
            func_00678E60(t, 5, 0);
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

void tick_actor_6f18a0_primary_four_interpolate_and_restore_cached_state_candidate(Thing *t) {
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
            func_006C4300(t, 4, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(t);
        } else {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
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

void interpolate_actor_pose_correction_over_twenty_service_passes(Thing *t) {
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
            func_00658760(t, 3, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(t);
        } else {
            func_00658760(t, 2, 0, 0.0f, 10.0f);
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
