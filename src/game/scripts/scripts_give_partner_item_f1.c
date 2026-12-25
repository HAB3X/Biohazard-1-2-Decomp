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

/* Room script op: gives a new item to the computer-controlled partner in player place args->player: you see it in
   the partner's items. The op's numbers are the player, the item's id, how many it holds (such as the rounds in a
   gun; ItemSlot_NewOwned takes it), and one more number the partner's take-item code gets (Partner_TakeItem, which
   makes room and adds the item; what that number does there is not checked yet). Nothing happens for a player who
   is not a partner, or when no new item can be made. Returns 0 (the script goes on).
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

/* Room script op: as script_op_give_slot_partner_item above, but picks the partner by the character it plays (the
   op's first number, 0 to 7): the item id, how many it holds, and the number for Partner_TakeItem are the op's
   second, third and fourth numbers. (This function reads the op in half-size steps, so the code calls them args[2],
   args[4] and args[6].) Nothing happens when no partner plays that character. Returns 0 (the script goes on).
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
