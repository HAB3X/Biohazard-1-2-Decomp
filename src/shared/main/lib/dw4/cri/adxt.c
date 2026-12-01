// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/adxsjd_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxstm_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_adxt.h"
#include "dw4/string.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxamp.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/ps2rna.h"

#define ADXT_OBUF_SIZE 8192         /* bytes of output per channel */
#define ADXT_OBUF_DIST 8288         /* stride between channel buffers, ADXT_OBUF_SIZE plus the extra area */
#define ADXT_CH_WORK 16576          /* output work per channel: two ADXT_OBUF_DIST halves */
#define ADXT_IBUF_XLEN 36
#define ADXT_FNBUF_LEN 292          /* file name buffer, plus the extra area, after ibuf */
#define ADXT_PL2_WORK 1024          /* Pro Logic II work ahead of a handle's own work */
#define ADXT_TIME_RESYNC_MS 60.0f
#define ADXT_MEM_SIZE 0x40000000    /* an in-memory stream of unknown length */

#define BSWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | ((x) << 24))

extern enum AdxtTmode {
    ADXT_TMODE_STD = 0,      
    ADXT_TMODE_NTSC = 1,
    ADXT_TMODE_PAL = 2
};

extern int adxt_vsync_cnt;
extern int adxt_time_mode;

extern volatile int adxt_svr_phase;
extern int adxt_def_svrfreq;
extern int adxt_svrfreq;
extern AdxtHookFunc adxt_detach_ahx;
extern AdxtHookFunc adxt_detach_mpa;
extern AdxtHookFunc adxt_stop_func;
extern int adxt_time_resync_cnt;
extern int adxt_dbg_time_sw;
extern int adxt_time_unit;
extern float adxt_time_diff;
extern char adxt_hdr_dataid[];

extern char ntmp0_4d_ntmp2_4d_sum_4d[];
extern char niop0_4d_niop2_4d_sum_4d[];
extern char stat_4d_ttl_4d[];
extern char E02080804_ADXT_Create_parameter_error[];
extern char E03100801_ADXT_Create_Too_many_handles[];
extern char E02080805_ADXT_Destroy_parameter_error[];
extern char E02080812_ADXT_StartSj_parameter_error[];
extern char E02080813_ADXT_Stop_parameter_error[];
extern char E02080814_ADXT_GetStat_parameter_error[];
extern char E02080815_ADXT_GetTime_parameter_error[];
extern char E02080817_ADXT_GetNumSmpl_parameter_error[];
extern char E02080819_ADXT_GetSfreq_parameter_error[];
extern char E02080820_ADXT_GetNumChan_parameter_error[];
extern char E02080822_ADXT_GetHdrLen_parameter_error[];
extern char E02080821_ADXT_GetFmtBps_parameter_error[];
extern char E02080825_ADXT_SetOutPan_parameter_error[];
extern char E8101208_ADXT_SetOutPan_parameter_error[];
extern char E02080826_ADXT_GetOutPan_parameter_error[];
extern char E02080870_ADXT_SetOutBalance_parameter_error[];
extern char E02080871_ADXT_GetOutBalance_parameter_error[];
extern char E02080823_ADXT_SetOutVol_parameter_error[];
extern char E02080824_ADXT_GetOutVol_parameter_error[];
extern char E02080840_ADXT_SetSvrFreq_parameter_error[];
extern char E02080838_ADXT_SetReloadTime_parameter_error[];
extern char E03111501_ADXT_ResetReloadTime_parameter_error[];
extern char E02080839_ADXT_SetReloadSct_parameter_error[];
extern char E02080834_ADXT_GetNumSctIbuf_parameter_error[];
extern char E02080837_ADXT_GetNumSmplObuf_parameter_error[];
extern char E02080835_ADXT_GetIbufRemainTime_parameter_error[];
extern char E02080836_ADXT_IsIbufSafety_parameter_error[];
extern char E02080802_ADXT_IsCompleted_parameter_error[];
extern char E02080843_ADXT_GetErrCode_parameter_error[];
extern char E02080844_ADXT_ClearErrCode_parameter_error[];
extern char E02080829_ADXT_GetLpCnt_parameter_error[];
extern char E02080828_ADXT_SetLpFlg_parameter_error[];
extern char E02080833_ADXT_GetInputSj_parameter_error[];
extern char E02080830_ADXT_SetWaitPlayStart_parameter_error[];
extern char E02080831_ADXT_IsReadyPlayStart_parameter_error[];
extern char E02080846_ADXT_Pause_parameter_error[];
extern char E02080847_ADXT_GetStatPause_parameter_error[];
extern char E02080818_ADXT_GetDecNumSmpl_parameter_error[];
extern char E04041901_ADXT_GetDecDtLen_parameter_error[];
extern char E02080860_ADXT_SetKeyString_parameter_error[];
extern char E02080811_ADXT_StartAfs_parameter_error[];
extern char E8101202_ADXT_StartAfs_can_t_open[];
extern char E02080807_ADXT_StartFnameRange_parameter_error[];
extern char E02080809_ADXT_StartMem2_parameter_error[];
extern char E8101207_can_t_create_sj_ADXT_StartMem[];
extern char E02080810_ADXT_StartMemIdx_parameter_error[];
extern char E8101207_can_t_create_sj_ADXT_StartMemIdx[];

