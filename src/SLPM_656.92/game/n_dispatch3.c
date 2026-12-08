/* File 2 motion event dispatchers: per-frame functions that request the sounds and effects of an actor's motions as the listed animation frames pass. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "effect.h"
#include "game.h"
#include "motionm.h"
#include "thing.h"

void func_1B85B0(void *t, s32 id, s32 arg);

/* Requests the sounds and effects of the actor's motions as their listed animation frames pass; the variant flag at 0xBD2 picks one of two schedules. */
void MotionEvents_005B4070(MotionActor *t, f32 speed) {
    if (t->unkBD2 != 1) {
        switch ((u16)t->layers[0].frame) {
        case 0x64:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 0x35, 1, speed);
            break;
        case 0x6E:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x20, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x94, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x6F:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5E, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x78, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x70:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x73:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 2, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x20, t, 2, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x78, t, 2, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x94, t, 2, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x7B:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x28, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x82:
            if (t->unk8 == 7 || t->unk8 == 8) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x3D, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x2B, speed);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6E, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 6, 0, speed);
            break;
        case 0x83:
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x44, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x98, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE8, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x110, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0x89:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 0, 0xA0, speed);
            break;
        case 0x8A:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 2, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0x1B, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xF8, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xC8:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x22, t, 0, 0xA1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 7, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14, t, 0x33, 1, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x72, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x82, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xC9:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x37, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x3C, t, 0, 0xA3, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8A, t, 0x33, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x88, t, 0, 0xA4, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x86, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 0x34, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2C, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x74, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x10A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x122, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xCA:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x84, t, 0x37, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xA0, t, 0, 0xA2, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8E, t, 7, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x30, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA0, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x114, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xCC:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 0, 0xB1, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4C, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xD2:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xAE, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x34, t, 0, 0xC8, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 0, 0xAF, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 7, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3C, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 7, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1E, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x46, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA0, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xD3:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x94, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xB4, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD4, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x92, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xBA, t, 0, 0xB7, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD2, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xAC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xCC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xEC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x10E, t, 2, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0x37, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x196, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1DE, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x92, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDA, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xF8, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x126, t, 7, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x92, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xB6, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xD6, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xFA, t, 0x33, 1, speed);
            break;
        case 0xD4:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 0, 0xA6, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 7, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0x33, 1, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xAE, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        case 0xCB:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xA5, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 7, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x44, t, 0, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA0, t, 0, 1, speed);
            break;
        case 0x14A:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0x32, 0, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x114, t, 4, 0, speed)) {
                func_1B85B0(t, 0, 2);
            }
            break;
        case 0x14B:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x18, t, 0x30, 1, speed);
            if (crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x28, t, 0, 1, speed)) {
                func_1B85B0(t, 0, 0);
            }
            break;
        }
    } else {
        switch ((u16)t->layers[0].frame) {
        case 0x64:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 0x35, 1, speed);
            break;
        case 0x6E:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x20, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x54, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x92, t, 0x10, 1, speed);
            break;
        case 0x6F:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x58, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x76, t, 0x10, 1, speed);
            break;
        case 0x73:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 0x12, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x20, t, 0x12, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x78, t, 0x12, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x94, t, 0x12, 1, speed);
            break;
        case 0x82:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x2B, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6E, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0x16, 0, speed);
            break;
        case 0xCC:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1A, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4C, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 0x10, 1, speed);
            break;
        case 0xD2:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xAE, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x34, t, 0, 0xC8, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 0, 0xAF, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xE, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0x17, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3C, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0x17, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1E, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x46, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA8, t, 0x10, 1, speed);
            break;
        case 0xD3:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x94, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xB4, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD4, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x92, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xBA, t, 0, 0xB7, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD2, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xAC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xCC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xEC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x10E, t, 2, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 0x37, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x196, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1DE, t, 0x10, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x92, t, 0x17, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0x17, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDA, t, 0x17, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xF8, t, 0x17, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x126, t, 0x17, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x92, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xB6, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xD6, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xFA, t, 0x33, 1, speed);
            break;
        case 0xD4:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 0, 0xA6, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0x33, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0x10, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0x17, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xAE, t, 0x10, 1, speed);
            break;
        case 0xCB:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xA5, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 0x33, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x17, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x44, t, 0x10, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA0, t, 0x10, 1, speed);
            break;
        case 0x14A:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0x32, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x114, t, 0x14, 0, speed);
            break;
        case 0x14B:
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x18, t, 0x30, 1, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x28, t, 0x10, 1, speed);
            break;
        }
    }
}

/* Requests the sounds and effects of the actor's motions as their listed animation frames pass. */
void MotionEvents_00697BA0(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x22, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x44, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xBC, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x134, t, 0xB, 1, speed);
        break;
    case 0x65:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x22, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x44, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x104, t, 0xA, 0, speed);
        break;
    case 0x6E:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2C, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x64, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 9, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x88, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xB2, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC8, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xDE, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x118, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x13A, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14A, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x166, t, 0, 1, speed);
        break;
    case 0x6F:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14, t, 0xD, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed);
        break;
    case 0x70:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0, 1, speed);
        break;
    case 0x78:
    case 0x79:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1A, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x38, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3C, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x6E, t, 0, 1, speed);
        break;
    case 0x7C:
    case 0x7D:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(2, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xA, t, 0, 1, speed);
        /* falls through into the events of motion 0x7E */
    case 0x7E:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 3, 0, speed);
        break;
    case 0x82:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 3, 0, speed);
        break;
    case 0x83:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 3, 0, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, (u8)(t->unkBD2 + 0x8B), speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0xF, 0, speed);
        break;
    case 0xCD:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, (u8)(t->unkBD2 + 0x95), speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0xF, 0, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 9, 0, speed);
        break;
    case 0xCA:
        if (t->unkBD2 == 0) {
            if (t->unk9 == 3) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x8E, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x8D, speed);
            }
        } else {
            if (t->unk9 == 3) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x90, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x8F, speed);
            }
        }
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 3, 0, speed);
        break;
    case 0x84:
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 2, 0, speed);
        break;
    case 0xCE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0x12, 0, speed);
        break;
    case 0xCF:
        if (t->unkBD2 == 0) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC1, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC2, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC3, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC4, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0xF, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed);
        break;
    case 0xD0:
        if (t->unkBD2 == 0) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC1, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC2, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC3, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(8, t, 0, 0xC4, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 9, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0xF, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed);
        break;
    case 0xCC:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 0, 0x97, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 9, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 3, 0, speed);
        /* falls through into the next motion's events */
    case 0x12C:
        if (t->unk8 != 4) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(6, t, 5, 1, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 4, 0, speed);
        break;
    case 0x12E:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 0xB, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x5A, t, 9, 1, speed);
        break;
    case 0x130:
        if (t->unk8 == 4) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 7, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x10, t, 5, 1, speed);
        }
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xBA, t, 4, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x62, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x86, t, 0, 1, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x94, t, 4, 0, speed);
        break;
    }
}
