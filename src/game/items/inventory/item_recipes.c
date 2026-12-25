/* BOTH GAMES | game > items > inventory > item_recipes.c */
/* What David (character 4) can make with his vinyl tape.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "caterpillar_init_f1.h"
#include "game_items_inventory_decls.h"
#include "enums/item_id.h"

/* David's vinyl tape, and the combination kind its recipes give (17). */
#define RECIPE_KIT 0x199
#define COMBINE_CONVERT 0x11

/* David's own combinations: with his vinyl tape (item 0x199, at least one length left, among his extra items), some
   items can be made into weapons.

   What the player sees: David combines two of these items (a knife or a pipe with another thing, for example), and they
   become one new weapon.
   When the game runs it: from Item_FindCombine, when David carries both items.
   In: a and b, the two item slots; result, where the new item's number goes. Out: combination kind 17 (0x11,
   ItemCombine_UseVinylTape) when the pair is in his list, 0 when not (or he has no tape).

   Pieces: find his tape; pick a's part of David's recipe list (D_006D6540 in the program's data; pairs of "other
   item, new item": the pesticide spray 1
   pair, the kitchen knife 2, the iron pipe 2, the long pole 1, the wooden stick 2, the concrete piece 1, the lighter 1,
   the battery 1); look for b there.
   Name: worked out from what it does (finds David's vinyl tape combinations); one name in both games.

   Games: Both games.
   Versions: Japanese. */
s16 Item_FindTapeCombine(ItemSlot *a, ItemSlot *b, s16 *result) {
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
