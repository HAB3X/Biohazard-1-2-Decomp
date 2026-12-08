/* GAME.BIN, File 2: step handlers whose callees are called with a stale argument register, between 0x5C0000 and
   0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"

extern u8 D_24B1D0;
extern u8 D_0071A05A[];
extern u8 D_0071A075[];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorD *a, s32 motion);
void f2_func_0062DAE0(ActorD *a);
s32 func_00630940(ActorD *a);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(ActorD *a);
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
