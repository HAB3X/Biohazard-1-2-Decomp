// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define ADXM_ExecVsyncFrame ADXM_WaitVsync
#define SFD_VsyncSvr SFD_VbIn
#define mwsfsvr_cur_ply mwsfd_hn_last
#define mwsfsvr_vsync_cnt mwg_field_no
#define mwsfsvr_vsync_cnt2 mwg_vcnt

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


/* lets the server run for up to 10 frames until it is out of the player */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_ExecForceSvrBdr
void mwsfsvr_ExecForceSvrBdr(MwsfdPly *ply) {
    int i;

    for (i = 0; i < 10; i++) {
        MWSFD_SetReqSvrBdrHn(ply, 1);
        ADXM_ExecVsyncFrame();
        MWSFD_SetReqSvrBdrHn(ply, 0);
        if (ply->svrBusy == 0) {
            break;
        }
    }
}

int mwsfsvr_StartStm(MwsfdPly *ply);
void mwply_CheckPrepared(MwsfdPly *ply);
void mwply_ApplyCompoMode(MwsfdPly *ply);

void mwply_UpdateStat(MwsfdPly *ply);

void mwply_ApplyCompoMode(MwsfdPly *ply);

void mwply_CheckPreparedSst(MwsfdPly *ply);
void mwply_CheckPreparedStm(MwsfdPly *ply) __asm__("mwsfsvr_StartSfd");
void mwply_CheckPreparedStm(MwsfdPly *ply);

void mwply_CheckPrepared(MwsfdPly *ply);

extern const char mwply_lnk_err_msg[];

void mwply_CheckPreparedSst(MwsfdPly *ply);


// src: DW4 src/cri/mwsfsvr.c mwply_CheckPreparedStm
void mwply_CheckPreparedStm(MwsfdPly *ply) {
    if (SFD_GetHnStat(ply->sfd) == 3) {
        mwPlySfdStart(ply);
        if (ply->pause == 0) {
            mwSfdPause(ply, 0);
        }
        if (ply->linkReq == 1 && SFD_SetConcatPlay(ply->sfd) != 0) {
            MWSFSVM_Error(mwply_lnk_err_msg);
        }
    }
}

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

int mwsfsvr_ExecVsync(void *obj);


/* counts the frame and runs the SFD vsync server unless another one holds the execution lock;
 * matching construct: volatile on the second counter (approved, #mwsfsvr-vsync-count) */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_VsyncProc
void mwsfsvr_VsyncProc(void) {
    int init;
    int *execLock;

    mwsfsvr_vsync_cnt++;
    mwsfsvr_vsync_cnt2++;
    init = mwsfd_init_flag;
    if (init == 1) {
        execLock = &MWSFLIB_GetLibWorkPtr()->execLock;
        if (MWSFSVM_Unlock(execLock) != 0) {
            if (mwsfd_init_flag == init) {
                SFD_VsyncSvr();
            }
            *execLock = 0;
        }
    }
}

void mwsfsvr_SetSvrHooks(void (*preFn)(void *obj), void *preObj, void (*postFn)(void *obj), void *postObj);

void mwsfsvr_CallPreSvr(void);

void mwsfsvr_CallPostSvr(void);

void mwsfsvr_SetIdleHook(void (*fn)(void *obj), void *obj);

void mwsfsvr_CallIdle(void);

int mwsfsvr_ExecServer(void *obj);

int mwPlyExecSvrHndl(MwsfdPly *ply);


/* one server pass over a player; returns non-zero while its SFD has more to do */
// src: DW4 src/cri/mwsfsvr.c mwsfd_ExecSvrHndl
int mwsfd_ExecSvrHndl(MwsfdPly *ply) {
    void *sfd = ply->sfd;
    int used;

    MWSFSVR_SetHnMwplySvrFlg(ply, 1);
    used = ply->used;
    if (used != 1) {
        MWSFSVR_SetHnMwplySvrFlg(ply, 0);
        return 0;
    }
    mwsfsvr_cur_ply = ply;
    MWSFSVR_SetHnSfdSvrFlg(ply, 1);
    SFD_ExecOne(sfd);
    MWSFSVR_SetHnSfdSvrFlg(ply, 0);
    if (ply->stat == 0) {
        ply->execFlg = 0;
    } else {
        ply->execFlg = used;
        mwSfdExecDecSvrHndl(ply);
    }
    MWSFSVR_SetHnMwplySvrFlg(ply, 0);
    return SFD_IsHnSvrWait(sfd) != 1;
}

int MWSFSVR_Vint(void);

void mwsfsvr_Exec(void);


// src: DW4 src/cri/mwsfsvr.c MWSFSVR_SetMwsfdSvrFlg
void MWSFSVR_SetMwsfdSvrFlg(int lock) {
    MWSFLIB_GetLibWorkPtr()->svrLock = lock;
}

int MWSFSVR_GetMwsfdSvrFlg(void);

void MWSFSVR_SetHnMwplySvrFlg(MwsfdPly *ply, int sw);

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);

void MWSFSVR_SetHnSfdSvrFlg(MwsfdPly *ply, int sw);

int MWSFSVR_GetHnSfdSvrFlg(MwsfdPly *ply);

int MWSFSVR_IsSvrBdrHndl(MwsfdPly *ply);


// src: DW4 src/cri/mwsfsvr.c MWSFD_SetReqSvrBdrHn
void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    ply->waitingSvr = sw;
    work->waitingSvr = sw;
}

int MWSFD_GetReqSvrBdrHn(MwsfdPly *ply);

int MWSFD_GetReqSvrBdrLib(void);

int mwPlyIsSvrBdr(void);

void mwlSfdSleepDecSvr(MwsfdPly *ply);
