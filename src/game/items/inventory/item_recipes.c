/* BOTH GAMES | game > items > inventory > item_recipes.c */
/* GAME.BIN, shared by both games: what character 4 can make from a special item. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "caterpillar_init_f1.h"
#include "game_items_inventory_decls.h"
#include "enums/item_id.h"

#ifdef VERSION_F2
#define Item_ClassifyBank199Recipe func_00588960
#endif

#define RECIPE_KIT 0x199
#define COMBINE_CONVERT 0x11

/* While the owner carries a kit with uses left, items `a` can turn item `b` into another one: returns 0x11 with the new
   id in `result`, or 0.
   Both games. */
s16 Item_ClassifyBank199Recipe(ItemSlot *a, ItemSlot *b, s16 *result) {
    s32 hasKit;
    s32 i;
    s16 kind;
    s16 *pair;
    DrawObjFull *o;
    s32 count;
    s32 first;

    o = &gPlayers[(u16)a->owner - 1];
    hasKit = 0;
    kind = 0;
    for (i = 0; i < 32; i++) {
        if (o->extraItems[i] != 0 && gRoomItems[o->extraItems[i]].itemId == RECIPE_KIT
                && gRoomItems[o->extraItems[i]].count > 0) {
            hasKit = 1;
            break;
        }
    }
    if (!(s16)hasKit) {
        return 0;
    }
    switch (a->itemId) {
    case ITEM_PESTICIDE_SPRAY:
        first = 0;
        count = 1;
        break;
    case ITEM_KITCHEN_KNIFE:
        first = 2;
        count = 2;
        break;
    case ITEM_IRON_PIPE:
        first = 6;
        count = 2;
        break;
    case ITEM_LONG_POLE:
        first = 10;
        count = 1;
        break;
    case ITEM_WOODEN_STICK:
        first = 12;
        count = 2;
        break;
    case ITEM_CONCRETE_PIECE:
        first = 16;
        count = 1;
        break;
    case ITEM_LIGHTER:
        first = 18;
        count = 1;
        break;
    case ITEM_BATTERY:
        first = 20;
        count = 1;
        break;
    default:
        count = 0;
        break;
    }
    if (count <= 0) {
        return 0;
    }
    for (i = 0, pair = &D_006D6540[first]; i < count; i++, pair += 2) {
        if (b->itemId == pair[0]) {
            *result = pair[1];
            kind = COMBINE_CONVERT;
            break;
        }
    }
    return kind;
}
