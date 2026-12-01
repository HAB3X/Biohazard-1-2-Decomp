// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/cri_mwsfd.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sj.h"

#define SFD_VERSION_WORK 14072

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


/* the SFD error callback: reports the message, ignoring the context */
// src: DW4 src/cri/mwsfd.c mwsflib_LscErrFunc
void mwsflib_LscErrFunc(void *obj, const char *msg) {
    MWSFSVM_Error(msg);
}

void mwPlyInitSfdFx(MwsfdInitPrm *iprm);

void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm);

void mwsflib_InitLibWork(MwsfdInitPrm *iprm);


// src: DW4 src/cri/mwsfd.c MWSFD_SetUsePicUsr
void MWSFD_SetUsePicUsr(int enable) {
    MWSFLIB_GetLibWorkPtr()->picUsrEnable = enable;
}


// src: DW4 src/cri/mwsfd.c MWSFD_GetUsePicUsr
int MWSFD_GetUsePicUsr(void) {
    return MWSFLIB_GetLibWorkPtr()->picUsrEnable;
}


// src: DW4 src/cri/mwsfd.c MWSFD_SetPauseBdr
void MWSFD_SetPauseBdr(int wait) {
    MWSFLIB_GetLibWorkPtr()->waitSvrOnStart = wait;
}


// src: DW4 src/cri/mwsfd.c MWSFD_GetPauseBdr
int MWSFD_GetPauseBdr(void) {
    return MWSFLIB_GetLibWorkPtr()->waitSvrOnStart;
}


// src: DW4 src/cri/mwsfd.c mwsflib_SetDefCond
void mwsflib_SetDefCond(MwsfdInitPrm *prm) {
    MWSFD_SetCond(0, 27, (int)prm->vhz);
    MWSFD_SetCond(0, 7, 1);
}


// src: DW4 src/cri/mwsfd.c mwPlyResetSfdFx
void mwPlyResetSfdFx(MwsfdInitPrm *iprm) {
    if (mwsfd_init_cnt != 0) {
        mwsfd_init_cnt = 0;
        mwPlyInitSfdFx(iprm);
    }
}

void mwPlyFinishSfdFx(void);

int MWSFLIB_SetErrCode(int code);

int MWSFD_GetErrCode(void);

int mwPlySfdInit(int arg);


// src: DW4 src/cri/mwsfd.c mwPlySfdFinish
int mwPlySfdFinish(void) {
    SFD_Finish();
    return 0;
}

void MWSFLIB_SfdErrFunc(void *obj, int code);


// src: DW4 src/cri/mwsfd.c MWSFD_GetErrMwplyHn
int MWSFD_GetErrMwplyHn(void) {
    return mwsfd_err_mwsfdhn;
}


// src: DW4 src/cri/mwsfd.c MWSFLIB_SetSeekFlg
void MWSFLIB_SetSeekFlg(int flag) {
    MWSFLIB_GetLibWorkPtr()->workFlag = flag;
}


// src: DW4 src/cri/mwsfd.c MWSFLIB_GetSeekFlg
int MWSFLIB_GetSeekFlg(void) {
    return MWSFLIB_GetLibWorkPtr()->workFlag;
}

void mwply_SetTimeFn(MwsfdPly *ply, int a, int b, int c);

void mwply_ExecTime(MwsfdPly *ply);
