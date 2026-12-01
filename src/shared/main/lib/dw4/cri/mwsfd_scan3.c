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

#define SFD_VERSION_WORK 11136 /* sizeof(SfdPly) in Outbreak */

extern char mwsfd_version[];
extern MwsfdWork mwsfd_work;
extern int mwsfd_init_cnt;
extern int mwsfd_err_mwsfdhn;
extern int mwsfd_err_sfdhn;
extern SfdInitPrm mwsfd_sfd_iprm;
extern char mwsfd_sfd_version[];
extern char E011081_mwPlySfdInit_Not_compatible_SFD_Version[];
extern char E1122611_mwPlyInitSfdFx_iprm_is_NULL[];
extern char E2005_mwPlyInitSfdFx_cant_init_GSC[];
extern char ERR20010421A_mwPlyInitSfdFx[];
extern char mwsfd_errfmt_data[];
extern char mwsfd_errfmt_dec[];
extern char mwsfd_errfmt_max_size[];
extern char mwsfd_errfmt_read_buf[];
extern char mwsfd_errfmt_frm_pool[];
extern char mwsfd_errfmt_adxt_num[];
extern char mwsfd_errfmt_other[];
extern char *volatile mwsfd_version_ptr;
extern int mwsfd_err_hist[16];
extern int mwsfd_err_hist_cnt;
extern char mwsfd_err_text[];

extern volatile int mwsfsvr_vsync_cnt2;

void LSC_EntryErrFunc(void (*fn)(void *obj, const char *msg), void *obj);
int mwPlySfdInit(int arg);
void MWSFSVM_EntryIdVfunc(int n, void (*fn)(), int arg);
void MWSFSVM_EntryIdleFunc(void (*fn)(), int arg);
void MWSFSVM_EntryMainFunc(void (*fn)(), int arg);

void mwsflib_LscErrFunc(void *obj, const char *msg);
void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm);
void mwsflib_InitLibWork(MwsfdInitPrm *iprm);
void mwsflib_SetDefCond(MwsfdInitPrm *prm);
int mwPlySfdFinish(void);

char *MWSFD_GetVersionStr(void);

MwsfdWork *MWSFLIB_GetLibWorkPtr(void);

void mwsflib_LscErrFunc(void *obj, const char *msg);

void mwPlyInitSfdFx(MwsfdInitPrm *iprm);

void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm);


/* clears the work area and takes the init parameters, or the defaults (59.94 Hz, display cycle 1,
 * latency 1, no decode server) without them */
// src: DW4 src/cri/mwsfd.c mwsflib_InitLibWork
void mwsflib_InitLibWork(MwsfdInitPrm *iprm) {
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

void MWSFD_SetUsePicUsr(int enable);

int MWSFD_GetUsePicUsr(void);

void MWSFD_SetPauseBdr(int wait);

int MWSFD_GetPauseBdr(void);

void mwsflib_SetDefCond(MwsfdInitPrm *prm);

void mwPlyResetSfdFx(MwsfdInitPrm *iprm);

void mwPlyFinishSfdFx(void);

int MWSFLIB_SetErrCode(int code);

int MWSFD_GetErrCode(void);

int mwPlySfdInit(int arg);

int mwPlySfdFinish(void);

void MWSFLIB_SfdErrFunc(void *obj, int code);

int MWSFD_GetErrMwplyHn(void);

void MWSFLIB_SetSeekFlg(int flag);

int MWSFLIB_GetSeekFlg(void);

void mwply_SetTimeFn(MwsfdPly *ply, int a, int b, int c);

void mwply_ExecTime(MwsfdPly *ply);
