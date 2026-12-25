// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001504F0.gcc_13.c */
/* NETHTTP.BIN: SSL-C's ssl2_ctx_ctrl, which has nothing to do and returns 0.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001504F0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* A step this build has no work for; it is there because the table of functions for the method needs an entry. Out:
   0.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); the library reaches it through a
   table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/adx/obj_001504F0.gcc.c func_00150540
int ssl2_ctx_ctrl(void) {
    return 0;
}
