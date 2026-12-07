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
