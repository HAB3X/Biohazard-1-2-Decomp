// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > sfadx_scan4.c */
/* The sound half of a Sofdec movie (the cut-scene and intro films): making and freeing the ADX sound decoder that plays
   a movie's sound, handing it data, and deciding when the sound has ended. The movie player runs these while a movie
   plays.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* These six functions still carry our older long names in the symbol lists. Digimon World 4's matching code uses CRI's
   names (SFADXT_...), so each line below swaps CRI's name for ours. */
#define SFADXT_SetOutPan MWSFD_set_child_ADXT_output_pan_adapter_candidate
#define SFADXT_GetOutPan MWSFD_get_child_ADXT_output_pan_adapter_candidate
#define SFADXT_SetOutVol MWSFD_set_child_ADXT_output_volume_adapter_candidate
#define SFADXT_GetOutVol MWSFD_get_child_ADXT_output_volume_adapter_candidate
#define SFADXT_Create Sofdec_audio_create_or_reuse_ADXT_and_install_child_interface_candidate
#define SFADXT_Destroy Sofdec_audio_release_or_save_ADXT_and_destroy_write_SJ_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"
#include "cri/cri_adxt.h"

extern SfdAdxCfg sfadxt_para;
extern int sfadxt_adxterr;

void sfadxt_CopyData(SfdPly *h, char *dst, int max, int *out);
int sfadxt_RingGetRead(SfdPly *h, char **addr, int *size);
int sfadxt_RingAddRead(SfdPly *h, int n);
int sfadxt_GetTermSrc(SfdPly *h);
void sfadxt_SetTermDst(SfdPly *h, int value);
int SFADXT_Stop(SfdPly *h);
int sfadxt_DestroySub(AdxtObj *adxt);
int sfadxt_SaveAdxtHn(AdxtObj *adxt);
AdxtObj *sfadxt_CreateEx(SfdAdxCfg *cfg);
void sfadxt_WaitStart(SfdPly *h, int value);
void sfadxt_SetTimeFn(SfdPly *h);
void SFADXT_SetOutPan(SfdPly *hn, int ch, int pan);
int SFADXT_GetOutPan(SfdPly *hn, int ch);
void SFADXT_SetOutVol(SfdPly *hn, int vol);
int SFADXT_GetOutVol(SfdPly *hn);
void SFADXT_SetSpeed(SfdPly *h, int speed);

/* Hands the data waiting in a movie's sound input area to the sound record's current data step, and moves the read
   point past what was used. The data step is one of four functions the record swaps between as the sound goes on
   (sfadx_scan.c): sfadxt_ExcludeSilence skips silent blocks at the front of older files; sfadxt_ExcludeHdr steps
   over the sound's header; sfadxt_AdjustSync lines the sound up with the first picture; sfadxt_CopyData then passes
   data on as it is. In:
   `h`, the movie; `out`, where to put how many bytes were waiting. Out: 0, or an error. The movie player calls it each
   round while a movie with sound plays.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_SupplyData
int sfadxt_SupplyData(SfdPly *h, int *out) {
    char *addr;
    int size;
    int used;
    SfdAdxCtx *ctx;
    int ret;

    *out = 0;
    ctx = h->trn[3].hn.adxt;
    ret = sfadxt_RingGetRead(h, &addr, &size);
    if (ret != 0) {
        return ret;
    }
    *out = size;
    ctx->step(h, addr, size, &used); /* the current data step; `used` comes back as the bytes it took */
    ret = sfadxt_RingAddRead(h, used);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

/* Decides whether a movie's sound has ended: when the sound decoder says it is done, when it has failed (if the movie
   is set to count that), or when the input has ended with nothing more waiting. In: `h`, the movie; `flag`, how much
   input was waiting this round. The movie player calls it each round while a movie with sound plays.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_ChkTermFlg
void sfadxt_ChkTermFlg(SfdPly *h, int flag) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    SfdTst *blk = &h->tim.tst;
    int st;
    int err;
    /* Step 1. Take the decoder's state and error. Movie setting 26 says whether a decoder error counts; when it does,
       the error becomes one of the movie library's own error numbers: 0xFF000C08 for decoder error -1, 0xFF000C09 for
       -2, 0xFF000C07 for any other. */
    st = ADXT_GetStat(adxt);
    err = ADXT_GetErrCode(adxt);
    if (err != 0) {
        sfadxt_adxterr = err;
    }
    if (SFSET_GetCond(h, 26) == 0) {
        err = 0;
    }
    switch (err) {
    case 0:
        break;
    case -1:
        SFLIB_SetErr(h, 0xFF000C08);
        break;
    case -2:
        SFLIB_SetErr(h, 0xFF000C09);
        break;
    default:
        SFLIB_SetErr(h, 0xFF000C07);
        break;
    }
    /* Step 2. Decoder states 4 (playing out its last data) and 5 (finished): stop adjusting its timing. */
    if (st == 4 || st == 5) {
        SFTST_SetAdjFlg(blk, 0);
    }
    /* Step 3. Finished or failed: mark the sound as ended. */
    if (st == 5 || err != 0) {
        sfadxt_SetTermDst(h, 1);
    }
    /* Step 4. Input ended and nothing waiting: ended too. */
    if (sfadxt_GetTermSrc(h) != 1 || flag != 0) {
        return;
    }
    if (ctx->total != 0) {
        return;
    }
    sfadxt_SetTermDst(h, 1);
}

