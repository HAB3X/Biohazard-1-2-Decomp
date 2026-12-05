// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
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
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

long SFPL2_Pause(SfdPly *h, unsigned int mode);

int sfply_IsStartSync(SfdPly *h);

long sfply_ChkBpa(SfdPly *h);

int sfply_IsBpaOn(SfdPly *h);

int sfply_IsBpaOff(SfdPly *h);

int sfply_IsEtrg(SfdPly *h);

long SFPL2_Pause(SfdPly *h, unsigned int mode);

// src: DW4 src/cri/sfdply.c sfply_IsStartSync
int sfply_IsStartSync(SfdPly *h)  {
    int *c = h->cond;
    SfdTim *d = &h->tim;
    if (c[14] == 0) return 1;
    if (c[SFD_COND_VIDEO] == 0) return 1;
    if (d->disp_sync_cnt != 0) return 1;
    if (d->count >= c[45]) return 1;
    return sfply_IsEtrg(h) != 0;
}

// src: DW4 src/cri/sfdply.c sfply_ChkBpa
long sfply_ChkBpa(SfdPly *h)  {
    char lock[16];
    SfdPlyInf *t = &h->plyInf;
    long result;
    sfd_Lock(lock);
    result = 0;
    if (t->bpaActive == 0) {
        if (sfply_IsBpaOn(h) != 0) {
            t->bpaActive = 1;
            t->noSupply++;
            result = SFPL2_Pause(h, 1);
        }
    } else if (sfply_IsBpaOff(h) != 0) {
        t->bpaActive = 0;
        result = SFPL2_Pause(h, 0);
    }
    sfd_Unlock(lock);
    return result;
}

int sfply_IsBpaOn(SfdPly *h);

int sfply_IsBpaOff(SfdPly *h);

int sfply_IsEtrg(SfdPly *h);
