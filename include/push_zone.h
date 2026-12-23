/* BOTH GAMES | include > push_zone.h */
#ifndef PUSH_ZONE_H
#define PUSH_ZONE_H

#include "character.h"
#include "item.h"
#include "enemy.h"
#include "zone.h"

void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
f32 Angle_Cos16(u16 a);
s32 Grid_IsAtPushSide(Character *o, u8 item);

#ifdef VERSION_F1
s32 Grid_HasCapacity(u8 id);
#else
s32 Grid_CanStartPush(s32 id, f32 *pos, s32 slot);
#endif

s32 Zone_FindFacedBoxSide(f32 *pos, s16 yaw, Zone *zone, f32 *out);
#ifdef VERSION_F1
s32 Grid_IsPushPathFree(s32 id, s32 dir);
#else
s32 Grid_CanPushFromCell(f32 *pos, s32 dir);
#endif

#endif
