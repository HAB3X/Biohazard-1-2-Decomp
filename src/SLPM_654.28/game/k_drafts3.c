/* GAME.BIN (File 1): guarded drafts, third set: the actors' motion crossing dispatchers. Each sits under NON_MATCHING
   with one line on what differs; the original assembly still builds. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                    /* 0x2 */
    u8 pad3[0x8 - 0x3];
    u8 unk8;                    /* 0x8 */
    u8 pad9[0x92 - 0x9];
    s16 unk92;                  /* 0x92 */
    u8 pad94[0x148 - 0x94];
    u8 unk148;                  /* 0x148 */
    u8 pad149[0x1E4 - 0x149];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0x520 - 0x264];
    s16 unk520;                 /* 0x520 */
    u8 pad522[0x54F - 0x522];
    u8 unk54F;                  /* 0x54F */
    u8 pad550[0xCA8 - 0x550];
    u16 unkCA8;                 /* 0xCA8: the weapon in hand */
} MotionActor;

/* A weapon kind's record (0x44 bytes): its flags. */
typedef struct {
    u32 flags;
    u8 pad4[0x44 - 4];
} WeaponRecord;

extern WeaponRecord D_006E5940[];

void MotEvent_Attack(s32 frame, MotionActor *t, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Footstep0(s32 frame, MotionActor *t, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);
void create_actor_effect_callback_after_resource_frame_crossing_candidate(s32 frame, MotionActor *t, f32 speed);
void dispatch_actor_6b4420_control_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 what, f32 speed);
void dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(MotionActor *t, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 unused, s32 se, f32 speed);
void emit_alternate_actor_audio_range_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);
void emit_model_node_audio_selector_on_frame_crossing_candidate(s32 frame, MotionActor *t, s32 a, f32 speed);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);

/* Runs the sound and effect events of eighteen paired motions as their listed frames pass. */
#ifdef NON_MATCHING /* OTHER, 78 words off (313 against 315 instructions), confidence high: translated from the assembly call by call, so every frame, sound and condition comes from it; the compiled switch differs in how it shares blocks between cases; next: compare the case order and the cases that share a block with the original's jump layout */
void dispatch_eighteen_paired_motion_audio_node_effect_schedules_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[1].frame) {
    case 4:
    case 0x36:
        MotEvent_Sound(0, t, 2, 3, speed);
        MotEvent_Attack(0xA, t, 0, 0x7A, speed);
        break;
    case 5:
    case 0x37:
        MotEvent_Effect(0x8E, t, 1, 0, 0, speed);
        MotEvent_Attack(0x90, t, 0, 0x7A, speed);
        break;
    case 6:
    case 0x38:
        MotEvent_Footstep(0x4C, t, 2, speed);
        break;
    case 7:
    case 0x39:
        MotEvent_Sound(0x3C, t, 2, 3, speed);
        MotEvent_Attack(0x50, t, 0, 0x7C, speed);
        break;
    case 8:
    case 0x3A:
        MotEvent_Effect(0x64, t, 1, 0, 0, speed);
        MotEvent_Attack(0x66, t, 0, 0x7C, speed);
        break;
    case 9:
    case 0x3B:
        MotEvent_Effect(0x42, t, 0, 0x11, 3, speed);
        break;
    case 0xB:
    case 0x3D:
        MotEvent_Sound(0x2E, t, 2, 3, speed);
        MotEvent_Attack(0x28, t, 0, 0x7B, speed);
        break;
    case 0xC:
    case 0x3E:
        MotEvent_Effect(0x6E, t, 1, 0, 0, speed);
        MotEvent_Attack(0x70, t, 0, 0x7B, speed);
        break;
    case 0xD:
    case 0x3F:
        MotEvent_Footstep(0x90, t, 2, speed);
        break;
    case 0x10:
    case 0x42:
        MotEvent_Sound(0x3C, t, 2, 3, speed);
        break;
    case 0x11:
    case 0x43:
        MotEvent_Sound(0x46, t, 2, 3, speed);
        break;
    case 0x12:
    case 0x44:
        MotEvent_Effect(0x1A, t, 0, 0xC, 1, speed);
        break;
    case 0x13:
    case 0x45:
        MotEvent_Effect(0x1A, t, 0, 0x10, 1, speed);
        break;
    case 0x14:
    case 0x46:
        MotEvent_Effect(0x26, t, 0, 0xC, 2, speed);
        break;
    case 0x15:
    case 0x47:
        MotEvent_Effect(0x26, t, 0, 0x10, 2, speed);
        break;
    case 0x1A:
    case 0x4C:
        MotEvent_Effect(0x15, t, 0, 5, 4, speed);
        MotEvent_Effect(0x25, t, 0, 5, 4, speed);
        MotEvent_Effect(0x34, t, 0, 5, 4, speed);
        MotEvent_Effect(0x45, t, 0, 5, 4, speed);
        break;
    case 0x1E:
    case 0x50:
        MotEvent_Effect(0x26, t, 0, 0xC, 2, speed);
        break;
    case 0x52:
        break;
    case 0x20:
        MotEvent_Effect(0x1A, t, 0, 0xC, 1, speed);
        break;
    }
}
#endif

/* Plays the sounds of the 60f710 actor's primary motions as their listed frames pass. */
#ifdef NON_MATCHING /* OTHER, 74 words off (362 against 364), confidence high: translated from the assembly call by call, so every frame, sound and condition comes from it; the compiled switch differs in how it shares blocks between cases; next: compare the case order and the cases that share a block with the original's jump layout */
void dispatch_actor_60f710_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 0, speed);
        break;
    case 0x6A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 2, 0, speed);
        break;
    case 0x6B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 0, speed);
        break;
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 0, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 0, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4C, t, 0, 0, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x131:
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 6, 0, speed);
        break;
    case 0x12F:
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 0, speed);
        break;
    case 0x136:
    case 0x137:
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 0, speed);
        break;
    case 0x139:
    case 0x13A:
    case 0x13B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 0, speed);
        break;
    case 0x13C:
    case 0x13D:
    case 0x13E:
    case 0x13F:
    case 0x140:
    case 0x141:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 0, speed);
        break;
    case 0x142:
    case 0x143:
    case 0x144:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 6, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 0, speed);
        break;
    case 0x14A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 4, 0, speed);
        break;
    }
}
#endif

