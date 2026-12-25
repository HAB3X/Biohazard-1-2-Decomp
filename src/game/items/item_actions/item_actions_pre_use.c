/* BOTH GAMES | game > items > item actions > item_actions_pre_use.c */
/* Loading a weapon from the item screen: the character takes the weapon into its hand first, then loads it.

   Games: Both games.
   Versions: Japanese. */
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

/* Starts step sub of action 1 for character o and tells the other players' machines.
   Used by Char_DrawItemForUse.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void StartAction(DrawObjFull *o, s8 sub) {
    o->act[0] = 1;
    o->act[1] = sub;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* The item screen's "load" action: character o takes the weapon in hand (step 0x2F, the take-in-hand motion 0x17) when
   it is not there yet, then loads it (step 0x3E, Char_StepReload in File 2's step table; motion 0x1C).
   When the game runs it: once a frame while this item screen action runs.
   In: o, the character; item, the weapon's slot. Out: 1 when it is over (the weapon cannot be loaded now, or o became
   busy), 0 while it runs.

   Steps (D_00389745[0]):
     0     the weapon can't be loaded: over; not in hand: take it (step 1); in hand: start loading (step 2)
     1     wait for the take-in-hand motion to end, then start loading
     2     wait for the loading motion to end
     0xFF  over (also set at once when o becomes busy)

   How the games differ: File 2 starts both motions at once in step 0 (act[3] names the loading step 0x3E to follow);
   File 1 starts loading only in step 1.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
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
