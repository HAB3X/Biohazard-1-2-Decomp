// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifGetNextRequest.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

/* Takes the next request out of a service's waiting line. The service's job calls it in a loop (see sceSifRpcLoop).
   In: `queue`, the waiting line. Out: the request, or 0 when the line is empty.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifGetNextRequest
sceSifServeData *sceSifGetNextRequest(sceSifQueueData *queue)  {
    sceSifServeData *serve;

    /* Interruptions are off while the line is changed, because requests are added from a signal handler. */
    DIntr();
    serve = queue->start;
    /* Empty: mark the line idle, so the next arrival wakes the job. Otherwise mark it busy and move the front on. */
    if (serve == 0) {
        queue->active = 0;
    } else {
        queue->active = 1;
        queue->start = serve->next;
    }
    EIntr();
    return serve;
}
