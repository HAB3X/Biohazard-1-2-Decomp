// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > items > actor_enter_item_step_f2.c */
/* What File 2 loads for the characters of a message. */

#include "common.h"
#include "actor_enter_item_step_f2.h"

/* Loads the moves of a set of messages: up to fifteen, each with its kind and what it does.
   File 2 only. */
void MsgSet_LoadMoves(s32 n) {
    MessageMove *rec = gMsgWork.src[n].recs;
    s32 i;
    s32 *count;
    MoveSlotFar *slot;

    gMsgWork.slot[n].count = 0;
    if (rec->id != 0xFFFF) {
        slot = (MoveSlotFar *)((u8 *)&gMsgWork + n * sizeof(MoveSlot));
        count = &slot->count;
        for (i = 0; i < 15; i++) {
            if (rec->id == 0xFFFF) {
                break;
            }
            ++*count;
            slot->kind[i] = rec->kind;
            slot->what[i] = rec->what;
            rec++;
        }
    }
}
