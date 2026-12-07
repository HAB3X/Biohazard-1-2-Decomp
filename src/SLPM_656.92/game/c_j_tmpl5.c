#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
void activate_actor_animation_track_banks(Thing *o);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(Thing *t, u8 kind);
void f2_func_0062DAE0(Thing *t);
void flmatInit33(f32 *m);
void func_005D9DB0(Thing *o, s32 motion, f32 start);
void func_005E90D0(Thing *t, s32 act, s32 step);
void func_005E94F0(Thing *t, s32 a, s32 b);
s32 func_00630940(Thing *t);
void func_00701F10(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00708360(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_0070E6D0(Thing *t, s32 a, s32 b);
s8 func_0070E890(Thing *t, f32 speed);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *o);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
s8 tick_actor_animation_tracks_candidate(Thing *o, f32 speed);
void func_0070E4B0(Thing *t, s32 motion, s32 b, f32 start);
s32 func_0070F9B0(Thing *t);
void func_0070DE40(Thing *t, u8 a, u8 b);
void func_005D8CF0(Thing *t);
extern s16 D_0071A0D4[];
extern u8 D_24A590[8];
extern u8 D_24A5C8[8];
void func_00701FE0(Thing *t);
void func_00708430(Thing *t);

void func_005E6180(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0x115) &= 0xFE;
        func_005E94F0(t, 3, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            FIELD(t, s16, 0x92) += -0x8000;
            func_005E94F0(t, 4, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            FIELD(t, u8, 0x115) |= 1;
            func_005E90D0(t, 1, 2);
        }
        break;
    }
}

void func_00701AC0(Thing *t) {
    FIELD(t, s16, 0x546) = 4;
    FIELD(t, u8, 0x32) = 0xFF;
    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            FIELD(t, u8, 0xC54) = 0x3E;
        }
        t->act[2] = 1;
        if (D_0071A0D4[0] == FIELD(t, u16, 0x1F2)) {
            FIELD(t, s16, 0x92) += -0x8000;
            flmatInit33((f32 *)(*(s32 *)(*(s32 *)((u8 *)t + 0x34) + 0x824) + 0x40));
        }
        func_00701F10(t, D_24A590[FIELD(t, u8, 0xB37)], 0, 0.0f, 15.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_00701FE0(t);
        }
        break;
    }
}

void func_00707F10(Thing *t) {
    FIELD(t, s16, 0x546) = 4;
    FIELD(t, u8, 0x32) = 0xFF;
    switch (t->act[2]) {
    case 0:
        dispatch_contact_effect_for_stored_reference_and_clear_target_class_word_candidate(t, t->kind);
    case 0xFF:
        if (t->act[2] == 0xFF) {
            FIELD(t, u8, 0xC54) = 0x3E;
        }
        t->act[2] = 1;
        if (D_0071A0D4[0] == FIELD(t, u16, 0x1F2)) {
            FIELD(t, s16, 0x92) += -0x8000;
            flmatInit33((f32 *)(*(s32 *)(*(s32 *)((u8 *)t + 0x34) + 0x824) + 0x40));
        }
        func_00708360(t, D_24A5C8[FIELD(t, u8, 0xB37)], 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_00708430(t);
        }
        break;
    }
}

void func_0062A330(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, t->act[3]);
        activate_actor_animation_track_banks(t);
        if (t->act[3] != 0) {
            t->unkE = 1;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->unkE <= 0) {
                f2_func_0062DAE0(t);
            }
        } else if (func_00630940(t)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

void func_005D6F60(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0x115) &= 0xFE;
        func_005D9DB0(t, 0x11, 0.0f);
        if ((D_00306590.unk1A == 0x28 && D_00306590.unk1C == 0xC) || (D_00306590.unk1A >= 0x15 && D_00306590.unk1A < 0x18)) {
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0xCD, 1);
        } else {
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x2E, 1);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            FIELD(t, u8, 0x115) |= 1;
            func_005D8CF0(t);
        }
        break;
    }
}

void func_0070C2B0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0070E6D0(t, 0, 8);
        func_0070E4B0(t, 0x29, 4, 0.0f);
        func_0070E4B0(t, 0x29, 5, 0.0f);
        break;
    case 1:
        if (func_0070E890(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        FIELD(t, s16, 0x92) += -0x8000;
        func_0070E6D0(t, 0, 0);
        if (!(s8)func_0070F9B0(t)) {
            func_0070DE40(t, 1, t->act[3]);
        }
        break;
    }
}
