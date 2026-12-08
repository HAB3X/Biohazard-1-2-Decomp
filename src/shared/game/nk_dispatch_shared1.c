/* GAME.BIN (File 1): motion crossing dispatchers. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x8 - 0x0];
    u8 unk8;                    /* 0x8 */
    u8 unk9;                    /* 0x9 */
    u8 unkA;                    /* 0xA */
    u8 padB[0x1E4 - 0xB];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0xBCD - 0x264];
    u8 unkBCD;                  /* 0xBCD */
    u8 padBCE[0xCE2 - 0xBCE];
    u8 unkCE2;                  /* 0xCE2 */
    u8 padCE3[0xF78 - 0xCE3];
    s32 unkF78;                 /* 0xF78 */
    u8 padF7C[0xF80 - 0xF7C];
    s32 unkF80;                 /* 0xF80 */
} MotionActor;

s32 crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(s32 frame, MotionActor *t, s32 sound, s32 vary, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, MotionActor *t, s8 mode, s32 sound, f32 speed);
void func_00578FA0(s32 frame, MotionActor *t, s32 kind, s32 unused, s32 part, f32 speed);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);

#ifndef VERSION_F2 /* File 2 has its own copy of this function */
/* Requests the sounds and attack and collision events of the actor's motions as their listed frames pass. */
void dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x66:
        if (t->unk9 == 6) {
            func_00578FA0(0x4E, t, 4, 0, 0x10, speed);
        }
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 4, 0, speed);
        break;
    case 0x68:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed);
        break;
    case 0x6E:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x82, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC2, t, 0, 1, speed);
        break;
    case 0x6F:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x56, t, 0, 1, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x30, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x40, t, 9, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4C, t, 0, 1, speed);
        func_00578FA0(0x42, t, 4, 0, 0x10, speed);
        func_00578FA0(0x48, t, 4, 0, 0x10, speed);
        func_00578FA0(0x4E, t, 4, 0, 0x10, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 0, 0x46, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x72, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x86, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xAC, t, 0, 1, speed);
        break;
    case 0xC9:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0x8A, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x14, t, 0, 1, speed);
        func_00578FA0(0x14, t, 1, 0, 0x11, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 2, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x54, t, 0, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x4A, t, 0, 0x47, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 5, 0, speed);
        break;
    case 0xD2:
        if (t->unk8 == 3) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 6, 0, speed);
        }
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed);
        break;
    case 0xD3:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3C, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 7, 0, speed);
        break;
    case 0xD4:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x90, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDE, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0x10, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x3E, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x78, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x9E, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xEC, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x11C, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x152, t, 0, 1, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x172, t, 0xF, 0, speed);
        func_00578FA0(0x172, t, 0, 0, 0x11, speed);
        break;
    }
}
#endif


