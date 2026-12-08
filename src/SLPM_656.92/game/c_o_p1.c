#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_003967F4[];
s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(ItemSlot *it, s16 id, s16 *out);
u8 select_actor_inventory_slot_by_type_and_positive_quantity_candidate(DrawObjFull *o, u8 mode, u16 id);

/* Finds an inventory slot that can combine with the given item; returns it, or 0xFF when there is none. */
u8 select_actor_inventory_slot_compatible_with_resource_candidate(DrawObjFull *o, u8 slot, s16 kind) {
    s32 mode;
    s16 extra;
    s16 type;
    s16 found;

    type = lookup_resource_compatibility_type_and_extra_halfword_candidate((ItemSlot *)((u8 *)D_003967D0 + slot * 60), kind, &extra);
    if (type == 0) {
        return 0xFF;
    }
    switch (kind) {
    case 1:
        mode = 0;
        break;
    case 12:
        mode = 1;
        break;
    }
    found = select_actor_inventory_slot_by_type_and_positive_quantity_candidate(o, mode, type);
    if (found == 0xFF) {
        return 0xFF;
    }
    if (kind == 12 && *(s16 *)(D_003967F4 + slot * 60) >= *(s16 *)(D_003967F4 + *(u8 *)(found + (s32)o + 0xC94) * 60)) {
        return 0xFF;
    }
    return found;
}
