// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00B95458.c */
/* netdnas: compares two byte strings as unsigned values: -1, 0 or 1.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Compares two stretches of bytes one byte at a time. Out: -1 when the first is smaller at the first difference, 1
   when larger, 0 when equal.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B95458.c func_00B95458
s32 func_006C5F90(const u8 *left, const u8 *right, u32 length) {
    u32 i;

    for (i = 0; i < length; ++i) {
        if (left[i] < right[i]) {
            return -1;
        }
        if (right[i] < left[i]) {
            return 1;
        }
    }
    return 0;
}
