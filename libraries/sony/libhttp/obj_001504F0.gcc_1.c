// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > obj_001504F0.gcc_1.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp)'s sceHTTPLibTerminateIO, which has nothing to do and returns 0.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001504F0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Would shut down the web library's network layer; on this console there is nothing to shut down. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/adx/obj_001504F0.gcc.c func_00150540
int sceHTTPLibTerminateIO(void) {
    return 0;
}
