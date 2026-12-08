/* GAME.BIN: secondary-actor motion ticks (60bd20 and 61c3e0 handler groups) and their health follow-ups. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "gamedecl.h"

void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);
void select_actor_60bd20_secondary_specific_health_exit_candidate(Thing *t);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void route_actor_61c3e0_health_or_motion_completion_candidate(Thing *t);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void select_health_or_counter_reaction_transition_candidate(Thing *t);
void switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(Thing *t, s32 motion, f32 start);
void choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(Thing *t);
void route_actor_61c3e0_secondary_zero_or_four_by_health_candidate(Thing *t);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);

/* Starts motion 0x11, then hands the actor on to its health-based exit when the animation ends. */
void tick_actor_60bd20_primary_four_secondary(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0x11);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_60bd20_secondary_specific_health_exit_candidate(t);
        }
        break;
    }
}

/* Starts motion 0x22, then routes the actor by its health when the animation ends. */
void tick_actor_61c3e0_primary_three_motion22(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_61c3e0_health_or_motion_completion_candidate(t);
        }
        break;
    }
}

/* Starts motion 0x20, then picks a health or counter reaction when the animation ends. */
void tick_actor_primary_three_secondary_two(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x20, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_or_counter_reaction_transition_candidate(t);
        }
        break;
    }
}

/* Starts idle motion 9, then chooses the actor's next attack, approach or wait when the animation ends. */
void tick_idle_motion_nine(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 9, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        }
        break;
    }
}

/* Starts motion 0x2D, then routes the actor to substate 0 or 4 by its health when the animation ends. */
void tick_actor_61c3e0_primary_four_motion2d(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x2D, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_61c3e0_secondary_zero_or_four_by_health_candidate(t);
        }
        break;
    }
}

/* Moves the actor to one of four substates of primary state 4, by whether its health is gone and whether it was in
   substate 0 or 4. */
void route_actor_61c3e0_secondary_zero_or_four_by_health_candidate(Thing *t) {
    if (t->hp <= 0) {
        if (t->act[1] == 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 2);
        } else if (t->act[1] == 4) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 6);
        }
    } else {
        if (t->act[1] == 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 3);
        } else if (t->act[1] == 4) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 7);
        }
    }
}

extern void (*D_006DCE20[])(Thing *t);

#ifdef VERSION_F2
extern void (*jtbl_0074E600[])(Thing *t);
#endif
/* Runs the handler D_006DCE20 holds for t's kind. */
void dispatch_actor_snapshot_terminal(Thing *t) {
#ifdef VERSION_F2
    jtbl_0074E600[t->kind](t);
#else
    D_006DCE20[t->kind](t);
#endif
}

typedef struct Rec40 {
    struct Rec40 *next; /* 0x00 */
    struct Rec40 *prev; /* 0x04 */
    u8 pad[0x38];
} Rec40;

typedef struct Rec1F0 {
    u8 pad0[6];
    u8 index;
    u8 pad7[0x1C - 7];
    struct Rec1F0 *next;
    struct Rec1F0 *prev;
    u8 pad24[0x1F0 - 0x24];
} Rec1F0;

extern s16 D_0023BD98;      /* how many 0x40-byte records are free */
extern Rec40 *D_0023BD9C;   /* the list's back */
extern Rec40 *D_0023BDA0;   /* its front */
extern Rec40 *D_00386750[]; /* the free ones */
extern s16 D_0023BDA4;      /* how many 0x1F0-byte records are free */
extern Rec1F0 *D_0023BDA8;
extern Rec1F0 *D_0023BDAC;
extern Rec1F0 *D_00386850[];
extern Rec1F0 D_003BD5B0[];

/* A new (cleared) 0x40-byte record: with at 0 it becomes D_0023BDA0 (the front the releasing function starts from),
   otherwise D_0023BD9C (the back); NULL when none is free. */
Rec40 *func_005A97C0(s32 at) {
    Rec40 *a;

    if (D_0023BD98 == 0) {
        return NULL;
    }
    D_0023BD98--;
    a = D_00386750[D_0023BD98];
    memset(a, 0, sizeof(Rec40));
    if (D_0023BDA0 == NULL) {
        D_0023BD9C = a;
        D_0023BDA0 = a;
        a->prev = NULL;
        a->next = NULL;
    } else if (at == 0) {
        a->next = D_0023BDA0;
        a->prev = NULL;
        D_0023BDA0->prev = a;
        D_0023BDA0 = a;
    } else {
        a->next = NULL;
        a->prev = D_0023BD9C;
        D_0023BD9C->next = a;
        D_0023BD9C = a;
    }
    return a;
}

