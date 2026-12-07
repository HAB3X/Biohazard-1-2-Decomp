/* GAME.BIN (File 1 only): actor state ticks and script operations, addresses 0x662xxx to 0x692xxx. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0xBA0];
    u8 sel;
    u8 padBA1[0xBF8 - 0xBA1];
    s16 tab[1][10];
} RouteTabView;

void save_actor_6c_state_and_dispatch_variant_default_action_candidate(Thing *t);
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *bank, u8 *out, u8 *unused);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void advance_actor_route_and_publish_randomized_interaction_transition_candidate(Thing *t, u8 a, u8 b);

typedef struct {
    u8 pad0[0xAD0];
    u8 link;
} LinkView;

typedef struct {
    u16 v[3];
} List3;
typedef struct {
    u16 v[2];
} List2;
extern List3 D_0023AE48;
extern List3 D_0023AE50;
extern List2 D_0023AE58;
extern List2 D_0023AE5C;
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, void *list);
void request_spatial_actor_sound_in_bank_twelve_candidate(Thing *t, s32 a, s32 b);

typedef struct {
    u8 pad0[2];
    u8 type;
    u8 pad3[0x1C - 3];
    s16 unk1C;
    u8 pad1E[0x2A - 0x1E];
    u8 owner;
    u8 pad2B[4];
    u8 armed;
    s8 unk30;
    s8 unk31;
    u8 pad32[0x60 - 0x32];
} Slot60;
extern Slot60 D_0071A030[0x100];
extern Thing D_003FFCA0[50];

typedef struct {
    u8 pad[0xABC];
    Vec3 saved;
    s32 savedYaw;
    u8 padAC8[0xFB7 - 0xAC8 - 4];
    u8 mode;
    s8 sub;
    u8 padFB9[0x1124 - 0xFB9];
    Vec3 goal;
} GoalView;
extern Vec3 D_006FB840;
extern u32 D_0048AD90[];
void Npc_WalkTo(void *n, f32 *to);
f32 Char_GetDistance(void *o, f32 *pos);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(void *o, u8 kind);
void advance_class64_script_phase_and_clear_local_subphase_state_candidate(Thing *t);
void advance_demo_room_script_phase_and_clear_local_subphase_state_candidate(Thing *t);
void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, Thing *t);
void reqqueue_enqueue_16(void *q, s32 n);
extern u8 D_0070C180[];

typedef struct {
    u8 pad0[0xB98];
    u8 row;
} RowView;
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60 D_0071A054[];
extern Row60S D_0071A06E[];
extern s16 D_006E56E0[];
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    u8 pad0[0xD5C];
    s16 *cursor;
    s16 op;
    s16 arg0;
    s16 arg1;
    s16 arg2;
    s16 arg3;
} StreamView;

typedef struct {
    u8 pad0[0xD23];
    u8 pattern;
    u8 step;
} PatternView;
extern u8 D_006E0730[][6];
extern u16 D_0070BF30[];
u16 func_001ADEF0(s32 n);
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);

void select_motion_nine_and_advance_class64_phase_near_target_candidate(Thing *t);
void steer_motion_seven_to_indexed_class64_script_position_and_advance_candidate(Thing *t, s32 index);
void start_random_motion_c_variant_then_advance_phase_on_fcc_zero_candidate(Thing *t, s32 index);
void repeat_motion_c_variant_one_after_nearby_target_fcc_completion_candidate(Thing *t);
void steer_motion_two_to_fixed_script_position_and_advance_candidate(Thing *t);
void recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate(Thing *t);
void start_motion_eight_when_114c_enabled_then_idle_after_fcc_completion_candidate(Thing *t);

typedef struct {
    u8 pad0[0xC82];
    u8 held;
    u8 padC83[0xCE4 - 0xC83];
    s16 cool0;
    s16 cool1;
} CoolView;
extern Thing *D_0023BFAC;
extern void (*D_006FC480[])(Thing *t);
extern void (*D_006FC4A0[])(Thing *t);
typedef struct {
    s16 v[4];
} Rot4;
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void func_0069BBE0(Thing *t);
void func_00658630(Thing *t);
void *memset(void *, int, int);
void force_actor_6ce_height_minus_1280_when_ba5_is_99_candidate(u8 *o);
void enqueue_work_pointer_with_tags2_7_when_54a_bit4_clear_candidate(Thing *t);
void forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_0069BD60(Thing *t);

typedef struct {
    u8 pad0[0xC44];
    Vec3 nav;
} NavView;
extern s16 D_006E5330[];
extern s8 D_006E5230[];
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
s32 func_00346C50(f32 *from, f32 *to);

typedef struct {
    u8 pad[0xFB7];
    u8 mode;
    s8 sub;
    u8 padFB9[0x1124 - 0xFB9];
    Vec3 goal;
} ExitView;
extern Vec3 D_006FBAE8;
extern Vec3 D_006FBAF8;
extern u32 D_00477970[][0x10E0 / 4];
void advance_room_route_script_phase_and_clear_local_subphase_state_candidate(Thing *t);
void save_actor_6d6de0_transform_and_sequence_to_record_candidate_00690620(void);

void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, Thing *o, s32 kind);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);

extern u8 D_0023BF7C;

void choose_actor_6c_path_action_by_selected_route_value_and_alignment_candidate(Thing *t) {
    RouteTabView *v = (RouteTabView *)t;

    if (t->target != NULL) {
        FIELD(t, u8, 0xBE8) = t->act[0];
        FIELD(t, u8, 0xBE9) = t->act[1];
        if (v->tab[FIELD(t, u8, 0xC25)][FIELD(t, u8, 0xC26)] < 0xFA) {
            save_actor_6c_state_and_dispatch_variant_default_action_candidate(t);
            return;
        }
        if (FIELD(t, u8, 0xBA3) == 1) {
            v->sel = 3;
        } else {
            v->sel = 2;
        }
        t->act[0] = 1;
        t->act[1] = v->sel;
        t->act[2] = 0;
        t->act[3] = 0;
        initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
        FIELD(t, s8, 0xC36) = 1;
    }
}

void func_006741A0(Thing *t) {
    LinkView *v = (LinkView *)t;
    s16 n;
    u8 bank;
    u8 id;
    u8 unused;

    FIELD(t, s16, 0x54A) = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = t->unkE - 1;
    t->unkE = n;
    if (n <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(v->link, &bank, &id, &unused) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 2);
            return;
        }
        if (bank == 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        advance_actor_route_and_publish_randomized_interaction_transition_candidate(t, id, v->link);
    }
}

void func_00679490(Thing *t) {
    List3 a;
    List3 b;
    s32 r;

    if (FIELD(t, u8, 0xB1F) == 0) {
        a = D_0023AE48;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &a);
    } else {
        b = D_0023AE50;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &b);
    }
    if (r != 0) {
        r -= 0x12C;
    }
    t->act[1] = 0;
    t->act[3] = r;
}

s32 script_op_disarm_type33_records_in_two_pools(u8 *args) {
    u8 id;
    s32 i;
    Slot60 *s;
    Thing *t;

    id = args[0];
    if (id <= 0) {
        return 0;
    }
    for (i = 0, s = D_0071A030; i < 0x100; i++, s++) {
        if (s->owner == id && s->type == 0x33 && s->armed != 0) {
            s->unk1C = 0;
            s->armed = 0;
        }
    }
    for (i = 0, t = D_003FFCA0; i < 0x32; i++, t++) {
        if (t->active != 0 && FIELD(t, u8, 0xC2B) == id && t->kind == 0x33 && t->unkBAC[0] != 0) {
            t->hp = 0;
            t->unkBAC[0] = 0;
            t->act[0] = 0;
        }
    }
    return 0;
}

s32 script_op_arm_type35_records_in_two_pools(s32 *args) {
    u8 id;
    s16 hp;
    s32 b;
    s32 a;
    s32 i;
    Slot60 *s;
    Thing *t;

    id = args[0];
    b = args[1];
    hp = args[2];
    a = args[3];
    if (id <= 0 || hp <= 0) {
        return 0;
    } else {
        for (i = 0, s = D_0071A030; i < 0x100; i++, s++) {
            if (s->owner == id && s->type == 0x35 && s->armed == 0) {
                s->unk1C = hp;
                s->armed = 1;
                s->unk30 = a;
                s->unk31 = b;
            }
        }
        for (i = 0, t = D_003FFCA0; i < 0x32; i++, t++) {
            if (t->active != 0 && FIELD(t, u8, 0xC2B) == id && t->kind == 0x35 && t->unkBAC[0] == 0) {
                t->hp = hp;
                t->unkBAC[0] = 1;
                FIELD(t, s8, 0xBAD) = a;
                FIELD(t, s8, 0xBAE) = b;
            }
        }
    }
    return 0;
}

void wait_global4_then_resolve_target_enqueue_s28_demo1_bank_and_advance_candidate(Thing *t) {
    GoalView *g = (GoalView *)t;

    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (g->mode != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 0;
        t->visible = 1;
    }
    if (D_0048AD90[0] & 4) {
        t->visible = 0;
        route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(0, t);
        *(Vec3 *)t->pos = g->saved;
        t->rot[1] = g->savedYaw;
        reqqueue_enqueue_16(D_0070C180, 0xC);
        advance_demo_room_script_phase_and_clear_local_subphase_state_candidate(t);
        return;
    }
    t->visible = 0;
}

void advance_actor_animation_and_route_interaction_status_zero_through_six_candidate(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[FIELD(t, u8, 0xB98)].v)) {
    case 1:
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        FIELD(t, s8, 0xD7A) = 1;
        t->unkE = D_006E56E0[D_0071A06E[((RowView *)t)->row].v];
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        return;
    case 2:
    case 3:
    case 4:
        t->act[2] = 4;
        func_00678E60(t, 0x57, 0);
    case 0:
    case 5:
    default:
        return;
    }
}

void func_00679510(Thing *t) {
    List2 a;
    List2 b;
    s32 r;
    s32 d;
    s32 v;

    if (FIELD(t, u8, 0xB1F) == 0) {
        a = D_0023AE58;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &a);
    } else {
        b = D_0023AE5C;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &b);
    }
    switch (r) {
    case 0x140:
        d = 4;
        v = 0;
        break;
    case 0x141:
        d = 4;
        v = 1;
        break;
    default:
        t->act[0] = 1;
        d = 0;
        v = 0;
        break;
    }
    t->act[1] = d;
    t->act[3] = v;
    if (FIELD(t, u8, VER(0x13E, 0x13E)) == 0) {
        request_spatial_actor_sound_in_bank_twelve_candidate(t, 0xA, 0);
    }
}

void func_00665240(StreamView *v) {
    v->op = *v->cursor++;
    switch (v->op) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 7:
        v->arg0 = *v->cursor++;
        return;
    case 6:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        return;
    case 5:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        v->arg2 = *v->cursor++;
        return;
    case 1:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        v->arg2 = *v->cursor++;
        v->arg3 = *v->cursor++;
    default:
        return;
    }
}

void select_actor_state_five_pattern_and_random_route_hold(Thing *t) {
    PatternView *v = (PatternView *)t;

    t->act[0] = 5;
    t->act[1] = D_006E0730[v->pattern][v->step];
    t->act[2] = 0xFF;
    t->act[3] = 0;
    if (t->act[1] == 0xFF) {
        v->pattern = func_001ADEF0(1) & 3;
        v->step = 0;
        t->act[1] = D_006E0730[v->pattern][0];
    }
    v->step++;
    if (v->step < 6) {
        v->step = 0;
    }
    FIELD(t, u16, 0xC) = D_0070BF30[func_001ADEF0(1) & 7];
    FIELD(t, u8, 0xC9B) = Nav_NeighbourToward((u8 *)t + 0xC44, t->pos, FIELD(t, s8, 0xC9A), 0, FIELD(t, s8, 0xB9D), t->rot[1]);
}

void dispatch_class64_script_phases_or_generic_114c_action_candidate(Thing *t) {
    u32 phase;

    if (FIELD(t, u16, 0xBB4) == 0x64) {
        phase = FIELD(t, u32, 0x1150);
        switch (phase) {
        case 0:
        case 3:
        case 6:
        case 9:
        case 12:
            select_motion_nine_and_advance_class64_phase_near_target_candidate(t);
            return;
        case 1:
        case 4:
        case 7:
        case 10:
        case 13:
            steer_motion_seven_to_indexed_class64_script_position_and_advance_candidate(t, (s32)(phase - 1) / 3);
            return;
        case 2:
        case 5:
        case 8:
        case 11:
            start_random_motion_c_variant_then_advance_phase_on_fcc_zero_candidate(t, (s32)(phase - 2) / 3);
            return;
        case 14:
            repeat_motion_c_variant_one_after_nearby_target_fcc_completion_candidate(t);
            return;
        case 20:
            FIELD(t, s32, 0xBA0) |= 0x400000;
            steer_motion_two_to_fixed_script_position_and_advance_candidate(t);
            return;
        case 21:
            FIELD(t, s32, 0xBA0) |= 0x400000;
            recompute_near_fixed_position_motion_e_state_and_stage_second_point_candidate(t);
            return;
        }
    } else {
        FIELD(t, s32, 0xBA0) |= 0x400000;
        t->unk32 = 0xFF;
        start_motion_eight_when_114c_enabled_then_idle_after_fcc_completion_candidate(t);
    }
}

void func_0069A200(Thing *t) {
    t->unk54A = 0x18;
    if (t->unk4 == 0) {
        t->unk54A |= 5;
    }
    t->unk32 = 0;
    FIELD(t, s8, 0xC36) = 0;
    FIELD(t, s8, 0xC37) = 0;
    FIELD(t, s32, 0xC94) &= ~0x201;
    FIELD(t, s8, 0xBA5) = 0x63;
    FIELD(t, u8, 0xC82) = 0;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk4E4[2] = 0;
    t->unk4E4[1] = 0;
    t->unk4E4[0] = 0;
    FIELD(t, s8, 0xCE8) = 0;
    if ((D_0023BFAC = t->target) != NULL) {
        FIELD(t, f32, 0xBD4) = Thing_GetPlayerDistance(t, FIELD(D_0023BFAC, s8, 3));
    }
    func_00604750(t, FIELD(t, f32, 0xBCC), FIELD(t, s32, 0xC8C), FIELD(t, f32, 0xBD0), 0);
    if (FIELD(t, u8, 0x13F) != 0) {
        func_0069BBE0(t);
    }
    if (t->unk4 != 0) {
        D_006FC480[t->act[0]](t);
    } else {
        D_006FC4A0[t->act[0]](t);
    }
    if (((CoolView *)t)->held == 0) {
        func_00658630(t);
    } else {
        memset((u8 *)t + 0xC0, 0, 0xC);
    }
    force_actor_6ce_height_minus_1280_when_ba5_is_99_candidate((u8 *)t);
    if (((CoolView *)t)->cool0 > 0) {
        FIELD(t, s16, 0xCE4) = ((CoolView *)t)->cool0 - 1;
    } else {
        FIELD(t, s16, 0xCE4) = 0;
    }
    if (((CoolView *)t)->cool1 > 0) {
        FIELD(t, s16, 0xCE6) = ((CoolView *)t)->cool1 - 1;
    } else {
        FIELD(t, s16, 0xCE6) = 0;
    }
    enqueue_work_pointer_with_tags2_7_when_54a_bit4_clear_candidate(t);
    forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_0069BD60(t);
}

void func_00667370(Thing *t) {
    Vec3 from;
    Vec3 to;
    s32 hit;
    Thing *p;
    s32 d;
    s16 diff;
    s32 col;
    s32 row;

    p = t->target;
    t->act[2]++;
    FIELD(t, f32, 0xC40) = 1.5f;
    from = *(Vec3 *)t->pos;
    to = *(Vec3 *)p->pos;
    from.y += 20.0f;
    to.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
        FIELD(t, s8, 0xC39) = 1;
        FIELD(t, s8, 0xC9B) = Nav_NextPoint(&((NavView *)t)->nav, (Vec3 *)p->pos, (Vec3 *)t->pos);
        d = func_00346C50(t->pos, (f32 *)((u8 *)t + 0xC44));
    } else {
        FIELD(t, s8, 0xC39) = 0;
        d = FIELD(t, s16, 0xBD8) + t->rot[1] + D_006E5330[FIELD(t, s16, 0xC)];
    }
    FIELD(t, s16, 0x10) = d;
    diff = FIELD(t, s16, 0x10) - t->rot[1];
    if (diff >= 0x4000 || diff < -0x3FFF) {
        func_00678E60(t, 5, 0);
        activate_actor_animation_track_banks(t);
        FIELD(t, s8, 0xC37) = 0;
    } else {
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        FIELD(t, s8, 0xC37) = 1;
    }
    col = (FIELD(t, s16, 0xE) >> 8) & 7;
    row = FIELD(t, u8, 0xBA7);
    FIELD(t, s16, 0xC) = D_006E5230[col + row * 8];
    FIELD(t, s16, 0xE) = (u8)FIELD(t, s16, 0xE);
}

void approach_fixed_exit_then_deactivate_and_relocate_actor_to_room_two_candidate(Thing *t) {
    ExitView *g = (ExitView *)t;
    Vec3 goal;
    Vec3 dest;

    goal = D_006FBAE8;
    dest = D_006FBAF8;
    g->goal.x = goal.x;
    g->goal.y = goal.y;
    g->goal.z = goal.z;
    Npc_WalkTo(t, &goal.x);
    if (!(FIELD(t, s32, 0xBA0) & 0x80000)) {
        if (g->mode != 1) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 1;
        t->visible = 1;
    }
    if (!(50.0f <= Char_GetDistance(t, &g->goal.x)) || (D_00477970[*(u8 *)0x48BF7D][0] & 0x10000)) {
        t->visible = 0;
        t->scenario = 2;
        *(Vec3 *)t->pos = dest;
        t->rot[1] = -0x4000;
        advance_room_route_script_phase_and_clear_local_subphase_state_candidate(t);
        FIELD(t, s32, 0x1150) = 0;
        save_actor_6d6de0_transform_and_sequence_to_record_candidate_00690620();
    }
}

void probe_forward_proxy_guard_and_on_animation_boundary_try_related_actor_action(Thing *t) {
    f32 v[3];
    f32 r[3];

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 60.0f;
    Thing_RotateVector(t, v, r);
    v[0] = t->pos[0] + r[0];
    v[1] = t->pos[1] + r[1];
    v[2] = t->pos[2] + r[2];
    Zone_Trigger(50.0f, v, t, 4);
    if (FIELD(t, u8, 0xAB8) != 0) {
        switch (FIELD(t, u8, 0xAB9)) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 0);
            break;
        }
    } else {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1 && test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0) {
        select_actor_height_and_related_flag_action_transition_candidate(t);
    }
}

void probe_forward_class_one_and_seed_directional_motion_wait(Thing *t) {
    f32 v[3];
    f32 r[3];
    s8 dir;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 60.0f;
    Thing_RotateVector(t, v, r);
    v[0] = t->pos[0] + r[0];
    v[1] = t->pos[1] + r[1];
    v[2] = t->pos[2] + r[2];
    Zone_Trigger(50.0f, v, t, 1);
    if (FIELD(t, u8, 0xAB8) != 0) {
        switch (FIELD(t, u8, 0xAB9)) {
        case 7:
            t->act[2]++;
            dir = FIELD(t, s8, 0xD45);
            if (dir == 1) {
                t->act[3] = 1;
                func_00678E60(t, 0xC, 0);
            } else if (dir == -1) {
                t->act[3] = 2;
                func_00678E60(t, 0xE, 0);
            } else {
                t->act[3] = 0;
                func_00678E60(t, 8, 0);
            }
            activate_actor_animation_track_banks(t);
            t->unkE = 0x78 / D_0023BF7C;
            FIELD(t, s8, 0xD7A) = 1;
            t->unk32 = 0xFF;
            break;
        default:
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            break;
        }
    }
}
