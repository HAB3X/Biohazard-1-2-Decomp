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

void f2_func_00682FC0(Thing *t) {
    t->unk32 = 0xFF;
    t->act[2]++;
    FIELD(t, u8, 0xD92) = 1;
    FIELD(t, s16, 0xE) = 0x1E;
    select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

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

void func_0067AA80(Thing *t) {
    FIELD(t, u16, 0x546) &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x24);
        FIELD(t, u32, 0xCB0) &= ~0x2000;
    }
}

void func_006B4F70(Thing *t) {
    t->unk32 = 0;
    D_0073F190[t->unk4](t);
    if (FIELD(t, s16, 0x540) <= 0) {
        t->act[0] = 2;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
}

void func_0058D260(Thing *t) {
    FIELD(t, u8, 0xBFC) = t->act[0];
    FIELD(t, u8, 0xBFD) = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (FIELD(t, u8, 0xBBB)) {
        t->act[1] = 6;
    } else {
        t->act[1] = 1;
    }
    func_0058D640(t);
    FIELD(t, u8, 0xC54) = 1;
}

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
