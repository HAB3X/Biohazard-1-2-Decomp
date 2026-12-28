/* FILE 1 ONLY | game > rooms > leechman_room_route_f1.c */
/* How File 1 moves a leechman to another room when its wait runs out. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "shot.h"
#include "talkcond.h"
#include "leechman_room_route_f1_decls.h"


/* When the record's wait runs out, moves its leechman to another room on its list: one that is open and holds
   fewer than two other leechmen; with no such room it waits again.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Leechman_MoveToNextRoom(void *arg0, RouteSubWork *w) {
    EnemySet *rec = arg0;
    s8 tri[3];
    f32 pos[3];
    s32 ret = 0;
    s8 *seq;
    s8 at;
    s8 *p1;
    u8 prog;

    if ((seq = EnemySet_FindRouteList(rec)) == NULL) {
        return 0;
    }
    at = Route_FindRoom((s8)rec->room, seq);
    if (at < 0) {
        return 0;
    }
    Route_RoomsEitherSide(rec, seq, at, tri);
    switch (w->unk18) {
    case 0:
        if (rec->released == 0) {
            w->unk18 = 8;
            break;
        }
        if (rec->dead & 1) {
            if (EnemySet_Respawns(rec)) {
                w->unk18 = 0x14;
            } else {
                w->unk18 = 0x15;
            }
            break;
        }
        if (rec->dead & 2) {
            w->unk18 = 0x16;
            break;
        }
        if (D_0048BF88[0] != 0) {
            w->unk18 = 0xA;
            break;
        }
        if (w->unk16 < 0) {
            return 0;
        }
        p1 = &tri[1];
        if (EnemySet_CanPassNode(*p1)) {
            if (--w->unk12 <= 0) {
                w->unk12 = *(s16 *)&rec->unk3Ba[1] * 30;
                if (w->unk16 == 0) {
                    w->unk10++;
                    w->unk16 = Route_PickPointNearby(
                        pos, *p1, tri[2], tri[0], (s8)w->unk10);
                    EnemySet_MoveAndTell(rec, pos);
                    prog = RouteNode_PointByte((DrawObjFull *)w, *p1);
                    if (rec->unk39 < prog) {
                        rec->unk39 = prog;
                        write_record39_and_optionally_send(rec, rec->unk39);
                    }
                } else {
                    w->unk18++;
                    w->unk12 = 0x96;
                }
            }
        }
        break;
    case 1:
        switch (EnemySet_WaitThenSendIntoRoom(rec, w, tri[2])) {
        case 1:
            ret = 1;
            if (tri[1] == 0xB) {
                if (!(gEventFlags[0] & 0x1000) && !(gEventFlags[0] & 0x2000)) {
                    EvFlag_PutAsOurs(0xC, 1);
                    EvFlag_PutAsOurs(0xD, 1);
                }
            }
            break;
        case -1:
            w->unk18++;
            break;
        }
        break;
    case 2:
        if (EnemySet_WaitAtDoor(rec, w, tri[2])) {
            ret = 1;
            if (tri[1] == 0xB) {
                if (!(gEventFlags[0] & 0x1000) && !(gEventFlags[0] & 0x2000)) {
                    EvFlag_PutAsOurs(0xC, 1);
                    EvFlag_PutAsOurs(0xD, 1);
                }
            }
        }
        break;
    case 8:
        if (rec->released != 0) {
            EnemySet_PlaceInRoom(rec, (u8 *)w, 1);
        }
        break;
    case 0xA:
        if (D_0048BF88[0] == 0) {
            w->unk18 = 0;
        }
        break;
    case 0x14:
        if (EnemySet_DeadRespawnsNoTimer(rec)) {
            w->unk18 = 0;
            start_enemy_set_route(rec, w);
        }
        break;
    case 0x15:
        if (gEnemySetTimer[rec->index] == 0xFF) {
            EnemySet_StartRouteWork(rec, w, rec->maxHp, 0, tri, at);
            w->unk18 = 0;
        }
        break;
    case 0x16:
        EnemySet_StartRouteWork(rec, w, rec->hp, rec->dead & ~2, tri, at);
        w->unk18 = 0;
        break;
    }
    return ret;
}
