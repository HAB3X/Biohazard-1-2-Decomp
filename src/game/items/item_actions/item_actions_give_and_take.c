/* BOTH GAMES | game > items > item actions > item_actions_give_and_take.c */
/* Taking an item from the room that another player had: the item comes to the taker and leaves the one who had it.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "caterpillar_init_f1.h"
#include "gamedecl.h"
#include "game_items_item_actions_decls.h"
#include "enums/actor_type.h"

/* The status marks of a downed player (and similar states): a holder in one of them is not asked to give the item
   up; the item comes off the list of items it left behind instead. */
#ifdef VERSION_F2
#define HELD_APART 0x3F0
#define report_item_transfer Item_ReportTransferF2     /* File 2's twin, unnamed there */
#else
#define HELD_APART 0x5E4
#endif

extern u16 gRoomItemId[][30];    /* a room item's id first */

s8 ItemSlot_PickUp(s32 i, u16 who);
void Item_RemoveFromBankList(s8, s32);
void Char_LetGoOfItem(DrawObjFull *o, s32 slot);
void Char_TidyItems(DrawObjFull *o);
void report_item_transfer(DrawObjFull *o, s32 owner, s32 item);

/* Player o picks up the item in slot item. owner is the player (number + 1, 0: nobody) who had it.

   What the player sees: the item goes into the player's slots and the "got" message shows. If another player had it,
   it leaves them: from the list of items a downed player leaves behind (when the holder is down: the status marks
   named HELD_APART above), or out of their slots.
   In: mode 0: run on o's own machine only; mode 1: on the other machines only (copying what o's machine did). Out: 1
   when taken, 0 when the item could not be picked up, -1 when o is not a player or this machine skips it. Except in
   mode 1, o sets the note 1 ("picked up an item") in its item news (o->itemEvents), which its next update message
   carries to the others.

   How the games differ: the status bits for a downed holder differ (HELD_APART: 0x5E4 in File 1, 0x3F0 in File 2), and
   File 2 reports the move through its own copy of report_item_transfer.
   Runs when a pick-up goes into a free slot (Item_TakeConfirmed), and on the others' machines.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Item_PickUpFromRoom(DrawObjFull *o, u8 mode, s32 owner, s32 item) {
    if (o->type != ACTOR_TYPE_PLAYER) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (o->kind != gGamePlayerNo[0]) {
            return -1;
        }
        break;
    case 1:
        if (o->kind == gGamePlayerNo[0]) {
            return -1;
        }
        break;
    }
    switch (ItemSlot_PickUp(item, o->kind)) {
    case 0:
        return 0;
    case 1:
        if (owner != 0) {
            if (gPlayers[(u8)owner - 1].status & HELD_APART) {
                Item_RemoveFromBankList((u8)owner - 1, item);
                Item_RegroupBankList((u8)owner - 1);
            } else {
                DrawObjFull *p;

                o->motionKind = 0x3E; /* what others see it doing: motion 62 (0x3E), not named yet */
                p = &gPlayers[(u8)owner - 1];
                Char_LetGoOfItem(p, item);
                Char_TidyItems(p);
            }
        }
        show_local_player_obtained_item_text(gRoomItemId[(u8)item][0], o->kind);
        break;
    case 2:
        return 0;
    }
    report_item_transfer(o, owner, item);
    if (mode == 1) {
        return 1;
    }
    o->itemEvents |= 1;
    o->itemA = item;
    o->itemB = owner;
    return 1;
}
