/* GAME.BIN (File 1): actor update, setup and wall probe routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The member of an actor that object.h does not name yet: the step counter at 0x12. */
typedef struct {
    u8 pad0[0x12];
    s16 unk12;
} StepView;

/* The members of an actor that object.h does not name yet: the previous action pair at 0xBE8, the target metric row and column at 0xC25 and the metric table at 0xBF8. */
typedef struct {
    u8 pad0[0xBE8];
    u8 prevAct0;
    u8 prevAct1;
    u8 padBEA[0xBF8 - 0xBEA];
    s16 metric[2][10];
    u8 padC20[0xC25 - 0xC20];
    u8 metricRow;
    u8 metricCol;
    u8 padC27[0xC36 - 0xC27];
    s8 unkC36;
} NextView;

/* Four floats copied as one value. */
typedef struct {
    f32 v[4];
} Vec4f;

/* A pose source: two pointers to four floats that are copied into the actor. */
typedef struct {
    Vec4f *pose0;
    Vec4f *pose;
} PoseSource;

/* The member of an actor that object.h does not name yet: the pose copy at 0xC70. */
typedef struct {
    u8 pad0[0xC70];
    Vec4f unkC70;
} PoseView;

/* The member of an actor that object.h does not name yet: the alignment mode at 0xBA3. */
typedef struct {
    u8 pad0[0xBA3];
    s8 alignMode;
} SideView;

/* Four angles copied as one value. */
typedef struct {
    s16 v[4];
} Angles;

/* The members of an actor that object.h does not name yet: the alignment mode at 0xBA3, the pose copy at 0xC70, the state byte at 0xC29, the flags at 0xC94, the previous position at 0xD24 and the slot bank at 0xCD8. */
typedef struct {
    u8 pad0[0x13F];
    u8 unk13F;
    u8 pad140[0xBA3 - 0x140];
    u8 alignMode;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[0xC29 - 0xBA6];
    u8 unkC29;
    u8 padC2A[0xC36 - 0xC2A];
    s8 unkC36;
    u8 padC37[0xC70 - 0xC37];
    Vec4f unkC70;
    u8 padC80[0xC94 - 0xC80];
    u32 flags;
    u8 padC98[0xCD8 - 0xC98];
    u8 slots[0xD24 - 0xCD8];
    f32 prevPos[3];
} UpdateView;

/* The members of an actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x13F];
    u8 unk13F;
    u8 pad140[0x170 - 0x140];
    f32 unk170;
    u8 pad174[0x553 - 0x174];
    s8 unk553;
    u8 pad554[0xBA3 - 0x554];
    u8 alignMode;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[0xBBA - 0xBA6];
    u16 unkBBA;
    u8 padBBC[0xBD4 - 0xBBC];
    f32 unkBD4;
    s16 unkBD8;
    u8 padBDA[0xC29 - 0xBDA];
    u8 unkC29;
    u8 padC2A[0xC36 - 0xC2A];
    s8 unkC36;
    u8 unkC37;
    u8 padC38[0xC94 - 0xC38];
    u32 flags;
    u8 padC98[0xCD8 - 0xC98];
    u8 slots[0xD28 - 0xCD8];
    f32 unkD28;
} TopView;

/* The two bone matrices of a model that object.h does not name yet. */
typedef struct {
    u8 pad0[0x8C4];
    Mat44 *unk8C4;
    Mat44 *unk8C8;
} BoneModel;

extern u8 D_0023BF7C;
extern s32 D_0023AB5C[];
extern PoseSource *D_006F4CA4[];
extern s32 D_0023AB58[];
extern void (*D_006D8B60[])(DrawObjFull *o);
extern u8 D_006D8B50[];
extern void (*D_006DE5C0[])(DrawObjFull *o);
extern u8 D_006DE6A8[];
extern u16 D_003065AA[];
extern f32 D_00239E34;

