// cc: ee-gcc2.96 -O2 -G0
/* CRI Sofdec server callbacks. */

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

extern int mwsfsvr_vsync_svr_id;

void MWSFSVR_CheckForceSvrBdr(MwsfdPly *ply);
void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw);
int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);
int MWSFD_GetReqSvrBdrLib(void);
int mwsfd_ExecSvrHndl(MwsfdPly *ply);
int MWSFSVR_GetMwsfdSvrFlg(void);

// src: DW4 src/cri/mwsfsvr.c MWSFSVM_EntryVfunc
void MWSFSVM_EntryVfunc(SvmSvrFunc fn, void *obj) {
    mwsfsvr_vsync_svr_id = SVM_SetCbSvr(SVM_SVR_VSYNC, fn, obj);
}

void mwsfsvr_VsyncBegin(void *obj);
void mwsfsvr_VsyncEnd(void *obj);

void mwsfsvr_VsyncBegin(void *obj);

void mwsfsvr_VsyncEnd(void *obj);

void mwl_callErrCb(const char *msg);

void mwl_callErrCb(const char *msg);

void mwsfsvr_ExecForceSvrBdr(MwsfdPly *ply);

void MWSFSVR_CheckForceSvrBdr(MwsfdPly *ply);

void mwsfsvr_ExecForceSvrBdr(MwsfdPly *ply);

int mwsfsvr_StartStm(MwsfdPly *ply);
void mwply_CheckPrepared(MwsfdPly *ply);
void mwply_ApplyCompoMode(MwsfdPly *ply);

void mwply_ApplyCompoMode(MwsfdPly *ply);

void mwply_CheckPreparedSst(MwsfdPly *ply);
void mwply_CheckPreparedStm(MwsfdPly *ply);

void mwply_CheckPrepared(MwsfdPly *ply);

void mwply_CheckPreparedSst(MwsfdPly *ply);

void mwply_CheckPreparedStm(MwsfdPly *ply);

int mwsfsvr_StartStm(MwsfdPly *ply);

void mwsfsvr_CheckStmErr(MwsfdPly *ply);

void mwsfsvr_CheckStmErr(MwsfdPly *ply);

int mwsfsvr_IsDecSvr(void);
int mwsfsvr_ExecVsync(void *obj);
int mwsfsvr_ExecServer(void *obj);

int mwsfsvr_IsDecSvr(void);

void mwsfsvr_VsyncProc(void);

int mwsfsvr_ExecVsync(void *obj);

void mwsfsvr_VsyncProc(void);

int mwsfsvr_ExecServer(void *obj);

int mwPlyExecSvrHndl(MwsfdPly *ply);

int mwsfd_ExecSvrHndl(MwsfdPly *ply);

int MWSFSVR_GetMwsfdSvrFlg(void);

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);

void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw);

int MWSFD_GetReqSvrBdrLib(void);
