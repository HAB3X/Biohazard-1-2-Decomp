/* GAME overlay (File 2): motion crossing dispatchers. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

/* An actor as the motion dispatchers read it: its motion layers and the few members their conditions test. */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                    /* 0x2 */
    u8 pad3[0x8 - 0x3];
    u8 unk8;                    /* 0x8 */
    u8 unk9;                    /* 0x9 */
    u8 unkA;                    /* 0xA */
    u8 unkB;                    /* 0xB */
    u8 padC[0x24 - 0xC];
    s32 unk24;                  /* 0x24 */
    u8 pad28[0x1E4 - 0x28];
    ThingLayer layers[4];       /* 0x1E4 */
    u8 pad264[0xBB9 - 0x264];
    u8 unkBB9;                  /* 0xBB9 */
    u8 padBBA[0xBBB - 0xBBA];
    u8 unkBBB;                  /* 0xBBB */
    u8 padBBC[0xCB8 - 0xBBC];
    u16 unkCB8;                 /* 0xCB8 */
    u8 padCBA[0xCE4 - 0xCBA];
    u8 unkCE4;                  /* 0xCE4 */
    u8 padCE5[0xCEA - 0xCE5];
    u8 unkCEA;                  /* 0xCEA */
    u8 padCEB[0xF88 - 0xCEB];
    s32 unkF88;                 /* 0xF88 */
    u8 padF8C[0xF90 - 0xF8C];
    s32 unkF90;                 /* 0xF90 */
} MotionActor;

/* One row of the table at D_00726F95 (0x44 bytes). */
typedef struct {
    u8 unk0;            /* 0x0 */
    u8 pad1[0x44 - 0x1];
} Row_00726F95;

extern Row_00726F95 D_00726F95[];

/* One row of the table at D_006F4DC0 (0xC bytes). */
typedef struct {
    f32 unk0;           /* 0x0 */
    u8 pad4[0xC - 0x4];
} Row_006F4DC0;

extern Row_006F4DC0 D_006F4DC0[];

extern s32 D_0024B0B4;

void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, MotionActor *t, s32 sound, s32 range, f32 speed);
s8 tick_actor_animation_tracks_candidate(MotionActor *t, s32 unused2, f32 speed);

