// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxtsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define PS2RNA_SetStopFlag PS2RNA_SetDiscardSw
#include "dw4/cri/cri_adxt.h"
#include "dw4/string.h"
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxamp.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/ps2rna.h"

extern int adxt_eos_rna_ndata;

extern volatile int adxt_vsync_cnt;

void adxt_trap_entry(void *obj);

/* Trap at the loop start: keeps the decoder's history there and arms the loop-end trap. */
// src: DW4 src/cri/adxtsvr.c adxt_trap_entry_lps
void adxt_trap_entry_lps(void *obj)  {
    AdxtObj *adxt = obj;
    AdxSjdObj *sjd = adxt->sjd;
    int lpspos = ADXSJD_GetLpStartPos(sjd);
    int lpsofst = ADXSJD_GetLpStartOfst(sjd);
    int lpepos = ADXSJD_GetLpEndPos(sjd);

    ADXSJD_TakeSnapshot(sjd);
    ADXSJD_SetTrapCnt(sjd, 0);
    adxt->trpnsmpl = lpepos - lpspos;
    ADXSJD_SetTrapNumSmpl(sjd, adxt->trpnsmpl);
    ADXSJD_SetTrapDtLen(sjd, lpsofst);
    ADXSJD_SetDecPos(sjd, lpspos);
    ADXSJD_EntryTrapFunc(sjd, adxt_trap_entry, adxt);
}

void adxt_trap_entry(void *obj);

/* The stream reached the loop end sector: rewind it to the loop start, or let it run on when looping is off. */
// src: DW4 src/cri/adxtsvr.c adxt_eos_entry
void adxt_eos_entry(void *obj)  {
    AdxtObj *adxt = obj;
    AdxStmObj *stm = adxt->stm;
    AdxSjdObj *sjd = adxt->sjd;
    int lpsofst;

    if (stm == 0 || sjd == 0) {
        return;
    }
    lpsofst = ADXSJD_GetLpStartOfst(sjd);
    if (adxt->lpflg == 0) {
        ADXSJD_SetTrapNumSmpl(adxt->sjd, -1);
        ADXSTM_SetEos(adxt->stm, 0x7fffffff);
    } else {
        ADXSTM_Seek(stm, lpsofst / ADXT_SCT_LEN);
    }
}

/* At a loop point: skips the footer and the next header (which may run into the following chunk) and restarts
   the stream decoder; turns linking off when there is nothing to link to. */
