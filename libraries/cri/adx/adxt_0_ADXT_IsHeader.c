// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_0_ADXT_IsHeader.c */
/* CRI ADX player: recognising an ADX header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a header is the short description
   at the front of a sound file (its rate, channels, loop points and so on).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_adxt.h"
#include "cri/adxdcd.h"

/* Says whether a piece of sound data starts with a readable ADX header (the short description at the front of a sound
   file, which begins with the two bytes 0x80 0x00). In: `buf`, the data; `len`, its length in bytes; `hdrlen`, where to
   put the header's length in bytes. Out: 1 when it does, 0 when not. The movie player's sound part calls it to skip a
   header in a movie's sound.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_IsHeader
int ADXT_IsHeader(unsigned char *buf, int len, int *hdrlen) {
    short ofst;
    signed char type;
    signed char bps;
    signed char blklen;
    signed char nch;
    int nsmpl;
    int blksmpl;
    int sfreq;
    unsigned short word;

    if (len < 2) {
        return 0;
    }
    word = *(unsigned short *)buf;
    if ((unsigned short)((word >> 8) | (word << 8)) != 0x8000) {
        return 0;
    }
    if (ADX_DecodeInfo(buf, len, &ofst, &type, &bps, &blklen, &nch, &sfreq, &nsmpl, &blksmpl) < 0) {
        return 0;
    }
    *hdrlen = ofst;
    return 1;
}
