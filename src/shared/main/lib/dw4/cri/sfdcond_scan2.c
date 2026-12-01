// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sfset_SetCondAll(int index, int value);
void sfset_SetUsrCond(SfdPly *hn, int index, int value);
int sfset_IsCondValid(SfdPly *hn, int index, int value);
void SFSET_GetTrHn(char *ctx, int index, int *out);

int SFD_GetSvrStat(void);

int SFD_GetHnStat(void *sfd);

int SFD_SetCond(void *sfd, int index, int value);

void sfset_SetCondAll(int index, int value);

void SFSET_SetCond(void *sfd, int index, int value);


// src: DW4 src/cri/sfdcond.c sfset_SetUsrCond
void sfset_SetUsrCond(SfdPly *hn, int index, int value) {
    if (sfset_IsCondValid(hn, index, value) != 0) {
        hn->cond2[index] = value;
    }
}

int sfset_IsCondValid(SfdPly *hn, int index, int value);

int SFD_GetCond(void *sfd, int index, int *out);


// src: DW4 src/cri/sfdcond.c SFSET_GetCond
int SFSET_GetCond(void *sfd, int index) {
    SfdPly *hn = sfd;
    return hn->cond[index];
}

int SFD_GetMvInf(void *sfd, SfdMvInf *out);


// src: DW4 src/cri/sfdcond.c SFD_GetPlyInf
int SFD_GetPlyInf(void *sfd, SfdPlyInf *out) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000119);
    }
    *out = hn->plyInf;
    return 0;
}

int SFD_GetTmrInf(SfdPly *hn, SfdTmrInf *inf);

int SFD_GetTrHn(void *sfd, int index, int *out);

void SFSET_GetTrHn(char *ctx, int index, int *out);

int SFD_GetSofdecHeader(SfdPly *hn, char **data, int *size);
