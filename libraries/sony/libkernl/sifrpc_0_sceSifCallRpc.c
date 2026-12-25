// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > sifrpc_0_sceSifCallRpc.c */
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
#define SIF_RPCM_NOWBDC 0x02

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

/* Sends one request to a service on the second processor. This is how the game asks for anything on that side: read
   the disc, play a sound, read a controller, send over the network.
   In: `client`, the connection from sceSifBindRpc; `fno`, which of the service's functions; `mode`, switches (do not
   wait; data is already written out); `send`, `ssize`, the data to send; `receive`, `rsize`, where the answer goes;
   `end_function`, `end_param`, a function to call when the answer arrives.
   Out: 0, sent (and, when waiting, answered). -1, no free request message. -2, the link was full. -3, no lock could be
   made.
   Name: Sony's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/sifrpc.c sceSifCallRpc
int sceSifCallRpc(sceSifClientData *client, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *receive, int rsize, sceSifEndFunc end_function, void *end_param)  {
    struct SemaParam param;
    sceSifRpcPacket *packet;

    /* Step 1. Take a free request message. */
    packet = _sceRpcGetPacket(&_data_table);
    if (packet == 0) {
        return -1;
    }
    /* Step 2. Note in the connection record which message this is, the "finished" function, and the caller's data
       place (the value its part of the program needs to find its own data) for calling it. */
    client->rpcd.paddr = packet;
    client->rpcd.pid = packet->rpch.rpc_id;
    client->func = end_function;
    client->para = end_param;
    client->gp = GetGp();
    /* Step 3. Fill in the message: which function, the sizes, where the answer goes, which service. */
    packet->req.call.fno = fno;
    packet->req.call.ssize = ssize;
    packet->req.call.receive = (unsigned int)receive;
    packet->req.call.rsize = rsize;
    packet->rpch.pkt_addr = packet;
    packet->req.call.serve = client->serve;
    packet->req.call.client = client;
    /* Step 4. Unless told not to, write the send and receive areas out of the processor's fast copy, so the link works
       on the latest values. */
    if (!(mode & SIF_RPCM_NOWBDC)) {
        if (send == receive) {
            sceSifWriteBackDCache(send, ssize < rsize ? rsize : ssize);
        } else {
            if (ssize > 0) {
                sceSifWriteBackDCache(send, ssize);
            }
            if (rsize > 0) {
                sceSifWriteBackDCache(receive, rsize);
            }
        }
    }
    /* Step 5 (no-wait form). Ask for a reply only if there is a "finished" function, send, and return at once. If the
       link is full, free the message and fail. */
    if (mode & SIF_RPCM_NOWAIT) {
        if (end_function == 0) {
            packet->req.call.rmode = 0;
        } else {
            packet->req.call.rmode = 1;
        }
        client->rpcd.tid = -1;
        if (sceSifSendCmd(SIF_CMD_RPC_CALL, packet, SIF_CMD_PACKET_SIZE, send, client->buff, ssize)) {
            return 0;
        }
        _sceRpcFreePacket(&packet->rpch);
        return -2;
    }
    /* Step 5 (waiting form). Make a lock that starts taken, send, and sleep on it until the answer arrives. Then
       delete the lock. */
    param.initCount = 0;
    param.maxCount = 1;
    client->rpcd.tid = CreateSema(&param);
    if (client->rpcd.tid < 0) {
        _sceRpcFreePacket(&packet->rpch);
        return -3;
    }
    packet->req.call.rmode = 1;
    if (!sceSifSendCmd(SIF_CMD_RPC_CALL, packet, SIF_CMD_PACKET_SIZE, send, client->buff, ssize)) {
        DeleteSema(client->rpcd.tid);
        _sceRpcFreePacket(&packet->rpch);
        return -2;
    }
    WaitSema(client->rpcd.tid);
    DeleteSema(client->rpcd.tid);
    return 0;
}