/* Sets up a movie's sound record: takes the buffer settings, clears the state, and sets up the check that keeps picture
   and sound together, from the movie's numbered settings (SFSET_GetCond): 61 the timer, 62 how many rounds the
   average covers, 63 to 66 four time limits, 72 whether the check is on. Out: 0, or error 0xFF000C06 when the game
   gave no sound memory. SFADXT_Create calls it when a movie with sound starts.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c sfadxt_InitInf
int sfadxt_InitInf(SfdPly *h, SfdAdxCtx *ctx) {
    SfdRatio pair[4];
    if (sfadxt_para.buf == 0 || sfadxt_para.work == 0) {
        return SFLIB_SetErr(h, 0xFF000C06);
    }
    /* Take the memory settings the game gave, and start with no decoder, no pipe, no time yet (-1), nothing waiting,
       and the plain copying data step. opt27 is the last "rounds a second" setting sent to the decoder; -1 makes the
       first one always go through. */
    ctx->cfg = sfadxt_para;
    ctx->adxt = 0;
    ctx->sj = 0;
    ctx->time = -1;
    ctx->unit = 1;
    ctx->pause = 0;
    ctx->carry = 0;
    ctx->started = 0;
    ctx->pos = 0;
    ctx->step = sfadxt_CopyData;
    ctx->noHdr = 0;
    ctx->opt27 = -1;
    ctx->total = 0;
    /* The four limits, each a fraction: the setting over 1,000,000 (so the settings are in millionths). */
    pair[0].num = SFSET_GetCond(h, 63);
    pair[0].den = 1000000;
    pair[1].num = SFSET_GetCond(h, 64);
    pair[1].den = 1000000;
    pair[2].num = SFSET_GetCond(h, 65);
    pair[2].den = 1000000;
    pair[3].num = SFSET_GetCond(h, 66);
    pair[3].den = 1000000;
    /* Start the check with them. */
    SFTST_Create(&h->tim.tst);
    SFTST_SetTstFlg(&h->tim.tst, SFSET_GetCond(h, 72));
    SFTST_SetTolerance(&h->tim.tst, &pair[0]);
    SFTST_SetExcessErr(&h->tim.tst, &pair[1]);
    SFTST_SetAdjStart(&h->tim.tst, &pair[2]);
    SFTST_SetAdjPoff(&h->tim.tst, &pair[3]);
    SFTST_SetMovaveRange(&h->tim.tst, SFSET_GetCond(h, 62));
    UTY_InitTmr(SFSET_GetCond(h, 61));
    return 0;
}

/* Ends a movie's sound: frees the sound decoder and the pipe that fed it. When the player is only being reset, the
   decoder is kept for the next movie and only stopped. Out: 0, or an error. Runs when a movie ends or is stopped.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_Destroy
int SFADXT_Destroy(SfdPly *h) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    SfdSj *sj = ctx->sj;
    int ret;
    if (adxt == 0) {
        return 0;
    }
    /* Give the memory settings back so the next movie gets them. */
    sfadxt_para = ctx->cfg;
    /* A full end frees the decoder; a reset stops it and keeps it. */
    if (SFPLY_GetResetFlg() != 1) {
        ret = sfadxt_DestroySub(adxt);
    } else {
        SFADXT_Stop(h);
        ret = sfadxt_SaveAdxtHn(adxt);
    }
    sj->vtbl->destroy(sj); /* free the pipe either way */
    return ret;
}

/* Starts a movie's sound: sets up its record, makes the sound decoder and the pipe that feeds it, and registers the
   functions for volume, left-right position and speed. Out: 0; 0xFF000C04 when the decoder could not be made;
   0xFF000C05 when the pipe could not. Runs when a movie starts.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfadx.c SFADXT_Create
int SFADXT_Create(SfdPly *h) {
    SfdAdxCtx *ctx = &h->adxt;
    SfdAdxCfg *cfg = &ctx->cfg;
    SfdAoap *iface;
    void *adxt;
    SfdSj *sj;
    int ret;

    /* Nothing to do when the movie has no sound. */
    if (SFSET_GetCond(h, SFD_COND_AUDIO) == 0) {
        return 0;
    }
    /* Hang the sound record on the movie's sound slot (slot 3 of its list of parts), then set it up. */
    h->trn[3].hn.adxt = ctx;
    ret = sfadxt_InitInf(h, ctx);
    if (ret != 0) {
        return ret;
    }
    /* Make the sound decoder, then the ring pipe that feeds it. */
    adxt = sfadxt_CreateEx(cfg);
    if (adxt == 0) {
        return SFLIB_SetErr(h, 0xFF000C04);
    }
    sj = SJRBF_Create(cfg->buf, cfg->bsize, cfg->xsize);
    if (sj == 0) {
        return SFLIB_SetErr(h, 0xFF000C05);
    }
    ctx->adxt = adxt;
    ctx->sj = sj;
    /* Register the volume, position and speed functions for the rest of the library. */
    iface = &h->aoap;
    h->trn[7].hn.aoap = iface; /* slot 7 of the movie's parts: the sound controls */
    iface->rna = (int)((AdxtObj *)adxt)->rna;
    iface->setOutPan = SFADXT_SetOutPan;
    iface->getOutPan = SFADXT_GetOutPan;
    iface->setOutVol = SFADXT_SetOutVol;
    iface->getOutVol = SFADXT_GetOutVol;
    iface->setSpeed = SFADXT_SetSpeed;
    /* Start the decoder on the pipe, held until the movie starts. */
    ADXT_StartSj(adxt, sj);
    sfadxt_WaitStart(h, 1);
    sfadxt_SetTimeFn(h);
    return 0;
}
