// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > R_malloc_locked.c */
/* NETHTTP.BIN: RCOM's R_malloc_locked: allocates locked memory through the installed hook.
   The C's shape is from Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/cri/adxahx.c, whose ADXB_ExecOneAhx, an unrelated CRI function, has the same bytes (one call through a stored
   function). The name is RCOM's own (r_mem.c of RCOM 1.1.0).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern void *(*D_00718684)(unsigned int);

/* Takes memory through the second registered function, the one RCOM keeps for secret data such as keys (RCOM's name
   says "locked"; RCOM's source keeps it apart, it does not say more). Our C does not call it yet.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name (r_mem.c of RCOM 1.1.0).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_mem.c R_malloc_locked
void *R_malloc_locked(unsigned int size) {
    return D_00718684(size);
}
