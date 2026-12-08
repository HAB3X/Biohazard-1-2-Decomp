#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"

s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(Thing *t);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, s32 act, s32 step);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void func_00659EA0(Thing *t, s32 motion, f32 start);
void func_006590A0(Thing *t, s32 a, s32 b);
void hand_actor_over_to_target(Thing *t);
u16 func_001ADEF0(s32 n);
s16 func_00603480(void);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3980(Thing *t);
void func_006D3B60(Thing *t);
void func_006D4BC0(Thing *t);
void func_00708360(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00708430(Thing *t);
void func_0070E6D0(Thing *t, s32 a, s32 b);
s8 func_0070E890(Thing *t, f32 speed);
void func_0070D990(Thing *t);
void func_0070DA60(Thing *t);
void func_0058D9D0(Thing *t, s32 motion, f32 start);
void func_0058D2D0(Thing *t);
extern void (*D_0074DA90[])(Thing *);
extern void (*D_0074C878[])(Thing *);

/* Starts motion 5 on the actor and ticks it until its animation ends, then runs the next step. */
void func_006DCF50(Thing *t) {
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        FIELD(t, u8, 0xC54) = 0x43;
    case 0:
        t->act[2] = 1;
        t->parts[33] |= 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_006D3980(t);
        }
        break;
    }
}

void func_007000E0(Thing *t);
void func_00701F10(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00701FE0(Thing *t);
/* Starts motion 0x1B on the actor and ticks it until its animation ends, then runs the next step. */
void func_007000E0(Thing *t) {
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        FIELD(t, u8, 0xC54) = 0x43;
    case 0:
        t->act[2] = 1;
        t->parts[33] |= 1;
        func_00701F10(t, 0x1B, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_00701FE0(t);
        }
        break;
    }
}

/* Starts motion 0x1B on the actor and ticks it until its animation ends, then runs the next step. */
void func_00705370(Thing *t) {
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        FIELD(t, u8, 0xC54) = 0x3C;
    case 0:
        func_00708360(t, 0x1B, 0, 0.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        t->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_00708430(t);
        }
        break;
    }
}

/* Starts motion 0x2D, then moves the actor to action 4, substate 7 or 6 by its health when the animation ends. */
void func_005FB890(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0x2D, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 4, 7);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 4, 6);
            }
        }
        break;
    }
}

/* Starts motion 0x1B with a contact descriptor, then runs the actor's next step when the animation ends. */
void func_00656BF0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_00659EA0(t, 0x1B, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xB, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            hand_actor_over_to_target(t);
        }
        break;
    }
}

/* Starts motion 0x1E with two contact descriptors, then moves the actor to action 1, substate 0xD when the
   animation ends. */
void func_00656E00(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_00659EA0(t, 0x1E, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xCA, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xCB, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_006590A0(t, 1, 0xD);
        }
        break;
    }
}

/* Starts motion 0x23, then takes the health-based exit when the animation ends. */
void func_005DD600(Thing *t) {
    FIELD(t, u32, 0xCB0) |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk520 = -1;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x23, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

/* Starts motion 2 while keeping the actor's chase goal on its target, and keeps it up each frame. */
void func_005EAF40(Thing *t) {
    t->unkBA5 = 0;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, 2);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC56);
        break;
    }
}

/* Sets a wait and starts one of two idle motions at random, then ticks the idle animation. */
void func_005EA690(Thing *t) {
    t->unkBA5 = 0;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, (func_001ADEF0(1) & 1) ? 0U : 0x18U);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(t);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC56);
        break;
    }
}

/* Starts motion 8 with the actor dropped to its start height, then runs its next step when the animation ends. */
void func_0058C260(Thing *t) {
    t->unkBA5 = 1;
    t->unk54A |= 8;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->pos[1] = FIELD(t, f32, 0x184) - 108.0f;
        func_0058D9D0(t, 8, 0.0f);
        t->unkBA3 = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0058D2D0(t);
        }
        break;
    }
}

/* Starts motion 7 with the actor dropped to its start height, then runs its next step when the animation ends. */
void func_0058C310(Thing *t) {
    t->unkBA5 = 1;
    t->unk54A |= 8;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->pos[1] = FIELD(t, f32, 0x184) - 108.0f;
        func_0058D9D0(t, 7, 0.0f);
        t->unkBA3 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0058D2D0(t);
        }
        break;
    }
}

/* Ends the actor's task when it is in a chase phase and finds a target; otherwise sets its stop bit and runs the
   handler for its substate. */
void func_006DB4C0(Thing *t) {
    if (t->act[2] != 0xFF && t->act[2] != 0 && t->unkD65 == 0 && Thing_PickTarget(t, 0xFA)) {
        func_006D3B60(t);
        return;
    }
    t->parts[33] |= 1;
    D_0074DA90[t->act[1]](t);
}

/* Runs the handler for the actor's current phase; a visible actor with a target moves to its target step instead. */
void func_006D09B0(Thing *t) {
    if (t->act[2] != 0xFF && t->act[2] != 0 && t->unkD65 == 0 && Thing_PickTarget(t, 0xFA)) {
        func_006D4BC0(t);
        return;
    }
    t->parts[33] |= 1;
    D_0074C878[t->act[1]](t);
    if (D_00306590.unk1A < 0x15 || D_00306590.unk1A > 0x17) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}

/* Starts a motion and ticks it, then moves the actor on when the animation ends or a target appears. */
void func_0070BA50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0070E6D0(t, 0, 0);
        break;
    case 1:
        if (func_0070E890(t, 1.0f) > 0) {
            func_0070D990(t);
        } else if (Thing_PickTarget(t, 0xFA)) {
            func_0070DA60(t);
        } else if (FIELD(t, u8, 0xBCA) > 0) {
            func_0070DA60(t);
        }
        break;
    }
}