/* A new (cleared) 0x1F0-byte record with its index, put first in the list (last when last is 0); NULL when none is free. */
Rec1F0 *func_00551E30(s32 last) {
    Rec1F0 *t;

    if (D_0023BDA4 == 0) {
        return NULL;
    }
    D_0023BDA4--;
    t = D_00386850[D_0023BDA4];
    memset(t, 0, sizeof(Rec1F0));
    t->index = (u32)((u8 *)t - (u8 *)D_003BD5B0) / sizeof(Rec1F0);
    if (D_0023BDAC == NULL) {
        D_0023BDA8 = t;
        D_0023BDAC = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = D_0023BDAC;
        t->prev = NULL;
        D_0023BDAC->prev = t;
        D_0023BDAC = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDA8;
        D_0023BDA8->next = t;
        D_0023BDA8 = t;
    }
    return t;
}

/* Moves a character by its velocity (0x4E4, in its own frame: through its rotation and its x/z scale, times its speed factor);
   the same as build_rotated_actor_displacement_candidate_0062CA30 with the rotation's second angle at 0x96. */
void apply_local_motion_offset_through_actor(DrawObjFull *o) {
    f32 v[4];
    f32 m[16];
    f32 s[16];

    flmatInit(m);
    func_00340310(o->unk90, o->unk96, o->unk94, (Mat44 *)m);
    if (!(o->unk54A & 8)) {
        flmatMakeScale(o->unkB4[0], 1.0f, o->unkB4[2], s);
        flmatMul2(m, s);
    }
    o->unk54A &= ~8;
    flvecApplyMat33(v, (f32 *)o->unk4E4, m);
    v[0] *= o->unkF0;
    v[1] *= o->unkF0;
    v[2] *= o->unkF0;
    o->unk38[0] += v[0];
    o->unk38[1] += v[1];
    o->unk38[2] += v[2];
}

extern void (*D_006DC970[])(Thing *t);
extern void (*D_006DCB00[])(Thing *t);
extern void (*D_006DCC90[])(Thing *t);

/* Runs the handler D_006DC970 holds for t's kind. */
void dispatch_actor_snapshot_pose_application(Thing *t) {
    D_006DC970[t->kind](t);
}

/* Empty function. */
void func_0060F220(void) {
}

/* Runs the handler D_006DCB00 holds for t's kind. */
void dispatch_actor_snapshot_room_interaction(Thing *t) {
    D_006DCB00[t->kind](t);
}

/* Returns 0. */
s32 func_0060F250(void) {
    return 0;
}

/* Runs the handler D_006DCC90 holds for t's kind. */
void dispatch_actor_snapshot_response_packet(Thing *t) {
    D_006DCC90[t->kind](t);
}

/* Empty function. */
void func_0060F280(void) {
}

