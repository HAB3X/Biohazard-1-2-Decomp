// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define MWSFSEE_ChkSupply func_0015F7F8
#define mwlSfdExecDecSvrPlaying func_00163930
#define mwply_UpdateStat func_00163628
#define mwsfsvr_CheckStmErr func_00163A30
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00163628 mwlSfdExecDecSvrPrep
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00163930 mwlSfdExecDecSvrPlaying
#endif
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

void mwply_UpdateStat(MwsfdPly *ply);

void mwlSfdExecDecSvrPlaying(MwsfdPly *ply);

void mwsfsvr_CheckStmErr(MwsfdPly *ply);

// src: DW4 src/cri/mwsfsvr.c mwSfdExecDecSvrHndl
int mwSfdExecDecSvrHndl(MwsfdPly *ply)  {
    switch (ply->stat) {
    case 1:
        mwply_UpdateStat(ply);
        break;
    case 2:
        mwlSfdExecDecSvrPlaying(ply);
        break;
    case 0:
    case 3:
    case 4:
    default:
        break;
    }
    mwsfsvr_CheckStmErr(ply);
    MWSFSEE_ChkSupply(ply);
    return 0;
}

void mwsfsvr_CheckStmErr(MwsfdPly *ply);
