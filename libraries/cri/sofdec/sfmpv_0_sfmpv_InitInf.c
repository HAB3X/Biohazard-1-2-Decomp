// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv_0_sfmpv_InitInf.c */
/* CRI Sofdec video: the start values of a handle's video work.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern SfdMpvCond sfmpv_para;
extern SfdMpvWorkBufs sfmpv_rfb_adr_tbl;
extern SfdMpvFrameBufs sfmpv_ta_adr_tbl;
void sfmpv_InitPicUsr(SfdBufPool *pool);
int sfmpv_CheckMpvPara(void);
void sfmpv_InitFrmObj(SfdSlot *slot, int *ids, int count);
void sfmpv_InitPicAtr(M2vPicAtr *info);
void sfmpv_InitComplementPts(SfdPtsComp *comp);

/* Sets a new decoder's picture stage to its starting values, from the settings made with SFD_SetMpvPara: no decoder
   yet, no pictures, no time stamps, every picture memory free. Out: 0, or an error when the settings are unusable.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_InitInf
int sfmpv_InitInf(SfdPly *player, SfdMpv *mpv) {
    int i;

    if (sfmpv_CheckMpvPara() != 0) {
        return SFLIB_SetErr(player, 0xFF000F15);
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
    mpv->first = 0;
    mpv->second = 0;
    mpv->pendfrm = 0;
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

/* Sets up the records of the decoded pictures, one for each picture memory, all free.
   Games: Both games.
   Versions: Japanese. */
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
