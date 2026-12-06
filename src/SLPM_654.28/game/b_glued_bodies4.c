/* GAME.BIN (File 1 only): first phase bodies of glued dispatchers (6d descriptor, 6c fade, 6d6de0 init) */

#include "common.h"
#include "ver.h"
#include "thing.h"

u16 func_001ADEF0(s32 n);
s32 get_first_room_owner_with_local_room_fallback_candidate(u16 room);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
void select_actor_6d_classified_response_state_from_alignment_and_health_candidate(Thing *t);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);

void func_0069E430(Thing *t) {
    u8 me;
    s16 turn;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xD, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                select_actor_6d_classified_response_state_from_alignment_and_health_candidate(t);
                break;
            }
            me = *(u8 *)0x48BF7D;
            if (me == get_first_room_owner_with_local_room_fallback_candidate(t->scenario)) {
                if (FIELD(t, u8, 0xBA3) == 0) {
                    turn = FIELD(t, s16, 0xBD8);
                    if (turn < 0x2000 && turn > -0x2000 && func_001ADEF0(1) % 3 == 0) {
                        save_actor_6d_state_and_initialize_requested_action_candidate(t, 2, 1);
                        break;
                    }
                }
            }
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        }
        break;
    }
}
