// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define mwply_vtbl mwsfd_if
#define E1122612_mwPlyCreateSofdec_cprm_is_NULL D_002205D0
#define E4061801_mwPlyCreateSofdec_Number_of_MWPLY_handles D_00220600
#define E2053006_mwPlyCreateSofdec_Didnt_set_malloc_free D_00220630
#define E2012_mwPlyCreate_cant_create_SFD D_00220670
#define E2013_mwPlyCreate_cant_create_SJ D_00220698
#define E2020_mwPlyCreate_cant_create_SJ D_002206C0
#define E201185_cant_create_SfxHn D_002206E8
#define E201212_mwPlyCreate_cant_set_AddInfSJ D_00220708
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/stddef.h"
#include "dw4/cri/sfd.h"

extern MwsfdPlyVtbl mwply_vtbl;
extern char E1122612_mwPlyCreateSofdec_cprm_is_NULL[];
extern char E4061801_mwPlyCreateSofdec_Number_of_MWPLY_handles[];
extern char E2053006_mwPlyCreateSofdec_Didnt_set_malloc_free[];
extern char E2012_mwPlyCreate_cant_create_SFD[];
extern char E2013_mwPlyCreate_cant_create_SJ[];
extern char E2020_mwPlyCreate_cant_create_SJ[];
extern char E201185_cant_create_SfxHn[];
extern char E201212_mwPlyCreate_cant_set_AddInfSJ[];


/* Creates a movie player: finds a free handle, builds its Sofdec decoder, stream joints, stream manager, command
   list, effects and tag handles, and returns it (null with the reason printed when any step fails). The same code as
   DW4's mwPlyCreateSofdec; Outbreak's sets less (no sprite callback, picture log or sync flag). */
// src: DW4 src/cri/mwsfcre.c mwPlyCreateSofdec
MwsfdPly *mwPlyCreateSofdec(MwsfdCreInf *cprm) {
    MwsfdWork *work;
    MwsfdInitPrm *prm;
    MwsfdPly *ply;
    void *sfd;
    int sjb;
    int sib;
    int vib;
    int aib;
    int adxibuf;
    int adxwk;
    int i;
    struct SfxHn *sfx;

    if (cprm == 0) {
        MWSFSVM_Error(E1122612_mwPlyCreateSofdec_cprm_is_NULL);
        return 0;
    }
    if (mwsfcre_CheckCprm(cprm) != 1) {
        return 0;
    }
    work = MWSFLIB_GetLibWorkPtr();
    prm = &work->prm;
    for (i = 0; i < MWSFD_NPLY; i++) {
        ply = &work->ply[i];
        if (*(volatile int *)&ply->used == 0) {
            break;
        }
    }
    if (i == MWSFD_NPLY) {
        MWSFLIB_SetErrCode(-11);
        MWSFSVM_Error(E4061801_mwPlyCreateSofdec_Number_of_MWPLY_handles);
        return 0;
    }
    if (mwsfcre_IsOkUsrMalloc(cprm) == -1) {
        MWSFSVM_Error(E2053006_mwPlyCreateSofdec_Didnt_set_malloc_free);
        return 0;
    }
    if (ply != 0) {
        memset(ply, 0, sizeof(MwsfdPly));
    }
    mwsfcre_InitMemMng(ply, cprm);
    ply->cre = *cprm;
    sfd = mwsfcre_CreateSfd(ply, cprm);
    ply->sfd = sfd;
    if (sfd == 0) {
        MWSFSVM_Error(E2012_mwPlyCreate_cant_create_SFD);
        mwSfdDestroy(ply);
        return 0;
    }
    mwsfcre_AttachPicUsrBuf(ply);
    mwsfcre_CalcWorkStmBuf(cprm, &sjb, &sib, &vib, &aib, &adxibuf, &adxwk);
    MWSFCRE_SetCondSfd(ply, cprm, prm->dispCycle, prm->dispLatency);
    ply->defSj = mwsfcre_CreateSj(ply);
    if (ply->defSj == 0) {
        MWSFSVM_Error(E2013_mwPlyCreate_cant_create_SJ);
        mwSfdDestroy(ply);
        return 0;
    }
    ply->memSj = SJMEM_Create(0, 0);
    if (ply->memSj == 0) {
        MWSFSVM_Error(E2020_mwPlyCreate_cant_create_SJ);
        mwSfdDestroy(ply);
        return 0;
    }
    ply->sjbSize = sjb;
    ply->vtbl = &mwply_vtbl;
    ply->rsvMade = 1;
    ply->execFlg = 0;
    ply->stat = MWSFD_STAT_STOP;
    ply->compoMode = cprm->addInfMode;
    if (SFD_GetTrHn(sfd, 3, (int *)&ply->adxt) != 0) {
        ply->adxt = 0;
    }
    ply->rsvMade2 = 1;
    ply->linkReq = 0;
    ply->linkPrev = 0;
    ply->pause = 0;
    ply->pad119 = 0;
    ply->waitingSvr = 0;
    MWSFSVR_SetHnMwplySvrFlg(ply, 0);
    MWSFSVR_SetHnSfdSvrFlg(ply, 0);
    ply->frmSync = 0;
    ply->numSkipDisp = 0;
    ply->stm = MWSTM_Create(ply->defSj);
    if (ply->stm == 0) {
        mwSfdDestroy(ply);
        return 0;
    }
    MWSFPLY_SetFlowLimit(ply);
    ply->lsc = LSC_Create(ply->defSj);
    ply->nEntry = 0;
    LSC_SetStmHndl(ply->lsc, ply->stm);
    if (mwsfcre_MallocCompoWork(ply) == -1) {
        mwSfdDestroy(ply);
        return 0;
    }
    sfx = MWSFSFX_Create((int)ply->sfxWork, ply->sfxWorkSize, cprm->maxWidth, cprm->maxHeight);
    if (sfx == 0) {
        MWSFSVM_Error(E201185_cant_create_SfxHn);
        mwSfdDestroy(ply);
        return 0;
    }
    ply->sfx = sfx;
    MWSFSFX_SetCompoMode(ply, ply->cre.addInfMode);
    ply->addInfSj = MWSFTAG_CreateAinfSj(ply);
    if (MWSFTAG_SetAinfSj(ply) != 0) {
        MWSFSVM_Error(E201212_mwPlyCreate_cant_set_AddInfSJ);
        mwSfdDestroy(ply);
        return 0;
    }
    MWSFTAG_InitTagInf(ply);
    ply->used = 1;
    return ply;
}
