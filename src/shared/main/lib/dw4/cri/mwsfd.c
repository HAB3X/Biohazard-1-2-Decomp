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

extern int mwsfd_init_cnt;

extern int mwsfd_err_mwsfdhn;

void mwsflib_LscErrFunc(void *obj, const char *msg);

void mwsflib_SetDefCond(MwsfdInitPrm *prm);

int mwPlySfdFinish(void);

MwsfdWork *MWSFLIB_GetLibWorkPtr(void);

/* the SFD error callback: reports the message, ignoring the context */
// src: DW4 src/cri/mwsfd.c mwsflib_LscErrFunc
void mwsflib_LscErrFunc(void *obj, const char *msg)  {
    MWSFSVM_Error(msg);
}

void mwPlyInitSfdFx(MwsfdInitPrm *iprm);

// src: DW4 src/cri/mwsfd.c MWSFD_SetUsePicUsr
void MWSFD_SetUsePicUsr(int enable)  {
    MWSFLIB_GetLibWorkPtr()->picUsrEnable = enable;
}

// src: DW4 src/cri/mwsfd.c MWSFD_GetUsePicUsr
int MWSFD_GetUsePicUsr(void)  {
    return MWSFLIB_GetLibWorkPtr()->picUsrEnable;
}

// src: DW4 src/cri/mwsfd.c MWSFD_SetPauseBdr
void MWSFD_SetPauseBdr(int wait)  {
    MWSFLIB_GetLibWorkPtr()->waitSvrOnStart = wait;
}

// src: DW4 src/cri/mwsfd.c MWSFD_GetPauseBdr
int MWSFD_GetPauseBdr(void)  {
    return MWSFLIB_GetLibWorkPtr()->waitSvrOnStart;
}

// src: DW4 src/cri/mwsfd.c mwsflib_SetDefCond
void mwsflib_SetDefCond(MwsfdInitPrm *prm)  {
    MWSFD_SetCond(0, 27, (int)prm->vhz);
    MWSFD_SetCond(0, 7, 1);
}

// src: DW4 src/cri/mwsfd.c mwPlyResetSfdFx
void mwPlyResetSfdFx(MwsfdInitPrm *iprm)  {
    if (mwsfd_init_cnt != 0) {
        mwsfd_init_cnt = 0;
        mwPlyInitSfdFx(iprm);
    }
}

// src: DW4 src/cri/mwsfd.c mwPlySfdFinish
int mwPlySfdFinish(void)  {
    SFD_Finish();
    return 0;
}

// src: DW4 src/cri/mwsfd.c MWSFD_GetErrMwplyHn
int MWSFD_GetErrMwplyHn(void)  {
    return mwsfd_err_mwsfdhn;
}

// src: DW4 src/cri/mwsfd.c MWSFLIB_SetSeekFlg
void MWSFLIB_SetSeekFlg(int flag)  {
    MWSFLIB_GetLibWorkPtr()->workFlag = flag;
}

// src: DW4 src/cri/mwsfd.c MWSFLIB_GetSeekFlg
int MWSFLIB_GetSeekFlg(void)  {
    return MWSFLIB_GetLibWorkPtr()->workFlag;
}
