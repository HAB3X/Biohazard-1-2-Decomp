/* GAME.BIN (File 1 only): interaction turn, motion cycle and rotate steps */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 first);

typedef struct {
    u8 pad0[0xA];
    s8 step;
    u8 padB[3];
    s16 timer;
} TimerView;

void count_region_sequence_motion_cycles_then_select_motion_36(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        s16 n = FIELD(t, s16, 0xE) - 1;
        FIELD(t, s16, 0xE) = n;
        if (n <= 0) {
            FIELD(t, u8, 0xA)++;
            func_00678E60(t, 0x36, 0);
            activate_actor_animation_track_banks(t);
        }
    }
}

void expire_interaction_flag_delay_into_phase_three_motion_eight_and_binding(Thing *t) {
    TimerView *v = (TimerView *)t;
    s16 n;

    FIELD(t, s16, 0x54A) = 0xF;
    FIELD(t, u8, 0x32) = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = v->timer - 1;
    v->timer = n;
    if (n <= 0) {
        v->step = 3;
        v->timer = 0x3C;
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, FIELD(t, u8, 0xAD0));
    }
}
