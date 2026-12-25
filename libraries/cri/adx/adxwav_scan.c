// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxwav_scan.c */
/* CRI ADX decoder: setting the decoder up for a WAV file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxwav.c.
   Words used here: a header is the short description at the front of a sound file (its rate, channels, loop points and
   so on); the decoder (unpacker) turns packed sound data back into sound values; a loop is a stretch of a sound that
   plays again and again, as music does.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */

int ADX_DecodeInfoWav(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                    signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, short *pcmfmt);

/* Reads a WAV file's header (the short description at the front of a sound file) and sets the unpacker (the part that
   turns packed sound into plain sound values) up for it, with no loop. In: `adxb`, the unpacker; `hdr`, the header;
   `size`, its length in bytes. Out: where the sound data starts, in bytes from the front, or 0 for a bad header.
   ADXB_DecodeHeader calls it for a WAV sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxwav.c ADXB_DecodeHeaderWav
int ADXB_DecodeHeaderWav(AdxbObj *adxb, unsigned char *hdr, int size) {
    short hdrlen;

    adxb->hdcdflag = 1;
    if (ADX_DecodeInfoWav(hdr, size, &hdrlen, &adxb->code, &adxb->bps, &adxb->blklen, &adxb->nch,
                        &adxb->sfreq, &adxb->total_nsmpl, &adxb->blknsmpl, &adxb->cdctype) < 0) {
        return 0;
    }
    adxb->lp_eofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_spos = 0;
    adxb->cof = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->lp_type = 0;
    adxb->nloop = 0;
    adxb->dp.nch = adxb->nch;
    adxb->dp.blksize = adxb->blklen;
    adxb->dp.blknsmpl = adxb->blknsmpl;
    adxb->curwpos = 0;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->total_ndecsmpl = 0;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->fmttype = ADXB_FORMAT_WAV;
    return hdrlen;
}
