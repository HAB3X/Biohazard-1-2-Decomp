// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifBindRpc.c */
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

/* Connects to a service that a driver on the second processor offers, such as the disc drive's or the controllers'.
   Every Sony library does this once at start-up, before its first request.
   In: `client`, the connection record to fill; `sid`, the service's number; `mode`, set to return without waiting.
   Out: 0, the request was sent (and, when waiting, answered). -1, no free request message. -2, the link was full. -3,
   no lock could be made. Afterwards `client->serve` is 0 when the driver is not loaded yet; callers then try again.
   The disc, sound, film, controller and network libraries call it (sceCdDiskReady, Ave_SifBindRpc and others).
   Name: Sony's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifBindRpc
int sceSifBindRpc(sceSifClientData *client, unsigned int sid, unsigned int mode)  {
    struct SemaParam param;
    sceSifRpcPacket *packet;

    /* Step 1. Clear the connection record and take a free request message. */
    client->command = 0;
    client->serve = 0;
    packet = _sceRpcGetPacket(&_data_table);
    if (packet == 0) {
        return -1;
    }
    /* Step 2. Fill in the message: which service, and which record the answer belongs to. */
    client->rpcd.paddr = packet;
    client->rpcd.pid = packet->rpch.rpc_id;
    packet->req.bind.sid = sid;
    packet->rpch.pkt_addr = packet;
    packet->req.bind.client = client;
    /* Step 3 (waiting form). Make a lock that starts taken, send the message, and sleep on the lock. The answer's
       arrival frees it (see _request_end). Then delete the lock. */
    if (!(mode & SIF_RPCM_NOWAIT)) {
        param.initCount = 0;
        param.maxCount = 1;
        client->rpcd.tid = CreateSema(&param);
        if (client->rpcd.tid < 0) {
            _sceRpcFreePacket(&packet->rpch);
            return -3;
        }
        if (!sceSifSendCmd(SIF_CMD_RPC_BIND, packet, SIF_CMD_PACKET_SIZE, 0, 0, 0)) {
            _sceRpcFreePacket(&packet->rpch);
            DeleteSema(client->rpcd.tid);
            return -2;
        }
        WaitSema(client->rpcd.tid);
        DeleteSema(client->rpcd.tid);
        return 0;
    }
    /* Step 3 (no-wait form). Send the message and return at once. */
    client->rpcd.tid = -1;
    if (!sceSifSendCmd(SIF_CMD_RPC_BIND, packet, SIF_CMD_PACKET_SIZE, 0, 0, 0)) {
        _sceRpcFreePacket(&packet->rpch);
        return -2;
    }
    return 0;
}