void accumulate_aligned_root_translation(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void build_rotated_actor_displacement_candidate_0062CA30(DrawObjFull *o);
void choose_side_step(DrawObjFull *o, s32 a);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void decrement_actor_c2e_timer(DrawObjFull *o);
void enqueue_work_pointer_with_tags2_7(DrawObjFull *o);
void flmatScale33(f32 s, f32 *m);
f32 flvecCalcLength(f32 *v);
u16 func_001ADEF0(s32 n);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_003405D0(f32 *out, f32 *v, f32 scale);
s16 func_00346C50(f32 *from, f32 *to);
void func_00577870(DrawObjFull *o, void *defs, void *ks);
s32 func_005CC280(DrawObjFull *o);
void func_00629340(DrawObjFull *o);
s32 func_006295B0(DrawObjFull *o);
void func_00629B30(DrawObjFull *o);
void func_00629C30(DrawObjFull *o);
void func_00629F70(DrawObjFull *o);
void func_0062AE20(DrawObjFull *o);
s16 heading_to_target_aligned(void *v, f32 *target);
void hide_c37_actor_and_periodically_request_state_e_under_room_owner_gate_candidate(DrawObjFull *o);
void *memset(void *p, s32 c, u32 n);
void request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(DrawObjFull *o, s32 motion);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005CC6A0(DrawObjFull *o, s32 motion);
void reset_actor_5fa_state_counters_and_seed_primary_one_wait_candidate(DrawObjFull *o);
void resolve_actor_motion_crossing_three_fixed_quads_in_scene_twenty_three_eighteen_candidate(DrawObjFull *o);
void save_actor_5fa_state_then_select_primary_one_secondary_from_previous_zero_candidate(DrawObjFull *o);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(DrawObjFull *o, s32 range, s32 a, f32 far);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(DrawObjFull *o, s32 motion, f32 start);
void tail_select_actor_5fa_primary_one_from_saved_secondary_candidate(DrawObjFull *o);
s32 Thing_PickTarget(DrawObjFull *t, s32 range);
f32 Thing_UpdateTargetDistance(DrawObjFull *o, void *target);
void Thing_UpdateTargetRelation(DrawObjFull *o, void *target);
void tick_actor_5fa_state_dependent_effect_timer_and_emit_model_channel_candidate(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Looks 150 units ahead along the actor's speed for a wall; when the path is blocked and the head is not turned a quarter or more, starts the turn motion away from the wall and returns 2, or returns 1 when the head is turned too far, or 0 when the way is clear. */
s32 start_wall_turn_motion(DrawObjFull *o, s16 *turnStep) {
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    s16 wallAngle;
    s16 diff;
    s16 speed;
    f32 len;

    len = flvecCalcLength(o->unkC0);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(&step.x, o->unkC0, 150.0f / len);
    func_003404F0(&end.x, &step.x, o->unk38);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) != 0) {
        if (o->unkBD8[0] < 0x4000 && o->unkBD8[0] > -0x4000) {
            wallAngle = func_00346C50(&normal.x, &origin.x);
            diff = func_00346C50(o->unk38, &hit.x) - wallAngle;
            speed = D_0023BF7C * 0x139;
            if (diff < 0) {
                switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 0xA, 0.0f);
                ((StepView *)o)->unk12 = (diff + 0x4000) / speed + 10;
                *turnStep = -speed;
            } else {
                switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 9, 0.0f);
                ((StepView *)o)->unk12 = (0x4000 - diff) / speed + 10;
                *turnStep = speed;
            }
            activate_actor_animation_track_banks(o);
            return 2;
        }
        return 1;
    }
    return 0;
}

/* Looks 120 units ahead along the actor's speed for a wall; when the path is blocked, sets the turn per step (positive or negative by which way the wall's normal leans) and returns how many steps the turn takes, or 0 when the way is clear. */
s16 count_obstacle_turn_steps(DrawObjFull *o, s16 *turnStep) {
    s16 steps = 0;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    s16 diff;
    s16 wallAngle;
    s16 speed;
    f32 len;

    len = flvecCalcLength(o->unkC0);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(&step.x, o->unkC0, 120.0f / len);
    func_003404F0(&end.x, &step.x, o->unk38);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) != 0) {
        wallAngle = func_00346C50(&normal.x, &origin.x);
        diff = func_00346C50(o->unk38, &hit.x) - wallAngle;
        speed = D_0023BF7C * 0x50;
        if (diff < 0) {
            steps = (diff + 0x4000) / speed + 10;
            *turnStep = -speed;
        } else {
            steps = (0x4000 - diff) / speed + 10;
            *turnStep = speed;
        }
    }
    return steps;
}

