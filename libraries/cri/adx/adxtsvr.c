// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxtsvr.c */
/* CRI ADXT server: the states a playing handle goes through (header, start, playing, end), its loop and link
   points, and the watch for stalled reads.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxtsvr.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; a header is the short description at the front of a
   sound file (its rate, channels, loop points and so on); a pipe is CRI's queue of data (SJ) between two parts of the
   library, with two lanes: free room (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); the decoder (unpacker) turns packed
   sound data back into sound values; a loop is a stretch of a sound that plays again and again, as music does; the
   sound player (ADXT) plays one sound from its start to its end; the error numbers and texts are CRI's (listed in
   libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define PS2RNA_SetStopFlag PS2RNA_SetDiscardSw
#include "cri/string_2.h"
#include "cri/adxrna.h"
#include "cri/adxdcd.h"
#include "cri/adxcrs.h"

extern int adxt_eos_rna_ndata;
extern volatile int adxt_vsync_cnt;
void adxt_trap_entry(void *obj);

/* Runs when a looping sound first reaches the start of its loop. It saves the decoder's state at that point (the
   decoder is the part that unpacks the sound; its state is the running numbers its unpacking needs), so every later
   pass can begin from exactly the same state, and sets the "reached this point" mark for the loop's end. From then on
   the mark calls adxt_trap_entry, which jumps back each time. The decoder calls it at the mark that adxt_stat_decinfo
   sets when a looping sound starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsvr.c adxt_trap_entry_lps
void adxt_trap_entry_lps(void *obj) {
    AdxtObj *adxt = obj;
    AdxSjdObj *sjd = adxt->sjd;
    int lpspos = ADXSJD_GetLpStartPos(sjd);
    int lpsofst = ADXSJD_GetLpStartOfst(sjd);
    int lpepos = ADXSJD_GetLpEndPos(sjd);

    /* Save the decoder's state here, so each later pass of the loop starts from the same numbers. */
    ADXSJD_TakeSnapshot(sjd);
    /* Count again from 0 towards the loop's end: the mark comes after the loop's length in sound values. */
    ADXSJD_SetTrapCnt(sjd, 0);
    adxt->trpnsmpl = lpepos - lpspos;
    ADXSJD_SetTrapNumSmpl(sjd, adxt->trpnsmpl);
    /* Tell the decoder where in the data and in the sound it is now: the loop's start. */
    ADXSJD_SetTrapDtLen(sjd, lpsofst);
    ADXSJD_SetDecPos(sjd, lpspos);
    /* From now on the mark calls adxt_trap_entry, which jumps back to the loop's start. */
    ADXSJD_EntryTrapFunc(sjd, adxt_trap_entry, adxt);
}

/* Runs when a sound player's file reader reaches the disc block where the loop ends. With looping on, the reader jumps
   back to the block where the loop starts; with it off, the reader is left to run on to the end of the file. The file
   reader calls it; adxt_stat_decinfo hands it over when a looping sound starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsvr.c adxt_eos_entry
void adxt_eos_entry(void *obj) {
    AdxtObj *adxt = obj;
    AdxStmObj *stm = adxt->stm;
    AdxSjdObj *sjd = adxt->sjd;
    int lpsofst;

    /* Nothing to do without a file reader or decoder. */
    if (stm == 0 || sjd == 0) {
        return;
    }
    lpsofst = ADXSJD_GetLpStartOfst(sjd);
    /* Looping off: no "reached this point" mark (-1), and no end block (0x7FFFFFFF, a block never reached). Looping on:
       go back to the loop's start block. */
    if (adxt->lpflg == 0) {
        ADXSJD_SetTrapNumSmpl(adxt->sjd, -1);
        ADXSTM_SetEos(adxt->stm, 0x7fffffff);
    } else {
        ADXSTM_Seek(stm, lpsofst / ADXT_SCT_LEN);
    }
}

