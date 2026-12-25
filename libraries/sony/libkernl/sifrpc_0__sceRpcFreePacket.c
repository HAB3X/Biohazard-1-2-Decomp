// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__sceRpcFreePacket.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

/* Marks a request message as free for reuse once its answer has arrived. In: `packet`, the message.
   _request_end calls it when an answer arrives; sceSifBindRpc and sceSifGetOtherData call it when a request could not
   be sent.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c _sceRpcFreePacket
void _sceRpcFreePacket(sceSifRpcPktHeader *packet)  {
    packet->rpc_id = 0;
    packet->rec_id &= ~SIF_RPC_PKT_USED;
}
