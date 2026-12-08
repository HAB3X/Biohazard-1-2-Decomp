/* GAME.BIN, File 2: action handlers and dispatchers between 0x5C0000 and 0x640000, part 11. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"

extern f32 D_006F4DC8[][3];
extern u8 D_0071A054[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A06E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071A075[];
extern void (*jtbl_0071C470[])(ActorD *a);
extern void (*jtbl_0071C5D0[])(ActorD *a);
extern void (*jtbl_0071C5F0[])(ActorD *a);
extern void (*jtbl_0071C610[])(ActorD *a);
extern void (*jtbl_0071CCB0[])(ActorD *a);
extern void (*jtbl_0071CCC8[])(ActorD *a);
extern void (*jtbl_0071CD10[])(ActorD *a);
extern void (*jtbl_0071CD20[])(ActorD *a);
extern void (*jtbl_0071CE20[])(ActorD *a);
extern void (*jtbl_0071CEE0[])(ActorD *a);
extern void (*jtbl_0071CF00[])(ActorD *a);
extern void (*jtbl_0071CF70[])(ActorD *a);
extern void (*jtbl_0071D8C0[])(ActorD *a);
extern void (*jtbl_0071D8D0[])(ActorD *a);
extern void (*jtbl_0071D8F0[])(ActorD *a);
extern void (*jtbl_0071D920[])(ActorD *a);
extern void (*jtbl_0071F6D0[])(ActorD *a);
extern void (*jtbl_0071F6F0[])(ActorD *a);
extern void (*jtbl_249B48[2])(ActorD *a);
s16 func_005EB980(ActorD *a, void *target);
s32 Thing_PickTarget(ActorD *a, s32 range);
s32 bind_cached_target(ActorD *a, u8 chance);
s32 flGetHierarchySI(const f32 *pos, s8 group);
s32 func_00605BB0(ActorD *a, u8 n);
s32 func_00620530(RenderWork *p);
s32 get_first_room_owner(u16 slot);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(ActorD *a, s16 err, s32 step);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
u16 func_001ADEF0(s32 n);
u8 sample_child_transform_with_flags_and_actor_offsets_candidate(RenderWork *p, RenderChild *part, s16 id, s16 a);
void Nav_GetNodePos(u8 *route, u8 node);
void activate_actor_animation_track_banks(ActorD *a);
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorD *a, s32 x, s32 y);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(ActorD *a);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(ActorD *a);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(ActorD *a);
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void func_005D9860(ActorD *a, s32 x, s32 y);
void func_005DA1D0();
void func_005DE500(ActorD *a);
void func_005E8D90(ActorD *a);
void func_005E8EF0(ActorD *a);
void func_005E90D0(ActorD *a, s32 act, s32 step);
void func_005E94F0(ActorD *a, s32 x, s32 y);
void func_00615C90(ActorD *a);
void func_006290E0(ActorD *a, s32 act, s32 step);
void func_0062E170(ActorD *a);
void release_render_work_child_matrix_records_candidate(RenderWork *e);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(ActorD *a, s32 motion, f32 start);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(ActorD *a, s32 motion);
void route_actor_61c3e0_health_or_motion_completion_candidate(ActorD *a);
void save_actor_60f710_state_transition_and_select_event_code_candidate(ActorD *a, s32 x, s32 y);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(ActorD *a, s32 x, s32 y);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorD *a, s32 motion);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(ActorD *a);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(ActorD *a, s32 motion);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(ActorD *a, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(ActorD *a, s32 x, s32 y);

/* Runs the handler for the actor's current step; on the first tick it first sets the actor's 0xCE7 byte and its 0x115 flag. */
void dispatch_step_5D7DE0(ActorD *a) {
    a->unk32 = 0xFF;
    if (a->act[2] == 0) {
        a->unkCE7 = 0xFF;
        a->unk115 |= 1;
    }
    jtbl_0071C470[a->act[1]](a);
}