void ADXSJD_EntryDecFunc(AdxSjdObj *sjd, AdxtDecFunc func, void *obj);

void adxt_disp_rna_stat(AdxtObj *adxt);

AdxtObj *ADXT_Create(int maxnch, char *work, int worksize);

AdxtObj *ADXT_CreatePl2(char *work, int worksize);

void ADXT_DetachAhx(AdxtObj *adxt);

void adxt_detach_ac3(AdxtObj *adxt);

void ADXT_DetachPl2(AdxtObj *adxt);


// src: DW4 src/cri/adxt.c ADXT_Destroy
void ADXT_Destroy(AdxtObj *adxt) {
    AdxStmObj *stm;
    int i;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080805_ADXT_Destroy_parameter_error);
        return;
    }
    adxt_detach_ac3(adxt); /* Outbreak's detaches no AHX */
    ADXT_DetachPl2(adxt);
    if (adxt->used == 1) {
        ADXT_Stop(adxt);
    }
    if (adxt->rna != 0) {
        Ps2Rna *rna = adxt->rna;
        adxt->rna = 0;
        ADXRNA_Destroy(rna);
    }
    if (adxt->sjd != 0) {
        AdxSjdObj *sjd = adxt->sjd;
        adxt->sjd = 0;
        ADXSJD_Destroy(sjd);
    }
    if ((stm = adxt->stm) != 0) {
        adxt->stm = 0;
        ADXSTM_EntryEosFunc(stm, 0, 0);
        ADXSTM_Destroy(stm);
    }
    if (adxt->lsc != 0) {
        LscObj *lsc = adxt->lsc;
        adxt->lsc = 0;
        LSC_Destroy(lsc);
    }
    ADXCRS_Lock();
    if (adxt->sjf != 0) {
        SfdSj *sj = adxt->sjf;
        adxt->sjf = 0;
        sj->vtbl->destroy(sj);
    }
    for (i = 0; i < adxt->maxnch; i++) {
        if (adxt->sjo[i] != 0) {
            SfdSj *sj = adxt->sjo[i];
            adxt->sjo[i] = 0;
            sj->vtbl->destroy(sj);
        }
        if (adxt->ampsji[i] != 0) {
            SfdSj *sj = adxt->ampsji[i];
            adxt->ampsji[i] = 0;
            sj->vtbl->destroy(sj);
        }
        if (adxt->ampsjo[i] != 0) {
            SfdSj *sj = adxt->ampsjo[i];
            adxt->ampsjo[i] = 0;
            sj->vtbl->destroy(sj);
        }
    }
    if (adxt->amp != 0) {
        AdxAmpObj *amp = adxt->amp;
        adxt->amp = 0;
        ADXAMP_Destroy(amp);
    }
    memset(adxt, 0, sizeof(AdxtObj));
    adxt->used = 0;
    ADXCRS_Unlock();
}

void ADXT_DestroyAll(void);

void ADXT_CloseAllHandles(void);

void adxt_start_sj(AdxtObj *adxt, SfdSj *sji);

