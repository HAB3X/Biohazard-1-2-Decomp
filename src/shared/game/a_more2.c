/* GAME.BIN: task and pool helpers of the character and item code: the two list pools' record release, pose-request tasks, resource transfer messages and counts, and the primary one, two and four action states of the family handlers. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "game.h"

typedef struct PoolRecA {
u8 active;          /* 0x00 */
u8 unk1[0x1C - 1];
struct PoolRecA *next;  /* 0x1C */
struct PoolRecA *prev;  /* 0x20 */
} PoolRecA;
typedef struct PoolRecB {
struct PoolRecB *next;  /* 0x00 */
struct PoolRecB *prev;  /* 0x04 */
u8 unk8[4];
u8 active;          /* 0x0C */
} PoolRecB;
extern s16 D_0023BDA4;
extern PoolRecA *D_0023BDA8;
extern PoolRecA *D_0023BDAC;
extern PoolRecA *D_00386850[];
extern s16 D_0023BD98;
extern PoolRecB *D_0023BD9C;
extern PoolRecB *D_0023BDA0;
extern PoolRecB *D_00386750[];
extern u8 D_00472F10[];
extern Vec3 D_006D5DE8;
void *create_callback_task(void *owner, void *fn);
void bind_model_slot_to_external_pose_and_copy_current_pose(s32 slot, void *pose);
void tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_006841A0(void *t);
void flmatInit(f32 *m);
void create_pose_shot(s32 a, f32 *m, Vec3 *pos, s32 b);
void Job_Clear(void *j);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);
extern u16 D_003065B2[];
extern u8 D_0048BF50[];
s32 classify_timed_claim_slot_against_local(s32 slot);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 slot, s32 a, s32 b);
extern Vec3 D_006D66D0;
extern DrawObjFull D_00476DD0[];
extern u8 *D_0023BDB8;
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
void spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(DrawObjFull *o, f32 *m, Vec3 *pos, s32 a);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(DrawObjFull *o, s32 motion, f32 start);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void set_actor_family_primary_substate_and_reinitialize_phase_timer(DrawObjFull *o, s32 a, s32 b);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(DrawObjFull *o);
void func_0057E760(DrawObjFull *o, s32 a);
void select_related_actor_motion_or_tick_when_already_selected_candidate(DrawObjFull *o, s32 motion, f32 start);
void set_related_actor_action_and_initialize_transition_candidate(DrawObjFull *o, s32 act, s32 step);
extern u8 D_003614F0[];
extern u8 D_0071A030[];
void dispatch_scene_record_operation(u8 *rec, u8 *req, u8 op, s32 a);
void tick_fade_linked_sequence(u8 *o);
void set_seven_sequence_part_visibility_bytes_from_mask_38(u8 *o);

/* Returns an item of a 64-record pool to its free table and unlinks it from the active list; returns 0 when the
   table is full. */
