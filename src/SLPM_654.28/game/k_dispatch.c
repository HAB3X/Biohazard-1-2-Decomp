/* GAME.BIN (File 1): the actors' motion crossing dispatchers: each requests the sounds, effects and collision events of
   the motion an actor plays as the motion's listed frames pass. */

#include "common.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"

extern u16 D_0023BBA4;          /* the frame counter */

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x8 - 0x0];
    u8 unk8;                    /* 0x8 */
    u8 pad9[0x92 - 0x9];
    s16 unk92;                  /* 0x92 */
    u8 pad94[0x148 - 0x94];
    u8 unk148;                  /* 0x148 */
    u8 pad149[0x1E4 - 0x149];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0x544 - 0x264];
    s16 unk544;                 /* 0x544 */
    u8 pad546[0xCE1 - 0x546];
    u8 unkCE1;                  /* 0xCE1 */
} MotionActor;

void MotEvent_Attack(s32 frame, MotionActor *t, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);
void alternate_motion3_35_node14_effect_profile1_at_frame1a_candidate(MotionActor *t);
void create_class_two_actor_callback_on_frame_crossing_candidate(s32 frame, MotionActor *t, f32 speed);
void crossing_gated_actor_action_from_saved_abb_byte_candidate(s32 frame, MotionActor *t, f32 speed);
void crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(s32 frame, MotionActor *t, s32 sound2, s32 sound, s32 alt, f32 speed);
s32 crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(s32 frame, MotionActor *t, s32 sound, s32 vary, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, MotionActor *t, s8 mode, s32 sound, f32 speed);
void crossing_gated_surface_audio_and_bank_one_variant_candidate(s32 frame, MotionActor *t, s32 kind, f32 speed);
void dispatch_eighteen_paired_motion_audio_node_effect_schedules_candidate(MotionActor *t, f32 speed);
void dispatch_five_paired_motion_node15_and_flag_schedules_candidate(MotionActor *t, f32 speed);
void dispatch_four_paired_motion_kind2_audio_schedule_sets_candidate(MotionActor *t, f32 speed);
void dispatch_four_paired_motion_node14_and_random_audio_schedules_candidate(MotionActor *t, f32 speed);
void dispatch_long_paired_motion_node_audio_and_effect41_schedules_candidate(MotionActor *t, f32 speed);
void dispatch_six_paired_motion_node_audio_effect_schedules_candidate(MotionActor *t, f32 speed);
void dispatch_three_paired_motion_node_and_audio_schedule_variants_candidate(MotionActor *t, f32 speed);
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 a, f32 speed);
void func_00578FA0(s32 frame, MotionActor *t, s32 kind, s32 unused, s32 part, f32 speed);
void motion12_44_node14_effect_profile1_at_frame12_candidate(MotionActor *t);
void motion1_2_kind2_audio_at_variant_frame_candidate(MotionActor *t, f32 speed);
void motion1_2_paired_kind2_audio_and_effect41_candidate(MotionActor *t, f32 speed);
void motion1_4_node_a_effect_profile1_schedules_candidate(MotionActor *t, f32 speed);
void motion3_35_node14_effect_profile1_at_frame1a_candidate(MotionActor *t);
void motion_event_callback_59fca0_no_op(void);
void motion_event_callback_5a04e0_no_op(void);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);
void request_spatial_actor_sound_in_bank_twelve_candidate(MotionActor *t, s32 sound, s32 a);
void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 frame, MotionActor *t, s32 a, f32 speed);

/* Plays the sounds and applies the collision and descriptor changes of the 703300 actor's motions as their listed frames pass. */
void dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0xD2:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x38, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x60, t, 0, 1, speed);
        break;
    case 0xD3:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x18, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x6E, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
        break;
    case 0x136:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 3, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3C, t, 0, 0x83, speed);
        break;
    case 0x137:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 2, 0, speed);
        break;
    case 0x140:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x33, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x7A, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x7E, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x38, t, 8, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x46, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7A, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7E, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6C, t, 8, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x70, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x7C, t, 2, 0, speed);
        break;
    case 0x141:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x33, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2E, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x7C, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6C, t, 0xC, 0, speed);
        break;
    case 0x190:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 0x30, 1, speed);
        break;
    case 0x199:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x32, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 5, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xFE, t, 4, 0, speed);
        break;
    }
}

