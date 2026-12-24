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

/* func_006E71D0: a small job that takes an item away from a player and marks an event as having happened (for
   example, a key used on a door: the key goes and the door counts as unlocked). In: job, the job's notes: which
   player, which item, and the number of the event flag to set. The job then ends. The name is its address.
   Games: File 2 only.
   Versions: Japanese. */
void func_006E71D0(ItemJob *job) {
    u32 id;

    Char_ConsumeItemById(&gPlayers[job->player], job->item);
    id = job->flagBit;
    gWorldState.flags[id >> 5] |= 1 << (id & 0x1F);
    Job_Clear(job);
}
