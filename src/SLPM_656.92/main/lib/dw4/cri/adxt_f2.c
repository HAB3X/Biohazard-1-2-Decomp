// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define ADXSJD_GetFmtBps func_0012D6D8
#define ADXSJD_GetHdrLen func_0012D6D0
#define ADXSJD_SetExtString func_0012D3B8
#define ADXT_GetDecNumSmpl func_00132E30
#define ADXT_GetFmtBps func_001322A8
#define ADXT_GetHdrLen func_00132258
#define ADXT_GetLpCnt func_00132A20
#define ADXT_GetOutBalance func_00132448
#define ADXT_GetOutVol func_001324E0
#define ADXT_SetKeyString func_00133100
#define ADXT_SetLpFlg func_00132A50
#define E02080818_ADXT_GetDecNumSmpl_parameter_error D_00223D98
#define E02080821_ADXT_GetFmtBps_parameter_error D_002238D8
#define E02080822_ADXT_GetHdrLen_parameter_error D_002238A8
#define E02080824_ADXT_GetOutVol_parameter_error D_00223A28
#define E02080828_ADXT_SetLpFlg_parameter_error D_00223C70
#define E02080829_ADXT_GetLpCnt_parameter_error D_00223C40
#define E02080860_ADXT_SetKeyString_parameter_error D_00223DC8
#define E02080871_ADXT_GetOutBalance_parameter_error D_002239C8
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

void ADXT_Destroy(AdxtObj *adxt);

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


// src: DW4 src/cri/adxt.c ADXT_GetHdrLen
int ADXT_GetHdrLen(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080822_ADXT_GetHdrLen_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetHdrLen(adxt->sjd);
    }
    return 0;
}


// src: DW4 src/cri/adxt.c ADXT_GetFmtBps
int ADXT_GetFmtBps(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080821_ADXT_GetFmtBps_parameter_error);
        return -1;
    }
    if (adxt->stat >= ADXT_STAT_PREP) {
        return ADXSJD_GetFmtBps(adxt->sjd);
    }
    return 0;
}

void ADXT_SetOutPan(AdxtObj *adxt, int ch, int pan);

int ADXT_GetOutPan(AdxtObj *adxt, int ch);

void ADXT_SetOutBalance(AdxtObj *adxt, int balance);


// src: DW4 src/cri/adxt.c ADXT_GetOutBalance
int ADXT_GetOutBalance(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080871_ADXT_GetOutBalance_parameter_error);
        return 0;
    }
    return adxt->outbalance;
}

void ADXT_SetOutVol(AdxtObj *adxt, int vol);


// src: DW4 src/cri/adxt.c ADXT_GetOutVol
int ADXT_GetOutVol(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080824_ADXT_GetOutVol_parameter_error);
        return 0;
    }
    return adxt->outvol;
}

short ADXT_GetDefOutVol(AdxtObj *adxt);

short ADXT_GetDefPan(AdxtObj *adxt, int ch);

char *ADXT_GetDataId(AdxtObj *adxt);

char *ADXT_GetHdrDataId(unsigned char *hdr);

void ADXT_SetDefSvrFreq(int freq);

void ADXT_SetSvrFreq(AdxtObj *adxt, int freq);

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


// src: DW4 src/cri/adxt.c ADXT_GetLpCnt
int ADXT_GetLpCnt(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080829_ADXT_GetLpCnt_parameter_error);
        return -1;
    }
    return adxt->lpcnt;
}


// src: DW4 src/cri/adxt.c ADXT_SetLpFlg
void ADXT_SetLpFlg(AdxtObj *adxt, int flg) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080828_ADXT_SetLpFlg_parameter_error);
        return;
    }
    adxt->lpflg = flg;
}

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


// src: DW4 src/cri/adxt.c ADXT_GetDecNumSmpl
int ADXT_GetDecNumSmpl(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080818_ADXT_GetDecNumSmpl_parameter_error);
        return -1;
    }
    return ADXSJD_GetDecNumSmpl(adxt->sjd);
}

int ADXT_GetDecDtLen(AdxtObj *adxt);

void ADXT_EntryDecFunc(AdxtObj *adxt, AdxtDecFunc func, void *obj);

int ADXT_IsHeader(unsigned char *buf, int len, int *hdrlen);

int ADXT_IsEndcode(unsigned char *buf, int len, int *ftrlen);

int ADXT_InsertSilence(AdxtObj *adxt, int nch, int nsmpl);

void ADXT_SetOutputMono(int flag);


// src: DW4 src/cri/adxt.c ADXT_SetKeyString
void ADXT_SetKeyString(AdxtObj *adxt, char *str) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(E02080860_ADXT_SetKeyString_parameter_error);
        return;
    }
    ADXSJD_SetExtString(adxt->sjd, str);
}

void ADXT_SetDefKeyString(char *str);

Ps2Rna *ADXT_GetRna(AdxtObj *adxt);

void ADXT_ResetDefFmt(AdxtObj *adxt);

void ADXT_StartAfs(AdxtObj *adxt, int ptid, int flid);

void ADXT_StartFnameRange(AdxtObj *adxt, char *fname, int ofst, int nsct);

void ADXT_StartFname(AdxtObj *adxt, char *fname);

void ADXT_StartMem(AdxtObj *adxt, char *data);

void ADXT_StartMem2(AdxtObj *adxt, char *data, int size);

void ADXT_StartMemIdx(AdxtObj *adxt, AcxHeader *acx, int no);