s32 func_00551F20(PoolRecA *n) {
    if (D_0023BDA4 == 0x40) {
        return 0;
    }
    n->active = 0;
    D_00386850[D_0023BDA4] = n;
    D_0023BDA4++;
    if (D_0023BDAC == n) {
        if (n->next == NULL) {
            D_0023BDA8 = NULL;
            D_0023BDAC = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BDAC = n->next;
        }
        return 1;
    }
    if (D_0023BDA8 == n) {
        if (n->prev == NULL) {
            D_0023BDA8 = NULL;
            D_0023BDAC = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BDA8 = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}

/* Returns an item of a second 64-record pool to its free table and unlinks it from the active list; returns 0 when
   the table is full. */
s32 func_005A9890(PoolRecB *n) {
    if (D_0023BD98 == 0x40) {
        return 0;
    }
    n->active = 0;
    D_00386750[D_0023BD98] = n;
    D_0023BD98++;
    if (D_0023BDA0 == n) {
        if (n->next == NULL) {
            D_0023BD9C = NULL;
            D_0023BDA0 = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BDA0 = n->next;
        }
        return 1;
    }
    if (D_0023BD9C == n) {
        if (n->prev == NULL) {
            D_0023BD9C = NULL;
            D_0023BDA0 = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BD9C = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}

/* For a class 0 actor, creates a task that binds a model slot to the actor's pose. */
void create_class_zero_actor_bound_model_slot(DrawObjFull *o, s32 slot, s32 b) {
    u8 *t;

    if (o->type == 0) {
        if ((t = create_callback_task(NULL, tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_006841A0)) != NULL) {
            bind_model_slot_to_external_pose_and_copy_current_pose(slot, t + 0x30);
            t[6] = slot;
            t[4] = b;
            FIELD(t, DrawObjFull *, 0x28) = o;
        }
    }
}

/* Returns the scene program code for the object slot (0xB or 0xD), plus 8 for the second kind. */
s32 select_object_scene_program_code(u8 sel, u8 slot) {
    s32 r = 0;

    switch (slot) {
    case 0:
        r = 0xB;
        break;
    case 1:
        r = 0xD;
        break;
    }
    switch (D_00472F10[sel]) {
    case 0:
        break;
    case 1:
        r += 8;
        break;
    }
    return r;
}

/* Waits until the effect has finished its work, then flags it done and returns its pool record. */
void func_00553E80(DrawObjFull *o) {
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        FIELD(o, u8, 1) = 1;
    case 1:
        if (FIELD(o, u8, 0x13F) != 0) {
            o->act[0]++;
            FIELD(o, u8, 0x115) |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(o);
        }
        break;
    }
}

/* Creates a pose shot at a fixed position and clears the job. */
void create_transform_at_fixed_position(u8 *j) {
    f32 m[16];
    Vec3 pos = D_006D5DE8;

    switch ((s8)j[4]) {    /* match: a one-case switch gives the original's branch over the return */
    case 0:
        flmatInit(m);
        create_pose_shot(0, m, &pos, 0);
        Job_Clear(j);
        break;
    }
}

/* Ends a pose request: publishes interaction code 0 when needed, clears its two player flags and frees the job. */
void finish_pose_request_clear_two_session_flags_and_recycle_candidate(u8 *j, void *a) {
    if ((s8)j[6] == 0) {
        publish_actor_pending_interaction_code_candidate(a, 0);
    }
    PlayerFlag_Put(*(s32 *)(j + 0x60), 0, j[0x100]);
    PlayerFlag_Put(*(s32 *)(j + 0x64), 0, j[0x100]);
    Job_Clear(j);
}

/* Waits for a timed claim to resolve, then clears its flag and frees the job; asks again every 300 frames while it
   waits. */
void wait_request_completion(u8 *j) {
    s16 t;

    if (classify_timed_claim_slot_against_local(*(s32 *)(j + 0x68)) == 1) {
        PlayerFlag_Put(*(s32 *)(j + 0x64), 0, j[0x100]);
        Job_Clear(j);
        return;
    }
    t = *(s16 *)(j + 0xC) - 1;
    *(s16 *)(j + 0xC) = t;
    if (t < 0) {
        request_or_release_timed_claim_slot_using_local_session_owner(*(s32 *)(j + 0x68), 0, 0);
        *(s16 *)(j + 0xC) = 0x12C;
    }
}

/* Moves the request on when its actor is still valid, otherwise clears its flag, releases its claim and frees the
   job. */
void resume_or_recycle_actor_request(u8 *j, DrawObjFull *a) {
    if ((FIELD(a, u8, 0xFF0) == 0 || FIELD(a, u16, 0x1E2) == D_003065B2[0]) && D_0048BF50[0] == 0 && (a->unkBA4 & 0x40)) {
        j[4] = j[3];
        j[3] = 5;
        return;
    }
    PlayerFlag_Put(*(s32 *)(j + 0x64), 0, j[0x100]);
    if ((s8)j[8] != 0) {
        request_or_release_timed_claim_slot_using_local_session_owner(*(s32 *)(j + 0x68), 0, 0);
        j[8] = 0;
    }
    Job_Clear(j);
}

/* In an online session, sends a type 9 message with an item slot and two operation bytes. */
void route_resource_operation_state_message_candidate(u16 a, u8 b, u8 c) {
    u8 m[0x30];         /* match: the original reserves 0x30 bytes of locals (the message is the first 8) */

    if (is_session_submode_1_or_2()) {
        m[0] = 9;
        m[1] = 8;
        *(u16 *)(m + 4) = a;
        m[6] = b;
        m[7] = c;
        func_001AF000(5, m, 0, 4);
    }
}

/* Spawns a contact effect group at a fixed position on the selected player and frees the job. */
void invoke_selected_player_matrix_position(u8 *j) {
    f32 m[16];
    Vec3 pos = D_006D66D0;

    flmatInit(m);
    *(s32 *)m = 0;
    spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(&D_00476DD0[D_0048BF60.unk1D], m, &pos, 1);
    Job_Clear(j);
}

/* Counts the active type 0x3200 item objects in the list. */
s8 count_active_type3200_instances(void) {
    s8 n = 0;
    u8 *p;

    for (p = D_0023BDB8; p != NULL; p = *(u8 **)(p + 0x1C)) {
        if ((s8)p[0] != 0 && (s8)p[1] != 0 && *(u16 *)(p + 0x36) == 0x3200 && D_003967D0[p[0x240]].active != 0) {
            n++;
        }
    }
    return n;
}

/* Starts one of two idle motions, then chooses the actor's next state from its contact and target when the
   animation ends. */
void primary_one_state3_select_idle(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (FIELD(o, u8, 0x188) != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 3, 0.0f);
        } else {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0, 0.0f);
        }
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(o);
        }
        break;
    }
}

