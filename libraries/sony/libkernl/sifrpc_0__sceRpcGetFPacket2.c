// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__sceRpcGetFPacket2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

sceSifRpcRendPkt *_sceRpcGetFPacket(sceSifRpcState *state);

/* Picks the reply message reserved for one asker, or the next spare one when the number is out of range. In: `state`,
   the link's record; `index`, the asker's number. Out: the message.
   sceSifExecRequest and _request_rdata call it to pick the message for their reply.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c _sceRpcGetFPacket2
sceSifRpcRendPkt *_sceRpcGetFPacket2(sceSifRpcState *state, int index)  {
    if (index < 0 || index >= state->client_table_len) {
        return _sceRpcGetFPacket(state);
    }
    return &state->client_table[index];
}
