/* GAME.BIN (File 2 only): script ops and actor steps of File 2's own code: counters, flag bits, notifications and motion steps that end into the shared state functions. */

#include "common.h"
#include "thing.h"

extern s32 D_0048BF38[];
extern u32 D_0048BBC0[];
extern void (*D_007266B0[])(Thing *);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void set_first_matching_record2e(s32 a, s32 b, s32 c);
void func_0057D6F0(s32 a, s32 b, s32 c);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);

/* Script command: sets one bit of a flag array. */
s32 func_00673A60(u32 *args) {
    u32 n = args[0];

    D_0048BBC0[n >> 5] |= 1 << (n & 0x1F);
    return 0;
}

/* Script command: sets the first matching record with the three given values. */
s32 func_00673B40(u32 *args) {
    set_first_matching_record2e((u8)args[0], (u8)args[1], (u8)args[2]);
    return 0;
}

/* Script command: runs a routine with three byte arguments. */
s32 func_00673B70(u32 *args) {
    func_0057D6F0((u8)args[0], (u8)args[1], (u8)args[2]);
    return 0;
}

/* When the actor's animation reaches its end, hands the actor on to its next action. */
void func_006776A0(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets the actor's stop bit and restores its start state. */
void func_0067C150(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    }
}

/* Runs the actor's handler for its current substate and marks it with flag 0x100. */
void func_0067E520(Thing *t) {
    D_007266B0[t->act[1]](t);
    t->unkC94 |= 0x100;
}

/* Sets the actor's control value to 14, moves to the next phase and starts motion 0. */
void func_00682EE0(Thing *t) {
    FIELD(t, s16, 0x546) = 0xE;
    t->act[2]++;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Moves to the next phase and starts motion 0. */
void func_00683CE0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Steps the animation and, when a countdown runs out, jumps to phase 11. */
void func_00683E10(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->act[2] = 0xB;
    }
}
