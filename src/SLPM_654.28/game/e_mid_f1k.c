/* GAME.BIN (File 1): more actor routines, matched. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The members of an actor that object.h does not name yet: its alignment mode, its scale at 0xC40 and its alignment quaternion. */
typedef struct {
    u8 pad0[0xBA3];
    u8 alignMode;
    u8 padBA4[0xC40 - 0xBA4];
    f32 scale;
    u8 padC44[0xD18 - 0xC44];
    f32 alignQuat[4];
} RootView;

/* The members of an actor that object.h does not name yet: the animation set at 0xBA1, the idle variant at 0xC38 and the scale at 0xC40. */
typedef struct {
    u8 pad0[0xBA1];
    u8 animSet;
    u8 padBA2[0xC38 - 0xBA2];
    u8 variant;
    u8 padC39[0xC40 - 0xC39];
    f32 scale;
} GoalView;

/* The bone matrices of a model that object.h does not name yet. */
typedef struct {
    u8 pad0[0x890];
    Mat44 *unk890;
} GoalModel;

/* The members of an activating actor's state that object.h does not name yet. */
typedef struct {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0xBB1 - 0x33];
    u8 sceneBit;
    u8 padBB2[0xC2B - 0xBB2];
    u8 unkC2B;
    u8 padC2C[0xC94 - 0xC2C];
    u32 flags;
} ActivateView;

/* The members of a scene-probe actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0xD2E];
    u8 unkD2E;
    u8 unkD2F;
} ProbeView;

/* Four floats copied as one value. */
typedef struct {
    f32 v[4];
} Vec4f;

/* A pose source: two pointers to four floats that are copied into the actor. */
typedef struct {
    Vec4f *pose0;
    Vec4f *pose;
} PoseSource;

/* The members of an actor that object.h does not name yet: the hop velocity at 0xCC, the byte at 0x32, the flag byte at 0xBA5 and the pose copy at 0xC70. */
typedef struct {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0xCC - 0x33];
    f32 vel[3];
    u8 padD8[0xBA5 - 0xD8];
    s8 unkBA5;
    u8 padBA6[0xC70 - 0xBA6];
    Vec4f unkC70;
} HopView;

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* match: passing the table word through a parameter keeps the compiler's operand order of the bit test. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

extern f32 D_006F4DC8[][3];
extern u32 D_48AD90[];
extern u8 D_006DBCB0[];
extern u8 D_0023BF7C;
extern u32 D_0048AD90[];
extern u8 D_0071A000[][0x60];
extern f32 D_006DE6C0[];
extern f32 D_006DE6C8[];
extern PoseSource *D_006F4CD8[];
extern f32 D_00239E3C;

