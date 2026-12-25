// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BB8D78.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   OP_CTX_init: initialises a coder context with every ASN.1 operation (OP_all_funcs).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8D78.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern void OP_CTX_init_meth(s32, s32);

extern s32 OP_all_funcs(void);

/* Sets up a script-runner record with the full set of script steps. (The library reads and writes keys with a tiny
   built-in script language, "OP": a list of numbered steps with registers, jumps and sums, run by OP_CTX_run.)
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB8D78.c func_00BB8D78
void OP_CTX_init(s32 context) {
    OP_CTX_init_meth(context, OP_all_funcs());
}