/* Sets the left-right position of a sound player's one or two channels, from the position the game set and the one the
   sound's header (the description at the front of the sound file) asks for (-128 stands for "not set"). Both set: their
   sum. One set: that one. Neither: the middle for mono, far left (-15) and far right (15) for stereo. adxt_stat_decinfo
   calls it once the header has been read.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_tsvr.c adxt_set_outpan
void adxt_set_outpan(AdxtObj *adxt) {
    /* In plain words: for each channel, pick the position as the opening says. -0x80 (-128) is "not set"; -0xF (-15)
       is far left and 0xF (15) far right. The jumps (goto) only share one call between two cases.
       match: a note for programmers: only this spelling rebuilds the game's exact code. Three pairs of cases share
       one call through goto, and two sums are cut to a 16-bit number (one that holds -32,768 to 32,767) first; plain
       if and else give other code. */
    int i;
    int num_chan;
    int def_pan[2];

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
                ADXRNA_SetOutPan(adxt->rna, 0, (short)(adxt->outpan[0] & 0xFFFF) + def_pan[0]);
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
                ADXRNA_SetOutPan(adxt->rna, 1, (short)(adxt->outpan[1] & 0xFFFF) + def_pan[1]);
            }
        }
    }
}

/* Runs when a sound player in "end to end" mode (files played one after another with no gap) reaches the end of one
   file's sound. It steps over the end block of that file and the header of the next, which may lie across two pieces of
   the input pipe's ring, and restarts the decoder on the next file, so the sound carries on without a gap. The decoder
   calls it at the mark that adxt_stat_decinfo sets.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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
    /* Only in "end to end" mode. */
    if (adxt->lnkflg == 0) {
        return;
    }
    skip1 = 0;
    /* Step 1. Take the two pieces of data waiting. The first must begin with the end block; if not, leave the mode. */
    sj->vtbl->getChunk(sj, SJ_LIN_DATA, 0x7fffffff, &ck0);
    sj->vtbl->getChunk(sj, SJ_LIN_DATA, 0x7fffffff, &ck1);
    if (ADX_DecodeFooter(ck0.data, ck0.len, &skip0) != 0) {
        adxt->lnkflg = 0;
        sj->vtbl->ungetChunk(sj, SJ_LIN_DATA, &ck1);
        sj->vtbl->ungetChunk(sj, SJ_LIN_DATA, &ck0);
        return;
    }
    len = skip0;
    /* Step 2. Look for the next file's header mark after the end block, in the first piece and then the second. Not
       found: leave the mode. */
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
    /* Step 3. Use up everything before the header and leave the rest in the pipe. */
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
    /* Step 4. Add the finished file's length to the running offset and restart the decoder, which reads the new
       header. If it does not get as far as decoding, leave the mode; otherwise set the mark for this file's end. */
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

extern char D_0021D370[]; /* "E9081001 adxt_stat_decinfo: can't play this number of channels" */
extern char D_0021D3C8[]; /* "E02080842 ADXT_ExecHndl: parameter error" */
extern int adxt_dbg_nch;
extern int adxt_dbg_ndt;

