// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxau.c */
/* CRI ADX decoder: AU files, their header and their samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxau.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; a header is the short description at the front of a
   sound file (its rate, channels, loop points and so on); the decoder (unpacker) turns packed sound data back into
   sound values.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

#define GET32(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
#define SWAP32(x) ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24))

/* AdxbObj.cdctype of an AU file */
enum AdxbAuFmt {
    ADXB_AU_PCM_16 = 0,
    ADXB_AU_PCM_8 = 1,
    ADXB_AU_ULAW = 2
};

/* The encoding word of the AU header. */
enum AuEncoding {
    AU_ENC_ULAW_8 = 1,
    AU_ENC_LINEAR_8 = 2,
    AU_ENC_LINEAR_16 = 3
};

short adxb_ulaw_tbl[256] = {
    -32124, -31100, -30076, -29052, -28028, -27004, -25980, -24956,
    -23932, -22908, -21884, -20860, -19836, -18812, -17788, -16764,
    -15996, -15484, -14972, -14460, -13948, -13436, -12924, -12412,
    -11900, -11388, -10876, -10364,  -9852,  -9340,  -8828,  -8316,
     -7932,  -7676,  -7420,  -7164,  -6908,  -6652,  -6396,  -6140,
     -5884,  -5628,  -5372,  -5116,  -4860,  -4604,  -4348,  -4092,
     -3900,  -3772,  -3644,  -3516,  -3388,  -3260,  -3132,  -3004,
     -2876,  -2748,  -2620,  -2492,  -2364,  -2236,  -2108,  -1980,
     -1884,  -1820,  -1756,  -1692,  -1628,  -1564,  -1500,  -1436,
     -1372,  -1308,  -1244,  -1180,  -1116,  -1052,   -988,   -924,
      -876,   -844,   -812,   -780,   -748,   -716,   -684,   -652,
      -620,   -588,   -556,   -524,   -492,   -460,   -428,   -396,
      -372,   -356,   -340,   -324,   -308,   -292,   -276,   -260,
      -244,   -228,   -212,   -196,   -180,   -164,   -148,   -132,
      -120,   -112,   -104,    -96,    -88,    -80,    -72,    -64,
       -56,    -48,    -40,    -32,    -24,    -16,     -8,      0,
     32124,  31100,  30076,  29052,  28028,  27004,  25980,  24956,
     23932,  22908,  21884,  20860,  19836,  18812,  17788,  16764,
     15996,  15484,  14972,  14460,  13948,  13436,  12924,  12412,
     11900,  11388,  10876,  10364,   9852,   9340,   8828,   8316,
      7932,   7676,   7420,   7164,   6908,   6652,   6396,   6140,
      5884,   5628,   5372,   5116,   4860,   4604,   4348,   4092,
      3900,   3772,   3644,   3516,   3388,   3260,   3132,   3004,
      2876,   2748,   2620,   2492,   2364,   2236,   2108,   1980,
      1884,   1820,   1756,   1692,   1628,   1564,   1500,   1436,
      1372,   1308,   1244,   1180,   1116,   1052,    988,    924,
       876,    844,    812,    780,    748,    716,    684,    652,
       620,    588,    556,    524,    492,    460,    428,    396,
       372,    356,    340,    324,    308,    292,    276,    260,
       244,    228,    212,    196,    180,    164,    148,    132,
       120,    112,    104,     96,     88,     80,     72,     64,
        56,     48,     40,     32,     24,     16,      8,      0,
};
extern char D_0021AFA0[];
extern char D_0021AFA8[];

void ADXB_ExecOneAu8(AdxbObj *adxb);

