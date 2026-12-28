// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > zone_set_flag_for_item_f2.c */
/* A zone of File 2 that sets a flag for an item. */

#include "common.h"
#include "zone_set_flag_for_item_f2.h"

/* Sets the zone's flag: ours, or that of the player who stepped in.
   File 2 only. */
static inline void PutFlag(ZoneItemFlag *z, DrawObjFull *o) {
    s32 id = z->flag & 0x1FF;

    if (z->flagKind == 0) {
        EvFlag_PutAsOurs(id, 1);
    } else if (z->flagKind == 1) {
        if (is_session_offline() == 1) {
            PlayerFlag_Put(id, 1, o->kind);
        } else {
            PlayerFlag_Put(id, 1, 0);
        }
    }
}

/* Sets the zone's flag when the player has the item, or takes the item from him, and shows its line.
   File 2 only. */
void Zone_SetFlagForItem(void *a) {
    DrawObjFull *o;
    ZoneItemFlag *z = a;
    s32 other;
    o = z->who;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    switch (z->test) {
    case 0:
        break;
    case 1:
        other = o->kind != z->val;
        if (other != z->not) {
            return;
        }
        break;
    case 2:
        other = o->character != z->val;
        if (other != z->not) {
            return;
        }
        break;
    case 3:
        if (!is_session_offline()) {
            return;
        }
        if (is_locally_controlled_actor(o)) {
            return;
        }
        break;
    case 4:
        if (!is_locally_controlled_actor(o)) {
            return;
        }
        break;
    }
    switch (z->mode) {
    case 0:
        PutFlag(z, o);
        if (is_locally_controlled_actor(o)) {
            send_item_operation_if_held(o, z->item);
            ItemMenu_CloseStatus();
            if (z->msg != -1) {
                TimedText_ShowMode0Delayed(z->msg & 0xFFFF, 0x14, 0x28, 3);
            }
        }
        break;
    case 1:
        if (Char_FindItemSlot(o, z->item)) {
            PutFlag(z, o);
        }
        break;
    case 2:
        if (Char_FindItemSlot(o, z->item) && Char_FindItemSlot(o, z->item2)) {
            PutFlag(z, o);
        }
        break;
    case 3:
        PutFlag(z, o);
        Char_ConsumeItemById(o, z->item);
        if (is_locally_controlled_actor(o)) {
            ItemMenu_CloseStatus();
            if (z->msg != -1) {
                TimedText_ShowMode0Delayed(z->msg & 0xFFFF, 0x14, 0x28, 3);
            }
        }
        break;
    }
}