f32 read_category_resource_float_at_bba_index(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
void func_005A3390(Thing *t);
void push_shape_contacts_outside_sliding_model_xz_rectangle_candidate(Thing *t);
/* The six phase handlers, copied to a local array by the original (D_006D5FF0 is the data the compiler made for its initialiser). */
typedef struct {
    void (*f[6])(Thing *t);
} Phase6;
extern Phase6 D_006D5FF0;
extern void (*D_006DAD20[])(Thing *t);
extern void (*D_006D7490[])(Thing *t);
extern void (*D_0023A938[2])(Thing *t);
extern void (*D_006D8130[])(Thing *t);
extern void (*D_006D8150[])(Thing *t);
extern void (*D_006DAD08[])(Thing *t);
extern u8 D_0071A075[];

/* Runs the handler for the actor's current phase, then pushes its contacts out of the sliding model's rectangle. */
void dispatch_six_sliding_motion_phases(Thing *t) {
    Phase6 phases = D_006D5FF0; /* match: a struct copy of the table stands for the original's local array initialiser */

    phases.f[t->act[1]](t);
    push_shape_contacts_outside_sliding_model_xz_rectangle_candidate(t);
}

/* Shows the actor on its first frame and runs the handler for its current phase. */
void func_005DCA20(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DAD20[t->act[1]](t);
}

/* Runs the target-chosen behaviour when the actor finds a target, otherwise the handler for its current phase. */
void select_targeted_category_nine_behavior(Thing *t) {
    if (t->unkCE6 == 0 && Thing_PickTarget(t, 0xFA) != 0) {
        func_005A3390(t);
    } else {
        D_006D7490[t->act[1]](t);
    }
}

/* On its first frame shows the actor in white at its resource scale, then runs the handler for its current phase. */
void dispatch_variant_f_primary_two(Thing *t) {
    f32 s;

    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = read_category_resource_float_at_bba_index(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    D_0023A938[t->act[1]](t);
}

/* Sets the actor's opacity to full, shows it in white at its resource scale on its first frame, and runs the
   handler for its current phase. */
void dispatch_variant_f_terminal_action_four(Thing *t) {
    f32 s;

    t->unk32 = 0xFF;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = read_category_resource_float_at_bba_index(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    D_006D8130[t->act[1]](t);
}

/* Sets the actor's opacity to full and a persistent flag, sets white and its resource scale on its first frame,
   and runs the handler for its current phase. */
void dispatch_variant_f_persistent_hidden(Thing *t) {
    f32 s;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x100;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = read_category_resource_float_at_bba_index(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    D_006D8150[t->act[1]](t);
}

/* Marks the actor's set, shows it on its first frame at its resource scale, and runs the handler for its current
   phase. */
void dispatch_actor_60bd20_primary_three(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DAD08[t->act[1]](t);
}

void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(Thing *t);
void enter_variant_f_resource_seek(Thing *t);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 test_selected_control_lock_byte_or_player_BA0_mask80000_candidate(void);
extern void (*D_006DACD0[])(Thing *t);
extern void (*D_006D8100[])(Thing *t);
extern void (*D_006DD850[])(DrawObjFull *o);
extern void (*D_006D5E70[])(u8 *o, DrawObjFull *p);
extern DrawObjFull D_00476DD0[];
extern u8 D_0048C019[];


/* Updates the actor's contact, looks for a target in phases 4 to 7, shows it on its first frame, and runs the
   handler for its current phase. */
void dispatch_actor_60bd20_primary_one_target(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0xB);
    if (t->act[1] >= 4 && t->act[1] < 8) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DACD0[t->act[1]](t);
}

/* Updates the actor's contact, looks for a target in phases 3 to 6, shows it in white on its first frame, runs the
   handler for its current phase, then seeks its resource. */
void dispatch_variant_f_primary_one(Thing *t) {
    f32 s;

    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 4);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        s = read_category_resource_float_at_bba_index(t);
        t->scale[2] = s;
        t->scale[1] = s;
        t->scale[0] = s;
    }
    D_006D8100[t->act[1]](t);
    enter_variant_f_resource_seek(t);
}

/* Sets the actor's control flags, flags a locally controlled actor on its first frame, and runs the handler for
   its current phase. */
void actor_action_five_secondary_dispatch(DrawObjFull *o) {
    o->unkBA0 |= 0x20000;
    o->unkBA0 |= 0x2000000;
    o->unkBD0 = 0;
    o->unkBA0 |= 0x200;
    o->unk54A |= 0x4000;
    if (o->act[2] == 0) {
        o->unkBA4 |= 0x400000;
        if (is_locally_controlled_actor(o) == 1) {
            FIELD(o, u8, 0xFAA) = 0;
        }
    }
    D_006DD850[o->act[1]](o);
}

#ifdef VERSION_F2
s32 func_0058EBD0(void);
#endif
/* Ends the pose request task early when the control lock is set, then runs the handler for the task's current
   state. */
void dispatch_actor_pose_request_task(u8 *o) {
    DrawObjFull *p = &D_00476DD0[o[0x100]];

#ifdef VERSION_F2
    if (func_0058EBD0()) {
#else
    if (test_selected_control_lock_byte_or_player_BA0_mask80000_candidate()) {
#endif
        o[4] = 2;
        *(s16 *)(o + 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    }
    D_006D5E70[(s8)o[4]](o, p);
}

void func_0055F430(Thing *t);
s32 refresh_scene1_room12_forward_proxy_selection_and_latched_scenario_bit_admission(Thing *t);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
extern void (*D_006DE5E0[])(Thing *t);
extern void (*D_006DA8C0[])(Thing *t);
extern void (*D_006D5B70[])(Thing *t);
typedef struct {
    u8 pad0[2];
    u8 type;
    u8 kind;
} SceneRec;
extern SceneRec *D_0023BF98;
extern SceneRec *D_0023BE58;


/* Updates the actor's contact, looks for a target in phases 4 to 8, shows it on its first frame, and runs the
   handler for its current phase. */
void dispatch_actor_655d40_substates(Thing *t) {
    if (t->unkC37 == 0) {
        func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x19);
        if (t->act[1] >= 4 && t->act[1] < 9) {
            Thing_PickTarget(t, 0xFA);
        }
        refresh_scene1_room12_forward_proxy_selection_and_latched_scenario_bit_admission(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DE5E0[t->act[1]](t);
}

/* Updates the actor's contact, looks for a target in phases 4 to 12, shows it on its first frame, runs the handler
   for its current phase and counts down its effect timer in phases 0 to 3. */
void dispatch_actor_6055e0_primary_one_cached(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x11);
    if (t->act[1] >= 4 && t->act[1] < 13) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DA8C0[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 4) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC37);
    }
}

/* When the current scene record is a type 2, kind 0x13 record, sets the actor's flags and runs the handler for its
   current action. */
void func_0055EAB0(Thing *t) {
    SceneRec *p;

    if ((D_0023BE58 = D_0023BF98) != NULL) {
        p = D_0023BE58;
        if (p->type == 2 && p->kind == 0x13) {
            if (t->unk4 == 0) {
                t->unkC94 |= 4;
            }
            t->unkC94 |= 0x100;
            t->unk54A = 0x17;
            t->unkBA5 = 1;
            t->unkC36 = 0;
            t->unkC94 |= 0x201;
            D_006D5B70[t->act[0]](t);
            func_0055F430(t);
        }
    }
}

extern void (*D_006DBBC0[])(Thing *t);

/* Updates the actor's contact, looks for a target in phases 4 to 14, shows it on its first frame, runs the handler
   for its current phase and counts down its effect timer in phases 0 to 2 and 13. */
void dispatch_actor_61c3e0_primary_one(Thing *t) {
    f32 d;
    s32 a;
    s32 k;

    if (t->unkBA3 == 2) {
        d = 200.0f + FIELD(t, f32, 0xD28);
        a = 0xFFFF;
    } else {
        d = t->unkBD0;
        a = t->unkC8C;
    }
    func_00604750(t, t->unkBCC, a, d, 0x10);
    if (t->act[1] >= 4 && t->act[1] < 15) {
        Thing_PickTarget(t, 0xFA);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DBBC0[t->act[1]](t);
    k = t->act[1];
    if ((k >= 0 && k <= 2) || k == 0xD) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC37);
    }
}