// src: DW4 src/cri/adxtsvr.c adxt_nlp_trap_entry
void adxt_nlp_trap_entry(void *obj) {
    AdxtObj *adxt = obj;
    AdxSjdObj *sjd;
    SfdSj *sj;
    SfdSjChunk ck0;
    SfdSjChunk rest0;
    SfdSjChunk ck1;
    SfdSjChunk rest1;
    short skip0;
    short skip1;
    int len;
    int found0;
    int found1;
    int len1;

    sjd = adxt->sjd;
    sj = adxt->sji;
    if (adxt->lnkflg == 0) {
        return;
    }
    skip1 = 0;
    sj->vtbl->getChunk(sj, SJ_LIN_DATA, 0x7fffffff, &ck0);
    sj->vtbl->getChunk(sj, SJ_LIN_DATA, 0x7fffffff, &ck1);
    if (ADX_DecodeFooter(ck0.data, ck0.len, &skip0) != 0) {
        adxt->lnkflg = 0;
        sj->vtbl->ungetChunk(sj, SJ_LIN_DATA, &ck1);
        sj->vtbl->ungetChunk(sj, SJ_LIN_DATA, &ck0);
        return;
    }
    len = skip0;
    found0 = ADX_ScanInfoCode(ck0.data + len, ck0.len - len, &skip0);
    found1 = -1;
    if (found0 != 0) {
        found1 = ADX_ScanInfoCode(ck1.data, ck1.len, &skip1);
    }
    len += skip0;
    len1 = skip1;
    if (found0 != 0 && found1 != 0) {
        sj->vtbl->ungetChunk(sj, SJ_LIN_DATA, &ck1);
        sj->vtbl->ungetChunk(sj, SJ_LIN_DATA, &ck0);
        adxt->lnkflg = 0;
        return;
    } else if (found0 == 0) {
        sj->vtbl->ungetChunk(sj, SJ_LIN_DATA, &ck1);
        SJ_SplitChunk(&ck0, len, &ck0, &rest0);
        sj->vtbl->putChunk(sj, SJ_LIN_FREE, &ck0);
        sj->vtbl->ungetChunk(sj, SJ_LIN_DATA, &rest0);
    } else {
        sj->vtbl->putChunk(sj, SJ_LIN_FREE, &ck0);
        SJ_SplitChunk(&ck1, len1, &ck1, &rest1);
        sj->vtbl->putChunk(sj, SJ_LIN_FREE, &ck1);
        sj->vtbl->ungetChunk(sj, SJ_LIN_DATA, &rest1);
    }
    adxt->decofst += ADXSJD_GetDecNumSmpl(sjd);
    ADXSJD_Stop(sjd);
    ADXSJD_Start(sjd);
    ADXSJD_ExecHndl(sjd);
    if (ADXSJD_GetStat(sjd) != ADXSJD_STAT_DECODE) {
        adxt->lnkflg = 0;
    } else {
        ADXSJD_SetMaxDecSmpl(sjd, adxt->maxdecsmpl);
        ADXSJD_SetTrapNumSmpl(sjd, ADXSJD_GetTotalNumSmpl(sjd));
        ADXSJD_SetTrapDtLen(sjd, 0);
        ADXSJD_SetTrapCnt(sjd, 0);
    }
}

/* State PREP: once enough output is queued, or the decoder has ended, playback starts; a handle
 * told to wait for its start only reports that it is ready. A stream that has already ended gets
 * one decode step of silence in every output channel. */
// src: DW4 src/cri/adxtsvr.c adxt_stat_prep
void adxt_stat_prep(AdxtObj *adxt)  {
    SfdSjChunk ck;
    Ps2Rna *rna;
    AdxSjdObj *sjd;
    int ndata;
    int nroom;
    int nch;
    int len;
    int i;
    SfdSj *sjo;

    rna = adxt->rna;
    sjd = adxt->sjd;
    ndata = ADXRNA_GetNumData(rna);
    nroom = ADXRNA_GetNumRoom(rna);
    if (ndata >= adxt->maxdecsmpl * 2 || ADXSJD_GetBlkSmpl(sjd) >= nroom
        || ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        if (adxt->pstwait_flag == 0) {
            if (adxt->pause_flag == 0) {
                ADXRNA_SetPlaySw(rna, 1);
                adxt->vtime = 0;
                adxt->vbase = adxt_vsync_cnt;
            }
            adxt->stat = ADXT_STAT_PLAYING;
        }
        adxt->pstready_flag = 1;
    }
    if (ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        nch = ADXT_GetNumChan(adxt);
        len = adxt->maxdecsmpl * nch * 2;
        for (i = 0; i < nch; i++) {
            sjo = adxt->sjo[i];
            sjo->vtbl->getChunk(sjo, SJ_LIN_FREE, len, &ck);
            memset(ck.data, 0, ck.len);
            sjo->vtbl->putChunk(sjo, SJ_LIN_DATA, &ck);
        }
    }
}

/* State DECEND: pads every output channel with silence up to one decode step, and stops the
 * renderer (state PLAYEND) once all queued samples have been played. */
