// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC1160.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). The stack is the memory a job uses
   for its working values; it grows downwards as routines call others.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC1160.c.
   The words these comments use are explained in libraries/README.md. */

#include "http/types_5.h"

extern s32 D_007186B4;

extern u32 D_007186B0;

extern s32 D_00720728;

extern s32 D_0072072C;

extern s32 D_00720730;

/* Gives the deepest the stack has gone (the start place minus the lowest place R_DIAG_check_stack has kept, in bytes)
   and the source file, line and count kept with it, each into the caller's place when one is given. Out: 0, or 10077
   (0x275D) when the start place was never set.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections. */
// src: PES6 src/overlays/https/func_00BC1160.c func_00BC1160
s32 R_DIAG_get_stack_low_water_mark(s32 *span, s32 *file, s32 *line, s32 *hit) {
    if (!D_007186B4) {
        return 0x275d;
    }
    if (span) {
        *span = D_007186B4 - D_007186B0;
    }
    if (file) {
        *file = D_00720730;
    }
    if (line) {
        *line = D_00720728;
    }
    if (hit) {
        *hit = D_0072072C;
    }
    return 0;
}
