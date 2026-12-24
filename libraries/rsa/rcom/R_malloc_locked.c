// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > R_malloc_locked.c */
/* NETHTTP.BIN: RCOM's R_malloc_locked: allocates locked memory through the installed hook.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxahx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern void *(*D_00718684)(unsigned int);

/* Takes memory for secrets through its registered function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxahx.c ADXB_ExecOneAhx
void *R_malloc_locked(unsigned int size) {
    return D_00718684(size);
}