/* Chooses the next action of a 0x5FA-family actor from its target: with no target, or a target too near by the metric table, it idles in step 3 or 2; otherwise the response code decides between stepping away, closing in or waiting. Then resets its counters. */
void select_next_action_5fa(DrawObjFull *o) {
    NextView *v = (NextView *)o;
    DrawObjFull *target = (DrawObjFull *)o->unk24;
    s32 code;

    v->prevAct0 = o->act[0];
    v->prevAct1 = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    if (target == NULL || v->metric[v->metricRow][v->metricCol] < 0xFA) {
        if (!(func_001ADEF0(1) & 3)) {
            o->act[0] = 1;
            o->act[1] = 3;
        } else {
            o->act[0] = 1;
            o->act[1] = 2;
        }
    } else {
        code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(o, 0x2AA8, 0x16, 400.0f);
        switch (code) {
        case 1:
        case 2:
            if (func_001ADEF0(1) & 3) {
                o->act[0] = 1;
                o->act[1] = 2;
            } else {
                o->act[0] = 1;
                o->act[1] = 3;
            }
            break;
        case 3:
            if ((target->unkBA0 & 0x02000178) || target->act[0] == 5) {
                o->act[0] = 1;
                o->act[1] = 2;
            } else if (o->unk544 <= (s16)o->unk546 / 5) {
                o->act[0] = 2;
                o->act[1] = 0;
            }
            break;
        case 4:
            if ((target->unkBA0 & 0x02000178) || target->act[0] == 5) {
                o->act[0] = 1;
                o->act[1] = 2;
            } else {
                o->act[0] = 2;
                o->act[1] = 0;
            }
            break;
        }
    }
    reset_actor_5fa_state_counters_and_seed_primary_one_wait_candidate(o);
    v->unkC36 = 1;
}

/* The idle state of a 0x5FA-family actor: refreshes its pose copies each frame, starts the idle motion, waits for it to end and then for its timer to run out before saving the state, and while waiting looks for a target to attack. */
void tick_idle_5fa(DrawObjFull *o) {
    PoseView *v = (PoseView *)o;

    o->unk54A |= 5;
    o->unk1D8 = D_0023AB5C[0];
    v->unkC70 = *D_006F4CA4[0]->pose;
    *(Vec4f *)&o->unk1AC = v->unkC70;
    *(Vec4f *)&o->unk1BC = *(Vec4f *)&o->unk1AC;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 0);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 2) {
            if (--o->unkE < 0) {
                save_actor_5fa_state_then_select_primary_one_secondary_from_previous_zero_candidate(o);
            }
        }
        break;
    case 2:
        if (--o->unkC < 0) {
            if (Thing_PickTarget(o, 0xFA) != 0) {
                tail_select_actor_5fa_primary_one_from_saved_secondary_candidate(o);
            } else {
                o->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* A state of a 0x5FA-family actor: plays motions 0xA and 0xC, sinking 4 units a frame during the second, then a side step; when that ends it turns the actor half a turn, plays motion 5 and passes to action 3 step 6. */
void tick_sink_and_turn_5fa(DrawObjFull *o) {
    PoseView *v = (PoseView *)o;

    o->unk1D8 = D_0023AB5C[0];
    v->unkC70 = *D_006F4CA4[0]->pose;
    *(Vec4f *)&o->unk1AC = v->unkC70;
    *(Vec4f *)&o->unk1BC = *(Vec4f *)&o->unk1AC;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 0xA);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 0xC);
        }
        break;
    case 2:
        o->unk38[1] -= 4.0f;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
            choose_side_step(o, 1);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->unk92 = o->unk92 + 0x7FFF + 1;
            ((SideView *)o)->alignMode = 1;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005CC6A0(o, 5);
            activate_actor_animation_track_banks(o);
            o->act[0] = 3;
            o->act[1] = 6;
            o->act[2] = 0;
            o->act[3] = 0;
        }
        break;
    }
}

