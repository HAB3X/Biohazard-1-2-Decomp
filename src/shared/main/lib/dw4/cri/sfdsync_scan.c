// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

int SFD_SetConcatPlay(void *sfd);

int SFCON_IsEndcodeSkip(void *sfd);

int SFCON_IsSystemEndcodeSkip(void *sfd);

int SFCON_IsVideoEndcodeSkip(void *sfd);

int SFCON_UpdateConcatTime(void *sfd, int amount);

int SFCON_WriteTotSmplQue(void *sfd, int pts, int last);

int SFCON_ReadTotSmplQue(SfdPly *hn, int *pts, int *last);


// src: DW4 src/cri/sfdsync.c SFD_GetTimePerFile
int SFD_GetTimePerFile(SfdPly *hn, int *time, int *unit, int *pos) {
    char guard[16];
    int rate;
    int ret;
    int elapsed;
    int i;
    int n;
    SfdTim *tim;

    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000162);
    }
    rate = hn->tim.vofst.unit;
    tim = &hn->tim;
    *pos = 0;
    ret = SFTIM_GetTimeSub(hn, time, unit);
    elapsed = 0;
    if (tim->tally.total == 0) {
        return ret;
    }
    if (*unit == 1) {
        return ret;
    }
    {
        sfd_Lock(guard);
        n = tim->tally.count;
        for (i = 0; i < 32; i++) {
            elapsed = UTY_MulDiv(tim->tally.history[n % 32], *unit, rate);
            if (*time >= elapsed) {
                break;
            }
            n--;
        }
        *pos = n;
        *time = *time - elapsed;
        if (*time < 0) {
            *time = 0;
        }
        sfd_Unlock(guard);
    }
    return ret;
}
