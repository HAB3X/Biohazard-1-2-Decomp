/* FILE 2 ONLY | online > game session > keeping players in step > item_remove_message_f2.c */
/* GAME.BIN, File 2: the network messages of the actors, both ways, and a few effect jobs.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "game_setup.h"
#include "item_remove_message_f2_decls.h"

/* A job that removes an item: the flag bit number at 0x60, the item at 0x68 and the player at 0x100. */
typedef struct {
    u8 pad00[0x60];
    u32 flagBit; /* 0x60 */
    u8 pad64[4];
    u16 item; /* 0x68 */
    u8 pad6A[0x100 - 0x6A];
    u8 player; /* 0x100 */
} ItemJob;
void Job_Clear(void *j);

/* ItemJob_TakeItemAndSetFlag: a small job (one of the game's short tasks, run once and then cleared) that takes an item
   away from a player and switches on one of the level's event marks (gWorldState.flags, a long row of on/off marks, 32
   to each number). In: job, the job's notes: which player, which item, and the number of the mark. The job then ends.
   It is one entry of File 2's table of in-game jobs (game_extra_tables_f2.c); which event starts it is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ItemJob_TakeItemAndSetFlag(ItemJob *job) {
    u32 id;

    Char_ConsumeItemById(&gPlayers[job->player], job->item);
    /* Mark number id: it sits in number id / 32 of the row, as mark id % 32 (the remainder) of that number's 32. */
    id = job->flagBit;
    gWorldState.flags[id >> 5] |= 1 << (id & 0x1F);
    Job_Clear(job);
}
