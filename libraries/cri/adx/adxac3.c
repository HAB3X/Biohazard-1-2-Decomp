// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxac3.c */
/* CRI ADX decoder: the AC-3 part.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxac3.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   header is the short description at the front of a sound file (its rate, channels, loop points and so on); the decoder
   (unpacker) turns packed sound data back into sound values; AHX and AC-3 are two other ways of packing sound (AHX
   mostly for speech, AC-3 for surround sound).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define adxb_ac3_execfn ac3execfunc
#include "cri/adxb_ob.h" /* Outbreak's layout */

#define ADXB_AC3_FRMSMPL 1536

extern void (*adxb_ac3_execfn)(AdxbObj *adxb);

/* Does one round of unpacking Dolby Digital sound, through the AC-3 function the game stored, when this unpacker has an
   AC-3 part. ADXB_ExecHndl runs it on each round of the sound library's work while an AC-3 sound plays.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in ADXB_ExecOneAc3_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxac3.c ADXB_ExecOneAc3
void ADXB_ExecOneAc3(AdxbObj *adxb) {
    if (adxb->ac3 != 0) {
        adxb_ac3_execfn(adxb);
    }
}

/* Sets a sound unpacker up for Dolby Digital (AC-3) sound, which has no header of CRI's to read: 16-bit sound at
   48,000 values a second, with no known length. (The "unpacker", ADXB, is the part of CRI's sound library that turns
   packed sound data into plain sound values; 16-bit: each value takes 16 bits, a number from 0 to 65,535.)
   ADXB_DecodeHeader runs it when a sound starts playing and turns out to be AC-3. Out: 1, or 0 when this unpacker has
   no AC-3 part.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 1 also has its own copy in ADXB_DecodeHeaderAc3_f1.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxac3.c ADXB_DecodeHeaderAc3
int ADXB_DecodeHeaderAc3(AdxbObj *adxb, unsigned char *hdr, int size) {
    if (adxb->ac3 == 0) {
        return 0;
    }
    adxb->hdcdflag = 1;
    adxb->sfreq = 48000;
    adxb->nch = 1;
    adxb->bps = 16;
    adxb->total_nsmpl = 0x7FFFFFFF;
    adxb->blklen = 127;
    adxb->blknsmpl = ADXB_AC3_FRMSMPL;
    adxb->fmttype = ADXB_FORMAT_AC3;
    adxb->dp.nch = 1;
    adxb->dp.blksize = 127;
    adxb->dp.blknsmpl = ADXB_AC3_FRMSMPL;
    adxb->dp.pcmbuf = adxb->pcmbuf;
    adxb->dp.pcmbsize = adxb->pcmbsize;
    adxb->dp.pcmbdist = adxb->pcmbdist;
    adxb->curwpos = 0;
    adxb->cof = 0;
    adxb->nloop = 0;
    adxb->lp_type = 0;
    adxb->lp_ins_nsmpl = 0;
    adxb->lp_spos = 0;
    adxb->lp_sofst = 0;
    adxb->lp_epos = 0;
    adxb->lp_eofst = 0;
    adxb->total_ndecsmpl = 0;
    return 1;
}
