// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > R_realloc.c */
/* NETHTTP.BIN: RCOM's R_realloc: resizes a block through the installed hook.
   The C's shape is from Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/cri/adxahx.c, whose ADXB_ExecOneAhx, an unrelated CRI function, has the same bytes (one call through a stored
   function). The name is RCOM's own (r_mem.c of RCOM 1.1.0).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern void *(*D_00718690)(void *, unsigned int);

/* Changes the size of a block of memory through the function the game registered for the security library. The
   security code calls it to grow its lists and text (sk_dup, BUF_MEM_grow) while the game talks to the online servers.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name (r_mem.c of RCOM 1.1.0).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_mem.c R_realloc
void *R_realloc(void *p, unsigned int size) {
    return D_00718690(p, size);
}
