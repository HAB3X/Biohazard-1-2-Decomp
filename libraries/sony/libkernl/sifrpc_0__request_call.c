// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__request_call.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define iWakeupThread interrupt_wakeup_thread_or_defer_current_thread_candidate
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

void _request_call(sceSifRpcCallPkt *call);

/* Runs when the second processor sends a request to a service on the main processor. Puts the request in the service's
   waiting line and wakes the job that serves it. sceSifExecRequest carries it out later.
   In: `call`, the message.
   sceSifInitRpc registers it; the link calls it when that message arrives.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c _request_call
void _request_call(sceSifRpcCallPkt *call)  {
    sceSifServeData *serve = call->req.serve;
    sceSifQueueData *queue = serve->base;

    /* Step 1. Add the service to the end of its waiting line. */
    if (queue->start == 0) {
        queue->start = serve;
    } else {
        ((sceSifServeData *)queue->end)->next = serve;
    }
    queue->end = serve;
    /* Step 2. Copy the request's details from the message: who asked, which function, the data sizes, where the answer
       goes. */
    serve->paddr = (unsigned int)call->rpch.pkt_addr;
    serve->client = call->req.client;
    serve->fno = call->req.fno;
    serve->size = call->req.ssize;
    serve->receive = call->req.receive;
    serve->rsize = call->req.rsize;
    serve->rmode = call->req.rmode;
    serve->rid = call->rpch.rec_id;
    /* Step 3. If the serving job is asleep, wake it. */
    if (queue->key >= 0 && queue->active == 0) {
        iWakeupThread(queue->key);
    }
}
