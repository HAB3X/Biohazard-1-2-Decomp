/* GAME.BIN: the held and played motion states of action one (the character's base action): enter a motion, wait for it, return to the idle motion. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "doormot.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
f32 flAbs(f32 x);
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj);
void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 b);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
extern u8 D_0030659C[];
extern u16 D_006E77B0[][4];
void request_matching_category_four_callback_phase_five_candidate(void *h);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
typedef struct MotionSet MotionSet;
void initialize_each_bank_track_and_store_motion_selector_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, f32 start, f32 blend);

/* Action one's base state again: idle motion 0x2050 (what the held and played motion states end in). */
#define RETURN_TO_ACTION_ONE_IDLE(o, blend) \
    (o)->unk54F = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, blend); \
    activate_actor_animation_track_banks(o)

/* Starts motion 0x1010 and holds it, ticking the animation. */
void actor_action_one_state4a_motion1010_hold(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        Char_StartMotion(o, 0x1010, 0.0f, 30.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Starts motion 0x205F and holds it, ticking the animation. */
void actor_action_one_state34_motion205f_hold(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x205F, 0.0f, 6.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    }
}

/* Plays motion 0x204D, then returns the actor to its idle state when it ends. */
void actor_action_one_state20_motion204d(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x11;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x204D, 0.0f, 3.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        }
        break;
    }
}

u8 func_00550F10(s32 which, DrawObjFull *o);

void actor_action_one_state0f_motion205d(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        switch (func_00550F10(0, o)) {
        case 0:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(o, o->unkBA8);
            o->act[2] = 2;
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        break;
    }
}

void actor_action_one_state10_motion205e(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 3;
        }
        break;
    case 3:
        switch (func_00550F10(1, o)) {
        case 0:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(o, o->unkBA8);
            o->act[2] = 2;
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        break;
    }
}

/* Plays motion 0x204C, then returns the actor to its idle state when it ends. */
void actor_action_one_state1c_motion204c(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xE;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x204C, 0.0f, 3.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        }
        if (o->unk1E4 >= 5.0f && o->unk1E4 < 42.0f) {
            o->unk54A |= 4;
        }
        break;
    }
}

/* Plays motion 0x2018, then returns the actor to its idle state when it ends. */
void actor_action_one_state46_motion2018(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x1D;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2018, 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
    default:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Plays motion 0x2057, then at the end of its animation plays motion 0x2051 and returns the actor to action 1. */
void actor_action_one_state25_completion(DrawObjFull *o) {
    u8 cond = o->unkB9B;

    o->unk54A |= 0xD;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x15;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x2057, 0.0f, 4.0f);
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        if (((s8 *)o->unk204)[13] & 0x40) {
            o->unkB9B = 0;
            Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
            o->unkB9B = cond;
            activate_actor_animation_track_banks(o);
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

s16 Char_GetTurnSpeed(DrawObjFull *o);

void actor_action_one_states4b_4c_turn(DrawObjFull *o) {
    s16 motion;

    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x4B:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x4C:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        motion = o->act[1] == 0x4B ? 0x1013 : 0x1014;
        Char_StartMotion(o, motion, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void actor_action_one_states53_54_55(DrawObjFull *o) {
    o->unk54A |= 0x10;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x53:
        break;
    case 0x54:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    case 0x55:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->unk54F = 0x23;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        if (o->unk520 != 0x1012) {
            Char_StartMotion(o, 0x1012, 0.0f, 30.0f);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}


void actor_action_one_state56_align_mode0(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1016, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}


void actor_action_one_state57_align_mode3(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Char_StepToDoorSpot(o, 3);
        break;
    default:
        if (Char_StepToDoorSpot(o, 3)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1017, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        break;
    }
}

void actor_action_one_state59_motion101a(DrawObjFull *o) {
    o->unk54A |= 0x10;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unk31[1] = D_0030659C[0] ? 5 : 10;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x101A, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void actor_action_one_state5a_halfturn(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x101B, 0.0f, 20.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000; /* match: the halfturn adds the signed immediate */
        Char_StartMotion(o, 0x101C, 0.0f, 0.0f);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8)) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void actor_action_one_state39_anchor(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xF;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[3] = 0;
        FIELD(o, f32, 0x38) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0x40) = FIELD(o, f32, 0xAC4);
        o->unk92 = FIELD(o, s32, 0xAC8);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    }
}

void actor_action_one_state1e_motion_three(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        o->unk54F = 0xF;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[3] = 0;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203C, 0.0f, 3.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203F, 0.0f, 3.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2042, 0.0f, 3.0f);
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        or_primary_animation_track_flags_82(o);
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

void actor_action_one_states48_49_direct(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x20;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x48:
            FIELD(o, u8, 0xCE0) = 0;
            FIELD(o, u8, 0xCE1) = (u8)o->unkB99 != 0;
            or_primary_animation_track_flags_82(o);
            initialize_each_bank_track_and_store_motion_selector_candidate(o, o->motions[1], FIELD(o, s16, 0x522), 0.0f, 0.0f);
            break;
        case 0x49:
            FIELD(o, u8, 0xCE0) = 0;
            FIELD(o, u8, 0xCE1) = 10;
            or_primary_animation_track_flags_82(o);
            initialize_each_bank_track_and_store_motion_selector_candidate(o, o->motions[2], FIELD(o, s16, 0x522), 0.0f, 0.0f);
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            if (FIELD(o, s8, 0x1F0) == 0) {
                FIELD(o, u8, 0xFB8)++;
            }
        }
        break;
    }
}

void actor_action_one_state1d_motion_three(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xF;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->act[3] = 0;
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = o->unk38[1];
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 0xA;
    case 0xA:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203A, 0.0f, 3.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203D, 0.0f, 3.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2040, 0.0f, 3.0f);
            break;
        }
        break;
    case 0xB:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 0xC:
        o->act[2] = 0x14;
        o->unkBA8 = 1.0f;
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(o);
        o->unk92 += -0x8000;
        break;
    case 0x14:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    }
}

