/* BOTH GAMES | game > scripts > script_op_select_resource.c */
/* GAME.BIN: two room script ops that put an item the player carries in their hand.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "ver.h"
#include "caterpillar_init_f1.h"
#include "menus_character_select_decls.h"

extern s8 gCharacterCount;

/* Room script op: player args[0] takes in hand the item with id args[1] (at byte 4) when they carry it. Ids 400 to
   420 are looked up in the player's 32-place extra item list, the others in the four item places.
   Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2's extra ids end at 417.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SelectItemById(s8 *args) {
    s8 who = args[0];
    s16 id = *(s16 *)(args + 4);
    DrawObjFull *obj;
    u8 slot;
    s32 i;

    if (who < 0 || id < 0) {
        return 0;
    }
    if (who < gCharacterCount) {
        obj = &gPlayers[who];
        if (obj->active == 0) {
            return 0;
        }
        if (id >= 400 && id < VER(421, 418)) {
        for (i = 0; i < 32; i++) {
            slot = obj->extraItems[i];
            if (slot != 0 && id == gRoomItems[slot].itemId) {
                put_item_in_hand(obj, slot);
                break;
            }
        }
        } else {
        for (i = 0; i < 4; i++) {
            slot = obj->items[i];
            if (slot != 0 && id == gRoomItems[slot].itemId) {
                put_item_in_hand(obj, slot);
                break;
            }
        }
        }
    }
    return 0;
}

/* Room script op: every player of character args[0] takes in hand the item with id args[1] (at byte 4) when they carry
   it, looked up as Scr_SelectItemById does. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2's extra ids end at 417; File 1 stops at the first player with an extra item, File 2
   goes on to the next player.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SelectItemByType(s8 *args) {
    s8 who = args[0];
    s16 id = *(s16 *)(args + 4);
    s32 n;
    DrawObjFull *obj;
    u8 slot;
    s32 i;

    if (who < 0 || id < 0) {
        return 0;
    }
    obj = gPlayers;
    for (n = 0; n < gCharacterCount; n++, obj++) {
        if (obj->active == 0 || obj->character != who) {
            continue;
        }
        if (id >= 400 && id < VER(421, 418)) {
            for (i = 0; i < 32; i++) {
                slot = obj->extraItems[i];
                if (slot != 0 && id == gRoomItems[slot].itemId) {
                    put_item_in_hand(obj, slot);
#ifdef VERSION_F2
                    break;   /* File 2 goes on to the next player */
#else
                    return 0;
#endif
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                slot = obj->items[i];
                if (slot != 0 && id == gRoomItems[slot].itemId) {
                    put_item_in_hand(obj, slot);
                    break;
                }
            }
        }
    }
    return 0;
}
