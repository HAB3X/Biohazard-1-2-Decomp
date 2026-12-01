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

extern int sfadxt_stat;

extern char sfadx_silent_block[];
extern SfdAdxCfg sfadxt_para;
extern int sfadxt_adxterr;
extern AdxtObj *sfadxt_save_hn;

void SFADXT_SetOutPan(SfdPly *h, int ch, int pan);
int SFADXT_GetOutPan(SfdPly *h, int ch);
void SFADXT_SetOutVol(SfdPly *h, int vol);
int SFADXT_GetOutVol(SfdPly *h);
void SFADXT_SetSpeed(SfdPly *h, int volume);
void sfadxt_HeadDecCallBack(SfdPly *h);
int sfadxt_ExecServerSub(SfdPly *h);
void sfadxt_PrepSupply(SfdPly *h);
int sfadxt_SupplyData(SfdPly *h, int *out);
void sfadxt_GetFreeChunk(SfdSj *sj, int n, SfdSjChunk *ck);
void sfadxt_PutDataChunk(SfdSj *sj, int len, SfdSjChunk *ck);
void sfadxt_CopyData(SfdPly *h, char *dst, int max, int *out);
void sfadxt_AdjustSync(SfdPly *h, char *buf, int size, int *used);
int sfadxt_AdjDiscard(char *records, int length, int *found);
int sfadxt_InsertSilence(SfdPly *h, int nch, int size);
void sfadxt_ExcludeHdr(SfdPly *h, char *buf, int size, int *used);
char *sfadxt_SearchAlign(SfdPly *h, char *buf, int size);
void sfadxt_ExcludeSilence(SfdPly *h, char *buf, int size, int *used);
int sfadxt_GetNchSfreq(SfdPly *h, int *out12, int *out16);
void sfadxt_ChkPrepFlg(SfdPly *h);
int sfadxt_IsPrepEnd(SfdPly *h);
void sfadxt_ChkTermFlg(SfdPly *h, int flag);
int sfadxt_RingGetRead(SfdPly *h, char **addr, int *size);
int sfadxt_RingAddRead(SfdPly *h, int n);
void sfadxt_UpdateFlowCnt(SfdPly *h);
int sfadxt_GetTermSrc(SfdPly *h);
int sfadxt_GetTermDst(SfdPly *h);
void sfadxt_SetTermDst(SfdPly *h, int value);
void sfadxt_SetAdxtHd(SfdPly *h);
int sfadxt_IsEndDecinfo(AdxtObj *adxt);
void sfadxt_SetSvrFreq(SfdPly *h);
int sfadxt_InitInf(SfdPly *h, SfdAdxCtx *ctx);
int SFADXT_Create(SfdPly *h);
AdxtObj *sfadxt_CreateEx(SfdAdxCfg *cfg);
AdxtObj *sfadxt_RestoreAdxtHn(void);
void sfadxt_SetTimeFn(SfdPly *h);
int sfadxt_GetTime(void *sfd, int *time, int *unit);
void sfadxt_GetTimeTst(void *blk, AdxtObj *adxt, int *out0, int *out1);
int sfadxt_DestroySub(AdxtObj *adxt);
int sfadxt_SaveAdxtHn(AdxtObj *adxt);
int SFADXT_Stop(SfdPly *h);
void sfadxt_WaitStart(SfdPly *h, int value);
void sfadxt_DoPause(SfdPly *h, int value);
void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value);
void sfadxt_GetTimeOneFrmAudio(void *blk, int *result, int target);
SfdRecAudio *sfadxt_GetHd(SfdPly *h);

int SFADXT_IsHeader(unsigned char *header, int length, int *headerSize);

int SFADXT_IsEndcode(unsigned char *header, int length, int *headerSize);

void SFADXT_SetOutPan(SfdPly *h, int ch, int pan);

int SFADXT_GetOutPan(SfdPly *h, int ch);

void SFADXT_SetOutVol(SfdPly *h, int vol);

