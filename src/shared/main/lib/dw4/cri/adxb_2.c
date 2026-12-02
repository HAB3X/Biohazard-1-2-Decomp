// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c,
   changed to Outbreak's version: its ADXPD_EntryMono takes no right-channel buffer (decomp.me/scratch/U1KjU has
   that form), and ADXB_EvokeDecode has no Pro Logic II branch. The block below gives each name the Outbreak name
   it has there. */
#define ADXB_EvokeExpandMono func_00125010
#define ADXB_EvokeDecode func_001250B0
#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Outbreak's ADXPD_EntryMono (the asm's func_00134CE0): no right-channel buffer */
int func_00134CE0(AdxPdObj *pd, unsigned char *ibuf, int nblk, short *obuf);
void ADXB_EvokeExpandSte(AdxbObj *obj, int n);

// src: DW4 src/cri/adxb.c ADXB_EvokeExpandMono
void ADXB_EvokeExpandMono(AdxbObj *obj, int n) {
    AdxPdObj *pd;
    AdxDecPara *buf;
    buf = &obj->dp;
    pd = obj->xpd;
    func_00134CE0(pd, (unsigned char *)buf->ibuf, n, buf->pcmbuf + buf->wpos);
    ADXPD_Start(pd);
}

// src: DW4 src/cri/adxb.c ADXB_EvokeDecode
void ADXB_EvokeDecode(AdxbObj *obj) {
    AdxDecPara *buf = &obj->dp;
    int nblk;
    int size;
    int blksmpl;
    int pos;
    int end;
    int endblk;
    int sizeblk;
    int rest;
    int lim;
    int sizesmpl;
    int n;

    nblk = buf->niblk / buf->nch;
    size = buf->pcmbsize;
    blksmpl = buf->blknsmpl;
    pos = buf->wpos;
    end = buf->lp_nsmpl;

    endblk = (end + blksmpl - 1) / blksmpl;
    sizeblk = (size - pos + blksmpl - 1) / blksmpl;
    rest = blksmpl - (end + blksmpl - 1) % blksmpl - 1;

    lim = buf->nroom;
    sizesmpl = sizeblk * blksmpl;

    if (endblk < sizeblk) {
        if (pos + sizesmpl - rest < size) {
            sizeblk += 1;
        }
    }
    if (end < lim) {
        lim += rest;
    }

    n = MIN(lim / blksmpl, nblk);
    n = MIN(endblk, n);
    n = MIN(sizeblk, n);

    if (buf->nch == 2) {
        ADXB_EvokeExpandSte(obj, n);
    } else {
        ADXB_EvokeExpandMono(obj, n);
    }
}
