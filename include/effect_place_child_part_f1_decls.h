/* FILE 1 ONLY | include > effect_place_child_part_f1_decls.h */
#ifndef EFFECT_PLACE_CHILD_PART_F1_DECLS_H
#define EFFECT_PLACE_CHILD_PART_F1_DECLS_H

#include "common.h"
#include "effect.h"
#include "effect_child_pose.h"
#include "vu0.h"

/* A part of an effect, as far as what the track sets. */
typedef struct {
    u8 pad0[1];
    u8 row;                 /* 0x01 */
    u16 block;              /* 0x02 */
    u8 pad4[0xC - 4];
    f32 color[3];           /* 0x0C */
    u8 pad18[0x1C - 0x18];
    s32 unk1C;              /* 0x1C */
    s32 unk20;              /* 0x20 */
    f32 pos[3];             /* 0x24 */
    PieceAngles rot;        /* 0x30 */
    Vec3 scale;             /* 0x38 */
    u8 pad44[0x50 - 0x44];
    f32 fade[1];            /* 0x50: one for each channel */
} PlacedPart;

s8 Effect_PlaceChildPartFromTrack(Obj250L *e, PlacedPart *p, s32 id, s32 arg);

#endif
