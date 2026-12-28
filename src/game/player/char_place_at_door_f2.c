// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_place_at_door_f2.c */
/* Where a character stands as it comes into a room through a door, in File 2. File 1's copy is in
   not_sorted_yet/place_actor_from_scene_record.c. */

#include "common.h"
#include "options.h"
#include "zone.h"
#include "door_zones.h"
#include "char_place_at_door_f2.h"

/* How far a character walks on from the door as it comes in. */
#define DOOR_WALK_ON 140.0f

/* Places a character at a door of the room as it comes in: at the door's room model, moved to where one stands for that
   shape of door, and facing the way the door's zone says. Then the door gets the character moving with an action that
   fits how it opens (the zone's state, 0 to 3; for 2 nothing changes): how 5 walks on through it (0x1F and up, 0x2F or
   0x30), any other how comes in the ordinary way. A door of state 0 that is broken down is always walked through.
   In: o, the character; door, the door's number; how, the way it comes in.
   Runs when Actor_PlaceFromRoomData calls it.
   How the games differ: File 1 walks on 168 instead of 140.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_PlaceAtDoor(DrawObjFull *o, u8 door, u8 how) {
    f32 offset[4];
    s32 broken;
    DoorZone *z;
    DoorZone *found;

    if (gFreeZoneCount != 128) {
        found = NULL;
        z = (DoorZone *)gZoneList;
        while (z != NULL) {
            if (z->zoneKind != 0) {
                z = z->next;
                continue;
            }
            if (z->id != door) {
                z = z->next;
                continue;
            }
            found = z;
            z = z->next;
        }
        if (found != NULL) {
            flmatGetTrans(o->pos, &D_00470090.at[found->model]);
            o->doorModel = found->model;
            switch (found->state) {
            case 0:
                broken = D_0048AFB4[gOptions.room].broken;
                if (broken & (1 << found->id)) {
                    o->walkOn = DOOR_WALK_ON;
                    o->doorAction = D_0023A8F0[found->shape] + 0x1F;
                } else if (how == 5) {
                    o->walkOn = DOOR_WALK_ON;
                    o->doorAction = D_0023A8F0[found->shape] + 0x1F;
                } else {
                    o->doorAction = D_0023A8F0[found->shape] + 1;
                }
                break;
            case 1:
                if (how == 5) {
                    o->walkOn = DOOR_WALK_ON;
                    o->doorAction = 0x2F;
                } else {
                    o->walkOn = DOOR_WALK_ON;
                    o->doorAction = 0x1A;
                }
                break;
            case 2:
                break;
            case 3:
                if (how == 5) {
                    o->walkOn = DOOR_WALK_ON;
                    o->doorAction = 0x30;
                } else {
                    o->walkOn = DOOR_WALK_ON;
                    o->doorAction = 0x29;
                }
                break;
            }
            if (o->doorAction == 0x1A || o->doorAction == 0x29) {
                flvecApplyMat33(offset, &gDoorWalkOffsets[found->shape], &D_00470090.at[found->model]);
            } else {
                flvecApplyMat33(offset, &gDoorStandOffsets[found->shape], &D_00470090.at[found->model]);
            }
            Vec3_Add(o->pos, o->pos, offset);
            o->rot[1] = o->standHeading = found->dir;
            *(Vec3 *)o->standPos = *(Vec3 *)o->pos;
            o->doorPending = 1;
        }
    }
}
