// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/sony/sif.h"
#include "dw4/support/eekernel.h"
#include "dw4/support/eekernel_gp.h"
#include "dw4/sony/libkernl.h"

void _request_end(sceSifRpcRendPkt *rend, sceSifRpcState *state);

void _sceRpcFreePacket(sceSifRpcPktHeader *packet);

/* The IOP's reply to a bind, call or other-data request. */
// src: DW4 src/sony/libkernl/sifrpc.c _request_end
void _request_end(sceSifRpcRendPkt *rend, sceSifRpcState *state)  {
    sceSifClientData *client;
    void *gp;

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
    case 0x8000000b: /* matching construct: case sweep — an empty third case orders the switch compares */
        break;
    }
    client = (sceSifClientData *)rend->client;
    if (client->rpcd.tid >= 0) {
        iSignalSema(client->rpcd.tid);
    }
    _sceRpcFreePacket(client->rpcd.paddr);
    client->rpcd.paddr = 0;
}
