// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > R_malloc.c */
/* NETHTTP.BIN: RCOM's R_malloc: allocates memory through the installed hook.
   The C's shape is from Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/cri/adxahx.c, whose ADXB_ExecOneAhx, an unrelated CRI function, has the same bytes (one call through a stored
   function). The name is RCOM's own (r_mem.c of RCOM 1.1.0).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern void *(*D_0071868C)(unsigned int);

/* Takes memory through the function the game registered for the security library (RCOM, the part of RSA's SSL-C kit
   that the online code uses to make its connections secret). The security code calls it whenever it needs memory,
   while the game connects to and talks to the online servers.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name (r_mem.c of RCOM 1.1.0).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_mem.c R_malloc
void *R_malloc(unsigned int size) {
    return D_0071868C(size);
}
