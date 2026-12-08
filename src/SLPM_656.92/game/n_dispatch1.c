/* File 2 motion event dispatchers: per-frame functions that request the sounds and effects of an actor's motions as the listed animation frames pass. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "effect.h"
#include "game.h"
#include "motionm.h"
#include "thing.h"

u16 func_001ADEF0(s32 n);
void func_0065C9F0(s32 frame, void *t, s32 a, s32 b, f32 speed);
void func_0065CA90(s32 frame, void *t, f32 v, f32 speed);
s32 animation_event_crosses_frame_candidate_00543460(void *a, u8 layer, f32 frame, f32 speed);
void func_00595390(s32 a, s32 b, s32 c, s32 d, f32 e);
s32 Char_TakeMotionChange(void *o);
void func_00631CE0(void *t);
s32 Char_CheckZonesAndIdle(void *o);
s32 func_00567830(void *t);
s32 func_00568030(void *t);
void func_00617370(s32 frame, void *t, s32 bit, f32 speed);
void func_00578FA0(s32 frame, void *t, s32 kind, s32 unused, s32 part, f32 speed);
s32 actor_action_three_substate_two_flag(void *t);
s32 actor_action_three_state64_resource_adapter(void *t);

/* Sounds and collision events of the motions 0x64, 0x65, 0xAF to 0xB1, 0x107, 0x108 and 0x147 of one actor type, as their frames pass. */
void func_0065C450(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        if (t->unk5 == 2 && (func_001ADEF0(1) & 1) != 0) {
            func_0065C9F0(0x34, t, 8, 2, speed);
            func_0065C9F0(0x5E, t, 8, 2, speed);
            func_0065C9F0(0x76, t, 8, 2, speed);
        }
        break;
    case 0x65:
        if (t->unk5 == 2 && (func_001ADEF0(1) & 1) != 0) {
            func_0065C9F0(0x30, t, 8, 2, speed);
            func_0065C9F0(0x54, t, 8, 2, speed);
            func_0065C9F0(0x8C, t, 8, 2, speed);
        }
        func_0065C9F0(0x10, t, 0, 2, speed);
        func_0065C9F0(0x16, t, 0, 2, speed);
        func_0065C9F0(0x1E, t, 0, 2, speed);
        break;
    case 0xAF:
        func_0065C9F0(0x44, t, 0, 2, speed);
        func_0065C9F0(0x5E, t, 0, 2, speed);
        break;
    case 0xB0:
        func_0065C9F0(0x36, t, 0, 2, speed);
        func_0065C9F0(0x46, t, 0, 2, speed);
        func_0065C9F0(0x64, t, 0, 2, speed);
        break;
    case 0xB1:
        func_0065C9F0(0x14, t, 0, 2, speed);
        func_0065C9F0(0x28, t, 0, 2, speed);
        func_0065C9F0(0x38, t, 0, 2, speed);
        func_0065C9F0(0x4A, t, 0, 2, speed);
        break;
    case 0x107:
        func_0065C9F0(0x1C, t, 0, 2, speed);
        func_0065C9F0(0x26, t, 8, 2, speed);
        func_0065C9F0(0x36, t, 0, 2, speed);
        func_0065C9F0(0x48, t, 0, 2, speed);
        func_0065C9F0(0x60, t, 0, 2, speed);
        func_0065C9F0(0x70, t, 0, 2, speed);
        func_0065C9F0(0x78, t, 0, 2, speed);
        break;
    case 0x108:
        func_0065C9F0(0x2C, t, 0, 2, speed);
        func_0065C9F0(0x40, t, 0xA, 0, speed);
        func_0065C9F0(0x42, t, 0, 2, speed);
        func_0065C9F0(0x4A, t, 0, 2, speed);
        func_0065C9F0(0x54, t, 0, 2, speed);
        func_0065C9F0(0x88, t, 0, 2, speed);
        func_0065C9F0(0xA0, t, 0, 2, speed);
        func_0065C9F0(0xA4, t, 0xA, 0, speed);
        func_0065C9F0(0xB2, t, 0, 2, speed);
        func_0065C9F0(0xD2, t, 0, 2, speed);
        func_0065C9F0(0xEA, t, 0, 2, speed);
        break;
    case 0x147:
        func_0065C9F0(2, t, 7, 0, speed);
        func_0065C9F0(0x12, t, 0, 2, speed);
        func_0065C9F0(0x1E, t, 2, 0, speed);
        func_0065C9F0(0x38, t, 0, 2, speed);
        func_0065C9F0(0x50, t, 2, 0, speed);
        func_0065C9F0(0x112, t, 4, 0, speed);
        func_0065C9F0(0x12C, t, 4, 0, speed);
        func_0065C9F0(0x148, t, 4, 0, speed);
        if (animation_event_crosses_frame_candidate_00543460(t, 0, 274.0f, speed)) {
            func_00595390(0, 0, 6, 1, 4.0f);
        }
        func_0065C9F0(0x112, t, 7, 0, speed);
        func_0065CA90(0x112, t, t->unkB8, speed);
        func_0065CA90(0x12C, t, t->unkB8, speed);
        func_0065CA90(0x148, t, t->unkB8, speed);
        break;
    }
}

