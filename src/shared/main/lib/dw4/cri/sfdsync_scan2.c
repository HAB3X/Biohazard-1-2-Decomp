// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdsync.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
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


/* matching construct: manual — declared int with no return statement (implicit-int style), which keeps the final call a jal */
// src: DW4 src/cri/sfdsync.c SFCON_UpdateConcatTime
int SFCON_UpdateConcatTime(void *sfd, int amount) {
    SfdPly *hn = sfd;
    char guard[16];
    SfdTim *tim = &hn->tim;
    int total;
    int count;

    sfd_Lock(guard);
    total = tim->tally.total + amount;
    count = tim->tally.count;
    count++; /* matching construct: manual — separate increment stops count + 1 + 31 folding into + 32 */
    tim->tally.total = total;
    tim->tally.history[count % 32] = total;
    tim->tally.count = count;
    sfd_Unlock(guard);
}

int SFCON_WriteTotSmplQue(void *sfd, int pts, int last);

int SFCON_ReadTotSmplQue(SfdPly *hn, int *pts, int *last);

int SFD_GetTimePerFile(SfdPly *hn, int *time, int *unit, int *pos);
