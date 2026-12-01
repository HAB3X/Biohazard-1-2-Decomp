// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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


extern char D_00221FE0[];
extern char D_00222010[];
// src: DW4 src/cri/mwsflsc.c mwPlyGetSlFname
char *mwPlyGetSlFname(MwsfdPly *ply, int no) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221FE0 /* "E1122637: mwPlyGetSlFname: handle is invalid." */);
        return 0;
    }
    if (no < mwPlyGetNumSlFiles(ply)) {
        if (no < 0) {
            MWSFSVM_Error(D_00222010 /* "E10821B : Invalid value of stm_no : %d" */, no);
            return 0;
        }
        return MWSFLSC_GetStmFname(ply, MWSFLSC_GetStmId(ply, no));
    }
    return 0;
}

int MWSFLSC_GetStat(MwsfdPly *ply);

int MWSFLSC_GetStmId(MwsfdPly *ply, int no);

char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id);

int MWSFLSC_GetStmStat(MwsfdPly *ply, int id);

int MWSFLSC_GetStmRdSct(MwsfdPly *ply, int id);

int MWSFLSC_IsFsStatErr(LscObj *lsc);

void MWSFLSC_SetFlowLimit(MwsfdPly *ply, int min);

void MWSFLSC_GetFlowLimit(MwsfdPly *ply, int *min);

void mwPlyLinkStm(void *hn, int sw);

void mwPlyStartSctLp(MwsfdPly *ply, int sct, unsigned int size);
