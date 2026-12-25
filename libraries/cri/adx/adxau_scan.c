// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxau_scan.c */
/* CRI ADX decoder: setting the decoder up for an AU file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxau.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on); the decoder (unpacker) turns packed sound data back into sound values; a loop is a stretch of a sound that
   plays again and again, as music does.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */

int ADX_DecodeInfoAu(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                     signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, int *fmt);

/* Reads an AU sound's header and sets the unpacker up for it, with no loop. Out: where the sound data starts, or 0
   for a bad header.
   ADXB_DecodeHeader calls it when a sound's header is an AU one.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxau.c ADXB_DecodeHeaderAu
int ADXB_DecodeHeaderAu(AdxbObj *adxb, unsigned char *hdr, int size) {
    short hdrlen;
    int fmt;

    adxb->hdcdflag = 1;
    if (ADX_DecodeInfoAu(hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch,
                         &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &fmt) < 0) {
        return 0;
    }
    adxb->lp_eofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_spos = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->cof = 0;
    adxb->lp_type = 0;
    adxb->nloop = 0;
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->fmttype = ADXB_FORMAT_AU;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->curwpos = 0;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->total_ndecsmpl = 0;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->cdctype = fmt;
    return hdrlen;
}