void actor_action_one_state1b_root_distance(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unkBA4 |= 0x40;
    o->unk31[1] = 0xFF;
    o->unkBA0 |= 0x20000000;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0xD;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unkBA0 |= 0x20000;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x204B, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        FIELD(o, f32, 0xC40) = FIELD(o, f32, 0x4E4);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        FIELD(o, f32, 0xC40) += FIELD(o, f32, 0x4E4);
        if (!(flAbs(FIELD(o, f32, 0xC40)) < 120.0f)) {
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotion(o, 0x2024, 0.0f, 10.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            request_matching_category_four_callback_phase_five_candidate(o);
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        if (is_locally_controlled_actor(o) == 1) {
            FIELD(o, u8, 0xFAA) = 0;
        }
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

/* Plays motion 0x2017, then returns the actor to its idle state when it ends or passes frame 18. */
void actor_action_one_state31_motion2017(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unk54F = 0x19;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        Char_StartMotion(o, 0x2017, 0.0f, 10.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        if (!(o->unk1E4 < 18.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
    default:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

void actor_action_one_states45_5c_consume(DrawObjFull *o) {
    f32 left;

    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->unk54F = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, D_0030659C[0] ? 0xF : 0x1E);
        o->unkBA8 = 1.0f;
        o->act[2]++;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, (s16)(o->act[1] == 0x45 ? 0x205D : 0x205E), 0.0f, 6.0f);
        activate_actor_animation_track_banks(o);
        FIELD(o, f32, 0xC48) = FIELD(o, f32, 0xACC);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        /* match: the first read at 0xC48 as an integer address keeps the later store from sharing its base */
        left = *(f32 *)((s32)o + 0xC48) - flAbs(FIELD(o, f32, 0x4E8));
        FIELD(o, f32, 0xC48) = left;
        if (left <= 0.0f) {
            o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
            o->act[0] = 1;
            o->act[1] = 0x34;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    }
}

void actor_action_one_state62_class(DrawObjFull *o) {
    u8 cond = o->unkB9B;
    u16 m;

    if (o->unkBA0 & 8) {
        cond = 3;
    }
    o->unk54A |= 0x18;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x29;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        m = D_006E77B0[o->unkB9C][cond];
        if (m == 0x2050) {
            RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        } else {
            Char_StartMotion(o, (s16)m, 0.0f, 20.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        RETURN_TO_ACTION_ONE_IDLE(o, 16.0f);
        break;
    }
}

void save_actor_height_in_four_slot_bookmark_candidate(DrawObjFull *o);
void request_actor_surface_sound(DrawObjFull *o, s32 a);
void spawn_actor_surface_height_effects_by_mode_candidate(DrawObjFull *o, s32 a);

void actor_action_one_state2d_snap(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        *(Vec3 *)o->unk38 = *(Vec3 *)((u8 *)o + 0xABC);
        Char_SaveStart(o);
        start_actor_ce8_highbyte_increase(o, 0, D_0030659C[0] ? 0xF : 0x1E);
    case 1:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x2054, 0.0f, 0.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 3:
    case 0xFF:
        o->unk31[1] = D_0030659C[0] ? 0x1E : 0x3C;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        if (FIELD(o, s8, 0x1F1) & 0x40) {
            RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        } else {
            RETURN_TO_ACTION_ONE_IDLE(o, 0.0f);
        }
        break;
    }
}

void actor_action_one_state58_vertical(DrawObjFull *o) {
    o->unk54A |= 0x17;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x21;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        save_actor_height_in_four_slot_bookmark_candidate(o);
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1018, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        /* match: the first read at 0x170 as an integer address keeps the later read from sharing its base */
        if (o->unk38[1] + FIELD(o, f32, 0x4E8) <= *(f32 *)((s32)o + 0x170)) {
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            o->unk38[1] = FIELD(o, f32, 0x170);
            o->act[2]++;
            request_actor_surface_sound(o, 2);
        }
        break;
    case 4:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, 0x1019, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        spawn_actor_surface_height_effects_by_mode_candidate(o, 1);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(DrawObjFull *o, u8 model);

void actor_action_one_state18_align(DrawObjFull *o) {
    o->unk54A |= 0xD;
    o->unkBA4 |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        FIELD(o, f32, VER(0xC34, 0xC44)) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, VER(0xC3C, 0xC4C)) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, VER(0xC38, 0xC48)) = o->unk38[1];
        FIELD(o, s16, VER(0xC4C, 0xC5C)) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 1);
        o->unkBA0 |= VER(0x10000, 0x2000000);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 2;
            o->unk54F = 0xA;
        }
        break;
    case 2:
        o->act[2]++;
        o->unk54F = 0xA;
        *(Vec3 *)o->unk38 = *(Vec3 *)((u8 *)o + VER(0xC34, 0xC44));
        o->unk92 = FIELD(o, s16, VER(0xC4C, 0xC5C));
        o->unkBA8 = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E78F0[o->unkAB9].motion, 0.0f, 4.0f);
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->unkAB9].frame[(u8)o->unkB99], o->unkBA8)) {
            select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(o, o->unkABB);
        }
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unkBA0 &= ~VER(0x10000, 0x2000000);
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

