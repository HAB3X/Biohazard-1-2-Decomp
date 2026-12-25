// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_GetInfo.c */
/* CRI ADX encoder (ADXSJE): reading an ADX header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a channel is one track of a sound,
   such as the left or the right; a header is the short description at the front of a sound file (its rate, channels,
   loop points and so on).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxdcd.h"

/* Reads the bits, channels, sampling rate and length from an ADX header. Out: 0, or the header reader's error.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXSJE_GetInfo
int ADXSJE_GetInfo(unsigned char *data, int size, int *bps, int *nch, int *sfreq, int *nsmpl) {
    short hdrlen;
    signed char type;
    signed char hdr_bps;
    signed char blklen;
    signed char hdr_nch;
    int blksmpl;
    int result;

    result = ADX_DecodeInfo(data, size, &hdrlen, &type, &hdr_bps, &blklen, &hdr_nch, sfreq, nsmpl, &blksmpl);
    *nch = hdr_nch;
    *bps = hdr_bps;
    return result;
}
