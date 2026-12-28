/* FILE 2 ONLY | include > effect_room_motion_track_f2.h */
#ifndef EFFECT_ROOM_MOTION_TRACK_F2_H
#define EFFECT_ROOM_MOTION_TRACK_F2_H

#include "common.h"
#include "vu0.h"
#include "effect_parts.h"
#include "effect_parts_and_fragments_f2.h"

typedef struct {
    u8 unk0[4];
    u8 type;            /* 0x04 */
    u8 unk5[3];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x38 - 0xC];
    Vec3 pos;           /* 0x38 */
} TrackOwner;

typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    u8 unkC[0x32 - 0xC];
    u8 what;            /* 0x32 */
    u8 unk33[0x38 - 0x33];
    Vec3 pos;           /* 0x38 */
    Vec3 before;        /* 0x44 */
    u8 unk50[0x90 - 0x50];
    s16 rot[4];         /* 0x90 */
    u8 unk98[0xB4 - 0x98];
    Vec3 size;          /* 0xB4 */
    Vec3 speed;         /* 0xC0 */
    Vec3 gain;          /* 0xCC */
    u8 unkD8[0xE4 - 0xD8];
    Vec3 kept;          /* 0xE4 */
    u8 unkF0[0x234 - 0xF0];
    s16 turnEach;       /* 0x234 */
} FallingTrack;

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
f32 Coll_GetFloorHeight();
void play_bank_12_sound_when_tagged();
Obj250L *Effect_Spawn();
void Effect_UpdateSimple();
void Effect_SetTint(Obj250L *, f32, f32, f32);
Obj250L *Effect_SpawnStandard();
void Eff_SpawnJitterBurst7B();

void Effect_UpdateRoomMotionTrack(Obj250L *e);

#endif
