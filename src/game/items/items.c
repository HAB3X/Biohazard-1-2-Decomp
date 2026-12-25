// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > items.c */
/* Items lying in the room: the pool of "item things" (the objects drawn for items on the ground), and reserving an item
   for the player who is picking it up.

   An item on the ground has a slot in the room's list of items (gRoomItems, 256 slots). While a player reaches for it,
   the slot is "reserved" for that player (reservedBy: the player's number plus 1; 0 for nobody), so two players cannot
   take the same item.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"
#include "collection_f2.h"

extern ItemObj D_003C51B0[0x40]; /* the pool: 64 item things */
extern ItemObj *D_00386950[0x40];   /* the free ones */
extern ItemObj *D_0023BDB4;         /* the list's first */
extern ItemObj *gLastItemObj;         /* its last */

void ItemSlot_ClearReservations(u8 p);

/* Takes a free item thing from the pool (the game's fixed store of 64 item things, made once and reused), cleared,
   and adds it to the chain of item things in use (each one links to the one before and after it, so the game can
   walk them all each frame).

   In: at, 0 to add it at the end of the chain, anything else at the front. Out: the item thing; nothing (NULL) when
   all 64 are in use.
   Used whenever an item's 3D object is made (ItemActor_New and others), and for the room's own objects
   (Grid_NewActor, Grid_CreateActor), which share the same store.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemObj *ItemActor_Alloc(s32 at) {
    ItemObj *o;

    if (D_0023BDB0 == 0) {
        return NULL;
    }
    D_0023BDB0--;
    o = D_00386950[D_0023BDB0];
    memset(o, 0, sizeof(ItemObj));
    o->slot = (u32)((u8 *)o - (u8 *)D_003C51B0) / sizeof(ItemObj);
    if (gLastItemObj == NULL) {
        D_0023BDB4 = o;
        gLastItemObj = o;
        o->next = NULL;
        o->prev = NULL;
    } else if (at == 0) {
        o->prev = gLastItemObj;
        o->next = NULL;
        gLastItemObj->next = o;
        gLastItemObj = o;
    } else {
        o->prev = NULL;
        o->next = D_0023BDB4;
        D_0023BDB4->prev = o;
        D_0023BDB4 = o;
    }
    return o;
}

/* Gives an item thing back to the pool and takes it out of the list.

   In: o, the item thing. Out: 1 when done; 0 when the pool is already full.
   Used whenever an item's object goes: picked up, used up or replaced.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemActor_Free(ItemObj *o) {
    if (D_0023BDB0 == 0x40) {
        return 0;
    }
    D_00386950[D_0023BDB0] = o;
    D_0023BDB0++;
    /* Unhook it from the list: it may be the last, the first, or in the middle. */
    if (gLastItemObj == o) {
        if (o->prev == NULL) {
            D_0023BDB4 = NULL;
            gLastItemObj = NULL;
        } else {
            o->prev->next = NULL;
            gLastItemObj = o->prev;
        }
        memset(o, 0, sizeof(ItemObj));
        return 1;
    }
    if (D_0023BDB4 == o) {
        if (o->next == NULL) {
            D_0023BDB4 = NULL;
            gLastItemObj = NULL;
        } else {
            o->next->prev = NULL;
            D_0023BDB4 = o->next;
        }
        memset(o, 0, sizeof(ItemObj));
        return 1;
    }
    o->next->prev = o->prev;
    o->prev->next = o->next;
    memset(o, 0, sizeof(ItemObj));
    return 1;
}

/* Clears every reservation in the room: no item is being picked up by anyone.
   Runs when a player starts in a room.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_ClearAllReservations(void) {
    s32 i;
    ItemSlot *e;

    for (i = 0, e = gRoomItems; i < 256; i++, e++) {
        if (e->active != 0) {
            e->reservedBy = 0;
        }
    }
}

/* Reserves item slot i for player "who", who is picking it up.

   How the games differ: File 2's is reserve_item_slot_for_player.
   Runs online when a player's pick-up request is handled (handle_shared_object_request).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void ItemSlot_Reserve(u8 i, u8 who) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        e->reservedBy = who + 1;
    }
}

/* Ends a reservation of item slot i: player "who" lets go of it; 0xFF clears it whoever holds it.
   Runs when a pick-up, use or swap ends, and when a character dies.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_Release(u8 i, u8 who) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        if (e->reservedBy == who + 1) {
            e->reservedBy = 0;
        }
        if (who == 0xFF) {
            e->reservedBy = 0;
        }
    }
}

/* Returns 1 when item slot i is reserved by a player other than "who"; 0 when free, reserved by "who", or empty.
   Used online when a pick-up request comes in, so two players never take the same item.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemSlot_IsReservedByOther(u8 i, u8 who) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->reservedBy == 0) {
        return 0;
    }
    return e->reservedBy != who + 1;
}

/* Clears every reservation player p holds.
   Runs when a player becomes a zombie.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_ClearReservations(u8 p) {
    s32 i;
    ItemSlot *e;

    for (e = gRoomItems, i = 0; i < 256; i++, e++) {
        if (e->active != 0 && e->reservedBy == p + 1) {
            e->reservedBy = 0;
        }
    }
}