typedef struct MotRec {
    s32 motion;
    f32 start;
    f32 blend;
} MotRec;
extern MotRec D_006DF0A0[];
extern MotRec D_006DF0C0[];

void actor_action_one_states21_22_motion(DrawObjFull *o) {
    o->unk54A |= 0xD;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x21:
            o->unk54F = 0x12;
            FIELD(o, MotRec *, 0xB8C) = D_006DF0A0;
            break;
        case 0x22:
            o->unk54F = 0x13;
            FIELD(o, MotRec *, 0xB8C) = D_006DF0C0;
            break;
        }
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        /* match: the record pointer is read through an integer address, so no register keeps it across the calls */
        Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + 0xB8C))->motion, (*(MotRec **)((s32)o + 0xB8C))->start, (*(MotRec **)((s32)o + 0xB8C))->blend);
        FIELD(o, MotRec *, 0xB8C) += 1;
        if (FIELD(o, u8, 3) != D_0048BF60.unk1D) {
            FIELD(o, s16, 0xC4E) = 0;
            o->unkC = 0;
        }
        break;
    case 3:
        if (o->unkC != 0) {
            o->unkC--;
            o->unk92 += FIELD(o, s16, 0xC4E);
        }
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            if ((*(MotRec **)((s32)o + 0xB8C))->motion == 0xFFFF) {
                o->act[2]++;
            } else {
                Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + 0xB8C))->motion, (*(MotRec **)((s32)o + 0xB8C))->start, (*(MotRec **)((s32)o + 0xB8C))->blend);
                FIELD(o, MotRec *, 0xB8C) += 1;
            }
        }
        break;
    case 5:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

s32 is_session_submode_1_or_2(void);
s32 test_first_room_owner_by_session_mode(u8 player);
void decrement_room_grid_object_capacity(u8 id);
void increment_room_grid_object_capacity(u8 id);
f32 RoomObj_GetLift(u8 i);