/* Sounds and collision events of the motions 0x64, 0x65, 0x96, 0x97, 0x9C to 0x9F and 0xC9 to 0x13C of one actor type, as their frames pass. */
void func_0065BE00(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        if (t->unk5 == 2 && (func_001ADEF0(1) & 1) != 0) {
            func_0065C9F0(0x34, t, 8, 2, speed);
            func_0065C9F0(0x5E, t, 8, 2, speed);
            func_0065C9F0(0x76, t, 8, 2, speed);
        }
        break;
    case 0x65:
        if (t->unk5 == 2 && (func_001ADEF0(1) & 1) != 0) {
            func_0065C9F0(0x30, t, 8, 2, speed);
            func_0065C9F0(0x54, t, 8, 2, speed);
            func_0065C9F0(0x8C, t, 8, 2, speed);
        }
        func_0065C9F0(0x10, t, 0, 2, speed);
        func_0065C9F0(0x16, t, 0, 2, speed);
        func_0065C9F0(0x1E, t, 0, 2, speed);
        break;
    case 0x96:
        func_0065C9F0(0xA, t, 0, 2, speed);
        func_0065C9F0(0x18, t, 0, 2, speed);
        break;
    case 0x97:
        func_0065C9F0(0x14, t, 0, 2, speed);
        func_0065C9F0(0x20, t, 0, 2, speed);
        func_0065C9F0(0x2A, t, 0, 2, speed);
        func_0065C9F0(0x36, t, 0, 2, speed);
        func_0065C9F0(0x40, t, 0, 2, speed);
        func_0065C9F0(0x50, t, 0, 2, speed);
        func_0065C9F0(0x5C, t, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9E:
        func_0065C9F0(1, t, 2, 0, speed);
        func_0065CA90(1, t, t->unkB8, speed);
        break;
    case 0x9D:
    case 0x9F:
        func_0065C9F0(2, t, 3, 0, speed);
        break;
    case 0xC9:
        func_0065C9F0(0x10, t, 0, 2, speed);
        func_0065C9F0(0x1A, t, 0, 2, speed);
        func_0065C9F0(0x24, t, 0, 2, speed);
        func_0065C9F0(0x2E, t, 0, 2, speed);
        func_0065C9F0(0x3C, t, 0, 2, speed);
        break;
    case 0x101:
        func_0065C9F0(0xE, t, 2, 0, speed);
        break;
    case 0x102:
        func_0065C9F0(0x32, t, 0xC, 0, speed);
        break;
    case 0x103:
        func_0065C9F0(0x2C, t, 0xF, 0, speed);
        break;
    case 0x105:
        func_0065C9F0(0x18, t, 0, 2, speed);
        func_0065C9F0(0x28, t, 0, 2, speed);
        func_0065C9F0(0x40, t, 3, 0, speed);
        func_0065C9F0(0x44, t, 0xA, 0, speed);
        func_0065C9F0(0x56, t, 0, 2, speed);
        func_0065C9F0(0x58, t, 0xA, 0, speed);
        func_0065C9F0(0x66, t, 0, 2, speed);
        func_0065C9F0(0x74, t, 0, 2, speed);
        break;
    case 0x106:
        func_0065C9F0(0x18, t, 0xE, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x22, speed);
        break;
    case 0x109:
        func_0065C9F0(4, t, 2, 0, speed);
        func_0065CA90(4, t, t->unkB8, speed);
        break;
    case 0x136:
        func_0065C9F0(4, t, 4, 0, speed);
        func_0065C9F0(0x38, t, 8, 2, speed);
        break;
    case 0x137:
        func_0065C9F0(0x1A, t, 2, 0, speed);
        break;
    case 0x13A:
        func_0065C9F0(0xC, t, 8, 2, speed);
        func_0065C9F0(0x18, t, 8, 2, speed);
        break;
    case 0x13B:
        func_0065C9F0(0xA, t, 7, 0, speed);
        break;
    case 0x13C:
        func_0065C9F0(0xA, t, 7, 0, speed);
        func_0065C9F0(0x40, t, 4, 0, speed);
        func_0065C9F0(0x4C, t, 4, 0, speed);
        func_0065C9F0(0x62, t, 4, 0, speed);
        break;
    }
}

