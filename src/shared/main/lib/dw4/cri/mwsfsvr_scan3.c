// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/svm.h"
#include "dw4/newlib/newlib_stdio.h"

int mwPlyExecSvrHndl(MwsfdPly *ply);

int MWSFSVM_Unlock(int *flag);

int mwsfsvr_ExecServer(void *obj);

void mwsfsvr_CallPreSvr(void);

void mwsfsvr_CallPostSvr(void);

/* one pass of the server: with the server lock taken, runs every player's server step between the
 * pre and post callbacks, then calls the idle callback when SFD has nothing left to do and no
 * caller waits. Returns whether SFD still has work. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_ExecServer
int mwsfsvr_ExecServer(void *obj)  {
    MwsfdWork *work;
    MwsfdPly *ply;
    int i;
    int result;
    int on;

    if (mwsfd_init_flag != 1)
        return 0;
    work = MWSFLIB_GetLibWorkPtr();
    if (MWSFSVM_Unlock(&work->svrLock) == 0)
        return 0;
    ply = work->ply;
    mwsfsvr_CallPreSvr();
    for (i = 7; i >= 0; i--) {
        if (ply != 0) {
            mwPlyExecSvrHndl(ply);
        }
        ply++;
    }
    MWSFSVR_SetMwsfdSvrFlg(0);
    result = SFD_IsSvrDone() != 1;
    mwsfsvr_CallPostSvr(); /* Outbreak's calls no idle function */
    return result;
}

int mwPlyExecSvrHndl(MwsfdPly *ply);

void MWSFSVR_SetMwsfdSvrFlg(int lock);
