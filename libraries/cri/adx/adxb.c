// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxb.c */
/* CRI ADX decoder (ADXB): choosing the header reader, the handle's settings and the decode step of ADX blocks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; a header is the short description at the front of a sound file (its rate, channels, loop points and so
   on); the decoder (unpacker) turns packed sound data back into sound values; AHX and AC-3 are two other ways of
   packing sound (AHX mostly for speech, AC-3 for surround sound); a loop is a stretch of a sound that plays again and
   again, as music does; a scrambled sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* likely: ADXB_EvokeDecode, ADXB_EndDecode (high; DW4's code) */
#define ADXB_EvokeDecode admit_ADXB_predictor_block_count_against_input_output_and_sample_budgets_candidate
#define ADXB_EndDecode collect_ADX_predictor_result_and_copy_PCM_wrap_overflow_candidate
#define adxb_key0 adxb_def_k0
#define adxb_key1 adxb_def_km
#define adxb_key2 adxb_def_ka
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/skg.h"
#include "cri/string_2.h"

#define SWAP16(x) ((unsigned short)(((x) << 8) | ((x) >> 8)))

extern unsigned short adxb_key0;
extern unsigned short adxb_key1;
extern unsigned short adxb_key2;

void ADXB_EvokeDecode(AdxbObj *adxb);
void ADXB_EndDecode(AdxbObj *adxb);

/* The unpacker's own answer to "where does the next sound go", used when the caller stored no function of its own
   (ADXB_EntryGetWrFunc). It gives: its sound memory (the answer); in `wpos`, how far into that memory the next value
   goes, in sound values; in `room`, how many values still fit; in `rest`, how many values of the sound are still to
   come. Nothing calls it by name: the unpacker is set up with it when it is made.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c adxb_DefGetWr
short *adxb_DefGetWr(void *adxb, int *wpos, int *room, int *rest) {
    AdxbObj *obj = adxb;

    *wpos = obj->curwpos;
    *room = obj->pcmbsize - obj->curwpos;
    *rest = obj->total_nsmpl - obj->total_ndecsmpl;
    return obj->pcmbuf;
}

/* The unpacker's own note of what was written, used when the caller stored no function of its own: it moves the write
   place and the running total on by `b` sound values. `a`, the bytes of packed data used, is not used here. Nothing
   calls it by name: the unpacker is set up with it when it is made.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c adxb_DefAddWr
void adxb_DefAddWr(void *adxb, int a, int b) {
    AdxbObj *obj = adxb;

    obj->curwpos += b;
    obj->total_ndecsmpl += b;
}

/* Reads the header of a sound in any format the library knows, telling the format from the first bytes: ADX (and AHX,
   CRI's packed formats), SPSD, WAV, AIFF and AU (unpacked sound files from computers) or AC-3
   (surround sound). In: `dec`, the unpacker; `hdr`, `size`, the data and its length in bytes. Out: the header's length
   in bytes; 0 when more data is needed or the header is bad; -1 for an unknown format. Called only from code not yet
   turned into C (asm), when a sound starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_DecodeHeader
int ADXB_DecodeHeader(AdxbObj *dec, unsigned char *hdr, int size) {
    if (SWAP16(*(unsigned short *)hdr) == 0x8000) {  /* the ADX mark: its first two bytes, read as one number */
        return ADXB_DecodeHeaderAdx(dec, hdr, size);
    }
    if (ADXB_CheckSpsd(hdr) != 0) {
        return ADXB_DecodeHeaderSpsd(dec, hdr, size);
    }
    if (ADXB_CheckWav(hdr) != 0) {
        return ADXB_DecodeHeaderWav(dec, hdr, size);
    }
    if (ADXB_CheckAiff(hdr) != 0) {
        return ADXB_DecodeHeaderAiff(dec, hdr, size);
    }
    if (ADXB_CheckAu(hdr) != 0) {
        return ADXB_DecodeHeaderAu(dec, hdr, size);
    }
    if (ADXB_CheckAc3(hdr) != 0) {
        return ADXB_DecodeHeaderAc3(dec, hdr, size);
    }
    return -1;
}

