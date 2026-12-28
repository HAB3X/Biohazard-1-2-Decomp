// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > item actions > item_use_selected_f2.c */
/* Using the item that was picked in File 2's item menu. */

#include "common.h"
#include "item_use_selected_f2.h"

/* Uses the item in slot `slot` on the one who holds it, or gives it to the character nearest to that one, who turns to
   it first. Returns 1 when that is over.
   Runs when func_005C8220 calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Item_UsePickedSlot(ActorF2 *o, u8 *slot) {
    ItemSlotsUsed *s = (ItemSlotsUsed *)o;
    ActorF2 *other = o;
    u16 ang[3];

    if (ItemSlot_TestFlags(slot[0], 4) == 0) {
        D_0038AE35[0] = 1;
    }
    if ((o->unkBB8 & 8) && (D_0038AE35[0] != 0 || D_0038AE32[0] != 0)) {
        return 1;
    }
    switch (D_0038AE35[0]) {
    case 0:
        switch (D_0038AE32[0]) {
        case 1:
            if (Char_ItemActionBlocked(o, 9) != 0) {
                return 1;
            }
            s->itemC8F = slot[0];
            if (o->act[0] == 1 && o->act[1] == 0x98) {
                other = (ActorF2 *)Char_GetLinked(o);
                if (other == NULL) {
                    return 1;
                }
            } else {
                o->act[0] = 1;
                o->act[1] = 0x21;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                Char_SendUpdate(o, 1);
                other = (ActorF2 *)func_0063A6B0((ActorD *)o, 2, 100.0f);
                if (other != NULL) {
                    get_angles_between_characters(o, other, (s16 *)ang);
                    o->timer0 = gOptions.halfRate ? 5 : 10;
                    ((TurningActor *)o)->turn = (s16)(ang[1] - (u16)o->rot[1]) / o->timer0;
                } else {
                    ((TurningActor *)o)->turn = 0;
                    o->timer0 = 0;
                    return 1;
                }
            }
        case 0:
            switch (ItemScreen_UseOnCharacter(slot[0], o, other, 1)) {
            case 0:
                break;
            case 1:
                if (is_locally_controlled_actor(o) == 1) {
                    D_0038AE08[0]++;
                }
                break;
            case 2:
                slot[0] = 0;
                Char_TidyItems(o);
                if (is_locally_controlled_actor(o) == 1) {
                    D_0038AE08[0]++;
                }
                break;
            }
            return 1;
        }
        break;
    case 1:
        s->itemC92 = slot[0];
        s->itemC8F = slot[0];
        if (Item_CanUse(s->itemC8F, o) != 0) {
            if (Char_IsBusyForItem(o) != 0) {
                return 1;
            }
            if (Char_StartItemStep(o, s->itemC8F) != 0) {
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
