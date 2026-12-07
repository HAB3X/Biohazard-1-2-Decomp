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
#include "task.h"

extern u8 D_006DC188[];
extern u8 D_006DC190[];
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void or_primary_animation_track_flags_82(DrawObjFull *o);
extern u8 D_006DC3B0[];
extern u8 D_006DC3B8[];
extern u8 D_006DC220[];
void func_00540750(DrawObjFull *o);
extern u8 D_006DC390[];
extern u8 D_006DC3A0[];
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
extern u8 D_0023AC48;
extern u8 D_006D5960[];
extern u8 D_0023AC60[];
extern u8 D_006D57D0[];
void func_00558440(DrawObjFull *o);
extern u8 D_006DC390[];
extern u8 D_006DC3A0[];
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
extern u8 D_0023AC58;
extern u8 D_006DC4B0[];
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(DrawObjFull *o, s32 a);
extern u8 D_006DC440[];
extern u8 D_006DC448[];
extern u8 D_006DC450[];
s16 Char_GetTurnSpeed(DrawObjFull *o);
extern u8 D_006DC410[];
extern u8 D_006DC418[];
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
extern u8 D_006DC390[];
extern u8 D_006DC3A0[];
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void actor_action_two_state11_descriptor710388_completion_candidate(DrawObjFull *o);
void actor_action_two_state15_descriptor_hold_and_exit_candidate(DrawObjFull *o);
void actor_action_two_state18_frame16_resource_request_candidate(DrawObjFull *o);
void align_state64_play_two_descriptors_turn_and_enter34_candidate(DrawObjFull *o);
void clear_interaction_flags_play_ab9_pair_descriptor_plus_two_and_return_candidate(DrawObjFull *o);
void func_005FABC0(DrawObjFull *o);
void hold_visual1e_secondary_descriptor_then_external_ff_release_candidate(DrawObjFull *o);
void initialize_numeric_action27_contact_alignment_then_tick_selected_motion(DrawObjFull *o);
void loop_ab9_pair_descriptor_plus_three_candidate(DrawObjFull *o);
void play_ab9_pair_descriptor_plus_four_then_return_base_candidate(DrawObjFull *o);
void play_hidden_flag_action30_descriptor709290_then_enter_secondary_c8(DrawObjFull *o);
void play_visual36_descriptors125_126_then_return_base_candidate(DrawObjFull *o);
void play_visual42_descriptore3_at_unit_rate_then_return_base_candidate(DrawObjFull *o);
void steer_states77_78_79_and_advance_descriptor2de_candidate(DrawObjFull *o);
void steer_states7a_7b_7c_and_advance_descriptor2df_candidate(DrawObjFull *o);

void actor_action_two_state11_descriptor710388_completion_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x80;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, 0xBE0) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0023AC60);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void actor_action_two_state15_descriptor_hold_and_exit_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x41;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC440);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xA;
        }
        break;
    case 0xA:
        FIELD(o, u8, 0x54B) = 0x41;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, 0xBE0) = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC448);
        activate_actor_animation_track_banks(o);
        break;
    case 0xB:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC450);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void actor_action_two_state18_frame16_resource_request_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x41;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        FIELD(o, s16, 0xBE0) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4B0);
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 16.0f, 1.0f)) {
            consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(o, 0);
            o->act[2] = 0xA;
        }
    case 0xA:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 0xB:
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void align_state64_play_two_descriptors_turn_and_enter34_candidate(DrawObjFull *o) {
    o->unk54A |= 0xF;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x1A;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        FIELD(o, f32, 0xC44) = FIELD(o, f32, 0xABC);
        FIELD(o, f32, 0xC4C) = FIELD(o, f32, 0xAC4);
        FIELD(o, f32, 0xC48) = FIELD(o, f32, 0x3C);
        FIELD(o, s16, 0xC5C) = FIELD(o, s32, 0xAC8);
        Char_StepToDoorSpot(o, 2);
        break;
    default:
        if (Char_StepToDoorSpot(o, 2)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC390);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000;
    case 4:
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC3A0);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 6:
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        break;
    }
}

