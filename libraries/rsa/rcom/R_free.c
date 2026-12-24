// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > R_free.c */
/* NETHTTP.BIN: RCOM's R_free: frees a block through the installed hook.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxahx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern void (*D_00718694)(void *);

/* Gives memory back through the function the game registered for the security library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxahx.c ADXB_ExecOneAhx
void R_free(void *p) {
    D_00718694(p);
}
