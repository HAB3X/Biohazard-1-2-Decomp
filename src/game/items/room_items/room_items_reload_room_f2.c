/* FILE 2 ONLY | game > items > room items > room_items_reload_room_f2.c */
/* File 2's item set-up when a scenario starts, and the wait before a new item object shows.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actorm.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "motionm.h"
#include "object.h"
#include "effect.h"
#include "collection_f2.h"
#include "partner_ai_file2.h"
#include "game_items_room_items_decls.h"
#include "enums/item_id.h"


void RoomItems_ClearAll(void);
s32 RoomItems_PlaceRandom(u16 room);
s32 RoomItems_PlaceFixed(u16 room);
void Players_GiveStartItems(void);
void Item_LoadRoomFile(u16 room);

extern char D_00751510[];
extern char D_00751520[];
extern char D_007514D0[];

void ItemActor_UpdateHeldOrRoom();

/* Sets up every item of the scenario as it loads (Scenario_LoadAllResources): clears the item slots, places the items
   (the fixed list offline, a random roll online), reads the scenario's item file, then runs Players_GiveStartItems (not
   turned into C yet; what it does is not worked out).
   While the online option bit gGame.unkC6 bit 0 is on (one of the online option screen's choices, copied in by
   apply_option_flags; which choice is not known yet; it also keeps counts from running down), every weapon (row
   flag 1) whose row also has flag 0x2000 or 0x4000 (two kinds not named yet) and that holds nothing gets a count of
   1 (but not the ampoule shooter).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Item_ReloadRoom(void) {
    u16 room = gOptions.scenario;
    s32 i;

    RoomItems_ClearAll();
    if (is_session_offline() == 1) {
        RoomItems_PlaceFixed(room);
    } else {
        RoomItems_PlaceRandom(room);
    }
    Item_LoadRoomFile(room);
    if (gGame.unkC6 & 1) {
        ItemSlot *slot = gRoomItems;

        for (i = 0; i < 256; i++, slot++) {
            if (slot->active != 0 && slot->itemId != ITEM_AMPOULE_SHOOTER && ItemSlot_TestFlags(i, 1) != 0 &&
                ItemSlot_TestFlags(i, 0x6000) != 0 && slot->count <= 0) {
                slot->count = 1;
            }
        }
    }
    Players_GiveStartItems();
}

/* Reads the scenario's item file into the work area (from the game's packed archive files on the disc, the AFS files,
   or as a loose file in development) and hands its three tables to their loaders: the item rows, the item spots and
   the item screen display rows. The file's start gives, for each table, where it begins in the file and how long it
   is; a table with either number 0 is skipped.
   Runs as the scenario loads, from Item_ReloadRoom.
   In: room, the scenario's number.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Item_LoadRoomFile(u16 room) {
    char name[64];
    void *buffer = (void *)gOptions.workMemory;
    s32 *header;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00751510, D_007514D0, room);
        if (gfx_decode_image_dispatch(name, buffer, 1, 0) == 0) {
            return;
        }
    } else {
        sprintf(name, D_00751520, room);
        if (read_room_file(name, buffer) == 0) {
            return;
        }
    }
    header = (s32 *)gOptions.unk60;
    if (header[0] != 0 && header[1] != 0) {
        Item_LoadTypes((s32 *)((u8 *)header + header[0]));
    }
    if (header[2] != 0 && header[3] != 0) {
        Item_LoadSpots((s32 *)(gOptions.unk60 + header[2]));
    }
    if (header[4] != 0 && header[5] != 0) {
        copy_counted_resource_property_rows((s32 *)(gOptions.unk60 + header[4]));
    }
}

/* A new item object's first update, once a frame: hides it while its wait counts down by one a frame (frames at 30 a
   second; ItemActor_Create set the wait, in the object's counter named timer2), then shows it and hands it to its
   normal update (ItemActor_UpdateHeldOrRoom, File 2's item-object update; not turned into C yet). Set by
   ItemActor_Create.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void ItemActor_WaitToShow(Obj250L *p) {
    s16 t;

    p->visible = 0; /* not drawn */
    t = p->timer2 - 1;
    p->timer2 = t;
    if (t == 0) {
        p->visible = 1; /* drawn */
        p->update = ItemActor_UpdateHeldOrRoom;
    }
}
