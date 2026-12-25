// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv.c */
/* CRI SFX: a brightness table.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxcnv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* Builds a 256-entry brightness table that squeezes the television brightness range (16 to 235) into 0 to 128: 0
   below, a ramp between, 128 above.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxcnv.c SFXCNV_MakeCcirFromY
void SFXCNV_MakeCcirFromY(unsigned char *t) {
    int i;
    for (i = 0; i < 16; i++) {
        t[i] = 0;
    }
    for (i = 16; i < 236; i++) {
        t[i] = (unsigned int)((float)(i - 16) * 0.582f);
    }
    for (i = 236; i < 256; i++) {
        t[i] = 0x80;
    }
}
