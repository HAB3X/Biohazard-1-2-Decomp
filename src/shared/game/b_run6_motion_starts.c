/* GAME.BIN: motion starts that enter state four */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0xB98 - 0xB];
    u8 slot;
} SlotStepView;

extern u8 D_0071A075[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

/* Starts a motion at frame 46 and runs it to its end. */
void start_motion_4b_at_frame_forty_six(Thing *t) {
    SlotStepView *v = (SlotStepView *)t;

    FIELD(t, s32, 0xC94) |= 0x201;
    FIELD(t, s16, 0x54A) = 4;
    D_0071A075[v->slot * 0x60] &= 0xF7;
    switch (v->step) {
    case 0:
        v->step++;
        func_00679280(t, 0x4B, 0, 46.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 9);
        }
        break;
    }
}

/* Sets the actor's recovery flags, starts motion 0x25 (0x3E in File 2) and runs it to its end. */
void force_recovery_flags_play_motion_25(Thing *t) {
    SlotStepView *v = (SlotStepView *)t;

    FIELD(t, s16, 0x54A) = 0x24;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x201;
    D_0071A075[v->slot * 0x60] &= 0xF7;
    switch (v->step) {
    case 0:
        v->step++;
        t->parts[33] |= 1;
        func_00678E60(t, 0x25, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 8);
        }
        break;
    }
}