/* Holds the actor hidden: step 0 hides it, step 1 ends the action when the scene flags ask for it, otherwise waits until its room owner and slot allow and then switches to the
next action. */
void hold_actor_hidden_until_scene_ready(ActorD *a) {
    u32 flags;

    a->unk546 |= 5;
    a->unkCB0 |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        break;
    case 1:
        flags = *(u32 *)0x48FFF4;
        if ((flags & 0x100000) != 0 || (flags & 0x10000000) != 0) {
            a->act[2] = 0xFF;
            break;
        }
        if ((flags & 0x400000) != 0 && (flags & 0x800000) == 0) {
            break;
        }
        if (*(u8 *)0x4912BD == get_first_room_owner(a->unk1E2)) {
            if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
                u8 slot;

                func_005DA1D0(a, 2);
                a->unkC48 = 2;
                slot = a->unkBB0;
                D_0071A05A[slot * 0x60] = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 2);
                func_005D9860(a, 5, 1);
            }
        }
        break;
    }
}

/* Runs the handler for the actor's current step after limiting its target gauge, flagging its slot and, on the first tick, setting its 0xCE4 to 0xCE7 bytes. */
void dispatch_step_5DCAD0(ActorD *a) {
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    D_0071A075[a->unkBB0 * 0x60] |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unk1A8 = *(s32 *)0x249CB0;
    }
    jtbl_0071C5D0[a->act[1]](a);
}

/* Plays a motion chosen by the action's variant, waits for the animation to end, then switches to the follow-up action. */
void play_variant_motion_then_follow_up(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(a, a->act[3] + 0x17, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_005DE500(a);
        }
        break;
    }
}

/* Runs the handler for the actor's current step; on the first tick it shows the actor and sets its 0xCE4 to 0xCE7 bytes, and it limits the target gauge. */
void dispatch_step_5DCFB0(ActorD *a) {
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unk1A8 = *(s32 *)0x249CB0;
    }
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    jtbl_0071C5F0[a->act[1]](a);
}

/* Plays motion 0x1F with the actor's flags set, waits for the animation to end, then picks the health-dependent follow-up. */
void play_motion_then_pick_follow_up(ActorD *a) {
    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(a, 0x1F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(a);
        }
        break;
    }
}

/* Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its 0xCE4 to 0xCE7 bytes. */
void dispatch_step_5DD7D0(ActorD *a) {
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unk1A8 = *(s32 *)0x249CB0;
    }
    jtbl_0071C610[a->act[1]](a);
}

/* Holds the actor hidden: step 0 hides it, step 1 resumes play when its room owner matches and its slot is armed. */
void hold_hidden_until_slot_armed(ActorD *a) {
    a->unk546 |= 5;
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        break;
    case 1:
        if (*(u8 *)0x4912BD == get_first_room_owner(a->unk1E2)) {
            if (D_0071A05E[a->unkBB0 * 0x60] != 0) {
                u8 slot;

                a->unkC48 = 2;
                slot = a->unkBB0;
                D_0071A05A[slot * 0x60] = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 2);
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 5, 1);
            }
        }
        break;
    }
}

/* Shows the actor and runs the handler for its current step. */
void dispatch_step_5E5ED0(ActorD *a) {
    a->visible = 1;
    jtbl_0071CCB0[a->act[1]](a);
}

/* Turn-and-play action: step 0 picks the target heading and starts a motion, step 1 turns toward it while the target is in range, step 2 waits for the animation and switches to
the next action. */
void turn_to_target_then_play_motion(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk10 = a->unkBF4 + a->rot[1];
        a->unk115 &= 0xFE;
        if (a->unkC != 0) {
            func_005E94F0(a, 6, 0);
        } else {
            func_005E94F0(a, 0xF, 0);
        }
        break;
    case 1:
        if (a->unk1E4 >= 6.0f) {
            if (a->unk1E4 <= 16.0f) {
                if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xA00) != 0) {
                    a->act[2]++;
                }
            } else {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            func_005E90D0(a, 1, 7);
        }
        break;
    }
}

