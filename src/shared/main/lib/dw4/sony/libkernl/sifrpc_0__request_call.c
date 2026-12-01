// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/sifrpc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define iWakeupThread func_00115210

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

void _request_end(sceSifRpcRendPkt *rend, sceSifRpcState *state);

int _alarm_rdata(int id, int scheduled, int actual, void *arg);

void _request_rdata(sceSifRpcOtherDataPkt *request, sceSifRpcState *state);

int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, unsigned int mode);

sceSifServeData *_search_svdata(unsigned int sid, sceSifRpcState *state);

int _alarm_bind(int id, int scheduled, int actual, void *arg);

void _request_bind(sceSifRpcBindPkt *bind, sceSifRpcState *state);

int sceSifBindRpc(sceSifClientData *client, unsigned int sid, unsigned int mode);


/* The IOP calls an EE server: queue the request and wake the serving thread if it sleeps. */
// src: DW4 src/sony/libkernl/sifrpc.c _request_call
void _request_call(sceSifRpcCallPkt *call) {
    sceSifServeData *serve = call->req.serve;
    sceSifQueueData *queue = serve->base;

    if (queue->start == 0) {
        queue->start = serve;
    } else {
        ((sceSifServeData *)queue->end)->next = serve;
    }
    queue->end = serve;
    serve->paddr = (unsigned int)call->rpch.pkt_addr;
    serve->client = call->req.client;
    serve->fno = call->req.fno;
    serve->size = call->req.ssize;
    serve->receive = call->req.receive;
    serve->rsize = call->req.rsize;
    serve->rmode = call->req.rmode;
    serve->rid = call->rpch.rec_id;
    if (queue->key >= 0 && queue->active == 0) {
        iWakeupThread(queue->key);
    }
}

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