/* Per-frame step of an action: takes a requested motion change, checks the zones, then calls the handler the action step (byte 9) selects. */
void func_00567840(MotionActor *t) {
    if (Char_TakeMotionChange(t)) {
        t->unkBBC |= 4;
        return;
    }
    func_00631CE0(t);
    if (Char_CheckZonesAndIdle(t)) {
        return;
    }
    switch (t->unk9) {
    case 0:
        func_00567830(t);
        break;
    case 1:
        func_00567830(t);
        break;
    case 2:
        func_00567830(t);
        break;
    case 3:
        func_00567830(t);
        break;
    case 4:
        func_00567830(t);
        break;
    case 5:
        func_00567830(t);
        break;
    case 6:
        func_00567830(t);
        break;
    case 7:
        func_00567830(t);
        break;
    case 8:
        func_00567830(t);
        break;
    case 9:
        func_00567830(t);
        break;
    case 0xA:
        func_00567830(t);
        break;
    case 0xB:
        func_00567830(t);
        break;
    case 0xC:
        func_00567830(t);
        break;
    case 0xD:
        func_00567830(t);
        break;
    case 0xE:
        func_00567830(t);
        break;
    case 0xF:
        func_00567830(t);
        break;
    case 0x10:
        actor_action_three_substate_two_flag(t);
        break;
    case 0x11:
        actor_action_three_substate_two_flag(t);
        break;
    case 0x12:
        func_00567830(t);
        break;
    case 0x13:
        func_00567830(t);
        break;
    case 0x14:
        func_00568030(t);
        break;
    case 0x15:
        func_00567830(t);
        break;
    case 0x16:
        func_00567830(t);
        break;
    case 0x40:
        func_00567830(t);
        break;
    case 0x41:
        func_00567830(t);
        break;
    case 0x42:
        func_00567830(t);
        break;
    case 0x43:
        func_00567830(t);
        break;
    case 0x44:
        func_00567830(t);
        break;
    case 0x45:
        func_00567830(t);
        break;
    case 0x46:
        actor_action_three_state64_resource_adapter(t);
        break;
    case 0x47:
        func_00567830(t);
        break;
    case 0x48:
        func_00567830(t);
        break;
    case 0x49:
        func_00567830(t);
        break;
    case 0x4A:
        func_00567830(t);
        break;
    case 0x4B:
        func_00567830(t);
        break;
    case 0x4C:
        func_00567830(t);
        break;
    case 0x4D:
        func_00567830(t);
        break;
    case 0x4E:
        func_00567830(t);
        break;
    case 0x4F:
        func_00567830(t);
        break;
    case 0x50:
        func_00567830(t);
        break;
    case 0x51:
        func_00567830(t);
        break;
    case 0x52:
        func_00567830(t);
        break;
    case 0x53:
        func_00567830(t);
        break;
    case 0x54:
        func_00567830(t);
        break;
    case 0x55:
        func_00567830(t);
        break;
    default:
        func_00567830(t);
        break;
    }
}

