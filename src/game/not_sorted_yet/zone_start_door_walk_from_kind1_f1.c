/* FILE 1 ONLY | game > not sorted yet > zone_start_door_walk_from_kind1_f1.c */
/* One function of File 1: Zone_StartDoorWalkFromKind1. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
#include "vu0.h"
#include "zone_start_door_walk_from_kind1_f1_decls.h"


/* Zone kind 1, run when a character stands in a door's zone (trigger_zones.c): hands it its door: the door's id, the
   move for the zone's kind (D_006D6D70), its facing and where to start. Our own character also notes the room it goes
   to (and the door it arrives at there), and raises the zone's flag once; a non-player character also gets the door
   and room on the other side. The zone's kind (0 to 8) picks the start spot: 0, 7 and 8 the zone's own place (8 with
   no reach), 1 an offset by the character's size class (D_006D7740), 2 to 5 another offset (D_006D7760).
   A draft: it does not rebuild the original yet (42 machine words differ: the original writes the repeated stores of
   each case in another order), so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zone_StartDoorWalkFromKind1(ProxyZone *z) {
    ZoneActor *a = z->who;
    f32 mat[16];
    f32 offset[3];

    switch (a->type) {
    case 0:
        a->doorId = z->id + 0x10;
        a->unkAD1 = 0xFF;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        if (is_locally_controlled_actor(a) != 0) {
            gGame.unk35 = z->id2;
            gGame.unk37 = 2;
            gOptionsScenario[3] = gOptionsScenario[0];
            gOptionsScenario[4] = z->room2;
        }
        break;
    case 1:
        a->doorId = z->id;
        a->unkAD1 = 0xFF;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        a->unk102D = z->id2;
        a->unk115C = z->room2;
        break;
    case 2:
        a->doorId = z->id;
        a->unkAD1 = 0xFF;
        a->atDoor = 1;
        a->motion = D_006D6D70[z->kind];
        a->unkABA = 1;
        break;
    }

    switch (z->kind) {
    case 0:
        a->unkAEA = 0;
        /* fall through */
    case 7:
        a->doorYaw = z->yaw;
        *(Vec3 *)a->startPos = *(Vec3 *)z->pos;
        a->reach = 168.0f;
        break;
    case 8:
        a->unkAEA = 0;
        a->doorYaw = z->yaw;
        *(Vec3 *)a->startPos = *(Vec3 *)z->pos;
        a->reach = 0.0f;
        break;
    case 1:
        a->doorYaw = z->yaw;
        Mtx_SetAngles(0, z->yaw, 0, mat);
        flvecApplyMat33(offset, D_006D7740[a->unkB99], mat);
        Vec3_Add(a->startPos, z->pos, offset);
        break;
    case 2:
    case 4:
        a->doorYaw = z->yaw;
        Mtx_SetAngles(0, z->yaw, 0, mat);
        flvecApplyMat33(offset, D_006D7760[a->unkB99], mat);
        Vec3_Add(a->startPos, z->pos, offset);
        a->reach = 168.0f;
        break;
    case 3:
    case 5:
        a->doorYaw = z->yaw;
        Mtx_SetAngles(0, z->yaw, 0, mat);
        flvecApplyMat33(offset, D_006D7760[a->unkB99], mat);
        Vec3_Add(a->startPos, z->pos, offset);
        a->reach = 168.0f;
        break;
    }

    if (a->type == 0 && a->kind == gGame.playerNo && z->unk88 == 1) {
        z->unk88 = -1;
        set_missing_session_flag((s32)(z->flagRef & 0xF000) >> 12, z->flagRef & 0x1FF);
    }
}