/* Runs the sound and node effect events of a long paired motion as its listed frames pass. */
void dispatch_long_paired_motion_node_audio_and_effect41_schedules_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 1:
    case 0x33:
        MotEvent_Effect(0, t, 0, 0xB, 1, speed);
        MotEvent_Effect(0xA, t, 0, 0xB, 1, speed);
        MotEvent_Effect(0x14, t, 0, 0xA, 1, speed);
        MotEvent_Effect(0x28, t, 0, 0xB, 1, speed);
        MotEvent_Effect(0x3C, t, 0, 0xA, 1, speed);
        MotEvent_Effect(0x50, t, 0, 0xA, 1, speed);
        MotEvent_Effect(0x64, t, 0, 0xB, 1, speed);
        MotEvent_Footstep(0x28, t, 0, speed);
        MotEvent_Footstep(0x3C, t, 0, speed);
        MotEvent_Footstep(0x50, t, 0, speed);
        MotEvent_Footstep(0xD8, t, 2, speed);
        MotEvent_Footstep(0x104, t, 2, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0xD8, t, 0, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Effect(0, t, 0, 0xB, 1, speed);
        MotEvent_Effect(0xA, t, 0, 0xB, 1, speed);
        MotEvent_Effect(0x14, t, 0, 0xA, 1, speed);
        MotEvent_Effect(0x28, t, 0, 0xB, 1, speed);
        MotEvent_Effect(0x3C, t, 0, 0xA, 1, speed);
        MotEvent_Effect(0x50, t, 0, 0xA, 1, speed);
        MotEvent_Effect(0x64, t, 0, 0xB, 1, speed);
        MotEvent_Footstep(0x2C, t, 0, speed);
        MotEvent_Footstep(0x44, t, 0, speed);
        MotEvent_Footstep(0x58, t, 0, speed);
        MotEvent_Footstep(0xD4, t, 2, speed);
        MotEvent_Footstep(0xFE, t, 2, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0xD4, t, 0, speed);
        break;
    }
}

/* Plays the sounds of fourteen primary motions as their listed frames pass. */
void request_sound_crossings_for_fourteen_primary_clip_ids_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 8, 0, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x21, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 1, 0, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 2, 0, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 0, speed);
        break;
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 1, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 6, 0, speed);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0xC, 0, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 1, 0, speed);
        break;
    }
}

/* Plays the sounds and surface effects of four indexed motions as their listed frames pass. */
void dispatch_ce_four_motion_indexed_surface_audio_and_effect_frame_events_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 0x65:
        MotEvent_Footstep(0x22, t, 0, speed);
        MotEvent_Footstep(0x4C, t, 0, speed);
        MotEvent_Effect(0x22, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, t, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, t, 0, speed);
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x72, t, 0, speed);
        MotEvent_Footstep(0xA0, t, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x14, t, 1, speed);
        MotEvent_Footstep(0x2A, t, 1, speed);
        MotEvent_Sound(0x36, t, 2, 8, speed);
        MotEvent_Effect(0x14, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x2A, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x18, t, 0, speed);
        break;
    case 0x125:
        create_class_two_actor_callback_on_frame_crossing_candidate(0, t, speed);
        MotEvent_Sound(0x5E, t, 0, 0x10, speed);
        MotEvent_Sound(0xB6, t, 0, 0x11, speed);
        break;
    case 0x12C:
        MotEvent_Sound(0, t, 0, 0x12, speed);
        MotEvent_Footstep(0x20, t, 2, speed);
        break;
    case 0x12D:
        MotEvent_Footstep(0x28, t, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    }
}

/* Plays the sounds of the 61c3e0 actor's primary motions as their listed frames pass. */
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 8, 2, speed);
        break;
    case 0xFA:
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xC, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 5, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0xA, 0, speed);
        break;
    case 0xFE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0xA, 0, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 4, 0, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 4, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xC, 0, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0xD, 0, speed);
        break;
    case 0x160:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0xC, 0, speed);
        break;
    }
}

