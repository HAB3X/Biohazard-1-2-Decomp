// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define _data_table D_0023EEC0
#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"

extern sceSifRpcState _data_table;

sceSifRpcRendPkt *_sceRpcGetFPacket(sceSifRpcState *state);

sceSifRpcRendPkt *_sceRpcGetFPacket2(sceSifRpcState *state, int index);

/* Carries out one request the second processor has made of the main processor, and sends the answer back. Example: the
   network settings driver asks the main processor to read a memory card file for it.
   In: `serve`, the request and the service it is for.
   sceSifRpcLoop calls it for each waiting request.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifExecRequest
void sceSifExecRequest(sceSifServeData *serve)  {
    sceSifDmaData dmat[2];
    int size = 0;
    void *rec;
    sceSifRpcRendPkt *rend;
    int n;
    int delay;
    unsigned int id;

    /* Step 1. Call the service's function. If it returns an answer, note how many bytes go back. */
    rec = serve->func(serve->fno, serve->buff, serve->size);
    if (rec) {
        size = serve->rsize;
    }
    /* Step 2. Write the request's data and the answer out of the processor's fast copy, so the link sends the latest
       values. */
    if (serve->size > 0) {
        sceSifWriteBackDCache(serve->buff, serve->size);
    }
    if (size > 0) {
        sceSifWriteBackDCache(rec, size);
    }
    /* Step 3. Pick a reply message: the one reserved for this caller, or the next spare one. Interruptions are off
       while picking. */
    DIntr();
    if (serve->rid & SIF_RPC_PKT_CLIENT) {
        rend = _sceRpcGetFPacket2(&_data_table, serve->rid >> 16);
    } else {
        rend = _sceRpcGetFPacket(&_data_table);
    }
    EIntr();
    /* Step 4. Address the reply to the caller. */
    rend->cid = SIF_CMD_RPC_CALL;
    rend->client = (unsigned int)serve->client;
    /* Step 5. If the caller asked for the "end" kind of reply, send it with the answer, trying until the link accepts
       it, and finish. */
    if (serve->rmode) {
        while (!sceSifSendCmd(SIF_CMD_RPC_END, rend, SIF_CMD_PACKET_SIZE, rec, (void *)serve->receive, size)) {
        }
        return;
    }
    /* Step 6. Otherwise build a list: the answer (if any), then the reply message. */
    rend->rpc_id = 0;
    rend->rec_id = 0;
    n = 0;
    if (size > 0) {
        n = 1;
        dmat[0].data = (unsigned int)rec;
        dmat[0].addr = serve->receive;
        dmat[0].size = size;
        dmat[0].mode = 0;
    }
    dmat[n].data = (unsigned int)rend;
    dmat[n].addr = serve->paddr;
    dmat[n].size = SIF_CMD_PACKET_SIZE;
    dmat[n].mode = 0;
    n++;
    /* Step 7. Hand the list to the link. If the link is full, pause (count down from 1,048,576 doing nothing) and try
       again. */
    do {
        id = sceSifSetDma(dmat, n);
        if (!id) {
            delay = 0x100000;
            while (delay--) {
            }
        }
    } while (!id);
}
