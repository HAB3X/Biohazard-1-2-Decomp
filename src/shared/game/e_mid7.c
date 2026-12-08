/* GAME.BIN: action-state routines shared by both games. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

void Char_SaveStart(DrawObjFull *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);

/* Starts the action-1 state that fits a requested state code (or the one for floor type 4 standing on a slope), and saves the new state. */
void start_action_one_for_request(DrawObjFull *o, s32 request) {
    u8 floorKind;
    u8 kind;

    kind = request;
    Coll_GetFloorHeight(o->unk38, &floorKind, 0xFF);
    switch (floorKind) {
    case 4:
        kind = 0x2D;
        break;
    }
    switch (kind) {
    case 0x2D:
    case 0x2E:
    case 0x2F:
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 0x1A:
        o->act[0] = 1;
        o->act[1] = 0x34;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 0x27:
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 0x31:
        o->act[0] = 1;
        o->act[1] = 0x81;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}