/* Stores the function an unpacker asks where its next sound values should go, and `arg`, a value handed back with each
   call. The decoder sets it to adxsjd_get_wr when it is made (ADXSJD_Create).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_EntryGetWrFunc
void ADXB_EntryGetWrFunc(AdxbObj *obj, AdxbGetWrFunc cb, void *arg) {
    obj->getwrfunc = cb;
    obj->getwrobj = arg;
}

/* Stores the function an unpacker tells how much it has written, and `arg`, a value handed back with each call. No code
   in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_EntryAddWrFunc
void ADXB_EntryAddWrFunc(AdxbObj *obj, AdxbAddWrFunc cb, void *arg) {
    obj->addwrfunc = cb;
    obj->addwrobj = arg;
}

/* Gives the memory an unpacker writes its sound values to. adxsjd_get_wr asks it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetPcmBuf
short *ADXB_GetPcmBuf(AdxbObj *obj) {
    return obj->pcmbuf;
}

/* Gives the format of the sound an unpacker is set up for: ADX, AHX, WAV and so on. The decoder asks it each round
   (adxsjd_decexec_start).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetFormat
int ADXB_GetFormat(AdxbObj *obj) {
    return obj->fmttype;
}

/* Gives the sound's rate: how many sound values a second. The decoder passes it on (ADXSJD_GetSfreq).
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adx_bsc_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetSfreq
int ADXB_GetSfreq(AdxbObj *obj) {
    return obj->sfreq;
}

/* Gives how many bits (the smallest units of data: 8 make a byte) each sound value takes in the packed file. The
   decoder passes it on (ADXSJD_GetFmtBps).
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetFmtBps
int ADXB_GetFmtBps(AdxbObj *obj) {
    return obj->bps;
}

/* Gives how many sound values of one channel a block holds (ADX packs sound in blocks of a fixed size). The decoder
   passes it on (ADXSJD_GetBlkSmpl).
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in adx_bsc_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetBlkSmpl
int ADXB_GetBlkSmpl(AdxbObj *obj) {
    return obj->blknsmpl;
}

/* Sets the key every newly opened scrambled sound starts with, made from a text the game supplies. Sound files can be
   stored scrambled so they cannot be copied out of the disc and played; the key unscrambles them. The decoder passes it
   on (ADXSJD_SetDefExtString).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_SetDefExtString
void ADXB_SetDefExtString(const char *text) {
    SKG_GenerateKey(text, strlen(text), &adxb_key0, &adxb_key1, &adxb_key2);
}

/* Makes an unpacker that has finished a round (state 3) ready to unpack the next stretch of data: the expanding worker
   is reset, writing starts again from the memory's start, and the state goes back to 0 (idle). The decoder calls it
   after it has collected a round's sound (adxsjd_decexec_end).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_Reset
void ADXB_Reset(AdxbObj *obj) {
    if (obj->stat == 3) {
        ADXPD_Reset(obj->xpd);
        obj->curwpos = 0;
        obj->stat = 0;
    }
}

/* Gives how many bytes of packed data the last round used. The decoder asks it after each round.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetDecDtLen
int ADXB_GetDecDtLen(AdxbObj *obj) {
    return obj->ndeclen;
}

/* Gives how many sound values the last round produced. The decoder asks it after each round.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetDecNumSmpl
int ADXB_GetDecNumSmpl(AdxbObj *obj) {
    return obj->ndecsmpl;
}

/* Gives an unpacker's expanding worker (ADXPD: the part that does the arithmetic of turning ADX blocks into sound
   values). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetAdxpd
AdxPdObj *ADXB_GetAdxpd(AdxbObj *obj) {
    return obj->xpd;
}

/* Starts the expanding worker (ADXPD, which turns ADX blocks into sound values) on `n` blocks of two-channel ADX data
   for each channel, with left and right going to their own areas of the sound memory. ADXB_EvokeDecode calls it for
   stereo sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_EvokeExpandSte
void ADXB_EvokeExpandSte(AdxbObj *obj, int n) {
    short *obufl;
    AdxPdObj *pd;
    AdxDecPara *buf;
    buf = &obj->dp;
    pd = obj->xpd;
    obufl = buf->pcmbuf + buf->wpos;
    ADXPD_EntrySte(pd, (unsigned char *)obj->dp.ibuf, n * 2, obufl, obufl + buf->pcmbdist);
    ADXPD_Start(pd);
}

/* Copies `count` sound values of 2 bytes each from `src` to `dst`, one at a time. (Named after memcpy, the standard
   "copy memory" function, which counts bytes.) The two ADXB_CopyExtraBuf functions call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c memcpy2
void memcpy2(short *dst, short *src, int count) {
    while (count > 0) {
        *dst++ = *src++;
        count--;
    }
}

/* Copies what both channels wrote past the end of the sound memory back to its start. The memory is used as a ring:
   when writing reaches the end, it carries on from the start. A spare stretch after the end lets a whole block be
   written in one go; this copy then moves the part that went past the end to the start, where it belongs. In: `offset`,
   the memory's size in sound values; `second`, where the right channel's area starts; `count`, how many values went
   past. ADXB_EndDecode calls it for stereo sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_CopyExtraBufSte
void ADXB_CopyExtraBufSte(short *buffer, int offset, int second, int count) {
    memcpy2(buffer, buffer + offset, count);
    memcpy2(buffer + second, buffer + (second + offset), count);
}

/* Copies what one channel wrote past the end of the sound memory back to its start (see ADXB_CopyExtraBufSte, which
   does this for two channels). ADXB_EndDecode calls it for one-channel sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_CopyExtraBufMono
void ADXB_CopyExtraBufMono(short *buffer, int offset, int unused, int count) {
    memcpy2(buffer, buffer + offset, count);
}

/* Does one round of unpacking ADX sound. In: `w`, the unpacker. Its states: 1 data in hand, 2 unpacking, 3 the round is
   finished. The expanding worker's (ADXPD's) states: 0 idle, 3 finished. The unpacker's server runs it while a sound
   plays (ADXB_ExecHndl), and ADXB_Start runs it once straight away.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_ExecOneAdx
void ADXB_ExecOneAdx(AdxbObj *w) {
    /* Step 1. With data in hand (state 1) and the worker idle (0): ask where the sound should go and start the worker
       on as many blocks as fit. */
    if (w->stat == 1) {
        if (ADXPD_GetStat(w->xpd) == 0) {
            w->getwrfunc(w->getwrobj, &w->dp.wpos, &w->dp.nroom, &w->dp.lp_nsmpl);
            ADXB_EvokeDecode(w);
            w->stat = 2;
        }
    }
    /* Step 2. Unpacking (state 2): let the worker work. When it has finished (3): work out how much was produced, tell
       the caller, and mark the round as finished. */
    if (w->stat == 2) {
        ADXPD_ExecHndl(w->xpd);
        if (ADXPD_GetStat(w->xpd) == 3) {
            ADXB_EndDecode(w);
            ADXPD_Reset(w->xpd);
            w->addwrfunc(w->addwrobj, w->ndeclen, w->ndecsmpl);
            w->stat = 3;
        }
    }
}