/* Clears the actor's slot flag 0x10 and runs the handler for its current step. */
void dispatch_step_5E6640(ActorD *a) {
    D_0071A075[a->unkBB0 * 0x60] |= 0x10;
    jtbl_0071CCC8[a->act[1]](a);
}

/* Shows the actor, binds a target and starts a motion, then after the animation picks the next action from the actor's gauge. */
void bind_target_and_play_motion(ActorD *a) {
    D_0071A075[a->unkBB0 * 0x60] &= 0xEF;
    a->visible = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        bind_cached_target(a, a->unkC41);
        func_005E94F0(a, 0xA, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (a->unk540 <= 0) {
                func_005E90D0(a, 4, 0);
            } else if (func_00605BB0(a, 0x1B) != 0) {
                func_005E8EF0(a);
            } else {
                func_005E8D90(a);
            }
        }
        break;
    }
}

/* Runs the handler for the actor's current step. */
void dispatch_step_5E7790(ActorD *a) {
    jtbl_0071CD10[a->act[1]](a);
}

/* Runs the handler for the actor's current sub-step. */
void dispatch_step_5E77B0(ActorD *a) {
    jtbl_0071CE20[a->act[2]](a);
}

/* Advances the sub-step, shows the actor and starts its animation tracks. */
void advance_substep_and_start_tracks(ActorD *a) {
    a->act[2]++;
    a->visible = 1;
    a->unkC9E = 1;
    func_005E94F0(a, 1, 0);
    activate_actor_animation_track_banks(a);
}

/* Runs the handler for the actor's current step. */
void dispatch_step_5E8AB0(ActorD *a) {
    jtbl_0071CD20[a->act[1]](a);
}

/* One-shot entry state: hides the actor, copies its slot's start byte, starts the animation tracks, looks up its route node and switches to action 7 step 2. */
void enter_route_node_state_from_slot(ActorD *a) {
    a->unk546 = 5;
    a->unkBBC.byte[1] = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 0;
        a->visible = 0;
        D_0071A054[a->unkBB0 * 0x60] = D_0071A073[a->unkBB0 * 0x60];
        func_005E94F0(a, 0, 0);
        activate_actor_animation_track_banks(a);
        a->unkC48 = 0;
        Nav_GetNodePos((u8 *)a->unkC60, flGetHierarchySI(a->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x1E);
        func_00615C90(a);
        a->act[0] = 7;
        a->act[1] = 2;
        a->act[2] = 0;
        a->act[3] = 0;
        break;
    }
}

/* Sets the actor's 0xC4A byte to 1 and runs the handler for its current step. */
void dispatch_step_5EB9D0(ActorD *a) {
    a->unkC4A = 1;
    jtbl_0071CEE0[a->act[1]](a);
}

/* Turn-and-play action: step 0 picks the heading to the target and starts motion 0x12, step 1 turns toward it while the target is in range, step 2 waits for the animation and
saves the state. */
void turn_to_heading_then_play_motion(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s16 bearing = func_005EB980(a, a->target);

            a->unk10 = bearing + a->rot[1];
        } else {
            a->unk10 = a->unkBF4 + a->rot[1];
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, 0x12);
        a->unk115 &= 0xFE;
        break;
    case 1:
        if (a->unk1E4 >= 6.0f) {
            if (a->unk1E4 <= 15.0f) {
                if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk10 - a->rot[1], 0xC00) != 0) {
                    a->act[2]++;
                }
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(a, 1, 2);
        }
        break;
    }
}

/* Flags the actor's slot, clears its 0xC4A byte and runs the handler for its current step. */
void dispatch_step_5EC430(ActorD *a) {
    D_0071A075[a->unkBB0 * 0x60] |= 0x10;
    a->unkC4A = 0;
    jtbl_0071CF00[a->act[1]](a);
}

