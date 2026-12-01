// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxwav.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb.h"
#include "dw4/string.h"

extern enum AdxbPcmFmt {
    ADXB_PCM_16 = 0,
    ADXB_PCM_8 = 1,
    ADXB_PCM_4 = 2
};

extern char RIFF[];
extern char WAVE[];

extern char *wav_fmt_chunk;
extern char *wav_data_chunk;

typedef struct tWAVEFORMATEX {
    short wFormatTag;
    short nChannels;
    int nSamplesPerSec;
    int nAvgBytesPerSec;
    short nBlockAlign;
    short wBitsPerSample;
    short cbSize;
} WAVEFORMATEX;

int ADX_DecodeInfoWav(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                    signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, short *pcmfmt);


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

void ADXB_ExecOneWav16(AdxbObj *obj);

void ADXB_ExecOneWav8(AdxbObj *obj);

void ADXB_ExecOneWav4(AdxbObj *obj);

int ADXB_CheckWav(unsigned char *hdr);

void ADXB_ExecOneWav(AdxbObj *obj);
