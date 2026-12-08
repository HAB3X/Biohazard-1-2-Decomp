/* GAME overlay (File 2): motion crossing dispatchers. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x4 - 0x0];
    u8 unk4;                    /* 0x4 */
    u8 pad5[0x8 - 0x5];
    u8 unk8;                    /* 0x8 */
    u8 unk9;                    /* 0x9 */
    u8 unkA;                    /* 0xA */
    u8 unkB;                    /* 0xB */
    u8 padC[0x92 - 0xC];
    s16 unk92;                  /* 0x92 */
    u8 pad94[0x148 - 0x94];
    u8 unk148;                  /* 0x148 */
    u8 pad149[0x1E4 - 0x149];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0x520 - 0x264];
    s16 unk520;                 /* 0x520 */
    u8 pad522[0x540 - 0x522];
    s16 unk540;                 /* 0x540 */
    u8 pad542[0xBD2 - 0x542];
    u16 unkBD2;                 /* 0xBD2 */
    u8 padBD4[0xBE5 - 0xBD4];
    u8 unkBE5;                  /* 0xBE5 */
    u8 padBE6[0xC42 - 0xBE6];
    u8 unkC42;                  /* 0xC42 */
    u8 padC43[0xCEA - 0xC43];
    u8 unkCEA;                  /* 0xCEA */
    u8 padCEB[0xF88 - 0xCEB];
    s32 unkF88;                 /* 0xF88 */
    u8 padF8C[0xF90 - 0xF8C];
    s32 unkF90;                 /* 0xF90 */
} MotionActor;

void MotEvent_Attack(s32 frame, MotionActor *t, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, MotionActor *t, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, MotionActor *t, s32 n, s32 base, f32 speed);
s32 crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(s32 frame, MotionActor *t, s32 sound, s32 vary, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, MotionActor *t, s8 mode, s32 sound, f32 speed);
void func_0056AB70(s32 frame, MotionActor *t, s32 id, s32 arg, f32 speed);
void func_0056AC10(s32 frame, MotionActor *t, s32 a, s32 b, f32 speed);
void func_00578FA0(s32 frame, MotionActor *t, s32 kind, s32 unused, s32 part, f32 speed);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);