/* Plays the sounds and effects of the actor's motions as their listed frames pass; motion 0x137 falls through into the sounds of motion 0x13E. */
void func_0065B730(MotionActor *t, f32 speed) {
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
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x52, t, 4, 0x11, 0, speed);
        break;
    case 0x137:
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x3C, t, 4, 0x11, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0xBE, t, 4, 0x11, 0, speed);
        /* falls through: motion 0x137 also plays the sounds of motion 0x13E */
    case 0x13E:
        if (t->unk148 == 2) {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x32, 0, speed);
        } else {
            crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(4, t, 0x30, 1, speed);
        }
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0x44, t, 4, 0x11, 0, speed);
        crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(0xAA, t, 4, 0x11, 0, speed);
        break;
    }
}

/* Requests the sounds of the actor's motions as their listed frames pass. */
void func_00557F30(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE6, t, 0, 2, speed);
        break;
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        break;
    case 0x66:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        break;
    case 0x67:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 2, speed);
        break;
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        break;
    case 0x96:
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(1, t, 2, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 2, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0, 2, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 3, 2, speed);
        break;
    case 0x160:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(1, t, 8, 0, speed);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
void func_00625620(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8E, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB6, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD0, t, 0, 0, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0xC, 0, speed);
        break;
    case 0x6A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 9, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 9, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x56, t, 9, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x72, t, 9, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x76, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 2, 2, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x56, t, 2, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 1, 0, speed);
        break;
    case 0xCC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 0, speed);
        break;
    case 0xCD:
    case 0xD2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 0, speed);
        break;
    case 0xD5:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 0, speed);
        break;
    case 0xD6:
    case 0xD7:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 1, 0, speed);
        break;
    case 0xD9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 0, 0, speed);
        break;
    case 0x12C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 8, 0, speed);
        break;
    case 0x12D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 1, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 0xF, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0xF, 0, speed);
        break;
    case 0x193:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 4, 0, speed);
        break;
    case 0x194:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 0, speed);
        break;
    case 0x195:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 4, 0, speed);
        break;
    case 0x197:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 4, 0, speed);
        break;
    case 0x199:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x62, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x68, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7E, t, 0, 0, speed);
        break;
    case 0x19A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 4, 0, speed);
        break;
    case 0x19D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 4, 0, speed);
        break;
    case 0x19F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x68, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 4, 0, speed);
        break;
    case 0x1A1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x80, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8E, t, 4, 0, speed);
        break;
    case 0x1A2:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 0, speed);
        break;
    case 0x1A3:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 0, 0, speed);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
void func_00631000(MotionActor *t, f32 speed) {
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
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x86, t, 0x10, 0, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x72, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x86, t, 0x10, 0, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 8, 2, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, t, 0x11, 0, speed);
        break;
    case 0x137:
        if (t->unk540 > 0) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 8, 2, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 8, 2, speed);
        }
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 2, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 8, 2, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(1, t, 0xE, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 8, 2, speed);
        break;
    case 0x160:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 2, 0, speed);
        break;
    case 0x161:
    case 0x162:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 8, 2, speed);
        break;
    case 0x163:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA4, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAA, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0xC, 0, speed);
        break;
    case 0x165:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x42, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 0xE, 0, speed);
        break;
    }
}

/* Plays the sounds and effects of ten motions (0x66, 0x68, 0x6E, 0x6F, 0xC8 to 0xCA, 0xD2 to 0xD4) as their listed frames pass. */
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

/* Plays the sounds and effects of the actor's primary motions as their listed frames pass. */
void func_00625FE0(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
    case 0x65:
        if (t->unk520 == 0 || t->unk520 == 1) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 8, 2, speed);
        }
        break;
    case 0x67:
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 8, 2, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 2, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        break;
    case 0x98:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        break;
    case 0x99:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        break;
    case 0x9A:
    case 0x9B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        break;
    case 0x9C:
    case 0x9D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        break;
    case 0x9E:
    case 0x9F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        break;
    case 0xA0:
    case 0xA1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        break;
    case 0xCA:
        if (t->unk520 == 0x14) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 2, 0, speed);
        }
        break;
    case 0xFA:
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0xA, 0, speed);
        break;
    case 0xFC:
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0xC, 0, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 4, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 2, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC6, t, 4, 0, speed);
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 4, 0, speed);
        break;
    case 0x13A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAE, t, 4, 0, speed);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0xD, 0, speed);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
