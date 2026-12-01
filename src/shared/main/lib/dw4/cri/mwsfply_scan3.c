// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define MWSST_Restart MWSST_Reset
#define mwsfsfx_ResetAddInf MWSFTAG_InitTagInf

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

void MWSFFRM_ClearColAdj(MwsfdPly *ply);


extern char D_00220CE0[];
extern char D_00220D10[];
// src: DW4 src/cri/mwsfply.c mw_sfd_start_ex
void mw_sfd_start_ex(MwsfdPly *ply) {
    void *input;

    MWSFLIB_GetLibWorkPtr();
    if (ply->sfd != 0) {
        if (MWSFCRE_ResetSfdHn(ply) != 0) {
            MWSFSVM_Error(D_00220CE0 /* "E0203263: mw_sfd_start_ex: RESET failed." */);
            return;
        }
        MWSST_Restart(ply);
        MWSFFRM_ClearColAdj(ply); /* Outbreak's order: no picture log */
        MWSFTAG_ResetAinfSj(ply);
        if (MWSFTAG_SetAinfSj(ply) != 0) {
            MWSFSVM_Error(D_00220D10 /* "E201213 mw_sfd_start_ex: can't set AddInfSJ" */);
            return;
        }
        mwsfsfx_ResetAddInf(ply);
    }
    mwsfd_InitForStart(ply);
    mwPlySfdStandby(ply);
    mwSfdPause(ply, ply->pause);
    input = &ply->sst;
    mwsst_Pause(input, 1);
    mwsst_Start(input);
    ply->numSkipDisp = 0;
    ply->linkPrev = 0;
    ply->stat = 1;
}

void mwsfd_InitForStart(MwsfdPly *ply);

void mwPlyStartFname(MwsfdPly *ply, char *fname);

void mwSfdStartFnameSub(MwsfdPly *ply, char *fname, int ofst, int nsct);

void mwSfdStartMem(MwsfdPly *ply, char *buf, int size);

void mwSfdStartSj(MwsfdPly *ply, SfdSj *sj);

void mwSfdStopDec(MwsfdPly *ply);

void mwSfdStop(MwsfdPly *ply);

void mwSfdPause(MwsfdPly *ply, int sw);

void mwPlyStartAfs(MwsfdPly *ply, int dir, int ofst);

void MWSFPLY_SetFlowLimit(MwsfdPly *ply);

void mwPlyChkSupply(MwsfdPly *ply);

void MWSFPLY_RecordFname(MwsfdPly *ply, const char *fname);

void mwply_SetFnameAll(MwsfdPly *ply, char *fname);

void mwply_SetFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);

void mwply_SetAfsRange(MwsfdPly *ply, int dir, int ofst);

void mwply_OpenSctRange(MwsfdNameObj *obj, int first, unsigned int size);

void mwPlyStartFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);
