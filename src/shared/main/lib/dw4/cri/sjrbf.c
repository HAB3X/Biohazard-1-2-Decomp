// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjrbf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sj.h"
#include "dw4/string.h"

typedef struct SjRbfObj SjRbfObj;

typedef struct SjRbfVtbl {
    void *reserved[3];
    void (*destroy)(SjRbfObj *sj);
    const char *(*getUuid)(SjRbfObj *sj);
    void (*reset)(SjRbfObj *sj);
    void (*getChunk)(SjRbfObj *sj, int line, int nbyte, SfdSjChunk *ck);
    void (*ungetChunk)(SjRbfObj *sj, int line, SfdSjChunk *ck);
    void (*putChunk)(SjRbfObj *sj, int line, SfdSjChunk *ck);
    int (*getNumData)(SjRbfObj *sj, int line);
    int (*isGetChunk)(SjRbfObj *sj, int line, int nbyte, int *rbyte);
    void (*entryErrFunc)(SjRbfObj *sj, SjErrFunc func, void *obj);
} SjRbfVtbl;

extern struct SjRbfObj {
    const SjRbfVtbl *vtbl;
    int used;
    const char *uuid;
    int ndata;
    int nfree;
    int wpos;    
    int rpos;    
    char *buf;
    int bsize;
    int xsize;
    int flowcnt[2][2];   
    SjErrFunc err;
    void *errobj;
};

extern char D_0021F708[];

// src: DW4 src/cri/sjrbf.c SJRBF_Error
void SJRBF_Error(void *obj, int code) __asm__("SJUNI_Error");

void SJRBF_Error(void *obj, int code)  {
    SJERR_CallErr(D_0021F708 /* "SJRBF Error" */);
}

// src: DW4 src/cri/sjrbf.c SJRBF_GetXtrSize
int SJRBF_GetXtrSize(SfdSj *sj)  {
    return ((SjRbfObj *)sj)->xsize;
}

// src: DW4 src/cri/sjrbf.c SJRBF_SetFlowCnt
void SJRBF_SetFlowCnt(SfdSj *sj, int line, int flow, int cnt)  {
    ((SjRbfObj *)sj)->flowcnt[line][flow] = cnt;
}

// src: DW4 src/cri/sjrbf.c SJRBF_GetFlowCnt
int SJRBF_GetFlowCnt(SfdSj *sj, int line, int flow)  {
    return ((SjRbfObj *)sj)->flowcnt[line][flow];
}