/* Starts motion 0x10 with a contact descriptor, then returns the actor to action 1 when the animation ends. */
void primary_two_state7_descriptor10_contact(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        FIELD(o, u8, 0x115) &= 0xFE;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x10, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x6A, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 1, 3);
        }
        break;
    }
}

/* Starts motion 0x30 for an actor whose health is gone, then moves it to action 4, substate 3 when the animation
   ends. */
void primary_four_state5_zero_health(DrawObjFull *o) {
    FIELD(o, u32, 0xC94) |= 0x201;
    o->unk54A |= 4;
    o->unk31[1] = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk544 = 0;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x30, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 4, 3);
        }
        break;
    }
    func_0057E760(o, 0);
}

/* Starts motion 0 on the related actor, counts down its wait, then returns it to action 1. */
void suppress_contact_queue(DrawObjFull *o) {
    s16 t;

    o->unk31[1] = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(o, 0, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            set_related_actor_action_and_initialize_transition_candidate(o, 1, 0);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts motion 0x33 for an actor whose health is gone, then moves it to action 4, substate 6 when the animation
   ends. */
void primary_four_state8_zero_health(DrawObjFull *o) {
    FIELD(o, u32, 0xC94) |= 0x201;
    o->unk54A |= 4;
    o->unk31[1] = 0xFF;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk544 = 0;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(o, 0x33, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(o, 4, 6);
        }
        break;
    }
}

/* Fades a linked sequence and, when its timer runs out, shows the parts a mask chooses. */
void advance_fallback_sequence_and_enable_selected_parts_after_signed_timer(u8 *o) {
    s16 t;

    tick_fade_linked_sequence(o);
    if (o[0xA] == 0) {
        t = *(s16 *)(o + 0x10) - 1;
        *(s16 *)(o + 0x10) = t;
        if (t < 0) {
            set_seven_sequence_part_visibility_bytes_from_mask_38(o);
            o[0xA] = 1;
        }
    }
}
