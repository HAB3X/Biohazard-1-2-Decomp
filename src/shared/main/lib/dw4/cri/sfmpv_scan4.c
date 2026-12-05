// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/stddef.h"
#include "dw4/cri/sfd.h"

int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok);

// src: DW4 src/cri/sfmpv.c SFMPV_Seek
int SFMPV_Seek(SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    int flag[4];
    int status;
    status = sfmpv_ReprocessShc(player, mpv, flag);
    if (status != 0) {
        return status;
    }
    mpv->picstat = 2; /* Outbreak's sets the state before reading the flag */
    if (flag[0] == 0 || SFSET_GetCond(player, 48) == 0) {
        mpv->dlmmask = 192;
    } else {
        mpv->dlmmask = 200;
    }
    return 0;
}

int sfmpv_ReprocessShc(SfdPly *player, SfdMpv *mpv, int *ok);
