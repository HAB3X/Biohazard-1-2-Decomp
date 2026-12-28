/* FILE 2 ONLY | include > timeline_pose_part_f2.h */
#ifndef TIMELINE_POSE_PART_F2_H
#define TIMELINE_POSE_PART_F2_H

#include "common.h"

/* A point of a part's way. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} KeyPoint;

/* Where a part is at a time, and how it is turned. */
typedef struct {
    u8 unk0[2];
    u16 time;           /* 0x02 */
    KeyPoint pos;             /* 0x0C */
    s16 rot[3];         /* 0x18 */
    u8 unk16[2];
    KeyPoint bend;            /* 0x24 */
} PoseKey;

/* A part that keys move. */
typedef struct {
    u8 unk0[0x18];
    u16 rot[3];         /* 0x18 */
    u8 unk1E[2];
    KeyPoint pos;             /* 0x24 */
    u8 unk2C[0x1178 - 0x2C];
    PoseKey *key;            /* 0x117C */
} PosedPart;

extern s32 D_3617E8[];

/* match: the time last here: the order the numbers are handed over in is the original's. */
void bezier_point_xyz(f32 *, f32 *, f32 *, f32 *, f32);

void Timeline_PosePart(PosedPart *o);

#endif
