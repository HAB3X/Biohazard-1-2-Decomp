/* BOTH GAMES | game > items > room items > room_items_reload_slots.c */
/* File 1's item set-up when a scenario starts, and two item object updates both games use.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
#include "effect.h"
#include "job.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "game_items_inventory_decls.h"
#include "game_items_room_items_decls.h"
#include "enums/item_id.h"

/* Sets up every item of the scenario as it loads (Scenario_LoadAllResources): clears the item slots, places the items
   (Item_LoadPlacesOffline or Item_LoadPlacesOnline), reads the scenario's item file, then gives the computer-played
   characters their items. Offline, when gGame.unkC6 bit 0 is set (File 1's start settings set it when the title
   menu's second entry was taken; BootInfo in boot_info.h), every weapon (row flag 1) whose row also has flag 0x2000
   or 0x4000 (two kinds not named yet) and that holds nothing gets a count of 1 (but not the ampoule shooter).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Scenario_ReloadItemSlots(void) {
    u16 room = gOptions.scenario;
    s32 i;
    ItemSlot *e;

    ItemSlot_ClearAll();
    if (is_session_offline() == 1) {
        Item_LoadPlacesOffline(room);
    } else {
        Item_LoadPlacesOnline(room);
    }
    Item_LoadRoomFile(room);
    if (is_session_offline() == 1 && (gGame.unkC6 & 1)) {
        for (i = 0, e = gRoomItems; i < 256; i++, e++) {
            if (e->active != 0 && e->itemId != ITEM_AMPOULE_SHOOTER && ItemSlot_TestFlags(i, 1) != 0 &&
                ItemSlot_TestFlags(i, 0x6000) != 0 && e->count <= 0) {
                e->count = 1;
            }
        }
    }
    Item_GiveNpcItems();
}

/* When an item object is marked to go (object flag 0x40000000; what sets it is not in C yet), takes it out of its
   slot, and frees the slot when the item has nothing left and its row has flag 0x40000 ("used up
   when empty"). Runs from ItemActor_Update, once a frame per item object that has flag 0x100000 ("removed when
   marked").
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void release_marked_instance(ItemObj *o) {
    u8 slot;

    if (o->flags & 0x40000000) {
        slot = o->index;
        ItemSlot_RemoveActor(slot);
        if (gRoomItems[slot].count <= 0) {
            if (ItemSlot_TestFlags(slot, 0x40000)) {
                ItemSlot_Free(slot);
            }
        }
    }
}

/* An item that appears after a wait: counts its wait (frames at 30 a second, in the object's frame counter) down
   once a frame; at 0, if it lies in this room and nobody holds it, it appears (ItemSlot_MakeActor makes its object).
   When the slot still has flag 0x200000 ("no pick-up area yet"), the flag is cleared and the pick-up area made here,
   since ItemSlot_MakeActor makes one only when that flag is off. An item in another room only loses flag 0x200000.
   Set by Item_StartDelayedUpdate.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void activate_delayed_item_at_zero(void *o) {
    ItemSlot *s;
    s32 n;

    FIELD(o, u8, 1) = 0;
    n = FIELD(o, s16, 0x10) - 1;
    FIELD(o, s16, 0x10) = n;
    if ((s16)n == 0) {
        s = &gRoomItems[FIELD(o, u8, 0x240)];
        if (s == NULL || s->active == 0) {
            return;
        }
        if (gOptionsRoom[0] == (u8)s->room && s->owner == 0) {
            ItemSlot_MakeActor(s);
            if (s->flags & 0x200000) {
                s->flags &= ~0x200000;
                if (s->owner == 0) {
                    ItemSlot_MakeArea(s);
                }
            }
        } else {
            s->flags &= ~0x200000;
        }
    }
}
