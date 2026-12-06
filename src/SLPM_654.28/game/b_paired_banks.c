/* GAME.BIN (File 1 only): paired motion bank wait timers and the interaction actor's begin and finish steps. */

#include "common.h"
#include "thing.h"

extern u8 D_0023BF7C;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

void initialize_second_paired_bank_wait_timer_from_clock_factor(Thing *t) {
    t->act[2]++;
    FIELD(t, s16, 0x10) = 0x3C / D_0023BF7C;
}

void initialize_third_paired_bank_wait_timer_from_clock_factor(Thing *t) {
    t->act[2]++;
    FIELD(t, s16, 0x10) = 0x3C / D_0023BF7C;
}

void initialize_roster_paired_wait_timer_from_clock_factor(Thing *t) {
    t->act[2]++;
    FIELD(t, s16, 0x10) = 0x3C / D_0023BF7C;
}

void advance_third_paired_clip_to_four_cycle_motion_63(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x63, 0);
        activate_actor_animation_track_banks(t);
    }
}

void finish_actor_6edec0_interaction_animation_into_primary_three_candidate(Thing *t) {
    t->unk32 = 0xFF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        func_006BBB60(t, 3, 0);
    }
}
