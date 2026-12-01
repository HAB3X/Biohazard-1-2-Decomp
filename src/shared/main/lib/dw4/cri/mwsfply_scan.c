// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define mwply_SetFnameAll MWSFPLY_ReqStartFname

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

void mwsfd_InitForStart(MwsfdPly *ply);

void mwPlyStartFname(MwsfdPly *ply, char *fname);


// src: DW4 src/cri/mwsfply.c mwSfdStartFnameSub
void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct) {
    ply->sj = ply->defSj;
    mwSfdStopDec(ply);
    mw_sfd_start_ex(ply);
    mwply_SetFnameAll(ply, fname);
    MWSFSEE_StartFnameSub1(ply, ofst, nsct);
    MWSFSEE_StartFnameSub2(ply, ofst, nsct);
}

void mwSfdStartMem(MwsfdPly *ply, char *buf, int size);

void mwSfdStartSj(MwsfdPly *ply, SfdSj *sj);

void mwSfdStopDec(MwsfdPly *ply);


extern char D_00220E20[];
// src: DW4 src/cri/mwsfply.c mwSfdStop
void mwSfdStop(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220E20 /* "E1122602 mwSfdStop: handle is invalid." */);
        return;
    }
    mwSfdStopDec(ply);
    mwPlyLinkStm(ply, 0);
    ply->nEntry = 0;
    LSC_Stop(ply->lsc);
}


extern char D_00220E48[];
extern char D_00220E70[];
extern char D_00220E98[];
extern char D_00220EA0[];
// src: DW4 src/cri/mwsfply.c mwSfdPause
void mwSfdPause(MwsfdPly *ply, int sw) {
    void *sfd;
    int value;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220E48 /* "E1122604 mwSfdPause; handle is invalid." */);
        return;
    }
    sfd = ply->sfd;
    if (ply->pause == 0 && sw == 0)
        return;
    if (MWSFD_GetPauseBdr() == 1 && ply->cre.type == 1) {
        if (SFD_GetCond(sfd, 6, &value) == 0) {
            if (value == 1)
                mwlSfdSleepDecSvr(ply);
        } else
            mwlSfdSleepDecSvr(ply);
    }
    if (SFD_Pause(sfd, sw) != 0) {
        MWSFLIB_SetErrCode(-310);
        MWSFSVM_Error(D_00220E70 /* "E2007 mwSfdPause; can't pause (%s)" */, sw == 1 ? D_00220E98 /* "ON" */ : D_00220EA0 /* "OFF" */);
    }
    mwsst_Pause(&ply->sst, sw);
    ply->pause = sw;
}

void mwPlyStartAfs(MwsfdPly *ply, int dir, int ofst);

void MWSFPLY_SetFlowLimit(MwsfdPly *ply);

void mwPlyChkSupply(MwsfdPly *ply);

void MWSFPLY_RecordFname(MwsfdPly *ply, const char *fname);

void mwply_SetFnameAll(MwsfdPly *ply, char *fname);

void mwply_SetFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);

void mwply_SetAfsRange(MwsfdPly *ply, int dir, int ofst);

void mwply_OpenSctRange(MwsfdNameObj *obj, int first, unsigned int size);

void mwPlyStartFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);