s16 func_00603480(void);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
void tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(Thing *t);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 act, s32 step);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);

/* Starts a motion chosen by the actor's substate argument, then picks its next move from health, counters or
   target when the animation ends. */
void tick_actor_60bd20_primary_three(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, t->act[3] + 9);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_60bd20_health_counter_recovery_or_target_decision_candidate(t);
        }
        break;
    }
}

/* Starts motion 0x18, then runs the actor's idle animation, its delayed reaction to a target and its effect timer. */
void tick_actor_60f710_secondary_ten_motion18(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x18);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(t);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC38);
        break;
    }
}

/* Starts motion 0x12, then returns the actor to primary state 1 when the animation ends. */
void tick_actor_6055e0_secondary_two_motion18(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x12, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, t->act[3]);
        }
        break;
    }
}

/* Starts motion 4, then chooses the actor's next action when the animation ends. */
void tick_actor_6055e0_secondary_three(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 4, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        }
        break;
    }
}

/* Sends the actor to a dying or knocked-down state when its health is gone or its counter is high, otherwise to a
   recovery state. */
void select_health_or_counter_reaction_transition_candidate(Thing *t) {
    if (t->hp <= 0 || t->unkC2E >= 0x3E8) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        if (t->act[1] == 2) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 3, 3);
        } else if (t->act[1] == 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 4, 3);
        }
    } else {
        save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, 5);
    }
}

void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t);
void choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(Thing *t);
u8 refresh_related_target_and_resource_choice_then_return_either_success_candidate(Thing *t);
void switch_secondary_actor_to_target_policy_or_substate_seven_candidate(Thing *t);

/* Marks the actor and starts motion 0x29, then takes the health-based exit when the animation ends. */
void tick_actor_primary_four_secondary_three(Thing *t) {
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x29, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

/* Marks the actor and starts motion 0x2A, then takes the health-based exit when the animation ends. */
void tick_actor_primary_four_secondary_four(Thing *t) {
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x2A, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

/* Starts motion 0x23, then sends the actor to primary state 4, substate 0 when the animation ends. */
void tick_actor_61c3e0_primary_three_motion23(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x23, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 0);
        }
        break;
    }
}

/* Starts idle motion 1, then chooses the actor's next idle substate when the animation ends or a related target
   appears. */
void tick_idle_motion_one_then_choose_next(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 1, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
        } else if (refresh_related_target_and_resource_choice_then_return_either_success_candidate(t)) {
            switch_secondary_actor_to_target_policy_or_substate_seven_candidate(t);
        }
        break;
    }
}

void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);

/* While the actor has a target, starts motion 0xB, then chooses its next action when the animation ends. */
void tick_actor_6055e0_secondary_eight_motion(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0xB, 0.0f);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            }
            break;
        }
    }
}

void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(Thing *t, void *pos, s32 limit);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t);
extern Vec3 D_006F4DC4[];

/* Starts a movement motion and returns the actor to primary state 1 when the animation ends. */
void tick_actor_6055e0_secondary_six_motion_d(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(0xD, 0xB), 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1].x) > 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, t->act[3]);
        }
        break;
    }
}

/* Starts motion 2 while keeping the actor's chase goal on its target, and keeps it up each frame. */
void tick_actor_60f710_secondary_five_motion2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 2);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(t, (u8 *)t + 0xC44, 0x200);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC38);
        break;
    }
}

/* Starts motion 6, then chooses the actor's next target action when the animation ends. */
void tick_actor_60f710_secondary_nine_motion6(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 6);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC38);
        break;
    }
}

void choose_actor_60bd20_target_approach_or_contact_state_candidate(Thing *t);
extern u8 D_00386310[];
extern u8 D_0023BF7C;

/* Starts idle motion 4 and turns the actor by a fixed random amount each frame, then chooses its next move when
   the animation ends. */
void rotate_idle_motion_four(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 4, 0.0f);
        activate_actor_animation_track_banks(t);
        FIELD(t, s16, 0x9A) = D_0023BF7C * 0x111;
        break;
    case 1:
        t->rot[1] = t->rot[1] + FIELD(t, s16, 0x9A);
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        }
        break;
    }
}