/* Reads the header of a sound in the AU format (a Unix workstation format). In: `buf`, `len`, the data; then where
   to put the sampling rate, channels, bits, length and the kind of sound values. Out: where the sound data starts,
   or 0 when the data is not AU or of a kind not handled.
   AU files start with the mark ".snd" (or the older ".sd" and a 0 byte) and carry their numbers highest byte
   first. ADX_DecodeInfoAu calls it when a sound in this format starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxau.c AU_GetInfo
unsigned char *AU_GetInfo(unsigned char *buf, int len, int *sfreq, int *nch, int *bits, int *nsmpl,
                          int *fmt) {
    unsigned char *p;
    unsigned int magic;
    unsigned int ofst;
    unsigned int size;
    unsigned int enc;
    int word;
    int ch;

    p = buf;
    /* Step 1. The file must begin ".snd" (or ".sd"). Numbers are stored highest byte first. */
    magic = GET32(p);
    p += 4;
    if (magic != 0x0064732E && magic != 0x646E732E) {
        return 0;
    }
    /* Step 2. Where the sound starts, and how many bytes of it there are. */
    ofst = GET32(p);
    ofst = SWAP32(ofst);
    p += 4;
    if (len < (int)ofst) {
        return 0;
    }
    size = GET32(p);
    size = SWAP32(size);
    p += 4;
    /* Step 3. The kind of sound values: 8-bit in a telephone-style packed form, plain 8-bit, or plain 16-bit. */
    enc = GET32(p);
    enc = SWAP32(enc);
    p += 4;
    switch (enc) {
    case AU_ENC_ULAW_8:
        *fmt = ADXB_AU_ULAW;
        *bits = 8;
        break;
    case AU_ENC_LINEAR_8:
        *fmt = ADXB_AU_PCM_8;
        *bits = 8;
        break;
    case AU_ENC_LINEAR_16:
        *fmt = ADXB_AU_PCM_16;
        *bits = 16;
        break;
    default:
        return 0;
    }
    /* Step 4. The sampling rate and channels; the length follows from the size. */
    *sfreq = GET32(p);
    p += 4;
    *sfreq = SWAP32(*sfreq);
    word = GET32(p);
    p += 4;
    ch = SWAP32(word);
    *nch = ch;
    if (*fmt == ADXB_AU_ULAW) {
        *nsmpl = (int)size / ch;
    } else if (*fmt == ADXB_AU_PCM_8) {
        *nsmpl = (int)size / ch;
    } else if (*fmt == ADXB_AU_PCM_16) {
        *nsmpl = (int)size / 2 / ch;
    } else {
        *nsmpl = 0x7FFF0000;
    }
    return buf + ofst;
}

/* Says whether data starts the way an AU sound file does. Out: 1 when it does.
   AU is a plain sound file format from Unix workstations. The unpacker's header reader asks it (ADXB_DecodeHeader).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxau.c ADXB_CheckAu
int ADXB_CheckAu(unsigned char *hdr) {
    if (memcmp(hdr, D_0021AFA0 /* ".snd" */, 4) == 0 || memcmp(hdr, D_0021AFA8 /* ".sd" */, 4) == 0) {
        return 1;
    }
    return 0;
}

/* Reads an AU sound's header into the common set of values the unpacker wants, plus the kind of sound values. In:
   `buf`, `len`, the data; then where to put each value. Out: 0, or -1 when there is too little data or it is not AU.
   Every block is one sound value for each channel, so a block holds 1 value; -1 as the header kind marks "not an
   ADX header". The unpacker calls it when an AU sound starts (ADXB_DecodeHeaderAu).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxau.c ADX_DecodeInfoAu
int ADX_DecodeInfoAu(unsigned char *buf, int len, short *hdrlen, signed char *hdrtype, signed char *fmtbps,
                     signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl, int *fmt) {
    int freq;
    int ch;
    int bits;
    int smpl;
    unsigned char *data;

    if (len < 8) {
        *hdrlen = 0;
        return -1;
    }
    data = AU_GetInfo(buf, len, &freq, &ch, &bits, &smpl, fmt);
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

/* Does one round of "unpacking" 16-bit AU sound, which only needs its byte order turned round. Two-channel sound is
   also split into its left and right areas. In: `adxb`, the unpacker.
   ADXB_ExecOneAu runs it for each round of a 16-bit (2-byte) AU sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxau.c ADXB_ExecOneAu16
void ADXB_ExecOneAu16(AdxbObj *adxb) {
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
    /* The unpacker's states: 1 data in hand, 2 working, 3 the round is finished. The worker's 0 is idle. */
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