void adxt_start_stm(AdxtObj *adxt, char *fname, void *dir, int ofst, int nsct);

void ADXT_StartSj(AdxtObj *adxt, SfdSj *sj);

void ADXT_StopWithoutLsc(AdxtObj *adxt);

void ADXT_Stop(AdxtObj *adxt);

int ADXT_GetStat(AdxtObj *adxt);

void ADXT_SetTimeMode(int mode);

void ADXT_GetTimeSfreq(AdxtObj *adxt, int *ncount, int *tscale);

void ADXT_GetTimeSfreq2(AdxtObj *adxt, int *ncount, int *tscale);

void adxt_time_adjust_trap(void);

void ADXT_GetTime(AdxtObj *adxt, int *ncount, int *tscale);

int ADXT_GetTimeReal(AdxtObj *adxt);

int ADXT_GetNumSmpl(AdxtObj *adxt);

int ADXT_GetSfreq(AdxtObj *adxt);

int ADXT_GetNumChan(AdxtObj *adxt);

int ADXT_GetHdrLen(AdxtObj *adxt);

int ADXT_GetFmtBps(AdxtObj *adxt);

void ADXT_SetOutPan(AdxtObj *adxt, int ch, int pan);

int ADXT_GetOutPan(AdxtObj *adxt, int ch);

void ADXT_SetOutBalance(AdxtObj *adxt, int balance);

int ADXT_GetOutBalance(AdxtObj *adxt);

void ADXT_SetOutVol(AdxtObj *adxt, int vol);

int ADXT_GetOutVol(AdxtObj *adxt);

short ADXT_GetDefOutVol(AdxtObj *adxt);

short ADXT_GetDefPan(AdxtObj *adxt, int ch);

char *ADXT_GetDataId(AdxtObj *adxt);

char *ADXT_GetHdrDataId(unsigned char *hdr);

void ADXT_SetDefSvrFreq(int freq);


// src: DW4 src/cri/adxt.c ADXT_SetSvrFreq
void ADXT_SetSvrFreq(AdxtObj *adxt, int freq) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080840_ADXT_SetSvrFreq_parameter_error);
        return;
    }
    adxt->svrfreq = freq; /* Outbreak's keeps no library-wide frequency */
}

void ADXT_SetReloadTime(AdxtObj *adxt, float time, int nch, int sfreq);

void ADXT_ResetReloadTime(AdxtObj *adxt);

void ADXT_SetReloadSct(AdxtObj *adxt, int minsct);

short ADXT_GetReloadSct(AdxtObj *adxt);

int ADXT_GetNumSctIbuf(AdxtObj *adxt);

int ADXT_GetNumSmplObuf(AdxtObj *adxt, int ch);

float ADXT_GetIbufRemainTime(AdxtObj *adxt);

int ADXT_IsIbufSafety(AdxtObj *adxt);

void ADXT_SetAutoRcvr(AdxtObj *adxt, int rmode);

int ADXT_IsCompleted(AdxtObj *adxt);

void ADXT_ExecServer(void);

void ADXT_ExecSvr(void);

int ADXT_GetErrCode(AdxtObj *adxt);

void ADXT_ClearErrCode(AdxtObj *adxt);

int ADXT_GetLpCnt(AdxtObj *adxt);

void ADXT_SetLpFlg(AdxtObj *adxt, int flg);

SfdSj *ADXT_GetInputSj(AdxtObj *adxt);

void ADXT_SetWaitPlayStart(AdxtObj *adxt, int flg);

int ADXT_IsReadyPlayStart(AdxtObj *adxt);

void ADXT_Pause(AdxtObj *adxt, int sw);

int ADXT_GetStatPause(AdxtObj *adxt);

void ADXT_SetOutMode(int mode);

int ADXT_GetOutMode(void);

void ADXT_SetTranspose(AdxtObj *adxt, int fxch, int fxlev);

void ADXT_GetTranspose(AdxtObj *adxt, int *fxch, int *fxlev);

AdxStmObj *ADXT_GetStm(AdxtObj *adxt);

void ADXT_TermSupply(AdxtObj *adxt);

void ADXT_SetDrctLvl(AdxtObj *adxt, int lvl);

