// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define D_0048B238 D_002122B8
#define D_004F85C8 cd_base
#define D_004F85F0 cd_send_data2
#define D_004F8618 cd_send_data3
#define D_004F8640 sif_buffer
#define D_004F88C0 sif_buffer2
#define D_004F99C0 sif_buffer3
#define D_004FBAC0 sif_dma_buf
#define D_004FBB40 link_state_table
#define D_004FBB80 sema_id
#define sceDbcGetDeviceStatus func_00188FA0
#define sceDbcInitSocket func_00188EC0
#define sceDbcResetSocket func_00188F30
#include "syphon/ee_kernel_types.h"
#include "syphon/sif_rpc_types.h"

#define DBC_SERVER       0x80001300
#define DBC_SERVER_SEND2 0x8000131B
#define DBC_SERVER_SEND3 0x8000131C
#define DBC_RPC_SIZE     0x280

typedef struct { void *f0; void *f4; void *f8; void *fC; void *f10; } DbcHdr;
typedef struct {
    DbcHdr h;
    char name[16];
    int ret;
    int a;
    int b;
} DbcSock;
typedef struct { int x0, x4, x8, xC; unsigned char sdata[0x200]; unsigned char rdata[0x200]; int x410; } DbcSR;
typedef struct { int x0, x4, x8; unsigned char data[0x200]; int x20C; } DbcSD;
typedef struct { int x0, x4, x8; unsigned char data[0x1084]; } DbcSD2;
typedef struct { int x0, x4, x8; unsigned char data[0x2084]; } DbcSD3;
typedef struct { int x0, x4, x8; unsigned char data[0x200]; int x20C; } DbcRD;

typedef struct { unsigned char b[64]; } Blk64;

extern int D_0048B238;
extern SifRpcClientData D_004F85C8;
extern SifRpcClientData D_004F85F0;
extern SifRpcClientData D_004F8618;
extern int D_004F8640[];
extern DbcSD2 D_004F88C0;
extern DbcSD3 D_004F99C0;
extern Blk64 D_004FBAC0;
extern Blk64 D_004FBB40;
extern int D_004FBB80;

extern void sceSifInitRpc(int);
extern int DIntr(void);
extern int EIntr(void);
extern void SyncDCache(void *, void *);
extern int sceSifBindRpc(SifRpcClientData *, unsigned int, int);
extern int sceSifCallRpc(void *cd, unsigned int fno, int mode, void *send, int ssize, void *recv, int rsize, void *endf, void *endp);
extern int sceSifCheckStatRpc(void *);
extern int scePrintf(const char *, ...);

int sceDbcGetModVersion(void);
int sceDbcSetWorkAddr(int addr);
void DPRINT(const char *fmt, ...);


/* Returns the dbcman.irx module version (major << 8 | minor). */
int sceDbcGetModVersion(void);

int sceDbcInit(void);


/* Shutdown: if initialised, clears the flag and deletes the semaphore (if valid); returns 1, else 0. */
int sceDbcEnd(void);


extern char D_0022A0C8[];
int sceDbcSetWorkAddr(int addr);


extern char D_0022A0E8[];
int sceDbcCreateSocket(DbcSock *s, int a, int b);


extern char D_0022A108[];
int sceDbcDeleteSocket(int a);


extern char D_0022A128[];
int sceDbcGetDepNumber(int sock);


/* Socket state: 1 if socket `sock` is connected, else 3. */
int sceDbcGetConnection(int sock);


extern char D_0022A148[];
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcInitSocket
int sceDbcInitSocket(int a) {
    D_004F8640[0] = a;
    if (sceSifCallRpc(&D_004F85C8, 0x80001315, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_0022A148 /* "sceDbcInitSocket: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}


extern char D_0022A168[];
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcResetSocket
int sceDbcResetSocket(int a) {
    D_004F8640[0] = a;
    if (sceSifCallRpc(&D_004F85C8, 0x80001316, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_0022A168 /* "sceDbcResetSocket: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}


/* sceDbcGetDeviceStatus (by its message) */
extern char D_0022A188[];
// src: SYPHON src/lib/libdbc/libdbc.c sceDbcGetDeviceStatus
int sceDbcGetDeviceStatus(int a) {
    D_004F8640[0] = a;
    if (sceSifCallRpc(&D_004F85C8, 0x80001317, 0, D_004F8640, DBC_RPC_SIZE, D_004F8640, DBC_RPC_SIZE, 0, 0) < 0) {
        DPRINT(D_0022A188 /* "sceDbcGetDeviceStatus: rpc error\n" */);
        return 0;
    }
    return D_004F8640[1];
}


/* RPC 0x1D; reuses the GetDeviceStatus error message. */
extern char D_0022A188[];
int sceDbcSearchPortSpecific(int *p);


extern char D_0022A1B0[];
int sceDbcSRData(int a, int b, int *slen, unsigned char *sdata, int *rlen, unsigned char *rdata);


extern char D_0022A1D0[];
int sceDbcSendData(int a, int b, int *len, unsigned char *in);


extern char D_0022A1F0[];
extern char D_0022A220[];
extern char D_0022A240[];
int sceDbcSendData2(int a, int b, int *len, unsigned char *in);


extern char D_0022A260[];
extern char D_0022A288[];
int sceDbcSendData3(int a, int b, int *len, unsigned char *in, void *endf);


extern char D_0022A2A8[];
int sceDbcReceiveData(int a, int b, int *len, unsigned char *out);


/* Debug printf, compiled out in retail. */
void DPRINT(const char *fmt, ...);