void clear_interaction_flags_play_ab9_pair_descriptor_plus_two_and_return_candidate(DrawObjFull *o) {
    u8 base;

    base = FIELD(o, u8, 0xAB9) == 0x18 ? 0 : 5;
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x32;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        func_00540750(o);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 2) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void func_005FABC0(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x1D;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, &D_0023AC48);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void hold_visual1e_secondary_descriptor_then_external_ff_release_candidate(DrawObjFull *o) {
    u8 saved = FIELD(o, u8, 0xBB2);

    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        FIELD(o, u8, 0x54B) = 0x1E;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        FIELD(o, f32, 0xBC0) = 1.0f;
        o->unkB9B = 0;
        Char_StartMotion(o, 0x2051, 0.0f, -12.0f);
        o->unkB9B = saved;
        Char_StartMotionRef(o, 0.0f, -12.0f, D_006DC410);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
    case 3:
        tick_actor_animation_tracks_candidate(o, FIELD(o, f32, 0xBC0));
        break;
    case 0xFF:
        o->act[2] = 4;
        FIELD(o, f32, 0xBC0) = 1.0f;
        o->unkB9B = 0;
        Char_StartMotion(o, 0x2051, 0.0f, 0.0f);
        o->unkB9B = saved;
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006DC418);
        break;
    case 4:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (FIELD(o, s8, 0x211) & 0x40) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        Char_StartMotion(o, 0x2051, 0.0f, -18.0f);
        activate_actor_animation_track_banks(o);
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void initialize_numeric_action27_contact_alignment_then_tick_selected_motion(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x27;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
        func_00558440(o);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D57D0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void loop_ab9_pair_descriptor_plus_three_candidate(DrawObjFull *o) {
    u8 base;

    base = FIELD(o, u8, 0xAB9) == 0x18 ? 0 : 5;
    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x32;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 3) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void play_ab9_pair_descriptor_plus_four_then_return_base_candidate(DrawObjFull *o) {
    u8 base;

    base = FIELD(o, u8, 0xAB9) == 0x18 ? 0 : 5;
    o->unk54A |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x32;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC220 + (base + 4) * 8);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void play_hidden_flag_action30_descriptor709290_then_enter_secondary_c8(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    FIELD(o, u8, 0x32) = 0xFF;
    o->unk553 = 0;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x30;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5960);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0xC8;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

void play_visual36_descriptors125_126_then_return_base_candidate(DrawObjFull *o) {
    o->unk54A |= 7;
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        FIELD(o, u8, 0x54B) = 0x36;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
        o->act[2]++;
        FIELD(o, u32, 0x4E4) = 0;
        FIELD(o, u32, 0x4E8) = 0;
        FIELD(o, u32, 0x4EC) = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC3B0);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC3B8);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 5:
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void play_visual42_descriptore3_at_unit_rate_then_return_base_candidate(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        FIELD(o, u8, 0x54B) = 0x42;
        FIELD(o, u8, 0xD14) = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        FIELD(o, f32, 0xBC0) = 1.0f;
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0023AC58);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        FIELD(o, u8, 0x54B) = 0;
        FIELD(o, s16, 0x544) &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

void steer_states77_78_79_and_advance_descriptor2de_candidate(DrawObjFull *o) {
    o->unk54A |= 0x14;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x77:
        break;
    case 0x78:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x79:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x2E;
        FIELD(o, u8, 0xD14) = 1;
        Char_ClearStart(o);
        if (o->unk520 != 0x2DE) {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC188);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

void steer_states7a_7b_7c_and_advance_descriptor2df_candidate(DrawObjFull *o) {
    o->unk54A |= 0x14;
    FIELD(o, u8, 0x32) = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x7A:
        break;
    case 0x7B:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    case 0x7C:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
    case 1:
        o->act[2]++;
        o->unk54F = 0x2F;
        FIELD(o, u8, 0xD14) = 1;
        Char_ClearStart(o);
        if (o->unk520 != 0x2DF) {
            Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC190);
            activate_actor_animation_track_banks(o);
        }
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
