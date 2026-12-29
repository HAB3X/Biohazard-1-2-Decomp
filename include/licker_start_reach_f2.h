/* FILE 2 ONLY | include > licker_start_reach_f2.h */
#ifndef LICKER_START_REACH_F2_H
#define LICKER_START_REACH_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
#include "actor_f2.h"
#include "clearbytes.h"
#include "object.h"
#include "thing.h"

typedef struct {
    f32 start;          /* 0x00 */
    f32 unk4;
    f32 unk8;
    s8 unkC;
    s8 flags;           /* 0x0D */
    s16 motion;         /* 0x0E */
    f32 step;           /* 0x10 */
    f32 at;             /* 0x14 */
    s16 frames;         /* 0x18 */
    u8 unk1A[6];
} Track;

typedef struct {
    u8 unk0[0x1E4];
    Track tracks[10];   /* 0x1E4 */
    u8 unk324[0x4E4 - 0x324];
    Vec3 v[4];          /* 0x4E4 */
    u8 unk514[0x522 - 0x514];
    u8 layers;          /* 0x522 */
    u8 unk523[0xC5C - 0x523];
    f32 leapScale;      /* 0xC5C: how much the reach is stretched (1: not at all) */
    u8 unkC60[0xD18 - 0xC60];
    Vec3 normal;        /* 0xD18 */
} ReachingLicker;

extern Vec3 D_006DBD60;
extern Vec3 D_006DBD70;

void Geom_PitchAndHeadingTo();
void Licker_SetMotionF2(Thing *t, s32 motion, f32 start);
void Char_StartMotionOnTrack(DrawObjFull *, s32, s32, s32, f32);
void PointToPoint();
void Actor_BlendTracks(DrawObjFull *, u16, f32, f32);
void Quat_FromDirections();
void flQuatCnv();

void Licker_StartReach(ActorF2 *o, Vec3 *at);

#endif
