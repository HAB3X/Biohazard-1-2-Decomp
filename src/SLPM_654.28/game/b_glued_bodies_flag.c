/* GAME.BIN (File 1 only): first phase bodies that test the tick result against zero */

#include "common.h"
#include "ver.h"
#include "thing.h"

s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, u8 kind);

extern s16 D_0023B0B0[4];

void set_actor_6ce_descriptor_after_track_count_scan_candidate(Thing *t, s32 motion, s32 a, s32 b, f32 start);
void reset_actor_6ce_route_shape(Thing *t);

/* Starts a motion chosen by the actor's state and ticks it, then resets its route shape when it ends. */
void func_0069B720(Thing *t) {
    s32 motion;

    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            t->unkC36 = 0x3E;
        }
        t->act[2] = 1;
        FIELD(t, s16, 0x9A) = D_0023B0B0[FIELD(t, u8, 0xB1F)];
        switch (t->act[1]) {
        case 0:
        case 1:
            motion = 0xC;
            break;
        case 2:
            motion = 0xD;
            break;
        }
        set_actor_6ce_descriptor_after_track_count_scan_candidate(t, motion, 0xA, 0, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) != 0) {
            reset_actor_6ce_route_shape(t);
        }
        break;
    }
}
