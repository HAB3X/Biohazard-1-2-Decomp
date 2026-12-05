// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);

int MWSFD_GetReqSvrBdrLib(void);

int mwsfd_ExecSvrHndl(MwsfdPly *ply);

void MWSFSVM_Error(const char *format, ...);

/* matching construct: volatile on the in-use word (approved, #mwsfd-handle-used): retail reads used
 * after the NULL test, not in its delay slot */
extern char D_002221C8[];

// src: DW4 src/cri/mwsfsvr.c mwPlyExecSvrHndl
int mwPlyExecSvrHndl(MwsfdPly *ply)  {
    int used;

    if (mwsfd_init_flag != 1) {
        return 0;
    }
    if (ply == 0) {
        MWSFSVM_Error(D_002221C8 /* "E1071901 mwPlyExecSvrHndl: NULL handle." */);
        return 0;
    }
    used = *(volatile int *)&ply->used;
    if (used != mwsfd_init_flag) {
        return 0;
    }
    if (MWSFSVR_GetHnMwplySvrFlg(ply) == used) {
        return 0;
    }
    if (MWSFD_GetReqSvrBdrLib() == used) {
        return 0;
    }
    return mwsfd_ExecSvrHndl(ply);
}

int mwsfd_ExecSvrHndl(MwsfdPly *ply);

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);

int MWSFD_GetReqSvrBdrLib(void);
