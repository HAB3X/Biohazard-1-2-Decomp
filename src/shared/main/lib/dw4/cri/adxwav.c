// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxwav.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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

/* Finds the "fmt " and "data" chunks, reads the format fields into ADX_DecodeInfo's form, and turns 8-bit and
 * 4-bit declarations into the sample formats the decode steps take. */
// src: DW4 src/cri/adxwav.c ADX_DecodeInfoWav
int ADX_DecodeInfoWav(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                    signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, short *pcmfmt)  {
    int i;
    WAVEFORMATEX *fmt;
    int size;

    for (i = 0; i < len; i++) {
        if (memcmp(buf + i, wav_fmt_chunk, 4) == 0) {
            break;
        }
    }
    if (i == len) {
        return -1;
    }
    if (i & 3) {
        return -1;
    }
    fmt = (WAVEFORMATEX *)(buf + i + 8);
    if (fmt->wFormatTag >= 2) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (memcmp(buf + i, wav_data_chunk, 4) == 0) {
            break;
        }
    }
    if (i == len) {
        return -1;
    }
    *hdrlen = i + 8;
    size = *(int *)(buf + i + 4);
    *hdrtype = -1;
    *sfreq = fmt->nSamplesPerSec;
    *nch = fmt->nChannels;
    *fmtbps = fmt->wBitsPerSample;
    *blklen = fmt->nBlockAlign;
    *nsmpl = size / *blklen;
    *blksmpl = 1;
    if (*fmtbps == 16) {
        *pcmfmt = ADXB_PCM_16;
    } else if (*fmtbps == 8) {
        *pcmfmt = ADXB_PCM_8;
    } else if (*fmtbps == 4) {
        *blklen = *nch * 2;
        *blksmpl = 4;
        *nsmpl = size / 2 / *nch;
        *fmtbps = 16;
        *pcmfmt = ADXB_PCM_4;
    }
    if (*fmtbps == 0) {
        return -1;
    }
    if (*blklen == 0) {
        return -1;
    }
    if (*nch != 1 && *nch != 2) {
        return -1;
    }
    if (*sfreq == 0) {
        return -1;
    }
    return 0;
}

// src: DW4 src/cri/adxwav.c ADXB_ExecOneWav16
void ADXB_ExecOneWav16(AdxbObj *obj)  {
    AdxDecPara *buf;
    short *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &obj->dp;
    src = (short *)buf->ibuf;
    if (obj->stat == 1) {
        if (ADXPD_GetStat(obj->xpd) == 0) {
            obj->getwrfunc(obj->getwrobj, &buf->wpos, &buf->nroom, &buf->lp_nsmpl);
            n = buf->pcmbsize - buf->wpos;
            if (buf->nroom < n) {
                n = buf->nroom;
            }
            if (buf->niblk < n) {
                n = buf->niblk;
            }
            dst = buf->pcmbuf + buf->wpos;
            if (obj->nch == 2) {
                dst2 = buf->pcmbuf + (buf->pcmbdist + buf->wpos);
                for (i = 0; i < n; i++) {
                    dst[i] = src[i * 2];
                    dst2[i] = src[i * 2 + 1];
                }
            } else {
                for (i = 0; i < n; i++) {
                    dst[i] = src[i];
                }
            }
            obj->stat = 2;
            obj->ndecsmpl = n;
            obj->ndeclen = n * obj->nch * 2;
        }
    }
    if (obj->stat == 2) {
        obj->addwrfunc(obj->addwrobj, obj->ndeclen, obj->ndecsmpl);
        obj->stat = 3;
    }
}

// src: DW4 src/cri/adxwav.c ADXB_ExecOneWav8
void ADXB_ExecOneWav8(AdxbObj *obj)  {
    AdxDecPara *buf;
    unsigned char *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &obj->dp;
    src = (unsigned char *)buf->ibuf;
    if (obj->stat == 1) {
        if (ADXPD_GetStat(obj->xpd) == 0) {
            obj->getwrfunc(obj->getwrobj, &buf->wpos, &buf->nroom, &buf->lp_nsmpl);
            n = buf->pcmbsize - buf->wpos;
            if (buf->nroom < n) {
                n = buf->nroom;
            }
            if (buf->niblk < n) {
                n = buf->niblk;
            }
            dst = buf->pcmbuf + buf->wpos;
            if (obj->nch == 2) {
                dst2 = buf->pcmbuf + (buf->pcmbdist + buf->wpos);
                for (i = 0; i < n; i++) {
                    dst[i] = (src[i * 2] - 128) << 8;
                    dst2[i] = (src[i * 2 + 1] - 128) << 8;
                }
            } else {
                for (i = 0; i < n; i++) {
                    dst[i] = (src[i] - 128) << 8;
                }
            }
            obj->stat = 2;
            obj->ndecsmpl = n;
            obj->ndeclen = n * obj->nch;
        }
    }
    if (obj->stat == 2) {
        obj->addwrfunc(obj->addwrobj, obj->ndeclen, obj->ndecsmpl);
        obj->stat = 3;
    }
}

/* 16-bit samples assembled from little-endian byte pairs. */
// src: DW4 src/cri/adxwav.c ADXB_ExecOneWav4
void ADXB_ExecOneWav4(AdxbObj *obj)  {
    AdxDecPara *buf;
    unsigned char *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &obj->dp;
    src = (unsigned char *)buf->ibuf;
    if (obj->stat == 1) {
        if (ADXPD_GetStat(obj->xpd) == 0) {
            obj->getwrfunc(obj->getwrobj, &buf->wpos, &buf->nroom, &buf->lp_nsmpl);
            n = buf->pcmbsize - buf->wpos;
            if (buf->nroom < n) {
                n = buf->nroom;
            }
            if (buf->niblk < n) {
                n = buf->niblk;
            }
            dst = buf->pcmbuf + buf->wpos;
            if (obj->nch == 2) {
                dst2 = buf->pcmbuf + (buf->pcmbdist + buf->wpos);
                for (i = 0; i < n; i++) {
                    dst[i] = src[i * 4] | (src[i * 4 + 2] << 8);
                    dst2[i] = src[i * 4 + 1] | (src[i * 4 + 3] << 8);
                }
            } else {
                for (i = 0; i < n; i++) {
                    dst[i] = src[i * 2] | (src[i * 2 + 1] << 8);
                }
            }
            obj->stat = 2;
            obj->ndecsmpl = n;
            obj->ndeclen = n * obj->nch * 2;
        }
    }
    if (obj->stat == 2) {
        obj->addwrfunc(obj->addwrobj, obj->ndeclen, obj->ndecsmpl);
        obj->stat = 3;
    }
}

// src: DW4 src/cri/adxwav.c ADXB_CheckWav
int ADXB_CheckWav(unsigned char *hdr)  {
    if (memcmp(hdr, RIFF, 4) == 0 && memcmp(hdr + 8, WAVE, 4) == 0) {
        return 1;
    }
    return 0;
}

/* Decodes one block of a WAV file: +0x9A is 2 for 4 bit, 1 for 8 bit, 0 for 16 bit. */
void ADXB_ExecOneWav(AdxbObj *adxb) {
    if (*(short *)((char *)adxb + 0x9A) == 2) {
        ADXB_ExecOneWav4(adxb);
    } else if (*(short *)((char *)adxb + 0x9A) == 1) {
        ADXB_ExecOneWav8(adxb);
    } else if (*(short *)((char *)adxb + 0x9A) == 0) {
        ADXB_ExecOneWav16(adxb);
    }
}
