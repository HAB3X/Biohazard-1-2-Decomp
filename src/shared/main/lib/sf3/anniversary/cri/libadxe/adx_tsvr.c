// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_tsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/structs.h"

#include "sf3/private/libadxe/adx_amp.h"
#include "sf3/private/libadxe/adx_errs.h"
#include "sf3/private/libadxe/adx_rnap.h"
#include "sf3/private/libadxe/adx_sjd.h"
#include "sf3/private/libadxe/adx_stmc.h"
#include "sf3/private/libadxe/adx_tlk.h"
#include "sf3/private/libadxe/lsc.h"

#include "sf3/cri_adxt.h"
#include "sf3/string.h"

extern volatile Sint32 adxt_vsync_cnt;

extern Sint32 adxt_dbg_nch;
extern Sint32 adxt_dbg_ndt;
extern Sint32 adxt_dbg_rna_ndata;

#if defined(TARGET_PS2)
void adxt_trap_entry_lps(ADXT adxt);
#else
void adxt_trap_entry_lps(ADXT adxt);
#endif


#if defined(TARGET_PS2)
void adxt_eos_entry(ADXT adxt);
#else
void adxt_eos_entry(ADXT adxt);
#endif


// src: SF3 src/anniversary/cri/libadxe/adx_tsvr.c adxt_set_outpan
void adxt_set_outpan(ADXT adxt) {
    /* match: goto-shaped loop, kept as matched; no natural loop form has been shown to match. */
    Sint32 i;
    Sint32 num_chan;
    Sint32 def_pan[2];

    num_chan = ADXSJD_GetNumChan(adxt->sjd);

    for (i = 0; i < 2; i++) {
        def_pan[i] = ADXSJD_GetDefPan(adxt->sjd, i);
    }

    if (num_chan == 1) {
        if (adxt->outpan[0] == -0x80) {
            if (def_pan[0] == -0x80) {
                ADXRNA_SetOutPan(adxt->rna, 0, 0);
            } else {
                goto lbl1;
            lbl2:
                ADXRNA_SetOutPan(adxt->rna, 0, adxt->outpan[0]);
            }
        } else {
            if (def_pan[0] == -0x80) {
                goto lbl2;
            lbl1:
                ADXRNA_SetOutPan(adxt->rna, 0, def_pan[0]);
            } else {
                ADXRNA_SetOutPan(adxt->rna, 0, (Sint16)(adxt->outpan[0] & 0xFFFF) + def_pan[0]);
            }
        }
    } else {
        if (adxt->outpan[0] == -0x80) {
            if (def_pan[0] == -0x80) {
                ADXRNA_SetOutPan(adxt->rna, 0, -0xF);
            } else {
                goto lbl3;
            lbl4:
                ADXRNA_SetOutPan(adxt->rna, 0, adxt->outpan[0]);
            }
        } else {
            if (def_pan[0] == -0x80) {
                goto lbl4;
            lbl3:
                ADXRNA_SetOutPan(adxt->rna, 0, def_pan[0]);
            } else {
                ADXRNA_SetOutPan(adxt->rna, 0, adxt->outpan[0] + def_pan[0]);
            }
        }

        if (adxt->outpan[1] == -0x80) {
            if (def_pan[1] == -0x80) {
                ADXRNA_SetOutPan(adxt->rna, 1, 0xF);
            } else {
                goto lbl5;
            lbl6:
                ADXRNA_SetOutPan(adxt->rna, 1, adxt->outpan[1]);
            }
        } else {
            if (def_pan[1] == -0x80) {
                goto lbl6;
            lbl5:
                ADXRNA_SetOutPan(adxt->rna, 1, def_pan[1]);
            } else {
                ADXRNA_SetOutPan(adxt->rna, 1, (Sint16)(adxt->outpan[1] & 0xFFFF) + def_pan[1]);
            }
        }
    }
}

#if defined(TARGET_PS2)
void adxt_nlp_trap_entry(ADXT adxt);
#else
void adxt_nlp_trap_entry(ADXT adxt);
#endif


