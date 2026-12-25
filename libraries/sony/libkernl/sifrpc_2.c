// cc: ee-gcc2.9-991111-01 -O2 -G0 -DASM_ROOT="asm/"
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_2.c */
/* From Raidou's decomp (raidou-decomp, used with the author's permission): src/shared/sdk/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/common_10.h"
#include "sdk/libkernl/newlib_stat.h"
#include "libgcc/sdk_libgcc_2.h"
#include "libgcc/ps2asm_2.h"
#include "sdk/libkernl/sif_rpc_2.h"
#include "libgcc/sdk_libc.h"
#include "libgcc/sdk_libkernl_2.h"

sifRpcServerData_t *sceSifGetNextRequest(sifRpcDataQueue_t *queue);

void sceSifExecRequest(sifRpcServerData_t *server);

extern void sceSifExecRequest(sifRpcServerData_t *request);

sifRpcServerData_t *sceSifGetNextRequest(sifRpcDataQueue_t *queue);

void sceSifExecRequest(sifRpcServerData_t *server);

/* The whole life of a service's job: carry out every waiting request from the second processor, then sleep until the
   next one arrives. It never returns. In: `queue`, the service's waiting line.
   The film library's server (dtx_svr_proc) and the network settings' callback job run it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: RAIDOU src/shared/sdk/libkernl/sifrpc.c sceSifRpcLoop
void sceSifRpcLoop(sifRpcDataQueue_t *queue)  {
    sifRpcServerData_t *request;

    for (;;) {
        /* Carry out requests until the line is empty. */
        while ((request = sceSifGetNextRequest(queue)) != NULL) {
            sceSifExecRequest(request);
        }
        /* Sleep. _request_call wakes this job when a request arrives. */
        SleepThread();
    }
}
