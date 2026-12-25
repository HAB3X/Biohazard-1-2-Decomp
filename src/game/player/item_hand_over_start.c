// cc: mwcps2-3.0.3-020716 -O4 -str readonly
/* BOTH GAMES | game > player > item_hand_over_start.c */
/* Starting a character's item-handing pose. On its own because it is built at another optimisation level (-O4) than
   the player files around it, and because it declares ItemSlot_PutAway with an s32 slot, as the game's code was built.
   Games: Both games.
   Versions: Japanese.
   Includes enemy code matched by zm2283145. */

#include "common.h"
#include "script.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "item_hand_over_start_decls.h"

/* Starts the "use item" pose (action 1, step 0x24, motion kind 0x15) with the room item in slot: the character puts the
   item away first if it holds it, and the server gets the notice (kind 2, clear_answer_and_send_item_message). A
   partner uses it when it hands an item to player 0 (helping_the_player.c).
   Out: 1 when the slot is empty or the character cannot use an item now (Char_ItemActionBlocked), else 0.
   Name: worked out from what it does.
   Code note (match): the slot is compared as (u8)slot after the hand item, and ItemSlot_PutAway and
   clear_answer_and_send_item_message are declared with s32 numbers (item_hand_over_start_decls.h), as the game's
   code was built; with the u8 forms of the other headers it is 2 words off.

   Games: Both games.
   Versions: Japanese. */
s32 admit_item_action_24_and_put_away_hand(DrawObjFull *o, s32 slot) {
    /* Nothing there, or the character cannot use an item now. */
    if (gRoomItems[(u8)slot].active == 0) {
        return 1;
    }
    if (Char_ItemActionBlocked(o, 6)) {
        return 1;
    }
    /* Put the item away if it is the one in hand, then start the pose and tell the server. */
    o->useItem = slot;
    if (o->handItem == (u8)slot) {
        ItemSlot_PutAway(slot);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    o->motionKind = 0x15; /* what others see it doing: number 0x15 (not named yet) */
    o->act[0] = 1;
    o->act[1] = 0x24;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    clear_answer_and_send_item_message(o, 2, slot);
    return 0;
}
