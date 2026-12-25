// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sjrbf.c */
/* CRI ring buffer joint (SJRBF): its extra size and flow counts, and the error report of the SJUNI joint.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sjrbf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sj.h"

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

struct SjRbfObj {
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

/* The error function a list pipe starts with: reports the text "SJUNI Error" through the pipe
   library's error path. A pipe calls it when it is handed a bad line number.
   Name: from Monster Hunter's symbol table; Digimon World 4's decomp calls the same bytes SJRBF_Error.
   A list pipe calls it on an error; no code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrbf.c SJRBF_Error (the same bytes as this function, under the donor's name)
void SJUNI_Error(void *obj, int code) {
    SJERR_CallErr(D_0021F708 /* "SJUNI Error" */);
}

/* Gives the size in bytes of a ring pipe's spare tail, the area after the ring that repeats its start, so a stretch
   that crosses the ring's end can be read in one piece.
   Name: from Monster Hunter's symbol table (CRI's own name).
   The sound decoder asks it when it is made (ADXSJD_Create).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrbf.c SJRBF_GetXtrSize
int SJRBF_GetXtrSize(SfdSj *sj) {
    return ((SjRbfObj *)sj)->xsize;
}

/* Sets one of a ring pipe's four running counts of bytes, kept for checking how much has passed through. In: `line`,
   0 for free room or 1 for waiting data; `flow`, 0 for bytes taken out or 1 for bytes put in; `cnt`, the value
   (usually 0, to restart a count).
   Name: from Monster Hunter's symbol table (CRI's own name).
   No code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrbf.c SJRBF_SetFlowCnt
void SJRBF_SetFlowCnt(SfdSj *sj, int line, int flow, int cnt) {
    ((SjRbfObj *)sj)->flowcnt[line][flow] = cnt;
}

/* Gives one of a ring pipe's four running counts of bytes (`line` and `flow` as in SJRBF_SetFlowCnt), so other code
   can see how much has passed through.
   Name: from Monster Hunter's symbol table (CRI's own name).
   The movie decoder asks it for each picture while a movie plays (sfmpv_DecodeFrm, sfmpv_SkipFrm).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sjrbf.c SJRBF_GetFlowCnt
int SJRBF_GetFlowCnt(SfdSj *sj, int line, int flow) {
    return ((SjRbfObj *)sj)->flowcnt[line][flow];
}
