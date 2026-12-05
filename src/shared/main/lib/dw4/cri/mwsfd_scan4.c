// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sj.h"

extern int mwsfd_init_cnt;

void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm);

int mwPlySfdFinish(void);

MwsfdWork *MWSFLIB_GetLibWorkPtr(void);

// src: DW4 src/cri/mwsfd.c mwsflib_SetSvrFunc
void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm)  {
    MWSFSVM_EntryIdVfunc(2, mwsfsvr_VsyncSvr, 0);
    MWSFSVM_EntryMainFunc(mwsfsvr_MainSvr, 0);
    MWSFSVM_EntryIdleFunc(mwsfsvr_IdleSvr, 0); /* Outbreak's sets no vsync hooks here */
}

/* drops the init count; at zero, finishes every player in use and shuts the libraries down */
// src: DW4 src/cri/mwsfd.c mwPlyFinishSfdFx
void mwPlyFinishSfdFx(void)  {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    MwsfdPly *ply;
    int i;

    if (--mwsfd_init_cnt != 0) {
        return;
    }
    ply = work->ply;
    for (i = 0; i < MWSFD_NPLY; i++) {
        if (ply->used == 1) {
            mwSfdDestroy(ply);
        }
        ply++;
    }
    MWSFSVM_DeleteVfunc(); /* Outbreak's has no vsync hooks or resources to finish */
    MWSFSVM_DeleteMainFunc();
    MWSFSVM_DeleteIdleFunc();
    MWSFSFX_Finish();
    LSC_Finish();
    mwPlySfdFinish();
    ADXT_Finish();
    MWSTM_FinishStatic();
    SJUNI_Finish();
    SJMEM_Finish();
    SJRBF_Finish();
    MWSFSVM_Finish();
}

int mwPlySfdFinish(void);

int MWSFLIB_SetErrCode(int code) {
    char *work = (char *)MWSFLIB_GetLibWorkPtr();

    *(int *)(work + 0x64) = code;
    return code;
}
