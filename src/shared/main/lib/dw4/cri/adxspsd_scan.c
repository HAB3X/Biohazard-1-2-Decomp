// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxspsd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb.h"
#include "dw4/string.h"

typedef struct AdxbSpsdHeader {
    char pad0[7];
    unsigned char hdr_units;
    unsigned char codec;
    unsigned char chmask;
    char pad10[2];
    int data_size;
    char pad16[26];
    unsigned short sfreq;
} AdxbSpsdHeader;

int ADX_DecodeInfoSpsd(AdxbSpsdHeader *hdr, int size, short *hdrlen, signed char *type, signed char *bits,
                     signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl,
                     short *pcm_fmt);


/* matching construct: hill climb — the order of the copies after the call */
// src: DW4 src/cri/adxspsd.c ADXB_DecodeHeaderSpsd
int ADXB_DecodeHeaderSpsd(AdxbObj *adxb, unsigned char *hdr, int size) {
    short hdrlen;

    adxb->hdcdflag = 1;
    /* the header is read through its layout */
    if (ADX_DecodeInfoSpsd((AdxbSpsdHeader *)hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen,
                           &adxb->nch, &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &adxb->cdctype) < 0) {
        return 0;
    }
    adxb->cof = 0;
    adxb->lp_type = 0;
    adxb->lp_eofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_spos = 0;
    adxb->nloop = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->fmttype = ADXB_FORMAT_SPSD;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->total_ndecsmpl = 0;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    return hdrlen;
}

void ADXB_ExecOneSpsd(AdxbObj *obj);

int ADXB_CheckSpsd(unsigned char *hdr);