/* The main update of a 0x5FA-family actor: saves its previous position and angles, applies the pending hit response and resets its state when one fires, runs the state function of its action, moves it by its displacement, settles it against the scene quads and queues its draw work. */
void update_actor_5fa(DrawObjFull *o) {
    UpdateView *v = (UpdateView *)o;

    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    *(Angles *)o->unkA0 = *(Angles *)&o->unk90;
    o->unk54A = 0;
    v->unkBA5 = 1;
    o->unkC82 = 0;
    o->unk31[1] = 0;
    v->unkC36 = 0;
    Thing_UpdateTargetRelation(o, (void *)o->unk24);
    decrement_actor_c2e_timer(o);
    if (v->unk13F != 0 && func_005CC280(o) != 0) {
        reset_actor_5fa_state_counters_and_seed_primary_one_wait_candidate(o);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
    }
    v->unkC29 = v->alignMode;
    o->unk1D8 = D_0023AB58[0];
    v->unkC70 = *D_006F4CA4[0]->pose0;
    *(Vec4f *)&o->unk1AC = v->unkC70;
    *(Vec4f *)&o->unk1BC = *(Vec4f *)&o->unk1AC;
    D_006D8B60[o->act[0]](o);
    if (o->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(o);
    }
    resolve_actor_motion_crossing_three_fixed_quads_in_scene_twenty_three_eighteen_candidate(o);
    *(Vec3 *)v->prevPos = *(Vec3 *)o->unk38;
    if (o->unk544 <= 0) {
        v->flags |= 0x201;
    } else {
        v->flags &= ~1;
        v->flags &= ~0x200;
    }
    tick_actor_5fa_state_dependent_effect_timer_and_emit_model_channel_candidate(o);
    enqueue_work_pointer_with_tags2_7(o);
    func_00577870(o, D_006D8B50, v->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, v->unkC36);
}

/* The member of an actor that object.h does not name yet: the counter at 0xD14. */
typedef struct {
    u8 pad0[0xD14];
    u16 counter;
} CounterView;

/* Packs the actor's counter class (thresholds 300 and 700), health class (thresholds 2, 20 and 50) and status bits into one value. */
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(DrawObjFull *o);
#ifdef NON_MATCHING   /* branch layout: the original's empty first arm jumps to the status load and the health class sits in v1 where this keeps it in a1; 27 words off, original is 2 words longer */
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(DrawObjFull *o) {
    CounterView *v = (CounterView *)o;
    s32 result;
    s32 percent = 100.0f * ((f32)o->unk544 / (f32)o->unk546);

    if (v->counter < 300) {
        result = 0;
    } else if (v->counter < 700) {
        result = 1;
    } else {
        result = 2;
    }
    if (percent < 2) {
    } else if (percent < 20) {
        result += 3;
    } else if (percent < 50) {
        result += 6;
    } else {
        result += 9;
    }
    if (o->unkBA0 & 1) {
        return result | 0x10;
    }
    if (o->unkBA0 & 2) {
        result |= 0x20;
    }
    return result;
}
#endif

