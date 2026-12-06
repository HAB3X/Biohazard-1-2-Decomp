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

void mwsflib_InitLibWork(MwsfdInitPrm *iprm);

MwsfdWork *MWSFLIB_GetLibWorkPtr(void);

/* clears the work area and takes the init parameters, or the defaults (59.94 Hz, display cycle 1,
 * latency 1, no decode server) without them */
// src: DW4 src/cri/mwsfd.c mwsflib_InitLibWork
void mwsflib_InitLibWork(MwsfdInitPrm *iprm)  {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    MwsfdInitPrm *prm;

    memset(work, 0, sizeof(MwsfdWork));
    MWSFSVR_SetMwsfdSvrFlg(0);
    work->execLock = 0;
    prm = &work->prm;
    if (iprm != 0) {
        prm->vhz = iprm->vhz;
        prm->dispCycle = iprm->dispCycle;
        prm->dispLatency = iprm->dispLatency;
        prm->decSvr = iprm->decSvr;
    } else {
        prm->vhz = 59.94f;
        prm->dispCycle = 1;
        prm->dispLatency = 1;
        prm->decSvr = 0;
    }
    work->picUsrEnable = 1;
    work->waitSvrOnStart = 1;
}

extern char D_00220AE8[], D_00220B10[], D_00220B38[];
extern char *volatile D_0024AA38; /* match: volatile keeps its store before the MWSFSVM_Init call */
extern char mwsfd_ver_str[];
extern int mwsfd_init_cnt;
extern volatile int mwg_vcnt; /* the vertical-sync count: volatile, as the sync handler bumps it */
void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm);
void mwsflib_SetDefCond(MwsfdInitPrm *prm);
void mwsflib_LscErrFunc(void *obj, const char *msg);

/* Starts Sofdec once: the first call sets up the libraries, the work area, the sync count and the default
   conditions; later calls only count. The display latency is lowered by 2 in the caller's parameters. */
// src: DW4 src/cri/mwsfd.c mwPlyInitSfdFx
void mwPlyInitSfdFx(MwsfdInitPrm *iprm)  {
    if (iprm == 0) {
        MWSFSVM_Error(D_00220AE8);
        return;
    }
    D_0024AA38 = mwsfd_ver_str;
    MWSFSVM_Init();
    iprm->dispLatency -= 2;
    if (iprm->dispLatency < 0) {
        iprm->dispLatency = 0;
    }
    if (mwsfd_init_cnt == 0) {
        ADXT_Init();
        SJRBF_Init();
        SJMEM_Init();
        SJUNI_Init();
        if (MWSTM_InitStatic() != 0) {
            MWSFLIB_SetErrCode(-101);
            MWSFSVM_Error(D_00220B10);
        }
        mwsflib_InitLibWork(iprm);
        mwg_vcnt = 0;
        if (mwPlySfdInit((int)(iprm->vhz * 1000.0f + 0.5)) != 0) {
            MWSFSVM_Error(D_00220B38);
        }
        mwsfd_init_flag = 1;
        mwsflib_SetDefCond(iprm);
        LSC_Init();
        LSC_EntryErrFunc(mwsflib_LscErrFunc, 0);
        MWSFSFX_Init();
        mwsflib_SetSvrFunc(iprm);
    }
    mwsfd_init_cnt++;
}
