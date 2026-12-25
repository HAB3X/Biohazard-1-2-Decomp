// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001530E0.gcc_12.c */
/* NETHTTP.BIN: SSL-C's MD2_options: returns its table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern char D_0071C240[];

/* Gives a short text that says how this MD2 was built.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *MD2_options(void) {
    return D_0071C240;
}
