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

void interpolate_saved_xyz_and_yaw(Thing *t) {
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

void tick_actor_6f18a0_primary_four(Thing *t) {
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

void interpolate_actor_pose_correction(Thing *t) {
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

#ifdef NON_MATCHING /* 15 words off (179 against 194): the original keeps the stack addresses of the two vectors' y, z and step z fields in saved registers s0, s1 and s5 and counts the loop in s3; the matrix copy and base pointer now match */
/* One keyframe of a horizontal slide: the offset reached at the frame. */
typedef struct {
    f32 offset;
    s32 frame;
} MoveKey;

typedef struct {
    f32 m[16];
} Mat4;

/* A task that moves a bound model slot along keyframes, and the task that spawned it. */
typedef struct SlotTask SlotTask;
typedef struct {
    u8 pad0[0x74];
    SlotTask *children[2]; /* 0x74 */
    u8 pad7C;
    u8 done;                /* 0x7D: how many of its children have finished */
} SlotOwner;

struct SlotTask {
    u8 pad0[4];
    u8 moveIndex;           /* 0x04: its entry in D_0023B320 */
    u8 pad5;
    u8 slot;                /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;                /* 0x08: 0 start, 1 and 3 move, 2 wait, 4 and up clean up */
    u8 pad9[3];
    s16 time;               /* 0x0C: frames into the current key pair */
    s16 key;                /* 0x0E: the current key */
    u8 pad10[2];
    s16 delay;              /* 0x12: frames to wait in step 2 */
    u8 pad14[0x28 - 0x14];
    SlotOwner *owner;       /* 0x28 */
    u8 pad2C[4];
    Mat4 pose;              /* 0x30: the slot's matrix when it started; moved along x */
};

extern MoveKey *D_0023B320[1];
extern u8 D_00470090[];
extern u8 D_0030659C[];
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void unbind_model_slot_and_clear_external_pose_pointer(s32 slot);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void func_005436F0(SlotTask *t);

#define SLOT_MATRIX(slot) ((f32 *)(mats + ((slot) << 6) + 0xB20))

/* Moves a bound model slot along a keyframed horizontal path, tells the task that spawned it when each part is done, and releases the slot at the end. */
void tick_bound_model_slot_horizontal_keyframe_task_and_parent_completion_candidate(SlotTask *t) {
    MoveKey *key;
    f32 x;
    Vec3 step;
    Vec3 local;
    s32 i;
    s32 steps;
    u8 *mats = D_00470090;

    switch (t->step) {
    case 0:
        t->step++;
        t->time = 0;
        t->key = 0;
        t->pose = *(Mat4 *)SLOT_MATRIX(t->slot);
        bind_model_slot_to_external_pose_and_copy_current_pose(t->slot, &t->pose);
        request_bank2_sound_remapped(&SLOT_MATRIX(t->slot)[12], 0x19);
        break;
    case 1:
    case 3:
        steps = D_0030659C[0] + 1;
        for (i = 0; i < steps; i++) {
            key = &D_0023B320[t->moveIndex][t->key];
            x = (key[1].offset - key[0].offset) * (f32)(t->time - key[0].frame) / (f32)(key[1].frame - key[0].frame)
                + key[0].offset;
            t->time++;
            if (t->time >= key[1].frame) {
                key++;
                t->key++;
            }
            if (key[1].frame < 0) {
                t->step++;
                if (t->owner != NULL) {
                    t->owner->done++;
                }
            }
            local.x = x;
            local.y = local.z = 0.0f;
            flvecApplyMat33(&step.x, &local.x, t->pose.m);
            t->pose.m[12] = SLOT_MATRIX(t->slot)[12] + step.x;
            t->pose.m[14] = SLOT_MATRIX(t->slot)[14] + step.z;
        }
        break;
    case 2:
        t->delay--;
        if (t->delay <= 0) {
            if (t->owner != NULL) {
                t->owner->done++;
            }
            request_bank2_sound_remapped(&SLOT_MATRIX(t->slot)[12], 0x1A);
            t->step++;
            t->time = 0;
            t->key = 0;
            t->moveIndex++;
        }
        break;
    default:
        for (i = 0; i < 2; i++) {
            if (t->owner->children[i] == t) {
                t->owner->children[i] = NULL;
            }
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        break;
    }
}
#endif
