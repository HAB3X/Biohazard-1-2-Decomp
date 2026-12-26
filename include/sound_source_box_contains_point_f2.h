/* FILE 2 ONLY | include > sound_source_box_contains_point_f2.h */
#ifndef SOUND_SOURCE_BOX_CONTAINS_POINT_F2_H
#define SOUND_SOURCE_BOX_CONTAINS_POINT_F2_H

#include "common.h"

/* A point. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SoundBoxPoint;

/* A box by its eight corners. */
typedef struct {
    s32 used;
    s32 corner[8][3];
} SoundBox;



s32 func_343630(SoundBoxPoint *, SoundBoxPoint *, SoundBoxPoint *, SoundBoxPoint *);
s32 Plane_IsPointInFront();

s32 SoundSource_BoxContainsPoint(SoundBoxPoint *p, SoundBox *z);

#endif
