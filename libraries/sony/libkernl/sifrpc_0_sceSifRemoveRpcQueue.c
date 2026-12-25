// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifRemoveRpcQueue.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _data_table D_0023EEC0
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

extern sceSifRpcState _data_table;

/* Removes a waiting line from the link's list of lines. In: `queue`, the line. Out: the list entry that was found (0
   when the line was not on the list).
   The network settings call it when they close their callback job (sce_delete_callback_thread).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifRemoveRpcQueue
sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *queue)  {
    sceSifQueueData *q;

    DIntr();
    /* If it is first on the list, the list now starts after it. Otherwise find the entry before it and link past it. */
    if ((q = _data_table.active_queue) == queue) {
        _data_table.active_queue = q->next;
    } else {
        while (q != 0) {
            if (q->next == queue) {
                q->next = queue->next;
                break;
            }
            q = q->next;
        }
    }
    EIntr();
    return q;
}