/* Starts motion 0x21, then sends the actor to its next state when the animation ends. */
void tick_actor_primary_three_secondary_three(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x21, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->rot[0] != 0) {
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 3, 5);
            } else {
                select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
            }
        }
        break;
    }
}

/* Starts motion 0x12 and clears the actor's counters, then chooses its approach or contact state when the
   animation ends. */
void tick_actor_60bd20_primary_four_resume(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0x12);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        D_0071A075[t->set * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        }
        break;
    }
}

void Thing_TurnBy(Thing *t, s32 a, s32 limit);
void pick_random_step(Thing *t);
s16 Thing_GetPlayerBackAngle(Thing *t, s32 a);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Thing *t, s32 act, s32 step);

/* Starts motion 0x14, turns the actor toward its target while it is close, then chooses its next move when the
   animation ends. */
void tick_actor_60f710_primary_two_secondary(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0x115) = FIELD(t, u8, 0x115) & 0xFE;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x14);
        break;
    case 1:
        if (t->layers[0].unk0 <= 128.0f) {
            Thing_TurnBy(t, t->unkBD8, 0x200);
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            FIELD(t, u8, 0x115) = FIELD(t, u8, 0x115) | 1;
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        break;
    }
}

/* Plays motion 0, counts down its wait, picks a random step when the wait runs out and reacts to a target. */
void tick_actor_60bd20_secondary_one_motion0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            s16 n = t->unkE - 1;

            t->unkE = n;
            if (n < 0) {
                pick_random_step(t);
            }
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        }
        break;
    }
}

/* Starts the recoil motion, turns the actor away from the player that hit it, then picks its next state from its
   health when the animation ends. */
void tick_actor_60bd20_primary_three_recoil(Thing *t) {
    Thing *ref = FIELD(t, Thing *, 0x11C);

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0xC);
        if (ref != NULL) {
            t->rot[1] = Thing_GetPlayerBackAngle(t, (s8)ref->kind);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 0);
            } else {
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 3);
            }
        }
        break;
    }
}

void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 act, s32 step);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t);
void select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(Thing *t, s32 a);

/* Starts motion 0xF, turns the actor around and clears its counters, then returns it to primary state 1 when the
   animation ends. */
void tick_actor_60bd20_primary_four_flags(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0xF);
        t->rot[1] = t->rot[1] - 0x8000;
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        D_0071A075[t->set * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 1, 4);
        }
        break;
    }
}

/* Starts motion 0xA or 0xB, then sends the actor to a dying or recovery state by its health when the animation
   ends. */
void tick_actor_60f710_primary_three(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, FIELD(t, s16, 0x10) == 1 ? 0xA : 0xB);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 0);
            } else {
                set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(t);
            }
        }
        break;
    }
}

/* Starts motion 2, counts down the actor's wait, then chooses its next action. */
void tick_actor_6055e0_secondary_ten_motion2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            s16 n = t->unkE - 1;

            t->unkE = n;
            if (n <= 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else if (t->unkBD8 > 0x4000 || t->unkBD8 < -0x4000) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            }
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 1);
}

/* A thing's byte at 0xC38 (the item found nearest by its last pick-up search). */
typedef struct {
    u8 pad[0xC38];
    u8 unkC38;
} ThingC38;
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void remove_type3200_and_route_operation_four_candidate(u8 a);
s32 is_idle(void);
u8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(Thing *t);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);

/* Starts motion 3, counts down the actor's wait, then chooses its next action. */
void tick_actor_6055e0_secondary_eleven(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 3, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            s16 n = t->unkE - 1;

            t->unkE = n;
            if (n <= 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else if (t->unkBD8 > 0x4000 || t->unkBD8 < -0x4000) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            }
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 1);
}

/* Starts motion 0x25, finds the nearest pickup, and removes it or routes the actor on. */
void func_0059C560(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x25, 0.0f);
        /* match: the first access written as an integer address, so the later read does not share its address */
        *(u8 *)((s32)t + 0xC38) = ItemObj_FindNearestPickup(t->pos, (f32 *)((u8 *)t + 0xD00));
        remove_type3200_and_route_operation_four_candidate(((ThingC38 *)t)->unkC38);
        if (is_idle() == 1) {
            t->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(t);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_secondary_actor_idle_substate_from_cached_route_and_random_nibble_candidate(t);
        }
        break;
    }
}

/* Starts motion 0, counts down the actor's wait, then chooses its next target action or turn. */
void func_005B5380(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1: {
        s16 n = t->unkE - 1;

        t->unkE = n;
        if (n < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
    }
}

s32 S16_ClampAbs(s16 v, s16 lim);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
extern f32 D_00239DFC;

/* Starts motion 3, turns the actor toward its target each frame, and chooses its approach or contact state when
   the wait runs out or it faces the target. */
void func_005DB710(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 3);
        activate_actor_animation_track_banks(t);
        break;
    case 1: {
        s16 n = t->unkE - 1;

        t->unkE = n;
        if (n < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->unkBD8, t->unkBDA);
        }
        tick_actor_animation_tracks_candidate(t, D_00239DFC);
        break;
    }
    }
}

