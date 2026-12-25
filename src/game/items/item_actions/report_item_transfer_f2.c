/* FILE 2 ONLY | game > items > item actions > report_item_transfer_f2.c */
/* Items changing hands, File 2: counting it for the end-of-game record.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "report_item_transfer_f2_decls.h"

/* Notes in the game's record of the play that an item changed hands.

   When the game runs it: when a character receives an item (File 2's Item_PickUpFromRoom and Item_CombineRoomAndHeld,
   both still machine code).
   In: o, the character who gets the item; owner, the number (from 1) of the player it comes from, or 0 for none; item,
   the item's slot. Out: nothing.
   What it records depends on where the item came from:
   - from a player who is not down (none of the status marks 0x3F0, File 2's downed and similar states): if the
     receiver is played on this machine, "items given to me" goes up and file event 11 (0xB) is written; if the giver
     is played on this machine, "items taken from me" goes up and file event 10 (0xA) is written. Each event names the
     item and the other character;
   - from nobody: file event 32 (0x20, "picked up an item"), if the receiver is played on this machine.

   Name: worked out from what it does.
   How the games differ: File 2's character records are longer (4,352 bytes, 0x1100, against File 1's 4,320) and it
   tests status marks 0x3F0 where File 1 tests 0x5E4; the code writes each such number as a File 1 / File 2 pair.

   Games: File 2 only.
   Versions: Japanese. */
void Item_ReportTransferF2(DrawObjFull *o, s32 owner, s32 item) {
    s32 index;

    if (owner != 0) {
        index = (u8)owner;
        if (!(*(s32 *)(D_00476890 + index * VER(0x10E0, 0x1100)) & VER(0x5E4, 0x3F0))) {
            if (is_locally_controlled_actor(o) == 1) {
                gItemsGivenCount[0]++;
                /* File 2 logs the owner's full character code */
                Log_EventRecordWithValues(0xB, gRoomItemId[(u8)item * 30],
                    (u16)(((D_00476888[index * 0x1100] & 0xF) << 12) | (*(u16 *)(D_0047B7F8
                        + index * 0x1100) & 0xFFF)));
            }
            if (is_locally_controlled_actor((DrawObjFull *)(gPlayers + (index - 1) * VER(0x10E0, 0x1100))) == 1) {
                gItemsTakenCount[0]++;
                Log_EventRecordWithValues(0xA, gRoomItemId[(u8)item * 30],
                    (u16)(((o->character & 0xF) << 12) | (o->npcModel & 0xFFF)));
            }
        }
    } else if (is_locally_controlled_actor(o) == 1) {
        Log_EventRecordWithValues(0x20, gRoomItemId[(u8)item * 30], 0);
    }
}