void actor_action_one_state37_disable(DrawObjFull *o) {
    o->unk54A |= 0xF;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        o->unk92 = (s16)o->act[3] << 8;
        o->act[2] = 2;
    case 2:
        o->act[2]++;
        o->unkBA0 &= ~0x4000;
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(FIELD(o, u8, 3))) {
            decrement_room_grid_object_capacity(FIELD(o, u8, 0xCB0));
        }
        switch ((u32)RoomObj_GetLift(FIELD(o, u8, 0xCB0))) {
        case 100:
            o->unkBA8 = 1.0f;
            Char_StartMotion(o, 0x202C, 0.0f, 0.0f);
            break;
        case 200:
            o->unkBA8 = 1.0f;
            Char_StartMotion(o, 0x2054, 0.0f, 0.0f);
            break;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
            FIELD(o, u8, 0xCB0) = 0;
        }
        break;
    case 4:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
}

void set_actor_room_grid_object_approach_coordinate_and_facing_candidate(DrawObjFull *o, u8 id);

void actor_action_one_state36_align(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unkBA8 = 1.0f;
        /* match: the first stores at 0xABC and 0xAC4 as integer addresses, so the reads below do not share a base register */
        *(f32 *)((s32)o + 0xABC) = o->unk38[0];
        *(f32 *)((s32)o + 0xAC4) = o->unk38[2];
        FIELD(o, u8, 0xC76) = o->act[3];
        set_actor_room_grid_object_approach_coordinate_and_facing_candidate(o, FIELD(o, u8, 0xCB0));
        FIELD(o, f32, 0xC34) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC3C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC38) = o->unk38[1];
        FIELD(o, s16, 0xC4C) = FIELD(o, s32, 0xAC8);
        o->act[3] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
    case 1:
        if (Char_StepToDoorSpot(o, 0)) {
            if (is_session_submode_1_or_2() == 1) {
                o->act[2] = 2;
                o->unkC = 0x12C;
            } else {
                o->act[2] = 4;
            }
        }
        break;
    case 2:
        o->act[2]++;
        Char_StartMotion(o, 0x2001, 0.0f, 6.0f);
        break;
    case 3:
        tick_actor_animation_tracks_candidate(o, o->unkBA8);
        break;
    case 4:
        o->act[2]++;
        o->unk54F = 0xB;
        o->unkBA0 |= 0x4000;
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(FIELD(o, u8, 3))) {
            increment_room_grid_object_capacity(FIELD(o, u8, 0xCB0));
        }
        switch ((u32)RoomObj_GetLift(FIELD(o, u8, 0xCB0))) {
        case 100:
            o->unkBA8 = 1.0f;
            Char_StartMotion(o, 0x202B, 0.0f, 0.0f);
            break;
        case 200:
            o->unkBA8 = 1.0f;
            Char_StartMotion(o, 0x2053, 0.0f, 0.0f);
            break;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 6:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}

void Char_RunKindStep(DrawObjFull *o);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void dispatch_actor_secondary_action_immediately_candidate(DrawObjFull *o);

/* Moves the actor from action 1 to action 2 and then runs its secondary action once. */
void tick_FB7_nine_enter_action_two_and_acknowledge_dispatch_phase_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] != 2) {
            if (o->act[0] == 1) {
                o->act[0] = 2;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                o->wayStep = 3;
            }
        }
        break;
    case 2:
        dispatch_actor_secondary_action_immediately_candidate(o);
    case 3:
        o->unkFCC = 0;
        break;
    }
}

/* Starts a zone action for the actor, then runs its step until the actor reaches substate 0 or 0x34. */
void tick_FB7_six_interaction_request_and_substate_completion_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        Char_DoZoneAction(o, 1);
        Char_RunKindStep(o);
    case 2:
        Char_RunKindStep(o);
        switch (o->act[1]) {
        case 0:
        case 0x34:
            o->wayStep++;
            o->unkFCC = 0;
            break;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        break;
    }
}

/* Puts the actor in action 1, substate 0x48 or 0x49 by a flag, then runs its secondary action. */
void tick_FB7_eight_action_one_48_or_49_with_command_halfword_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
#ifdef VERSION_F2
        if (FIELD(o, s8, 0x1167) == 0) {
#else
        FIELD(o, s16, 0x522) = FIELD(o, s16, 0xFD4);
        if (FIELD(o, s8, 0x1155) == 0) {
#endif
            o->act[0] = 1;
            o->act[1] = 0x48;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            o->act[0] = 1;
            o->act[1] = 0x49;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
    case 2:
        dispatch_actor_secondary_action_immediately_candidate(o);
        break;
    case 3:
        o->unkFCC = 0;
        break;
    }
}

