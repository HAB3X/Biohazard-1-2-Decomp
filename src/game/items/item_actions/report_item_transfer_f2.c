/* FILE 2 ONLY | game > items > item actions > report_item_transfer_f2.c */
/* Counts an acquisition for statistics: when the owner is not in the excluded states, the local machine reports the
   item taken from it and the item given to the actor. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "report_item_transfer_f2_decls.h"

/* Counts an acquisition for statistics: when the owner is not in the excluded states, the local machine reports the
   item taken from it and the item given to the actor.
   File 2 player records are 0x1100 bytes, it tests other status bits, and logs full character codes.
   File 2 only. */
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
