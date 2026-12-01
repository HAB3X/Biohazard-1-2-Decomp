// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define ADXPD_Finish ADXPD_Init
#define SKG_Finish func_00124258
#define adxb_ahx_setextfunc ahxsetextfunc
#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */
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


// src: DW4 src/cri/adxb.c ADXB_Finish
void ADXB_Finish(void) __asm__("ADXB_Init");
void ADXB_Finish(void) {
    ADXPD_Finish();
    SKG_Finish();
    memset(adxb_obj, 0, sizeof(adxb_obj));
}

short *adxb_DefGetWr(void *adxb, int *wpos, int *room, int *rest);

void adxb_DefAddWr(void *adxb, int a, int b);

AdxbObj *ADXB_Create(int maxnch, short *pcmbuf, int pcmbsize, int pcmbdist);


// src: DW4 src/cri/adxb.c ADXB_Destroy
void ADXB_Destroy(AdxbObj *rec) {
    if (rec != 0) {
        AdxPdObj *handle = rec->xpd;
        rec->xpd = 0;
        ADXPD_Destroy(handle);
        memset(rec, 0, sizeof(*rec));
        rec->used = 0;
    }
}


extern char D_0021B7E8[];
extern char D_0021B808[];
// src: DW4 src/cri/adxb.c ADXB_DecodeHeaderAdx
int ADXB_DecodeHeaderAdx(AdxbObj *obj, unsigned char *hdr, int size) {
    unsigned short dly1[2];
    unsigned short dly2[2];
    unsigned short keys[4];
    short hdrlen;
    unsigned char ver;
    unsigned char flag;
    short k0;
    short k1;
    short k2;
    obj->hdcdflag = 1;
    if (ADX_DecodeInfo(hdr, size, &hdrlen, &obj->code, &obj->bps, &obj->blklen, &obj->nch, &obj->sfreq, &obj->total_nsmpl,
                     &obj->blknsmpl) < 0) {
        return 0;
    }
    if (obj->code >= 5) {
        if (obj->ahx == 0) {
            ADXERR_CallErrFunc2(D_0021B7E8 /* "E1060101 ADXB_DecodeHeaderAdx: " */, D_0021B808 /* "can't play AHX data by this handle" */);
            return -1;
        }
        obj->bps = 8;
        obj->blklen = obj->nch * 192;
        obj->blknsmpl = 96;
        obj->fmttype = 10;
        obj->cof = 0;
        obj->nloop = 0;
        obj->lp_type = 0;
        obj->lp_ins_nsmpl = 0;
        obj->lp_spos = 0;
        obj->lp_sofst = 0;
        obj->lp_epos = 0;
        obj->lp_eofst = 0;
        obj->total_ndecsmpl = 0;
        if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) < 0) {
            return 0;
        }
        keys[0] = 0;
        if (adxb_get_key(obj, ver, flag, obj->total_nsmpl, &keys[1], &keys[2], &keys[3]) < 0) {
            return -1;
        }
        if (adxb_ahx_setextfunc != 0) {
            adxb_ahx_setextfunc(obj->ahx, keys);
        }
    } else {
        if (ADX_DecodeInfoExVer(hdr, size, &ver, &flag) < 0) {
            return 0;
        }
        if (adxb_get_key(obj, ver, flag, obj->total_nsmpl, &k0, &k1, &k2) < 0) {
            return -1;
        }
        ADXPD_SetExtPrm(obj->xpd, k0, k1, k2);
        if (ADX_DecodeInfoExADPCM2(hdr, size, &obj->cof) < 0) {
            return 0;
        }
        if (ADX_DecodeInfoExIdly(hdr, size, dly1, dly2) < 0) {
            return 0;
        }
        ADXPD_SetCoef(obj->xpd, obj->sfreq, obj->cof);
        ADXPD_SetDly(obj->xpd, dly1, dly2);
        ADX_DecodeInfoExLoop(hdr, size, &obj->lp_ins_nsmpl, &obj->nloop, &obj->lp_type, &obj->lp_spos, &obj->lp_sofst, &obj->lp_epos, &obj->lp_eofst);
        ADX_DecodeInfoAinf(hdr, size, &obj->ainf_len, obj->dataid, &obj->def_outvol, obj->def_pan);
        obj->fmttype = 0;
    }
    obj->dp.nch = obj->nch;
    obj->dp.blksize = obj->blklen;
    obj->dp.blknsmpl = obj->blknsmpl;
    obj->dp.pcmbuf = obj->pcmbuf;
    obj->dp.pcmbsize = obj->pcmbsize;
    obj->dp.pcmbdist = obj->pcmbdist;
    obj->curwpos = 0;
    return hdrlen;
}

void ADXB_ResetDefFmt(AdxbObj *obj);

void ADXB_SetDefPrm(AdxbObj *block);

#define SWAP16(x) ((unsigned short)(((x) << 8) | ((x) >> 8)))
int ADXB_DecodeHeader(AdxbObj *dec, unsigned char *hdr, int size);

void ADXB_EntryGetWrFunc(AdxbObj *obj, AdxbGetWrFunc cb, void *arg);

void ADXB_EntryAddWrFunc(AdxbObj *obj, AdxbAddWrFunc cb, void *arg);

short *ADXB_GetPcmBuf(AdxbObj *obj);

int ADXB_GetFormat(AdxbObj *obj);

int ADXB_GetSfreq(AdxbObj *obj);

int ADXB_GetNumChan(AdxbObj *obj);

int ADXB_GetFmtBps(AdxbObj *obj);

int ADXB_GetOutBps(AdxbObj *block);

int ADXB_GetBlkSmpl(AdxbObj *obj);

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

void ADXB_SetDefExtString(const char *text);

int adxb_get_key(AdxbObj *adx, unsigned char ver, unsigned char type, int name,
                 unsigned short *k0, unsigned short *k1, unsigned short *k2);

int ADXB_GetStat(AdxbObj *obj);

void ADXB_EntryData(AdxbObj *block, char *buffer, int bytes);

void ADXB_Start(AdxbObj *obj);

void ADXB_Stop(AdxbObj *rec);

void ADXB_Reset(AdxbObj *obj);

int ADXB_GetDecDtLen(AdxbObj *obj);

int ADXB_GetDecNumSmpl(AdxbObj *obj);

void ADXB_EntryDecFunc(AdxbObj *obj, void (*cb)(void *context, int count, int bytes), void *context);

AdxPdObj *ADXB_GetAdxpd(AdxbObj *obj);

void ADXB_EvokeExpandMono(AdxbObj *obj, int n);

void ADXB_EvokeExpandSte(AdxbObj *obj, int n);

void ADXB_EvokeExpandPl2(AdxbObj *obj, int n);

void ADXB_EvokeDecode(AdxbObj *obj);

void memcpy2(short *dst, short *src, int count);

void ADXB_CopyExtraBufSte(short *buffer, int offset, int second, int count);

void ADXB_CopyExtraBufMono(short *buffer, int offset, int unused, int count);

void ADXB_EndDecode(AdxbObj *d);

void ADXB_ExecOneAdx(AdxbObj *w);

void ADXB_ExecHndl(AdxbObj *v);

void adxb_dec_cb_proc(AdxbObj *block);


// src: DW4 src/cri/adxb.c ADXB_ExecServer
void ADXB_ExecServer(void) {
    AdxbObj *slot = adxb_obj;
    int remaining = 15;
    do {
        if (slot->used == 1) {
            ADXB_ExecHndl(slot);
        }
        remaining--;
        slot++;
    } while (remaining >= 0);
}
