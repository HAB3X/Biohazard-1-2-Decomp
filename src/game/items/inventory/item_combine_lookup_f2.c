// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > items > inventory > item_combine_lookup_f2.c */
/* Finding how two items combine (File 2's copy of the lookup).

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"
#include "caterpillar_init_f1.h"
#include "game_items_inventory_types.h"
#include "enums/item_id.h"

extern u8 gItemCombos[0x300];
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s16 Item_FindTapeCombine(ItemSlot *a, ItemSlot *b, s16 *arg);

/* Says whether two items can be combined, and how (File 2's copy of File 1's Item_FindCombine).

   What the player sees: when David (character 4) carries both items, some pairs combine his own way, with his tape
   (Item_FindTapeCombine). Every other pair is looked up in a's rows of the combination list.
   When it runs: whenever File 2 checks or makes a combination (Item_Combine, ItemSlot_CombinePair and the like).
   In: a and b, the two item slots; arg, where the answer's extra number goes (usually the item the result becomes).
   Out: the combination kind, or 0 when they do not combine.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *arg) {
    s16 kind = 0;
    s32 first;
    ItemCombo *c;
    s32 i;
    s32 n;

    if (a == NULL || b == NULL) {
        return 0;
    }
    if (a == b) {
        return 0;
    }
    /* Both carried by David: some items have his own combinations. */
    if ((u16)a->owner < 5 && (u16)b->owner < 5 && gPlayers[(u16)a->owner - 1].character == 4 &&
        gPlayers[(u16)b->owner - 1].character == 4) {
        switch (a->itemId) {
        case ITEM_PESTICIDE_SPRAY:
        case ITEM_KITCHEN_KNIFE:
        case ITEM_IRON_PIPE:
        case ITEM_LONG_POLE:
        case ITEM_WOODEN_STICK:
        case ITEM_CONCRETE_PIECE:
        case ITEM_LIGHTER:
        case ITEM_BATTERY:
            kind = Item_FindTapeCombine(a, b, arg);
            if (kind != 0) {
                return kind;
            }
            break;
        }
    }
    /* Otherwise look through a's rows of the combination list for a row naming b. */
    first = ItemSlot_TypeInfo(a)->combo;
    n = ItemSlot_TypeInfo(a)->combos;
    if (first < 0 || n <= 0) {
        return 0;
    }
    for (i = 0, c = (ItemCombo *)((s16 *)gItemCombos + first); i < n; i++, c++) {
        if (b->itemId == c->with) {
            *arg = c->arg;
            kind = c->kind;
            break;
        }
    }
    return kind;
}
