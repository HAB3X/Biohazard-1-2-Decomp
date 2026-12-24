// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifSetRpcQueue.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _data_table D_0023EEC0
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

extern sceSifRpcState _data_table;

/* Sets up an empty waiting line for requests from the second processor and adds it to the link's list of lines.
   In: `queue`, the line; `key`, the job to wake when a request arrives.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifSetRpcQueue
void sceSifSetRpcQueue(sceSifQueueData *queue, int key)  {
    sceSifQueueData *last;

    DIntr();
    /* Step 1. Empty the line. Interruptions are off meanwhile. */
    queue->key = key;
    queue->active = 0;
    queue->link = 0;
    queue->start = 0;
    queue->end = 0;
    queue->next = 0;
    /* Step 2. Add it to the end of the list of lines. */
    if (_data_table.active_queue == 0) {
        _data_table.active_queue = queue;
    } else {
        last = _data_table.active_queue;
        while (last->next != 0) {
            last = last->next;
        }
        last->next = queue;
    }
    EIntr();
}
