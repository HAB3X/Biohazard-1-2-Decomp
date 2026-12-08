/* GAME.BIN: motion 37 play and reaction tick */

#include "common.h"
#include "ver.h"
#include "thing.h"

#ifdef VERSION_F2
typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0xBB0 - 0xB];
    u8 slot;
} SlotStepView;
#else
typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0xB98 - 0xB];
    u8 slot;
} SlotStepView;
#endif

extern u8 D_00386310[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00679370(Thing *t, s32 motion, s8 mode);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(Thing *t);

void play_motion_37_then_clear_pose_mode_and_return_to_primary_one(Thing *t) {
    SlotStepView *v = (SlotStepView *)t;

#ifdef VERSION_F2
    FIELD(t, s16, 0x546) = 4;
#else
    FIELD(t, s16, 0x54A) = 4;
#endif
    switch (v->step) {
    case 0:
        v->step++;
#ifdef VERSION_F2
        FIELD(t, s8, 0xBBB) = 2;
        func_00679370(t, 0x15, 0);
#else
        FIELD(t, s8, 0xBA3) = 2;
        func_00679370(t, 0x37, 0);
#endif
        D_00386310[v->slot] = 0xFF;
#ifdef VERSION_F2
        FIELD(t, s16, 0xC4C) = 0;
#else
        FIELD(t, s16, 0xC2E) = 0;
#endif
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
#ifdef VERSION_F2
            FIELD(t, s8, 0xBBB) = 0;
#else
            FIELD(t, s8, 0xBA3) = 0;
#endif
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
            break;
        }
#ifdef VERSION_F2
        if (FIELD(t, s8, 0xD5D) != 0 && !(FIELD(t, f32, 0x1E4) <= 90.0f)) {
#else
        if (FIELD(t, s8, 0xD45) != 0 && !(FIELD(t, f32, 0x1E4) <= 50.0f)) {
#endif
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}
