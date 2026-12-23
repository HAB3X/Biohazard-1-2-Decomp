/* BOTH GAMES | game > items > room items > room_items_reload_slots.c */
/* Items lying in the room: setting them up, placing and drawing them. */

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

/* Clears and reloads the scenario's item slots (offline or online), gives free items their count and gives the
   NPCs their items.
   File 1 only. */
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

/* Takes a marked item object (flag 0x40000000) out of its slot and frees the slot when it is empty and may be freed.
   Both games. */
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

/* Counts the item's delay down and, at zero, brings the item into play in this room (as an actor, then as an
   area); an item of another room only has its flag cleared.
   Both games. */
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
