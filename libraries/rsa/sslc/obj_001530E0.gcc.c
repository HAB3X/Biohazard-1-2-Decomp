// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001530E0.gcc.c */
/* NETHTTP.BIN: SSL-C's EVP_des_ede3_cbc: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern char D_007167B8[];

/* Gives the method record for three-key triple DES (DES, a way of scrambling 8-byte blocks, run three times
   with three keys) with chaining (each block mixed with the scrambled block before it; see libraries/README.md).
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSL_library_evp_setup;
   the library reaches it through a table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_des_ede3_cbc(void) {
    return D_007167B8;
}
