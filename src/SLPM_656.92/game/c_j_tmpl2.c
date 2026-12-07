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
s32 Thing_PickTarget(Thing *o, s32 a);
void activate_actor_animation_track_banks(Thing *o);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(Thing *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
u16 func_001ADEF0(s32 n);
void func_0058D2D0(Thing *t);
void func_0058D9D0(Thing *t, s32 motion, f32 start);
void func_006290E0(Thing *t, s32 act, s32 step);
void func_00658C20(Thing *t);
void func_00659EA0(Thing *t, s32 motion, f32 start);
void request_spatial_actor_sound_in_bank_twelve_candidate(Thing *o, s32 a, s32 b);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
s8 tick_actor_animation_tracks_candidate(Thing *o, f32 speed);
void func_0058D260(Thing *t);
void func_0062E1D0(Thing *t);
void func_00658A80(Thing *t);
extern u8 D_0071A075[];
extern u8 D_00386310[];

void func_006AECE0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x11, 0.0f);
        FIELD(t, s16, 0xC4C) = 0;
        D_0071A075[FIELD(t, u8, 0xBB0) * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 0);
            } else {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            }
        }
        break;
    }
}

void func_006AEFA0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x10, 0.0f);
        FIELD(t, s16, 0xC4C) = 0;
        D_0071A075[FIELD(t, u8, 0xBB0) * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 0);
            } else {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            }
        }
        break;
    }
}

void func_0062D0A0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x28);
        D_00386310[FIELD(t, u8, 0xBB0)] = 0xFF;
        FIELD(t, s16, 0xC4C) = 0;
        D_0071A075[FIELD(t, u8, 0xBB0) * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                func_0062E1D0(t);
            } else {
                func_006290E0(t, 4, 0);
            }
        }
        break;
    }
}

void func_00581CB0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x34, 0.0f);
        if (t->hp <= 0) {
            t->hp = FIELD(t, s16, 0x542);
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
        D_00386310[FIELD(t, u8, 0xBB0)] = 0xFF;
        FIELD(t, s16, 0xC4C) = 0;
        D_0071A075[FIELD(t, u8, 0xBB0) * 0x60] = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        }
        break;
    }
}

void func_00654A80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00659EA0(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->unkE <= 0) {
                func_00658A80(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            func_00658C20(t);
        }
        break;
    }
}

void func_0058BA50(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0058D9D0(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0058D260(t);
        } else if (Thing_PickTarget(t, 0xFA)) {
            func_0058D2D0(t);
            if (FIELD(t, u8, 0xBBB) == 0) {
                request_spatial_actor_sound_in_bank_twelve_candidate(t, (func_001ADEF0(1) & 1) + 4, 0);
            }
        }
        break;
    }
}
