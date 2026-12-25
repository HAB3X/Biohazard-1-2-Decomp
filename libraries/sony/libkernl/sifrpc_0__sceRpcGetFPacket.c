// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__sceRpcGetFPacket.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

/* Picks the next spare reply message. The spares are used in turn, round and round. In: `state`, the link's record.
   Out: the message.
   The link's reply senders call it: sceSifExecRequest, _request_bind, _request_rdata and _sceRpcGetFPacket2.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c _sceRpcGetFPacket
sceSifRpcRendPkt *_sceRpcGetFPacket(sceSifRpcState *state)  {
    sceSifRpcRendPkt *rend;

    state->rdata_table_idx %= state->rdata_table_len;
    rend = &state->rdata_table[state->rdata_table_idx];
    state->rdata_table_idx++;
    return rend;
}