/* Plays the sounds of the 61c3e0 actor's secondary motions as their listed frames pass. */
void dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        break;
    case 0x6F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0xA, 0, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 0xB, 4, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 2, 2, speed);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 7, 2, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 7, 2, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 5, 2, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 4, 2, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 4, 2, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 5, 2, speed);
        break;
    }
}

/* Runs the sound and effect events of the extra bank one motions as their listed frames pass. */
void dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 0xF2:
        MotEvent_Effect(0x1A, t, 0, 0xC, 1, speed);
        break;
    case 0xF3:
        MotEvent_Sound(0, t, 2, 3, speed);
        MotEvent_Attack(0xA, t, 0, 0x7A, speed);
        break;
    case 0xD8:
        MotEvent_Footstep(0xA, t, 0, speed);
        break;
    case 0xD9:
        MotEvent_Footstep(0x17, t, 0, speed);
        break;
    case 0xF5:
        MotEvent_Footstep(0x22, t, 0, speed);
        MotEvent_Footstep(0x42, t, 0, speed);
        break;
    case 0xF6:
        MotEvent_Footstep(0x24, t, 0, speed);
        MotEvent_Footstep(0x4A, t, 0, speed);
        MotEvent_Footstep(0x6E, t, 0, speed);
        MotEvent_Footstep(0xA2, t, 0, speed);
        MotEvent_Sound(0x14, t, 0, 0x15, speed);
        MotEvent_Attack(0x14, t, 0, 0xC9, speed);
        MotEvent_Sound(0x2A, t, 0, 0x15, speed);
        MotEvent_Attack(0x2A, t, 0, 0xCA, speed);
        break;
    case 0x160:
        MotEvent_Footstep(0x16, t, 0, speed);
        MotEvent_Footstep(0x36, t, 0, speed);
        break;
    case 0x161:
        MotEvent_Footstep(0x18, t, 0, speed);
        MotEvent_Footstep(0x2E, t, 0, speed);
        MotEvent_Footstep(0x8C, t, 0, speed);
        break;
    case 0x162:
        MotEvent_Footstep(0x14, t, 0, speed);
        break;
    case 0x164:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x12, t, 0, speed);
        MotEvent_Footstep(0x21, t, 0, speed);
        break;
    case 0x169:
        MotEvent_Footstep(0x16, t, 0, speed);
        MotEvent_Footstep(0x22, t, 0, speed);
        MotEvent_Footstep(0x36, t, 0, speed);
        MotEvent_Footstep(0x52, t, 0, speed);
        break;
    case 0x16D:
        MotEvent_Footstep(0x23, t, 0, speed);
        MotEvent_Footstep(0x120, t, 0, speed);
        break;
    case 0x16E:
        MotEvent_Footstep(0x22, t, 0, speed);
        MotEvent_Footstep(0xE6, t, 0, speed);
        break;
    case 0x185:
        MotEvent_Footstep(0x10, t, 0, speed);
        MotEvent_Footstep(0x24, t, 0, speed);
        break;
    case 0x186:
        MotEvent_Footstep(0x18, t, 0, speed);
        MotEvent_Footstep(0x28, t, 0, speed);
        break;
    case 0x1B5:
        MotEvent_Footstep(8, t, 0, speed);
        MotEvent_Footstep(0x17, t, 0, speed);
        break;
    case 0x1B8:
        MotEvent_Footstep(0xC, t, 0, speed);
        MotEvent_Footstep(0x20, t, 0, speed);
        break;
    case 0x1BD:
        MotEvent_Footstep(0x20, t, 0, speed);
        MotEvent_Footstep(0x2E, t, 0, speed);
        break;
    case 0x1BE:
        MotEvent_Footstep(0x10, t, 0, speed);
        MotEvent_Footstep(0x24, t, 0, speed);
        break;
    case 0x1F4:
        MotEvent_Footstep(2, t, 2, speed);
        MotEvent_Footstep(0x22, t, 0, speed);
        MotEvent_Footstep(0x25, t, 0, speed);
        break;
    case 0x34B:
        MotEvent_Footstep(0, t, 2, speed);
        break;
    case 0x2E6:
        MotEvent_Footstep(0x16, t, 0, speed);
        MotEvent_Footstep(0x22, t, 0, speed);
        MotEvent_Footstep(0x58, t, 2, speed);
        break;
    case 0x2E7:
        MotEvent_Footstep(0x1C, t, 0, speed);
        MotEvent_Footstep(0x30, t, 0, speed);
        break;
    case 0x2E8:
        MotEvent_Footstep(0x15, t, 0, speed);
        break;
    case 0x2E9:
        MotEvent_Footstep(0xDA, t, 0, speed);
        MotEvent_Sound(0x60, t, 0, 6, speed);
        break;
    case 0x2EA:
        MotEvent_Footstep(0x3E, t, 0, speed);
        MotEvent_Footstep(0x9B, t, 0, speed);
        break;
    case 0x2EB:
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0xA6, t, 0, speed);
        break;
    case 0x2EC:
        MotEvent_Footstep(0x56, t, 0, speed);
        MotEvent_Footstep(0xAC, t, 0, speed);
        break;
    case 0x2ED:
        MotEvent_Footstep(0x46, t, 0, speed);
        MotEvent_Footstep(0x96, t, 0, speed);
        break;
    case 0x2EE:
        MotEvent_Footstep(0, t, 0, speed);
        MotEvent_Footstep(0x41, t, 0, speed);
        MotEvent_Footstep(0x8C, t, 0, speed);
        break;
    case 0x2EF:
        MotEvent_Footstep(0x5A, t, 0, speed);
        break;
    case 0x2F0:
        MotEvent_Footstep(0x20, t, 0, speed);
        break;
    case 0x2F1:
        MotEvent_Footstep(0xA, t, 0, speed);
        break;
    case 0x2F2:
        MotEvent_Footstep(0x1A, t, 0, speed);
        break;
    case 0x2F3:
        MotEvent_Footstep(0x14, t, 0, speed);
        break;
    case 0x2F5:
        MotEvent_Footstep(0x4E, t, 0, speed);
        MotEvent_Footstep(0x88, t, 0, speed);
        break;
    case 0x2F6:
        MotEvent_Footstep(0x12, t, 0, speed);
        break;
    case 0x2F7:
        MotEvent_Footstep(0x10, t, 0, speed);
        break;
    case 0x2F9:
        MotEvent_Footstep(0xA, t, 0, speed);
        break;
    case 0x2FA:
        MotEvent_Footstep(0xA, t, 0, speed);
        break;
    case 0x2F8:
        MotEvent_Footstep(0xF, t, 0, speed);
        MotEvent_Footstep(0x14, t, 0, speed);
        break;
    case 0x2FE:
        MotEvent_Footstep(0x36, t, 0, speed);
        MotEvent_Footstep(0x3C, t, 0, speed);
        break;
    case 0x2FF:
        MotEvent_Sound(0x82, t, 0, 6, speed);
        break;
    case 0x318:
        MotEvent_Footstep(0x48, t, 0, speed);
        MotEvent_Footstep(0x60, t, 0, speed);
        MotEvent_Footstep(0x7D, t, 0, speed);
        break;
    case 0x319:
        MotEvent_Footstep(0x3C, t, 0, speed);
        MotEvent_Footstep(0x3F, t, 0, speed);
        break;
    case 0x352:
        emit_position_audio_event_on_frame_crossing_candidate(0x20, t, 0x41, speed);
        break;
    case 0x355:
        MotEvent_Footstep(0x19, t, 0, speed);
        break;
    case 0x357:
        MotEvent_Footstep(0x19, t, 0, speed);
        break;
    case 0x358:
        MotEvent_Footstep(0x14, t, 0, speed);
        break;
    case 0x35B:
        MotEvent_Footstep(0x1C, t, 0, speed);
        break;
    case 0x35F:
        MotEvent_Footstep(0xA, t, 0, speed);
        break;
    case 0x395:
        emit_position_audio_event_on_frame_crossing_candidate(0, t, 0x3D, speed);
        break;
    case 0x39E:
        MotEvent_Footstep(6, t, 0, speed);
        break;
    }
}

