/* FILE 2 ONLY | offline mode > item_request_f2.c */
/* File 2's single player answering a request about an item or a room object (src/offline_mode/README.md has the other
   half). Another console, or this one through the host sync (sync_host_sub in single.c, with x 0), sends a record: a
   kind (include/offline_item_request.h), the item, the room the sender is in. The handler below does what the kind
   asks (reserve or release the item, claim or clear a room object's secondary direction, count it up or down) and,
   for a request that can be refused, sends the sender the answer: ITEM_REQUEST_TAKEN or ITEM_REQUEST_REFUSED. File 1
   does the same in single.c, and the online code has its own twin in src/online/game_session/aq_msg.c.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "offline_item_request.h"
#include "game_items_decls.h"
#include "offline_mode_decls.h"
#include "gamedecl.h"

#define AQPLAYER_SIZE 4352      /* File 2's player record */

extern u8 D_47BF12[][AQPLAYER_SIZE];    /* each player's room byte */

/* declared without arguments on purpose: its arguments (to, answer, request) then pass as they are, not narrowed */

/* func_00821D60: answers a player's request to take or use something in a room.

   Two players must not both pick up the same item. So before a player takes an item, their console asks the console
   in charge of the room, and waits for yes or no. This is the answering side. In: d, the request (its kind, the
   item, the room the asker is in); idx, which player asked; x, 0 for no room check (offline), not 0 to allow a yes
   only when the request is for the room this console's player is in and that player is the room's first owner
   (func_00821C30, the first-owner test, says so). Even with x 0, the checks below can still say no.
   By the request's kind:
     reserve        yes if no one else has reserved the item; the item is then reserved for the asker
     release        the reservation is dropped; no answer is sent
     claim direction   yes when the room object's second hold (a hold that names a direction; what the game uses
                       it for is not known yet) is free (func_68B700 claims it)
     clear direction   that hold is dropped (func_68B880); the answer is always yes
     count up       yes when the object's counter is below the most it holds (func_68AAE0); the count then goes up
                    (func_68AA40)
     count down     the count goes down (func_68AA90); no answer is sent
   The answer sent back is ITEM_REQUEST_TAKEN or ITEM_REQUEST_REFUSED. The function's name is its address.
   Called when another player's item request arrives during an online game (sync_host_sub).

   Games: File 2 only.
   Versions: Japanese. */
/* Code note: the request is read through a cast at each use, as the original does it.
   Games: File 2 only.
   Versions: Japanese. */
void func_00821D60(u8 *d, s32 idx, s32 x) {
    s32 kind = ((ItemRequestMsg *)d)->kind;
    s32 mayGrant;
    s32 item = ((ItemRequestMsg *)d)->item;
    s32 room = ((ItemRequestMsg *)d)->room;
    s32 arg = ((ItemRequestMsg *)d)->arg;
    s32 answer;

    if (x != 0) {
        if ((u8)room == D_47BF12[gGamePlayerNo[0]][0]) {
            mayGrant = func_00821C30(gGamePlayerNo[0]);
        } else {
            mayGrant = 0;
        }
    } else {
        mayGrant = 1;
    }
    switch (kind) {
    case ITEM_REQUEST_NONE:
        break;
    case ITEM_REQUEST_RESERVE:
        answer = ITEM_REQUEST_REFUSED;
        if (ItemSlot_IsReservedByOther(item, idx) == 0) {
            if (mayGrant) {
                ItemSlot_Reserve(item, idx);
                answer = ITEM_REQUEST_TAKEN;
            }
        }
        send_item_request_reply(idx, answer, arg);
        break;
    case ITEM_REQUEST_RELEASE:
        ItemSlot_Release(item, idx);
        break;
    case ITEM_REQUEST_CLAIM_DIRECTION: {
        u16 n = ((ItemRequestMsg *)d)->countHigh << 8;
        s32 res = ITEM_REQUEST_REFUSED;

        if (mayGrant && func_68B700(item, n, idx) != 0) {
            res = ITEM_REQUEST_TAKEN;
        }
        send_item_request_reply(idx, res, arg);
        break;
    }
    case ITEM_REQUEST_CLEAR_DIRECTION:
        func_68B880(item, idx);
        send_item_request_reply(idx, ITEM_REQUEST_TAKEN, arg);
        break;
    case ITEM_REQUEST_COUNT_UP:
        answer = ITEM_REQUEST_REFUSED;
        if (func_68AAE0(item, idx) != 0) {
            if (mayGrant) {
                func_68AA40(item, idx);
                answer = ITEM_REQUEST_TAKEN;
            }
        }
        send_item_request_reply(idx, answer, arg);
        break;
    case ITEM_REQUEST_COUNT_DOWN:
        func_68AA90(item, idx);
        break;
    }
}
