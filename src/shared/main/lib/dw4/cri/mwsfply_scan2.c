// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/stdio.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/lsc.h"

typedef struct MwsfdNameObj MwsfdNameObj;
typedef struct MwsfdNameObjVtbl {
    char pad0[24];
    void (*open)(MwsfdNameObj *obj, char *name); /* 24 */
} MwsfdNameObjVtbl;
extern struct MwsfdNameObj {
    MwsfdNameObjVtbl *vtbl;
};

void *memset(void *dst, int c, unsigned int n);
int strlen(const char *s);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, int n);

void mw_sfd_start_ex(MwsfdPly *ply);
void mwsfd_InitForStart(MwsfdPly *ply);
int mwPlySfdStandby(MwsfdPly *ply);
void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct);
void mwply_SetFnameAll(MwsfdPly *ply, char *fname);
void mwply_SetFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);
void mwply_SetAfsRange(MwsfdPly *ply, int dir, int ofst);

int mwPlySfdStandby(MwsfdPly *ply);

int mwPlySfdStart(MwsfdPly *ply);

void mwPlySfdGetWritePtr(MwsfdPly *ply, char **data, int *len, int *tailLen);

void mwPlySfdAddWritePtr(MwsfdPly *ply, int len1, int len2);

int mwPlyIsPause(MwsfdPly *ply);

void mwPlyTermSupply(MwsfdPly *ply);

void mw_sfd_start_ex(MwsfdPly *ply);


// src: DW4 src/cri/mwsfply.c mwsfd_InitForStart
void mwsfd_InitForStart(MwsfdPly *ply) {
    /* matching construct: variant search — stmt order [1, 0]; the unit compiler keeps independent
     * stores in source order, so the statements follow the retail store order */
    ply->limit = 0;
    ply->count = 0;
}

void mwPlyStartFname(MwsfdPly *ply, char *fname);

void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct);


extern char D_00220DA0[];
// src: DW4 src/cri/mwsfply.c mwSfdStartMem
void mwSfdStartMem(MwsfdPly *ply, char *buf, int size) {
    SfdSj *sj;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220DA0 /* "E1122610 mwSfdStartMem: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    ply->memSj->vtbl->destroy(ply->memSj);
    sj = SJMEM_Create(buf, size);
    ply->memSj = sj;
    ply->sj = sj;
    ply->memBuf = buf;
    ply->memSize = size;
    mw_sfd_start_ex(ply);
    MWSFCRE_SetSupplySj(ply);
}


extern char D_00220DD0[];
// src: DW4 src/cri/mwsfply.c mwSfdStartSj
void mwSfdStartSj(MwsfdPly *ply, SfdSj *sj) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220DD0 /* "E1122609 mwSfdStartSj: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    ply->sj = sj;
    ply->srcType = 2;
    ply->srcBuf = 0;
    ply->srcSize = 0;
    ply->srcXSize = 0;
    mw_sfd_start_ex(ply);
    MWSFCRE_SetSupplySj(ply);
}

void mwSfdStopDec(MwsfdPly *ply);

void mwSfdStop(MwsfdPly *ply);

void mwSfdPause(MwsfdPly *ply, int sw);

void mwPlyStartAfs(MwsfdPly *ply, int dir, int ofst);

void MWSFPLY_SetFlowLimit(MwsfdPly *ply);

void mwPlyChkSupply(MwsfdPly *ply);


extern char D_00220EE0[];
// src: DW4 src/cri/mwsfply.c MWSFPLY_RecordFname
void MWSFPLY_RecordFname(MwsfdPly *ply, const char *fname) {
    if (ply->fnameMax < strlen(fname)) {
        MWSFSVM_Error(D_00220EE0 /* "E211121: filename is longer." */);
        strncpy(ply->fname, fname, ply->fnameMax);
        return;
    }
    strcpy(ply->fname, fname);
}

void mwply_SetFnameAll(MwsfdPly *ply, char *fname);

void mwply_SetFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);

void mwply_SetAfsRange(MwsfdPly *ply, int dir, int ofst);

void mwply_OpenSctRange(MwsfdNameObj *obj, int first, unsigned int size);

void mwPlyStartFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);
