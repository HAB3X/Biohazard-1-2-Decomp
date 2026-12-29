/* FILE 1 ONLY | include > zombie_walk_route_to_next_door_f1_decls.h */
#ifndef ZOMBIE_WALK_ROUTE_TO_NEXT_DOOR_F1_DECLS_H
#define ZOMBIE_WALK_ROUTE_TO_NEXT_DOOR_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[ENM(0xD48)];
    Vec3 door;
    u8 padD54[0xD6C - 0xD54];
    Vec3 dest;
} RouteWalkView;

s32 Enemy_FindNextRouteDoorPose(DrawObjFull *o, s8 *edge, s16 *frame, Vec3 *pos);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Zombie_StartWander(Thing *t);
s32 Coll_DoorLockAhead(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
#endif