// src: DW4 src/cri/adxtsvr.c adxt_stat_decend
void adxt_stat_decend(AdxtObj *adxt)  {
    SfdSjChunk ck[2];
    SfdSjChunk rest[2];
    int nch;
    int i;
    unsigned int nsmpl;
    unsigned int n;
    int nmax;
    int m;

    adxt_eos_rna_ndata = ADXRNA_GetNumData(adxt->rna);
    nch = ADXSJD_GetNumChan(adxt->sjd);
    ADXCRS_Lock();
    nsmpl = adxt->maxdecsmpl;
    for (i = 0; i < nch; i++) {
        adxt->sjo[i]->vtbl->getChunk(adxt->sjo[i], SJ_LIN_FREE, nsmpl * 2, &ck[i]);
        n = (unsigned int)ck[i].len >> 1;
        if (n < nsmpl) {
            nsmpl = n;
        }
    }
    for (i = 0; i < nch; i++) {
        SJ_SplitChunk(&ck[i], nsmpl * 2, &ck[i], &rest[i]);
        memset(ck[i].data, 0, ck[i].len);
        adxt->sjo[i]->vtbl->putChunk(adxt->sjo[i], SJ_LIN_DATA, &ck[i]);
        adxt->sjo[i]->vtbl->ungetChunk(adxt->sjo[i], SJ_LIN_FREE, &rest[i]);
    }
    nmax = 0;
    adxt->pad_nsmpl += nsmpl;
    ADXCRS_Unlock();
    for (i = 0; i < nch; i++) {
        m = (unsigned int)adxt->sjo[i]->vtbl->getNumData(adxt->sjo[i], SJ_LIN_DATA) >> 1;
        if (m >= nmax) {
            nmax = m;
        }
    }
    if (nmax + ADXRNA_GetNumData(adxt->rna) - adxt->pad_nsmpl <= 0) {
        ADXRNA_SetTransSw(adxt->rna, 0);
        ADXRNA_SetPlaySw(adxt->rna, 0);
        PS2RNA_SetStopFlag(adxt->rna, 1);
        adxt->stat = ADXT_STAT_PLAYEND;
    }
}

// src: DW4 src/cri/adxtsvr.c adxt_stat_playend
void adxt_stat_playend(AdxtObj *adxt)  {
}

/* Restarts a handle from the start of its input. */
// src: DW4 src/cri/adxtsvr.c adxt_RcvrReplay
void adxt_RcvrReplay(AdxtObj *adxt)  {
    int i;

    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, 0);
    ADXRNA_SetPlaySw(adxt->rna, 0);
    ADXSJD_Stop(adxt->sjd);
    ADXCRS_Unlock();
    if (adxt->stm != 0) {
        ADXSTM_Stop(adxt->stm);
        adxt->sji->vtbl->reset(adxt->sji);
    }
    ADXCRS_Lock();
    for (i = 0; i < adxt->maxnch; i++) {
        adxt->sjo[i]->vtbl->reset(adxt->sjo[i]);
    }
    if (adxt->stm != 0) {
        ADXSTM_Seek(adxt->stm, 0);
        ADXSTM_Start(adxt->stm);
    }
    adxt_start_sj(adxt, adxt->sji);
    ADXCRS_Unlock();
}

/* Error watchdog: flags a stalled decoder or a starved input (5 seconds of server calls, 20 before
 * playback) and, by the auto-recovery mode, stops or restarts the handle; the same for a read error. */
