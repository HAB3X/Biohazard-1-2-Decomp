// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__sceRpcGetPacket.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

typedef struct {
    sceSifRpcPktHeader rpch;
    union {
        sceSifRpcBindReq bind;
        sceSifRpcCallReq call;
        sceSifRpcOtherDataReq rdata;
        char body[SIF_CMD_PACKET_SIZE - sizeof(sceSifRpcPktHeader)];
    } req;
} sceSifRpcPacket;

/* Finds a free request message for a new request to the second processor and gives it a serial number. In: `state`,
   the link's record. Out: the message, or 0 when every one is in use.
   sceSifBindRpc, sceSifCallRpc and sceSifGetOtherData call it for each new request.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c _sceRpcGetPacket
void *_sceRpcGetPacket(sceSifRpcState *state)  {
    sceSifRpcPacket *packet;
    int i;
    unsigned int pid;

    /* Step 1. Hold off interruptions and look through the messages for one not in use. */
    DIntr();
    packet = state->pkt_table;
    for (i = 0; i < state->pkt_table_len; i++, packet++) {
        if (!(packet->rpch.rec_id & SIF_RPC_PKT_USED)) {
            /* Step 2. Mark it used and remember which slot it is. */
            packet->rpch.rec_id = (i << 16) | SIF_RPC_PKT_CLIENT | SIF_RPC_PKT_USED;
            /* Step 3. Give it the next serial number. When the count reaches 1, the message still gets 1, but the count
               jumps on to 2, so the next message gets 3. */
            state->pid++;
            if (state->pid == 1) {
                state->pid++;
                pid = 1;
            } else {
                pid = state->pid;
            }
            /* Step 4. Allow interruptions again and hand it over. */
            packet->rpch.pkt_addr = packet;
            packet->rpch.rpc_id = pid;
            EIntr();
            return packet;
        }
    }
    /* None free: allow interruptions again and say so. */
    EIntr();
    return 0;
}
