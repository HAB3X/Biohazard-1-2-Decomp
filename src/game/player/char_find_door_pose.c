// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > char_find_door_pose.c */
/* Where someone has to stand to use a door. */

#include "common.h"
#include "char_find_door_pose.h"
#include "enums/actor_type.h"

/* The zone of a door by its number, and by the side for one with two.
   Both games. */
static inline PoseDoor *FindDoor(u8 id, u8 sub) {
    PoseDoor *found;
    PoseDoor *z;

    z = (PoseDoor *)gZoneList;
    found = NULL;
    while (z != NULL) {
        if (z->kind == 0) {
            if (z->id == id) {
                found = z;
            } else {
                z = z->next;
                continue;
            }
        }
        if (z->kind == 2) {
            if (z->id == id && z->sub == sub) {
                found = z;
            } else {
                z = z->next;
                continue;
            }
        }
        z = z->next;
    }
    return found;
}

/* Where someone has to stand to use a door, and which way to look. Returns 0 when there is no such door.
   Both games. */
s32 Char_FindDoorPose(u8 id, DrawObjFull *o, f32 *pos, s32 *angle, u8 sub) {
    PoseDoor *z;
    f32 d[3];

    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = FindDoor(id, sub);
    if (z == NULL) {
        return 0;
    }
    if (z->kind == 0) {
        flmatGetTrans(pos, &D_00470090.partMtx[z->u.part]);
    } else {
        flmatGetTrans(pos, &D_00470090.partMtx[z->part2]);
    }
    switch (o->type) {
    case ACTOR_TYPE_NPC:
        if (z->kind == 0) {
            flvecApplyMat33(&d, &gDoorStandOffsets[z->type].x, &D_00470090.partMtx[z->u.part].m[0][0]);
            *angle = (z->turn - 0x8000) & 0xFFFF;
        } else {
            flvecApplyMat33(&d, &gDoorStandOffsets[z->type2].x, &D_00470090.partMtx[z->part2].m[0][0]);
            *angle = z->u.turn;
        }
        break;
    case ACTOR_TYPE_ENEMY:
        switch (o->kind) {
        case 1:
        case 0x16:
#ifdef VERSION_F2
        case 0x2D:
#else
        case 0x29:
#endif
            if (z->kind == 0) {
                flvecApplyMat33(&d, &gDoorEnemyOffsets[z->type].x, &D_00470090.partMtx[z->u.part].m[0][0]);
                *angle = (z->turn - 0x8000) & 0xFFFF;
            } else {
                flvecApplyMat33(&d, &gDoorEnemyOffsets[z->type2].x, &D_00470090.partMtx[z->part2].m[0][0]);
                *angle = z->u.turn;
            }
            break;
#ifdef VERSION_F2
        case 0x29:
            if (z->kind == 0) {
                flvecApplyMat33(&d, &D_007195B0[z->type].x, &D_00470090.partMtx[z->u.part].m[0][0]);
                *angle = (z->turn - 0x8000) & 0xFFFF;
            } else {
                flvecApplyMat33(&d, &D_007195B0[z->type2].x, &D_00470090.partMtx[z->part2].m[0][0]);
                *angle = z->u.turn;
            }
            break;
#endif
        case 0x2B:
            if (z->kind == 0) {
                flvecApplyMat33(&d, &VER(D_006D76F0, D_00719610)[z->type].x, &D_00470090.partMtx[z->u.part].m[0][0]);
                *angle = (z->turn - 0x8000) & 0xFFFF;
            } else {
                flvecApplyMat33(&d, &VER(D_006D76F0, D_00719610)[z->type2].x, &D_00470090.partMtx[z->part2].m[0][0]);
                *angle = z->u.turn;
            }
            break;
        }
        break;
    default:
        return 0;
    }
    Vec3_Add(pos, pos, d);
    return 1;
}