/* Plays the sounds of the primary motions of the 67d440 actor family as their listed frames pass. */
#ifdef NON_MATCHING /* OTHER, 55 words off (477 against 483), confidence high: translated from the assembly call by call, so every frame, sound and condition comes from it; the compiled switch differs in how it shares blocks between cases; next: compare the case order and the cases that share a block with the original's jump layout */
void request_sound_crossings_for_primary_clip67d440_family_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x68:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 8, 2, speed);
        break;
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 8, 2, speed);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5C, t, 0, 2, speed);
        break;
    case 0x98:
    case 0x99:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        break;
    case 0x9A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x16, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        break;
    case 0x9B:
    case 0x9C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        break;
    case 0x9E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 2, 0, speed);
        break;
    case 0x9D:
    case 0x9F:
    case 0xA0:
        break;
    case 0xA1:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 3, 0, speed);
        break;
    case 0xA2:
    case 0xA5:
    case 0xA7:
        break;
    case 0xA9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xE, 0, speed);
        break;
    case 0xA4:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 2, 0, speed);
        break;
    case 0xAB:
    case 0xAC:
        break;
    case 0xAD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 2, 0, speed);
        break;
    case 0xAE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x42, t, 0, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        break;
    case 0xC9:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(6, t, 0xA, 0, speed);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x38, t, 2, 0, speed);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0xC, 0, speed);
        break;
    case 0x136:
    case 0x141:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 4, 0, speed);
        break;
    case 0x137:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 2, 0, speed);
        break;
    case 0x138:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x22, t, 4, 0, speed);
        break;
    case 0x139:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 2, 0, speed);
        break;
    case 0x13B:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 7, 0, speed);
        break;
    case 0x13C:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 7, 0, speed);
        break;
    case 0x192:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 0xC, 0, speed);
        break;
    case 0x196:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0xA, 0, speed);
        break;
    case 0x1F6:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0xC, 0, speed);
        break;
    case 0x1FE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xA, 0, speed);
        break;
    }
}
#endif

/* Plays the sounds of the 6509a0 actor's primary motions as their listed frames pass. */
#ifdef NON_MATCHING /* OTHER, 167 words off (618 against 619), confidence high: translated from the assembly call by call, so every frame, sound and condition comes from it; the compiled switch differs in how it shares blocks between cases; next: compare the case order and the cases that share a block with the original's jump layout */
void request_actor_6509a0_primary_motion_sound_crossing_schedules_candidate(MotionActor *t, f32 speed) {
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
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0, 0, speed);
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
    case 0xCF:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 1, 0, speed);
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
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0x10, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x66, t, 0x10, 0, speed);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0x10, 0, speed);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1A, t, 0, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 1, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 1, 0, speed);
        break;
    case 0x136:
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
    case 0x19A:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 4, 0, speed);
        break;
    case 0x19D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 4, 0, speed);
        break;
    case 0x19E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 4, 0, speed);
        break;
    case 0x19F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xC, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x54, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x68, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x74, t, 4, 0, speed);
        break;
    case 0x1A0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 4, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x9E, t, 0, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA8, t, 0, 0, speed);
        break;
    case 0xD3:
        break;
    case 0xD0:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x32, t, 1, 0, speed);
        break;
    }
}
#endif

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
#ifdef NON_MATCHING /* OTHER, 99 words off (318 against 319), confidence high: translated from the assembly call by call, so every frame, sound and condition comes from it; the compiled switch differs in how it shares blocks between cases; next: compare the case order and the cases that share a block with the original's jump layout */
void request_actor_651350_primary_motion_sounds_with_520_admission_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x64:
    case 0x65:
        switch (t->unk520) {
        case 0:
            request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 8, 2, speed);
            break;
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
#endif

