/* BOTH GAMES | menus > inventory map and files > combine_selected_items.c */
/* Combines the item in hand (slot) with the selected inventory item and applies the result: refusal sound, the two
   items merged into one, or one of them consumed. */

#include "combine_selected_items_decls.h"

/* Combines the item in hand (slot) with the item picked in the list, as the player asked from the item screen, and
   applies the result Item_Combine gives: 0 the items do not go together (a refusal sound), 1 the items change in place,
   2 the item in hand is used up and the picked one goes to the spare slot, 3 the picked item is used up and the one in
   hand goes to the spare slot. Any change is sent to the other players online.
   Name: worked out from what it does.

   match: D_00389742 (the selected slot) is volatile: the original reads it again for each use instead of keeping the
   first read.

   Games: Both games.
   Versions: Japanese. */
void combine_selected_items(DrawObjFull *o, u8 *slot) {
    o->itemA = *slot;
    o->itemB = o->extraItems[D_00389742[0]];
    switch (Item_Combine(*slot, o->extraItems[D_00389742[0]])) {
    case 0:
        /* 0: no combine; the refusal sound. */
        request_bank_zero_sound_event_three();
        break;
    case 1:
        /* 1: the items changed in place; tell the other consoles. */
        play_bank_sound_default(5, 0);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            Char_SendUpdate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 2:
        /* 2: the item in hand is used up (put away first when it is held); the picked item moves to the spare slot
           (0x1C). */
        play_bank_sound_default(5, 0);
        if (*slot == o->handItem) {
            ItemSlot_PutAway(*slot);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        *slot = 0;
        o->extraItems[0x1C] = o->extraItems[D_00389742[0]];
        o->extraItems[D_00389742[0]] = 0;
        Char_TidyItems(o);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            Char_SendUpdate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 3:
        /* 3: the picked item is used up; the one in hand moves to the spare slot. */
        play_bank_sound_default(5, 0);
        if (o->extraItems[D_00389742[0]] == o->handItem) {
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        o->extraItems[D_00389742[0]] = 0;
        if (slot != &o->extraItems[0x1C]) {
            o->extraItems[0x1C] = *slot;
            *slot = 0;
        }
        Char_TidyItems(o);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            Char_SendUpdate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    }
}
