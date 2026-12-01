// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sfset_SetCondAll(int index, int value);
void sfset_SetUsrCond(SfdPly *hn, int index, int value);
int sfset_IsCondValid(SfdPly *hn, int index, int value);
void SFSET_GetTrHn(char *ctx, int index, int *out);


// src: DW4 src/cri/sfdcond.c SFD_GetSvrStat
int SFD_GetSvrStat(void) {
    return SFPLY_DecideSvrStat();
}


// src: DW4 src/cri/sfdcond.c SFD_GetHnStat
int SFD_GetHnStat(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        sfd_ReportError(0, 0xFF000111);
    }
    return hn->stat;
}


// src: DW4 src/cri/sfdcond.c SFD_SetCond
int SFD_SetCond(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    if (hn == 0) {
        sfset_SetCondAll(index, value);
        sfd_lib.cond[index] = value;
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return sfd_ReportError(0, 0xFF000112);
        }
        SFSET_SetCond(hn, index, value);
        sfset_SetUsrCond(hn, index, value);
    }
    return 0;
}


// src: DW4 src/cri/sfdcond.c sfset_SetCondAll
void sfset_SetCondAll(int index, int value) {
    SfdPly **slots = sfd_lib.hn;
    int i;
    for (i = 0; i < 8; i++) {
        if (slots[i] != 0) {
            SFSET_SetCond(slots[i], index, value);
        }
    }
}

void SFSET_SetCond(void *sfd, int index, int value);

void sfset_SetUsrCond(SfdPly *hn, int index, int value);


// src: DW4 src/cri/sfdcond.c sfset_IsCondValid
int sfset_IsCondValid(SfdPly *hn, int index, int value) {
    if (index == SFD_COND_AUDIO && value == 1 && SFTRN_IsSetup(hn, 3) == 0) {
        return 0;
    }
    if (index == SFD_COND_VIDEO && value == 1 && SFTRN_IsSetup(hn, 2) == 0) {
        return 0;
    }
    return 1;
}


// src: DW4 src/cri/sfdcond.c SFD_GetCond
int SFD_GetCond(void *sfd, int index, int *out) {
    SfdPly *hn = sfd;
    if (hn == 0) {
        *out = sfd_lib.cond[index];
    } else {
        /* matching construct: manual — both paths fall through to one `return 0` */
        if (SFLIB_CheckHn(hn) != 0) {
            return sfd_ReportError(0, 0xFF000113);
        }
        *out = SFSET_GetCond(hn, index);
    }
    return 0;
}

int SFSET_GetCond(void *sfd, int index);


// src: DW4 src/cri/sfdcond.c SFD_GetMvInf
int SFD_GetMvInf(void *sfd, SfdMvInf *out) {
    SfdPly *hn = sfd;
    int r = SFLIB_CheckHn(hn);
    if (r != 0) {
        return sfd_ReportError(0, 0xFF000114);
    }
    *out = hn->mvInf;
    return r;
}

int SFD_GetPlyInf(void *sfd, SfdPlyInf *out);

int SFD_GetTmrInf(SfdPly *hn, SfdTmrInf *inf);


// src: DW4 src/cri/sfdcond.c SFD_GetTrHn
int SFD_GetTrHn(void *sfd, int index, int *out) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000117);
    }
    SFSET_GetTrHn((char *)hn, index, out);
    return 0;
}

void SFSET_GetTrHn(char *ctx, int index, int *out);


// src: DW4 src/cri/sfdcond.c SFD_GetSofdecHeader
int SFD_GetSofdecHeader(SfdPly *hn, char **data, int *size) {
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF00011C);
    }
    if (hn->hdr.valid != 0) {
        *data = hn->hdr.data;
        *size = hn->hdr.size;
    } else {
        *data = 0;
        *size = 0;
    }
    return 0;
}
