// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include "dw4/string.h"
#include "dw4/math.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/sfdply.h"

extern SfdAdxCfg sfadxt_para;

extern int sfadxt_adxterr;

int sfadxt_SupplyData(SfdPly *h, int *out);

void sfadxt_CopyData(SfdPly *h, char *dst, int max, int *out);

void sfadxt_ChkTermFlg(SfdPly *h, int flag);

int sfadxt_RingGetRead(SfdPly *h, char **addr, int *size);

int sfadxt_RingAddRead(SfdPly *h, int n);

int sfadxt_GetTermSrc(SfdPly *h);

void sfadxt_SetTermDst(SfdPly *h, int value);

int sfadxt_InitInf(SfdPly *h, SfdAdxCtx *ctx);

/* matching construct: permuter, reduced by hand: the field read as an int and cast to the handler */
// src: DW4 src/cri/sfadx.c sfadxt_SupplyData
int sfadxt_SupplyData(SfdPly *h, int *out)  {
    char *addr;
    int size;
    int result;
    SfdAdxCtx *ctx;
    int ret;
    *out = 0;
    ctx = h->trn[3].hn.adxt;
    if ((ret = sfadxt_RingGetRead(h, &addr, &size)) != 0)
        return ret;
    *out = size;
    ctx->step(h, addr, size, &result);
    if ((ret = sfadxt_RingAddRead(h, result)) != 0)
        return ret;
    return 0; /* Outbreak's counts no flow */
}

void sfadxt_CopyData(SfdPly *h, char *dst, int max, int *out);

// src: DW4 src/cri/sfadx.c sfadxt_ChkTermFlg
void sfadxt_ChkTermFlg(SfdPly *h, int flag)  {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    SfdTst *blk = &h->tim.tst;
    int st;
    int err;
    st = ADXT_GetStat(adxt);
    err = ADXT_GetErrCode(adxt);
    if (err != 0)
        sfadxt_adxterr = err;
    if (SFSET_GetCond(h, 26) == 0)
        err = 0;
    switch (err) {
    case 0:
        break;
    case -1:
        sfd_ReportError(h, 0xFF000C08);
        break;
    case -2:
        sfd_ReportError(h, 0xFF000C09);
        break;
    default:
        sfd_ReportError(h, 0xFF000C07);
        break;
    }
    if (st == 4 || st == 5)
        SFTST_SetAdjFlg(blk, 0);
    if (st == 5 || err != 0)
        sfadxt_SetTermDst(h, 1);
    if (sfadxt_GetTermSrc(h) != 1 || flag != 0)
        return; /* Outbreak's terminates no ADXT supply */
    if (ctx->total != 0)
        return;
    sfadxt_SetTermDst(h, 1);
}

int sfadxt_RingGetRead(SfdPly *h, char **addr, int *size);

int sfadxt_RingAddRead(SfdPly *h, int n);

int sfadxt_GetTermSrc(SfdPly *h);

void sfadxt_SetTermDst(SfdPly *h, int value);

// src: DW4 src/cri/sfadx.c sfadxt_InitInf
int sfadxt_InitInf(SfdPly *h, SfdAdxCtx *ctx)  {
    SfdRatio pair[4];
    if (sfadxt_para.buf == 0 || sfadxt_para.work == 0)
        return sfd_ReportError(h, 0xFF000C06); /* Outbreak's names the handle */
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
    ctx->total = 0; /* Outbreak's context has no rsv */
    pair[0].num = SFSET_GetCond(h, 63);
    pair[0].den = 1000000;
    pair[1].num = SFSET_GetCond(h, 64);
    pair[1].den = 1000000;
    pair[2].num = SFSET_GetCond(h, 65);
    pair[2].den = 1000000;
    pair[3].num = SFSET_GetCond(h, 66);
    pair[3].den = 1000000;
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

extern SfdAdxCfg sfadxt_para;
int SFPLY_GetResetFlg(void);
int SFADXT_Stop(SfdPly *h);
int sfadxt_DestroySub(AdxtObj *adxt);
int sfadxt_SaveAdxtHn(AdxtObj *adxt);
AdxtObj *sfadxt_CreateEx(SfdAdxCfg *cfg);
void sfadxt_WaitStart(SfdPly *h, int value);
void sfadxt_SetTimeFn(SfdPly *h);
void MWSFD_set_child_ADXT_output_pan_adapter_candidate(SfdPly *hn, int ch, int pan);
int MWSFD_get_child_ADXT_output_pan_adapter_candidate(SfdPly *hn, int ch);
void MWSFD_set_child_ADXT_output_volume_adapter_candidate(SfdPly *hn, int vol);
int MWSFD_get_child_ADXT_output_volume_adapter_candidate(SfdPly *hn);
void SFADXT_SetSpeed(SfdPly *h, int speed);

/* Ends the movie's audio: takes the ADXT handle down, or on a reset hands it to the next player to reuse. The
   same code as DW4's SFADXT_Destroy, which also stops a timer. */
// src: DW4 src/cri/sfadx.c SFADXT_Destroy
int Sofdec_audio_release_or_save_ADXT_and_destroy_write_SJ_candidate(SfdPly *h) {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    AdxtObj *adxt = ctx->adxt;
    SfdSj *sj = ctx->sj;
    int ret;
    if (adxt == 0)
        return 0;
    sfadxt_para = ctx->cfg;
    if (SFPLY_GetResetFlg() != 1) {
        ret = sfadxt_DestroySub(adxt);
    } else {
        SFADXT_Stop(h);
        ret = sfadxt_SaveAdxtHn(adxt);
    }
    sj->vtbl->destroy(sj);
    return ret;
}

/* Starts the movie's audio: the ADXT handle, its ring buffer, and the audio interface (pan, volume, speed) the
   movie player calls. The same code as DW4's SFADXT_Create. */
// src: DW4 src/cri/sfadx.c SFADXT_Create
int Sofdec_audio_create_or_reuse_ADXT_and_install_child_interface_candidate(SfdPly *h) {
    SfdAdxCtx *ctx = &h->adxt;
    SfdAdxCfg *cfg = &ctx->cfg;
    SfdAoap *iface;
    void *adxt;
    SfdSj *sj;
    int ret;

    if (SFSET_GetCond(h, SFD_COND_AUDIO) == 0) {
        return 0;
    }
    h->trn[3].hn.adxt = ctx;
    ret = sfadxt_InitInf(h, ctx);
    if (ret != 0) {
        return ret;
    }
    adxt = sfadxt_CreateEx(cfg);
    if (adxt == 0) {
        return sfd_ReportError(h, 0xFF000C04);
    }
    sj = SJRBF_Create(cfg->buf, cfg->bsize, cfg->xsize);
    if (sj == 0) {
        return sfd_ReportError(h, 0xFF000C05);
    }
    ctx->adxt = adxt;
    ctx->sj = sj;
    iface = &h->aoap;
    h->trn[7].hn.aoap = iface;
    iface->rna = (int)((AdxtObj *)adxt)->rna;
    iface->setOutPan = MWSFD_set_child_ADXT_output_pan_adapter_candidate;
    iface->getOutPan = MWSFD_get_child_ADXT_output_pan_adapter_candidate;
    iface->setOutVol = MWSFD_set_child_ADXT_output_volume_adapter_candidate;
    iface->getOutVol = MWSFD_get_child_ADXT_output_volume_adapter_candidate;
    iface->setSpeed = SFADXT_SetSpeed;
    ADXT_StartSj(adxt, sj);
    sfadxt_WaitStart(h, 1);
    sfadxt_SetTimeFn(h);
    return 0;
}
