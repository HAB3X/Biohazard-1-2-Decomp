// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001530E0.gcc_14.c */
/* NETHTTP.BIN: SSL-C's PK_METH_rsa_pkcs1_SSLv23: returns its table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern char D_007185A8[];

/* Gives the set of methods for RSA (a key-pair method; see libraries/README.md) with the filling (padding)
   that lets a server spot a forced step-down to SSL 2.
   Name: from RSA's RCOM 1.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); the library reaches it through a
   table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *PK_METH_rsa_pkcs1_SSLv23(void) {
    return D_007185A8;
}
