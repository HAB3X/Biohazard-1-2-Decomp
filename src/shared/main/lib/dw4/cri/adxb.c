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

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern void (*adxb_ahx_setextfunc)(void *ahx, unsigned short *keys);
extern void (*adxb_pl2_exec_func)(AdxbObj *obj, int v, short *src, short *dst);
extern void (*adxb_pl2_reset_func)(AdxbObj *obj);
extern unsigned short adxb_key0;
extern unsigned short adxb_key1;
extern unsigned short adxb_key2;
extern AdxbObj adxb_obj[16];

void ADXB_Destroy(AdxbObj *p);
void ADXB_EvokeDecode(AdxbObj *d);
int adxb_get_key(AdxbObj *adx, unsigned char ver, unsigned char type, int name,
                 unsigned short *k0, unsigned short *k1, unsigned short *k2);
void adxb_dec_cb_proc(AdxbObj *obj);

void ADXB_Init(void);

void ADXB_Finish(void);


// src: DW4 src/cri/adxb.c adxb_DefGetWr
short *adxb_DefGetWr(void *adxb, int *wpos, int *room, int *rest) {
    AdxbObj *obj = adxb;

    *wpos = obj->curwpos;
    *room = obj->pcmbsize - obj->curwpos;
    *rest = obj->total_nsmpl - obj->total_ndecsmpl;
    return obj->pcmbuf;
}


// src: DW4 src/cri/adxb.c adxb_DefAddWr
void adxb_DefAddWr(void *adxb, int a, int b) {
    AdxbObj *obj = adxb;

    obj->curwpos += b;
    obj->total_ndecsmpl += b;
}

AdxbObj *ADXB_Create(int maxnch, short *pcmbuf, int pcmbsize, int pcmbdist);

void ADXB_Destroy(AdxbObj *rec);

int ADXB_DecodeHeaderAdx(AdxbObj *obj, unsigned char *hdr, int size);

void ADXB_ResetDefFmt(AdxbObj *obj);

void ADXB_SetDefPrm(AdxbObj *block);

#define SWAP16(x) ((unsigned short)(((x) << 8) | ((x) >> 8)))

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


// src: DW4 src/cri/adxb.c ADXB_EntryGetWrFunc
void ADXB_EntryGetWrFunc(AdxbObj *obj, AdxbGetWrFunc cb, void *arg) {
    /* matching construct: variant search — stmt order [1, 0]; the unit compiler (Sony EE GCC 2.96 -O2 -G0) keeps independent stores in source order, so the statements follow the retail store order */
    obj->getwrfunc = cb;
    obj->getwrobj = arg;
}


// src: DW4 src/cri/adxb.c ADXB_EntryAddWrFunc
void ADXB_EntryAddWrFunc(AdxbObj *obj, AdxbAddWrFunc cb, void *arg) {
    obj->addwrfunc = cb;
    obj->addwrobj = arg;
}


// src: DW4 src/cri/adxb.c ADXB_GetPcmBuf
short *ADXB_GetPcmBuf(AdxbObj *obj) {
    return obj->pcmbuf;
}


// src: DW4 src/cri/adxb.c ADXB_GetFormat
int ADXB_GetFormat(AdxbObj *obj) {
    return obj->fmttype;
}


// src: DW4 src/cri/adxb.c ADXB_GetSfreq
int ADXB_GetSfreq(AdxbObj *obj) {
    return obj->sfreq;
}

int ADXB_GetNumChan(AdxbObj *obj);


// src: DW4 src/cri/adxb.c ADXB_GetFmtBps
int ADXB_GetFmtBps(AdxbObj *obj) {
    return obj->bps;
}

int ADXB_GetOutBps(AdxbObj *block);


// src: DW4 src/cri/adxb.c ADXB_GetBlkSmpl
int ADXB_GetBlkSmpl(AdxbObj *obj) {
    return obj->blknsmpl;
}

