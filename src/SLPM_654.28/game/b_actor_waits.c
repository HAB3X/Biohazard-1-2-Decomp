/* GAME.BIN (File 1 only): partner waits, paired exit offsets, the 6ed9c0 dispatcher and the 6ffca0 saved pose tick */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern f32 D_00239E18;

void flvecRotY(f32 angle, f32 *v);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);

extern u8 D_0023BF7C;

s32 Thing_TakeCandidateTarget(Thing *t);
void func_006BBB60(Thing *t, s32 a, s32 b);
void actor_6ed9c0_command_four_noop_candidate(void);
void actor_6ed9c0_primary_transition_adapter_candidate(void);
void actor_6ed9c0_restore_saved_transform_adapter_candidate(void);
void actor_6ed9c0_route_endpoint_transition_adapter_candidate(void);
void actor_6ed9c0_transition_work10a4_adapter_candidate(void);
void enter_actor_6ed9c0_command_two_and_tick_transition_candidate(void);
void initialize_actor_6ed9c0_record_flags_and_command_one_candidate(void);
void tick_actor_6ed9c0_scenario_work_or_status_transition_candidate(void);
s32 service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Thing *t);
s32 flush_queued_actor_control_publication_candidate(Thing *t);
s32 schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Thing *t);
s32 actor_command_post_update_original_noop(Thing *t);

extern Vec3 D_006E5428;
extern Vec3 D_006E5490;

void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_00340560(Vec3 *out, Vec3 *to, Vec3 *from);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);

extern Vec3 D_006E5508;

void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

extern Vec3 D_006E5598;
extern u8 D_0071A075[];

typedef struct {
    u8 pad[0xB98];
    u8 slot;
} SlotView;

void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, u8 motion);

void tick_actor_6edec0_link_response_or_far_distance_countdown_candidate(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (FIELD(t, u8, 0xB1E) == 1) {
        if (Thing_TakeCandidateTarget(t) != 0) {
            if (FIELD(t, u8, 0xB1F) == 0) {
                FIELD(t, u8, 0xC39) = 0;
            } else {
                FIELD(t, u8, 0xC39) = 1;
            }
            func_006BBB60(t, 2, 1);
        }
    } else if (!(FIELD(t, f32, 0xBD4) < 500.0f)) {
        if (t->unkE != 0) {
            if (--t->unkE <= 0) {
                FIELD(t, u8, 0x115) |= 1;
                func_006BBB60(t, 3, 0);
            }
        } else {
            t->unkE = 0x12C / D_0023BF7C;
        }
    }
}

void dispatch_actor_6ed9c0_numeric_command_then_shared_updates_candidate(Thing *t) {
    switch (FIELD(t, s8, 0xFCF)) {
    case 0:
        initialize_actor_6ed9c0_record_flags_and_command_one_candidate();
        break;
    case 1:
        enter_actor_6ed9c0_command_two_and_tick_transition_candidate();
        break;
    case 2:
        tick_actor_6ed9c0_scenario_work_or_status_transition_candidate();
        break;
    case 3:
        actor_6ed9c0_primary_transition_adapter_candidate();
        break;
    case 5:
        actor_6ed9c0_restore_saved_transform_adapter_candidate();
        break;
    case 6:
        actor_6ed9c0_route_endpoint_transition_adapter_candidate();
        break;
    case 7:
        actor_6ed9c0_transition_work10a4_adapter_candidate();
        break;
    case 4:
        actor_6ed9c0_command_four_noop_candidate();
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(t);
    flush_queued_actor_control_publication_candidate(t);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(t);
    actor_command_post_update_original_noop(t);
}

void wait_partner_b0_then_prepare_motion_3e_alignment_and_signal_62(Thing *t) {
    Thing *other = t->target;
    Vec3 off;

    if (FIELD(other, u8, 0x54F) == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x3E, 0);
        off = D_006E5428;
        flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x);
        func_003404F0(&off, (Vec3 *)other->pos, &off);
        func_00340560((Vec3 *)&t->unkCC, &off, (Vec3 *)t->pos);
        FIELD(t, s16, 0xC) = 5;
        FIELD(other, s8, 0xB1E) = 0x62;
        FIELD(t, s8, 0xCEF) = 0;
        return;
    }
    if (--FIELD(t, s16, 0x10) <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

void wait_partner_b0_then_prepare_motion_42_alignment_and_signal_62(Thing *t) {
    Thing *other = t->target;
    Vec3 off;

    if (FIELD(other, u8, 0x54F) == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x42, 0);
        off = D_006E5490;
        flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x);
        func_003404F0(&off, (Vec3 *)other->pos, &off);
        func_00340560((Vec3 *)&t->unkCC, &off, (Vec3 *)t->pos);
        FIELD(t, s16, 0xC) = 5;
        FIELD(other, s8, 0xB1E) = 0x62;
        FIELD(t, s8, 0xCEF) = 0;
        return;
    }
    if (--FIELD(t, s16, 0x10) <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

void wait_partner_b0_then_snap_rotated_offset_start_motion_48_and_signal_62(Thing *t) {
    Thing *other = t->target;
    Vec3 off = D_006E5508;

    if (FIELD(other, u8, 0x54F) == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x48, 0);
        flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x);
        t->pos[0] = other->pos[0] + off.x;
        t->pos[2] = other->pos[2] + off.z;
        FIELD(other, s8, 0xB1E) = 0x62;
        FIELD(t, s8, 0xCEF) = 0;
        return;
    }
    if (--FIELD(t, s16, 0x10) <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x19);
    }
}

void step_back_four_units_then_finish_to_state_four_eight_and_overwrite_roster_flags(Thing *t) {
    SlotView *v = (SlotView *)t;
    Vec3 off;

    FIELD(t, s8, 0xC82) = 0;
    t->unk32 = 0xFF;
    off = D_006E5598;
    flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        refresh_actor_control_and_store_explicit_substate_candidate(t, 8);
        D_0071A075[v->slot * 0x60] = 1;
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 8);
    }
}
