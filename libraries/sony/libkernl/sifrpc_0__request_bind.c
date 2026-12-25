// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0__request_bind.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/sif.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl/eekernel_gp.h"
#include "sdk/libkernl.h"
#define RETRY_CLOCK 0x800

void _request_bind(sceSifRpcBindPkt *bind, sceSifRpcState *state);

sceSifRpcRendPkt *_sceRpcGetFPacket(sceSifRpcState *state);

sceSifServeData *_search_svdata(unsigned int sid, sceSifRpcState *state);

int _alarm_bind(int id, int scheduled, int actual, void *arg);

/* Runs when the second processor asks to connect to a service the main processor offers. Replies with the service's
   details, or with "no such service".
   In: `bind`, the message; `state`, the link's record.
   sceSifInitRpc registers it; the link calls it when that message arrives.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c _request_bind
void _request_bind(sceSifRpcBindPkt *bind, sceSifRpcState *state)  {
    sceSifRpcRendPkt *rend;
    sceSifServeData *serve;

    /* Step 1. Take a spare reply message and address it to the asker. */
    rend = _sceRpcGetFPacket(state);
    rend->pkt_addr = (unsigned int)bind->rpch.pkt_addr;
    rend->client = (unsigned int)bind->req.client;
    rend->cid = SIF_CMD_RPC_BIND;
    /* Step 2. Look the service up by number and fill in the reply: the service and its work area, or zeros when it
       does not exist. */
    serve = _search_svdata(bind->req.sid, state);
    if (serve == 0) {
        rend->req.bind.serve = 0;
        rend->req.bind.buff = 0;
    } else {
        rend->req.bind.serve = serve;
        rend->req.bind.buff = serve->buff;
    }
    /* Step 3. Send the reply. If the link is full, set an alarm to try again shortly. */
    if (!isceSifSendCmd(SIF_CMD_RPC_END, rend, SIF_CMD_PACKET_SIZE, 0, 0, 0)) {
        iSetTimerAlarm(RETRY_CLOCK, _alarm_bind, rend);
    }
}
