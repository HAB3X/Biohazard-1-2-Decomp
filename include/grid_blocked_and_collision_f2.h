/* FILE 2 ONLY | include > grid_blocked_and_collision_f2.h */
#ifndef GRID_BLOCKED_AND_COLLISION_F2_H
#define GRID_BLOCKED_AND_COLLISION_F2_H

#include "common.h"
#include "vu0.h"
#include "game_rooms_objects_types.h"
#include "enemy_f2_steps.h"
#include "room_objects.h"

/* Four directions, one for each side. */
typedef struct {
    f32 v[4][3];
} SideVectors;

/* A box's sides: eight triangles of three corners. */
typedef struct {
    s8 v[8][3];
} BoxTriangles;

/* Four bits, one for each side. */
typedef struct {
    u8 v[4];
} SideBits;


extern f32 D_397210[];
extern SideVectors D_00726F10;
extern BoxTriangles D_00726F40;
extern SideVectors D_00726F60;
extern SideBits D_00249E18;
extern s8 gRoomStandersDue;
extern s8 gRoomObjectsActive;
extern RoomExtra gRoomGrid;

void Vec3_Add();
s32 Grid_FindOccupantUnder();
s32 Coll_IsBlockedOnGrid0();
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
s32 Grid_AddRoomTriangle(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal, s32 kind);
void RoomObjects_UpdateStanders();
void RoomObjects_ResetUnwatched();

void Grid_BuildBlockedGrid(void);
void Grid_AddCollision(RoomExtraSlot *s);
void Grid_ClampToOccupant(Vec3 *from, Vec3 *to, Vec3 *out);

#endif
