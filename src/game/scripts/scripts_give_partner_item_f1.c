/* FILE 1 ONLY | game > scripts > scripts_give_partner_item_f1.c */
/* GAME.BIN (File 1 only): two room script ops that give a computer-controlled partner an item.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "caterpillar_init_f1.h"
#include "game_scripts_types.h"
#include "game_scripts_f1_decls.h"
#include "game_items_room_items_decls.h"

/* The arguments of the item script ops: each value sits in the low half of a four byte slot. */
extern s8 gCharacterCount;

/* Room script op: gives a new item (id, its setting, count) to the computer-controlled partner in player place
   args->player. Nothing happens for a player who is not a partner, or when no item place is free.
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_give_slot_partner_item(GiveItemArgs *args) {
    s16 who = args->player;
    s16 id = args->item;
    s16 param = args->param;
    s16 count = args->count;
    DrawObjFull *obj;
    ItemSlot *item;

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who >= gCharacterCount) {
        return 0;
    }
    obj = &gPlayers[who];
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(who, id, param);
    if (item == NULL) {
        return 0;
    }
    func_00836C40(obj, item->index, count);
    return 0;
}

/* Room script op: gives a new item (id args[2], its setting args[4], count args[6]) to the computer-controlled partner
   whose character is args[0]. Nothing happens when no partner plays that character. Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_give_partner_item(s16 *args) {
    s8 who = args[0];
    s16 arg = args[4];
    s16 count = args[6];
    DrawObjFull *obj = NULL;
    ItemSlot *item;
    s32 i;
    s16 id = args[2];

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who > 7) {
        return 0;
    }
    for (i = 0; i < gCharacterCount; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->active != 0 && who == p->character) {
            obj = p;
            break;
        }
    }
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(i, id, arg);
    if (item == NULL) {
        return 0;
    }
    func_00836C40(obj, item->index, count);
    return 0;
}
