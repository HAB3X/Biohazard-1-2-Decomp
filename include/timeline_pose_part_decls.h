/* BOTH GAMES | include > timeline_pose_part_decls.h */
#ifndef TIMELINE_POSE_PART_DECLS_H
#define TIMELINE_POSE_PART_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u16 unk0;
    u16 startFrame;     /* 0x02 */
    Vec3 p0;            /* 0x04 */
    s16 deg0[3];        /* 0x10 */
    s16 pad16;
    Vec3 p1;            /* 0x18 */
    u16 pad24;
    u16 endFrame;       /* 0x26 */
    Vec3 p2;            /* 0x28 */
    s16 deg1[3];        /* 0x34 */
} TimelinePoseKey;

typedef struct {
    u8 pad0[0x18];
    u16 rot[3];             /* 0x18 */
    u16 pad1E;
    Vec3 pos;               /* 0x20 */
    u8 pad2C[0x1178 - 0x2C];
    TimelinePoseKey *key;   /* 0x1178 */
} TimelineActor;

typedef struct {
    u8 pad0[5];
    u8 phase;           /* 0x005 */
    u8 pad6[0x18 - 6];
    s16 rot[3];         /* 0x018 */
    u8 pad1E[2];
    f32 pos[3];         /* 0x020 */
    u8 pad2C[4];
    f32 mtx[16];        /* 0x030 */
    s32 **model[1];     /* 0x070 */
    u8 pad74[CHR(0x1150) - CHR(0x74)];
    u8 track[0x2C];     /* 0x1150 */
    u32 motion;         /* 0x117C */
    u8 pad1180[0x118C - 0x1180];
    u32 flags;          /* 0x118C */
} TimelineObj;

void bezier_point_xyz(f32 *p0, f32 *p1, f32 *p2, f32 *out, f32 t);
#endif
