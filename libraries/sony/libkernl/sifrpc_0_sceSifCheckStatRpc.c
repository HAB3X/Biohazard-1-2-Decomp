// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifCheckStatRpc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

/* Says whether a request to the second processor is still waiting for its answer. The game asks this each frame while
   a no-wait request is out, so the screen keeps moving.
   In: `rpcd`, the request's record. Out: 1 while waiting, 0 when answered (or never sent).
   The disc library (sceCdSync), the sound library (Ave_SifCallRpcEnd), the controller library (sceDbcSendData2) and the
   network settings (sceNetcnfifSetup) call it.
   Name: Sony's, from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifCheckStatRpc
int sceSifCheckStatRpc(sceSifRpcData *rpcd)  {
    sceSifRpcPktHeader *packet = rpcd->paddr;

    /* Still waiting only if its message exists, still carries this request's serial number, and is still marked in
       use. */
    if (packet == 0 || rpcd->pid != packet->rpc_id || !(packet->rec_id & SIF_RPC_PKT_USED)) {
        return 0;
    }
    return 1;
}
