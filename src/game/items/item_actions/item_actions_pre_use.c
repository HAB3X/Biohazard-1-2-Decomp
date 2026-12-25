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

/* Starts step number sub of action 1 (the normal actions: walking, using items and the like) for character o and
   tells the other players' machines.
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

/* The item screen's "load" action: character o takes the weapon in hand (the "take in hand" step, 0x2F, which plays
   the take-in-hand motion, motion 23 or 0x17) when it is not there yet, then loads it (the "load" step, 0x3E,
   Char_StepReload in File 2's step table, which plays the loading motion, motion 28 or 0x1C).
   When the game runs it: once a frame while this item screen action runs.
   In: o, the character; item, the weapon's slot. Out: 1 when it is over (the weapon cannot be loaded now, or o became
   busy), 0 while it runs.

   Steps (its step counter is kept in D_00389745[0]):
     0     the weapon can't be loaded: over; not in hand: take it (step 1); in hand: start loading (step 2)
     1     wait for the take-in-hand motion to end, then start loading
     2     wait for the loading motion to end
     0xFF  over (also set at once when o becomes busy)

   How the games differ: File 2 sets both steps up at once in step 0: it starts the take-in-hand step and writes the
   load step (0x3E) into the last number of the character's action state (act[3]) as the step to follow; File 1
   starts loading only in step 1.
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
            o->motionKind = 0x17; /* what others see it doing: the take-in-hand motion (motion 23, 0x17) */
        } else {
            D_00389745[0] = 2;
            o->motionKind = 0x1C; /* what others see it doing: the loading motion (motion 28, 0x1C) */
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
