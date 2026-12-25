// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxaiff.c */
/* CRI ADX decoder: AIFF files, their header and their 16-bit samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxaiff.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; a header is the short description at the front of a
   sound file (its rate, channels, loop points and so on); the decoder (unpacker) turns packed sound data back into
   sound values.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

#define BSWAP16(x) (((x) >> 8) | (((x) << 8) & 0xFF00))
#define GET16(p) ((p)[0] | ((p)[1] << 8))
#define GET32(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
#define SWAP32(x) ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24))
/* SWAP32 again, for lengths. Code note: its last part is worked out as a number that cannot be below 0, only so the
   code rebuilds the game's exact bytes. */
#define SWAP32_LEN(x) \
    ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((unsigned int)(x) << 24))

enum AiffChunk {
    AIFF_FORM = 0x4D524F46,
    AIFF_AIFF = 0x46464941,
    AIFF_COMM = 0x4D4D4F43,
    AIFF_SSND = 0x444E5353
};

extern char FORM[];
extern char AIFF[];

/* Reads the header of a sound in the AIFF format (an Apple format; plain, unpacked sound). An AIFF file is a row of
   labelled pieces: "COMM" gives the channels, length, bits and sampling rate; "SSND" holds the sound itself. In:
   `buf`, the file's start; then where to put the sampling rate, channels, bits and length. Out: where the sound data
   starts, or 0 when the file is not AIFF.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxaiff.c AIFF_GetInfo
unsigned char *AIFF_GetInfo(unsigned char *buf, int *sfreq, int *nch, int *bits, int *nsmpl) {
    unsigned char *p;
    unsigned char *end;
    unsigned char *data;
    unsigned int id;
    int size;
    int word;
    unsigned short w16;
    unsigned int ofs;
    unsigned short exp;
    unsigned short mant;
    int nsmp;
    int have_ssnd;
    int have_comm;

    /* Step 1. The file must begin "FORM" ... "AIFF". */
    p = buf;
    id = GET32(p);
    p += 4;
    size = GET32(p);
    size = SWAP32_LEN(size);
    p += 4;
    word = GET32(p);
    p += 4;
    data = 0;
    have_ssnd = 0;
    have_comm = 0;
    if (id != AIFF_FORM) {
        return 0;
    }
    if (word != AIFF_AIFF) {
        return 0;
    }
    end = p + size - 4;
    /* Step 2. Walk the pieces. Numbers are stored highest byte first. */
    while (p < end) {
        id = GET32(p);
        p += 4;
        size = GET32(p);
        size = SWAP32_LEN(size);
        p += 4;
        switch (id) {
        /* COMM: the sound's details. The sampling rate is stored as a number with a fraction that takes 10 bytes
           (80 bits: a bit is one on-off value, 8 make a byte); only its leading part and its scale are used. */
        case AIFF_COMM:
            if (!have_comm) {
                if (size < 18) {
                    return 0;
                }
                have_comm = 1;
                w16 = GET16(p);
                p += 2;
                *nch = BSWAP16(w16);
                nsmp = GET32(p);
                p += 4;
                *nsmpl = SWAP32(nsmp);
                w16 = GET16(p);
                p += 2;
                *bits = BSWAP16(w16);
                exp = GET16(p);
                p += 2;
                mant = GET16(p);
                p += 8;
                *sfreq = (unsigned short)BSWAP16(mant) >> (0x400E - (unsigned short)BSWAP16(exp));
                if (have_ssnd) {
                    return data;
                }
            }
            break;
        /* SSND: note where the sound starts. */
        case AIFF_SSND:
            /* @bug: when the SSND piece itself comes before COMM, it is not stepped over, so the walk goes on inside
               the sound values. */
            if (!have_ssnd) {
                have_ssnd = 1;
                ofs = GET32(p);
                p += 4;
                ofs = SWAP32_LEN(ofs);
                data = p + ofs;
                if (have_comm) {
                    return data;
                }
            }
            break;
        /* Any other piece is stepped over. */
        default:
            p += (size + 1) & ~1;
            break;
        }
    }
    return data;
}

/* Says whether data starts the way an AIFF sound file does. Out: 1 when it does.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxaiff.c ADXB_CheckAiff
int ADXB_CheckAiff(unsigned char *hdr) {
    if (memcmp(hdr, FORM, 4) == 0 && memcmp(hdr + 8, AIFF, 4) == 0) {
        return 1;
    }
    return 0;
}

/* Reads an AIFF sound's header into the common set of values the unpacker wants: header length, bits, block size,
   channels, sampling rate and length. In: `buf`, `len`, the data (at least 4,096 bytes); then where to put each
   value. Out: 0, or -1 when there is too little data or it is not AIFF. ADXB_DecodeHeaderAiff runs it when an AIFF
   sound starts playing.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxaiff.c ADX_DecodeInfoAiff
int ADX_DecodeInfoAiff(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                       signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl) {
    int freq;
    int ch;
    int bits;
    int smpl;
    unsigned char *data;

    if (len < 4096) {
        *hdrlen = 0;
        return -1;
    }
    data = AIFF_GetInfo(buf, &freq, &ch, &bits, &smpl);
    if (data == 0) {
        return -1;
    }
    *hdrlen = data - buf;
    if (*hdrlen <= 0) {
        return -1;
    }
    *sfreq = freq;
    *nch = ch;
    *fmtbps = bits;
    *nsmpl = smpl;
    *hdrtype = -1;
    *blklen = *nch * *fmtbps / 8;
    *blksmpl = 1;
    return 0;
}

/* Does one round of "unpacking" 16-bit AIFF sound (each value takes two bytes), which only needs the two bytes of
   each value swapped: AIFF stores the bigger byte first, the console wants it last. ADXB_ExecOneAiff runs it on each
   round of the sound library's work while such a sound plays. Two-channel sound
   is also split into its left and right areas. In: `adxb`, the unpacker.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxaiff.c ADXB_ExecOneAiff16
void ADXB_ExecOneAiff16(AdxbObj *adxb) {
    AdxDecPara *buf;
    unsigned short *src;
    short *dst;
    short *dst2;
    unsigned int sample;
    int n;
    int i;

    buf = &adxb->dp;
    src = (unsigned short *)buf->ibuf;
    /* Step 1. When the unpacker has data to work on: ask the caller where the sound should go and how much room
       there is, and take the smallest of the room, the space to the end of the sound memory, and the data in hand. */
    if (adxb->stat == 1) {
        if (ADXPD_GetStat(adxb->xpd) == 0) {
            adxb->getwrfunc(adxb->getwrobj, &buf->wpos, &buf->nroom, &buf->lp_nsmpl);
            n = buf->pcmbsize - buf->wpos;
            if (buf->nroom < n) {
                n = buf->nroom;
            }
            if (buf->niblk < n) {
                n = buf->niblk;
            }
            dst = buf->pcmbuf + buf->wpos;
            /* Step 2. Copy that many sound values, each with its two bytes swapped. */
            if (adxb->nch == 2) {
                dst2 = buf->pcmbuf + (buf->pcmbdist + buf->wpos);
                for (i = 0; i < n; i++) {
                    sample = src[i * 2];
                    dst[i] = (sample >> 8) | (sample << 8);
                    sample = src[i * 2 + 1];
                    dst2[i] = (sample >> 8) | (sample << 8);
                }
            } else {
                for (i = 0; i < n; i++) {
                    sample = src[i];
                    dst[i] = (sample >> 8) | (sample << 8);
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = n;
            adxb->ndeclen = n * adxb->nch * 2;
        }
    }
    /* Step 3. Tell the caller how much was produced, and mark the round as finished. */
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}
