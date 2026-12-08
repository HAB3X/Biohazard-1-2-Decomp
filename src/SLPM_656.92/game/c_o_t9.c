#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 a);
void func_00678E60(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(Thing *t);
void func_006A4CE0(Thing *t);
void func_006A4D80(Thing *t);
void func_006A4E50(Thing *t);
void initialize_idle_and_immediately_advance_scenario29_phase_candidate(Thing *t);
void func_006A4820(Thing *t);
void f2_func_006A48F0(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
extern void (*D_0073F190[])(Thing *);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void func_0058D640(Thing *t);
void Char_SaveStart(Thing *t);
void serialize_actor_state_message_candidate(Thing *t, s32 a);

/* Sets the actor's flags and a 30-frame wait, starts its scene program and motion 0. */
void f2_func_00682FC0(Thing *t) {
    t->unk32 = 0xFF;
    t->act[2]++;
    FIELD(t, u8, 0xD92) = 1;
    t->unkE = 0x1E;
    select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Runs the handler for the NPC's current phase (three phases). */
void f2_func_006A4C70(Thing *t) {
    switch (FIELD(t, s32, 0x1168)) {
    case 0:
        func_006A4CE0(t);
        break;
    case 1:
        func_006A4D80(t);
        break;
    case 2:
        func_006A4E50(t);
        break;
    }
}

/* Runs the handler for the NPC's current phase (three phases). */
void func_006A4720(Thing *t) {
    switch (FIELD(t, s32, 0x1168)) {
    case 0:
        initialize_idle_and_immediately_advance_scenario29_phase_candidate(t);
        break;
    case 1:
        func_006A4820(t);
        break;
    case 2:
        f2_func_006A48F0(t);
        break;
    }
}

/* Clears control bit 0x20 and steps the animation; at its end saves the previous state and enters state 1 with
   parameter 0x24. */
void func_0067AA80(Thing *t) {
    t->unk54A &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x24);
        FIELD(t, u32, 0xCB0) &= ~0x2000;
    }
}

/* Runs the handler for the actor's kind and, when its health is gone, sends it to action 2 and publishes the
   change. */
void func_006B4F70(Thing *t) {
    t->unk32 = 0;
    D_0073F190[t->unk4](t);
    if (t->hp <= 0) {
        t->act[0] = 2;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
}

/* Saves the actor's action and moves it to action 1, substate 6 or 1 by a flag. */
void func_0058D260(Thing *t) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA3) {
        t->act[1] = 6;
    } else {
        t->act[1] = 1;
    }
    func_0058D640(t);
    FIELD(t, u8, 0xC54) = 1;
}

/* Puts the actor in action 1, substate 0x60, updates its flags and sends its state to the other players; returns
   0. */
s32 func_006333B0(Thing *t) {
    FIELD(t, u32, 0xBB8) &= ~0x68;
    FIELD(t, u32, 0xBB8) |= 8;
    t->act[0] = 1;
    t->act[1] = 0x60;
    t->act[2] = 0;
    t->act[3] = 0;
    Char_SaveStart(t);
    serialize_actor_state_message_candidate(t, 1);
    return 0;
}

/* Returns a direction mask for the signs of the x and z values of a vector. */
s32 func_0063E590(f32 *p) {
    s32 r = 0;

    if (p[0] > 0.0f) {
        r |= 2;
    } else if (p[0] < 0.0f) {
        r |= 8;
    }
    if (p[2] > 0.0f) {
        r |= 1;
    } else if (p[2] < 0.0f) {
        r |= 4;
    }
    return r;
}

/* Which quadrant a direction points to: its x and z signs, masked by the bits the caller asks for. */
s32 func_0063E600(Thing *t, f32 *dir) {
    Vec3 v;

    v = *(Vec3 *)dir;
    flvecNormalize(&v.x);
    return FIELD(t, u8, 0x2B) & func_0063E590(&v.x);
}