/* Plays the sounds of the 6d actor's primary motions as their listed frames pass. */
void dispatch_actor_6d_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xB, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0, 2, speed);
        break;
    case 0xCD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 2, 0, speed);
        break;
    case 0xCE:
    case 0xCF:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7E, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x98, t, 2, 0, speed);
        break;
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 5, 0, speed);
        break;
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 2, 0, speed);
        break;
    case 0x191:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 4, 0, speed);
        break;
    case 0x192:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 4, 0, speed);
        break;
    case 0x193:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0, 2, speed);
        break;
    case 0x194:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        break;
    case 0x195:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x76, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB2, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC0, t, 4, 0, speed);
        break;
    case 0x196:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0xA, 0, speed);
        break;
    case 0x199:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 4, 0, speed);
        break;
    }
}

/* Plays the sounds, surface effects and events of the 6ce actor's motions as their listed frames pass. */
void dispatch_actor_6ce_motion_sound_surface_and_event_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x76, t, 0, 2, speed);
        break;
    case 0x6F:
    case 0x70:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        break;
    case 0xC8:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xE, t, 0, 0x54, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 3, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 4, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x58, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6A, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 4, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAA, t, 4, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD8, t, 0xB, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x60, t, 0, 0x55, speed);
        func_00578FA0(0x6E, t, 3, 0, 4, speed);
        func_00578FA0(0x8C, t, 3, 0, 4, speed);
        func_00578FA0(0xB4, t, 3, 0, 4, speed);
        break;
    case 0xD2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 3, 0, speed);
        func_00578FA0(0, t, 2, 0, 0xE, speed);
        break;
    case 0xD3:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 4, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0xB, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3E, t, 0, 0x6B, speed);
        break;
    case 0xD4:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x90, t, 0xB, 0, speed);
        func_00578FA0(0x1E, t, 2, 0, 0xE, speed);
        func_00578FA0(0x3C, t, 2, 0, 0xE, speed);
        func_00578FA0(0x96, t, 2, 0, 0xE, speed);
        break;
    case 0xD5:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0xB, 0, speed);
        break;
    case 0xD6:
        func_00578FA0(0x1E, t, 2, 0, 0xE, speed);
        func_00578FA0(0x5A, t, 2, 0, 0xE, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x58, t, 0, 0x6B, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 3, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 4, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0xB, 0, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 6, 0, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 6, 0, speed);
        break;
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 6, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0xB, 0, speed);
        func_00578FA0(4, t, 2, 0, 0xE, speed);
        func_00578FA0(6, t, 2, 0, 4, speed);
        func_00578FA0(0x1E, t, 2, 0, 3, speed);
        func_00578FA0(0x1E, t, 2, 0, 4, speed);
        func_00578FA0(0x1E, t, 2, 0, 0x1A, speed);
        func_00578FA0(0x3C, t, 1, 0, 3, speed);
        func_00578FA0(0x3C, t, 1, 0, 4, speed);
        func_00578FA0(0x3C, t, 1, 0, 0x1A, speed);
        break;
    }
}