// src: DW4 src/cri/adxtsvr.c ADXT_ExecErrChk
void ADXT_ExecErrChk(AdxtObj *adxt)  {
    int stat;
    int pos;
    int n;

    stat = adxt->stat;
    if (stat == ADXT_STAT_PLAYING && adxt->pause_flag == 0 && ADXSJD_GetStat(adxt->sjd) != stat) {
        pos = ADXSJD_GetDecNumSmpl(adxt->sjd);
        if (adxt->edecpos == pos) {
            adxt->edeccnt++;
            if (adxt->svrfreq * 5 < adxt->edeccnt) {
                adxt->ercode = ADXT_ERR_SNDBLK;
            }
        } else {
            adxt->edeccnt = 0;
        }
        adxt->edecpos = pos;
        if (adxt->ercode != ADXT_ERR_OK) {
            if (adxt->autorcvr == ADXT_RMODE_STOP || adxt->autorcvr == ADXT_RMODE_REPLAY) {
                ADXT_Stop(adxt);
            }
            if (adxt->autorcvr != ADXT_RMODE_NOACT) {
                adxt->ercode = ADXT_ERR_OK;
                adxt->edeccnt = 0;
            }
        }
    } else {
        adxt->edeccnt = 0;
    }
    if (stat >= ADXT_STAT_DECINFO && stat <= ADXT_STAT_PLAYING && adxt->pause_flag == 0
        && ADXSJD_GetStat(adxt->sjd) != ADXSJD_STAT_DECEND) {
        n = (adxt->sji != 0) ? adxt->sji->vtbl->getNumData(adxt->sji, SJ_LIN_DATA) : 0;
        if (n < 64) {
            adxt->eshrtcnt++;
            if (stat == ADXT_STAT_PLAYING) {
                if (adxt->svrfreq * 5 < adxt->eshrtcnt) {
                    adxt->ercode = ADXT_ERR_SHRTBUF;
                }
            } else {
                if (adxt->svrfreq * 20 < adxt->eshrtcnt) {
                    adxt->ercode = ADXT_ERR_SHRTBUF;
                }
            }
            if (adxt->ercode != ADXT_ERR_OK) {
                if (adxt->autorcvr == ADXT_RMODE_STOP) {
                    ADXT_Stop(adxt);
                } else if (adxt->autorcvr == ADXT_RMODE_REPLAY) {
                    adxt_RcvrReplay(adxt);
                }
                if (adxt->autorcvr != ADXT_RMODE_NOACT) {
                    adxt->ercode = ADXT_ERR_OK;
                    adxt->eshrtcnt = 0;
                }
            }
        } else {
            adxt->eshrtcnt = 0;
        }
    } else {
        adxt->eshrtcnt = 0;
    }
    if (adxt->stm != 0 && ADXSTM_GetStat(adxt->stm) == ADXSTM_STAT_ERROR) {
        if (adxt->autorcvr == ADXT_RMODE_STOP) {
            ADXT_Stop(adxt);
        } else if (adxt->autorcvr == ADXT_RMODE_REPLAY) {
            adxt_RcvrReplay(adxt);
        }
        if (adxt->autorcvr != ADXT_RMODE_NOACT) {
            adxt->ercode = ADXT_ERR_OK;
            adxt->eshrtcnt = 0;
        }
    }
}

/* A read error of the stream or of the seamless list puts the handle in state ERROR. */
// src: DW4 src/cri/adxtsvr.c ADXT_ExecRdErrChk
void ADXT_ExecRdErrChk(AdxtObj *adxt)  {
    if (adxt->stm != 0 && ADXSTM_GetStat(adxt->stm) == ADXSTM_STAT_ERROR) {
        adxt->ercode = ADXT_ERR_SHRTBUF;
        adxt->stat = ADXT_STAT_ERROR;
    }
    if (adxt->lsc != 0 && LSC_GetStat(adxt->lsc) == LSC_STAT_ERROR) {
        adxt->ercode = ADXT_ERR_SHRTBUF;
        adxt->stat = ADXT_STAT_ERROR;
    }
}

/* Whether a disc read is in flight for the handle's stream (or its seamless list's stream). */
// src: DW4 src/cri/adxtsvr.c ADXT_GetStatRead
int ADXT_GetStatRead(AdxtObj *adxt)  {
    if (adxt == 0) {
        return 0;
    }
    if (adxt->stm == 0) {
        if (adxt->lsc == 0) {
            return 0;
        }
        if (adxt->lsc->stm != 0) {
            return ADXSTM_GetReadFlg(adxt->lsc->stm);
        }
        return 0;
    }
    return ADXSTM_GetReadFlg(adxt->stm);
}
