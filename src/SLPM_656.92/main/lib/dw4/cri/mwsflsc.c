// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define LSC_GetFlowLimit func_0013D080
#define LSC_GetStmFname func_0013CE50
#define LSC_GetStmRdSct func_0013CF80
#define MWSFLSC_GetFlowLimit func_00162788
#define MWSFLSC_GetStat func_001626B8
#define MWSFLSC_GetStmRdSct func_00162718
#define MWSFLSC_GetStmStat func_00162700
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxf.h"

void mwPlyEntryFname(MwsfdPly *ply, const char *fname);

void mwPlyStartSeamless(MwsfdPly *ply);


extern char D_00228A50[];
void mwPlySetLpFlg(MwsfdPly *ply, int loop);

void mwPlyStartFnameLp(MwsfdPly *ply, const char *fname);

void mwPlyReleaseSeamless(MwsfdPly *ply);


extern char D_00228AE0[];
void mwPlyReleaseLp(MwsfdPly *ply);


extern char D_00228B10[];
void mwPlyReleaseSeamless(MwsfdPly *ply);


int mwPlyGetNumSlFiles(MwsfdPly *ply);

void mwPlyEntryAfs(MwsfdPly *ply, int patid, int fid);


extern char D_00228BB0[];
void mwPlyStartAfsLp(MwsfdPly *ply, int patid, int fid);

void mwPlyEntryFnameRange(MwsfdPly *ply, char *fname, int ofst, int nsct);

void mwPlyStartFnameRangeLp(MwsfdPly *ply, char *fname, int ofst, int nsct);

int MWSFLSC_GetStmId(MwsfdPly *ply, int no);
char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id);


extern char D_00228BE0[];
extern char D_00228C10[];
char *mwPlyGetSlFname(MwsfdPly *ply, int no);


// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStat
int MWSFLSC_GetStat(MwsfdPly *ply) {
    return LSC_GetStat(ply->lsc);
}


int MWSFLSC_GetStmId(MwsfdPly *ply, int no);


// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmFname
char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id) {
    return LSC_GetStmFname(ply->lsc, id);
}


// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmStat
int MWSFLSC_GetStmStat(MwsfdPly *ply, int id) {
    return LSC_GetStmStat(ply->lsc, id);
}


// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmRdSct
int MWSFLSC_GetStmRdSct(MwsfdPly *ply, int id) {
    return LSC_GetStmRdSct(ply->lsc, id);
}


/* LSC state 3 is its error state */
int MWSFLSC_IsFsStatErr(LscObj *lsc);

void MWSFLSC_SetFlowLimit(MwsfdPly *ply, int min);


// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetFlowLimit
void MWSFLSC_GetFlowLimit(MwsfdPly *ply, int *min) {
    *min = LSC_GetFlowLimit(ply->lsc);
}

void mwPlyLinkStm(void *hn, int sw);

void mwPlyStartSctLp(MwsfdPly *ply, int sct, unsigned int size);
