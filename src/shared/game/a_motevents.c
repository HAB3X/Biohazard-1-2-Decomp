/* GAME.BIN: the motion events of the characters' frames: which footstep, sound, attack and effect plays at which
   frame of which motion (the motion number is the halfword at 0x212). Each takes the character and the playback
   speed (f12) and hands both on. */

#include "common.h"
#include "object.h"

void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);

void dispatch_four_paired_motion_kind2_audio_schedule_sets_candidate(DrawObjFull *o, f32 speed) {
    switch (FIELD(o, u16, 0x212)) {
    case 1:
    case 0x33:
        MotEvent_Footstep(0x106, o, 2, speed);
        MotEvent_Footstep(0x13E, o, 2, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Footstep(0xF2, o, 2, speed);
        MotEvent_Footstep(0x154, o, 2, speed);
        break;
    case 3:
    case 0x35:
        MotEvent_Footstep(0x16, o, 2, speed);
        break;
    case 4:
    case 0x36:
        MotEvent_Footstep(0x16, o, 2, speed);
        break;
    }
}

void motion1_2_kind2_audio_at_variant_frame_candidate(DrawObjFull *o, f32 speed) {
    switch (FIELD(o, u16, 0x212)) {
    case 1:
    case 0x33:
        MotEvent_Footstep(0x24, o, 2, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Footstep(0x28, o, 2, speed);
        break;
    }
}

void motion1_4_node_a_effect_profile1_schedules_candidate(DrawObjFull *o, f32 speed) {
    switch (FIELD(o, u16, 0x212)) {
    case 1:
    case 0x33:
        MotEvent_Effect(0x4C, o, 0, 0xA, 1, speed);
        break;
    case 4:
    case 0x36:
        MotEvent_Effect(0x80, o, 0, 0xA, 1, speed);
        break;
    }
}

void motion1_2_paired_kind2_audio_and_effect41_candidate(DrawObjFull *o, f32 speed) {
    switch (FIELD(o, u16, 0x212)) {
    case 1:
    case 2:
        MotEvent_Footstep(0x16, o, 2, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x16, o, 0, speed);
        break;
    case 0x33:
    case 0x34:
        MotEvent_Footstep(0x18, o, 2, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x18, o, 0, speed);
        break;
    }
}

void dispatch_four_paired_motion_node14_and_random_audio_schedules_candidate(DrawObjFull *o, f32 speed) {
    switch (FIELD(o, u16, 0x212)) {
    case 1:
    case 0x33:
        MotEvent_Effect(0xA, o, 0, 0x14, 1, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Sound(0x3C, o, 2, 3, speed);
        break;
    case 6:
    case 0x38:
        MotEvent_Effect(0x64, o, 1, 0, 0, speed);
        break;
    case 3:
    case 0x35:
        MotEvent_Effect(0x42, o, 0, 0x14, 3, speed);
        break;
    }
}

void scenario1c_motion64a64b_kind0_audio_sequences_candidate(DrawObjFull *o, f32 speed) {
    switch (FIELD(o, u16, 0x212)) {
    case 0:
        break;
    case 0x64A:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x27, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x64B:
        MotEvent_Footstep(0x5D, o, 0, speed);
        MotEvent_Footstep(0x7F, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        MotEvent_Footstep(0xC5, o, 0, speed);
        MotEvent_Footstep(0xDC, o, 0, speed);
        break;
    }
}

void dispatch_three_paired_motion_node_and_audio_schedule_variants_candidate(DrawObjFull *o, f32 speed) {
    switch (FIELD(o, u16, 0x212)) {
    case 2:
    case 0x34:
        MotEvent_Sound(0x32, o, 2, 3, speed);
        MotEvent_Attack(0x32, o, 0, 0x7A, speed);
        break;
    case 5:
    case 0x37:
        MotEvent_Effect(0x4E, o, 1, 0, 0, speed);
        MotEvent_Attack(0x4E, o, 0, 0x7A, speed);
        break;
    case 8:
    case 0x3A:
        MotEvent_Effect(0x4E, o, 0, 0xF, 1, speed);
        MotEvent_Effect(0x78, o, 0, 0xF, 1, speed);
        MotEvent_Sound(0x4E, o, 2, 1, speed);
        MotEvent_Sound(0x78, o, 2, 1, speed);
        break;
    }
}

void dispatch_five_paired_motion_node15_and_flag_schedules_candidate(DrawObjFull *o, f32 speed) {
    switch (FIELD(o, u16, 0x212)) {
    case 1:
    case 0x33:
        MotEvent_Effect(0x38, o, 0, 0x15, 1, speed);
        break;
    case 4:
    case 0x36:
        MotEvent_Effect(0x60, o, 1, 0, 0, speed);
        break;
    case 0xC:
    case 0x3E:
        MotEvent_Effect(0x2E, o, 0, 0x15, 1, speed);
        break;
    case 0xF:
    case 0x41:
        MotEvent_Effect(0x50, o, 1, 0, 0, speed);
        break;
    case 0x16:
    case 0x48:
        MotEvent_Effect(0x20, o, 0, 0x15, 1, speed);
        MotEvent_Effect(0x88, o, 0, 0x15, 1, speed);
        break;
    }
}

void dispatch_six_paired_motion_node_audio_effect_schedules_candidate(DrawObjFull *o, f32 speed) {
    switch (FIELD(o, u16, 0x212)) {
    case 4:
    case 0x36:
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Attack(0xA, o, 0, 0x7A, speed);
        break;
    case 8:
    case 0x3A:
        MotEvent_Sound(0x2E, o, 2, 3, speed);
        MotEvent_Attack(0x28, o, 0, 0x7B, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Effect(0x1A, o, 0, 0x10, 1, speed);
        break;
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0xC, 1, speed);
        break;
    case 6:
    case 0x38:
        MotEvent_Effect(0x26, o, 0, 0xC, 2, speed);
        break;
    case 7:
    case 0x39:
        MotEvent_Effect(0x26, o, 0, 0x10, 2, speed);
        break;
    }
}