/* Plays the sounds of the 65dcb0 actor's primary motions as their listed frames pass. */
void request_actor_65dcb0_primary_motion_sound_crossing_schedules_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 8, 2, speed);
        break;
    case 0x8C:
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7A, t, 0, 2, speed);
        break;
    case 0x8D:
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        break;
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x66, t, 0, 2, speed);
        break;
    case 0x94:
    case 0x95:
    case 0x9E:
    case 0x9F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x84, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x98, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xBA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xCE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xFC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x118, t, 0, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0x10, 0, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0x10, 0, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 4, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x62, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA0, t, 8, 2, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xE, 0, speed);
        break;
    case 0x160:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 2, 0, speed);
        break;
    case 0x163:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA4, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0xC, 0, speed);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
void dispatch_actor_key_1f2_frame_crossing_sound_and_collision_schedules_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x66:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0x14, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x66, t, 0x17, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 0, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0, 0, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 1, 0, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 9, 0, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 2, 0, speed);
        break;
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0xA, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2E, t, 0, 0x67, speed);
        break;
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 2, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0xA, 0, speed);
        if (t->unk8 == 7) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x86, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(6, t, 0, 0x63, speed);
        }
        break;
    case 0x137:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0x12, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, 0x66, speed);
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9C, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAE, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD6, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x13, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x9C, t, 0, 0x65, speed);
        break;
    case 0x139:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x64, speed);
        break;
    case 0x13A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 0, 0x7F, speed);
        break;
    case 0x190:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 6, 0, speed);
        if (t->unk8 == 7) {
            crossing_gated_actor_action_from_saved_abb_byte_candidate(0x28, t, speed);
        }
        break;
    case 0x191:
    case 0x192:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 6, 0, speed);
        break;
    case 0x193:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 6, 0, speed);
        break;
    case 0x194:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 0, speed);
        break;
    case 0x195:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 0, speed);
        break;
    case 0x196:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 4, 0, speed);
        break;
    case 0x197:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 4, 0, speed);
        break;
    case 0x19A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 5, 0, speed);
        break;
    case 0x19C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 4, 0, speed);
        break;
    case 0x19D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 4, 0, speed);
        break;
    }
}