/* Requests the sounds and effects of the actor's motions as their listed frames pass. */
#ifdef NON_MATCHING /* OTHER, 3744 words off (4257 against 4255), confidence high: translated from the assembly call by call, so every frame, sound and condition comes from it; the compiled switch differs in how it shares blocks between cases; next: compare the case order and the cases that share a block with the original's jump layout */
void dispatch_actor_two_motion_banks_audio_and_effect_frame_schedules_candidate(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0xA0:
        MotEvent_Footstep0(0xE, t, 0, speed);
        MotEvent_Footstep0(0x2E, t, 0, speed);
        break;
    case 0xA1:
        MotEvent_Footstep0(0xE, t, 0, speed);
        MotEvent_Footstep0(0x2E, t, 0, speed);
        break;
    case 0xA2:
        MotEvent_Footstep0(0x18, t, 0, speed);
        MotEvent_Footstep0(0x34, t, 0, speed);
        break;
    case 0xA3:
        MotEvent_Footstep0(0x18, t, 0, speed);
        MotEvent_Footstep0(0x34, t, 0, speed);
        break;
    case 0xA4:
        MotEvent_Footstep0(0x12, t, 0, speed);
        MotEvent_Footstep0(0x32, t, 0, speed);
        break;
    case 0xA5:
        MotEvent_Footstep0(0x28, t, 0, speed);
        MotEvent_Footstep0(0x46, t, 0, speed);
        break;
    case 0xA6:
        MotEvent_Footstep0(0x1E, t, 0, speed);
        MotEvent_Footstep0(0x3E, t, 0, speed);
        break;
    case 0xA7:
        MotEvent_Footstep0(0x24, t, 0, speed);
        MotEvent_Footstep0(0x40, t, 0, speed);
        break;
    case 0xAF:
        MotEvent_Footstep0(1, t, 0, speed);
        MotEvent_Footstep0(0x1F, t, 0, speed);
        break;
    case 0xB0:
        MotEvent_Footstep0(0x19, t, 0, speed);
        MotEvent_Footstep0(0x41, t, 0, speed);
        break;
    case 0x17A:
        MotEvent_Footstep0(0x12, t, 0, speed);
        MotEvent_Footstep0(0x24, t, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep0(4, t, 0, speed);
        MotEvent_Footstep0(0xA, t, 0, speed);
        switch ((u16)t->layers[1].frame) {
        case 0x65:
            MotEvent_Footstep(0x1A, t, 0, speed);
            MotEvent_Footstep(0x46, t, 0, speed);
            MotEvent_Footstep(0x74, t, 0, speed);
            MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
            MotEvent_Effect(0x46, t, 6, 0x82, 0, speed);
            MotEvent_Effect(0x74, t, 6, 0x81, 0, speed);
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
            MotEvent_Footstep(0x1A, t, 0, speed);
            MotEvent_Footstep(0x3C, t, 0, speed);
            MotEvent_Footstep(0x60, t, 0, speed);
            MotEvent_Footstep(0x82, t, 0, speed);
            if (t->unk2 == 0) {
                MotEvent_Sound(0x58, t, 2, 8, speed);
            } else {
                emit_alternate_actor_audio_range_on_frame_crossing_candidate(0x58, t, 0, 5, speed);
            }
            MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
            MotEvent_Effect(0x3C, t, 6, 0x82, 0, speed);
            MotEvent_Effect(0x60, t, 6, 0x81, 0, speed);
            MotEvent_Effect(0x82, t, 6, 0x82, 0, speed);
            break;
        case 0x68:
            MotEvent_Footstep(8, t, 0, speed);
            MotEvent_Footstep(0x18, t, 0, speed);
            break;
        case 0x7C:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x56, t, 0, speed);
            MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
            MotEvent_Effect(0x56, t, 6, 0x82, 0, speed);
            break;
        case 0x7D:
            MotEvent_Footstep(0x1A, t, 0, speed);
            MotEvent_Footstep(0x32, t, 0, speed);
            MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
            MotEvent_Effect(0x32, t, 6, 0x82, 0, speed);
            break;
        case 0x7E:
            MotEvent_Footstep(0x10, t, 0, speed);
            MotEvent_Footstep(0x3C, t, 0, speed);
            MotEvent_Footstep(0x66, t, 0, speed);
            MotEvent_Footstep(0x96, t, 0, speed);
            MotEvent_Effect(0x10, t, 6, 0x41, 0, speed);
            MotEvent_Effect(0x3C, t, 6, 0x42, 0, speed);
            MotEvent_Effect(0x66, t, 6, 0x41, 0, speed);
            MotEvent_Effect(0x96, t, 6, 0x42, 0, speed);
            break;
        case 0x7F:
            MotEvent_Footstep(0, t, 0, speed);
            MotEvent_Footstep(0x14, t, 0, speed);
            break;
        case 0x83:
            MotEvent_Sound(0x40, t, 2, 0xA, speed);
            break;
        case 0x84:
            MotEvent_Sound(0x1C, t, 2, 0xA, speed);
            break;
        case 0x85:
            MotEvent_Footstep(0xA, t, 0, speed);
            break;
        case 0x86:
            MotEvent_Footstep(0xC, t, 0, speed);
            break;
        case 0x87:
            MotEvent_Footstep(0x1A, t, 0, speed);
            MotEvent_Footstep(0x52, t, 0, speed);
            MotEvent_Footstep(0x3C, t, 3, speed);
            MotEvent_Sound(0x5C, t, 2, 0xA, speed);
            MotEvent_Footstep(0x68, t, 3, speed);
            break;
        case 0x88:
            MotEvent_Footstep(0x2A, t, 0, speed);
            MotEvent_Footstep(0x2C, t, 3, speed);
            MotEvent_Sound(0x70, t, 2, 0xA, speed);
            break;
        case 0x89:
            MotEvent_Footstep(0x30, t, 0, speed);
            MotEvent_Footstep(0x4C, t, 0, speed);
            MotEvent_Footstep(0x6C, t, 0, speed);
            MotEvent_Footstep(0x58, t, 3, speed);
            MotEvent_Sound(0x7E, t, 2, 8, speed);
            break;
        case 0x8A:
            MotEvent_Footstep(0x28, t, 0, speed);
            MotEvent_Sound(0x32, t, 2, 0xA, speed);
            break;
        case 0x8B:
            MotEvent_Footstep(0x28, t, 0, speed);
            MotEvent_Sound(0x32, t, 2, 0xA, speed);
            break;
        case 0x92:
            MotEvent_Footstep(0x2A, t, 0, speed);
            MotEvent_Footstep(0x4C, t, 0, speed);
            break;
        case 0x8D:
            MotEvent_Footstep(0xA, t, 0, speed);
            MotEvent_Footstep(0x16, t, 0, speed);
            break;
        case 0x8E:
            MotEvent_Footstep(0x50, t, 3, speed);
            MotEvent_Sound(0x36, t, 2, 0xA, speed);
            break;
        case 0x8F:
            MotEvent_Footstep(8, t, 3, speed);
            MotEvent_Sound(0xA, t, 2, 0xA, speed);
            break;
        case 0x95:
            MotEvent_Footstep(0x20, t, 0, speed);
            MotEvent_Footstep(0x32, t, 0, speed);
            break;
        case 0x99:
            MotEvent_Footstep(0x5C, t, 2, speed);
            MotEvent_Footstep(0xBA, t, 2, speed);
            break;
        case 0x9A:
            MotEvent_Effect(0x7E, t, 2, 0, 0, speed);
            MotEvent_Footstep(0x30, t, 2, speed);
            MotEvent_Footstep(0x5E, t, 2, speed);
            MotEvent_Footstep(0x7E, t, 0, speed);
            break;
        case 0xA9:
            MotEvent_Footstep(8, t, 0, speed);
            MotEvent_Footstep(0x18, t, 0, speed);
            MotEvent_Footstep(0x62, t, 0, speed);
            MotEvent_Footstep(0x7E, t, 0, speed);
            break;
        case 0xAC:
            MotEvent_Footstep(0x1D, t, 0, speed);
            MotEvent_Footstep(0x32, t, 0, speed);
            break;
        case 0xAD:
            MotEvent_Footstep(0x27, t, 0, speed);
            MotEvent_Footstep(0x48, t, 0, speed);
            MotEvent_Footstep(0x71, t, 0, speed);
            MotEvent_Footstep(0x96, t, 0, speed);
            break;
        case 0xAE:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x46, t, 0, speed);
            MotEvent_Footstep(0x68, t, 0, speed);
            MotEvent_Footstep(0x8D, t, 0, speed);
            break;
        case 0xB1:
            MotEvent_Footstep(0x14, t, 0, speed);
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Footstep(0x7A, t, 0, speed);
            MotEvent_Footstep(0x8C, t, 0, speed);
            break;
        case 0xB9:
            MotEvent_Footstep(0xA, t, 0, speed);
            MotEvent_Footstep(0x2A, t, 0, speed);
            break;
        case 0xBC:
            MotEvent_Footstep(0x2C, t, 0, speed);
            break;
        case 0xBD:
            MotEvent_Footstep(6, t, 0, speed);
            MotEvent_Footstep(0x33, t, 0, speed);
            MotEvent_Footstep(0x54, t, 0, speed);
            MotEvent_Footstep(0x86, t, 0, speed);
            break;
        case 0xBE:
            MotEvent_Footstep(0x37, t, 0, speed);
            MotEvent_Footstep(0x52, t, 0, speed);
            MotEvent_Footstep(0x86, t, 0, speed);
            MotEvent_Footstep(0xA3, t, 0, speed);
            break;
        case 0xBF:
            MotEvent_Footstep(0x2E, t, 0, speed);
            break;
        case 0xC0:
            MotEvent_Footstep(0x32, t, 0, speed);
            break;
        case 0xC1:
            MotEvent_Footstep(0x14, t, 0, speed);
            MotEvent_Footstep(0x5E, t, 0, speed);
            break;
        case 0xC2:
            MotEvent_Footstep(0x14, t, 0, speed);
            MotEvent_Footstep(0x86, t, 0, speed);
            break;
        case 0xD5:
            MotEvent_Footstep(0xC, t, 0, speed);
            break;
        case 0xD7:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Attack(0x12, t, 1, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 0, speed);
            break;
        case 0xFC:
            MotEvent_Attack(0x12, t, 1, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 0, speed);
            break;
        case 0xFD:
            MotEvent_Attack(0x12, t, 1, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 0, speed);
            break;
        case 0xE3:
            MotEvent_Footstep(0xC, t, 0, speed);
            break;
        case 0xE7:
            MotEvent_Footstep(2, t, 0, speed);
            MotEvent_Footstep(0x29, t, 0, speed);
            MotEvent_Footstep(0x49, t, 0, speed);
            MotEvent_Footstep(0x74, t, 0, speed);
            MotEvent_Footstep(0xBE, t, 0, speed);
            break;
        case 0xE8:
            MotEvent_Footstep(0, t, 0, speed);
            MotEvent_Footstep(0x18, t, 0, speed);
            MotEvent_Footstep(0x68, t, 0, speed);
            MotEvent_Footstep(0x85, t, 0, speed);
            MotEvent_Footstep(0xA5, t, 0, speed);
            MotEvent_Footstep(0xC4, t, 0, speed);
            break;
        case 0xE9:
            MotEvent_Sound(0xA, t, 2, 3, speed);
            MotEvent_Footstep(0x14, t, 0, speed);
            MotEvent_Footstep(0x2A, t, 0, speed);
            MotEvent_Attack(0xA, t, 1, 0, speed);
            MotEvent_Attack(0x18, t, 3, 0, speed);
            break;
        case 0xED:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x1E, t, 0, speed);
            MotEvent_Footstep(0x36, t, 0, speed);
            break;
        case 0x11E:
            MotEvent_Footstep(0x3A, t, 0, speed);
            MotEvent_Sound(0x12, t, 2, 3, speed);
            MotEvent_Attack(0x10, t, 0, 0x7E, speed);
            MotEvent_Attack(0x16, t, 3, 0, speed);
            break;
        case 0x154:
            MotEvent_Footstep(0x2A, t, 0, speed);
            MotEvent_Footstep(0x54, t, 0, speed);
            MotEvent_Footstep(0x7A, t, 0, speed);
            break;
        case 0x155:
            MotEvent_Footstep(0x3C, t, 0, speed);
            MotEvent_Footstep(0x54, t, 0, speed);
            MotEvent_Footstep(0x6A, t, 0, speed);
            MotEvent_Footstep(0x8A, t, 0, speed);
            break;
        case 0x156:
            MotEvent_Footstep(0x54, t, 0, speed);
            MotEvent_Footstep(0x6E, t, 0, speed);
            MotEvent_Footstep(0x8A, t, 0, speed);
            MotEvent_Footstep(0xB2, t, 0, speed);
            break;
        case 0x157:
            MotEvent_Footstep(0x28, t, 0, speed);
            MotEvent_Footstep(0x5C, t, 0, speed);
            MotEvent_Footstep(0x70, t, 0, speed);
            MotEvent_Footstep(0x84, t, 0, speed);
            MotEvent_Footstep(0x9E, t, 0, speed);
            MotEvent_Footstep(0xB8, t, 0, speed);
            break;
        case 0x158:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 0, speed);
            break;
        case 0x159:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 0, speed);
            break;
        case 0x15A:
        case 0x15B:
            if (t->unk54F == 0x39) {
                MotEvent_Attack(1, t, 0, 0xC8, speed);
                MotEvent_Attack(0x64, t, 3, 0, speed);
            }
            break;
        case 0x15C:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 0, speed);
            break;
        case 0x15D:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 0, speed);
            break;
        case 0x160:
            MotEvent_Footstep(0x12, t, 0, speed);
            break;
        case 0x165:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x24, t, 0, speed);
            break;
        case 0x169:
            MotEvent_Footstep(0x14, t, 0, speed);
            MotEvent_Footstep(0x20, t, 0, speed);
            MotEvent_Footstep(0x36, t, 0, speed);
            break;
        case 0x172:
            MotEvent_Footstep(8, t, 0, speed);
            break;
        case 0x174:
            MotEvent_Footstep(0x10, t, 0, speed);
            break;
        case 0x17D:
            MotEvent_Footstep(8, t, 0, speed);
            break;
        case 0x19A:
            MotEvent_Footstep(0x16, t, 0, speed);
            break;
        case 0x19C:
        case 0x19F:
        case 0x1A1:
            MotEvent_Effect(0x28, t, 4, 0, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x28, t, 0, 6, speed);
            break;
        case 0x19D:
            MotEvent_Footstep(8, t, 0, speed);
            MotEvent_Footstep(0x1C, t, 0, speed);
            break;
        case 0x1A2:
            MotEvent_Footstep(0x20, t, 0, speed);
            MotEvent_Footstep(0x30, t, 0, speed);
            break;
        case 0x1A3:
            MotEvent_Footstep(0x12, t, 0, speed);
            MotEvent_Footstep(0x20, t, 0, speed);
            break;
        case 0x1A4:
            MotEvent_Footstep(0x10, t, 0, speed);
            MotEvent_Footstep(0x26, t, 0, speed);
            break;
        case 0x1A5:
            MotEvent_Footstep(0x1E, t, 0, speed);
            MotEvent_Footstep(0x46, t, 0, speed);
            break;
        case 0x1A6:
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 2, speed);
            break;
        case 0x1A7:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
            break;
        case 0x1A9:
            MotEvent_Footstep(0x16, t, 0, speed);
            break;
        case 0x1AC:
            MotEvent_Footstep(0xA, t, 0, speed);
            MotEvent_Footstep(0x1C, t, 0, speed);
            break;
        case 0x1B1:
            MotEvent_Footstep(0x22, t, 0, speed);
            break;
        case 0x1B2:
            MotEvent_Footstep(0x20, t, 0, speed);
            break;
        case 0x1B3:
            MotEvent_Footstep(0xE, t, 0, speed);
            MotEvent_Footstep(0x26, t, 0, speed);
            break;
        case 0x1B4:
            MotEvent_Footstep(0x1A, t, 0, speed);
            MotEvent_Footstep(0x44, t, 0, speed);
            break;
        case 0x1C1:
            MotEvent_Footstep(8, t, 0, speed);
            MotEvent_Footstep(0x16, t, 0, speed);
            break;
        case 0x1C4:
            MotEvent_Footstep(0xA, t, 0, speed);
            MotEvent_Footstep(0x1C, t, 0, speed);
            break;
        case 0x1C9:
            MotEvent_Footstep(0x12, t, 0, speed);
            MotEvent_Footstep(0x24, t, 0, speed);
            break;
        case 0x1CA:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x20, t, 0, speed);
            break;
        case 0x1CB:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x24, t, 0, speed);
            break;
        case 0x1CC:
            MotEvent_Footstep(0x1E, t, 0, speed);
            MotEvent_Footstep(0x48, t, 0, speed);
            break;
        case 0x1D0:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x18, t, 0, speed);
            break;
        case 0x1D2:
            MotEvent_Footstep(0x20, t, 0, speed);
            MotEvent_Footstep(0x2E, t, 0, speed);
            break;
        case 0x1D3:
            MotEvent_Footstep(0x14, t, 0, speed);
            MotEvent_Footstep(0x20, t, 0, speed);
            break;
        case 0x1D5:
            MotEvent_Footstep(0x20, t, 0, speed);
            MotEvent_Footstep(0x2E, t, 0, speed);
            break;
        case 0x1D7:
            MotEvent_Footstep(0x20, t, 0, speed);
            MotEvent_Footstep(0x2E, t, 0, speed);
            break;
        case 0x1D8:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x20, t, 0, speed);
            break;
        case 0x1D9:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x20, t, 0, speed);
            break;
        case 0x1DB:
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, speed);
            MotEvent_Effect(0, t, 5, 0x1D, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 2, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x38, t, 0, 3, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x62, t, 0, 0x18, speed);
            break;
        case 0x1DC:
            MotEvent_Footstep(0x10, t, 0, speed);
            MotEvent_Footstep(0x26, t, 0, speed);
            break;
        case 0x1DD:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x48, t, 0, speed);
            break;
        case 0xEB:
            MotEvent_Footstep(0xD, t, 0, speed);
            MotEvent_Footstep(0x1F, t, 0, speed);
            break;
        case 0xEC:
            MotEvent_Footstep(0x28, t, 0, speed);
            MotEvent_Footstep(0x3C, t, 0, speed);
            break;
        case 0x108:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
            MotEvent_Sound(0xE, t, 2, 3, speed);
            MotEvent_Attack(0xE, t, 2, 0, speed);
            MotEvent_Attack(0x16, t, 3, 0, speed);
            break;
        case 0x109:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
            MotEvent_Sound(0xE, t, 2, 3, speed);
            MotEvent_Attack(0xE, t, 2, 0, speed);
            MotEvent_Attack(0x16, t, 3, 0, speed);
            break;
        case 0x10A:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
            MotEvent_Sound(0xE, t, 2, 3, speed);
            MotEvent_Attack(0xE, t, 2, 0, speed);
            MotEvent_Attack(0x16, t, 3, 0, speed);
            break;
        case 0x10C:
            MotEvent_Footstep(0x16, t, 0, speed);
            break;
        case 0x10D:
            MotEvent_Footstep(0xC, t, 0, speed);
            break;
        case 0x10E:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
            break;
        case 0x10F:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
            break;
        case 0x110:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
            break;
        case 0x115:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
            MotEvent_Sound(0xE, t, 2, 3, speed);
            MotEvent_Attack(0xE, t, 2, 0, speed);
            MotEvent_Attack(0x12, t, 3, 0, speed);
            break;
        case 0x116:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
            MotEvent_Sound(0xE, t, 2, 3, speed);
            MotEvent_Attack(0x10, t, 2, 0, speed);
            MotEvent_Attack(0x14, t, 3, 0, speed);
            break;
        case 0x117:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
            MotEvent_Sound(0xE, t, 2, 3, speed);
            MotEvent_Attack(0xE, t, 2, 0, speed);
            MotEvent_Attack(0x12, t, 3, 0, speed);
            break;
        case 0x119:
            MotEvent_Footstep(0x10, t, 0, speed);
            MotEvent_Footstep(0x2A, t, 0, speed);
            break;
        case 0x11A:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x30, t, 0, speed);
            break;
        case 0x346:
            MotEvent_Footstep(0x1E, t, 0, speed);
            MotEvent_Footstep(0x32, t, 0, speed);
            break;
        case 0x348:
            MotEvent_Footstep(0x28, t, 0, speed);
            MotEvent_Footstep(0x40, t, 0, speed);
            break;
        case 0x349:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x22, t, 0, speed);
            MotEvent_Footstep(0x36, t, 0, speed);
            break;
        case 0x34E:
            MotEvent_Footstep(0x16, t, 0, speed);
            MotEvent_Footstep(0x28, t, 0, speed);
            break;
        case 0x350:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x2A, t, 0, speed);
            break;
        case 0x351:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x22, t, 0, speed);
            MotEvent_Footstep(0x36, t, 0, speed);
            break;
        case 0x1F9:
            MotEvent_Footstep(0x18, t, 0, speed);
            MotEvent_Footstep(0x2E, t, 0, speed);
            MotEvent_Footstep(0x5A, t, 0, speed);
            break;
        case 0x1FB:
            MotEvent_Footstep(0x20, t, 0, speed);
            MotEvent_Footstep(0x32, t, 0, speed);
            MotEvent_Footstep(0x60, t, 0, speed);
            break;
        case 0x1FF:
            MotEvent_Footstep(0x20, t, 0, speed);
            MotEvent_Footstep(0x32, t, 0, speed);
            MotEvent_Footstep(0x46, t, 0, speed);
            break;
        case 0x200:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x2A, t, 0, speed);
            MotEvent_Footstep(0x38, t, 0, speed);
            MotEvent_Footstep(0x50, t, 0, speed);
            break;
        case 0x201:
            MotEvent_Footstep(0x14, t, 0, speed);
            MotEvent_Footstep(0x54, t, 2, speed);
            MotEvent_Footstep(0x130, t, 0, speed);
            MotEvent_Footstep(0x172, t, 0, speed);
            break;
        case 0x205:
            MotEvent_Footstep(4, t, 0, speed);
            MotEvent_Footstep(0x40, t, 0, speed);
            break;
        case 0x206:
            MotEvent_Footstep(0x14, t, 0, speed);
            MotEvent_Footstep(0x50, t, 0, speed);
            break;
        case 0x207:
            MotEvent_Footstep(0x10, t, 1, speed);
            MotEvent_Sound(0x22, t, 2, 8, speed);
            MotEvent_Footstep(0x24, t, 1, speed);
            break;
        case 0x208:
            MotEvent_Footstep(0xA, t, 0, speed);
            MotEvent_Footstep(0x40, t, 0, speed);
            break;
        case 0x209:
            MotEvent_Footstep(0x10, t, 0, speed);
            MotEvent_Footstep(0x4C, t, 0, speed);
            break;
        case 0x20A:
            MotEvent_Footstep(6, t, 1, speed);
            MotEvent_Sound(0x1A, t, 2, 8, speed);
            MotEvent_Footstep(0x1C, t, 1, speed);
            break;
        case 0x20B:
            MotEvent_Sound(0xC, t, 2, 0xA, speed);
            MotEvent_Footstep(0xE, t, 0, speed);
            MotEvent_Footstep(0x4E, t, 0, speed);
            break;
        case 0x20C:
            MotEvent_Footstep(0x12, t, 0, speed);
            MotEvent_Sound(0x20, t, 2, 0xA, speed);
            MotEvent_Footstep(0x4E, t, 0, speed);
            break;
        case 0x20D:
            MotEvent_Footstep(0xB, t, 1, speed);
            MotEvent_Sound(0x10, t, 2, 8, speed);
            MotEvent_Footstep(0x28, t, 1, speed);
            break;
        case 0x20E:
            MotEvent_Footstep(2, t, 0, speed);
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Sound(0x14, t, 2, 0xA, speed);
            break;
        case 0x20F:
            MotEvent_Footstep(0xE, t, 0, speed);
            MotEvent_Sound(0x14, t, 2, 0xA, speed);
            MotEvent_Footstep(0x50, t, 0, speed);
            break;
        case 0x210:
            MotEvent_Footstep(0, t, 1, speed);
            MotEvent_Footstep(0xA, t, 1, speed);
            MotEvent_Sound(0xE, t, 2, 8, speed);
            break;
        case 0x211:
            MotEvent_Footstep(0x2C, t, 0, speed);
            MotEvent_Footstep(0x68, t, 0, speed);
            break;
        case 0x212:
            MotEvent_Footstep(2, t, 0, speed);
            MotEvent_Footstep(0x48, t, 0, speed);
            break;
        case 0x213:
            MotEvent_Footstep(0xE, t, 1, speed);
            MotEvent_Sound(0x1E, t, 2, 8, speed);
            MotEvent_Footstep(0x20, t, 1, speed);
            break;
        case 0x214:
            MotEvent_Footstep(6, t, 0, speed);
            MotEvent_Footstep(0x40, t, 0, speed);
            break;
        case 0x215:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x46, t, 0, speed);
            break;
        case 0x216:
            MotEvent_Footstep(6, t, 1, speed);
            MotEvent_Sound(0x18, t, 2, 8, speed);
            MotEvent_Footstep(0x1A, t, 1, speed);
            break;
        case 0x21A:
            MotEvent_Footstep(0x36, t, 0, speed);
            MotEvent_Footstep(0x42, t, 0, speed);
            break;
        case 0x21B:
            MotEvent_Footstep(0x2F, t, 0, speed);
            MotEvent_Footstep(0x6A, t, 0, speed);
            break;
        case 0x21C:
            MotEvent_Footstep(7, t, 0, speed);
            MotEvent_Footstep(0x11, t, 0, speed);
            break;
        case 0x21D:
            MotEvent_Footstep(0x23, t, 0, speed);
            MotEvent_Footstep(0x2A, t, 0, speed);
            break;
        case 0x21E:
            MotEvent_Footstep(0x71, t, 0, speed);
            MotEvent_Footstep(0x99, t, 0, speed);
            break;
        case 0x222:
            MotEvent_Footstep(0x66, t, 0, speed);
            MotEvent_Footstep(0x84, t, 0, speed);
            MotEvent_Sound(0x36, t, 0, 6, speed);
            break;
        case 0x223:
            MotEvent_Footstep(0x5E, t, 0, speed);
            MotEvent_Footstep(0x5F, t, 0, speed);
            break;
        case 0x229:
            MotEvent_Footstep(0x5C, t, 0, speed);
            break;
        case 0x22A:
            MotEvent_Footstep(0xD, t, 0, speed);
            break;
        case 0x22E:
            MotEvent_Footstep(0x42, t, 0, speed);
            break;
        case 0x234:
            MotEvent_Sound(0x22, t, 2, 8, speed);
            MotEvent_Sound(0x96, t, 0, 6, speed);
            MotEvent_Sound(0x96, t, 2, 0xC, speed);
            MotEvent_Sound(0xE0, t, 2, 0xC, speed);
            MotEvent_Sound(0x11A, t, 2, 0xC, speed);
            MotEvent_Sound(0x1A8, t, 2, 0xC, speed);
            MotEvent_Sound(0x1CC, t, 2, 0xC, speed);
            MotEvent_Footstep(0x1B4, t, 4, speed);
            MotEvent_Footstep(0x1D8, t, 4, speed);
            break;
        case 0x235:
            MotEvent_Footstep(0x10B, t, 0, speed);
            MotEvent_Footstep(8, t, 4, speed);
            MotEvent_Footstep(0x3A, t, 4, speed);
            break;
        case 0x236:
            MotEvent_Footstep(0x60, t, 0, speed);
            break;
        case 0x237:
            MotEvent_Sound(0x1E, t, 2, 8, speed);
            MotEvent_Sound(0x96, t, 0, 6, speed);
            MotEvent_Sound(0x96, t, 2, 0xC, speed);
            MotEvent_Sound(0xE0, t, 2, 0xC, speed);
            MotEvent_Sound(0x11A, t, 2, 0xC, speed);
            MotEvent_Footstep(0x1A8, t, 0, speed);
            break;
        case 0x2E1:
            MotEvent_Footstep(0x18, t, 3, speed);
            MotEvent_Footstep(0x40, t, 0, speed);
            MotEvent_Footstep(0x54, t, 0, speed);
            break;
        case 0x246:
            MotEvent_Footstep(0x24, t, 0, speed);
            MotEvent_Footstep(0x3C, t, 0, speed);
            break;
        case 0x247:
            MotEvent_Footstep(0x36, t, 0, speed);
            MotEvent_Footstep(0x54, t, 0, speed);
            MotEvent_Footstep(0x7C, t, 3, speed);
            MotEvent_Footstep(0xA2, t, 0, speed);
            break;
        case 0x248:
            MotEvent_Footstep(0x16, t, 0, speed);
            MotEvent_Footstep(0x3E, t, 0, speed);
            break;
        case 0x249:
            MotEvent_Footstep(0x20, t, 0, speed);
            MotEvent_Footstep(0x66, t, 0, speed);
            MotEvent_Footstep(0x84, t, 0, speed);
            MotEvent_Footstep(0xAC, t, 0, speed);
            MotEvent_Footstep(0xCA, t, 0, speed);
            break;
        case 0x24A:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x34, t, 0, speed);
            break;
        case 0x24B:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x34, t, 0, speed);
            break;
        case 0x24D:
            MotEvent_Footstep(0x36, t, 0, speed);
            MotEvent_Sound(0x72, t, 2, 0xC, speed);
            MotEvent_Sound(0xB2, t, 2, 0xC, speed);
            MotEvent_Sound(0xEA, t, 2, 0xC, speed);
            MotEvent_Sound(0x112, t, 2, 0xC, speed);
            break;
        case 0x24E:
            MotEvent_Footstep(2, t, 4, speed);
            MotEvent_Footstep(0x38, t, 4, speed);
            MotEvent_Sound(0x6E, t, 2, 0xC, speed);
            MotEvent_Sound(0x94, t, 2, 0xC, speed);
            MotEvent_Footstep(0xCC, t, 0, speed);
            MotEvent_Footstep(0xF2, t, 0, speed);
            MotEvent_Footstep(0x120, t, 0, speed);
            MotEvent_Footstep(0x13C, t, 0, speed);
            break;
        case 0x254:
            MotEvent_Footstep(0x10, t, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 1, speed);
            MotEvent_Sound(0x10, t, 2, 3, speed);
            MotEvent_Attack(0x10, t, 2, 0, speed);
            MotEvent_Attack(0x1E, t, 3, 0, speed);
            break;
        case 0x255:
            MotEvent_Footstep(0x10, t, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 1, speed);
            MotEvent_Sound(0x10, t, 2, 3, speed);
            MotEvent_Attack(0x10, t, 2, 0, speed);
            MotEvent_Attack(0x1C, t, 3, 0, speed);
            break;
        case 0x256:
            MotEvent_Footstep(0x14, t, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, t, 0, 1, speed);
            MotEvent_Sound(0x16, t, 2, 3, speed);
            MotEvent_Effect(0x18, t, 3, 0x12, 0, speed);
            MotEvent_Attack(0x16, t, 2, 0, speed);
            MotEvent_Attack(0x1E, t, 3, 0, speed);
            break;
        case 0x258:
            MotEvent_Footstep(0, t, 0, speed);
            MotEvent_Footstep(0x12, t, 0, speed);
            break;
        case 0x259:
            MotEvent_Footstep(0x12, t, 0, speed);
            MotEvent_Footstep(0x20, t, 0, speed);
            break;
        case 0x25A:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 1, speed);
            MotEvent_Sound(0x1E, t, 2, 3, speed);
            MotEvent_Attack(0x20, t, 2, 0, speed);
            MotEvent_Attack(0x28, t, 3, 0, speed);
            MotEvent_Footstep(0x65, t, 0, speed);
            break;
        case 0x25B:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 1, speed);
            MotEvent_Sound(0x1E, t, 2, 3, speed);
            MotEvent_Footstep(0x1E, t, 0, speed);
            MotEvent_Attack(0x26, t, 2, 0, speed);
            MotEvent_Attack(0x2C, t, 3, 0, speed);
            break;
        case 0x25C:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x24, t, 0, 1, speed);
            MotEvent_Sound(0x24, t, 2, 3, speed);
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Attack(0x28, t, 2, 0, speed);
            MotEvent_Attack(0x2E, t, 3, 0, speed);
            break;
        case 0x25D:
            MotEvent_Footstep(0x22, t, 0, speed);
            MotEvent_Footstep(0x3D, t, 0, speed);
            break;
        case 0x25E:
            MotEvent_Footstep(0x34, t, 0, speed);
            MotEvent_Footstep(0x69, t, 0, speed);
            break;
        case 0x25F:
            MotEvent_Footstep(0x18, t, 0, speed);
            MotEvent_Footstep(0x4A, t, 0, speed);
            break;
        case 0x263:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Footstep(0x36, t, 0, speed);
            break;
        case 0x266:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Footstep(0x36, t, 0, speed);
            break;
        case 0x268:
            MotEvent_Footstep(0x1E, t, 0, speed);
            break;
        case 0x269:
            MotEvent_Footstep(0x12, t, 0, speed);
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Footstep(0x3E, t, 0, speed);
            break;
        case 0x26B:
            MotEvent_Footstep(0x3A, t, 0, speed);
            break;
        case 0x2D5:
            MotEvent_Footstep(0x1A, t, 0, speed);
            MotEvent_Footstep(0x36, t, 0, speed);
            MotEvent_Footstep(0x5E, t, 0, speed);
            break;
        case 0x2D6:
            MotEvent_Footstep(0x22, t, 0, speed);
            break;
        case 0x2D7:
            MotEvent_Footstep(0x30, t, 0, speed);
            MotEvent_Footstep(0x54, t, 0, speed);
            MotEvent_Footstep(0x66, t, 0, speed);
            MotEvent_Footstep(0x7B, t, 0, speed);
            break;
        case 0x2D8:
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Footstep(0x3C, t, 0, speed);
            MotEvent_Footstep(0x5A, t, 4, speed);
            MotEvent_Footstep(0x74, t, 4, speed);
            MotEvent_Footstep(0x8A, t, 4, speed);
            MotEvent_Footstep(0xB4, t, 4, speed);
            break;
        case 0x2D9:
            MotEvent_Footstep(0x14, t, 4, speed);
            MotEvent_Footstep(0x32, t, 4, speed);
            MotEvent_Footstep(0x54, t, 4, speed);
            MotEvent_Footstep(0x76, t, 4, speed);
            break;
        case 0x2DD:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x36, t, 0, speed);
            MotEvent_Footstep(0x48, t, 0, speed);
            break;
        case 0x2DE:
            MotEvent_Footstep(0x22, t, 4, speed);
            MotEvent_Footstep(0x48, t, 4, speed);
            break;
        case 0x2DF:
            MotEvent_Footstep(0x24, t, 4, speed);
            MotEvent_Footstep(0x4C, t, 4, speed);
            break;
        case 0x302:
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Footstep(0x46, t, 0, speed);
            break;
        case 0x303:
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Footstep(0x46, t, 0, speed);
            break;
        case 0x305:
            MotEvent_Footstep(0x1A, t, 0, speed);
            MotEvent_Footstep(0x34, t, 0, speed);
            MotEvent_Footstep(0x50, t, 0, speed);
            break;
        case 0x306:
            MotEvent_Footstep(0x1A, t, 0, speed);
            MotEvent_Footstep(0x34, t, 0, speed);
            MotEvent_Footstep(0x50, t, 0, speed);
            break;
        case 0x307:
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Footstep(0x42, t, 0, speed);
            MotEvent_Footstep(0x60, t, 0, speed);
            break;
        case 0x308:
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Footstep(0x42, t, 0, speed);
            MotEvent_Footstep(0x60, t, 0, speed);
            break;
        case 0x309:
            MotEvent_Footstep(0x22, t, 0, speed);
            MotEvent_Footstep(0x42, t, 0, speed);
            MotEvent_Footstep(0x68, t, 0, speed);
            MotEvent_Footstep(0x8A, t, 0, speed);
            MotEvent_Footstep(0xAC, t, 0, speed);
            break;
        case 0x30A:
            MotEvent_Footstep(0x22, t, 0, speed);
            MotEvent_Footstep(0x42, t, 0, speed);
            MotEvent_Footstep(0x68, t, 0, speed);
            MotEvent_Footstep(0x88, t, 0, speed);
            MotEvent_Footstep(0xAC, t, 0, speed);
            break;
        case 0x30B:
            MotEvent_Footstep(0x24, t, 0, speed);
            break;
        case 0x30E:
            MotEvent_Footstep(0x14E, t, 0, speed);
            MotEvent_Footstep(0x178, t, 0, speed);
            MotEvent_Sound(0x3E, t, 0, 6, speed);
            break;
        case 0x364:
            MotEvent_Footstep(8, t, 0, speed);
            MotEvent_Footstep(0x16, t, 0, speed);
            MotEvent_Footstep(0x90, t, 0, speed);
            MotEvent_Footstep(0xA2, t, 0, speed);
            MotEvent_Footstep(0xD0, t, 0, speed);
            MotEvent_Footstep(0xE2, t, 0, speed);
            MotEvent_Footstep(0xF4, t, 0, speed);
            MotEvent_Footstep(0x19A, t, 0, speed);
            MotEvent_Footstep(0x1BC, t, 0, speed);
            break;
        case 0x379:
            MotEvent_Footstep(0x1E, t, 0, speed);
            MotEvent_Footstep(0x2E, t, 0, speed);
            MotEvent_Footstep(0x3C, t, 0, speed);
            MotEvent_Footstep(0x6C, t, 0, speed);
            MotEvent_Footstep(0x78, t, 0, speed);
            MotEvent_Footstep(0x9E, t, 0, speed);
            MotEvent_Footstep(0xB0, t, 0, speed);
            break;
        case 0x37A:
            MotEvent_Footstep(0x1C, t, 0, speed);
            MotEvent_Footstep(0x26, t, 0, speed);
            MotEvent_Sound(0, t, 2, 3, speed);
            MotEvent_Footstep(0x86, t, 0, speed);
            MotEvent_Footstep(0xBC, t, 0, speed);
            break;
        case 0x37B:
            MotEvent_Sound(0, t, 2, 3, speed);
            break;
        case 0x37F:
            MotEvent_Sound(0, t, 2, 1, speed);
            break;
        case 0x380:
            MotEvent_Footstep(0x154, t, 0, speed);
            MotEvent_Footstep(0x180, t, 0, speed);
            MotEvent_Sound(0x4A, t, 0, 6, speed);
            break;
        case 0x381:
            MotEvent_Footstep(0xD7, t, 0, speed);
            MotEvent_Footstep(0xEE, t, 0, speed);
            MotEvent_Footstep(0x129, t, 0, speed);
            MotEvent_Footstep(0x139, t, 0, speed);
            break;
        case 0x382:
            MotEvent_Footstep(0xD, t, 0, speed);
            MotEvent_Footstep(0x7F, t, 0, speed);
            MotEvent_Footstep(0x150, t, 0, speed);
            break;
        case 0x383:
            MotEvent_Sound(0, t, 0, 5, speed);
            break;
        case 0x386:
            MotEvent_Footstep(0xC, t, 0, speed);
            MotEvent_Footstep(0x16, t, 0, speed);
            MotEvent_Sound(0x24, t, 2, 3, speed);
            MotEvent_Footstep(0x4A, t, 0, speed);
            MotEvent_Footstep(0x4E, t, 0, speed);
            break;
        case 0x97:
            MotEvent_Footstep(0x4C, t, 0, speed);
            MotEvent_Footstep(0x80, t, 0, speed);
            MotEvent_Footstep(0x97, t, 0, speed);
            break;
        case 0xAA:
            MotEvent_Footstep(0x12, t, 0, speed);
            MotEvent_Footstep(0x30, t, 0, speed);
            MotEvent_Footstep(0x9C, t, 0, speed);
            MotEvent_Footstep(0xA8, t, 0, speed);
            break;
        case 0xB2:
            MotEvent_Footstep(0x14, t, 0, speed);
            MotEvent_Footstep(0x2E, t, 0, speed);
            MotEvent_Footstep(0x98, t, 0, speed);
            MotEvent_Footstep(0xAA, t, 0, speed);
            break;
        case 0xBA:
            MotEvent_Footstep(0xC8, t, 0, speed);
            MotEvent_Footstep(0xF8, t, 0, speed);
            break;
        case 0x399:
            MotEvent_Sound(0xE, t, 2, 8, speed);
            break;
        case 0x39A:
            MotEvent_Sound(0xA, t, 2, 8, speed);
            MotEvent_Sound(0x26, t, 2, 0xC, speed);
            break;
        case 0x39B:
            MotEvent_Sound(0xA, t, 2, 8, speed);
            MotEvent_Sound(0x26, t, 2, 0xC, speed);
            break;
        case 0x39E:
            MotEvent_Footstep(4, t, 0, speed);
            break;
        case 0x18D:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 4, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, t, 0, 4, speed);
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, speed);
            break;
        case 0x18E:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 2, speed);
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 3, speed);
            break;
        case 0x191:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 0x19, speed);
            break;
        case 0x192:
            create_actor_effect_callback_after_resource_frame_crossing_candidate(0, t, speed);
            if (D_006E5940[t->unkCA8].flags & 0x20) {
                emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 7, speed);
                emit_actor_1b8c70_event_on_frame_crossing_candidate(0x32, t, 0, 2, speed);
            }
            break;
        case 0x193:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 0x18, speed);
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0x22, t, 5, speed);
            break;
        case 0x9C:
        case 0x9F:
        case 0x190:
            dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(t, speed);
            break;
        }
        break;
    }
}
#endif

