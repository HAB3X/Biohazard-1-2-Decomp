// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > R_free_locked.c */
/* NETHTTP.BIN: RCOM's R_free_locked: frees locked memory through the installed hook.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxahx.c.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

extern void (*D_00718688)(void *);

// src: DW4 src/cri/adxahx.c ADXB_ExecOneAhx
void R_free_locked(void *p) {
    D_00718688(p);
}