/* Plays the sounds, variant sounds and collision events of the 67ce70 actor motions as their listed frames pass. */
void dispatch_actor_67ce70_primary_motion_sound_variant_and_collision_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        if ((t->unk92 & 1) != 0) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0x33, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x34, 0, speed);
        } else {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0x33, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x34, 0, speed);
        }
        break;
    case 0x65:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC8, t, 0x34, 0, speed);
        break;
    case 0x6E:
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x18, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x72, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0xB8, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x112, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x170, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x1D2, t, 0, 0xF, 1, speed);
        break;
    case 0x73:
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x5C, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x96, t, 0, 0xF, 1, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x33, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0xA, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2C, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x56, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 9, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x6A, t, 0, 0x1E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x8A, t, 2, 0, speed);
        break;
    case 0xC9:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0xA, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x50, t, 0, 0xF, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 9, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x94, t, 0, 0xF, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0xA, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0xDA, t, 0, 0xF, 1, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x116, t, 0, 0xF, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x2A, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x68, t, 0, 0x1E, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x80, t, 2, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xB2, t, 0, 0x1D, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xCC, t, 2, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x18, t, 4, 0x11, 0, speed);
        break;
    case 0x136:
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x50, t, 4, 0x11, 0, speed);
        break;
    case 0x13D:
    case 0x13E:
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x50, t, 4, 0x11, 0, speed);
        break;
    }
}

/* Plays the sounds of an actor motion list as their listed frames pass; motion 0x134 depends on its health. */
void func_006999A0(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0xA0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0, 2, speed);
        break;
    case 0xA1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        break;
    case 0xA2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 2, 0, speed);
        break;
    case 0xA3:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 2, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 0, 2, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        break;
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x42, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 3, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        break;
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        break;
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 0, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 5, 0, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        break;
    case 0x134:
        if (t->unk544 > 0) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 6, 0, speed);
        } else {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        break;
    }
}

