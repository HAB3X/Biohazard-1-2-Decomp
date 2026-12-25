// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__request_end.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

void _request_end(sceSifRpcRendPkt *rend, sceSifRpcState *state);

void _sceRpcFreePacket(sceSifRpcPktHeader *packet);

/* Runs when the second processor's answer to one of the game's requests arrives. This is the moment a disc read, a
   sound command or a controller read is known to be finished.
   In: `rend`, the answer message; `state`, the link's record.
   sceSifInitRpc registers it; the link calls it when that message arrives.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c _request_end
void _request_end(sceSifRpcRendPkt *rend, sceSifRpcState *state)  {
    sceSifClientData *client;
    void *gp;

    /* Step 1. What was answered? A request to a service: call the "finished" function the asker gave, if any, with its
       data place (the value its part of the program needs to find its own data) in place. A connect: store the
       service's details for the asker. A data fetch: nothing more to do. */
    switch (rend->cid) {
    case SIF_CMD_RPC_CALL:
        client = (sceSifClientData *)rend->client;
        if (client->func) {
            gp = SetGp(client->gp);
            client->func(client->para);
            SetGp(gp);
        }
        break;
    case SIF_CMD_RPC_BIND:
        client = (sceSifClientData *)rend->client;
        client->serve = rend->req.bind.serve;
        client->buff = rend->req.bind.buff;
        break;
    case 0x8000000b: /* a data fetch: nothing to do (code note: this empty case keeps the original's order of tests) */
        break;
    }
    /* Step 2. If the asker is asleep waiting for this answer, wake it. */
    client = (sceSifClientData *)rend->client;
    if (client->rpcd.tid >= 0) {
        iSignalSema(client->rpcd.tid);
    }
    /* Step 3. Free the request's message for reuse. */
    _sceRpcFreePacket(client->rpcd.paddr);
    client->rpcd.paddr = 0;
}
