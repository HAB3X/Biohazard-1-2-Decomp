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

void mwsfsvr_VsyncEnd(void *obj);

void mwsfsvr_VsyncEnd(void *obj);

void MWSFSVM_Error(const char *format, ...);

/* while a link switch-off is pending, waits for the last seamless file and terminates the supply */
extern char D_00222180[];

// src: DW4 src/cri/mwsfsvr.c mwlSfdExecDecSvrPlaying
void mwlSfdExecDecSvrPlaying(MwsfdPly *ply)  {
    void *sfd = ply->sfd;

    if (ply->linkPrev == 1) {
        if (LSC_GetNumStm(ply->lsc) == 0) {
            if (SFD_TermSupply(sfd) != 0) {
                MWSFSVM_Error(D_00222180 /* "E99072102 mwlSfdExecDecSvrPlaying: can't term" */);
            }
            ply->linkPrev = 0;
        }
    } /* Outbreak's checks no supply here */
    if (SFD_GetHnStat(sfd) == 6) {
        ply->stat = 3;
    }
}

int mwsfsvr_ExecVsync(void *obj);

void mwsfsvr_VsyncProc(void);

int MWSFSVM_LockSync(void);

/* Outbreak's runs the vsync step under the server's sync lock */
// src: DW4 src/cri/mwsfsvr.c mwsfsvr_ExecVsync
int mwsfsvr_ExecVsync(void *obj)  {
    int lock = MWSFSVM_LockSync();

    mwsfsvr_VsyncProc();
    mwsfsvr_VsyncEnd((void *)lock);
    return 0;
}

void mwsfsvr_VsyncProc(void);
