// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifRegisterRpc.c */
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

/* Offers a service on the main processor that drivers on the second processor can call.
   In: `serve`, the service's record; `command`, its number; `func`, `buff`, the function that does the work and its
   work area; `cfunc`, `cbuff`, the same for cancelling; `queue`, the waiting line it uses.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifRegisterRpc
void sceSifRegisterRpc(sceSifServeData *serve, unsigned int command, sceSifRpcFunc func, void *buff,
                       sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *queue)  {
    sceSifServeData *last;

    /* Step 1. Fill in the record. Interruptions are off meanwhile. */
    DIntr();
    serve->next = 0;
    serve->link = 0;
    serve->command = command;
    serve->func = func;
    serve->buff = buff;
    serve->cfunc = cfunc;
    serve->cbuff = cbuff;
    serve->base = queue;
    /* Step 2. Add it to the end of the line's list of services. */
    if (queue->link == 0) {
        queue->link = serve;
    } else {
        for (last = queue->link; last->link != 0; last = last->link) {
        }
        last->link = serve;
    }
    EIntr();
}
