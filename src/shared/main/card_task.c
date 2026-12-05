/* Memory card tasks: polling both ports and deleting a save.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/card_task.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define CardTask_EndIfDone mc_act_return
#define CardTask_PollStep mc_act_check
#define Card_IsChanged McActNewChk
#define gCardTask D_00308D74

#include "mh2/common.h"
#include "mh2/syssettings.h"
#include "mh2/em.h"
#include "mh2/save.h"
#include "mh2/player.h"
#include "mh2/objhead.h"
#include "mh2/card.h"
#include "mh2/syssave.h"
#include "mh2/net_menu.h"
#include "mh2/scene.h"
#include "mh2/text.h"
#include "mh2/chat_phrases.h"
#include "mh2/libmc.h"
#pragma rodata on
#pragma rodata off

s32 Card_GetInfo(CardTask *task);

s32 Card_GetDirEntry(CardTask *task);

#pragma rodata on
#pragma rodata off

s32 Card_DeleteDir(CardTask *task);

void CardTask_EndIfDone(CardTask *task);

/* Polls Card_GetInfo on the current port and moves to the next port when it finishes. Never ends.
 */
// src: MH2 0x003DF6E0
// src: MH1 0x0027FF40
void CardTask_PollStep(CardTask *task) {
    if (Card_GetInfo(task) >= 0) {
        if (++task->port >= task->portCount) {
            task->port = 0;
        }
    }
}

/* A step nothing starts: gets the card's state, finds the task's entry and deletes it with
 * Card_DeleteDir. Result: CARD_OK, CARD_ERR_NO_CARD, CARD_ERR_UNFORMATTED, CARD_ERR_NO_FILE or
 * CARD_ERR_FAILED. */
// src: MH2 0x003E0370
void CardTask_DeleteSaveStep(CardTask *task) {
    switch (task->step) {
    case 0:
        switch (Card_GetInfo(task)) {
        case CARD_STATE_NONE:
            task->result = CARD_ERR_NO_CARD;
            break;
        case CARD_STATE_UNFORMATTED:
            task->result = CARD_ERR_UNFORMATTED;
            break;
        case CARD_STATE_SAME:
        case CARD_STATE_NEW:
            task->step++;
            break;
        }
        break;
    case 1:
        switch (Card_GetDirEntry(task)) {
        case CARD_ENTRY_FOUND:
            task->step++;
            break;
        case CARD_ENTRY_MISSING:
            task->step = 0;
            task->result = CARD_ERR_NO_FILE;
            break;
        case CARD_ENTRY_NO_CARD:
            task->step = 0;
            task->result = CARD_ERR_NO_CARD;
            break;
        case CARD_ENTRY_FAILED:
            task->step = 0;
            task->result = CARD_ERR_FAILED;
            break;
        }
        break;
    case 2:
        switch (Card_DeleteDir(task)) {
        case CARD_CALL_DONE:
            task->step = 0;
            task->result = CARD_OK;
            break;
        case CARD_CALL_FAILED:
            task->step = 0;
            task->result = CARD_ERR_FAILED;
            break;
        }
        break;
    }
    CardTask_EndIfDone(task);
}

/* Nonzero when the card in port i changed. */
// src: MH2 0x003E0720
// src: MH1 0x00280D30
s32 Card_IsChanged(s32 i) {
    return gCardTask.changed & (1 << i);
}
