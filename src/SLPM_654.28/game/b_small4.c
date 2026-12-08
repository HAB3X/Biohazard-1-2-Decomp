/* GAME.BIN (File 1 only): small functions of the actors, jobs and the lights (fourth pass) */

#include "common.h"
#include "thing.h"
#include "job.h"

extern u8 D_0023BF7C;
extern s16 D_0023B2F0[4];

void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
u16 func_001ADEF0(s32 n);

/* Starts motion 0 on its first phase and, once its countdown ends, picks the actor's next interaction state. */
void advance_actor_6cf0c0_descriptor_zero(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Puts the actor in action 5 with a random wait unless the player owns the room's authority; returns 1 when it
   did. */
s32 func_006C45B0(Thing *t) {
    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_0023B2F0[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        return 1;
    }
    return 0;
}
