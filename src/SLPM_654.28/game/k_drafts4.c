/* GAME.BIN (File 1): guarded drafts, fourth set: motion crossing dispatchers with a check before the switch or a switch
   on the actor's type. Each sits under NON_MATCHING with one line on what differs; the original assembly still builds. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

extern u16 D_0023BBA4;          /* the frame counter */

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x8 - 0x0];
    u8 unk8;                    /* 0x8 */
    u8 unk9;                    /* 0x9 */
    u8 padA[0x1E4 - 0xA];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0xBBA - 0x264];
    u16 unkBBA;                 /* 0xBBA */
    u8 padBBC[0xCE1 - 0xBBC];
    u8 unkCE1;                  /* 0xCE1 */
} MotionActor;

s32 crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(s32 frame, MotionActor *t, s32 sound, s32 vary, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, MotionActor *t, s8 mode, s32 sound, f32 speed);
void dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(MotionActor *t, f32 speed);
void func_00578FA0(s32 frame, MotionActor *t, s32 kind, s32 unused, s32 part, f32 speed);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);

/* Plays the sounds and applies the collision events of the 6f18a0 actor as its motions pass their listed frames; a model with a type is handled by the 703300 actor routine. */
#ifdef NON_MATCHING /* OTHER, 86 words off (308 against 307 instructions), confidence high: translated from the assembly call by call; the compiled switch shares blocks differently; next: compare the case order and the cases that share a block with the original's jump layout */
void dispatch_actor_6f18a0_motion_crossing_audio_and_collision_events_candidate(MotionActor *t, f32 speed) {
    if (t->unkBBA != 0) {
        dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate(t, speed);
        return;
    }

    switch ((u16)t->layers[0].frame) {
    case 0x65:
        switch (t->unk8) {
        case 9:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x87, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 2, 0, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0x66:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x35, 0, speed);
        break;
    case 0xC8:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x58, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x80, t, 0, 1, speed);
        break;
    case 0xC9:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x18, t, 0, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        switch (t->unk8) {
        case 9:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x87, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
            break;
        case 8:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x87, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x6E, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x16, t, 7, 0, speed);
            break;
        }
        break;
    case 0x12C:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x33, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x20, t, 0, 0x6C, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x22, t, 7, 0, speed);
        break;
    case 0x12D:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x33, 1, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x9A, t, 8, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xA0, t, 0, 0x79, speed);
        break;
    case 0x136:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x24, t, 3, 0, speed);
        break;
    case 0x137:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 2, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0, 1, speed);
        break;
    case 0x138:
        crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 0, 0x89, speed);
        break;
    case 0x139:
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x33, 1, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x82, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x1E, t, 7, 0, speed);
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
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0, t, 0x32, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x4A, t, 5, 0, speed);
        crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0xC2, t, 4, 0, speed);
        break;
    case 0xCD:
        break;
    }
}
#endif

/* Plays the sounds and effects of the actor motions 66, 68, 6e, 6f, c8 to ca and d2 to d4 as their listed frames pass. */
#ifdef NON_MATCHING /* OTHER, 83 words off (342 against 324 instructions), confidence high: translated from the assembly call by call; the original shares the calls that several conditions have in common; next: merge the repeated calls after the branches */
void dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x66:
        if (t->unk9 == 6) {
            func_00578FA0(0x4E, t, 4, 0, 0x10, speed);
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 4, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(8, t, 0, 1, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x52, t, 4, 0, speed);
        }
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
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(0x36, t, 0, 1, speed);
        }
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