int ADXT_GetDrctLvl(AdxtObj *adxt);

void ADXT_SetFilter(AdxtObj *adxt, int coff, int q);

void ADXT_GetFilter(AdxtObj *adxt, int *coff, int *q);

void ADXT_SetSurround(AdxtObj *adxt, int sw);

void ADXT_GetSurround(AdxtObj *adxt, int *sw);

void ADXT_EntryErrFunc(AdxtErrFunc func, void *obj);

int ADXT_DiscardSmpl(AdxtObj *adxt, int nsmpl);

int ADXT_GetTimeOfst(AdxtObj *adxt);

void ADXT_SetTimeOfst(AdxtObj *adxt, int ofst);

void ADXT_AdjustSmpl(AdxtObj *adxt, int nsmpl);

void ADXT_SetLnkSw(AdxtObj *adxt, int sw);

int ADXT_GetLnkSw(AdxtObj *adxt);

void ADXT_EntryFltFunc(AdxtObj *adxt, AdxtFltFunc func, void *obj);

int ADXT_GetDecNumSmpl(AdxtObj *adxt);

int ADXT_GetDecDtLen(AdxtObj *adxt);

void ADXT_EntryDecFunc(AdxtObj *adxt, AdxtDecFunc func, void *obj);

int ADXT_IsHeader(unsigned char *buf, int len, int *hdrlen);

int ADXT_IsEndcode(unsigned char *buf, int len, int *ftrlen);

int ADXT_InsertSilence(AdxtObj *adxt, int nch, int nsmpl);

void ADXT_SetOutputMono(int flag);

void ADXT_SetKeyString(AdxtObj *adxt, char *str);

void ADXT_SetDefKeyString(char *str);

Ps2Rna *ADXT_GetRna(AdxtObj *adxt);

void ADXT_ResetDefFmt(AdxtObj *adxt);


/* Plays file `flid` of AFS partition `ptid`; the stream itself starts once the handle has stopped. */
// src: DW4 src/cri/adxt.c ADXT_StartAfs
void ADXT_StartAfs(AdxtObj *adxt, int ptid, int flid) {
    char idstr[16];
    void *dir;
    int ofst;
    int nsct;

    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080811_ADXT_StartAfs_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    if (ADXF_GetFnameRangeEx(ptid, flid, adxt->fnbuf, &dir, &ofst, &nsct) != 0) {
        return;
    }
    if (adxt->stm == 0) {
        ADXERR_ItoA2(ptid, flid, idstr, 16);
        ADXERR_CallErrFunc2(E8101202_ADXT_StartAfs_can_t_open, idstr);
        adxt->ercode = ADXT_ERR_SHRTBUF;
        adxt->stat = ADXT_STAT_ERROR;
    } else {
        adxt->fname = adxt->fnbuf;
        adxt->dir = dir;
        adxt->ofst = ofst;
        adxt->nsct = nsct;
        adxt->stat = ADXT_STAT_DECINFO;
        adxt->stm_req = 1;
        adxt->pmode = ADXT_PMODE_AFS;
        adxt->lnkflg = 0; /* Outbreak's clears the switch itself */
    }
}

void ADXT_StartFnameRange(AdxtObj *adxt, char *fname, int ofst, int nsct);

void ADXT_StartFname(AdxtObj *adxt, char *fname);

void ADXT_StartMem(AdxtObj *adxt, char *data);


// src: DW4 src/cri/adxt.c ADXT_StartMem2
void ADXT_StartMem2(AdxtObj *adxt, char *data, int size) {
    SfdSj *sj;

    if (adxt == 0 || data == 0 || size < 0) {
        ADXERR_CallErrFunc1(E02080809_ADXT_StartMem2_parameter_error);
        return;
    }
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    sj = SJMEM_Create(data, size);
    if (sj == 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc1(E8101207_can_t_create_sj_ADXT_StartMem);
        return;
    }
    adxt_start_sj(adxt, sj);
    adxt->pmode = ADXT_PMODE_MEM;
    adxt->lnkflg = 0; /* Outbreak's clears the switch itself */
    ADXCRS_Unlock();
}

void ADXT_StartMemIdx(AdxtObj *adxt, AcxHeader *acx, int no);