/* The main update of an actor that can align to surfaces: saves its previous position and angles, applies a pending hit response, runs the state function of its action, moves it by the turned root translation, and finally keeps it above the floor offset and scales its two bone matrices. */
void update_aligned_actor(DrawObjFull *o) {
    TopView *v = (TopView *)o;
    DrawObjFull *target;
    s32 r;
    s32 step;
    f32 lowest;

    v->unkD28 = v->unk170;
    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    *(Angles *)o->unkA0 = *(Angles *)&o->unk90;
    o->unk54A = 0x10;
    v->unkBA5 = 0;
    o->unkC82 = 0;
    o->unk31[1] = 0;
    v->unkC36 = 0;
    v->flags &= ~0x100;
    target = (DrawObjFull *)o->unk24;
    if (target != NULL) {
        v->unkBD4 = Thing_UpdateTargetDistance(o, target);
        v->unkBD8 = heading_to_target_aligned(o, target->unk38) - o->unk92;
    }
    decrement_actor_c2e_timer(o);
    if (v->unk13F != 0) {
        r = func_006295B0(o) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                func_00629340(o);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
        }
    }
    if (o->unk544 <= 0 || v->unkC37 != 0) {
        v->flags |= 0x301;
    } else {
        v->flags &= ~0x201;
    }
    v->unkC29 = v->alignMode;
    D_006DE5C0[o->act[0]](o);
    if (o->unkC82 == 0) {
        accumulate_aligned_root_translation(o);
    } else {
        memset(o->unkC0, 0, 0xC);
    }
    if (v->unkC37 != 0) {
        v->unk553 = 0;
    } else {
        v->unk553 = 1;
    }
    func_0062AE20(o);
    hide_c37_actor_and_periodically_request_state_e_under_room_owner_gate_candidate(o);
    if (v->alignMode == 1) {
        o->unk54A |= 4;
    }
    enqueue_work_pointer_with_tags2_7(o);
    func_00577870(o, D_006DE6A8, v->slots);
    if (v->alignMode != 0) {
        v->unkBA5 = 1;
    }
    if (o->act[0] == 1 && (o->act[1] == 2 || (u32)(o->act[1] - 6) <= 1U || (u32)(o->act[1] - 0xA) <= 1U || o->act[1] == 0x10) && o->act[2] != 0) {
        switch (v->alignMode) {
        case 0:
            func_00629C30(o);
            break;
        case 1:
            func_00629F70(o);
            break;
        }
    }
    if (o->act[1] != 0xF) {
        step = v->alignMode;
        if (step != 2) {
            if (step == 1) {
                lowest = v->unkD28 + 50.0f * o->unkB4[2];
                if (o->unk38[1] < lowest) {
                    o->unk38[1] = lowest;
                }
            }
            func_00629B30(o);
        }
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, v->unkC36);
    if (D_003065AA[0] != 6 && o->unk544 > 0 && v->unkBBA == 0) {
        flmatScale33(D_00239E34, (f32 *)((BoneModel *)o->model)->unk8C4 + 0x40 / 4);
        flmatScale33(D_00239E34, (f32 *)((BoneModel *)o->model)->unk8C8 + 0x40 / 4);
    }
}

/* The velocity members of an actor that object.h does not name yet: the vector at 0xC0 and the one at 0xD0C. */
typedef struct {
    u8 pad0[0xC0];
    f32 vel[3];
    u8 padCC[0xD0C - 0xCC];
    f32 aux[3];
} VelView;

s32 Coll_IsBlockedOnGrid0(f32 *from, f32 *to, s32 mask, s32 flags, s32 *hit);

/* Probes a wall along the actor's travel direction scaled to the given length: returns 1 when the segment from its position is blocked, else 0. */
s32 test_filtered_segment_along_selected_actor_displacement_length_candidate(DrawObjFull *o, f32 length) {
    VelView *v = (VelView *)o;
    Vec3 end;
    Vec3 dir;
    s32 hit;
    f32 len;

    if (length == 0.0f) {
        return 0;
    }
    if (o->act[0] == 2 && o->act[1] == 0 && o->act[2] == 5) {
        dir.x = v->aux[0];
        dir.y = 0.0f;
        dir.z = v->aux[2];
    } else if (o->act[0] == 3 && o->act[1] == 5 && o->act[2] == 1) {
        dir.x = v->vel[0];
        dir.y = 0.0f;
        dir.z = v->vel[2];
    } else {
        dir = *(Vec3 *)v->vel;
    }
    len = flvecCalcLength(&dir.x);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(&dir.x, &dir.x, length / len);
    func_003404F0(&end.x, &dir.x, o->unk38);
    return Coll_IsBlockedOnGrid0(o->unk38, &end.x, 0x20FFFF, 0, &hit) != 0;
}
