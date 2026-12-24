/* BOTH GAMES | game > items > inventory > inventory_flagged_item_positions.c */
/* Items for the map (where the items lying in a room are) and placing item 0x3201 in the room.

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
/* Tells the map where the items lying in a room are: each item there that nobody carries (flag 1 on) is handed on
   as a map point of kind 5.

   In: room, the room. Out: how many items it handed on.

   Written this way so it rebuilds the original exactly; the game plays the same. match: optimize_for_size off keeps
   the record's member addresses in saved registers.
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

/* Places item 0x3201 (not named yet) in the room: it becomes item 0x3200, nobody's, flag 0x200000 on and 0x800 off
   (lying in the room), in the character's room, 2 units above the point. When that room is on screen, its model is
   made and set on the floor.

   In: o, the character; index, the item slot; at, the point. Out: nothing. Any other item is left alone.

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
                find_floor_with_local_scratch(obj->pos, obj->unk241, 0xFF);
            }
        }
    }
}