void func_00615E80(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        if (t->unk4 != 1) {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0x35, 3, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9A, t, 0x35, 3, speed);
        }
        break;
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        break;
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9D, t, 0, 2, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA8, t, 0, 2, speed);
        func_00617370(0x1A, t, 0, speed);
        func_00617370(0x38, t, 0, speed);
        func_00617370(0x74, t, 0, speed);
        func_00617370(0x7A, t, 0, speed);
        func_00617370(0xA8, t, 0, speed);
        break;
    case 0x6A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        break;
    case 0x6B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC2, t, 0, 2, speed);
        func_00617370(1, t, 0, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xBC, t, 0, 2, speed);
        func_00617370(0x10, t, 0, speed);
        func_00617370(0x3E, t, 0, speed);
        func_00617370(0x4C, t, 0, speed);
        func_00617370(0x6E, t, 0, speed);
        func_00617370(0x82, t, 0, speed);
        func_00617370(0xAC, t, 0, speed);
        func_00617370(0xBC, t, 0, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        func_00617370(4, t, 1, speed);
        func_00617370(0xE, t, 1, speed);
        func_00617370(0x1E, t, 1, speed);
        func_00617370(0x28, t, 1, speed);
        break;
    case 0x98:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0x35, 3, speed);
        func_00617370(0xE, t, 1, speed);
        func_00617370(0x18, t, 1, speed);
        func_00617370(0x20, t, 1, speed);
        func_00617370(0x2E, t, 1, speed);
        func_00617370(0x46, t, 1, speed);
        func_00617370(0x5E, t, 1, speed);
        break;
    case 0x99:
    case 0x9A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0x35, 3, speed);
        func_00617370(0x1E, t, 0, speed);
        func_00617370(0x2A, t, 0, speed);
        func_00617370(0x3C, t, 0, speed);
        func_00617370(0x4A, t, 0, speed);
        func_00617370(0x60, t, 0, speed);
        func_00617370(0x78, t, 0, speed);
        func_00617370(0x8C, t, 0, speed);
        break;
    case 0x9B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xEA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xF6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x126, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x13A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x168, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x178, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x192, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x19A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x60, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9C, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC0, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x150, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x19E, t, 0x35, 3, speed);
        func_00617370(0x126, t, 0, speed);
        func_00617370(0x19E, t, 0, speed);
        break;
    case 0x9D:
    case 0x9E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x56, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7E, t, 0, 2, speed);
        func_00617370(0x18, t, 0, speed);
        func_00617370(0x26, t, 0, speed);
        func_00617370(0x3A, t, 0, speed);
        func_00617370(0x3C, t, 0, speed);
        func_00617370(0x56, t, 0, speed);
        func_00617370(0x5E, t, 0, speed);
        func_00617370(0x7C, t, 0, speed);
        func_00617370(0x7E, t, 0, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x26, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC2, t, 0, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xBA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD0, t, 0, 2, speed);
        func_00617370(0x28, t, 2, speed);
        func_00617370(0x34, t, 2, speed);
        func_00617370(0x4A, t, 2, speed);
        func_00617370(0x5A, t, 2, speed);
        func_00617370(0x74, t, 2, speed);
        func_00617370(0x9C, t, 2, speed);
        func_00617370(0xBA, t, 2, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1C, t, 0, 0xBC, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x26, t, 0, 0xBE, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3A, t, 0, 0xBB, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 0, 0xBD, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x62, t, 0, 0xBC, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x68, t, 0, 0xBE, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x88, t, 0, 0xBB, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x92, t, 0, 0xBD, speed);
        break;
    case 0xCD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x82, t, 0, 2, speed);
        func_00617370(0x5E, t, 2, speed);
        break;
    case 0xCE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x62, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 2, 0, speed);
        if (t->unk4 == 1) {
            func_00617370(0x70, t, 3, speed);
        } else {
            func_00617370(0x70, t, 2, speed);
        }
        break;
    case 0xCF:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0x33, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 2, 0, speed);
        func_00617370(0x48, t, 2, speed);
        break;
    case 0xDC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4E, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6C, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDC, t, 0, 2, speed);
        func_00617370(0x12, t, 0, speed);
        func_00617370(0x1C, t, 0, speed);
        func_00617370(0x2A, t, 0, speed);
        func_00617370(0x34, t, 0, speed);
        func_00617370(0x9A, t, 0, speed);
        func_00617370(0xB2, t, 0, speed);
        func_00617370(0xDC, t, 0, speed);
        break;
    case 0xDD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(1, t, 0x30, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x58, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6A, t, 0, 2, speed);
        func_00617370(2, t, 1, speed);
        break;
    case 0xDE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB2, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB8, t, 5, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xCA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xEA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x104, t, 0, 2, speed);
        func_00617370(0x12, t, 0, speed);
        func_00617370(0x1C, t, 0, speed);
        func_00617370(0x2A, t, 0, speed);
        func_00617370(0x34, t, 0, speed);
        func_00617370(0xB2, t, 0, speed);
        func_00617370(0xCA, t, 0, speed);
        func_00617370(0xEA, t, 0, speed);
        func_00617370(0x104, t, 0, speed);
        break;
    case 0xE0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(1, t, 0x30, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x58, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x70, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x96, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0, 2, speed);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0x32, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 4, 0, speed);
        func_00617370(0x9E, t, 2, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0x35, 3, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8A, t, 0x35, 3, speed);
        break;
    }
}

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
void func_005E05A0(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
        if (t->unk8 == 7) {
            if (t->unk9 == 0 || t->unk9 == 3) {
                if (t->unkA == 8) {
                    crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x86, speed);
                    crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 2, 0, speed);
                }
            }
        }
        break;
    case 0x66:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 0x15, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0x14, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x66, t, 0x17, 0, speed);
        break;
    case 0x67:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0x12, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 8, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 2, 0, speed);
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
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 1, 0, speed);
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
        if (t->unkC42 == 2) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x2E, t, 0, 0x9E, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x2E, t, 0, 0x67, speed);
        }
        break;
    case 0x12F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 2, 0, speed);
        break;
    case 0x136:
        if (t->unk8 == 7) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x86, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
        } else {
            request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0xA, 0, speed);
            if (t->unkC42 == 2) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(6, t, 0, 0x9A, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(6, t, 0, 0x63, speed);
            }
        }
        break;
    case 0x137:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0x12, 0, speed);
        if (t->unkC42 == 2) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, 0x9D, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, 0x66, speed);
        }
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9C, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAE, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD6, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0x13, 0, speed);
        if (t->unkC42 == 2) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x9C, t, 0, 0x9C, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x9C, t, 0, 0x65, speed);
        }
        break;
    case 0x139:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 0, speed);
        if (t->unk8 == 7) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0xB8, speed);
        } else {
            if (t->unkC42 == 2) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x9B, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x64, speed);
            }
        }
        break;
    case 0x13A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0xA, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 0, speed);
        if (t->unkC42 == 2) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 0, 0x9F, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 0, 0x7F, speed);
        }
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
    case 0x19E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x42, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0x12, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x98, t, 4, 0, speed);
        break;
    case 0x19F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0x12, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAE, t, 4, 0, speed);
        break;
    }
}