void activate_actor_animation_track_banks(DrawObjFull *o);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(DrawObjFull *o);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(DrawObjFull *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void flmatCopy(Mat44 *dst, Mat44 *src);
void flmatInit(f32 *m);
void flmatMakeScale(f32 x, f32 y, f32 z, f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flmatScaleFactor33(Mat44 *m, f32 sx, f32 sy, f32 sz);
void flQuatCnv(f32 *q, f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
f32 func_003400C0(s32 angle);
f32 func_00340100(s32 angle);
void func_003404F0(f32 *out, f32 *a, f32 *b);
f32 func_00341860(f32 x);
void func_006290E0(DrawObjFull *o, s32 act, s32 step);
void func_340310(s32 x, s32 y, s32 z, f32 *m);
void prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate(DrawObjFull *o, void *goal);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(DrawObjFull *o, s32 a);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(DrawObjFull *o, s32 a);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(DrawObjFull *o, s32 motion);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
u8 tick_related_actor_blended_motion(DrawObjFull *o, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(DrawObjFull *t, s32 a, s32 b);

/* Turns the actor's root translation by its rotation (and its alignment quaternion in the aligned modes), scales it, and adds the scaled result to the actor's position. */
void integrate_root_translation(DrawObjFull *o) {
    RootView *v = (RootView *)o;
    f32 rot[16];
    f32 quat[16];
    f32 scale[16];

    if (v->alignMode == 0) {
        flmatInit(rot);
        func_340310(o->unk90, o->unk92, o->unk94, rot);
    } else if (o->act[0] == 1 && o->act[1] == 0xF) {
        flmatCopy((Mat44 *)rot, (Mat44 *)o->unk50);
    } else if (v->alignMode == 1) {
        flmatInit(rot);
        func_340310(o->unk90, o->unk92, o->unk94, rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    } else if (v->alignMode == 2) {
        flmatInit(rot);
        func_340310(o->unk90, o->unk92, o->unk94, rot);
        flQuatCnv(v->alignQuat, quat);
        flmatMul33_2(rot, quat);
    }
    if (!(o->unk54A & 8)) {
        flmatMakeScale(o->unkB4[0], 1.0f, o->unkB4[2], scale);
        flmatMul33_2(rot, scale);
    }
    o->unk54A &= ~8;
    flvecApplyMat33(o->unkC0, (f32 *)o->unk4E4, rot);
    o->unkC0[0] *= o->unkF0;
    o->unkC0[1] *= o->unkF0;
    o->unkC0[2] *= o->unkF0;
    o->unk38[0] += o->unkC0[0];
    o->unk38[1] = IdF32(o->unk38[1] + o->unkC0[1]);
    o->unk38[2] = IdF32(o->unk38[2] + o->unkC0[2]);
}

/* A scaled action toward a goal: takes its goal from the variant byte, plays the motion at the animation set's speed, and when it ends either reseeds the idle variant or goes on to action 1 step 0x13, scaling the bone by the actor's scale meanwhile. */
void tick_scaled_goal_action(DrawObjFull *o) {
    GoalView *v = (GoalView *)o;
    s32 word;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        v->variant = o->act[3];
        prepare_actor_61c3e0_goal_distance_scale_and_pitch_blended_action_candidate(o, D_006DBCB0 + (v->variant - 0x85) * 0xC);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, D_006F4DC8[v->animSet][0]) > 0) {
            word = (v->variant >> 5) * 4;
            if (!BitSet(*(u32 *)((u8 *)D_48AD90 + word), v->variant & 0x1F)) {
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(o, 1);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0x13);
                o->act[3] = v->variant;
            }
        }
        if (v->scale != 1.0f) {
            flmatScaleFactor33(((GoalModel *)o->model)->unk890 + 1, 1.0f, 1.0f, v->scale);
        }
        break;
    case 2:
        if (tick_related_actor_blended_motion(o, D_006F4DC8[v->animSet][0]) > 0) {
            word = (v->variant >> 5) * 4;
            if (!BitSet(*(u32 *)((u8 *)D_48AD90 + word), v->variant & 0x1F)) {
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(o, 1);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(o, 1, 0x13);
                o->act[3] = v->variant;
            }
        }
        if (v->scale != 1.0f) {
            flmatScaleFactor33(((GoalModel *)o->model)->unk890 + 1, 1.0f, 1.0f, v->scale);
        }
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}

/* Waits for the record to become active, then for its scene bit to be set (skipped when the bit is 0 or already set), and finally for a timer to end before choosing idle or roam. */
void tick_wait_for_scene_bit(DrawObjFull *o) {
    ActivateView *v = (ActivateView *)o;
    u8 bit;
    s32 sbit;
    u32 word;
    s32 frames;

    o->unk54A = 5;
    v->unk32 = 0xFF;
    v->flags |= 0x209;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(o, 0);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (D_0071A000[o->unkB98][0x5E] != 0) {
            o->unkE = (s16)D_0071A000[o->unkB98][0x71] * 60 / D_0023BF7C;
            sbit = v->sceneBit;
            if (sbit == 0 || BitSet(D_0048AD90[(u8)sbit >> 5], (u8)sbit & 0x1F)) {
                o->act[2] = 3;
            } else {
                o->act[2]++;
            }
            v->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        bit = v->sceneBit;
        if (BitSet(D_0048AD90[bit >> 5], bit & 0x1F)) {
            o->act[2]++;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        frames = o->unkE - 1;
        o->unkE = frames;
        if ((s16)frames <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(o);
        }
        break;
    }
}

/* When a probe point is latched, enters state 0x12 if the actor is within 100 units of it on the ground plane and 0x11 otherwise. */
s32 enter_probe_state_by_distance(DrawObjFull *o) {
    ProbeView *v = (ProbeView *)o;
    f32 dx;
    f32 dz;
    u8 idx;

    if (v->unkD2F != 0) {
        idx = v->unkD2E;
        dx = D_006DE6C0[idx * 4 + idx * 2] - o->unk38[0];
        dz = D_006DE6C8[idx * 4 + idx * 2] - o->unk38[2];
        if (func_00341860(dx * dx + dz * dz) < 100.0f) {
            func_006290E0(o, 1, 0x12);
        } else {
            func_006290E0(o, 1, 0x11);
        }
        return 1;
    }
    return 0;
}

/* A forward hop: plays the take-off motion, launches the actor along its heading at 20 units a frame with a vertical speed of 32, applies gravity until it lands on the floor, then plays the landing motion and chooses the next action. */
void tick_forward_hop(DrawObjFull *o) {
    HopView *v = (HopView *)o;
    f32 floorY;
    u8 kind;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 4);
        v->unk32 = 0xFF;
        break;
    case 1:
        v->unk32 = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 18.0f)) {
            o->act[2]++;
            v->vel[0] = 20.0f * func_003400C0(o->unk92);
            v->vel[1] = 32.0f;
            v->vel[2] = 20.0f * func_00340100(o->unk92);
            v->unkBA5 = 1;
        }
        break;
    case 2:
        v->unkC70 = *D_006F4CD8[0]->pose;
        *(Vec4f *)&o->unk1AC = v->unkC70;
        *(Vec4f *)&o->unk1BC = *(Vec4f *)&o->unk1AC;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_003404F0(o->unk38, o->unk38, v->vel);
        v->vel[1] += D_00239E3C;
        if (v->vel[1] <= 0.0f) {
            o->act[2]++;
        }
        break;
    case 3:
        v->unkC70 = *D_006F4CD8[0]->pose;
        *(Vec4f *)&o->unk1AC = v->unkC70;
        *(Vec4f *)&o->unk1BC = *(Vec4f *)&o->unk1AC;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_003404F0(o->unk38, o->unk38, v->vel);
        v->vel[1] += D_00239E3C;
        floorY = Coll_GetFloorHeight(o->unk38, &kind, 0xFF);
        if (!(floorY < o->unk38[1])) {
            o->act[2]++;
            o->unk38[1] = floorY;
            v->unkBA5 = 0;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(o, 5);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(o);
        }
        break;
    }
}
