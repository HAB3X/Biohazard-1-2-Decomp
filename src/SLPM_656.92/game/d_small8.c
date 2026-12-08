/* GAME.BIN, File 2: step handlers whose callees are called with a stale argument register, between 0x5C0000 and
   0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"

extern u8 D_24B1D0;
extern u8 D_0071A05A[];
extern u8 D_0071A075[];
extern u8 D_00386310[];
extern u32 D_0048FFF8[];
extern u32 D_0048FFFC[];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorD *a, s32 motion);
void f2_func_0062DAE0(ActorD *a);
s32 func_00630940(ActorD *a);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(ActorD *a);
void func_005D9DB0(ActorD *a, s32 motion, f32 start);
void func_005D9860(ActorD *a, s32 act, s32 step);
void func_005DA1D0(ActorD *a, s32 x, s32 y);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(ActorD *a, s32 motion, f32 start);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(ActorD *a, s32 act, s32 step);
void EvFlag_PutAsOurs(s32 id, s32 on);
void request_spatial_actor_sound_in_bank_twelve_candidate(ActorD *a, s32 bank, s32 id);
void attach_contact_descriptor_from_three_banks_to_owner_packet(ActorD *a, s32 bank, s32 x);
/* match: the original passes these callees an argument register it did not set (a third value in a2, the character
   slot in a1), so they are declared without a prototype. */
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void func_006050D0();

/* Step handler for the 0x62D980 actor kind: step 0 starts motion 8, sets the colour bytes at 0xCE4 to 255 and arms a
   180 frame timer (scaled by D_24B1D0), step 1 counts it down and then selects a response or the next state and clears
   the actor's record byte. */
void func_0062D980(ActorD *a) {
    s16 left;
    s32 slot;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 8);
        activate_actor_animation_track_banks(a);
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->unkE = 0xB4 / D_24B1D0;
        a->unk540 = a->unk542;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 8);
        a->unkC4C = 0;
        slot = a->unkBB0;
        D_0071A075[slot * 0x60] = 0;
        func_006050D0(a, slot);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            if (func_00630940(a) != 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(a);
            } else {
                f2_func_0062DAE0(a);
            }
            a->unkC48 = 0;
            slot = a->unkBB0;
            D_0071A05A[slot * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Step handler for the 0x5D7F70 actor kind: step 0 sets the event flag 0x43 (unless bit 8 of D_0048FFF8 is set), plays
   sound 0x34 and motion 0x19 and attaches a contact descriptor; step 1 waits for the animation, then marks the record,
   sets the event flag 0x7A (unless bit 0x04000000 of D_0048FFFC is set) and hands over to action 5, step 2. */
void func_005D7F70(ActorD *a) {
    s32 slot;

    a->unk546 |= 1;
    a->unkCB0 |= 0x301;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk520 = -1;
        a->visible = 1;
        func_005DA1D0(a, 2, 1);
        if (!(D_0048FFF8[0] & 8)) {
            EvFlag_PutAsOurs(0x43, 1);
        }
        request_spatial_actor_sound_in_bank_twelve_candidate(a, 0x34, 0);
        func_005D9DB0(a, 0x19, 0.0f);
        a->unk115 &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(a, 0x4A, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unk115 |= 1;
            a->unkC48 = 3;
            slot = a->unkBB0;
            D_0071A05A[slot * 0x60] = 3;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 3);
            func_005D9860(a, 5, 2);
            if (!(D_0048FFFC[0] & 0x04000000)) {
                EvFlag_PutAsOurs(0x7A, 1);
            }
        }
        break;
    }
}

/* Step handler: step 0 turns the actor by an amount chosen by the motion id at 0x520 (a quarter turn back for 26,
   0x16C1 forward for 30, half a turn and a flip of the first angle for 21 and 22), starts motion 0x21 and clears its
   record bytes; step 1 waits for the animation and then goes to action 1, step 6, or to step 7 when the offset at
   0xBF4 is 0x1556 or more either way. */
void func_005DD3E0(ActorD *a) {
    s16 t;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unk520 == 26) {
            a->rot[1] = a->rot[1] - 0x4000;
        } else if (a->unk520 == 30) {
            a->rot[1] = a->rot[1] + 0x16C1;
        } else if (a->unk520 == 21 || a->unk520 == 22) {
            a->rot[0] = -a->rot[0];
            a->rot[1] = a->rot[1] - 0x8000;
        }
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(a, 0x21, 0.0f);
        D_00386310[a->unkBB0] = 0xFF;
        if (a->unk540 <= 0) {
            a->unk540 = a->unk542;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 8);
        }
        a->unkC4C = 0;
        D_0071A075[a->unkBB0 * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            t = a->unkBF4;
            if (t >= 0x1556 || t < -0x1555) {
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 1, 7);
                a->act[2] = 0;
                a->act[3] = 6;
                return;
            }
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 1, 6);
        }
        break;
    }
}
