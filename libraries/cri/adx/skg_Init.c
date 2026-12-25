// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > skg_Init.c */
/* CRI ADX key module SKG, the copy the sound decoder (ADXB) uses; the copy for the sound encoder (ADXSJE) is ADXKEY, in
   adxenc_1.c. Here: starting the module. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's
   permission): src/cri/skg.c. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int skg_init_count;

/* Counts one more user of the key part (the part that makes keys for scrambled sound). Out: 0. The unpacker's start-up
   (ADXB_Init) calls it, and the key functions call it when nothing has yet.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/skg.c SKG_Init
int SKG_Init(void) {
    skg_init_count += 1;
    return 0;
}
