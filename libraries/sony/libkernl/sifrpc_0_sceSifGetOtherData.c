// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifGetOtherData.c */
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

typedef struct {
    sceSifRpcPktHeader rpch;
    union {
        sceSifRpcBindReq bind;
        sceSifRpcCallReq call;
        sceSifRpcOtherDataReq rdata;
        char body[SIF_CMD_PACKET_SIZE - sizeof(sceSifRpcPktHeader)];
    } req;
} sceSifRpcPacket;

extern sceSifRpcState _data_table;

void *_sceRpcGetPacket(sceSifRpcState *state);

void _sceRpcFreePacket(sceSifRpcPktHeader *packet);

/* Fetches a block of the second processor's memory into main memory.
   In: `rd`, a record for the request; `src`, the address on the other side; `dest`, where to put it; `size`; `mode`,
   set to return without waiting.
   Out: 0, sent (and, when waiting, done). -1, no free request message. -2, the link was full. -3, no lock could be
   made.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifGetOtherData
int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, unsigned int mode)  {
    struct SemaParam param;
    sceSifRpcPacket *packet;

    /* Step 1. Take a free request message. */
    packet = _sceRpcGetPacket(&_data_table);
    if (packet == 0) {
        return -1;
    }
    /* Step 2. Fill in the message: from where, to where, how much, and whose request it is. */
    rd->rpcd.paddr = packet;
    rd->rpcd.pid = packet->rpch.rpc_id;
    packet->req.rdata.src = (unsigned int)src;
    packet->req.rdata.dest = (unsigned int)dest;
    packet->req.rdata.size = size;
    packet->rpch.pkt_addr = packet;
    packet->req.rdata.recv = rd;
    /* Step 3 (waiting form). Make a lock that starts taken, send, and sleep on it until the block has arrived. Then
       delete the lock. */
    if (!(mode & SIF_RPCM_NOWAIT)) {
        param.initCount = 0;
        param.maxCount = 1;
        rd->rpcd.tid = CreateSema(&param);
        if (rd->rpcd.tid < 0) {
            _sceRpcFreePacket(&packet->rpch);
            return -3;
        }
        if (!sceSifSendCmd(SIF_CMD_RPC_RDATA, packet, SIF_CMD_PACKET_SIZE, 0, 0, 0)) {
            _sceRpcFreePacket(&packet->rpch);
            DeleteSema(rd->rpcd.tid);
            return -2;
        }
        WaitSema(rd->rpcd.tid);
        DeleteSema(rd->rpcd.tid);
        return 0;
    }
    /* Step 3 (no-wait form). Send and return at once. */
    rd->rpcd.tid = -1;
    if (!sceSifSendCmd(SIF_CMD_RPC_RDATA, packet, SIF_CMD_PACKET_SIZE, 0, 0, 0)) {
        _sceRpcFreePacket(&packet->rpch);
        return -2;
    }
    return 0;
}
