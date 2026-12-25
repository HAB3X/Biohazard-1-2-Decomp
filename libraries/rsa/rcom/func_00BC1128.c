// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC1128.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The stack is the memory a job uses
   for its working values; it grows downwards as routines call others.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1128.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern u32 D_007186B0;

extern s32 D_00720728;

extern s32 D_0072072C;

extern s32 D_00720730;

/* A developers' check of how deep the stack has gone: when the stack place given is lower than any seen before, it
   keeps it, with the source file, line and count given. The game does call it (BIO_printf and bn_expand2 do), but
   nothing shows the result to the player. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC1128.c func_00BC1128
s32 R_DIAG_check_stack(u32 stackPosition, s32 file, s32 line, s32 hit) {
    if (stackPosition < (u32)D_007186B0) {
        D_007186B0 = stackPosition;
        D_00720730 = file;
        D_00720728 = line;
        D_0072072C = hit;
    }
    return 0;
}
