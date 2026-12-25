// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0910.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The memory routines are the ones
   the library takes, resizes and gives back memory with; the game gives its own when the secure web program starts
   (https_init_common).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0910.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern char *(*D_00718684)();

extern void (*D_00718688)();

extern char *(*D_0071868C)();

extern char *(*D_00718690)();

extern void (*D_00718694)();

/* Registers the game's three memory routines (take, resize, give back) for the library; nothing changes unless all
   three are given. The take and give-back routines are also set as the two routines for memory that holds secrets
   (memory kept apart for keys).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0910.c func_00BC0910
void R_set_mem_functions(char *(*m)(), char *(*r)(), void (*f)()) {
    if (((m == 0) || (r == 0)) || (f == 0)) {
        return;
    }
    D_0071868C = m;
    D_00718690 = r;
    D_00718694 = f;
    D_00718684 = m;
    D_00718688 = f;
}
