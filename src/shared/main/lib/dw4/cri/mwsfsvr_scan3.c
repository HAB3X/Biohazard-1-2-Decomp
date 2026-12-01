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

extern enum {
    SVM_SVR_VINT = 0,
    SVM_SVR_VSYNC = 2,
    SVM_SVR_MAIN = 5,
    SVM_SVR_MWIDLE = 6
};

int mwPlyExecSvrHndl(MwsfdPly *ply);

extern int mwsfsvr_vint_svr_id;
extern int mwsfsvr_vsync_svr_id;
extern int mwsfsvr_mwidle_svr_id;
extern int mwsfsvr_main_svr_id;
extern int mwsfsvr_vsync_cnt;

extern volatile int mwsfsvr_vsync_cnt2;
extern MwsfdPly *mwsfsvr_cur_ply;
extern char mwsfd_err_msg[256];

void MWSFSVR_CheckForceSvrBdr(MwsfdPly *ply);
void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw);
int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);
int MWSFD_GetReqSvrBdrLib(void);
int mwsfd_ExecSvrHndl(MwsfdPly *ply);
int MWSFSVR_GetMwsfdSvrFlg(void);

void MWSFSVM_Init(void);

void MWSFSVM_Finish(void);

void MWSFSVM_EntryVint(void (*fn)(void *obj), void *obj);

void MWSFSVM_DeleteVint(void);

void MWSFSVM_EntryVfunc(SvmSvrFunc fn, void *obj);

void MWSFSVM_EntryIdVfunc(int id, SvmSvrFunc fn, void *obj);

void MWSFSVM_DeleteVfunc(void);

void MWSFSVM_EntryIdleFunc(SvmSvrFunc fn, void *obj);

void MWSFSVM_DeleteIdleFunc(void);

void MWSFSVM_EntryMainFunc(SvmSvrFunc fn, void *obj);

void MWSFSVM_DeleteMainFunc(void);

void mwsfsvr_VsyncBegin(void *obj);
void mwsfsvr_VsyncEnd(void *obj);

void mwsfsvr_SetVsyncHooks(void);

void mwsfsvr_DelVsyncHooks(void);

void mwsfsvr_VsyncBegin(void *obj);

void mwsfsvr_VsyncEnd(void *obj);

int mwsfsvr_LockVar(void);

void mwsfsvr_UnlockVar(void);

int mwsfsvr_LockRsc(void);

void mwsfsvr_UnlockRsc(void);

int mwsfsvr_LockDev(void);

void mwsfsvr_UnlockDev(void);

int MWSFSVM_Lock(void);

void mwsfsvr_UnlockEtc(void);

int MWSFSVM_Unlock(int *flag);

void mwl_callErrCb(const char *msg);

void MWSFSVM_Error(const char *format, ...);

void MWSFSVM_GotoIdleBorder(void);

void mwPlyEntryErrFn(void (*fn)(void *obj, const char *msg), void *obj);

void mwl_callErrCb(const char *msg);

int MWSFSVR_IsEndDec(void);

void mwsfsvr_ExecForceSvrBdr(MwsfdPly *ply);

void MWSFSVR_CheckForceSvrBdr(MwsfdPly *ply);

void mwsfsvr_ExecForceSvrBdr(MwsfdPly *ply);

int mwsfsvr_StartStm(MwsfdPly *ply);
void mwply_CheckPrepared(MwsfdPly *ply);
void mwply_ApplyCompoMode(MwsfdPly *ply);

void mwply_UpdateStat(MwsfdPly *ply);

void mwply_ApplyCompoMode(MwsfdPly *ply);

void mwply_CheckPreparedSst(MwsfdPly *ply);
void mwply_CheckPreparedStm(MwsfdPly *ply);

void mwply_CheckPrepared(MwsfdPly *ply);

extern const char mwply_lnk_err_msg[];

void mwply_CheckPreparedSst(MwsfdPly *ply);

void mwply_CheckPreparedStm(MwsfdPly *ply);

int mwsfsvr_StartStm(MwsfdPly *ply);

void mwlSfdExecDecSvrPlaying(MwsfdPly *ply);

void mwsfsvr_CheckStmErr(MwsfdPly *ply);

int mwSfdExecDecSvrHndl(MwsfdPly *ply);

void mwsfsvr_CheckStmErr(MwsfdPly *ply);

int mwsfsvr_IsDecSvr(void);
int mwsfsvr_ExecVsync(void *obj);
int mwsfsvr_ExecServer(void *obj);

int mwsfsvr_VsyncSvr(void *obj);

int mwsfsvr_MainSvr(void *obj);

int mwsfsvr_IdleSvr(void *obj);

int mwsfsvr_IsDecSvr(void);

void mwsfsvr_VsyncProc(void);

int MWSFSVM_LockSync(void);

int mwsfsvr_ExecVsync(void *obj);

void mwsfsvr_VsyncProc(void);

void mwsfsvr_SetSvrHooks(void (*preFn)(void *obj), void *preObj, void (*postFn)(void *obj), void *postObj);

void mwsfsvr_CallPreSvr(void);

void mwsfsvr_CallPostSvr(void);

void mwsfsvr_SetIdleHook(void (*fn)(void *obj), void *obj);

void mwsfsvr_CallIdle(void);


/* one pass of the server: with the server lock taken, runs every player's server step between the
 * pre and post callbacks, then calls the idle callback when SFD has nothing left to do and no
 * caller waits. Returns whether SFD still has work. */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_ExecServer
int mwsfsvr_ExecServer(void *obj) {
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

int mwsfd_ExecSvrHndl(MwsfdPly *ply);

int MWSFSVR_Vint(void);

void mwsfsvr_Exec(void);

void MWSFSVR_SetMwsfdSvrFlg(int lock);

int MWSFSVR_GetMwsfdSvrFlg(void);

void MWSFSVR_SetHnMwplySvrFlg(MwsfdPly *ply, int sw);

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);

void MWSFSVR_SetHnSfdSvrFlg(MwsfdPly *ply, int sw);

int MWSFSVR_GetHnSfdSvrFlg(MwsfdPly *ply);

int MWSFSVR_IsSvrBdrHndl(MwsfdPly *ply);

void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw);

int MWSFD_GetReqSvrBdrHn(MwsfdPly *ply);

int MWSFD_GetReqSvrBdrLib(void);

int mwPlyIsSvrBdr(void);

void mwlSfdSleepDecSvr(MwsfdPly *ply);
