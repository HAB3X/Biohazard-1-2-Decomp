/* GAME.BIN: actor motion ends: tick the animation tracks, then hand over to the next state. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

/* When the actor's animation reaches its end, hands the actor on to its next action. */
void tick_motion_59_until_positive_result(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* Steps the animation and hides the actor when its countdown runs out. */
void advance_motion_and_hide_only(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->unkE > 0) {
        if (--t->unkE <= 0) {
            t->visible = 0;
        }
    }
}
