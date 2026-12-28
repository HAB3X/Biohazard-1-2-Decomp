/* FILE 1 ONLY | game > items > item actions > char_swap_item_with_player_f1.c */
/* Swapping an item with another player, or with the room, in File 1. File 2's copy is
   char_swap_item_with_player_f2.c. */

#include "char_swap_item_with_player_f1.h"

/* Swaps an item between two characters, or with the room (owner 0): tells the game who holds which now, tidies both
   bags, counts the swap for the results and shows the words. mode 0: our player takes, 1: another player does. Returns
   0 when it cannot be done, -1 when it is not ours to do.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_SwapItemWithPlayer(DrawObjFull *o, u8 mode, s32 owner, s32 item, s32 other) {
    DrawObjFull *to;
    DrawObjFull *from;
    u8 given;
    u8 taken;
    s32 r;
    s32 *status;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (o->kind != gGame.playerNo) {
            return -1;
        }
        from = &gPlayers[(u8)owner - 1];
        to = o;
        given = item;
        taken = other;
        break;
    case 1:
        if (o->kind == gGame.playerNo) {
            return -1;
        }
        to = &gPlayers[(u8)owner - 1];
        from = o;
        taken = item;
        given = other;
        break;
    }
    if (o->handItem == (u8)other) {
        o->handItem = 0;
        o->weaponKind = 0;
    }
    ItemSlot_PutAway(other);
    r = (s8)ItemSlot_SwapContents(item, other);
    switch (r) {
    case 1:
        if (owner != 0) {
            if (is_session_up()) {
                if (*(s32 *)(D_00476890 + (u8)owner * 0x10E0) & OUT_OF_GAME) {
                    ItemSlot_Release(item, (u8)owner - 1);
                } else {
                    ItemSlot_Reserve(item, (u8)owner - 1);
                }
                ItemSlot_Reserve(other, o->kind);
                if (is_session_offline() == 1) {
                    ItemSlot_Release(item, 0xFF);
                    ItemSlot_Release(other, 0xFF);
                }
            }
            status = (s32 *)(D_00476890 + (u8)owner * 0x10E0);
            if (*status & OUT_OF_GAME) {
                Item_RegroupBankList((u8)owner - 1);
            } else {
                o->motionKind = 0x3E;
                Char_TidyItems(&gPlayers[(u8)owner - 1]);
            }
            Char_TidyItems(o);
            show_local_player_obtained_item_text(gRoomItemId[(u8)other][0], o->kind);
            if (is_locally_controlled_actor(to) == 1 && !(*status & OUT_OF_GAME)) {
                gItemsTakenCount[0]++;
                Log_EventRecordWithValues(0xA, gRoomItemId[given][0], from->character);
                gItemsGivenCount[0]++;
                Log_EventRecordWithValues(0xB, gRoomItemId[taken][0], from->character);
            }
        }
        break;
    case 0:
    case 2:
        clear_answer_and_send_item_message(o, 2, item);
        return 0;
    }
    if (mode == 1) {
        return r;
    }
    o->itemEvents |= 4;
    o->itemA = item;
    o->itemB = other;
    o->itemHolder = owner;
    return r;
}
