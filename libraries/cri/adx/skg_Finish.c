// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > skg_Finish.c */
/* CRI ADX key module SKG, the copy the sound decoder (ADXB) uses; the copy for the sound encoder (ADXSJE) is ADXKEY, in
   adxenc_1.c. Here: ending the module. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's
   permission): src/cri/skg.c. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int skg_init_count;

/* Counts one user of the key part (the part that makes keys for scrambled sound) out. Out: 0. The unpacker's shut-down
   (ADXB_Finish) calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/skg.c SKG_Finish
int SKG_Finish(void) {
    skg_init_count -= 1;
    return 0;
}
