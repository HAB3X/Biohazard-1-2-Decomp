// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dtr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define ADXMSG_PrintErr scePrintf
#include "dw4/string.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/dtr.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/sif.h"

extern struct DtrObj {
    signed char used;        
    signed char stat;        
    signed char transfer;    
    char rsv;                
    SfdSj *sjs;              
    SfdSj *sjd;              
    SfdSjChunk cks;             
    SfdSjChunk ckd;             
    sceSifDmaData dma;       
    unsigned int dmaid;      
    int srclin;               
    int dstlin;               
    int unit;                
    int total;               
};

extern const char *dtr_build;
extern int dtr_init_cnt;
extern DtrObj dtr_obj[32];

void DTR_ExecHndl(DtrObj *dtr);


// src: DW4 src/cri/dtr.c DTR_GetStat
signed char DTR_GetStat(DtrObj *dtr) {
    return dtr->stat;
}

void DTR_ExecServer(void);


extern char D_0021E560[];
extern char D_0021E578[];
// src: DW4 src/cri/dtr.c DTR_Init
void DTR_Init(void) {
    ADXMSG_PrintErr(D_0021E560 /* "DTR_Init: in (%d)\n" */, dtr_init_cnt);
    if (dtr_init_cnt == 0) {
        memset(dtr_obj, 0, sizeof(dtr_obj));
    }
    dtr_init_cnt++;
    ADXMSG_PrintErr(D_0021E578 /* "DTR_Init: out\n" */);
}


// src: DW4 src/cri/dtr.c DTR_Finish
void DTR_Finish(void) {
    dtr_init_cnt--;
}

DtrObj *DTR_Create(SfdSj *sjs, SfdSj *sjd);


// src: DW4 src/cri/dtr.c DTR_Destroy
void DTR_Destroy(DtrObj *dtr) {
    SJCRS_Lock();
    dtr->used = 0;
    SJCRS_Unlock();
}


// src: DW4 src/cri/dtr.c DTR_Start
void DTR_Start(DtrObj *dtr) {
    dtr->total = 0;
    dtr->stat = 1;
}


// src: DW4 src/cri/dtr.c DTR_Stop
void DTR_Stop(DtrObj *dtr) {
    dtr->stat = 0;
    if (dtr->transfer == 1) {
        while (sceSifDmaStat(dtr->dmaid) >= 0) {
        }
        dtr->sjs->vtbl->putChunk(dtr->sjs, 0, &dtr->cks);
        dtr->cks.data = 0;
        dtr->cks.len = 0;
        dtr->sjd->vtbl->putChunk(dtr->sjd, 1, &dtr->ckd);
        dtr->ckd.data = 0;
        dtr->ckd.len = 0;
        dtr->total += dtr->cks.len;
        dtr->transfer = 0;
    }
}