/* Starts a random or fixed motion, waits for the animation, then picks the next target action or an idle or roam state. */
void play_random_motion_then_choose_action(ActorD *a) {
    s32 motion;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkB37 != 0) {
            motion = 9;
        } else {
            motion = func_001ADEF0(1) % 3 + 6;
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(a, motion);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (Thing_PickTarget(a, 0xFA) != 0) {
                choose_actor_60f710_next_target_action_or_secondary_three_candidate(a);
            } else {
                choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(a);
            }
        }
        break;
    }
}

/* Clears the actor's 0xC4A byte and runs the handler for its current step. */
void dispatch_step_5EDE50(ActorD *a) {
    a->unkC4A = 0;
    jtbl_0071CF70[a->act[1]](a);
}

/* Handler for steps 0 and 1: hides the actor and sets its flags. */
void reset_hidden_state_flags(ActorD *a) {
    a->visible = 0;
    a->unk546 = 0x1F;
    a->unk32 = 0xFF;
    a->unkBBC.byte[1] = 1;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
}

/* Clears the actor's 0xC4A byte and runs the handler for its current step. */
void dispatch_step_5EFB70(ActorD *a) {
    a->unkC4A = 0;
    jtbl_249B48[a->act[1]](a);
}

/* One-shot entry state: hides the actor, copies its slot's start byte, stores the slot's rotation index, restarts its motion, looks up its route node and switches to action 7 step
3. */
void enter_route_node_state_with_rotation(ActorD *a) {
    s32 off;

    a->unk546 = 5;
    a->unkBBC.byte[1] = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 0;
        a->visible = 0;
        D_0071A054[a->unkBB0 * 0x60] = D_0071A073[a->unkBB0 * 0x60];
        off = a->unkBB0 * 0x60;
        *(s16 *)&D_0071A06E[off] = D_0071A071[off] % 8;
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0);
        activate_actor_animation_track_banks(a);
        a->unkC48 = 0;
        Nav_GetNodePos((u8 *)a->unkC60, flGetHierarchySI(a->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x1E);
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->act[0] = 7;
        a->act[1] = 3;
        a->act[2] = 0;
        a->act[3] = 0;
        break;
    }
}

/* Runs the handler for the actor's current step; on the first tick it shows the actor and sets its 0xCE4 to 0xCE7 bytes. */
void dispatch_step_5FA290(ActorD *a) {
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unkF4[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D8C0[a->act[1]](a);
}

/* Starts one of two motions with a contact descriptor, waits for the animation (timed from a table) and then picks the next descriptor action. */
void play_contact_motion_then_choose(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk115 &= 0xFE;
        if (a->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x18, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 4, 1);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x19, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(a, 5, 1);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, D_006F4DC8[a->unkBB8.byte[1]][0]) > 0) {
            a->unk115 |= 1;
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(a);
        }
        break;
    case 0xC:
        a->act[2] = 0;
        break;
    }
}

/* Runs the handler for the actor's current step after limiting its target gauge, flagging its slot and, on the first tick, setting its 0xCE4 to 0xCE7 bytes. */
void dispatch_step_5FAB00(ActorD *a) {
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    D_0071A075[a->unkBB0 * 0x60] |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unkF4[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D8D0[a->act[1]](a);
}

/* Plays a motion chosen by the action's variant, waits for the animation to end, then routes to the health or motion follow-up. */
void play_variant_motion_then_route(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, a->act[3] + 0x1F, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            route_actor_61c3e0_health_or_motion_completion_candidate(a);
        }
        break;
    }
}

