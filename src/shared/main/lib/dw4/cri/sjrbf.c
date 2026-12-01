// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjrbf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sj.h"
#include "dw4/string.h"

#define SJRBF_MAX_OBJ 256
#define SJ_ERR_PRM (-3)

extern enum SjFlow {
    SJ_FLOW_GET = 0,
    SJ_FLOW_PUT = 1
};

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

#define MIN(a, b) ((a) < (b) ? (a) : (b))

void SJRBF_Destroy(SjRbfObj *sj);
const char *SJRBF_GetUuid(SjRbfObj *sj);
void SJRBF_EntryErrFunc(SjRbfObj *sj, SjErrFunc func, void *obj);
void SJRBF_Reset(SjRbfObj *sj);
int SJRBF_GetNumData(SjRbfObj *sj, int line);
void SJRBF_GetChunk(SjRbfObj *sj, int line, int nbyte, SfdSjChunk *ck);
void SJRBF_PutChunk(SjRbfObj *sj, int line, SfdSjChunk *ck);
void SJRBF_UngetChunk(SjRbfObj *sj, int line, SfdSjChunk *ck);
int SJRBF_IsGetChunk(SjRbfObj *sj, int line, int nbyte, int *rbyte);

extern SjRbfVtbl sjrbf_vtbl;
extern int sjrbf_init_cnt;
extern SjRbfObj sjrbf_obj[SJRBF_MAX_OBJ];
extern const char sjrbf_uuid[16];

void sjrbf_Init(void);
void sjrbf_Finish(void);
SjRbfObj *sjrbf_Create(char *buf, int bsize, int xsize);
void sjrbf_Destroy(SjRbfObj *sj);
void sjrbf_Reset(SjRbfObj *sj);
void sjrbf_GetChunk(SjRbfObj *sj, int line, int nbyte, SfdSjChunk *ck);
void sjrbf_PutChunk(SjRbfObj *sj, int line, SfdSjChunk *ck);
void sjrbf_UngetChunk(SjRbfObj *sj, int line, SfdSjChunk *ck);
int sjrbf_IsGetChunk(SjRbfObj *sj, int line, int nbyte, int *rbyte);


extern char D_0021F708[];
// src: DW4 src/cri/sjrbf.c SJRBF_Error
void SJRBF_Error(void *obj, int code) __asm__("SJUNI_Error");
void SJRBF_Error(void *obj, int code) {
    SJERR_CallErr(D_0021F708 /* "SJRBF Error" */);
}

void SJRBF_Init(void);

void sjrbf_Init(void);

void SJRBF_Finish(void);

void sjrbf_Finish(void);

SfdSj *SJRBF_Create(char *buf, int bsize, int xsize);

SjRbfObj *sjrbf_Create(char *buf, int bsize, int xsize);

void SJRBF_Destroy(SjRbfObj *sj);

void sjrbf_Destroy(SjRbfObj *sj);

const char *SJRBF_GetUuid(SjRbfObj *sj);

void SJRBF_EntryErrFunc(SjRbfObj *sj, SjErrFunc func, void *obj);

void SJRBF_Reset(SjRbfObj *sj);

void sjrbf_Reset(SjRbfObj *sj);

int SJRBF_GetNumData(SjRbfObj *sj, int line);

void SJRBF_GetChunk(SjRbfObj *sj, int line, int nbyte, SfdSjChunk *ck);

void sjrbf_GetChunk(SjRbfObj *sj, int line, int nbyte, SfdSjChunk *ck);

void SJRBF_PutChunk(SjRbfObj *sj, int line, SfdSjChunk *ck);

void sjrbf_PutChunk(SjRbfObj *sj, int line, SfdSjChunk *ck);

void SJRBF_UngetChunk(SjRbfObj *sj, int line, SfdSjChunk *ck);

void sjrbf_UngetChunk(SjRbfObj *sj, int line, SfdSjChunk *ck);

int SJRBF_IsGetChunk(SjRbfObj *sj, int line, int nbyte, int *rbyte);

int sjrbf_IsGetChunk(SjRbfObj *sj, int line, int nbyte, int *rbyte);

char *SJRBF_GetBufPtr(SfdSj *sj);

int SJRBF_GetBufSize(SfdSj *sj);


// src: DW4 src/cri/sjrbf.c SJRBF_GetXtrSize
int SJRBF_GetXtrSize(SfdSj *sj) {
    return ((SjRbfObj *)sj)->xsize;
}


// src: DW4 src/cri/sjrbf.c SJRBF_SetFlowCnt
void SJRBF_SetFlowCnt(SfdSj *sj, int line, int flow, int cnt) {
    ((SjRbfObj *)sj)->flowcnt[line][flow] = cnt;
}


// src: DW4 src/cri/sjrbf.c SJRBF_GetFlowCnt
int SJRBF_GetFlowCnt(SfdSj *sj, int line, int flow) {
    return ((SjRbfObj *)sj)->flowcnt[line][flow];
}
