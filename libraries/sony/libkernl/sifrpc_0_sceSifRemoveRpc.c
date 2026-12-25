// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifRemoveRpc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

/* Withdraws a service the main processor offered. In: `serve`, the service; `queue`, its waiting line. Out: the list
   entry that was found (0 when the service was not on the list).
   The network settings call it when they close their callback job (sce_delete_callback_thread).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifRemoveRpc
sceSifServeData *sceSifRemoveRpc(sceSifServeData *serve, sceSifQueueData *queue)  {
    sceSifServeData *s;

    DIntr();
    /* If it is first on the list, the list now starts after it. Otherwise find the entry before it and link past it. */
    s = queue->link;
    if (s == serve) {
        queue->link = s->link;
    } else {
        while (s != 0) {
            if (s->link == serve) {
                s->link = serve->link;
                break;
            }
            s = s->link;
        }
    }
    EIntr();
    return s;
}
