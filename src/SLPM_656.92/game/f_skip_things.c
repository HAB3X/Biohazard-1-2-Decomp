#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

/* A list of three item numbers; the picker below reads it. */
typedef struct {
    u16 v[3];
} IdList3;
extern IdList3 D_249DF0;
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list);

/* Picks a random id from a fixed list for the actor; a pick is returned 100 lower, 0 means none. */
s32 func_00679430(Thing *t) {
    IdList3 list = D_249DF0;
    s32 r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, list.v);

    if (r != 0) {
        r -= 100;
    }
    return r;
}

extern s16 D_006FBA74[][3];
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(DrawObjFull *o, s16 motion, s8 blend, f32 start);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Starts the motion on the actor unless it is already playing it, in which case it only advances it. */
void func_0068DF20(DrawObjFull *o, s32 motion, s32 blend, f32 start) {
    if (o->unk1F2 != D_006FBA74[motion][0]) {
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, motion, blend, start);
        activate_actor_animation_track_banks(o);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}