/* Puts an actor in action 2 into substate 7 and runs it until it is back in action 1. */
void tick_FB7_eleven_action_two_substate_seven_until_return_to_action_one_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            o->act[0] = 2;
            o->act[1] = 7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            o->wayStep = 4;
        }
        break;
    case 2:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[0] == 1) {
            o->wayStep++;
        }
        break;
    case 3:
        dispatch_actor_secondary_action_immediately_candidate(o);
    case 4:
        o->unkFCC = 0;
        break;
    }
}

void select_resource_use_action_from_quantity_class_template_and_character_flags(DrawObjFull *o);

void tick_FB7_ten_action_two_refresh_then_wait_for_substate_one_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            select_resource_use_action_from_quantity_class_template_and_character_flags(o);
            o->wayStep = 3;
        } else if (o->act[0] == 1) {
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            o->wayStep = 5;
        }
        break;
    case 2:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[1] == 1) {
            select_resource_use_action_from_quantity_class_template_and_character_flags(o);
            o->wayStep++;
        }
        break;
    case 3:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[1] == 1) {
            o->wayStep++;
        }
        break;
    case 4:
        dispatch_actor_secondary_action_immediately_candidate(o);
    case 5:
        o->unkFCC = 0;
        break;
    }
}

s32 classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(DrawObjFull *o, s16 ang, s16 w);

void tick_FB7_thirteen_align_explicit_command_yaw_and_clear_acknowledgement_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, (s16)o->unkFF4, 0x400);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, (s16)o->unkFF4, 0x400);
        if (o->act[1] == 3) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
        o->unkFCC = 0;
        break;
    }
}

u8 Char_GetStepToward(DrawObjFull *o, f32 *to, s16 tol);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *to);
void Char_TurnToward(DrawObjFull *o, s32 a);

void tick_FB7_two_point_approach_using_substate_six_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->unkFDC, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->unkFDC, 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, o->unkFDC) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 1);
        Char_RunKindStep(o);
        break;
    }
}

void tick_FB7_seven_reverse_point_approach_then_face_away_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->unkFDC, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 3;
            o->act[1] = 0x15;
            break;
        case 1:
            o->wayStep = 2;
            o->act[1] = 2;
            break;
        case 2:
            o->wayStep = 2;
            o->act[1] = 1;
            break;
        case 0x15:
            o->wayStep = 4;
            o->act[1] = 9;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = Char_GetStepToward(o, o->unkFDC, 0x600);
        switch (o->act[1]) {
        case 3:
            o->act[1] = 0x15;
            break;
        case 1:
            o->act[1] = 2;
            break;
        case 2:
            o->act[1] = 1;
            break;
        case 0x15:
            o->act[1] = 9;
            o->act[3] = 0;
            o->act[2] = 0;
            o->wayStep = 4;
            break;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 9;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        if (Char_GetFloorDistance(o, o->unkFDC) < 20.0f) {
            o->unkFCC = 0;
        }
        Char_TurnToward(o, 2);
        Char_RunKindStep(o);
        break;
    }
}

void tick_FB7_fifteen_classify_command_yaw_then_point_steer_substate_six_candidate(DrawObjFull *o) {
    u8 before = o->act[1];

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, (s16)o->unkFF4, 0x600);
        switch (o->act[1]) {
        case 3:
            o->wayStep = 4;
            o->act[1] = 6;
            break;
        case 1:
            o->wayStep = 2;
            break;
        case 2:
            o->wayStep = 2;
            break;
        case 0x15:
            o->wayStep = 3;
            break;
        }
        if (o->act[1] != before) {
            o->act[3] = 0;
            o->act[2] = 0;
            Char_RunKindStep(o);
        }
        break;
    case 2:
        Char_RunKindStep(o);
        o->act[0] = 1;
        o->act[1] = classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(o, (s16)o->unkFF4, 0x600);
        if (o->act[1] == 3) {
            o->act[1] = 6;
        }
        if (o->act[1] == 6) {
            o->wayStep = 4;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        if (o->act[1] != 0x15) {
            o->wayStep = 4;
            o->act[0] = 1;
            o->act[1] = 6;
            o->act[3] = 0;
            o->act[2] = 0;
        }
        break;
    case 4:
        Char_TurnToward(o, 1);
        Char_RunKindStep(o);
        break;
    }
}

s32 Char_PickAimTarget(DrawObjFull *o);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);

