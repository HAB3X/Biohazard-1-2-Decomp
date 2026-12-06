// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxb_key0 adxb_def_k0
#define adxb_key1 adxb_def_km
#define adxb_key2 adxb_def_ka
#include "dw4/cri/adxb.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/skg.h"

extern unsigned short adxb_key0;

extern unsigned short adxb_key1;

extern unsigned short adxb_key2;

// src: DW4 src/cri/adxb.c adxb_DefGetWr
short *adxb_DefGetWr(void *adxb, int *wpos, int *room, int *rest)  {
    AdxbObj *obj = adxb;

    *wpos = obj->curwpos;
    *room = obj->pcmbsize - obj->curwpos;
    *rest = obj->total_nsmpl - obj->total_ndecsmpl;
    return obj->pcmbuf;
}

// src: DW4 src/cri/adxb.c adxb_DefAddWr
void adxb_DefAddWr(void *adxb, int a, int b)  {
    AdxbObj *obj = adxb;

    obj->curwpos += b;
    obj->total_ndecsmpl += b;
}

int ADXB_DecodeHeaderAdx(AdxbObj *obj, unsigned char *hdr, int size);

#define SWAP16(x) ((unsigned short)(((x) << 8) | ((x) >> 8)))

// src: DW4 src/cri/adxb.c ADXB_DecodeHeader
int ADXB_DecodeHeader(AdxbObj *dec, unsigned char *hdr, int size)  {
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

// src: DW4 src/cri/adxb.c ADXB_EntryGetWrFunc
void ADXB_EntryGetWrFunc(AdxbObj *obj, AdxbGetWrFunc cb, void *arg)  {
    /* matching construct: variant search — stmt order [1, 0]; the unit compiler (Sony EE GCC 2.96 -O2 -G0) keeps independent stores in source order, so the statements follow the retail store order */
    obj->getwrfunc = cb;
    obj->getwrobj = arg;
}

// src: DW4 src/cri/adxb.c ADXB_EntryAddWrFunc
void ADXB_EntryAddWrFunc(AdxbObj *obj, AdxbAddWrFunc cb, void *arg)  {
    obj->addwrfunc = cb;
    obj->addwrobj = arg;
}

// src: DW4 src/cri/adxb.c ADXB_GetPcmBuf
short *ADXB_GetPcmBuf(AdxbObj *obj)  {
    return obj->pcmbuf;
}

// src: DW4 src/cri/adxb.c ADXB_GetFormat
int ADXB_GetFormat(AdxbObj *obj)  {
    return obj->fmttype;
}

// src: DW4 src/cri/adxb.c ADXB_GetSfreq
int ADXB_GetSfreq(AdxbObj *obj)  {
    return obj->sfreq;
}

// src: DW4 src/cri/adxb.c ADXB_GetFmtBps
int ADXB_GetFmtBps(AdxbObj *obj)  {
    return obj->bps;
}

// src: DW4 src/cri/adxb.c ADXB_GetBlkSmpl
int ADXB_GetBlkSmpl(AdxbObj *obj)  {
    return obj->blknsmpl;
}

// src: DW4 src/cri/adxb.c ADXB_SetDefExtString
void ADXB_SetDefExtString(const char *text)  {
    SKG_GenerateKey(text, strlen(text), &adxb_key0, &adxb_key1, &adxb_key2);
}

// src: DW4 src/cri/adxb.c ADXB_Reset
void ADXB_Reset(AdxbObj *obj)  {
    if (obj->stat == 3) {
        ADXPD_Reset(obj->xpd);
        obj->curwpos = 0;
        obj->stat = 0;
    }
}

// src: DW4 src/cri/adxb.c ADXB_GetDecDtLen
int ADXB_GetDecDtLen(AdxbObj *obj)  {
    return obj->ndeclen;
}

// src: DW4 src/cri/adxb.c ADXB_GetDecNumSmpl
int ADXB_GetDecNumSmpl(AdxbObj *obj)  {
    return obj->ndecsmpl;
}

void ADXB_EntryDecFunc(AdxbObj *obj, void (*cb)(void *context, int count, int bytes), void *context);

// src: DW4 src/cri/adxb.c ADXB_GetAdxpd
AdxPdObj *ADXB_GetAdxpd(AdxbObj *obj)  {
    return obj->xpd;
}

// src: DW4 src/cri/adxb.c ADXB_EvokeExpandSte
void ADXB_EvokeExpandSte(AdxbObj *obj, int n)  {
    short *obufl;
    AdxPdObj *pd;
    AdxDecPara *buf;
    buf = &obj->dp;
    pd = obj->xpd;
    obufl = buf->pcmbuf + buf->wpos;
    ADXPD_EntrySte(pd, (unsigned char *)obj->dp.ibuf, n * 2, obufl, obufl + buf->pcmbdist);
    ADXPD_Start(pd);
}

// src: DW4 src/cri/adxb.c memcpy2
void memcpy2(short *dst, short *src, int count)  {
    while (count > 0) {
        *dst++ = *src++;
        count--;
    }
}

// src: DW4 src/cri/adxb.c ADXB_CopyExtraBufSte
void ADXB_CopyExtraBufSte(short *buffer, int offset, int second, int count)  {
    memcpy2(buffer, buffer + offset, count);
    memcpy2(buffer + second, buffer + (second + offset), count);
}

// src: DW4 src/cri/adxb.c ADXB_CopyExtraBufMono
void ADXB_CopyExtraBufMono(short *buffer, int offset, int unused, int count)  {
    memcpy2(buffer, buffer + offset, count);
}

void ADXB_EvokeDecode(AdxbObj *w) __asm__("admit_ADXB_predictor_block_count_against_input_output_and_sample_budgets_candidate"); /* likely: ADXB_EvokeDecode (high; DW4's code) */
void ADXB_EndDecode(AdxbObj *w) __asm__("collect_ADX_predictor_result_and_copy_PCM_wrap_overflow_candidate");   /* likely: ADXB_EndDecode (high; DW4's code) */

/* One step of an ADX block decoder: starts a decode into the output's free space when idle, and hands the
   decoded samples on when the PDEC unit is done. */
// src: DW4 src/cri/adxb.c ADXB_ExecOneAdx
void ADXB_ExecOneAdx(AdxbObj *w) {
    if (w->stat == 1) {
        if (ADXPD_GetStat(w->xpd) == 0) {
            w->getwrfunc(w->getwrobj, &w->dp.wpos, &w->dp.nroom, &w->dp.lp_nsmpl);
            ADXB_EvokeDecode(w);
            w->stat = 2;
        }
    }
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

/* Ends the decode of one block run: takes the decoder's block count, advances the write position by what was
   decoded (less the lead-in samples on a loop) and, past the end of the buffer, copies the overflow back to its
   start. The same code as DW4's ADXB_EndDecode, without the player-2 case. */
// src: DW4 src/cri/adxb.c ADXB_EndDecode
void collect_ADX_predictor_result_and_copy_PCM_wrap_overflow_candidate(AdxbObj *d)
{
    AdxDecPara *b = &d->dp;
    int blk;
    int nch;
    int t;
    int r;
    int q;
    int done;
    int n;
    int pos;
    int size;
    int a;
    int blklen;
    short *dst;
    blk = b->blknsmpl;
    t = b->lp_nsmpl + blk - 1;
    size = d->pcmbsize;
    dst = b->pcmbuf;
    a = d->pcmbdist;
    blklen = b->blksize;
    q = t / blk;
    r = blk - t % blk - 1;
    pos = b->wpos;
    done = ADXPD_GetNumBlk(d->xpd);
    nch = b->nch;
    n = done * blk / nch;
    n = (done < q * nch) ? n : n - r;
    pos += n;
    d->ndeclen = done * blklen;
    d->ndecsmpl = n;
    if (pos >= size) {
        pos -= size;
        if (b->nch == 2) {
            ADXB_CopyExtraBufSte(dst, size, a, pos);
        } else {
            ADXB_CopyExtraBufMono(dst, size, a, pos);
        }
    }
}
