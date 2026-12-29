/* FILE 1 ONLY | game > items > item actions > item_use_selected_f1.c */
/* Using the item that was picked in File 1's item menu. File 2's copy is item_use_selected_f2.c. */

#include "item_use_selected_f1.h"

/* Uses the item in slot `slot` on the one who holds it, or gives it to the character nearest to that one, who turns to
   it first. Returns 1 when that is over.
   Runs when the player picks "use" on the item screen (ItemMenu_UseSelected).
   match: ItemScreen_UseOnCharacter gets a fourth value, 1, that it does not take; the original passes it.
   Name: File 2's name for the same function. */
s32 Item_UsePickedSlot(DrawObjFull *o, u8 *slot) {
    s16 ang[4];
    DrawObjFull *target = o;

    if (ItemSlot_TestFlags(slot[0], 4) == 0) {
        gItemCursor[5] = 1;
    }
    if (o->status & 0x18) {
        if (gItemCursor[5] != 0 || gItemCursor[2] != 0) {
            return 1;
        }
    }
    switch (gItemCursor[5]) {
    case 0:
        switch (gItemCursor[2]) {
        case 1:
            if (Char_ItemActionBlocked(o, 9) != 0) {
                return 1;
            }
            o->useItem = slot[0];
            o->act[0] = 1;
            o->act[1] = 0x21;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_SendUpdate(o, 1);
            target = (DrawObjFull *)pick_related_actor_in_slots(o, 2, 100.0f);
            if (target != NULL) {
                get_angles_between_characters(o, target, ang);
                o->timer0 = (gOptions.halfRate != 0) ? 5 : 10;
                *(s16 *)o->unkC4E = (s16)((u16)ang[1] - (u16)o->rot[1]) / o->timer0;
            } else {
                *(s16 *)o->unkC4E = 0;
                o->timer0 = 0;
                return 1;
            }
            /* fallthrough */
        case 0:
            switch (ItemScreen_UseOnCharacter(slot[0], o, target, 1)) {
            case 0:
                break;
            case 1:
                if (is_locally_controlled_actor(o) == 1) {
                    D_00389688[0]++;
                }
                break;
            case 2:
                slot[0] = 0;
                Char_TidyItems(o);
                if (is_locally_controlled_actor(o) == 1) {
                    D_00389688[0]++;
                }
                break;
            }
            return 1;
        }
        break;
    case 1:
        o->usedSlot = slot[0];
        o->useItem = slot[0];
        if (ItemSlot_CanUseByTypeFlag(o->useItem, o) != 0) {
            if (Char_TooBusyToUseItem(o) != 0) {
                return 1;
            }
            if (route_item_to_npc_step_b6_or_b8(o, o->useItem) != 0) {
                if (is_locally_controlled_actor(o) == 1) {
                    ItemMenu_CloseStatus();
                }
            }
        }
        switch (ItemScreen_UseOnCharacter(slot[0], o, o, 1)) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            slot[0] = 0;
            Char_TidyItems(o);
            break;
        }
        return 1;
    }
    return 0;
}
