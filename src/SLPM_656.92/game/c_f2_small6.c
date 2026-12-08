#include "common.h"
#include "thing.h"
extern void (*D_00717E68[])(Thing *t);
extern void (*D_0071CDE0[])(Thing *t);
extern void (*D_0071CEB0[])(Thing *t);
extern void (*jtbl_24A240[2])(Thing *t);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void activate_actor_animation_track_banks(Thing *t);

void func_005E94F0(Thing *t, s32 a, s32 b);

void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);

void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(Thing *t, s32 motion, f32 start, f32 blend);

void func_0057A790(Thing *t, s32 a);

void func_00604750(Thing *t, f32 x, f32 y, s32 a, s32 b);

void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 a);

void func_00678E60(Thing *t, s32 motion, s8 mode);

void func_006BBB60(Thing *t, s32 a, s32 b);

void func_006F1F50(Thing *t, s32 a);

void func_00709C60(Thing *t, s32 a, f32 x);

void func_00709E40(Thing *t, f32 x);

void func_005E7E20(Thing *t);
void func_005D9E40(Thing *t);
void func_00562920(Thing *t);

/* Sets the actor's control value to 15 and two flags, clears its target, moves to the next phase and starts motion
   0. */
void func_005E7C40(Thing *t) {
    FIELD(t, s16, 0x546) = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    t->act[2]++;
    func_005E94F0(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Starts motion 0x10 (or motion 0 outside action 4) on all tracks and activates the track banks. */
void func_0058DA60(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0x10, 0.0f, 0.0f);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(t);
}

/* Starts motion 0x12C at speed 110 in action 4, or motion 0x64 otherwise, on all tracks. */
void func_0057A730(Thing *t) {
    if (t->act[0] == 4) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x12C, 110.0f, 0.0f);
        return;
    }
    select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x64, 0.0f, 0.0f);
    activate_actor_animation_track_banks(t);
}

/* Clears the actor's target, sets two flags, runs the handler for its current substate and applies a step. */
void func_00579FA0(Thing *t) {
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    D_00717E68[t->act[1]](t);
    func_0057A790(t, 0);
}

/* Runs the handler for the actor's current phase, then sets its control value to 15 and its flags. */
void func_005E6C50(Thing *t) {
    D_0071CDE0[t->act[2]](t);
    FIELD(t, s16, 0x546) = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x200;
    t->unkBA5 = 0;
}

/* Sets a field, picks the actor's target and runs the handler for its current substate. */
void func_005EA630(Thing *t) {
    t->unkC2C = 1;
    func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, 0x18);
    D_0071CEB0[t->act[1]](t);
}

/* Steps the animation and, when a countdown ends, enters state 1. */
void func_006844B0(Thing *t) {
    FIELD(t, s16, 0x546) = 0xC;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 1);
    }
}

/* Moves to the next phase, sets a 30-frame countdown, selects the scene matrix program and starts motion 0. */
void func_00683DB0(Thing *t) {
    t->act[2]++;
    FIELD(t, u8, 0xD92) = 1;
    t->unkE = 0x1E;
    select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Clears the actor's target and, when the animation ends, puts it in action 3. */
void func_006CB750(Thing *t) {
    t->unk32 = 0xFF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        func_006BBB60(t, 3, 0);
        FIELD(t, u32, 0xCB0) &= ~0x2000;
    }
}

/* Starts a step in its first phase and steps the animation in its second. */
void func_006F1A40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F1F50(t, 2);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts a motion in its first substate and steps the animation in its second. */
void func_00709C00(Thing *t) {
    switch (t->act[1]) {
    case 0:
        t->act[1]++;
        func_00709C60(t, 4, 0.0f);
        break;
    case 1:
        func_00709E40(t, 1.0f);
        break;
    }
}

/* Sets the actor's control value to 15 and two flags, clears its target, moves to the next phase and starts motion
   0. */
void func_005E7E20(Thing *t) {
    FIELD(t, s16, 0x546) = 0xF;
    t->unk32 = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x201;
    t->act[2]++;
    func_005E94F0(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Starts motion 0x17 (or motion 0 outside action 4) on all tracks and activates the track banks. */
void func_005D9E40(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0x17, 0.0f, 0.0f);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(t);
}

/* Starts motion 0x131 at speed 150 in action 4, or motion 0x64 otherwise, on all tracks. */
void func_00562920(Thing *t) {
    if (t->act[0] == 4) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x131, 150.0f, 0.0f);
        return;
    }
    select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, 0x64, 0.0f, 0.0f);
    activate_actor_animation_track_banks(t);
}
