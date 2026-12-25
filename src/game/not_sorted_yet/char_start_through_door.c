/* BOTH GAMES | game > not sorted yet > char_start_through_door.c */
/* Starts character `a` walking through the door whose switch is `doorId`: picks its motion and the offset it
   starts from by the door's state and shape, and remembers where it began. */

#include "char_start_through_door_decls.h"

/* Starts character `a` walking through the door whose switch is `doorId`: picks its motion and the offset it starts
   from by the door's state and shape, and remembers where it began. `opener` 5 is a player opening the door.
   Runs when Char_StartDoorOrPose and Switch_PlaceById call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_StartThroughDoor(u8 opener, s32 doorId, DoorActor *a) {
    DoorTrigger *z;
    DoorTrigger *door;
    f32 offset[3]; /* left unset for an actor type above 2, as in the original */

    if (gFreeZoneCount == 0x80) {
        return;
    }
    door = NULL;
    /* match: the loop advances in each branch, as the original does */
    z = gZoneList;
    while (z != NULL) {
        if (z->kind != 0) {
            z = z->next;
            continue;
        }
        if (z->id != (doorId & 0xFF)) {
            z = z->next;
            continue;
        }
        door = z;
        z = z->next;
    }
    if (door == NULL) {
        return;
    }
    flmatGetTrans(a->pos, DOOR_MATRIX(door));

    switch (a->type) {
    case 0:
        if (D_0048BFC4[0] != 0) {
            flvecApplyMat33(offset, gDoorStandOffsets[door->type], DOOR_MATRIX(door));
            break;
        }
        a->doorModel = door->model;
        if (a->character == gGame.playerNo) {
            gWorldState.rooms[gOptionsScenario[1]][1] |= (u16)(1 << door->id);
        }
        switch (door->state) {
        case 0:
            FlagWord_ClearTold(gOptionsScenario[1], door->id, 3);
            FlagWord_ClearTold(door->room2, door->id2, 3);
            if (IsFlagged(gWorldState.rooms[gOptionsScenario[1]][2], 1 << door->id)) {
                a->reach = VER(DOOR_REACH, 140.0f);
                a->motion = D_0023A8F0[door->shape] + 0x1F;
            } else if (opener == 5 && a->character == gGame.playerNo) {
                a->reach = VER(DOOR_REACH, 140.0f);
                a->motion = D_0023A8F0[door->shape] + 0x1F;
            } else {
                a->motion = D_0023A8F0[door->shape] + 1;
                RoomCamera_SetOverride(2);
            }
            break;
        case 1:
            if (opener == 5 && a->character == gGame.playerNo) {
                a->reach = VER(DOOR_REACH, 140.0f);
                a->motion = 0x2F;
            } else {
                a->reach = VER(DOOR_REACH, 140.0f);
                a->motion = 0x1A;
                RoomCamera_SetOverride(2);
            }
            break;
        case 2:
            break;
        case 3:
            if (opener == 5 && a->character == gGame.playerNo) {
                a->reach = VER(DOOR_REACH, 140.0f);
                a->motion = 0x30;
            } else {
                a->reach = VER(DOOR_REACH, 140.0f);
                a->motion = 0x29;
                RoomCamera_SetOverride(2);
            }
            break;
        }
        if (a->motion == 0x1A || a->motion == 0x29) {
            flvecApplyMat33(offset, gDoorWalkOffsets[door->shape], DOOR_MATRIX(door));
        } else {
            flvecApplyMat33(offset, gDoorStandOffsets[door->shape], DOOR_MATRIX(door));
        }
        break;
    case 1:
        a->doorModel = door->model;
        a->motion = D_0023A8F0[door->shape] + 1;
        flvecApplyMat33(offset, gDoorStandOffsets[door->shape], DOOR_MATRIX(door));
        break;
    case 2:
        if (VER(a->character != 1 && a->character != 0x29 && a->character != 0x16 && a->character != 0x2B,
                a->character != 1 && a->character != 0x29 && a->character != 0x16 && a->character != 0x2B &&
                a->character != 0x2D)) {
            return;
        }
        a->doorModel = door->model;
        switch (door->state) {
        case 0:
            if (gDoorOpen[door->id * 0x60] != 0 || opener == 5
                || IsFlagged(gWorldState.rooms[gOptionsScenario[1]][2], 1 << door->id)) {
                a->motion = 7;
                a->reach = DOOR_REACH;
            } else {
                a->motion = D_0023A8F0[door->shape] + 1;
            }
            break;
        case 1:
            a->reach = DOOR_REACH;
            a->motion = 0x1A;
            break;
        case 2:
            break;
        case 3:
            a->reach = DOOR_REACH;
            a->motion = 0x29;
            break;
        }
        /* match: the offset call for D_006D76C0 is written in both branches, as the original has it twice */
#ifdef VERSION_F2
        switch (a->character) {
        case 0x2B:
            if (a->motion == 0x1A || a->motion == 0x29) {
                flvecApplyMat33(offset, gDoorWalkOffsets[door->shape], DOOR_MATRIX(door));
            } else {
                flvecApplyMat33(offset, D_006D76C0[door->shape], DOOR_MATRIX(door));
            }
            break;
        case 0x29:
            flvecApplyMat33(offset, D_00719580[door->shape], DOOR_MATRIX(door));
            break;
        default:
            flvecApplyMat33(offset, gDoorEnemyOffsets[door->shape], DOOR_MATRIX(door));
            break;
        }
#else
        if (a->character == 0x2B) {
            if (a->motion == 0x1A || a->motion == 0x29) {
                flvecApplyMat33(offset, gDoorWalkOffsets[door->shape], DOOR_MATRIX(door));
            } else {
                flvecApplyMat33(offset, D_006D76C0[door->shape], DOOR_MATRIX(door));
            }
        } else {
            flvecApplyMat33(offset, D_006D76C0[door->shape], DOOR_MATRIX(door));
        }
#endif
        break;
    }
    Vec3_Add(a->pos, a->pos, offset);
    a->yaw = a->doorYaw = door->yaw;
    *(Vec3 *)a->startPos = *(Vec3 *)a->pos;
    a->atDoor = 1;
}