/* Requests the sounds of the actor's motions as their listed frames pass; does nothing while byte 0xBBB is set. */
void func_00601050(MotionActor *t, f32 speed) {
    if (t->unkBBB == 0) {
        switch ((u16)t->layers[0].frame) {
        case 0x64:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0xB, 0, speed);
            break;
        case 0x96:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 2, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
            break;
        case 0x97:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
            break;
        case 0x98:
        case 0x99:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 4, 2, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7E, t, 0, 2, speed);
            break;
        case 0x9A:
        case 0x9B:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 0, 2, speed);
            break;
        case 0x9C:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 3, 0, speed);
            break;
        case 0x9D:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 3, 0, speed);
            break;
        case 0xFA:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 3, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 8, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 3, 0, speed);
            break;
        case 0xFB:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 3, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x90, t, 8, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 3, 0, speed);
            break;
        case 0xFC:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 9, 0, speed);
            break;
        case 0xFD:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 8, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x8E, t, 9, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xD2, t, 2, 0, speed);
            break;
        case 0x100:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 9, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0xC, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x66, t, 3, 0, speed);
            break;
        case 0x12C:
            break;
        case 0x12D:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(1, t, 7, 0, speed);
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x94, t, 3, 0, speed);
            break;
        case 0x12E:
            break;
        }
    }
}