/* Runs the handler for the actor's current step after limiting its target gauge and, on the first tick, showing the actor and setting its 0xCE4 to 0xCE7 bytes. */
void dispatch_step_5FB3B0(ActorD *a) {
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkBB8.byte[3] = 0;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unkF4[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D8F0[a->act[1]](a);
}

/* Starts motion 0x29 (turning the actor around first for one motion), waits for the animation, then transitions to a state that depends on the actor's gauge. */
void play_turn_motion_then_transition(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unk520 == 0x23) {
            a->rot[1] += 0x8000;
        }
        a->pos[1] = *(f32 *)&a->unkD44;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x29, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (a->unk540 > 0) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 3);
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 2);
            }
        }
        break;
    }
}

/* Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its 0xCE4 to 0xCE7 bytes. */
void dispatch_step_5FBE10(ActorD *a) {
    a->unk32 = 0xFF;
    a->unkBBC.byte[1] = 1;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unkF4[a->unkBC4.byte[0]] = 0;
    }
    jtbl_0071D920[a->act[1]](a);
}

/* Step handler that does nothing. */
void do_nothing_step(ActorD *a) {
}

/* Render work that follows an actor's pose: it starts with a 60 tick pause, then shows only while the source actor is in action 1 step 0xB6 or 0x40 with motion 0x125, copies the
target's offset, samples each child's transform and winds down by 2 a tick. */
void update_pose_following_effect(RenderWork *rw) {
    ActorD *target;
    ActorD *src;
    RenderChild **list;
    s32 i;

    if (rw->state == 0) {
        rw->state++;
        rw->visible = 0;
        rw->unkC = 0x3C;
        rw->unk1F8 = (s32)rw->unk1F4->data;
        rw->unkBC = 0.5f;
        rw->unkB8 = 0.5f;
        rw->unkB4 = 0.5f;
    }
    if (rw->unkC > 0) {
        rw->unkC--;
        return;
    }
    src = rw->unk28;
    target = rw->unk24;
    if (src->act[0] != 1 || (src->act[1] != 0xB6 && src->act[1] != 0x40) || src->unk212 != 0x125) {
        rw->visible = 0;
        rw->unkE = -1;
    } else {
        rw->visible = 1;
        *(Vec3 *)rw->ofs = *(Vec3 *)target->unk200;
    }
    list = rw->list;
    if (rw->unkE < 0) {
        release_render_work_child_matrix_records_candidate(rw);
        func_00620530(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        s32 id = *((s16 *)list + i);

        rw->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(rw, list[i + 8], id, 4);
    }
    rw->unkE -= 2;
    rw->unk10 += 2;
}

/* Runs the handler for the actor's current step after limiting its target gauge, flagging its slot and, on the first tick, showing the actor. */
void dispatch_step_62C6B0(ActorD *a) {
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    D_0071A075[a->unkBB0 * 0x60] |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F6D0[a->act[1]](a);
}

/* Starts a category motion chosen by the action's variant, waits for the animation to end, then switches to the follow-up action. */
void play_category_motion_then_follow_up(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, a->act[3] + 0x1C);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_0062E170(a);
        }
        break;
    }
}

/* Runs the handler for the actor's current step after limiting its target gauge and, on the first tick, showing the actor. */
void dispatch_step_62CF20(ActorD *a) {
    if (a->unk540 <= 0) {
        a->unk32 = 0xFF;
    }
    if (a->act[2] == 0) {
        a->visible = 1;
        a->unkBB8.byte[3] = 0;
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F6F0[a->act[1]](a);
}

/* Reaction action: step 0 starts the motion (turning the actor for two special motions), step 1 counts down and then moves on, step 2 waits for the animation to end. */
void run_reaction_motion_steps(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unk520 == 0x23 || a->unk520 == 0x24) {
            a->rot[1] += 0xE39;
        }
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x25);
        activate_actor_animation_track_banks(a);
        if (a->unk540 <= 0) {
            a->act[2] = 2;
        }
        break;
    case 1:
        if (--a->unkE < 0) {
            if (a->unk540 > 0) {
                func_006290E0(a, 4, 1);
            } else {
                func_006290E0(a, 4, 2);
            }
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_006290E0(a, 4, 2);
        }
        break;
    }
}
