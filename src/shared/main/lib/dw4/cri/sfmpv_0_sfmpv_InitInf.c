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

void sfmpv_InitPicUsr(SfdBufPool *pool);

int sfmpv_InitInf(SfdPly *player, SfdMpv *mpv);

int sfmpv_CheckMpvPara(void);

void sfmpv_InitFrmObj(SfdSlot *slot, int *ids, int count);

void sfmpv_InitPicAtr(M2vPicAtr *info);

void sfmpv_InitComplementPts(SfdPtsComp *comp);

// src: DW4 src/cri/sfmpv.c sfmpv_InitInf
int sfmpv_InitInf(SfdPly *player, SfdMpv *mpv)  {
    int i;

    if (sfmpv_CheckMpvPara() != 0) {
        return sfd_ReportError(player, 0xFF000F15); /* Outbreak's names the handle */
    }
    mpv->cond = sfmpv_para;
    mpv->work = sfmpv_rfb_adr_tbl;
    mpv->bufs = sfmpv_ta_adr_tbl;
    mpv->picstat = 5;
    mpv->dlmmask = 192;
    mpv->refidx_bwd = 1;
    mpv->handle = 0;
    mpv->current = 0;
    mpv->refidx_fwd = 0;
    mpv->termflg = 0;
    mpv->gopstat = 0;
    mpv->skipret = 0; /* Outbreak's work has no first, second or pending frame */
    mpv->dlmwait = 0;
    mpv->tmpref_adj = 0;
    sfmpv_InitFrmObj(mpv->slots, mpv->bufs.w, 16);
    mpv->nskip = 0;
    mpv->nconcat = 0;
    sfmpv_InitPicAtr(&mpv->pic);
    mpv->last_ngop = -1;
    mpv->newgop = 0;
    mpv->limit = 0x7FFFFFFF;
    sfmpv_InitComplementPts(&mpv->ptscomp);
    sfmpv_InitPicUsr(&mpv->pool);
    for (i = 15; i >= 0; i--) {
        mpv->slots[i].blob = &mpv->pool.slot[i + 2];
    }
    return 0;
}

int sfmpv_CheckMpvPara(void);

void sfmpv_InitFrmObj(SfdSlot *slot, int *ids, int count);

void sfmpv_InitPicAtr(M2vPicAtr *info);

void sfmpv_InitPicUsr(SfdBufPool *pool);

void sfmpv_InitPicAtr(M2vPicAtr *info);

/* Sets up the video driver's decoded frames over the given picture buffers. */
void sfmpv_InitFrmObj(SfdSlot *slot, int *ids, int count) {
    int i;

    for (i = 0; i < count; i++) {
        slot->buf = (void *)ids[i];
        slot->state = 0;
        slot->refs = 0;
        slot->ftime = 0;
        slot->tunit = 1;
        slot->errcnt = 0;
        slot->rcvcnt = 0;
        slot->concat_cnt = 0;
        slot->time_per_file = 0;
        slot->cat_time = 0;
        sfmpv_InitPicAtr(&slot->info);
        slot++;
    }
}
