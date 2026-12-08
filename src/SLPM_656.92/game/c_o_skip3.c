#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void func_005F0DD0(Thing *t);

void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 m);
void activate_actor_animation_track_banks(Thing *t);

/* Saves the actor's action and moves it to action 1, substate 0 or 3, by whether its room owner is this player. */
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        t->act[0] = 1;
        t->act[1] = 0;
        func_005F0DD0(t);
    } else {
        t->act[0] = 1;
        t->act[1] = 3;
        func_005F0DD0(t);
        FIELD(t, u8, 0xC54) = 1;
    }
}

/* Starts motion 8, 9 or 0 by the actor's response kind. */
void map_signed_response_kind_to_motion8_9_or_zero_and_activate(Thing *t, s8 k) {
    switch (k) {
    case 2:
    case 6:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        break;
    case 7:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 9);
        break;
    default:
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0);
        break;
    }
    activate_actor_animation_track_banks(t);
}
