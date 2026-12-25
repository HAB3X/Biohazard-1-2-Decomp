// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_ADXSJE_SetConfigSfa.c */
/* CRI ADX encoder (ADXSJE): the settings for sound in a Sofdec movie.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: a channel is one track of a sound, such as the left or the right; a header is the short description
   at the front of a sound file (its rate, channels, loop points and so on).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxenc.h"

/* Sets a packer up for a movie's sound track: the channels, sampling rate and length, and the 284-byte header movie
   sound uses.
   ADXT_InsertHdrSfa calls it before it writes a movie sound track's header.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c ADXSJE_SetConfigSfa
void ADXSJE_SetConfigSfa(AdxEnc *e, int nch, int sfreq, int nsmpl) {
    ADXSJE_SetNumChan(e, nch);
    ADXSJE_SetSfreq(e, sfreq);
    ADXSJE_SetTotalNumSmpl(e, nsmpl);
    ADXSJE_SetHdInfoSize(e, 284);
}
