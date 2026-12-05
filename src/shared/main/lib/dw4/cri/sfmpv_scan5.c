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

extern SfdMpvCond sfmpv_para;

extern SfdMpvWorkBufs sfmpv_rfb_adr_tbl;

extern SfdMpvFrameBufs sfmpv_ta_adr_tbl;

int sfmpv_Nfrm2Pts(int count, int rate);

int sfmpv_DetectTcErr(SfdPly *player, M2vPicAtr *pic);

void sfmpv_DoReformTc(SfdPly *player, M2vPicAtr *pic, long long id, int flag);

int sfmpv_DestroySub(void *handle);

void sfmpv_ReformTc(SfdPly *player, M2vPicAtr *pic, long long a, int b);

/* Outbreak's: a 32-bit time, through UTY_MulDiv */
// src: DW4 src/cri/sfmpv.c sfmpv_Nfrm2Pts
int sfmpv_Nfrm2Pts(int count, int rate)  {
    return UTY_MulDiv(count, 22500000, rate);
}

// src: DW4 src/cri/sfmpv.c sfmpv_ReformTc
void sfmpv_ReformTc(SfdPly *player, M2vPicAtr *pic, long long a, int b)  {
    int enabled = SFSET_GetCond(player, 52);
    if (enabled == 0) {
        if (a >= 0 || pic->gsc_count == 0 /* Outbreak's doesn't test repeat_first_field */
            || (b != 0 && sfmpv_DetectTcErr(player, pic) != 0)) {
            enabled = 1;
            SFSET_SetCond(player, 52, 1);
        }
    }
    if (enabled == 1) {
        sfmpv_DoReformTc(player, pic, a, b);
    }
}

int sfmpv_DetectTcErr(SfdPly *player, M2vPicAtr *pic);

void sfmpv_DoReformTc(SfdPly *player, M2vPicAtr *pic, long long id, int flag);

// src: DW4 src/cri/sfmpv.c SFMPV_Destroy
int SFMPV_Destroy(SfdPly *player)  {
    SfdMpv *mpv = player->trn[2].hn.mpv;
    void *dec = mpv->handle;
    if (dec == 0)
        return 0;
    sfmpv_para = mpv->cond;
    sfmpv_rfb_adr_tbl = mpv->work;
    sfmpv_ta_adr_tbl = mpv->bufs; /* Outbreak's keeps no picture user buffer */
    SFMPVP_Destroy(player);
    if (sfmpv_DestroySub(dec) != 0)
        return sfd_ReportError(player, 0xFF000F0C);
    mpv->handle = 0;
    return 0;
}

int sfmpv_DestroySub(void *handle);

void func_0016DF30(int *src, int *dst) {
    dst[0] = src[4];
    dst[1] = src[7];
    dst[2] = src[8];
    dst[3] = src[9];
    dst[4] = src[10];
    dst[5] = src[11];
    dst[6] = src[5];
}
