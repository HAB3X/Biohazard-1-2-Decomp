// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"


// src: DW4 src/cri/sfdsync.c SFD_SetConcatPlay
int SFD_SetConcatPlay(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000161);
    }
    SFSET_SetCond(hn, SFD_COND_LNKSTM, 1);
    return 0;
}


// src: DW4 src/cri/sfdsync.c SFCON_IsEndcodeSkip
int SFCON_IsEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    return SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0;
}


// src: DW4 src/cri/sfdsync.c SFCON_IsSystemEndcodeSkip
int SFCON_IsSystemEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    if (SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0 || SFSET_GetCond(hn, SFD_COND_SUPPLY_END) != 0) {
        return 1;
    }
    return 0;
}


// src: DW4 src/cri/sfdsync.c SFCON_IsVideoEndcodeSkip
int SFCON_IsVideoEndcodeSkip(void *sfd) {
    SfdPly *hn = sfd;
    if (SFSET_GetCond(hn, SFD_COND_LNKSTM) != 0 || SFSET_GetCond(hn, SFD_COND_DECODE_END) != 0) {
        return 1;
    }
    return 0;
}

int SFCON_UpdateConcatTime(void *sfd, int amount);

int SFCON_WriteTotSmplQue(void *sfd, int pts, int last);

int SFCON_ReadTotSmplQue(SfdPly *hn, int *pts, int *last);

int SFD_GetTimePerFile(SfdPly *hn, int *time, int *unit, int *pos);
