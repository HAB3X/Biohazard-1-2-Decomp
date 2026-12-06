#include "common.h"
#include "object.h"
#include "game.h"

void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(DrawObjFull *o, s32 motion, f32 start);
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(DrawObjFull *o);
s32 refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(DrawObjFull *o);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(DrawObjFull *o);
typedef struct {
    f32 col0;
    f32 col1;
    f32 unk8;
} SpeedRow;
extern SpeedRow D_006F4DC0[];
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void variant_f_motion1_countdown_with_selected_animation_rate_candidate(DrawObjFull *o);

void variant_f_motion1_countdown_with_selected_animation_rate_candidate(DrawObjFull *o) {
    s16 t;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(o, 1, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        t = o->unkE - 1;
        o->unkE = t;
        if (t < 0) {
            choose_variant_f_random_primary_one_state_zero_to_two_candidate(o);
        } else if (refresh_variant_f_contact_and_priority_target_returning_boolean_candidate(o)) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(o);
        }
        tick_actor_animation_tracks_candidate(o, D_006F4DC0[FIELD(o, u8, 0xBB9)].col0);
        break;
    }
}
