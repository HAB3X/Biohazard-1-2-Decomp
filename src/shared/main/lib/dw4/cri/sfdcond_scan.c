// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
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


// src: DW4 src/cri/sfdcond.c SFSET_SetCond
void SFSET_SetCond(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    if (sfset_IsCondValid(hn, index, value) != 0) {
        hn->cond[index] = value;
    }
}

void sfset_SetUsrCond(SfdPly *hn, int index, int value);

int sfset_IsCondValid(SfdPly *hn, int index, int value);

int SFD_GetCond(void *sfd, int index, int *out);

int SFSET_GetCond(void *sfd, int index);

int SFD_GetMvInf(void *sfd, SfdMvInf *out);

int SFD_GetPlyInf(void *sfd, SfdPlyInf *out);


// src: DW4 src/cri/sfdcond.c SFD_GetTmrInf
int SFD_GetTmrInf(SfdPly *hn, SfdTmrInf *inf) {
    int i;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF00011A);
    }
    *inf = hn->tmr;
    for (i = 1; i < 4; i++) {
        inf->tsum[0].sum += inf->tsum[i].sum;
        inf->tsum[0].min = (inf->tsum[i].min < inf->tsum[0].min) ? inf->tsum[i].min : inf->tsum[0].min;
        inf->tsum[0].max = (inf->tsum[0].max < inf->tsum[i].max) ? inf->tsum[i].max : inf->tsum[0].max;
        inf->tsum[0].count += inf->tsum[i].count;
    }
    return 0;
}

int SFD_GetTrHn(void *sfd, int index, int *out);


// src: DW4 src/cri/sfdcond.c SFSET_GetTrHn
void SFSET_GetTrHn(char *ctx, int index, int *out) {
    int *value = ((SfdPly *)(ctx + index * 0x44))->trn[0].hn.obj;
    if (value == 0) {
        *out = 0;
        return;
    }
    *out = *value;
}

int SFD_GetSofdecHeader(SfdPly *hn, char **data, int *size);