int ADXB_GetBlkLen(AdxbObj *obj);

int ADXB_GetTotalNumSmpl(AdxbObj *obj);

int ADXB_GetCof(AdxbObj *obj);

int ADXB_GetLpInsNsmpl(AdxbObj *obj);

int ADXB_GetNumLoop(AdxbObj *obj);

int ADXB_GetLpStartPos(AdxbObj *obj);

int ADXB_GetLpStartOfst(AdxbObj *obj);

int ADXB_GetLpEndPos(AdxbObj *obj);

int ADXB_GetLpEndOfst(AdxbObj *obj);

int ADXB_GetAinfLen(AdxbObj *obj);

short ADXB_GetDefOutVol(AdxbObj *obj);

short ADXB_GetDefPan(AdxbObj *adxb, int ch);

char *ADXB_GetDataId(AdxbObj *obj);

void ADXB_TakeSnapshot(AdxbObj *obj);

void ADXB_RestoreSnapshot(AdxbObj *rec);

void ADXB_SetExtString(AdxbObj *block, const char *text);


// src: DW4 src/cri/adxb.c ADXB_SetDefExtString
void ADXB_SetDefExtString(const char *text) {
    SKG_GenerateKey(text, strlen(text), &adxb_key0, &adxb_key1, &adxb_key2);
}

int adxb_get_key(AdxbObj *adx, unsigned char ver, unsigned char type, int name,
                 unsigned short *k0, unsigned short *k1, unsigned short *k2);

int ADXB_GetStat(AdxbObj *obj);

void ADXB_EntryData(AdxbObj *block, char *buffer, int bytes);

void ADXB_Start(AdxbObj *obj);

void ADXB_Stop(AdxbObj *rec);


// src: DW4 src/cri/adxb.c ADXB_Reset
void ADXB_Reset(AdxbObj *obj) {
    if (obj->stat == 3) {
        ADXPD_Reset(obj->xpd);
        obj->curwpos = 0;
        obj->stat = 0;
    }
}


// src: DW4 src/cri/adxb.c ADXB_GetDecDtLen
int ADXB_GetDecDtLen(AdxbObj *obj) {
    return obj->ndeclen;
}


// src: DW4 src/cri/adxb.c ADXB_GetDecNumSmpl
int ADXB_GetDecNumSmpl(AdxbObj *obj) {
    return obj->ndecsmpl;
}

void ADXB_EntryDecFunc(AdxbObj *obj, void (*cb)(void *context, int count, int bytes), void *context);


// src: DW4 src/cri/adxb.c ADXB_GetAdxpd
AdxPdObj *ADXB_GetAdxpd(AdxbObj *obj) {
    return obj->xpd;
}

void ADXB_EvokeExpandMono(AdxbObj *obj, int n);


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

void ADXB_EvokeExpandPl2(AdxbObj *obj, int n);

void ADXB_EvokeDecode(AdxbObj *obj);


// src: DW4 src/cri/adxb.c memcpy2
void memcpy2(short *dst, short *src, int count) {
    while (count > 0) {
        *dst++ = *src++;
        count--;
    }
}


// src: DW4 src/cri/adxb.c ADXB_CopyExtraBufSte
void ADXB_CopyExtraBufSte(short *buffer, int offset, int second, int count) {
    memcpy2(buffer, buffer + offset, count);
    memcpy2(buffer + second, buffer + (second + offset), count);
}


// src: DW4 src/cri/adxb.c ADXB_CopyExtraBufMono
void ADXB_CopyExtraBufMono(short *buffer, int offset, int unused, int count) {
    memcpy2(buffer, buffer + offset, count);
}

void ADXB_EndDecode(AdxbObj *d);

void ADXB_ExecOneAdx(AdxbObj *w);

void ADXB_ExecHndl(AdxbObj *v);

void adxb_dec_cb_proc(AdxbObj *block);

void ADXB_ExecServer(void);
