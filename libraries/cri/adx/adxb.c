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

/* The unpacker's own answer to "where does the next sound go", used when the caller stored no function of its own: its own
   sound memory, the present write point, the room left, and the sound values still to come.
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

/* The unpacker's own note of what was written, used when the caller stored no function of its own: moves the write point
   and the running total on by `b` sound values.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c adxb_DefAddWr
void adxb_DefAddWr(void *adxb, int a, int b) {
    AdxbObj *obj = adxb;

    obj->curwpos += b;
    obj->total_ndecsmpl += b;
}

/* Reads the header of a sound in any format the library knows, telling the format from the first bytes: ADX (and
   AHX), SPSD, WAV, AIFF, AU or AC-3. In: `dec`, the unpacker; `hdr`, `size`, the data. Out: the header's length; 0
   when more data is needed or the header is bad; -1 for an unknown format.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_DecodeHeader
int ADXB_DecodeHeader(AdxbObj *dec, unsigned char *hdr, int size) {
    if (SWAP16(*(unsigned short *)hdr) == 0x8000) {  /* the ADX mark is read as one halfword */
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

/* Stores the function an unpacker asks where its next sound values should go.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_EntryGetWrFunc
void ADXB_EntryGetWrFunc(AdxbObj *obj, AdxbGetWrFunc cb, void *arg) {
    obj->getwrfunc = cb;
    obj->getwrobj = arg;
}

/* Stores the function an unpacker tells how much it has written.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_EntryAddWrFunc
void ADXB_EntryAddWrFunc(AdxbObj *obj, AdxbAddWrFunc cb, void *arg) {
    obj->addwrfunc = cb;
    obj->addwrobj = arg;
}

/* Gives the memory an unpacker writes its sound values to.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetPcmBuf
short *ADXB_GetPcmBuf(AdxbObj *obj) {
    return obj->pcmbuf;
}

/* Gives the format of the sound an unpacker is set up for: ADX, AHX, WAV and so on.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetFormat
int ADXB_GetFormat(AdxbObj *obj) {
    return obj->fmttype;
}

/* Gives the sound's sampling rate: how many sound values a second.
   Games: Both games; File 2 also has its own copy in adx_bsc_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetSfreq
int ADXB_GetSfreq(AdxbObj *obj) {
    return obj->sfreq;
}

/* Gives how many bits each sound value has in the packed file.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetFmtBps
int ADXB_GetFmtBps(AdxbObj *obj) {
    return obj->bps;
}

/* Gives how many sound values of one channel a block holds.
   Games: Both games; File 2 also has its own copy in adx_bsc_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetBlkSmpl
int ADXB_GetBlkSmpl(AdxbObj *obj) {
    return obj->blknsmpl;
}

/* Sets the key every newly opened scrambled sound starts with, made from a text the game supplies.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_SetDefExtString
void ADXB_SetDefExtString(const char *text) {
    SKG_GenerateKey(text, strlen(text), &adxb_key0, &adxb_key1, &adxb_key2);
}

/* Makes an unpacker that has finished its data ready for the next stretch.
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

/* Gives how many bytes of packed data the last round used.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetDecDtLen
int ADXB_GetDecDtLen(AdxbObj *obj) {
    return obj->ndeclen;
}

/* Gives how many sound values the last round produced.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetDecNumSmpl
int ADXB_GetDecNumSmpl(AdxbObj *obj) {
    return obj->ndecsmpl;
}

/* Gives an unpacker's expanding worker.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_GetAdxpd
AdxPdObj *ADXB_GetAdxpd(AdxbObj *obj) {
    return obj->xpd;
}

/* Starts the expanding worker on `n` blocks of two-channel ADX data for each channel, with left and right going to
   their own areas of the sound memory.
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

/* Copies `count` 16-bit sound values.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c memcpy2
void memcpy2(short *dst, short *src, int count) {
    while (count > 0) {
        *dst++ = *src++;
        count--;
    }
}

/* Copies what both channels wrote past the end of the sound memory back to its start. The memory is used as a ring
   with a spare tail, so a block never has to be split.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_CopyExtraBufSte
void ADXB_CopyExtraBufSte(short *buffer, int offset, int second, int count) {
    memcpy2(buffer, buffer + offset, count);
    memcpy2(buffer + second, buffer + (second + offset), count);
}

/* Copies what was written past the end of the sound memory back to its start (one channel).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_CopyExtraBufMono
void ADXB_CopyExtraBufMono(short *buffer, int offset, int unused, int count) {
    memcpy2(buffer, buffer + offset, count);
}

/* Does one round of unpacking ADX sound. In: `w`, the unpacker.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxb.c ADXB_ExecOneAdx
void ADXB_ExecOneAdx(AdxbObj *w) {
    /* Step 1. With data in hand and the worker idle: ask where the sound should go and start the worker on as many
       blocks as fit. */
    if (w->stat == 1) {
        if (ADXPD_GetStat(w->xpd) == 0) {
            w->getwrfunc(w->getwrobj, &w->dp.wpos, &w->dp.nroom, &w->dp.lp_nsmpl);
            ADXB_EvokeDecode(w);
            w->stat = 2;
        }
    }
    /* Step 2. Let the worker work. When it has finished: work out how much was produced, tell the caller, and mark
       the round as finished. */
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
   memory back to its start.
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

    blksmpl = buf->blknsmpl;
    end = buf->lp_nsmpl + blksmpl - 1;
    size = adxb->pcmbsize;
    pcm = buf->pcmbuf;
    dist = adxb->pcmbdist;
    blklen = buf->blksize;
    endblk = end / blksmpl;
    rest = blksmpl - end % blksmpl - 1;
    pos = buf->wpos;
    nblk = ADXPD_GetNumBlk(adxb->xpd);
    nch = buf->nch;
    nsmpl = nblk * blksmpl / nch;
    nsmpl = (nblk < endblk * nch) ? nsmpl : nsmpl - rest;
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
