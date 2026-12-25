/* FILE 2 ONLY | include > grid_room_triangles_f2.h */
#ifndef GRID_ROOM_TRIANGLES_F2_H
#define GRID_ROOM_TRIANGLES_F2_H

#include "common.h"
#include "vu0.h"

typedef struct {
    s32 kind;           /* 0x00 */
    Vec3 p[3];          /* 0x04 */
    Vec3 normal;        /* 0x28 */
    f32 d;              /* 0x34 */
} GridTri;

extern s32 gObjectTriCount;
extern GridTri gObjectTris[];
extern GridTri *gObjectTriList[];

void func_343630();

s32 Grid_AddRoomTriangle(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal, s32 kind);

#endif
