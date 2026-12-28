// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > rooms > zone_set_flag_for_item_f1.c */
/* A zone that sets a flag for an item. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "zone_set_flag_for_item_f1_decls.h"
#include "enums/actor_type.h"


/* Sets the zone's flag when the player has the item, or takes the item from him, and shows its line.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zone_SetFlagForItem(void *arg) {
    DrawObjFull *o = ((ZoneItemCheck *)arg)->who;
    ZoneItemCheck *z = arg;
    s32 mismatch;
    s32 id;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    switch (z->filter) {
    case 0:
        break;
    case 1:
        mismatch = (o->kind != z->filterArg);
        if (mismatch != z->filterNot) {
            return;
        }
        break;
    case 2:
        mismatch = (o->character != z->filterArg);
        if (mismatch != z->filterNot) {
            return;
        }
        break;
    case 3:
        if (is_session_offline() == 0) {
            return;
        }
        if (is_locally_controlled_actor(o) != 0) {
            return;
        }
        break;
    case 4:
        if (is_locally_controlled_actor(o) == 0) {
            return;
        }
        break;
    }
    switch (z->action) {
    case 0:
        id = z->flag & 0x1FF;
        if (z->flagMode == 0) {
            EvFlag_PutAsOurs(id, 1);
        } else if (z->flagMode == 1) {
            if (is_session_offline() == 1) {
                PlayerFlag_Put(id, 1, o->kind);
            } else {
                PlayerFlag_Put(id, 1, 0);
            }
        }
        if (is_locally_controlled_actor(o) != 0) {
            send_item_operation_if_held(o, z->item1);
            ItemMenu_CloseStatus();
            if (z->msg != -1) {
                TimedText_ShowMode0Delayed(z->msg, 0x14, 0x28, 3);
            }
        }
        break;
    case 1:
        if (Char_FindItemSlot(o, z->item1) != 0) {
            id = z->flag & 0x1FF;
            if (z->flagMode == 0) {
                EvFlag_PutAsOurs(id, 1);
            } else if (z->flagMode == 1) {
                if (is_session_offline() == 1) {
                    PlayerFlag_Put(id, 1, o->kind);
                } else {
                    PlayerFlag_Put(id, 1, 0);
                }
            }
        }
        break;
    case 2:
        if (Char_FindItemSlot(o, z->item1) != 0 && Char_FindItemSlot(o, z->item2) != 0) {
            id = z->flag & 0x1FF;
            if (z->flagMode == 0) {
                EvFlag_PutAsOurs(id, 1);
            } else if (z->flagMode == 1) {
                if (is_session_offline() == 1) {
                    PlayerFlag_Put(id, 1, o->kind);
                } else {
                    PlayerFlag_Put(id, 1, 0);
                }
            }
        }
        break;
    case 3:
        id = z->flag & 0x1FF;
        if (z->flagMode == 0) {
            EvFlag_PutAsOurs(id, 1);
        } else if (z->flagMode == 1) {
            if (is_session_offline() == 1) {
                PlayerFlag_Put(id, 1, o->kind);
            } else {
                PlayerFlag_Put(id, 1, 0);
            }
        }
        Char_ConsumeItemById(o, z->item1);
        if (is_locally_controlled_actor(o) != 0) {
            ItemMenu_CloseStatus();
            if (z->msg != -1) {
                TimedText_ShowMode0Delayed(z->msg, 0x14, 0x28, 3);
            }
        }
        break;
    }
}
