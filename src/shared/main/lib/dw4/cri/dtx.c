// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dtx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define dtx_rpc_client dtx_cd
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
extern DtxObj dtx_clnt[16];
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


// src: DW4 src/cri/dtx.c dtx_create_rmt
int dtx_create_rmt(unsigned int id, char *eewk, int iopwk, int wklen) {
    dtx_sbuf[0] = id;
    dtx_sbuf[1] = (int)eewk;
    dtx_sbuf[2] = iopwk;
    dtx_sbuf[3] = wklen;
    sceSifCallRpc(&dtx_rpc_client, 2, 0, dtx_sbuf, 0x10, dtx_rbuf, 4, 0, 0);
    return dtx_rbuf[0];
}


// src: DW4 src/cri/dtx.c dtx_destroy_rmt
void dtx_destroy_rmt(int server) {
    dtx_sbuf[0] = server;
    sceSifCallRpc(&dtx_rpc_client, 3, 0, dtx_sbuf, 4, dtx_rbuf, 0, 0, 0);
}


// src: DW4 src/cri/dtx.c dtx_def_rcvcbf
void dtx_def_rcvcbf(void *obj, void *buf, int size) {
    dtx_def_rcvcbf_cnt++;
}


// src: DW4 src/cri/dtx.c dtx_def_sndcbf
void dtx_def_sndcbf(void *obj, void *buf, int size) {
    int i;
    for (i = 0; i < size; i++) {
        ((char *)buf)[i] = 0xAA;
    }
    sprintf(buf, Hello_from_EE_d, dtx_def_sndcbf_cnt);
    dtx_def_sndcbf_cnt++;
}

DtxObj *DTX_Open(unsigned int id);


// src: DW4 src/cri/dtx.c DTX_Close
void DTX_Close(DtxObj *dtx) {
    dtx->recv = 0;
    dtx->recv_obj = 0;
    dtx->send = 0;
    dtx->send_obj = 0;
}

DtxObj *DTX_Create(unsigned int id, char *eewk, int iopwk, int wklen);


// src: DW4 src/cri/dtx.c DTX_Destroy
void DTX_Destroy(DtxObj *dtx) {
    dtx->flag = 0;
    while (dtx->state == 1) {
        DTX_ExecServer();
    }
    dtx_destroy_rmt(dtx->server);
    memset(dtx, 0, sizeof(DtxObj));
}

void DTX_SetRcvCbf(DtxObj *dtx, DtxCbf recv, void *obj);

void DTX_SetSndCbf(DtxObj *dtx, DtxCbf send, void *obj);

void DTX_ExecHndl(DtxObj *dtx);

void DTX_Init(void);

void DTX_Finish(void);

int DTX_CallUrpc(int fno, int *send, int nsend, int *recv, int nrecv);

void DTX_ExecServer(void);