extern char D_0021D370[];
// src: SF3 src/anniversary/cri/libadxe/adx_tsvr.c adxt_stat_decinfo
void adxt_stat_decinfo(ADXT adxt) {
    Sint32 transpose = 0;
    Sint32 detune = 0;
    ADXSJD sjd = adxt->sjd;
    Sint32 div = 2048;
    Char8 num_chan_str[32];
    Sint32 num_smpl;
    Sint32 sfreq;
    Sint32 num_chan;
    Sint32 num_loop;
    Sint32 blk_smpl;
    Sint32 max_dec_smpl;
    Sint32 lp_end_ofst;
    Sint32 lp_skiplen;

    if ((adxt->pmode < 2U) && (adxt->unkAC == 1)) {
        if (ADXSTM_GetStat(adxt->stm) == 2) {
            return;
        }

        if (adxt->sjf != NULL) {
            SJ_Reset(adxt->sjf);
        }

        adxt_start_stm(adxt, adxt->padB4, adxt->padB8, adxt->padBC, adxt->padC0);
        adxt->unkAC = 0;
    }

    if (ADXSJD_GetStat(sjd) != 2) {
        return;
    }

    num_chan = ADXSJD_GetNumChan(sjd);

    if (adxt->maxnch < num_chan) {
        ADXERR_ItoA2(num_chan, adxt->maxnch, num_chan_str, 16);
        ADXERR_CallErrFunc2(D_0021D370 /* "E9081001 adxt_stat_decinfo: can't play this number of channels" */, num_chan_str);
        ADXT_Stop(adxt);
        return;
    }

    sfreq = ADXSJD_GetSfreq(sjd);
    num_loop = ADXSJD_GetNumLoop(sjd);

    if (num_loop > 0) {
        adxt->maxdecsmpl = (sfreq / adxt->svrfreq) * 3;
    } else {
        adxt->maxdecsmpl = ((sfreq / adxt->svrfreq) * 3) / 2;
    }

    blk_smpl = ADXSJD_GetBlkSmpl(sjd) * 2;
    max_dec_smpl = ((adxt->maxdecsmpl + blk_smpl) / blk_smpl) * blk_smpl;
    adxt->maxdecsmpl = max_dec_smpl;
    ADXSJD_SetMaxDecSmpl(sjd, max_dec_smpl);

    if (num_loop > 0) {
        if (adxt->pmode == 2) {
            adxt->lp_skiplen = 0;
        } else {
            lp_end_ofst = ADXSJD_GetLpEndOfst(sjd);
            adxt->lp_skiplen = div - (lp_end_ofst % div);
            lp_end_ofst += 0x7FF;
            adxt->lp_skiplen %= div;
            adxt->lesct = lp_end_ofst / div;
            ADXSTM_SetEos(adxt->stm, adxt->lesct);
            ADXSTM_EntryEosFunc(adxt->stm, adxt_eos_entry, adxt);
        }

        ADXSJD_GetLpEndPos(sjd);
        adxt->trpnsmpl = ADXSJD_GetLpStartPos(sjd);
        ADXSJD_SetTrapNumSmpl(sjd, adxt->trpnsmpl);
        ADXSJD_SetTrapDtLen(sjd, 0);
        ADXSJD_SetTrapCnt(sjd, 0);
        ADXSJD_EntryTrapFunc(sjd, adxt_trap_entry_lps, adxt);
    } else {
        if (adxt->stm != NULL) {
            ADXSTM_SetEos(adxt->stm, SJCK_LEN_MAX);
        }

        ADXSJD_SetTrapNumSmpl(sjd, ADXSJD_GetTotalNumSmpl(sjd));
        ADXSJD_SetTrapDtLen(sjd, 0);
        ADXSJD_SetTrapCnt(sjd, 0);
        ADXSJD_EntryTrapFunc(sjd, adxt_nlp_trap_entry, adxt);
    }

    sfreq = ADXSJD_GetSfreq(sjd);
    num_chan = ADXSJD_GetNumChan(sjd);
    num_smpl = ADXSJD_GetTotalNumSmpl(sjd);
    ADXRNA_SetBitPerSmpl(adxt->rna, ADXSJD_GetOutBps(sjd));
    ADXRNA_SetSfreq(adxt->rna, sfreq);
    ADXRNA_SetNumChan(adxt->rna, num_chan);
    ADXRNA_SetTotalNumSmpl(adxt->rna, num_smpl);
    ADXRNA_SetOutVol(adxt->rna, adxt->outvol + ADXSJD_GetDefOutVol(adxt->sjd));
    ADXT_GetTranspose(adxt, &transpose, &detune);

    if ((transpose != 0) || (detune != 0)) {
        ADXT_SetTranspose(adxt, transpose, detune);
    }

    adxt_set_outpan(adxt);

    if (adxt->amp != NULL) {
        ADXAMP_SetSfreq(adxt->amp, sfreq);
    }

    if (ADXSJD_GetFormat(sjd) == 2) {
        ADXRNA_SetStmHdInfo(adxt->rna, ADXSJD_GetSpsdInfo(sjd));
    }

    ADXRNA_SetTransSw(adxt->rna, 1);
    adxt->stat = ADXT_STAT_PREP;
}

void adxt_stat_prep(ADXT adxt);


// src: SF3 src/anniversary/cri/libadxe/adx_tsvr.c adxt_stat_playing
void adxt_stat_playing(ADXT adxt) {
    Sint32 i;
    Sint32 num_chan;

    if (ADXSJD_GetStat(adxt->sjd) != 3) {
        return;
    }

    num_chan = ADXSJD_GetNumChan(adxt->sjd);
    adxt_dbg_nch = num_chan;

    for (i = 0; i < num_chan; i++) {
        SJ sj_obj = adxt->sjo[i];
        adxt_dbg_ndt = SJ_GetNumData(sj_obj, 1);

        if (adxt_dbg_ndt >= 64) {
            break;
        }
    }

    if (i == num_chan) {
        adxt->flush_nsmpl = 0;
        adxt->stat = ADXT_STAT_DECEND;
    }
}

#if defined(TARGET_PS2)
#else
void adxt_stat_decend(ADXT adxt);
#endif

void adxt_stat_playend(ADXT adxt);



void ADXT_ExecRdErrChk(ADXT adxt);

void ADXT_ExecRdCompChk(ADXT adxt);

void ADXT_ExecHndl(ADXT adxt);

