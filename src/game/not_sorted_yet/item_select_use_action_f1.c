/* FILE 1 ONLY | game > not sorted yet > item_select_use_action_f1.c */
/* How File 1 picks what using an item does. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "vu0.h"
#include "game.h"
#include "zonerec.h"
#include "job.h"
#include "relation.h"
#include "talkcond.h"
#include "savedtarget.h"
#include "options.h"
#include "enemy.h"
#include "map_state.h"
#include "scene.h"
#include "item_select_use_action_f1_decls.h"
#include "enums/actor_type.h"
#include "enums/character.h"


/* Chooses the character action (reload, melee, throw, heal or weapon use) for the held item and weapon flags, starts
   it and saves the action start.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Item_SelectUseAction(DrawObjFull *o) {
    u16 wid = o->weaponKind;
    u8 slot = o->handItem;

    if (wid == 0) {
        o->act[0] = 2;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (gRoomItems[slot].count == 0) {
        switch (o->type) {
        case ACTOR_TYPE_NPC:
            if (Char_CanLoadWeapon(o, slot)) {
                o->act[0] = 1;
                o->act[1] = 0x3F;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            break;
        }
        if (gWeapons[(u16)o->weaponKind].flags & 0x10) {
            o->act[0] = 2;
            o->act[1] = 2;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        return 1;
    }
    if (o->character == CHARACTER_DAVID) {
        if (gWeapons[wid & 0xFFFF].flags & 0x400) {
            o->act[0] = 2;
            o->act[1] = 0xD;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if (gWeapons[wid].cls == 6) {
        o->act[0] = 2;
        o->act[1] = 0xB;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (gWeapons[wid].flags & 0x40000) {
        o->act[0] = 2;
        o->act[1] = 0xC;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (gWeapons[wid].flags & 0x10) {
        o->act[0] = 2;
        o->act[1] = 2;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (ItemSlot_GetInfo(slot)->flags & 0x1000000) {
        o->act[0] = 2;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->character == CHARACTER_MARK && (gWeapons[(u16)o->weaponKind].flags & 0x10000) && (o->flags & 0x800)) {
        o->act[0] = 2;
        o->act[1] = 0xE;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    o->act[0] = 2;
    o->act[1] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    return 1;
}
