/* GAME overlay (File 2): motion crossing dispatchers. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 unk0;                    /* 0x0 */
    u8 pad1[0x2 - 0x1];
    u8 unk2;                    /* 0x2 */
    u8 pad3[0x4 - 0x3];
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
    u8 pad522[0xBB8 - 0x522];
    s32 unkBB8;                 /* 0xBB8 */
    u8 padBBC[0xBD2 - 0xBBC];
    u16 unkBD2;                 /* 0xBD2 */
    u8 padBD4[0xC42 - 0xBD4];
    u8 unkC42;                  /* 0xC42 */
    u8 padC43[0xCB8 - 0xC43];
    u16 unkCB8;                 /* 0xCB8 */
    u8 padCBA[0xCE4 - 0xCBA];
    u8 unkCE4;                  /* 0xCE4 */
    u8 padCE5[0xCEA - 0xCE5];
    u8 unkCEA;                  /* 0xCEA */
    u8 padCEB[0xF88 - 0xCEB];
    s32 unkF88;                 /* 0xF88 */
    u8 padF8C[0xF90 - 0xF8C];
    s32 unkF90;                 /* 0xF90 */
    u8 padF94[0x3076 - 0xF94];
    u8 unk3076;                 /* 0x3076 */
    u8 pad3077[0x307C - 0x3077];
    s16 unk307C;                /* 0x307C */
    u8 pad307E[0x32C0 - 0x307E];
    u16 unk32C0;                /* 0x32C0 */
    u8 pad32C2[0x32C4 - 0x32C2];
    u16 unk32C4;                /* 0x32C4 */
    u8 pad32C6[0x33C0 - 0x32C6];
    u8 unk33C0;                 /* 0x33C0 */
} MotionActor;

/* One row of the table at D_00726F95 (0x44 bytes). */
typedef struct {
    u8 unk0;            /* 0x0 */
    u8 pad1[0x44 - 0x1];
} Row_00726F95;

extern Row_00726F95 D_00726F95[];

void crossing_gated_actor_action_from_saved_abb_byte_candidate(s32 frame, MotionActor *t, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, MotionActor *t, s8 mode, s32 sound, f32 speed);
void *func_0063E0D0(s32 arg0, s32 unused1);
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);

