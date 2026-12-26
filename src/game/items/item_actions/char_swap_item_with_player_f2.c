// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > item actions > char_swap_item_with_player_f2.c */
/* How File 2's players swap an item. */

#include "common.h"
#include "char_swap_item_with_player_f2.h"

/* Swaps an item with another player's, tells the game who holds which now, tidies both bags, and shows the words.
   Returns 0 when it cannot be done, -1 when it is not ours to do.
   File 2 only. */
s8 Char_SwapItemWithPlayer(SwappingPlayer *o, u8 mode, s32 who, s32 a, s32 b) {
    SwappingPlayer *one;
    SwappingPlayer *other;
    u8 oneItem;
    u8 otherItem;
    s8 r;
    s32 *st;

    if (o->type != 0) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (o->kind != gGamePlayerNo[0]) {
            return -1;
        }
        one = o;
        other = &gPlayers[(u8)who - 1];
        oneItem = a;
        otherItem = b;
        break;
    case 1:
        if (o->kind == gGamePlayerNo[0]) {
            return -1;
        }
        one = &gPlayers[(u8)who - 1];
        other = o;
        otherItem = a;
        oneItem = b;
        break;
    }
    if (o->inHand == (u8)b) {
        o->inHand = 0;
        o->weapon = 0;
    }
    ItemSlot_PutAway(b);
    r = ItemSlot_SwapContents(a, b);
    switch (r) {
    case 1:
        if (who == 0) {
            break;
        }
        if (is_session_up() != 0) {
            if (D_00476890[(u8)who].status & 0x3F0) {
                ItemSlot_Release(a, 0xFF);
            } else {
                reserve_item_slot_for_player(a, (u8)((u8)who - 1));
            }
            reserve_item_slot_for_player(b, o->kind);
            if (is_session_offline() == 1) {
                ItemSlot_Release(a, 0xFF);
                ItemSlot_Release(b, 0xFF);
            }
        }
        st = &D_00476890[(u8)who].status;
        if (*st & 0x3F0) {
            Item_RegroupBankList((u8)who - 1);
        } else {
            o->motionKind = 0x3E;
            Char_TidyItems(&gPlayers[(u8)who - 1]);
        }
        Char_TidyItems(o);
        show_local_player_obtained_item_text(gRoomItemId[(u8)b][0], o->kind);
        if (is_locally_controlled_actor(one) == 1 && !(*st & 0x3F0)) {
            D_0038AE0E[0]++;
            Log_EventRecordWithValues(10, gRoomItemId[oneItem][0],
                                      ((other->character & 0xF) << 12) | (other->npcModel & 0xFFF));
            D_0038AE10[0]++;
            Log_EventRecordWithValues(11, gRoomItemId[otherItem][0],
                                      ((other->character & 0xF) << 12) | (other->npcModel & 0xFFF));
        }
        break;
    case 0:
    case 2:
        clear_answer_and_send_item_message(o, 2, a);
        return 0;
    }
    if (mode == 1) {
        return r;
    }
    {
        o->told |= 4;
        o->swapA = a;
        o->swapB = b;
        o->swapWho = who;
    }
    return r;
}
