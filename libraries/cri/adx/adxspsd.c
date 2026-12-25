// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxspsd.c */
/* CRI ADX decoder: SPSD files, reading their header and their 16-bit samples.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxspsd.c.
   Words used here: a sound value (a sample) is one measurement of the sound wave (tens of thousands make a second); a
   channel is one track of a sound, such as the left or the right; a header is the short description at the front of a
   sound file (its rate, channels, loop points and so on); the decoder (unpacker) turns packed sound data back into
   sound values.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxb_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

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

extern char D_0021B838[];

/* Reads the header of a sound in the SPSD format into the common set of values the unpacker wants. Whatever kind of
   sound values the header names, the last lines set the layout to plain 16-bit; only the kind itself is passed back
   separately. In: `hdr`, the header; then where to put each value. Out: 0.
   ADXB_DecodeHeaderSpsd calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxspsd.c ADX_DecodeInfoSpsd
int ADX_DecodeInfoSpsd(AdxbSpsdHeader *hdr, int size, short *hdrlen, signed char *type, signed char *bits,
                       signed char *blklen, signed char *nch, int *sfreq, int *nsmpl, int *blksmpl,
                       short *pcm_fmt) {
    *hdrlen = hdr->hdr_units << 4;
    *nch = (hdr->chmask & 3) + 1;
    *sfreq = hdr->sfreq;
    switch (hdr->codec) {
    case 0:
        *bits = 16;
        *blklen = *nch * 2;
        *blksmpl = 1;
        *pcm_fmt = 0;
        *nsmpl = hdr->data_size / 2;
        break;
    case 1:
        *bits = 8;
        {
            int ch = *nch; /* match: here and below, the plainer *blklen = *nch does not rebuild the original bytes */
            *blklen = ch;
        }
        *blksmpl = 1;
        *pcm_fmt = 1;
        *nsmpl = hdr->data_size;
        break;
    case 2:
    case 3:
        *bits = 4;
        {
            int ch = *nch;
            *blklen = ch;
        }
        *blksmpl = 2;
        *pcm_fmt = 2;
        *nsmpl = hdr->data_size * 2;
        break;
    }
    *blklen = 2;
    *blksmpl = 1;
    *nsmpl = hdr->data_size / 2;
    *bits = 16;
    *type = -1;
    return 0;
}

/* Does one round of "unpacking" 16-bit SPSD sound, which only needs copying. Two-channel sound is split into its
   left and right areas.
   ADXB_ExecHndl runs it in each round of unpacking for SPSD sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxspsd.c ADXB_ExecOneSpsd
void ADXB_ExecOneSpsd(AdxbObj *obj) {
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

/* Says whether data starts the way an SPSD sound file does: with the four letters "SPSD" (D_0021B838 is the place in
   the program's data where that text sits). Out: 1 when it does.
   ADXB_DecodeHeader calls it to tell an SPSD sound from the other kinds.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxspsd.c ADXB_CheckSpsd
int ADXB_CheckSpsd(unsigned char *hdr) {
    return memcmp(hdr, D_0021B838 /* "SPSD" */, 4) == 0;
}
