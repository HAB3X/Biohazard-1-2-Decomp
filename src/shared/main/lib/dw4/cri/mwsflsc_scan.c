// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"

void mwPlyEntryFname(MwsfdPly *ply, const char *fname);

void mwPlyStartSeamless(MwsfdPly *ply);

void mwPlySetLpFlg(MwsfdPly *ply, int loop);

void mwPlyStartFnameLp(MwsfdPly *ply, const char *fname);

void mwPlyReleaseSeamless(MwsfdPly *ply);

void mwPlyReleaseLp(MwsfdPly *ply);

void mwPlyReleaseSeamless(MwsfdPly *ply);

int mwPlyGetNumSlFiles(MwsfdPly *ply);

void mwPlyEntryAfs(MwsfdPly *ply, int patid, int fid);

void mwPlyStartAfsLp(MwsfdPly *ply, int patid, int fid);

void mwPlyEntryFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);

void mwPlyStartFnameRangeLp(MwsfdPly *ply, char *fname, int ofst, int nsct);

int MWSFLSC_GetStmId(MwsfdPly *ply, int no);
char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id);

char *mwPlyGetSlFname(MwsfdPly *ply, int no);

int MWSFLSC_GetStat(MwsfdPly *ply);

int MWSFLSC_GetStmId(MwsfdPly *ply, int no);

char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id);

int MWSFLSC_GetStmStat(MwsfdPly *ply, int id);

int MWSFLSC_GetStmRdSct(MwsfdPly *ply, int id);

int MWSFLSC_IsFsStatErr(LscObj *lsc);

void MWSFLSC_SetFlowLimit(MwsfdPly *ply, int min);

void MWSFLSC_GetFlowLimit(MwsfdPly *ply, int *min);


/* takes the handle untyped and types it after the check: typed from the start, GCC keeps the
 * switch byte in a register across the store of linkPrev */
extern char D_00222038[];
extern char D_00222068[];
// src: DW4 src/cri/mwsflsc.c mwPlyLinkStm
void mwPlyLinkStm(void *hn, int sw) {
    MwsfdPly *ply;
    void *sfd;

    if (MWSFD_IsEnableHndl(hn) == 0) {
        MWSFSVM_Error(D_00222038 /* "E1122642: mwPlyLinkStm: handle is invalid." */);
        return;
    }
    ply = hn;
    sfd = ply->sfd;
    if (ply->linkReq == 1 && sw == 0)
        ply->linkPrev = 1;
    if (ply->linkReq == 0 && sw == 1 && SFD_SetConcatPlay(sfd) != 0)
        MWSFSVM_Error(D_00222068 /* "E99072101 mwPlyLinkStm: can't link stream" */);
    ply->linkReq = sw;
}

void mwPlyStartSctLp(MwsfdPly *ply, int sct, unsigned int size);