int SFADXT_GetOutVol(SfdPly *h);

void SFADXT_SetSpeed(SfdPly *h, int volume);

void SFD_SetAdxtPara(SfdAdxCfg *cfg);

int SFADXT_Init(void);

int SFADXT_Finish(void);

void sfadxt_HeadDecCallBack(SfdPly *h);

void SFADXT_ExecServer(SfdPly *h);

int sfadxt_ExecServerSub(SfdPly *h);

void sfadxt_PrepSupply(SfdPly *h);


/* matching construct: permuter, reduced by hand: the field read as an int and cast to the handler */
// src: DW4 src/cri/sfadx.c sfadxt_SupplyData
int sfadxt_SupplyData(SfdPly *h, int *out) {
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

void sfadxt_GetFreeChunk(SfdSj *sj, int n, SfdSjChunk *ck);

void sfadxt_PutDataChunk(SfdSj *sj, int len, SfdSjChunk *ck);

void sfadxt_CopyData(SfdPly *h, char *dst, int max, int *out);

void sfadxt_AdjustSync(SfdPly *h, char *buf, int size, int *used);

int sfadxt_AdjDiscard(char *records, int length, int *found);

int sfadxt_InsertSilence(SfdPly *h, int nch, int size);

void sfadxt_ExcludeHdr(SfdPly *h, char *buf, int size, int *used);

char *sfadxt_SearchAlign(SfdPly *h, char *buf, int size);

void sfadxt_ExcludeSilence(SfdPly *h, char *buf, int size, int *used);

int sfadxt_GetNchSfreq(SfdPly *h, int *out12, int *out16);

void sfadxt_ChkPrepFlg(SfdPly *h);

int sfadxt_IsPrepEnd(SfdPly *h);


// src: DW4 src/cri/sfadx.c sfadxt_ChkTermFlg
void sfadxt_ChkTermFlg(SfdPly *h, int flag) {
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

void sfadxt_UpdateFlowCnt(SfdPly *h);

int sfadxt_GetTermSrc(SfdPly *h);

int sfadxt_GetTermDst(SfdPly *h);

void sfadxt_SetTermDst(SfdPly *h, int value);

void sfadxt_SetAdxtHd(SfdPly *h);

int sfadxt_IsEndDecinfo(AdxtObj *adxt);

void sfadxt_SetSvrFreq(SfdPly *h);

int SFADXT_Create(SfdPly *h);


// src: DW4 src/cri/sfadx.c sfadxt_InitInf
int sfadxt_InitInf(SfdPly *h, SfdAdxCtx *ctx) {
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

AdxtObj *sfadxt_CreateEx(SfdAdxCfg *cfg);

AdxtObj *sfadxt_RestoreAdxtHn(void);

void sfadxt_SetTimeFn(SfdPly *h);

int sfadxt_GetTime(void *sfd, int *time, int *unit);

void sfadxt_GetTimeTst(void *blk, AdxtObj *adxt, int *out0, int *out1);

int SFADXT_Destroy(SfdPly *h);

int sfadxt_DestroySub(AdxtObj *adxt);

int sfadxt_SaveAdxtHn(AdxtObj *adxt);

int SFADXT_Standby(void);

int SFADXT_Start(SfdPly *h);

int SFADXT_Stop(SfdPly *h);

int SFADXT_Pause(SfdPly *h, unsigned int mode);

void sfadxt_WaitStart(SfdPly *h, int value);

void sfadxt_DoPause(SfdPly *h, int value);

void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value);

void sfadxt_GetTimeOneFrmAudio(void *blk, int *result, int target);

void SFADXT_GetWrite(SfdPly *h);

void SFADXT_AddWrite(SfdPly *h);

void SFADXT_GetRead(SfdPly *h);

void SFADXT_AddRead(SfdPly *h);

int SFADXT_Seek(SfdPly *h);

SfdRecAudio *sfadxt_GetHd(SfdPly *h);