/* Plays the sounds of thirty-seven motions of the actor as their listed frames pass, and a periodic spatial sound every half second. */
void dispatch_thirty_seven_motion_audio_schedules_and_periodic_event11_candidate(MotionActor *t, f32 speed) {
    if (D_0023BBA4 % 30 == 0) {
        request_spatial_actor_sound_in_bank_twelve_candidate(t, 0x11, 0);
    }

    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA8, t, 0x13, 6, speed);
        break;
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0x13, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0x13, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xCC, t, 3, speed);
        break;
    case 0x78:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xFA, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1AE, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x50, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x84, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xBE, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x106, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x15A, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1B0, t, 3, speed);
        break;
    case 0x79:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAC, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x22, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3E, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x54, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x76, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x92, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xB4, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xCE, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xEC, t, 1, speed);
        break;
    case 0x7A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0x13, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4A, t, 1, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x60, t, 1, speed);
        break;
    case 0x7B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x7A, t, 0, speed);
        break;
    case 0x7C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0x13, 6, speed);
        break;
    case 0x7D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        break;
    case 0x7E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3C, t, 3, speed);
        break;
    case 0x7F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 0, speed);
        break;
    case 0x80:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 8, 0, speed);
        break;
    case 0x81:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(8, t, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x13, 6, speed);
        break;
    case 0x82:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        break;
    case 0x83:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xD8, t, 3, speed);
        break;
    case 0xC8:
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0xB, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4C, t, 0, speed);
        break;
    case 0xCA:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x14, t, 0, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x36, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4A, t, 0, speed);
        break;
    case 0xCC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0xD, 0, speed);
        break;
    case 0xCD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0xD, 0, speed);
        break;
    case 0xCE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 6, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x16, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4E, t, 0, speed);
        break;
    case 0xCF:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x16, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 0, speed);
        break;
    case 0xD0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0xD, 0, speed);
        break;
    case 0xD1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0xD, 0, speed);
        break;
    case 0xD2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 6, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x40, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x5A, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x78, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xD0, t, 0, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x90, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x7E, t, 3, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x9C, t, 3, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 0x13, 6, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8C, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x46, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x60, t, 0, speed);
        break;
    case 0x12E:
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0xC, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x20, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x46, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x74, t, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x86, t, 0x13, 6, speed);
        break;
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x24, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x3A, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x6C, t, 0, speed);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x1C, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x36, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x4E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x80, t, 2, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x86, t, 2, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x19, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x18, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x2E, t, 0, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x6A, t, 4, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x84, t, 2, speed);
        break;
    case 0x132:
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0x13, 6, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x22, t, 4, speed);
        crossing_gated_surface_audio_and_bank_one_variant_candidate(0x50, t, 2, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0x12, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0x12, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x12, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 0x12, 0, speed);
        break;
    case 0x136:
    case 0x137:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0x13, 6, speed);
        break;
    }
}

/* Runs the effect or sound handler for the type of an extended actor (sparse types up to fifteen handlers). */
void dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers(MotionActor *t, f32 speed) {
    switch (t->unkCE1) {
    case 0:
        motion3_35_node14_effect_profile1_at_frame1a_candidate(t);
        break;
    case 1:
        dispatch_eighteen_paired_motion_audio_node_effect_schedules_candidate(t, speed);
        break;
    case 2:
        dispatch_three_paired_motion_node_and_audio_schedule_variants_candidate(t, speed);
        break;
    case 5:
        motion_event_callback_59fca0_no_op();
        break;
    case 0xC:
        motion12_44_node14_effect_profile1_at_frame12_candidate(t);
        break;
    case 0x10:
        motion1_4_node_a_effect_profile1_schedules_candidate(t, speed);
        break;
    case 0x12:
        dispatch_five_paired_motion_node15_and_flag_schedules_candidate(t, speed);
        break;
    case 0x14:
        alternate_motion3_35_node14_effect_profile1_at_frame1a_candidate(t);
        break;
    case 0x16:
        dispatch_long_paired_motion_node_audio_and_effect41_schedules_candidate(t, speed);
        break;
    case 0x1A:
        motion1_2_kind2_audio_at_variant_frame_candidate(t, speed);
        break;
    case 0x1B:
        dispatch_six_paired_motion_node_audio_effect_schedules_candidate(t, speed);
        break;
    case 0x1D:
        motion1_2_paired_kind2_audio_and_effect41_candidate(t, speed);
        break;
    case 0x23:
        motion_event_callback_5a04e0_no_op();
        break;
    case 0x24:
        dispatch_four_paired_motion_node14_and_random_audio_schedules_candidate(t, speed);
        break;
    case 0x2B:
        dispatch_four_paired_motion_kind2_audio_schedule_sets_candidate(t, speed);
        break;
    }
}

/* Plays the sounds of six motions of a related actor as their listed frames pass. */
void request_related_actor_animation_crossing_sounds_for_six_motion_ids_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x6E:
        if (D_0048BF60.unk18 & 1) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 0, speed);
        } else {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 1, 0, speed);
        }
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 0, 1, speed);
        break;
    case 0x70:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 2, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 3, 2, speed);
        break;
    case 0x12E:
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        break;
    }
}
