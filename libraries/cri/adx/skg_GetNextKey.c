// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > skg_GetNextKey.c */
/* CRI ADX key module SKG, the copy the sound decoder (ADXB) uses; the copy for the sound encoder (ADXSJE) is ADXKEY, in
   adxenc_1.c. Here: stepping the key. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's
   permission): src/cri/skg.c. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Steps a key number on for the next block of a scrambled sound: multiplies it by one number and adds another. Out: 0.
   No code in either game calls it by name.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/skg.c SKG_GetNextKey
int SKG_GetNextKey(unsigned short *x, unsigned short *mul, unsigned short *add) {
    *x = *x * *mul + *add;
    return 0;
}