/* Starts motion 3, counts down the actor's wait, and chooses its approach or contact state when the wait runs out
   or the target is close. */
void func_005DB530(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 3);
        activate_actor_animation_track_banks(t);
        break;
    case 1: {
        s16 n = t->unkE - 1;

        t->unkE = n;
        if (n < 0) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        } else if (t->unkBD4 < 150.0f) {
            choose_actor_60bd20_target_approach_or_contact_state_candidate(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->unkBD8, t->unkBDA);
        }
        tick_actor_animation_tracks_candidate(t, D_00239DFC);
        break;
    }
    }
}

/* Starts motion 7 and runs the actor's idle animation, picking an idle variant when it becomes active. */
void func_005ED1A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (t->unkBA3 == 2) {
            select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1].x);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t);

/* Starts motion 7, counts down the actor's wait while turning it away from its target, then chooses its next
   action. */
void func_005EC6A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1: {
        s16 n = t->unkE - 1;

        t->unkE = n;
        if (n < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        } else {
            t->rot[1] = t->rot[1] + S16_ClampAbs(t->unkBD8 + 0x8000, t->unkBDC);
            steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1].x);
        break;
    }
    }
}

/* Starts motion 7, then picks the actor's base state when the animation ends, or reacts to a target. */
void run_actor_motion7(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 7);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 type, void *msg, s32 a, s32 b);
extern u8 D_0071A000[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
void ItemSlot_SetItem(ItemSlot *e, s16 id);
void Char_SaveStart(DrawObjFull *o);

/* In an online session, sends a type 0x49 event about a record to the other players, unless the record is flagged. */
void send_type49_record_event_with_ff_payload_candidate(u8 *rec) {
    if (is_session_submode_1_or_2()) {
        if (rec[0x2B] == 1) {
            return;
        }
        D_0071A000[0] = 0x49;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec[0];
        D_0071A004[0] = 0xFF;
        func_001AF000(8, D_0071A000, 0, 4);
    }
}

/* Changes an active item slot's item to one of three replacement items by the slot's kind; returns 1 when it did,
   0 when it did not. */
s32 remap_active_resource_content_zero_one_b(u8 id) {
    ItemSlot *e = &D_003967D0[id];
    s16 item;

    if (e->active == 0) {
        return 0;
    }
    if (e->unk6 == 0) {
        item = 0x1C5;
    } else if (e->unk6 == 1) {
        item = 0x1C8;
    } else if (e->unk6 == 0xB) {
        item = 0x1C6;
    } else {
        return 0;
    }
    ItemSlot_SetItem(e, item);
    return 1;
}

/* Puts the actor in action 1 with substate 0x8C when it was in one of 0x88 to 0x8B and substate 0x8D otherwise,
   and saves its start state. */
void set_actor_secondary8c_or8d(DrawObjFull *o) {
    switch (o->act[1]) {
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
        o->act[0] = 1;
        o->act[1] = 0x8C;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 0x8D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

extern u8 D_0047F4D0[];

/* Tells whether another active actor is in action 1, substate 0xC5 or 0xC8, unless the record is in state 0xA. */
s32 test_other_active_actor_for_primary1_substate_c5_or_c8_candidate(u8 *rec, DrawObjFull *self) {
    DrawObjFull *p;

    if (FIELD(rec, s32, 0x60) != 0xA) {
        for (p = D_00476DD0; p < (DrawObjFull *)D_0047F4D0; p++) {
            if (p == self) {
                continue;
            }
            if (p->active != 0 && p->act[0] == 1 && (p->act[1] == 0xC5 || p->act[1] == 0xC8)) {
                return 1;
            }
        }
    }
    return 0;
}

typedef struct {
    s16 v[4];
} Rot4;

/* Puts the actor back at its saved position and facing, clears its tilt and its motion vector. */
void restore_actor_saved_transform(Thing *t) {
    *(Vec3 *)t->pos = *(Vec3 *)((u8 *)t + 0xABC);
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->rot[0] = 0;
    t->rot[1] = FIELD(t, s32, 0xAC8);
    t->rot[2] = 0;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    FIELD(t, s16, VER(0x548, 0x544)) = FIELD(t, s16, VER(0x548, 0x544)) & -2;
    FIELD(t, s32, VER(0xB90, 0xBA8)) = 0;
    t->unk4E4[0] = 0.0f;
    t->unk4E4[1] = 0.0f;
    t->unk4E4[2] = 0.0f;
}

/* A character's heading (0x92), the heading it snaps back to (0xBCE) and its control bits (0xF80). */
typedef struct {
    u8 pad0[0x92];
    s16 yaw;
    u8 pad94[0xBCE - 0x94];
    s16 savedYaw;
    u8 padBD0[0xF80 - 0xBD0];
    u32 ctrl;
} YawView;

/* Turns the actor's yaw by the left and right controls, snapping it to its saved yaw when it comes close to it. */
s32 turn_actor_yaw_from_f80_and_snap(YawView *o) {
    if (o->ctrl & 8) {
        o->yaw -= 0x800;
    }
    if (o->ctrl & 4) {
        o->yaw += 0x800;
    }
    if (flAbs((f32)(o->savedYaw - o->yaw)) < 2048.0f) {
        o->yaw = o->savedYaw;
    }
    return 0;
}

extern void (*D_006DACF8[])(Thing *t);

/* Shows the actor on its first frame at its resource scale and runs the handler for its current phase. */
void func_005DB980(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->scale[1] = read_category_resource_float_at_bba_index(t);
    }
    D_006DACF8[t->act[1]](t);
}

/* match: one more (unused) integer parameter than the callee's definition, so the call leaves a2 = 0 as the original does */
void func_005A3160(Thing *t, s32 motion, s32 unused, f32 start, f32 blend);
extern s16 D_0023A8D8[4];
extern s16 D_006D6434[];

/* Sets the actor's wait to a random one of four lengths, scaled by the frame rate, and re-aims it when its room
   differs. */
void func_005A2730(Thing *t) {
    u16 r = func_001ADEF0(1);

    t->unkE = D_0023A8D8[r & 3];
    t->unkE /= D_0023BF7C;
    if (D_006D6434[0] != FIELD(t, u16, 0x1F2)) {
        func_005A3160(t, 0, 0, 0.0f, 10.0f);
    }
}

/* Puts the actor in action 3 and picks its first substate from the given kind and whether it has a flag set. */
void func_005B4530(Thing *t, u8 k) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (k) {
    case 0:
        if (t->unkBA5 != 0) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->unkBA5 != 0) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->unkBA5 != 0) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
}