/* Finishes a round of ADX unpacking: works out how many bytes were used and how many sound values came out (stopping
   exactly at the loop's end when that falls inside a block), and copies anything written past the end of the sound
   memory back to its start. ADXB_ExecOneAdx calls it when the worker has finished.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_EndDecode
void ADXB_EndDecode(AdxbObj *adxb) {
    AdxDecPara *buf = &adxb->dp;
    int blksmpl;
    int nch;
    int end;
    int rest;
    int endblk;
    int nblk;
    int nsmpl;
    int pos;
    int size;
    int dist;
    int blklen;
    short *pcm;

    /* Step 1. Where the loop's end falls: in which block (endblk, counting blocks of blksmpl values, rounded up), and
       how many values of that block lie past it (rest). lp_nsmpl is how many values are left before the end. */
    blksmpl = buf->blknsmpl;
    end = buf->lp_nsmpl + blksmpl - 1;
    size = adxb->pcmbsize;
    pcm = buf->pcmbuf;
    dist = adxb->pcmbdist;
    blklen = buf->blksize;
    endblk = end / blksmpl;
    rest = blksmpl - end % blksmpl - 1;
    pos = buf->wpos;
    /* Step 2. The values made: the blocks the worker unpacked (every channel's blocks together, so divide by the
       channels); when the round reached the loop's end block, take off the values past the end. */
    nblk = ADXPD_GetNumBlk(adxb->xpd);
    nch = buf->nch;
    nsmpl = nblk * blksmpl / nch;
    nsmpl = (nblk < endblk * nch) ? nsmpl : nsmpl - rest;
    /* Step 3. Note the bytes used and the values made; if writing ran past the end of the sound memory, move the
       overflow to its start. */
    pos += nsmpl;
    adxb->ndeclen = nblk * blklen;
    adxb->ndecsmpl = nsmpl;
    if (pos >= size) {
        pos -= size;
        if (buf->nch == 2) {
            ADXB_CopyExtraBufSte(pcm, size, dist, pos);
        } else {
            ADXB_CopyExtraBufMono(pcm, size, dist, pos);
        }
    }
}
