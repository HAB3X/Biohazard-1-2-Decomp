/* FILE 2 ONLY | game > items > room items > room_items_reload_room_f2.c */
/* Items lying in the room: setting them up, placing and drawing them. */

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

/* Reloads the room's item data: runs the loader RoomItems_PlaceFixed or RoomItems_PlaceRandom for the current room
   (by is_session_offline), then the item file's, and, when bit 0 of the option byte is set, gives every owned item
   that can be picked up and has no count a count of one.
   File 2 only. */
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

/* Loads the room's item data file (by the image decoder in mode 0, from the scenario archive otherwise) and hands
   its three tables (item types, item spots, property rows) to their loaders when present.
   File 2 only. */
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

/* Counts a timer down and, when it reaches zero, switches the entry to its next update routine.
   File 2 only. */
void ItemActor_WaitToShow(Obj250L *p) {
    s16 t;

    p->visible = 0;
    t = p->timer2 - 1;
    p->timer2 = t;
    if (t == 0) {
        p->visible = 1;
        p->update = ItemActor_UpdateHeldOrRoom;
    }
}