void spawn_fade_effect51(s32 a, s32 id);
void Job_Clear(void *j);

typedef struct {
    u8 pad0[4];
    s8 state;
    u8 pad5[0x6C - 5];
    s32 unk6C;
    s32 unk70;
} EventJob;

/* For two event ids, starts the matching fade effect and then clears the job. */
void route_two_event_ids(EventJob *j) {
    switch (j->state) { /* match: a one-case switch gives the original's branch over the return */
    case 0:
        if (j->unk70 == 0x2F) {
            spawn_fade_effect51(1, 0x12D);
        }
        if (j->unk70 == 0x29) {
            if (j->unk6C == 0) {
                spawn_fade_effect51(0, 0x130);
            }
            if (j->unk6C == 1) {
                spawn_fade_effect51(2, 0x131);
            }
        }
        Job_Clear(j);
        break;
    }
}

void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s32 motion, f32 start, f32 blend);

/* Starts the category motion for the actor's current action (0x2C, 0x30 or 0) on all animation tracks. */
void initialize_actor_61c3e0_motion(Thing *t) {
    f32 z = 0.0f;

    if (t->act[0] == 4) {
        if (t->act[1] == 3) {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x2C, z, z);
        } else {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x30, z, z);
        }
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, z, z);
    }
    activate_actor_animation_track_banks(t);
}

/* Seeds the actor's phase byte: a random bit for action 1, substate 2, or two packed values for action 2, substate
   1. */
void initialize_variant_f_turn_or_effect_nibble_phase_byte_candidate(Thing *t) {
    u16 r;

    if (t->act[0] == 1 && t->act[1] == 2) {
        r = func_001ADEF0(1);
        t->act[3] = r & 1;
    } else if (t->act[0] == 2 && t->act[1] == 1) {
        t->act[3] = ((FIELD(t, u8, VER(0xD0C, 0xD24)) & 0xF) << 4) | (FIELD(t, u8, VER(0xD0D, 0xD25)) & 0xF);
    }
}

extern u8 D_0071A074[];

/* Starts the direction-based collapse motions (0xF and 0x10), clears the actor's counters, then runs the rest of
   its collapse. */
void tick_actor_60f710_primary_four_direction(Thing *t) {
    t->unkC94 |= 1;
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0xF);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x10);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 0);
        }
        break;
    }
}

/* Starts the collapse motions 0xE and 0x11, clears the actor's counters, then runs the rest of its collapse. */
void tick_actor_60f710_primary_four_motion(Thing *t) {
    t->unkC94 |= 1;
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0xE);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x11);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 0);
        }
        break;
    }
}

/* Starts motion 0x1D, then sends the actor to its next state when the animation ends. */
void tick_actor_60f710_primary_three_variant(Thing *t) {
    t->unkC94 |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1D);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (D_0071A074[t->set * 0x60] == 1) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 4);
            } else {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 2);
            }
        }
        break;
    }
}


/* When the actor has a reference actor, starts motion 0x1F facing away from the player and runs it to its end. */
void tick_actor_primary_three_secondary_one(Thing *t) {
    Thing *ref = FIELD(t, Thing *, 0x11C);

    if (ref != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x1F, 0.0f);
            t->rot[1] = Thing_GetPlayerBackAngle(t, (s8)ref->kind);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                if (t->rot[0] != 0) {
                    save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 3, 5);
                } else {
                    select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
                }
            }
            break;
        }
    }
}

