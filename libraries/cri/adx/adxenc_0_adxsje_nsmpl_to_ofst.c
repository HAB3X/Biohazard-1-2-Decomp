// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxenc_0_adxsje_nsmpl_to_ofst.c */
/* CRI ADX encoder (ADXSJE): the place of a sample in the file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); a channel is one track of a sound, such as the left
   or the right; a header is the short description at the front of a sound file (its rate, channels, loop points and so
   on).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Works out where in an ADX file the data for a given sound value lies, in bytes: 18-byte blocks of 32 values for
   each channel, after the header.
   ADXSJE_CalcLpInfo calls it, and no code in either game calls that.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxenc.c adxsje_nsmpl_to_ofst
int adxsje_nsmpl_to_ofst(int nch, int hdrlen, int nsmpl) {
    return (nsmpl + 31) / 32 * nch * 18 + hdrlen + 4;
}
