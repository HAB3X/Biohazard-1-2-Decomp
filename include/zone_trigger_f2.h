/* FILE 2 ONLY | include > zone_trigger_f2.h */
#ifndef ZONE_TRIGGER_F2_H
#define ZONE_TRIGGER_F2_H

#include "actor_f2.h"
#include "door_damage_and_zone_test_f2.h"
#include "common.h"
#include "object.h"
#include "zone.h"

/* An item of the room, as far as its number. */
typedef struct {
    u8 unk0[6];
    u16 itemId;         /* 0x06 */
    u8 unk8[0x34];
} ZoneRoomItem;

extern ZoneRoomItem gRoomItems[];
extern Zone *gZoneList;

s32 Zone_ContainsCharacter(ActorF2 *, DoorZoneModels *, Vec3 *, f32);
void Zone_RunKindCallback();

void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 way);

#endif