/* Puts the actor in action 3 and picks its substate from its flag and kind. */
s32 select_actor_60f710_primary_three_soft(Thing *t) {
    s32 r;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    r = 0;
    if (t->unkBA5 != 0) {
        t->act[1] = 3;
    } else {
        switch (FIELD(t, u8, 0x140)) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            if (FIELD(t, u8, 0xB1F) == 0) {
                t->unkBA3 = 2;
            } else {
                t->unkBA3 = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Puts the actor in action 4 and picks its substate from its health and its saved state. */
void select_actor_60f710_primary_four_health(Thing *t) {
    t->act[0] = 4;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA3 == 1) {
        if (t->hp <= 0) {
            if (D_0071A074[t->set * 0x60] == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 2;
            }
        } else {
            t->act[1] = 3;
        }
    } else {
        if (t->hp <= 0) {
            if (D_0071A074[t->set * 0x60] == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 0;
            }
        } else {
            t->act[1] = 1;
        }
    }
}

void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);

/* Sets a wait and starts one of two idle motions at random. */
void initialize_actor_60f710_idle_motion(Thing *t) {
    u16 r;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        r = func_001ADEF0(1);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, (r & 1) ? 0 : 0x18);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(t);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC38);
        break;
    }
}

/* Saves the actor's previous state and moves it to action 1, picking idle or roaming at random (seven chances in
   ten for idle). */
void choose_actor_6055e0_primary_one_idle_or_roam_by_rng_candidate(Thing *t) {
    u16 r;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    r = func_001ADEF0(1);
    if ((u32)(r % 10) < 7) {
        t->unkBA0 = 0;
        if (t->act[1] == 1) {
            t->act[2] = 5;
        }
    } else {
        t->unkBA0 = 1;
    }
    t->act[1] = t->unkBA0;
    clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
    t->unkC36 = 1;
}

/* Starts the secondary actor's first motion for its current action and substate. */
void select_secondary_actor_initial_motion(Thing *t) {
    if (t->act[0] == 4) {
        switch (t->act[1]) {
        case 0:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x1F, 0.0f);
            break;
        case 2:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x20, 0.0f);
            break;
        case 4:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x21, 0.0f);
            break;
        case 6:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x22, 0.0f);
            break;
        default:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 0x1F, 0.0f);
            break;
        }
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(t);
}

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_DropHeldItems(DrawObjFull *o, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

/* Sets up an actor whose health is gone: clears its flags and counters, puts it in action 1 and starts motion
   0x2050. */
void initialize_actor_zero_health_flags(DrawObjFull *o) {
    o->unkBA0 &= ~VER(0xA8, 0x68);
    o->unkBA0 |= VER(0x18, 8);
    o->unkB9C = 3;
    o->unkB9B = 3;
    o->unk544 = 0;
    o->unk54F = 0;
    o->unk548 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
    activate_actor_animation_track_banks((Thing *)o);
    serialize_actor_state_message_candidate(o, 1);
}

/* Sets up an actor forced to zero health: flags it, drops its held items and moves it to action 4. */
void enter_secondary_three_forced_zero_health(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unkBA0 |= 0x40000800;
        o->unk544 = 0;
        o->unkBA0 |= 0x20;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        break;
    }
}

typedef struct SpawnRow {
    s32 x, y, z;
} SpawnRow;
typedef struct SpawnRec {
    u8 pad0[0x2E];
    u8 enabled;     /* 0x2E */
    u8 pad2F[5];
    u8 row;         /* 0x34 */
} SpawnRec;
typedef struct SpawnWork {
    u8 pad0[0x18];
    u8 published;   /* 0x18 */
} SpawnWork;
extern SpawnRow *D_006D7270[];
extern u16 D_003065AA[];
void write_record_position_flag(SpawnRec *r, Vec3 *v, s32 a);

/* When the record is enabled, writes the scenario's fixed spawn position for its row into the record; returns 0. */
s32 publish_fixed_scenario_spawn_xyz_when_record_gate_is_set(SpawnRec *r, SpawnWork *w) {
    Vec3 v;
    SpawnRow *row;

    if (r->enabled) {
        w->published = 1;
        row = D_006D7270[D_003065AA[0]];
        row += r->row;
        v.x = row->x;
        v.y = row->y;
        v.z = row->z;
        write_record_position_flag(r, &v, 0);
    } else {
        w->published = 0;
    }
    return 0;
}

/* Writes the scenario's fixed spawn position into the record the first time it is enabled; returns 0. */
s32 publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero(SpawnRec *r, SpawnWork *w) {
    Vec3 v;
    SpawnRow *row;

    if (w->published == 0 && r->enabled) {
        w->published = 1;
        row = D_006D7270[D_003065AA[0]];
        row += r->row;
        v.x = row->x;
        v.y = row->y;
        v.z = row->z;
        write_record_position_flag(r, &v, 0);
    }
    return 0;
}
