// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dtx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/sif.h"

typedef struct DtxPeer {
    char pad0[60];
    int count;
} DtxPeer;

extern struct DtxObj {
    signed char used;        
    signed char state;       
    signed char flag;        
    char rsv;                
    int server;              
    int count;               
    char *eewk;              
    int size;                
    DtxPeer *peer;           
    int iopwk;               
    int wklen;               
    DtxCbf recv;             
    void *recv_obj;          
    DtxCbf send;             
    void *send_obj;          
    sceSifDmaData dma;       
    unsigned int dmaid;      
};

extern volatile int dtx_proc_init_flag;
extern int dtx_rpc_id;
extern int dtx_def_rcvcbf_cnt;
extern int dtx_def_sndcbf_cnt;
extern int dtx_exechndl_cnt;
extern int dtx_init_cnt;
extern DtxObj dtx_clnt[8];
extern sceSifClientData dtx_rpc_client;
extern sceSifServeData dtx_sd;
extern sceSifQueueData dtx_qd;
extern char dtx_svrbuf[];
extern void (*dtx_urpc_fn[64])(int object, int *data, unsigned int words);
extern int dtx_urpc_obj[64];
extern int dtx_sbuf[64];
extern int dtx_rbuf[64];

extern char Hello_from_EE_d[];
extern char eewk_is_not_alignment_64_byte[];
extern char iopwk_is_not_alignment_32_byte[];
extern char wklen_d_is_not_64_N[];
extern char illeagal_ID_d[];
extern char DTX_Create_can_t_create_DTX_of_server[];
extern char E0092101_DTX_Init_bind_errr[];

void *dtx_rpc_func(unsigned int command, void *buf, int size);

int dtx_svr_proc(void);

int dtx_create_rmt(unsigned int id, char *eewk, int iopwk, int wklen);

void dtx_destroy_rmt(int server);

void dtx_def_rcvcbf(void *obj, void *buf, int size);

void dtx_def_sndcbf(void *obj, void *buf, int size);


// src: DW4 src/cri/dtx.c DTX_Open
DtxObj *DTX_Open(unsigned int id) {
    if (id >= 8) {
        return 0;
    }
    return &dtx_clnt[id];
}

void DTX_Close(DtxObj *dtx);

DtxObj *DTX_Create(unsigned int id, char *eewk, int iopwk, int wklen);

void DTX_Destroy(DtxObj *dtx);

void DTX_SetRcvCbf(DtxObj *dtx, DtxCbf recv, void *obj);

void DTX_SetSndCbf(DtxObj *dtx, DtxCbf send, void *obj);


/* matching construct: statement-order sweep of the four DMA stores */
// src: DW4 src/cri/dtx.c DTX_ExecHndl
void DTX_ExecHndl(DtxObj *dtx) {
    dtx_exechndl_cnt++;
    if (dtx->state == 1) {
        if (dtx->count < dtx->peer->count) {
            InvalidDCache(dtx->eewk, dtx->eewk + dtx->size - 1);
            dtx->recv(dtx->recv_obj, dtx->eewk, dtx->size);
            dtx->count = dtx->peer->count;
            dtx->state = 0;
        }
    }
    if (dtx->state == 0 && dtx->flag == 1) {
        if (dtx_send_sw == 1) {
            dtx->send(dtx->send_obj, dtx->eewk, dtx->size);
            dtx->count++;
            dtx->peer->count = dtx->count;
            SyncDCache(dtx->eewk, dtx->eewk + dtx->size - 1);
            InvalidDCache(dtx->eewk, dtx->eewk + dtx->size + 63);
            dtx->dma.data = (unsigned int)dtx->eewk & 0x0fffffff;
            dtx->dma.addr = dtx->iopwk;
            dtx->dma.size = dtx->wklen;
            dtx->dma.mode = 0;
            dtx->dmaid = sceSifSetDma(&dtx->dma, 1);
            dtx->state = 1;
        }
    }
}

void DTX_Init(void);

void DTX_Finish(void);

int DTX_CallUrpc(int fno, int *send, int nsend, int *recv, int nrecv);

void DTX_ExecServer(void);
