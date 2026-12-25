// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > adx > skg_NopFunc_f1.c */
/* CRI ADX key module SKG, the copy the sound decoder (ADXB) uses; the copy for the sound encoder (ADXSJE) is ADXKEY, in
   adxenc_1.c. Here: a function that does nothing. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the
   author's permission): src/cri/skg.c. The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

/* Does nothing. Out: 0. CRI's key part keeps it as a do-nothing function; no code in File 1 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/skg.c SKG_NopFunc
int SKG_NopFunc(void) {
    return 0;
}