#if defined(VERSION_F2) && defined(NON_MATCHING) /* draft: with Char_LeanToAim expanded inline at its three sites it is 8 words off (the original tests the NULL id twice and jumps straight to the end of the case) */
DrawObjFull *func_0063E0D0(u8 id);
void func_0034A0E0(DrawObjFull *o, u16 bone, DrawObjFull *p, u16 pbone, s16 *ang);
s32 func_00346C50(const f32 *a, const f32 *b);

/* Turns the character's gun elevation toward its aim target, within +-0x2000. */
static void Char_LeanToAim(DrawObjFull *o) {
    s16 ang[4];
    DrawObjFull *target;

    target = o->unkCDC == 0xFF ? NULL : func_0063E0D0(o->unkCDC);
    if (target != NULL) {
        func_0034A0E0(o, 0xB, target, target->unk550[1], ang);
        o->unkBC8 = ang[0];
        if (o->unkBC8 > 0x2000) {
            o->unkBC8 = 0x2000;
        }
        if (o->unkBC8 < -0x2000) {
            o->unkBC8 = -0x2000;
        }
    }
}

/* Repeats the aimed action on its target: File 2 also keeps the gun turned toward the target. */
void tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate(DrawObjFull *o) {
    DrawObjFull *target;

    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            o->unk24 = Char_PickAimTarget(o);
            if (o->act[1] == 1) {
                select_resource_use_action_from_quantity_class_template_and_character_flags(o);
                o->wayStep = 3;
            } else {
                o->act[0] = 2;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
        } else if (o->act[0] == 1) {
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            o->wayStep = 7;
        }
        break;
    case 2:
        Char_LeanToAim(o);
        target = func_0063E0D0(o->unkCDC);
        if (target != NULL) {
            o->unk92 = func_00346C50(o->unk38, target->unk38);
        }
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[1] == 1) {
            select_resource_use_action_from_quantity_class_template_and_character_flags(o);
            o->wayStep++;
        }
        break;
    case 3:
        Char_LeanToAim(o);
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[1] == 1) {
            o->wayStep++;
        }
        if (o->act[0] == 1) {
            if (o->act[1] == 0x3F) {
                o->wayStep = 8;
            }
        }
        break;
    case 4:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (--((Npc *)o)->unk113C != 0) {
            select_resource_use_action_from_quantity_class_template_and_character_flags(o);
            o->wayStep = 3;
            o->unk24 = Char_PickAimTarget(o);
            Char_LeanToAim(o);
        } else {
            o->wayStep++;
            o->act[0] = 2;
            o->act[1] = 7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    case 5:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[0] == 1) {
            o->wayStep++;
        }
        break;
    case 6:
        dispatch_actor_secondary_action_immediately_candidate(o);
    case 7:
        o->unkFCC = 0;
        break;
    case 8:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[1] != 0x3F) {
            o->wayStep = 0;
        }
        break;
    }
}
#else
void tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate(DrawObjFull *o) {
    switch (o->wayStep) {
    case 0:
        o->wayStep++;
    case 1:
        o->wayStep++;
        if (o->act[0] == 2) {
            o->unk24 = Char_PickAimTarget(o);
            if (o->act[1] == 1) {
                select_resource_use_action_from_quantity_class_template_and_character_flags(o);
                o->wayStep = 3;
            } else {
                o->act[0] = 2;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
        } else if (o->act[0] == 1) {
            o->act[0] = 2;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            o->wayStep = 7;
        }
        break;
    case 2:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[1] == 1) {
            select_resource_use_action_from_quantity_class_template_and_character_flags(o);
            o->wayStep++;
        }
        break;
    case 3:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[1] == 1) {
            o->wayStep++;
        }
        if (o->act[0] == 1) {
            if (o->act[1] == 0x3F) {
                o->wayStep = 8;
            }
        }
        break;
    case 4:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (--FIELD(o, u8, 0x113C) != 0) {
            select_resource_use_action_from_quantity_class_template_and_character_flags(o);
            o->wayStep = 3;
            o->unk24 = Char_PickAimTarget(o);
        } else {
            o->wayStep++;
            o->act[0] = 2;
            o->act[1] = 7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    case 5:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[0] == 1) {
            o->wayStep++;
        }
        break;
    case 6:
        dispatch_actor_secondary_action_immediately_candidate(o);
    case 7:
        o->unkFCC = 0;
        break;
    case 8:
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[1] != 0x3F) {
            o->wayStep = 0;
        }
        break;
    }
}

#endif