/* Does one round of "unpacking" 8-bit AIFF sound: each 8-bit value is widened to 16 bits. Two-channel sound is also
   split into its left and right areas. In: `adxb`, the unpacker.
   The source tag below names a different function: the donor's function whose code is the same as this one's.
   The AIFF unpacker runs it for each round of an 8-bit AIFF sound (ADXB_ExecOneAiff).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxau.c ADXB_ExecOneAu8 (the same bytes as this function, under the donor's name)
void ADXB_ExecOneAiff8(AdxbObj *adxb) {
    AdxDecPara *buf;
    unsigned char *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &adxb->dp;
    src = (unsigned char *)buf->ibuf;
    /* Step 1. When the unpacker has data to work on: ask the caller where the sound should go and how much room
       there is, and take the smallest of the room, the space to the end of the sound memory, and the data in hand. */
    /* The unpacker's states: 1 data in hand, 2 working, 3 the round is finished. The worker's 0 is idle. */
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
            /* Step 2. Copy that many sound values, each shifted up 8 bits. */
            if (adxb->nch == 2) {
                dst2 = buf->pcmbuf + (buf->pcmbdist + buf->wpos);
                for (i = 0; i < n; i++) {
                    dst[i] = src[i * 2] << 8;
                    dst2[i] = src[i * 2 + 1] << 8;
                }
            } else {
                for (i = 0; i < n; i++) {
                    dst[i] = src[i] << 8;
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = n;
            adxb->ndeclen = n * adxb->nch;
        }
    }
    /* Step 3. Tell the caller how much was produced, and mark the round as finished. */
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}

/* Does one round of unpacking AU sound stored in the telephone-style packed form (mu-law): each byte is looked up in
   a table to give a 16-bit sound value. Two-channel sound is also split into its left and right areas.
   Mu-law packs each value into one byte, more finely for quiet sounds, as telephones do. ADXB_ExecOneAu runs it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxau.c ADXB_ExecOneAuUlaw
void ADXB_ExecOneAuUlaw(AdxbObj *adxb) {
    AdxDecPara *buf;
    unsigned char *src;
    short *dst;
    short *dst2;
    int n;
    int i;

    buf = &adxb->dp;
    src = (unsigned char *)buf->ibuf;
    /* Step 1. When the unpacker has data to work on: ask the caller where the sound should go and how much room
       there is, and take the smallest of the room, the space to the end of the sound memory, and the data in hand. */
    /* The unpacker's states: 1 data in hand, 2 working, 3 the round is finished. The worker's 0 is idle. */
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
            /* Step 2. Look up that many sound values. */
            if (adxb->nch == 2) {
                dst2 = buf->pcmbuf + (buf->pcmbdist + buf->wpos);
                for (i = 0; i < n; i++) {
                    dst[i] = adxb_ulaw_tbl[src[i * 2]];
                    dst2[i] = adxb_ulaw_tbl[src[i * 2 + 1]];
                }
            } else {
                for (i = 0; i < n; i++) {
                    dst[i] = adxb_ulaw_tbl[src[i]];
                }
            }
            adxb->stat = 2;
            adxb->ndecsmpl = n;
            adxb->ndeclen = n * adxb->nch;
        }
    }
    /* Step 3. Tell the caller how much was produced, and mark the round as finished. */
    if (adxb->stat == 2) {
        adxb->addwrfunc(adxb->addwrobj, adxb->ndeclen, adxb->ndecsmpl);
        adxb->stat = 3;
    }
}

/* Does one round of handling AU sound, by its kind of sound values: telephone-style packed, plain 8-bit or plain
   16-bit.
   (8-bit: 1 byte a value; 16-bit: 2 bytes.) The unpacker's round runs it for AU sounds (ADXB_ExecHndl).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void ADXB_ExecOneAu(AdxbObj *adxb) {
    if (adxb->cdctype == ADXB_AU_ULAW) {
        ADXB_ExecOneAuUlaw(adxb);
    } else if (adxb->cdctype == ADXB_AU_PCM_8) {
        ADXB_ExecOneAu8(adxb);
    } else {
        ADXB_ExecOneAu16(adxb);
    }
}
