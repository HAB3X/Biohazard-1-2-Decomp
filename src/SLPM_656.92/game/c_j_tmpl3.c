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
void Nav_GetNodePos(u8 *route, u8 node);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void activate_actor_animation_track_banks(Thing *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *o);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *o, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(Thing *o, f32 speed);
void f2_func_0062DAE0(Thing *t);
s32 func_00630940(Thing *t);
void func_006C4410(Thing *t);
void func_006050D0(Thing *t);
void func_005E94F0(Thing *t, s32 a, s32 b);
void func_00615C90(Thing *t);
void func_005E8D90(Thing *t);
extern u8 D_24B1D0;

void func_0062A430(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 7);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            f2_func_0062DAE0(t);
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

void func_006D3F40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, s16, 0xC) = 0xB4 / D_24B1D0;
        break;
    case 1:
        if (--FIELD(t, s16, 0xC) <= 0) {
            func_006C4410(t);
            func_006050D0(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (D_00306590.unk1A < 0x15 || D_00306590.unk1A > 0x17) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}

void func_00584F80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x14, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x11, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

void func_005E8CB0(Thing *t) {
    FIELD(t, s16, 0x546) = 5;
    FIELD(t, u8, 0xBBD) = 1;
    FIELD(t, u8, 0x32) = 0xFF;
    FIELD(t, u32, 0xCB0) |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_005E94F0(t, 0xD, 0);
        FIELD(t, u8, 0xC48) = 0;
        Nav_GetNodePos((u8 *)t + 0xC60, (u8)flGetHierarchySI((f32 *)((u8 *)t + 0x38), -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        func_00615C90(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005E8D90(t);
        }
        break;
    }
}
