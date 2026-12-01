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

#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))
#define RPC_PACKETS 32

#define RETRY_CLOCK 0x800

#define SIF_SYSREG_RPCINIT 0x80000002
#define SIF_SREG_RPCINIT 0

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

extern int _sceSifInitCheck;
extern sceSifRpcPacket _packet_buffer[RPC_PACKETS];
extern sceSifRpcRendPkt _free_buffer[RPC_PACKETS];
extern sceSifRpcRendPkt _free_buffer2[RPC_PACKETS];
extern sceSifRpcState _data_table;

void _request_end(sceSifRpcRendPkt *rend, sceSifRpcState *state);
void _request_bind(sceSifRpcBindPkt *bind, sceSifRpcState *state);
void _request_call(sceSifRpcCallPkt *call);
void _request_rdata(sceSifRpcOtherDataPkt *request, sceSifRpcState *state);

void sceSifInitRpc(unsigned int mode);

void sceSifExitRpc(void);

void *_sceRpcGetPacket(sceSifRpcState *state);

void _sceRpcFreePacket(sceSifRpcPktHeader *packet);

sceSifRpcRendPkt *_sceRpcGetFPacket(sceSifRpcState *state);

sceSifRpcRendPkt *_sceRpcGetFPacket2(sceSifRpcState *state, int index);


/* The IOP's reply to a bind, call or other-data request. */
// src: DW4 src/sony/libkernl/sifrpc.c _request_end
void _request_end(sceSifRpcRendPkt *rend, sceSifRpcState *state) {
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

int _alarm_rdata(int id, int scheduled, int actual, void *arg);

void _request_rdata(sceSifRpcOtherDataPkt *request, sceSifRpcState *state);

int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, unsigned int mode);

sceSifServeData *_search_svdata(unsigned int sid, sceSifRpcState *state);

int _alarm_bind(int id, int scheduled, int actual, void *arg);

void _request_bind(sceSifRpcBindPkt *bind, sceSifRpcState *state);

int sceSifBindRpc(sceSifClientData *client, unsigned int sid, unsigned int mode);

void _request_call(sceSifRpcCallPkt *call);

int sceSifCallRpc(sceSifClientData *client, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *receive, int rsize, sceSifEndFunc end_function, void *end_param);

int sceSifCheckStatRpc(sceSifRpcData *rpcd);

void sceSifSetRpcQueue(sceSifQueueData *queue, int key);

void sceSifRegisterRpc(sceSifServeData *serve, unsigned int command, sceSifRpcFunc func, void *buff,
                       sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *queue);

sceSifServeData *sceSifRemoveRpc(sceSifServeData *serve, sceSifQueueData *queue);

sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *queue);

sceSifServeData *sceSifGetNextRequest(sceSifQueueData *queue);

void sceSifExecRequest(sceSifServeData *serve);

void sceSifRpcLoop(sceSifQueueData *queue);