/* A sound player's "reading the header" stage, run at each pass of the sound server (`svrfreq` passes a second, the
   rate set by ADXT_SetSvrFreq) until the sound's header has been read. It then sets
   everything up from the header and moves the sound player on to "getting ready". In: `adxt`, the sound player.
   ADXT_ExecHndl runs it while the player is in this stage.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_tsvr.c adxt_stat_decinfo
void adxt_stat_decinfo(AdxtObj *adxt) {
    int transpose = 0;
    int detune = 0;
    AdxSjdObj *sjd = adxt->sjd;
    int div = 2048;
    char num_chan_str[32];
    int num_smpl;
    int sfreq;
    int num_chan;
    int num_loop;
    int blk_smpl;
    int max_dec_smpl;
    int lp_end_ofst;
    int lp_skiplen;

    /* Step 1. A file was asked for (play mode under 2: a file by name or a part of a packed archive): wait until the
       file reader has stopped with the old one, then empty the input and start the reader on the new file. */
    if (((unsigned)adxt->pmode < 2U) && (adxt->stm_req == 1)) {
        if (ADXSTM_GetStat(adxt->stm) == ADXSTM_STAT_READ) {
            return;
        }

        if (adxt->sjf != 0) {
            adxt->sjf->vtbl->reset(adxt->sjf);
        }

        adxt_start_stm(adxt, adxt->fname, adxt->dir, adxt->ofst, adxt->nsct);
        adxt->stm_req = 0;
    }

    /* Step 2. Wait until the decoder has read the header. */
    if (ADXSJD_GetStat(sjd) != ADXSJD_STAT_DECODE) {
        return;
    }

    /* Step 3. A sound with more channels than the sound player was made for cannot be played: report it and stop. */
    num_chan = ADXSJD_GetNumChan(sjd);

    if (adxt->maxnch < num_chan) {
        ADXERR_ItoA2(num_chan, adxt->maxnch, num_chan_str, 16);
        ADXERR_CallErrFunc2(D_0021D370, num_chan_str);
        ADXT_Stop(adxt);
        return;
    }

    /* Step 4. Work out how much sound to unpack at each pass of the sound server: one and a half passes' worth of
       sound values (`sfreq / svrfreq` is one pass's worth; three passes' worth for a looping sound), in whole
       blocks. */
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

    /* Step 5 (looping sound). Note the disc block the loop ends in and have the file reader call adxt_eos_entry
       there; set the decoder's mark at the loop's start. */
    if (num_loop > 0) {
        if (adxt->pmode == 2) {
            adxt->lp_skiplen = 0;
        } else {
            /* The bytes to skip after the loop's end within its block, and the block it ends in: adding 0x7FF
               (2,047, one block less one byte) before dividing rounds up to a whole block. */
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
    /* Step 5 (no loop). Set the decoder's mark at the end of the sound, for "end to end" play. */
    } else {
        if (adxt->stm != 0) {
            ADXSTM_SetEos(adxt->stm, 0x7FFFFFFF);
        }

        ADXSJD_SetTrapNumSmpl(sjd, ADXSJD_GetTotalNumSmpl(sjd));
        ADXSJD_SetTrapDtLen(sjd, 0);
        ADXSJD_SetTrapCnt(sjd, 0);
        ADXSJD_EntryTrapFunc(sjd, adxt_nlp_trap_entry, adxt);
    }

    /* Step 6. Give the sound output the sound's details: bits, sampling rate, channels, length, volume and
       left-right positions. */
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

    if (adxt->amp != 0) {
        ADXAMP_SetSfreq(adxt->amp, sfreq);
    }

    if (ADXSJD_GetFormat(sjd) == 2) {
        ADXRNA_SetStmHdInfo(adxt->rna, ADXSJD_GetSpsdInfo(sjd));
    }

    /* Step 7. Let sound flow to the output, and move on to "getting ready". */
    ADXRNA_SetTransSw(adxt->rna, 1);
    adxt->stat = ADXT_STAT_PREP;
}

/* A sound player's "getting ready" stage. Sound is unpacked ahead until enough is waiting (two passes' worth of
   unpacking, `maxdecsmpl` * 2 sound values), the output has no room for another block, or the whole sound is
   unpacked; then the sound player is marked ready and, unless told to wait (paused), starts sounding and moves on to
   "playing". A sound so short that it is already fully unpacked gets silence added after it, so the output has enough
   to start on. ADXT_ExecHndl runs it while the player is in this stage.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsvr.c adxt_stat_prep
void adxt_stat_prep(AdxtObj *adxt) {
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

/* A sound player's "playing" stage. It only watches for the end: once the decoder has finished and every channel's
   waiting sound has fallen under 64 bytes, the sound player moves on to "finishing". ADXT_ExecHndl runs it while the
   sound plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_tsvr.c adxt_stat_playing
void adxt_stat_playing(AdxtObj *adxt) {
    int i;
    int num_chan;

    if (ADXSJD_GetStat(adxt->sjd) != ADXSJD_STAT_DECEND) {
        return;
    }

    num_chan = ADXSJD_GetNumChan(adxt->sjd);
    adxt_dbg_nch = num_chan;

    /* Every channel's waiting sound under 64 bytes: finishing. (adxt_dbg_nch and adxt_dbg_ndt are copies kept for
       developers to look at.) */
    for (i = 0; i < num_chan; i++) {
        SfdSj *sj_obj = adxt->sjo[i];
        adxt_dbg_ndt = sj_obj->vtbl->getNumData(sj_obj, SJ_LIN_DATA);

        if (adxt_dbg_ndt >= 64) {
            break;
        }
    }

    if (i == num_chan) {
        adxt->pad_nsmpl = 0;
        adxt->stat = ADXT_STAT_DECEND;
    }
}

/* A sound player's "finishing" stage. The sound output still holds the last of the sound, so at each pass of the sound
   server silence is fed in behind it to push it out. Once more silence has gone in than there was sound waiting, the
   output is stopped and the sound player is marked "ended". ADXT_ExecHndl runs it while the player is in this stage.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsvr.c adxt_stat_decend
void adxt_stat_decend(AdxtObj *adxt) {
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
    /* Step 1. Take the same amount of free room from every channel's pipe, fill it with silence, and pass it on.
       Pipes count bytes; a sound value is 2 bytes, so `>> 1` (halving) turns bytes into values and `* 2` back. */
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
    /* Step 2. When only silence is left waiting, stop the output: the sound has ended. */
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

