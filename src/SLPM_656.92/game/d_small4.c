/* GAME.BIN, File 2: actor step handlers that start a motion, wait out a timer and hand over, between 0x5C0000 and
   0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"

extern ActorD D_00476DD0[];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(ActorD *a, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(ActorD *a, s32 act, s32 step);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(ActorD *a, s32 motion);
void func_006050D0(ActorD *a);
void func_006290E0(ActorD *a, s32 act, s32 step);
s32 Char_IsOutOfGame(ActorD *a, s32 x);
void Char_SaveStart(ActorD *a);
void Char_StartMotion(ActorD *a, s16 id, f32 start, f32 blend);
void serialize_actor_state_message_candidate(ActorD *a, s32 x);
void Char_RunAction(ActorD *a);
s32 Char_CheckZonesAndIdle(ActorD *a);
void request_mode2_spk_text_with_sixty_lifetime_and_priority_one(s32 id);
s32 animation_event_crosses_frame_candidate_00543460(ActorD *a, u8 layer, f32 frame, f32 speed);
u16 func_001ADEF0(s32 n);
void func_001B85B0(ActorD *a, s32 x, s32 y);
void request_spatial_actor_sound_in_bank_twelve_candidate(ActorD *a, s32 bank, s32 id);
s32 test_actor_category_two_substate_forty_one_candidate(ActorD *a);

/* Step handler: step 0 starts motion 0x2C and activates the track banks, step 1 counts the timer at 0xE down and hands
   over to action 4, step 1 when it runs out; step 5 restarts motion 0x2C. */
void func_005FB7A0(ActorD *a) {
    s16 left;

    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x2C, 0.0f);
        activate_actor_animation_track_banks(a);
        func_006050D0(a);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 1);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 1;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x2C, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* The same step handler with motion 0x30, handing over to action 4, step 5. */
void func_005FBBF0(ActorD *a) {
    s16 left;

    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x30, 0.0f);
        activate_actor_animation_track_banks(a);
        func_006050D0(a);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(a, 4, 5);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 1;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(a, 0x30, 0.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* The same step handler for the kind that also clears its target (byte 0x32 to 0xFF) and uses motion 0x27. */
void func_0062D320(ActorD *a) {
    s16 left;

    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x27);
        activate_actor_animation_track_banks(a);
        func_006050D0(a);
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            func_006290E0(a, 4, 1);
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    case 5:
        a->act[2] = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(a, 0x27);
        activate_actor_animation_track_banks(a);
        break;
    }
}

/* Tells whether the actor in table slot `slot` can be picked: 1 when it is in the same room, in the game, not flagged
   0x8 or 0x10000, not in category state 41, not holding 0xA and with a colour byte set; -1 otherwise. */
s32 func_006128C0(ActorD *a, s16 slot) {
    ActorD *e = &D_00476DD0[slot];

    if (e->unk1E2 != a->unk1E2) {
        return -1;
    }
    if (Char_IsOutOfGame(e, 0) != 0) {
        return -1;
    }
    if (e->unkBB8.word & 8) {
        return -1;
    }
    if (test_actor_category_two_substate_forty_one_candidate(e) != 0) {
        return -1;
    }
    if (e->unkBBC.word & 0x10000) {
        return -1;
    }
    if (e->unk54B == 0xA) {
        return -1;
    }
    if (e->unkBE8 != 0) {
        return -1;
    }
    if ((e->unkCF0 & 0xFF000000) == 0) {
        return -1;
    }
    return 1;
}

/* When the actor's fourth action byte is 1, the value at 0xC58 has not passed the one at 0x4EC and one of the buttons
   0xF3F is held, sets flag 0x20, enters action 1, step 1 with motion 0x2050, sends the state and runs the action;
   returns 1 when it did. */
s32 f2_func_006214C0(ActorD *a) {
    switch (a->act[3]) {
    case 1:
        if (a->unkC58 - a->unk4EC <= 0.0f && (a->unkF90 & 0xF3F)) {
            a->unkCEA |= 0x20;
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
            serialize_actor_state_message_candidate(a, 1);
            Char_RunAction(a);
            return 1;
        }
    }
    return 0;
}

/* Plays a sound for the actor once its animation event crosses `frame`: func_001B85B0 with the kind (2 for kind 4),
   then the spatial sound bank entry 4 for kind 2, 2 or 3 for kind 1 and 0 or 1 otherwise. */
void func_005E04D0(s32 frame, ActorD *a, s32 kind, f32 speed) {
    s32 var;

    if (animation_event_crosses_frame_candidate_00543460(a, 0, (f32)frame, speed)) {
        if (kind == 4) {
            func_001B85B0(a, 2, 0);
        } else {
            func_001B85B0(a, (s8)kind, 0);
        }
        if (kind == 2) {
            var = 4;
        } else if (kind == 1) {
            var = (func_001ADEF0(1) & 1) + 2;
        } else {
            var = func_001ADEF0(1) & 1;
        }
        request_spatial_actor_sound_in_bank_twelve_candidate(a, var, 0);
    }
}

/* In action 3, step 2 either raises the actor's gauge at 0xBD4 by 10 (to at most 100) and asks for text 0x16, or clears it
   and asks for 0x17, by a coin flip; returns 1 when it did, or when the zone and idle check passes for a kind 0 actor. */
s32 func_006049E0(ActorD *a) {
    u8 reset;

    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (a->act[2] != 3) {
        return 0;
    }
    /* match: the conditional form puts the flag in the original's register; `== 0` does not. */
    reset = (func_001ADEF0(1) & 1) ? 0 : 1;
    if (reset != 0) {
        a->unkBD4 = a->unkBD4 + 10.0f;
        if (!(a->unkBD4 <= 100.0f)) {
            a->unkBD4 = 100.0f;
        }
    } else {
        a->unkBD4 = 0.0f;
    }
    if (reset != 0) {
        request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0x16);
    } else {
        request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0x17);
    }
    return 1;
}

/* When flag 0x80 of the actor's byte at 0xCEA is set and one of the buttons 0xF3F is held, sets flag 0x20, enters
   action 1 with motion 0x2050, sends the state and runs the action; returns 1 when it did. */
s32 func_00620160(ActorD *a) {
    if (a->unkCEA & 0x80) {
        if (a->unkF90 & 0xF3F) {
            a->unkCEA |= 0x20;
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
            serialize_actor_state_message_candidate(a, 1);
            Char_RunAction(a);
            return 1;
        }
    }
    return 0;
}