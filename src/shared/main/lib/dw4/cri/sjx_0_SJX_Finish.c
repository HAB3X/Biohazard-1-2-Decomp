// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sndf.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/sifdev.h"

#define SJX_MAX_OBJ 32
#define SJX_MAX_SEND 128
#define SJX_EEWK_SIZE 2256
#define SJX_DTX_WKLEN 2176
#define SJX_DTX_ID 0
#define SJX_ALIGN 64

extern enum SjxRpc {
    SJX_RPC_CREATE = 0,
    SJX_RPC_DESTROY = 1,
    SJX_RPC_START = 3
};

extern struct SjxObj {
    signed char used;
    unsigned short cnt;
    SfdSj *sj;       
    void *sjrmt;     
    int line;
    int iopsjx;      
};

typedef struct SjxEntry {
    signed char busy;
    signed char line;
    unsigned short cnt;
    void *sjx;
    SfdSjChunk ck;
} SjxEntry;

typedef struct SjxList {
    int nentry;
    int reserved[3];
    SjxEntry entry[SJX_MAX_SEND];
} SjxList;

extern char *sjx_build;
extern int sjx_init_cnt;
extern unsigned int sjx_eewk;
extern int sjx_iopheap;
extern unsigned int sjx_iopwk;
extern SjxObj sjx_obj[SJX_MAX_OBJ];
extern DtxObj *sjx_dtx;
extern int sjx_wklen;
extern char sjx_eewkbuf[SJX_EEWK_SIZE];

void sjx_rcvcbf(void *obj, void *buf, int size);

void sjx_sndcbf(void *obj, void *buf, int size);

void SJX_ExecServer(void);

void SJX_Init(void);


// src: DW4 src/cri/sjx.c SJX_Finish
void SJX_Finish(void) {
    if (--sjx_init_cnt == 0) {
        DTX_Destroy(sjx_dtx);
        sjx_dtx = 0;
        if (sjx_iopheap != 0) {
            sceSifFreeIopHeap(sjx_iopheap);
            sjx_iopheap = 0;
        }
        DTX_Finish();
    }
}

SjxObj *SJX_Create(SfdSj *sj, void *sjrmt, int line);

void SJX_Destroy(SjxObj *sjx);

void SJX_Reset(SjxObj *sjx);
