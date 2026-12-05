// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define MPV_EntryErrFunc MPV_SetErrFunc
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

int sfmpv_InitInf(SfdPly *player, SfdMpv *mpv);

void sfmpv_ErrFn(SfdPly *player, int code);

int sfmpv_DestroySub(void *handle);

// src: DW4 src/cri/sfmpv.c SFMPV_Create
int SFMPV_Create(SfdPly *player)  {
    SfdMpv *mpv = &player->mpv;
    void *dec;
    int ret;
    ret = SFSET_GetCond(player, 5);
    if (ret == 0)
        return ret;
    player->trn[2].hn.mpv = mpv;
    ret = sfmpv_InitInf(player, mpv);
    if (ret != 0)
        return ret;
    SFMPVP_Create(player);
    dec = MPV_Create();
    /* Outbreak's reports with the handle and sets every decoder condition */
    if (dec == 0)
        return sfd_ReportError(player, 0xFF000F0A);
    if (MPV_EntryErrFunc(dec, sfmpv_ErrFn, player) != 0) {
        sfmpv_DestroySub(dec);
        return sfd_ReportError(player, 0xFF000F0B);
    }
    MPV_SetCond(dec, 1, SFSET_GetCond(player, 0));
    MPV_SetCond(dec, 2, SFSET_GetCond(player, 1));
    MPV_SetCond(dec, 3, 0);
    MPV_SetCond(dec, 4, 0);
    MPV_SetCond(dec, 5, 0);
    MPV_SetCond(dec, 6, player->cre.bufFmt);
    MPV_SetCond(dec, 7, 0x7FFFFFFF);
    MPV_SetCond(dec, 8, 0);
    MPV_SetCond(dec, 9, 0);
    mpv->handle = dec;
    return 0;
}

int sfmpv_InitInf(SfdPly *player, SfdMpv *mpv);

void sfmpv_ErrFn(SfdPly *player, int code);

int sfmpv_DestroySub(void *handle);
