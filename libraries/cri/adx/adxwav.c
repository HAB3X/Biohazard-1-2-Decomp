// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxwav.c */
/* CRI ADX decoder: WAV files, their header and their 16-bit, 8-bit and 4-bit samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxwav.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; a header is the short description at the front of a
   sound file (its rate, channels, loop points and so on); the decoder (unpacker) turns packed sound data back into
   sound values.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

enum AdxbPcmFmt {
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

/* Reads the header of a WAV sound file into the common set of values the unpacker wants. It looks for the file's
   "fmt " part (the sound's details) and "data" part (where the sound starts). Out: 0; -1 when either part is missing
   or the details are not ones the library can play (it takes plain sound only, one or two channels).
   The data must also start on a 4-byte step. The unpacker calls it when a WAV sound starts (ADXB_DecodeHeaderWav).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxwav.c ADX_DecodeInfoWav
int ADX_DecodeInfoWav(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                    signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, short *pcmfmt) {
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
    /* @bug (a mistake in CRI's code): divides by the block size before the test below that it is not 0. */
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

/* Does one round of "unpacking" 16-bit WAV sound, which only needs copying. Two-channel sound is split into its left
   and right areas.
   16-bit: 2 bytes a value. ADXB_ExecOneWav runs it for each round of such a sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxwav.c ADXB_ExecOneWav16
void ADXB_ExecOneWav16(AdxbObj *obj) {
    AdxDecPara *buf;
    short *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &obj->dp;
    src = (short *)buf->ibuf;
    /* Step 1. When the unpacker has data to work on: ask the caller where the sound should go and how much room
       there is, and take the smallest of the room, the space to the end of the sound memory, and the data in hand. */
    /* The unpacker's states: 1 data in hand, 2 working, 3 the round is finished. The worker's 0 is idle. */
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
            /* Step 2. Copy that many sound values. */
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
    /* Step 3. Tell the caller how much was produced, and mark the round as finished. */
    if (obj->stat == 2) {
        obj->addwrfunc(obj->addwrobj, obj->ndeclen, obj->ndecsmpl);
        obj->stat = 3;
    }
}

/* Does one round of "unpacking" 8-bit WAV sound: each value is moved from the 0-to-255 range to a signed 16-bit one.
   Two-channel sound is split into its left and right areas.
   "Signed 16-bit": from -32,768 to 32,767, 2 bytes a value. ADXB_ExecOneWav runs it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxwav.c ADXB_ExecOneWav8
void ADXB_ExecOneWav8(AdxbObj *obj) {
    AdxDecPara *buf;
    unsigned char *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &obj->dp;
    src = (unsigned char *)buf->ibuf;
    /* Step 1. When the unpacker has data to work on: ask the caller where the sound should go and how much room
       there is, and take the smallest of the room, the space to the end of the sound memory, and the data in hand. */
    /* The unpacker's states: 1 data in hand, 2 working, 3 the round is finished. The worker's 0 is idle. */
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
            /* Step 2. Convert that many sound values. */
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
    /* Step 3. Tell the caller how much was produced, and mark the round as finished. */
    if (obj->stat == 2) {
        obj->addwrfunc(obj->addwrobj, obj->ndeclen, obj->ndecsmpl);
        obj->stat = 3;
    }
}

/* Does one round of "unpacking" a WAV file marked as 4-bit. Its values are really 16-bit ones stored in an unusual
   byte order: for two channels, the low bytes of left and right come first, then the high bytes.
   (The low byte is a value's smaller part, the high byte its larger part.) ADXB_ExecOneWav runs it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxwav.c ADXB_ExecOneWav4
void ADXB_ExecOneWav4(AdxbObj *obj) {
    AdxDecPara *buf;
    unsigned char *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &obj->dp;
    src = (unsigned char *)buf->ibuf;
    /* Step 1. When the unpacker has data to work on: ask the caller where the sound should go and how much room
       there is, and take the smallest of the room, the space to the end of the sound memory, and the data in hand. */
    /* The unpacker's states: 1 data in hand, 2 working, 3 the round is finished. The worker's 0 is idle. */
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
            /* Step 2. Put that many sound values back together from their bytes. */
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
    /* Step 3. Tell the caller how much was produced, and mark the round as finished. */
    if (obj->stat == 2) {
        obj->addwrfunc(obj->addwrobj, obj->ndeclen, obj->ndecsmpl);
        obj->stat = 3;
    }
}

/* Says whether data starts the way a WAV file does (the texts "RIFF" and "WAVE"). Out: 1 when it does.
   The unpacker's header reader asks it (ADXB_DecodeHeader).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxwav.c ADXB_CheckWav
int ADXB_CheckWav(unsigned char *hdr) {
    if (memcmp(hdr, RIFF, 4) == 0 && memcmp(hdr + 8, WAVE, 4) == 0) {
        return 1;
    }
    return 0;
}

/* Does one round of handling WAV sound, by its kind of sound values: 4-bit, 8-bit or 16-bit. (4-bit, 8-bit, 16-bit: how
   many bits, the smallest units of data, each value takes; 8 make a byte.) The unpacker's round runs it for WAV sounds
   (ADXB_ExecHndl).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void ADXB_ExecOneWav(AdxbObj *adxb) {
    if (adxb->cdctype == ADXB_PCM_4) {
        ADXB_ExecOneWav4(adxb);
    } else if (adxb->cdctype == ADXB_PCM_8) {
        ADXB_ExecOneWav8(adxb);
    } else if (adxb->cdctype == ADXB_PCM_16) {
        ADXB_ExecOneWav16(adxb);
    }
}