/* A sound player's "ended" stage: nothing is left to do. ADXT_ExecHndl runs it once a sound has ended.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsvr.c adxt_stat_playend
void adxt_stat_playend(AdxtObj *adxt) {
}

/* Starts a sound player's sound again from the beginning after a fault: stops the output, decoder and file reader,
   empties every pipe, and starts the reader and decoder afresh. ADXT_ExecErrChk calls it when the player is set to play
   again after a fault.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsvr.c adxt_RcvrReplay
void adxt_RcvrReplay(AdxtObj *adxt) {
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

/* Watches a sound player (one music or voice stream) for trouble, once a pass of the sound server (`svrfreq` passes a
   second). Three faults are looked for: the unpacker stuck, the input running dry, and a failed disc read. What
   happens next depends on the player's recovery setting (nothing, stop, or play again from the start). The first two
   faults are recorded in the player's error code (`ercode`, which ADXT_GetErrCode gives); with "nothing" it stays
   there. A failed disc read does not set it here (ADXT_ExecRdErrChk does that): with "nothing", this check does
   nothing. In: `adxt`, the sound player. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsvr.c ADXT_ExecErrChk
void ADXT_ExecErrChk(AdxtObj *adxt) {
    int stat;
    int pos;
    int n;

    stat = adxt->stat;
    /* Check 1. While playing, and while the unpacker (the part that turns packed sound into sound values) is not in the
       player's own stage, its position has not moved for 5 seconds' worth of passes (`svrfreq` * 5): an unpacking
       fault. The sound player is stopped (for both the "stop" and "play again" settings). */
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
    /* Check 2. The input has stayed almost empty (under 64 bytes) for 5 seconds while playing, or 20 seconds before:
       the data is not arriving. The sound player is stopped or started again, by its setting. */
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
    /* Check 3. The file reader reports a failed disc read: stopped or started again by the same setting; the error
       code is not set here. */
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

/* Marks a sound player as failed when its file reader or its file queue reports a disc read that could not be done. The
   fault is filed under the "short of data" error code (ADXT_ERR_SHRTBUF). ADXT_ExecHndl calls it at each pass of the
   sound server.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsvr.c ADXT_ExecRdErrChk
void ADXT_ExecRdErrChk(AdxtObj *adxt) {
    if (adxt->stm != 0 && ADXSTM_GetStat(adxt->stm) == ADXSTM_STAT_ERROR) {
        adxt->ercode = ADXT_ERR_SHRTBUF;
        adxt->stat = ADXT_STAT_ERROR;
    }
    if (adxt->lsc != 0 && LSC_GetStat(adxt->lsc) == LSC_STAT_ERROR) {
        adxt->ercode = ADXT_ERR_SHRTBUF;
        adxt->stat = ADXT_STAT_ERROR;
    }
}

/* Says whether a disc read is under way for a sound player right now (1 when one is), through its own file reader or
   its file queue's; 0 when it has neither. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsvr.c ADXT_GetStatRead
int ADXT_GetStatRead(AdxtObj *adxt) {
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

/* Does one pass of work for a sound player: runs the function for its present stage, then checks for a finished read
   and for read errors. A missing player is reported as an error ("ADXT_ExecHndl: parameter error"). The sound server
   runs it for every sound player, each time it runs (ADXT_ExecServer).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxtsvr.c ADXT_ExecHndl
void ADXT_ExecHndl(AdxtObj *adxt) {
    if (adxt == 0) {
        ADXERR_CallErrFunc1(D_0021D3C8);
        return;
    }
    if (adxt->stat == ADXT_STAT_PLAYING) {
        adxt_stat_playing(adxt);
    } else if (adxt->stat == ADXT_STAT_DECINFO) {
        adxt_stat_decinfo(adxt);
    } else if (adxt->stat == ADXT_STAT_PREP) {
        adxt_stat_prep(adxt);
    } else if (adxt->stat == ADXT_STAT_DECEND) {
        adxt_stat_decend(adxt);
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        adxt_stat_playend(adxt);
    }
    ADXT_ExecRdCompChk(adxt);
    ADXT_ExecRdErrChk(adxt);
}
