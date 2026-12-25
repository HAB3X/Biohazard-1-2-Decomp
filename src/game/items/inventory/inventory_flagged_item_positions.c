/* BOTH GAMES | game > items > inventory > inventory_flagged_item_positions.c */
/* Items for the map (where the items lying in a room are) and placing item 0x3201 in the room. Item 0x3201 is the
   Leech Man's item (a scenario's own item; the item list gives numbers from 10000 up no name); put down, it becomes
   item 0x3200, the item File 1's Leech Man goes for.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "gamedecl.h"
#include "game_items_inventory_decls.h"
#include "game_items_room_items_decls.h"
void store_position_record(void *rec);

#pragma push
#pragma optimize_for_size off
/* Tells the map where the items lying in a room are: each item there that nobody carries and that is placed (slot
   flag 1, in play) is handed on as a map point of kind 5, "an item lying free" (ItemPosition_Record gives kinds 0-3
   to the four item classes of ItemSlot_GetClass).

   When it runs: when the map screen gathers the item marks it shows for a room (collect_item_positions in both
   games' map code); the player sees a mark for each item on the floor.
   In: room, the room. Out: how many items it handed on.
   Name: worked out from what it does.

   Code note: match: (kept this way to rebuild the original exactly) the #pragma lines turn one compiler setting off
   for this function, as the original was built.
   Games: Both games.
   Versions: Japanese. */
s8 collect_unowned_flagged_item_positions(s32 room) {
    ItemPosition rec;
    s8 count = 0;
    s32 i;
    ItemSlot *item = gRoomItems;

    for (i = 0; i < 256; i++, item++) {
        if (item->active != 0 && item->owner == 0 && (item->flags & 1) && (u8)item->room == (u16)room) {
            rec.kind = 5;
            rec.slot = item->index;
            rec.room = (u8)item->room;
            rec.x = item->pos[0];
            rec.z = item->pos[2];
            store_position_record(&rec);
            count++;
        }
    }
    return count;
}
#pragma pop

/* Puts the Leech Man's item 0x3201 down in the room: it becomes the placed item 0x3200, nobody's, marked as having
   no pick-up area (slot flag 0x200000 on) and not glinting (0x800 off), in the character's room, 2 game units above
   the point. When that room is on screen, its model is made and set on the floor.

   When it runs: when a character puts the item down (Item_DeployType3201IfRoom), and online when another machine
   reports operation 3, "put item 0x3201 down" (Item_RunRemoteOperation); the player sees it on the floor.
   In: o, the character; index, the item slot; at, the point. Out: nothing. Any other item is left alone.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void convert_item_3201_to_3200(DrawObjFull *o, s32 index, f32 *at) {
    ItemSlot *item = &gRoomItems[(u16)index];
    ItemObj *obj;

    if (item->itemId == 0x3201) {
        ItemSlot_SetItem(item, 0x3200);
        item->owner = 0;
        item->flags |= 0x200000;
        item->flags &= ~0x800;
        item->room = o->room;
        *(Vec3 *)item->pos = *(Vec3 *)at;
        item->pos[1] += 2.0f;
        item->unk16 = 0;
        item->unk14 = 0;
        item->place = 0;
        if (gOptions.room == (u8)item->room) {
            if ((obj = ItemActor_New(item->itemId, 1)) != NULL) {
                *(Vec3 *)obj->pos = *(Vec3 *)item->pos;
                obj->flags = item->flags;
                obj->index = item->index;
                item->obj = obj;
                Coll_GetFloorSubKind(obj->pos, obj->unk241, 0xFF);
            }
        }
    }
}
