// cc: ee-gcc2.96 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BF2048.c */
/* netdnas: moves a big number down by whole pieces. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Divides a big number by a power of two by dropping its lowest pieces: the rest move down by the given number of
   8-byte pieces, where they lie. A big number is one too long for the processor, kept as a row of 8-byte pieces (64
   bits each), lowest piece first, with a count of the pieces in use. When nothing is left, the number becomes 0 (one
   piece of 0). Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BF2048.c func_00BF2048
s32 CMP_ShiftRightByCMPWords(s32 count, CMPInt *x) {
    x->length -= count;
    if (x->length > 0) {
        T_memmove(x->value, x->value + count, x->length * 8);
        return 0;
    }
    x->length = 1;
    x->value[0] = 0;
    return 0;
}
