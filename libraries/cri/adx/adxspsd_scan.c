// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxspsd_scan.c */
/* CRI ADX decoder: SPSD files, taking over their header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxspsd.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on); the decoder (unpacker) turns packed sound data back into sound values; a loop is a stretch of a sound that
   plays again and again, as music does.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */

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

/* Reads the header of a sound in the SPSD format and sets the unpacker up for it, with no loop.
   In: `adxb`, the unpacker; the data and its length. Out: the header's length, or 0 when it cannot be read.
   ADXB_DecodeHeader calls it for an SPSD sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in ADXB_DecodeHeaderSpsd_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxspsd.c ADXB_DecodeHeaderSpsd
int ADXB_DecodeHeaderSpsd(AdxbObj *adxb, unsigned char *hdr, int size) {
    short hdrlen;

    /* Step 1. Read the header's values straight into the unpacker's record. */
    adxb->hdcdflag = 1;
    if (ADX_DecodeInfoSpsd((AdxbSpsdHeader *)hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen,
                           &adxb->nch, &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &adxb->cdctype) < 0) {
        return 0;
    }
    /* Step 2. No loop and no frequency setting; pass the layout on to the working record, and start from the
       beginning. */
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
