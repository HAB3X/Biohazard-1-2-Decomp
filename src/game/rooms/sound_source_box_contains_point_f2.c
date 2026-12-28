// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > sound_source_box_contains_point_f2.c */
/* Where a sound of a room of File 2 is heard. */

#include "common.h"
#include "sound_source_box_contains_point_f2.h"

/* Takes three corners of the box as the points of one side. */
#define TAKE_CORNERS(a, b, c)   \
    t[0].x = z->corner[a][0];   \
    t[0].y = z->corner[a][1];   \
    t[0].z = z->corner[a][2];   \
    t[1].x = z->corner[b][0];   \
    t[1].y = z->corner[b][1];   \
    t[1].z = z->corner[b][2];   \
    t[2].x = z->corner[c][0];   \
    t[2].y = z->corner[c][1];   \
    t[2].z = z->corner[c][2]

/* Keeps side k's first corner, and takes the point 10 units higher. */
#define KEEP_SIDE(k)            \
    q[k] = t[0];                \
    pt = *p;                    \
    ((f32 *)&pt)[1] += 10.0f

/* Tells whether a point is inside a box: behind each of its six sides, 10 units above the point.
   File 2 only. */
s32 SoundSource_BoxContainsPoint(SoundBoxPoint *p, SoundBox *z) {
    SoundBoxPoint pt;
    SoundBoxPoint n[6];
    SoundBoxPoint q[6];
    SoundBoxPoint t[3];

    if (p == NULL || z == NULL) {
        return 0;
    }
    TAKE_CORNERS(0, 3, 1);
    if (func_343630(&t[0], &t[1], &t[2], &n[0]) == 0) {
        return 0;
    }
    KEEP_SIDE(0);
    if (Plane_IsPointInFront(&pt, &q[0], &n[0]) != 0) {
        return 0;
    }
    TAKE_CORNERS(0, 1, 4);
    if (func_343630(&t[0], &t[1], &t[2], &n[1]) == 0) {
        return 0;
    }
    KEEP_SIDE(1);
    if (Plane_IsPointInFront(&pt, &q[1], &n[1]) != 0) {
        return 0;
    }
    TAKE_CORNERS(0, 4, 3);
    if (func_343630(&t[0], &t[1], &t[2], &n[2]) == 0) {
        return 0;
    }
    KEEP_SIDE(2);
    if (Plane_IsPointInFront(&pt, &q[2], &n[2]) != 0) {
        return 0;
    }
    TAKE_CORNERS(6, 7, 5);
    if (func_343630(&t[0], &t[1], &t[2], &n[3]) == 0) {
        return 0;
    }
    KEEP_SIDE(3);
    if (Plane_IsPointInFront(&pt, &q[3], &n[3]) != 0) {
        return 0;
    }
    TAKE_CORNERS(6, 2, 7);
    if (func_343630(&t[0], &t[1], &t[2], &n[4]) == 0) {
        return 0;
    }
    KEEP_SIDE(4);
    if (Plane_IsPointInFront(&pt, &q[4], &n[4]) != 0) {
        return 0;
    }
    TAKE_CORNERS(6, 5, 2);
    if (func_343630(&t[0], &t[1], &t[2], &n[5]) == 0) {
        return 0;
    }
    KEEP_SIDE(5);
    return !Plane_IsPointInFront(&pt, &q[5], &n[5]);
}
