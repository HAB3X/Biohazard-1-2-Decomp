// cc: ee-gcc2.9-991111-01 -O2 -G0 -DASM_ROOT="asm/" -DVERSION_RAIDOU1
/* From Raidou's decomp (raidou-decomp, used with the author's permission): src/shared/sdk/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "raidou/common.h"
#include "raidou/newlib_stat.h"
#include "raidou/sdk_libgcc.h"
#include "raidou/ps2asm.h"
#include "raidou/sif_rpc.h"
#include "raidou/sdk_libc.h"
#include "raidou/sdk_libkernl.h"

sifRpcServerData_t *sceSifGetNextRequest(sifRpcDataQueue_t *queue);

void sceSifExecRequest(sifRpcServerData_t *server);

extern void sceSifExecRequest(sifRpcServerData_t *request);

sifRpcServerData_t *sceSifGetNextRequest(sifRpcDataQueue_t *queue);

void sceSifExecRequest(sifRpcServerData_t *server);

// src: RAIDOU src/shared/sdk/libkernl/sifrpc.c sceSifRpcLoop
void sceSifRpcLoop(sifRpcDataQueue_t *queue)  {
    sifRpcServerData_t *request;

    for (;;) {
        while ((request = sceSifGetNextRequest(queue)) != NULL) {
            sceSifExecRequest(request);
        }
        SleepThread();
    }
}
