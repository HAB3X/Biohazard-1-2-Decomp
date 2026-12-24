/* BOTH GAMES | game > items > item actions > item_actions_pre_use.c */
/* GAME.BIN: taking an item into the hand before using it. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "enemy_update.h"
#include "menus_inventory_map_and_files_decls.h"

#ifdef VERSION_F2
/* File 2's twin, unnamed there */
#define Char_DrawItemForUse func_005C7120
#endif


s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
s32 Char_CanLoadWeapon(DrawObjFull *o, s32 slot);
void Char_SendUpdate(DrawObjFull *o, u8 kind);

/* Starts action 1 sub-action `sub` for the player.
   Both games. */
static inline void StartAction(DrawObjFull *o, s8 sub) {
    o->act[0] = 1;
    o->act[1] = sub;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
}

/* Draws *item (or keeps it, if already in hand) and waits for that animation. Returns 1 when the sequence is over:
   there is no use for the item, or something stopped it.
   Both games. */
s32 Char_DrawItemForUse(DrawObjFull *o, u8 *item) {
    if (Char_ItemActionBlocked(o, 3)) {
        D_00389745[0] = 0xFF;
    }
    switch (D_00389745[0]) {
    case 0:
        if (!Char_CanLoadWeapon(o, *item)) {
            return 1;
        }
        if (o->handItem != *item) {
            o->useItem = *item;
            D_00389745[0]++;
            o->itemEvents |= 0x40;
#ifdef VERSION_F2
            /* File 2 names the animation that follows in the fourth state byte, after the save began */
            o->act[0] = 1;
            o->act[1] = 0x2F;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            o->act[3] = 0x3E;
            Char_SendUpdate(o, 1); /* (online) tell the other players' machines (update kind 1) */
#else
            StartAction(o, 0x2F);
#endif
            o->motionKind = 0x17; /* what others see it doing: number 0x17 (not named yet) */
        } else {
            D_00389745[0] = 2;
            o->motionKind = 0x1C; /* what others see it doing: number 0x1C (not named yet) */
            StartAction(o, 0x3E);
        }
        break;
    case 1:
        if (o->motionKind != 0x17) {
            D_00389745[0]++;
#ifndef VERSION_F2
            StartAction(o, 0x3E);
#endif
        }
        break;
    case 2:
        if (o->motionKind != 0x1C) {
            D_00389745[0] = 0xFF;
        }
        break;
    case 0xFF:
        return 1;
    }
    return 0;
}
